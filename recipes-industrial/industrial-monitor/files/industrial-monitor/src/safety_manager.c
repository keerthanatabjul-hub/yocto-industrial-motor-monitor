#define _POSIX_C_SOURCE 200809L

#include "logger.h"
#include "safety_manager.h"

#include <stdio.h>
#include <time.h>

int64_t safety_monotonic_ms(void)
{
    struct timespec now;

    if (clock_gettime(CLOCK_MONOTONIC, &now) == -1)
        return 0;

    return ((int64_t)now.tv_sec * 1000) + (now.tv_nsec / 1000000);
}

int safety_manager_init(safety_manager_t *safety,
                        const app_config_t *config,
                        motor_controller_t *motor)
{
    if (gpio_request_by_name(&safety->ir_sensor,
                             config->ir_sensor_name,
                             GPIOD_LINE_DIRECTION_INPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        return -1;
    }

    if (gpio_request_by_name(&safety->flame_sensor,
                             config->flame_sensor_name,
                             GPIOD_LINE_DIRECTION_INPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        gpio_release(&safety->ir_sensor);
        return -1;
    }

    motor->last_ir_value = gpio_get(&safety->ir_sensor);
    motor->last_ir_change_ms = safety_monotonic_ms();

    log_event("SAFETY_INIT ir=%s flame=%s flame_active_level=%d stall_timeout_ms=%ld",
              config->ir_sensor_name,
              config->flame_sensor_name,
              config->flame_active_level,
              config->stall_timeout_ms);

    return 0;
}

void safety_manager_cleanup(safety_manager_t *safety)
{
    gpio_release(&safety->flame_sensor);
    gpio_release(&safety->ir_sensor);
}

int safety_get_ir_value(safety_manager_t *safety)
{
    return gpio_get(&safety->ir_sensor);
}

static void enter_fault_state(motor_controller_t *motor,
                              eeprom_storage_t *storage,
                              const app_config_t *config,
                              system_state_t state,
                              fault_code_t fault,
                              const char *message)
{
    motor_stop(motor);
    motor->state = state;
    eeprom_save_fault(storage, config, fault);
    log_event("%s action=motor_stopped lockout=enabled", fault_name(fault));
    printf("\n%s\n", message);
}

void safety_process(safety_manager_t *safety,
                    motor_controller_t *motor,
                    eeprom_storage_t *storage,
                    temperature_monitor_t *temperature,
                    alert_manager_t *alert,
                    const app_config_t *config)
{
    int ir_value;
    int flame_value;
    int64_t now_ms;
    temperature_status_t temp_status;

    ir_value = gpio_get(&safety->ir_sensor);
    flame_value = gpio_get(&safety->flame_sensor);
    now_ms = safety_monotonic_ms();
    temp_status = temperature_monitor_update(temperature, config, now_ms);

    if (ir_value < 0 || flame_value < 0) {
        alert_manager_update(alert, motor->state, temp_status, now_ms);
        return;
    }

    /* Fire has highest priority. */
    if (flame_value == config->flame_active_level &&
        motor->state != STATE_FIRE_FAULT) {
        enter_fault_state(motor,
                          storage,
                          config,
                          STATE_FIRE_FAULT,
                          FAULT_FIRE,
                          "CRITICAL: Flame detected. Motor stopped. Fault lockout enabled.");
        alert_manager_update(alert, motor->state, temp_status, now_ms);
        return;
    }

    if (temp_status == TEMP_STATUS_SHUTDOWN &&
        motor->state != STATE_THERMAL_FAULT &&
        motor->state != STATE_FIRE_FAULT) {
        enter_fault_state(motor,
                          storage,
                          config,
                          STATE_THERMAL_FAULT,
                          FAULT_THERMAL,
                          "THERMAL FAULT: LM35 temperature exceeded shutdown limit. Motor stopped. Fault lockout enabled.");
        alert_manager_update(alert, motor->state, temp_status, now_ms);
        return;
    }

    if (motor->state == STATE_RUNNING_FORWARD ||
        motor->state == STATE_RUNNING_REVERSE) {
        if (ir_value != motor->last_ir_value) {
            motor->last_ir_value = ir_value;
            motor->last_ir_change_ms = now_ms;
        }

        if ((now_ms - motor->last_ir_change_ms) >= config->stall_timeout_ms) {
            motor_stop(motor);
            motor->state = STATE_STALL_FAULT;
            eeprom_save_fault(storage, config, FAULT_STALL);
            log_event("STALL_DETECTED timeout_ms=%ld action=motor_stopped lockout=enabled",
                      config->stall_timeout_ms);
            printf("\nFAULT: No IR change for %ld ms. Motor stopped. Fault lockout enabled.\n",
                   config->stall_timeout_ms);
        }
    }

    alert_manager_update(alert, motor->state, temp_status, now_ms);
}

void safety_print_status(safety_manager_t *safety,
                         motor_controller_t *motor,
                         eeprom_storage_t *storage,
                         temperature_monitor_t *temperature,
                         const app_config_t *config)
{
    int ir_value;
    int flame_value;
    int flame_active;
    temperature_status_t temp_status;

    ir_value = gpio_get(&safety->ir_sensor);
    flame_value = gpio_get(&safety->flame_sensor);
    flame_active = (flame_value == config->flame_active_level);
    temp_status = temperature_monitor_update(temperature, config, safety_monotonic_ms());

    printf("\n");
    printf("PROJECT      : Yocto-Based Motor Control, Stall, Flame, Thermal Safety and EEPROM Logging\n");
    printf("STATE        : %s\n", state_name(motor->state));
    printf("IR_RAW       : %d\n", ir_value);
    printf("FLAME_RAW    : %d\n", flame_value);
    printf("FLAME_STATUS : %s\n", flame_active ? "DETECTED" : "SAFE");
    printf("TEMP_ENABLE  : %d\n", config->temperature_enable);
    printf("LM35_RAW     : %d\n", temperature->last_raw);
    if (temperature->enabled && temperature->status != TEMP_STATUS_ERROR) {
        printf("TEMPERATURE_C: %.2f\n", temperature->last_temperature_c);
    } else {
        printf("TEMPERATURE_C: N/A\n");
    }
    printf("TEMP_STATUS  : %s\n", temperature_status_name(temp_status));
    printf("BOOT_COUNT   : %u\n", storage->counters.boot_count);
    printf("STALL_COUNT  : %u\n", storage->counters.stall_count);
    printf("FIRE_COUNT   : %u\n", storage->counters.fire_count);
    printf("THERMAL_COUNT: %u\n", storage->counters.thermal_count);
    printf("LAST_FAULT   : %s (%u)\n",
           fault_name((fault_code_t)storage->counters.last_fault),
           storage->counters.last_fault);
    printf("CONFIG_FILE  : %s\n", CONFIG_FILE_PATH);
    printf("LOG_FILE     : %s\n", LOG_FILE_PATH);
    printf("STALL_TIMEOUT_MS          : %ld\n", config->stall_timeout_ms);
    printf("DIRECTION_CHANGE_DELAY_MS : %ld\n", config->direction_change_delay_ms);
    printf("FLAME_ACTIVE_LEVEL        : %d\n", config->flame_active_level);
    printf("TEMP_WARNING_C            : %d\n", config->temperature_warning_c);
    printf("TEMP_SHUTDOWN_C           : %d\n", config->temperature_shutdown_c);
    printf("LM35_ADC_PATH             : %s\n", temperature->raw_path);
    printf("ALERT_OUTPUTS_ENABLE      : %d\n", config->alert_outputs_enable);
    printf("RED_LED                   : %s\n", config->red_led_name);
    printf("GREEN_LED                 : %s\n", config->green_led_name);
    printf("BUZZER                    : %s\n", config->buzzer_name);
    printf("MINIMUM_RPM_CONFIG        : %d\n", config->minimum_rpm);
    printf("MAXIMUM_RPM_CONFIG        : %d\n", config->maximum_rpm);
    printf("\n");
}

int safety_reset_lockout(safety_manager_t *safety,
                         motor_controller_t *motor,
                         temperature_monitor_t *temperature,
                         alert_manager_t *alert,
                         const app_config_t *config)
{
    int flame_value;
    temperature_status_t temp_status;
    int64_t now_ms;

    flame_value = gpio_get(&safety->flame_sensor);
    if (flame_value < 0)
        return -1;

    if (flame_value == config->flame_active_level) {
        printf("Reset rejected: flame input is still active. Remove fire/flame condition first.\n");
        return -1;
    }

    now_ms = safety_monotonic_ms();
    temp_status = temperature_monitor_update(temperature, config, now_ms);
    if (temp_status == TEMP_STATUS_SHUTDOWN) {
        printf("Reset rejected: LM35 temperature is still above shutdown limit. Cool the motor/driver first.\n");
        return -1;
    }

    motor->state = STATE_IDLE;
    motor->last_ir_value = gpio_get(&safety->ir_sensor);
    motor->last_ir_change_ms = now_ms;
    log_event("FAULT_RESET state=idle");
    printf("Fault lockout cleared. State=IDLE.\n");
    alert_manager_update(alert, motor->state, temp_status, now_ms);
    return 0;
}

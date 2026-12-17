#define _POSIX_C_SOURCE 200809L

#include "logger.h"
#include "motor_control.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static void sleep_ms(long delay_ms)
{
    struct timespec req;

    if (delay_ms <= 0)
        return;

    req.tv_sec = delay_ms / 1000;
    req.tv_nsec = (delay_ms % 1000) * 1000000L;

    while (nanosleep(&req, &req) == -1) {
        /* retry if interrupted */
    }
}

static void update_ir_reference(motor_controller_t *motor,
                                int current_ir_value,
                                int64_t now_ms)
{
    motor->last_ir_value = current_ir_value;
    motor->last_ir_change_ms = now_ms;
}

int motor_init(motor_controller_t *motor, const app_config_t *config)
{
    memset(motor, 0, sizeof(*motor));
    motor->state = STATE_IDLE;

    if (gpio_request_by_name(&motor->in1,
                             config->motor_in1_name,
                             GPIOD_LINE_DIRECTION_OUTPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        return -1;
    }

    if (gpio_request_by_name(&motor->in2,
                             config->motor_in2_name,
                             GPIOD_LINE_DIRECTION_OUTPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        gpio_release(&motor->in1);
        return -1;
    }

    motor_stop(motor);
    log_event("MOTOR_INIT safe_state=off");
    return 0;
}

void motor_cleanup(motor_controller_t *motor)
{
    if (motor == NULL)
        return;

    motor_stop(motor);
    gpio_release(&motor->in2);
    gpio_release(&motor->in1);
}

int motor_stop(motor_controller_t *motor)
{
    int rc1;
    int rc2;

    rc1 = gpio_set(&motor->in1, 0);
    rc2 = gpio_set(&motor->in2, 0);

    if (motor->state == STATE_RUNNING_FORWARD ||
        motor->state == STATE_RUNNING_REVERSE) {
        motor->state = STATE_IDLE;
        log_event("MOTOR_STOPPED");
        printf("Motor stopped.\n");
    }

    return (rc1 == -1 || rc2 == -1) ? -1 : 0;
}

int motor_is_fault_locked(const motor_controller_t *motor)
{
    return motor->state == STATE_STALL_FAULT ||
           motor->state == STATE_FIRE_FAULT ||
           motor->state == STATE_THERMAL_FAULT;
}

static void direction_change_delay_if_needed(motor_controller_t *motor,
                                             const app_config_t *config)
{
    if (motor->state == STATE_RUNNING_FORWARD ||
        motor->state == STATE_RUNNING_REVERSE) {
        motor_stop(motor);
        sleep_ms(config->direction_change_delay_ms);
    }
}

int motor_forward(motor_controller_t *motor,
                  const app_config_t *config,
                  int current_ir_value,
                  int64_t now_ms)
{
    if (motor_is_fault_locked(motor)) {
        printf("Motor start rejected. Fault lockout active. Use reset after clearing fault.\n");
        return -1;
    }

    if (motor->state == STATE_RUNNING_FORWARD) {
        printf("Motor already running forward.\n");
        return 0;
    }

    direction_change_delay_if_needed(motor, config);

    if (gpio_set(&motor->in1, 1) == -1 || gpio_set(&motor->in2, 0) == -1)
        return -1;

    motor->state = STATE_RUNNING_FORWARD;
    update_ir_reference(motor, current_ir_value, now_ms);
    log_event("MOTOR_STARTED direction=forward");
    printf("Motor running forward.\n");
    return 0;
}

int motor_reverse(motor_controller_t *motor,
                  const app_config_t *config,
                  int current_ir_value,
                  int64_t now_ms)
{
    if (motor_is_fault_locked(motor)) {
        printf("Motor start rejected. Fault lockout active. Use reset after clearing fault.\n");
        return -1;
    }

    if (motor->state == STATE_RUNNING_REVERSE) {
        printf("Motor already running reverse.\n");
        return 0;
    }

    direction_change_delay_if_needed(motor, config);

    if (gpio_set(&motor->in1, 0) == -1 || gpio_set(&motor->in2, 1) == -1)
        return -1;

    motor->state = STATE_RUNNING_REVERSE;
    update_ir_reference(motor, current_ir_value, now_ms);
    log_event("MOTOR_STARTED direction=reverse");
    printf("Motor running reverse.\n");
    return 0;
}

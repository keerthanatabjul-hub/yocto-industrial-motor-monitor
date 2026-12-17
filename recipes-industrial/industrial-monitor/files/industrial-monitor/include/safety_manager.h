#ifndef SAFETY_MANAGER_H
#define SAFETY_MANAGER_H

#include "alert_manager.h"
#include "config.h"
#include "eeprom_storage.h"
#include "gpio_hal.h"
#include "motor_control.h"
#include "temperature_monitor.h"

#include <stdint.h>

typedef struct {
    gpio_line_t ir_sensor;
    gpio_line_t flame_sensor;
} safety_manager_t;

int64_t safety_monotonic_ms(void);
int safety_manager_init(safety_manager_t *safety,
                        const app_config_t *config,
                        motor_controller_t *motor);
void safety_manager_cleanup(safety_manager_t *safety);
int safety_get_ir_value(safety_manager_t *safety);
void safety_process(safety_manager_t *safety,
                    motor_controller_t *motor,
                    eeprom_storage_t *storage,
                    temperature_monitor_t *temperature,
                    alert_manager_t *alert,
                    const app_config_t *config);
void safety_print_status(safety_manager_t *safety,
                         motor_controller_t *motor,
                         eeprom_storage_t *storage,
                         temperature_monitor_t *temperature,
                         const app_config_t *config);
int safety_reset_lockout(safety_manager_t *safety,
                         motor_controller_t *motor,
                         temperature_monitor_t *temperature,
                         alert_manager_t *alert,
                         const app_config_t *config);

#endif

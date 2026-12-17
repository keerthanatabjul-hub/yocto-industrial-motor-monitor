#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include "config.h"
#include "gpio_hal.h"

#include <stdint.h>

typedef struct {
    gpio_line_t in1;
    gpio_line_t in2;
    system_state_t state;
    int last_ir_value;
    int64_t last_ir_change_ms;
    int64_t last_direction_change_ms;
} motor_controller_t;

int motor_init(motor_controller_t *motor, const app_config_t *config);
void motor_cleanup(motor_controller_t *motor);
int motor_stop(motor_controller_t *motor);
int motor_forward(motor_controller_t *motor,
                  const app_config_t *config,
                  int current_ir_value,
                  int64_t now_ms);
int motor_reverse(motor_controller_t *motor,
                  const app_config_t *config,
                  int current_ir_value,
                  int64_t now_ms);
int motor_is_fault_locked(const motor_controller_t *motor);

#endif

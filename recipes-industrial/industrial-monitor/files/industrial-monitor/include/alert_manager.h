#ifndef ALERT_MANAGER_H
#define ALERT_MANAGER_H

#include "config.h"
#include "gpio_hal.h"
#include "temperature_monitor.h"

#include <stdint.h>

typedef struct {
    int enabled;
    int buzzer_enabled;
    int blink_state;
    int64_t last_toggle_ms;
    gpio_line_t red_led;
    gpio_line_t green_led;
    gpio_line_t buzzer;
} alert_manager_t;

int alert_manager_init(alert_manager_t *alert, const app_config_t *config);
void alert_manager_update(alert_manager_t *alert,
                          system_state_t state,
                          temperature_status_t temp_status,
                          int64_t now_ms);
void alert_manager_all_off(alert_manager_t *alert);
void alert_manager_cleanup(alert_manager_t *alert);

#endif

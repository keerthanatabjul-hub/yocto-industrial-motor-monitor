#define _POSIX_C_SOURCE 200809L

#include "alert_manager.h"
#include "logger.h"

#include <stdio.h>
#include <string.h>

static void set_output(gpio_line_t *line, int value)
{
    if (line != NULL && line->request != NULL)
        gpio_set(line, value);
}

int alert_manager_init(alert_manager_t *alert, const app_config_t *config)
{
    memset(alert, 0, sizeof(*alert));
    alert->enabled = config->alert_outputs_enable;
    alert->buzzer_enabled = config->buzzer_enable;

    if (!alert->enabled) {
        log_event("ALERT_INIT enabled=0");
        return 0;
    }

    if (gpio_request_by_name(&alert->red_led,
                             config->red_led_name,
                             GPIOD_LINE_DIRECTION_OUTPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        return -1;
    }

    if (gpio_request_by_name(&alert->green_led,
                             config->green_led_name,
                             GPIOD_LINE_DIRECTION_OUTPUT,
                             GPIOD_LINE_VALUE_INACTIVE) == -1) {
        gpio_release(&alert->red_led);
        return -1;
    }

    if (alert->buzzer_enabled) {
        if (gpio_request_by_name(&alert->buzzer,
                                 config->buzzer_name,
                                 GPIOD_LINE_DIRECTION_OUTPUT,
                                 GPIOD_LINE_VALUE_INACTIVE) == -1) {
            gpio_release(&alert->green_led);
            gpio_release(&alert->red_led);
            return -1;
        }
    }

    alert_manager_all_off(alert);
    log_event("ALERT_INIT enabled=1 red=%s green=%s buzzer=%s buzzer_enabled=%d",
              config->red_led_name,
              config->green_led_name,
              config->buzzer_name,
              alert->buzzer_enabled);
    return 0;
}

void alert_manager_all_off(alert_manager_t *alert)
{
    if (alert == NULL || !alert->enabled)
        return;

    set_output(&alert->red_led, 0);
    set_output(&alert->green_led, 0);
    if (alert->buzzer_enabled)
        set_output(&alert->buzzer, 0);
}

void alert_manager_update(alert_manager_t *alert,
                          system_state_t state,
                          temperature_status_t temp_status,
                          int64_t now_ms)
{
    long blink_period_ms = 0;
    int red = 0;
    int green = 0;
    int buzzer = 0;

    if (alert == NULL || !alert->enabled)
        return;

    switch (state) {
    case STATE_RUNNING_FORWARD:
    case STATE_RUNNING_REVERSE:
        green = 1;
        break;

    case STATE_STALL_FAULT:
        red = 1;
        blink_period_ms = 500;
        break;

    case STATE_FIRE_FAULT:
        blink_period_ms = 200;
        buzzer = 1;
        break;

    case STATE_THERMAL_FAULT:
        red = 1;
        blink_period_ms = 250;
        break;

    case STATE_IDLE:
    default:
        break;
    }

    if ((state == STATE_IDLE ||
         state == STATE_RUNNING_FORWARD ||
         state == STATE_RUNNING_REVERSE) &&
        temp_status == TEMP_STATUS_WARNING) {
        blink_period_ms = 1000;
        green = (state == STATE_RUNNING_FORWARD || state == STATE_RUNNING_REVERSE);
    }

    if (blink_period_ms > 0) {
        if (alert->last_toggle_ms == 0 ||
            (now_ms - alert->last_toggle_ms) >= blink_period_ms) {
            alert->blink_state = !alert->blink_state;
            alert->last_toggle_ms = now_ms;
        }

        if (state == STATE_FIRE_FAULT || temp_status == TEMP_STATUS_WARNING)
            red = alert->blink_state;

        if (state == STATE_STALL_FAULT || state == STATE_THERMAL_FAULT)
            buzzer = alert->blink_state;
    } else {
        alert->blink_state = 0;
        alert->last_toggle_ms = now_ms;
    }

    set_output(&alert->red_led, red);
    set_output(&alert->green_led, green);
    if (alert->buzzer_enabled)
        set_output(&alert->buzzer, buzzer);
}

void alert_manager_cleanup(alert_manager_t *alert)
{
    if (alert == NULL)
        return;

    alert_manager_all_off(alert);

    if (alert->buzzer_enabled)
        gpio_release(&alert->buzzer);

    gpio_release(&alert->green_led);
    gpio_release(&alert->red_led);
}

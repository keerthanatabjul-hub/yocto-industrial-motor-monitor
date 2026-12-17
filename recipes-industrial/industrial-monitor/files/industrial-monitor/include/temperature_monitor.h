#ifndef TEMPERATURE_MONITOR_H
#define TEMPERATURE_MONITOR_H

#include "config.h"

#include <stdint.h>

typedef enum {
    TEMP_STATUS_DISABLED = 0,
    TEMP_STATUS_NORMAL,
    TEMP_STATUS_WARNING,
    TEMP_STATUS_SHUTDOWN,
    TEMP_STATUS_ERROR
} temperature_status_t;

typedef struct {
    int enabled;
    char raw_path[192];
    int last_raw;
    double last_temperature_c;
    int64_t last_sample_ms;
    temperature_status_t status;
} temperature_monitor_t;

int temperature_monitor_init(temperature_monitor_t *temp,
                             const app_config_t *config);
temperature_status_t temperature_monitor_update(temperature_monitor_t *temp,
                                                const app_config_t *config,
                                                int64_t now_ms);
const char *temperature_status_name(temperature_status_t status);

#endif

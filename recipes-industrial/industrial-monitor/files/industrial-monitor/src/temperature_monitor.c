#define _POSIX_C_SOURCE 200809L

#include "logger.h"
#include "temperature_monitor.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int read_adc_raw(const char *path, int *raw_value)
{
    FILE *fp;
    int value;

    fp = fopen(path, "r");
    if (fp == NULL)
        return -1;

    if (fscanf(fp, "%d", &value) != 1) {
        fclose(fp);
        return -1;
    }

    fclose(fp);
    *raw_value = value;
    return 0;
}

const char *temperature_status_name(temperature_status_t status)
{
    switch (status) {
    case TEMP_STATUS_DISABLED:
        return "DISABLED";
    case TEMP_STATUS_NORMAL:
        return "NORMAL";
    case TEMP_STATUS_WARNING:
        return "WARNING";
    case TEMP_STATUS_SHUTDOWN:
        return "SHUTDOWN";
    case TEMP_STATUS_ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

int temperature_monitor_init(temperature_monitor_t *temp,
                             const app_config_t *config)
{
    memset(temp, 0, sizeof(*temp));
    temp->last_raw = -1;
    temp->last_temperature_c = -999.0;
    temp->last_sample_ms = 0;

    if (!config->temperature_enable) {
        temp->enabled = 0;
        temp->status = TEMP_STATUS_DISABLED;
        log_event("TEMPERATURE_INIT enabled=0");
        return 0;
    }

    temp->enabled = 1;
    temp->status = TEMP_STATUS_NORMAL;
    snprintf(temp->raw_path,
             sizeof(temp->raw_path),
             "%s/in_voltage%d_raw",
             config->lm35_iio_device,
             config->lm35_adc_channel);

    if (access(temp->raw_path, R_OK) == -1) {
        temp->status = TEMP_STATUS_ERROR;
        fprintf(stderr,
                "LM35 ADC file not readable: %s (%s). Temperature feature will report ERROR.\n",
                temp->raw_path,
                strerror(errno));
        log_event("TEMPERATURE_INIT status=error raw_path=%s", temp->raw_path);
        return 0;
    }

    log_event("TEMPERATURE_INIT status=ok raw_path=%s warning_c=%d shutdown_c=%d",
              temp->raw_path,
              config->temperature_warning_c,
              config->temperature_shutdown_c);
    return 0;
}

temperature_status_t temperature_monitor_update(temperature_monitor_t *temp,
                                                const app_config_t *config,
                                                int64_t now_ms)
{
    int raw;
    double millivolts;
    double temperature_c;
    temperature_status_t old_status;
    temperature_status_t new_status;

    if (!temp->enabled)
        return TEMP_STATUS_DISABLED;

    if (temp->last_sample_ms != 0 &&
        (now_ms - temp->last_sample_ms) < config->temperature_sample_period_ms) {
        return temp->status;
    }

    temp->last_sample_ms = now_ms;
    old_status = temp->status;

    if (read_adc_raw(temp->raw_path, &raw) == -1) {
        temp->status = TEMP_STATUS_ERROR;
        if (old_status != temp->status) {
            log_event("TEMPERATURE_STATUS status=ERROR raw_path=%s", temp->raw_path);
        }
        return temp->status;
    }

    if (raw < 0)
        raw = 0;
    if (raw > config->lm35_adc_max_raw)
        raw = config->lm35_adc_max_raw;

    millivolts = ((double)raw * (double)config->lm35_adc_reference_mv) /
                 (double)config->lm35_adc_max_raw;

    /* LM35 scale: 10 mV per degree Celsius. */
    temperature_c = millivolts / 10.0;

    temp->last_raw = raw;
    temp->last_temperature_c = temperature_c;

    if (temperature_c >= (double)config->temperature_shutdown_c) {
        new_status = TEMP_STATUS_SHUTDOWN;
    } else if (temperature_c >= (double)config->temperature_warning_c) {
        new_status = TEMP_STATUS_WARNING;
    } else {
        new_status = TEMP_STATUS_NORMAL;
    }

    temp->status = new_status;

    if (old_status != new_status) {
        log_event("TEMPERATURE_STATUS status=%s raw=%d temp_c=%.2f",
                  temperature_status_name(new_status), raw, temperature_c);
    }

    return temp->status;
}

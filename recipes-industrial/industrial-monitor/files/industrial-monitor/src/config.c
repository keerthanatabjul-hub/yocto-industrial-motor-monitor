#define _POSIX_C_SOURCE 200809L

#include "config.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *trim(char *s)
{
    char *end;

    while (isspace((unsigned char)*s))
        s++;

    if (*s == '\0')
        return s;

    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end))
        end--;
    end[1] = '\0';

    return s;
}

static int parse_long(const char *value, long min_value, long max_value, long *out)
{
    char *end = NULL;
    long parsed;

    errno = 0;
    parsed = strtol(value, &end, 0);
    if (errno != 0 || end == value || *trim(end) != '\0')
        return -1;

    if (parsed < min_value || parsed > max_value)
        return -1;

    *out = parsed;
    return 0;
}

static void copy_string(char *dst, size_t dst_size, const char *src)
{
    snprintf(dst, dst_size, "%s", src);
}

void config_set_defaults(app_config_t *config)
{
    memset(config, 0, sizeof(*config));

    copy_string(config->motor_in1_name, sizeof(config->motor_in1_name), "P8_12");
    copy_string(config->motor_in2_name, sizeof(config->motor_in2_name), "P8_14");
    copy_string(config->ir_sensor_name, sizeof(config->ir_sensor_name), "P8_16");
    copy_string(config->flame_sensor_name, sizeof(config->flame_sensor_name), "P8_17");

    config->alert_outputs_enable = 1;
    config->buzzer_enable = 1;
    copy_string(config->red_led_name, sizeof(config->red_led_name), "P8_18");
    copy_string(config->green_led_name, sizeof(config->green_led_name), "P8_26");
    copy_string(config->buzzer_name, sizeof(config->buzzer_name), "P9_12");

    config->temperature_enable = 1;
    copy_string(config->lm35_iio_device, sizeof(config->lm35_iio_device),
                "/sys/bus/iio/devices/iio:device0");
    config->lm35_adc_channel = 0;
    config->lm35_adc_reference_mv = 1800;
    config->lm35_adc_max_raw = 4095;
    config->temperature_sample_period_ms = 1000;
    config->temperature_warning_c = 60;
    config->temperature_shutdown_c = 75;

    copy_string(config->eeprom_device, sizeof(config->eeprom_device), "/dev/i2c-2");
    config->eeprom_i2c_address = 0x50;
    config->eeprom_boot_count_addr = 0x0000;
    config->eeprom_stall_count_addr = 0x0001;
    config->eeprom_fire_count_addr = 0x0002;
    config->eeprom_thermal_count_addr = 0x0003;
    config->eeprom_last_fault_addr = 0x0004;

    config->flame_active_level = 0;
    config->stall_timeout_ms = 3000;
    config->direction_change_delay_ms = 300;
    config->minimum_rpm = 300;
    config->maximum_rpm = 1800;
}

static int parse_config_key(const char *path,
                            unsigned int line_number,
                            const char *key,
                            const char *value,
                            app_config_t *config)
{
    long parsed;

    if (strcmp(key, "motor_in1_name") == 0) {
        copy_string(config->motor_in1_name, sizeof(config->motor_in1_name), value);
    } else if (strcmp(key, "motor_in2_name") == 0) {
        copy_string(config->motor_in2_name, sizeof(config->motor_in2_name), value);
    } else if (strcmp(key, "ir_sensor_name") == 0) {
        copy_string(config->ir_sensor_name, sizeof(config->ir_sensor_name), value);
    } else if (strcmp(key, "flame_sensor_name") == 0) {
        copy_string(config->flame_sensor_name, sizeof(config->flame_sensor_name), value);
    } else if (strcmp(key, "alert_outputs_enable") == 0) {
        if (parse_long(value, 0, 1, &parsed) == -1)
            goto invalid;
        config->alert_outputs_enable = (int)parsed;
    } else if (strcmp(key, "buzzer_enable") == 0) {
        if (parse_long(value, 0, 1, &parsed) == -1)
            goto invalid;
        config->buzzer_enable = (int)parsed;
    } else if (strcmp(key, "red_led_name") == 0) {
        copy_string(config->red_led_name, sizeof(config->red_led_name), value);
    } else if (strcmp(key, "green_led_name") == 0) {
        copy_string(config->green_led_name, sizeof(config->green_led_name), value);
    } else if (strcmp(key, "buzzer_name") == 0) {
        copy_string(config->buzzer_name, sizeof(config->buzzer_name), value);
    } else if (strcmp(key, "temperature_enable") == 0) {
        if (parse_long(value, 0, 1, &parsed) == -1)
            goto invalid;
        config->temperature_enable = (int)parsed;
    } else if (strcmp(key, "lm35_iio_device") == 0) {
        copy_string(config->lm35_iio_device, sizeof(config->lm35_iio_device), value);
    } else if (strcmp(key, "lm35_adc_channel") == 0) {
        if (parse_long(value, 0, 7, &parsed) == -1)
            goto invalid;
        config->lm35_adc_channel = (int)parsed;
    } else if (strcmp(key, "lm35_adc_reference_mv") == 0) {
        if (parse_long(value, 1, 1800, &parsed) == -1)
            goto invalid;
        config->lm35_adc_reference_mv = (int)parsed;
    } else if (strcmp(key, "lm35_adc_max_raw") == 0) {
        if (parse_long(value, 1, 65535, &parsed) == -1)
            goto invalid;
        config->lm35_adc_max_raw = (int)parsed;
    } else if (strcmp(key, "temperature_sample_period_ms") == 0) {
        if (parse_long(value, 100, 60000, &parsed) == -1)
            goto invalid;
        config->temperature_sample_period_ms = parsed;
    } else if (strcmp(key, "temperature_warning_c") == 0) {
        if (parse_long(value, -20, 150, &parsed) == -1)
            goto invalid;
        config->temperature_warning_c = (int)parsed;
    } else if (strcmp(key, "temperature_shutdown_c") == 0) {
        if (parse_long(value, -20, 150, &parsed) == -1)
            goto invalid;
        config->temperature_shutdown_c = (int)parsed;
    } else if (strcmp(key, "eeprom_device") == 0) {
        copy_string(config->eeprom_device, sizeof(config->eeprom_device), value);
    } else if (strcmp(key, "eeprom_i2c_address") == 0) {
        if (parse_long(value, 0x03, 0x77, &parsed) == -1)
            goto invalid;
        config->eeprom_i2c_address = (uint16_t)parsed;
    } else if (strcmp(key, "stall_timeout_ms") == 0) {
        if (parse_long(value, 100, 60000, &parsed) == -1)
            goto invalid;
        config->stall_timeout_ms = parsed;
    } else if (strcmp(key, "direction_change_delay_ms") == 0) {
        if (parse_long(value, 0, 10000, &parsed) == -1)
            goto invalid;
        config->direction_change_delay_ms = parsed;
    } else if (strcmp(key, "flame_active_level") == 0) {
        if (parse_long(value, 0, 1, &parsed) == -1)
            goto invalid;
        config->flame_active_level = (int)parsed;
    } else if (strcmp(key, "minimum_rpm") == 0) {
        if (parse_long(value, 0, 100000, &parsed) == -1)
            goto invalid;
        config->minimum_rpm = (int)parsed;
    } else if (strcmp(key, "maximum_rpm") == 0) {
        if (parse_long(value, 0, 100000, &parsed) == -1)
            goto invalid;
        config->maximum_rpm = (int)parsed;
    } else {
        fprintf(stderr, "%s:%u: unknown key '%s'\n", path, line_number, key);
        return -1;
    }

    return 0;

invalid:
    fprintf(stderr, "%s:%u: invalid value for %s\n", path, line_number, key);
    return -1;
}

int config_load(const char *path, app_config_t *config)
{
    FILE *fp;
    char line[256];
    unsigned int line_number = 0;

    config_set_defaults(config);

    fp = fopen(path, "r");
    if (fp == NULL) {
        fprintf(stderr,
                "Config file %s not found. Using built-in defaults.\n",
                path);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *key;
        char *value;
        char *equals;
        char *comment;

        line_number++;

        comment = strchr(line, '#');
        if (comment != NULL)
            *comment = '\0';

        key = trim(line);
        if (*key == '\0')
            continue;

        equals = strchr(key, '=');
        if (equals == NULL) {
            fprintf(stderr, "%s:%u: missing '='\n", path, line_number);
            fclose(fp);
            return -1;
        }

        *equals = '\0';
        value = trim(equals + 1);
        key = trim(key);

        if (parse_config_key(path, line_number, key, value, config) == -1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);

    if (config->temperature_shutdown_c <= config->temperature_warning_c) {
        fprintf(stderr,
                "%s: temperature_shutdown_c must be greater than temperature_warning_c\n",
                path);
        return -1;
    }

    return 0;
}

const char *state_name(system_state_t state)
{
    switch (state) {
    case STATE_IDLE:
        return "IDLE";
    case STATE_RUNNING_FORWARD:
        return "RUNNING_FORWARD";
    case STATE_RUNNING_REVERSE:
        return "RUNNING_REVERSE";
    case STATE_STALL_FAULT:
        return "STALL_FAULT";
    case STATE_FIRE_FAULT:
        return "FIRE_FAULT";
    case STATE_THERMAL_FAULT:
        return "THERMAL_FAULT";
    default:
        return "UNKNOWN";
    }
}

const char *fault_name(fault_code_t fault)
{
    switch (fault) {
    case FAULT_NONE:
        return "NONE";
    case FAULT_STALL:
        return "STALL";
    case FAULT_FIRE:
        return "FIRE";
    case FAULT_THERMAL:
        return "THERMAL";
    default:
        return "UNKNOWN";
    }
}

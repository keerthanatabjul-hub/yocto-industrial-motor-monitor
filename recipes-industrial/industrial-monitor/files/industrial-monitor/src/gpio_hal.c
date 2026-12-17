#define _POSIX_C_SOURCE 200809L

#include "gpio_hal.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

void gpio_release(gpio_line_t *line)
{
    if (line == NULL)
        return;

    if (line->request != NULL) {
        gpiod_line_request_release(line->request);
        line->request = NULL;
    }

    if (line->chip != NULL) {
        gpiod_chip_close(line->chip);
        line->chip = NULL;
    }
}

int gpio_request_by_name(gpio_line_t *line,
                         const char *line_name,
                         enum gpiod_line_direction direction,
                         enum gpiod_line_value initial_value)
{
    int chip_index;

    memset(line, 0, sizeof(*line));
    snprintf(line->name, sizeof(line->name), "%s", line_name);

    for (chip_index = 0; chip_index < 16; chip_index++) {
        char chip_path[64];
        struct gpiod_chip *chip;
        struct gpiod_line_settings *settings = NULL;
        struct gpiod_line_config *line_config = NULL;
        struct gpiod_request_config *request_config = NULL;
        struct gpiod_line_request *request = NULL;
        int offset;
        unsigned int offset_u;

        snprintf(chip_path, sizeof(chip_path), "/dev/gpiochip%d", chip_index);

        chip = gpiod_chip_open(chip_path);
        if (chip == NULL)
            continue;

        offset = gpiod_chip_get_line_offset_from_name(chip, line_name);
        if (offset < 0) {
            gpiod_chip_close(chip);
            continue;
        }

        offset_u = (unsigned int)offset;

        settings = gpiod_line_settings_new();
        line_config = gpiod_line_config_new();
        request_config = gpiod_request_config_new();

        if (settings == NULL || line_config == NULL || request_config == NULL) {
            fprintf(stderr, "GPIO config allocation failed for %s\n", line_name);
            gpiod_line_settings_free(settings);
            gpiod_line_config_free(line_config);
            gpiod_request_config_free(request_config);
            gpiod_chip_close(chip);
            return -1;
        }

        gpiod_line_settings_set_direction(settings, direction);

        if (direction == GPIOD_LINE_DIRECTION_OUTPUT) {
            gpiod_line_settings_set_output_value(settings, initial_value);
        }

        if (gpiod_line_config_add_line_settings(line_config,
                                                &offset_u,
                                                1,
                                                settings) == -1) {
            fprintf(stderr, "GPIO line config failed for %s: %s\n",
                    line_name, strerror(errno));
            gpiod_line_settings_free(settings);
            gpiod_line_config_free(line_config);
            gpiod_request_config_free(request_config);
            gpiod_chip_close(chip);
            return -1;
        }

        gpiod_request_config_set_consumer(request_config, "industrial-monitor");

        request = gpiod_chip_request_lines(chip, request_config, line_config);

        gpiod_line_settings_free(settings);
        gpiod_line_config_free(line_config);
        gpiod_request_config_free(request_config);

        if (request == NULL) {
            fprintf(stderr, "Failed to request GPIO %s: %s\n",
                    line_name, strerror(errno));
            gpiod_chip_close(chip);
            return -1;
        }

        line->chip = chip;
        line->request = request;
        line->offset = offset_u;

        printf("GPIO %-8s -> %s offset %u\n", line_name, chip_path, offset_u);
        return 0;
    }

    fprintf(stderr,
            "GPIO line '%s' was not found. Run: gpioinfo | grep P8_\n",
            line_name);
    return -1;
}

int gpio_set(gpio_line_t *line, int value)
{
    enum gpiod_line_value gpio_value;

    gpio_value = value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE;

    if (gpiod_line_request_set_value(line->request,
                                     line->offset,
                                     gpio_value) == -1) {
        fprintf(stderr, "Failed to set GPIO %s: %s\n",
                line->name, strerror(errno));
        return -1;
    }

    return 0;
}

int gpio_get(gpio_line_t *line)
{
    enum gpiod_line_value value;

    value = gpiod_line_request_get_value(line->request, line->offset);
    if (value == GPIOD_LINE_VALUE_ERROR) {
        fprintf(stderr, "Failed to read GPIO %s: %s\n",
                line->name, strerror(errno));
        return -1;
    }

    return value == GPIOD_LINE_VALUE_ACTIVE ? 1 : 0;
}

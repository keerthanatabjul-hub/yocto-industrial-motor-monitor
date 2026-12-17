#ifndef GPIO_HAL_H
#define GPIO_HAL_H

#include <gpiod.h>

#define GPIO_NAME_LEN 32

typedef struct {
    char name[GPIO_NAME_LEN];
    struct gpiod_chip *chip;
    struct gpiod_line_request *request;
    unsigned int offset;
} gpio_line_t;

int gpio_request_by_name(gpio_line_t *line,
                         const char *line_name,
                         enum gpiod_line_direction direction,
                         enum gpiod_line_value initial_value);
int gpio_set(gpio_line_t *line, int value);
int gpio_get(gpio_line_t *line);
void gpio_release(gpio_line_t *line);

#endif

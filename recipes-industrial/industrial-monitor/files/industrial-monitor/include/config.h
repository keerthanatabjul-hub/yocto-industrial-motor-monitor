#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define CONFIG_FILE_PATH "/etc/industrial-monitor.conf"
#define LOG_FILE_PATH    "/var/log/industrial-monitor.log"

typedef enum {
    STATE_IDLE = 0,
    STATE_RUNNING_FORWARD,
    STATE_RUNNING_REVERSE,
    STATE_STALL_FAULT,
    STATE_FIRE_FAULT,
    STATE_THERMAL_FAULT
} system_state_t;

typedef enum {
    FAULT_NONE    = 0,
    FAULT_STALL   = 1,
    FAULT_FIRE    = 2,
    FAULT_THERMAL = 3
} fault_code_t;

typedef struct {
    /* GPIO line names. Confirm with: gpioinfo | grep -E "P8_|P9_" */
    char motor_in1_name[32];      /* P8_12 -> L298N IN1 */
    char motor_in2_name[32];      /* P8_14 -> L298N IN2 */
    char ir_sensor_name[32];      /* P8_16 -> IR sensor digital output */
    char flame_sensor_name[32];   /* P8_17 -> flame sensor digital output */

    /* Local indication outputs */
    int alert_outputs_enable;
    int buzzer_enable;
    char red_led_name[32];        /* P8_18 -> red fault LED */
    char green_led_name[32];      /* P8_26 -> green running LED */
    char buzzer_name[32];         /* P9_12 -> active buzzer module */

    /* LM35 temperature monitor through BBB ADC */
    int temperature_enable;
    char lm35_iio_device[128];    /* usually /sys/bus/iio/devices/iio:device0 */
    int lm35_adc_channel;         /* P9_39 = AIN0 */
    int lm35_adc_reference_mv;    /* BBB ADC full-scale is 1800 mV */
    int lm35_adc_max_raw;         /* 12-bit ADC = 4095 */
    long temperature_sample_period_ms;
    int temperature_warning_c;
    int temperature_shutdown_c;

    /* EEPROM: AT24Cxx on I2C2, address 0x50 */
    char eeprom_device[64];
    uint16_t eeprom_i2c_address;
    uint16_t eeprom_boot_count_addr;
    uint16_t eeprom_stall_count_addr;
    uint16_t eeprom_fire_count_addr;
    uint16_t eeprom_thermal_count_addr;
    uint16_t eeprom_last_fault_addr;

    /* Safety configuration loaded from /etc/industrial-monitor.conf */
    int flame_active_level;
    long stall_timeout_ms;
    long direction_change_delay_ms;
    int minimum_rpm;
    int maximum_rpm;
} app_config_t;

void config_set_defaults(app_config_t *config);
int config_load(const char *path, app_config_t *config);
const char *state_name(system_state_t state);
const char *fault_name(fault_code_t fault);

#endif

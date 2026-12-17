#define _POSIX_C_SOURCE 200809L

#include "alert_manager.h"
#include "config.h"
#include "eeprom_storage.h"
#include "logger.h"
#include "motor_control.h"
#include "safety_manager.h"
#include "temperature_monitor.h"

#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static volatile sig_atomic_t keep_running = 1;

static app_config_t config;
static motor_controller_t motor;
static safety_manager_t safety;
static eeprom_storage_t storage;
static temperature_monitor_t temperature;
static alert_manager_t alert;

static void signal_handler(int signo)
{
    (void)signo;
    keep_running = 0;
}

static void print_help(void)
{
    printf("\nCommands:\n");
    printf("  start / forward  - run motor forward\n");
    printf("  reverse          - run motor reverse\n");
    printf("  stop             - stop motor\n");
    printf("  status           - show motor, sensor, temperature, alert, config and EEPROM status\n");
    printf("  faults           - show stored fault counters\n");
    printf("  reset            - clear active lockout after fault removal\n");
    printf("  clear-faults     - clear EEPROM fault history\n");
    printf("  help             - show this menu\n");
    printf("  quit / exit      - stop motor and exit\n\n");
}

static void print_faults(void)
{
    printf("boot=%u stall=%u fire=%u thermal=%u last_fault=%s(%u)\n",
           storage.counters.boot_count,
           storage.counters.stall_count,
           storage.counters.fire_count,
           storage.counters.thermal_count,
           fault_name((fault_code_t)storage.counters.last_fault),
           storage.counters.last_fault);
}

static void handle_command(char *command)
{
    command[strcspn(command, "\r\n")] = '\0';

    if (strcmp(command, "start") == 0 || strcmp(command, "forward") == 0) {
        motor_forward(&motor,
                      &config,
                      safety_get_ir_value(&safety),
                      safety_monotonic_ms());
    } else if (strcmp(command, "reverse") == 0) {
        motor_reverse(&motor,
                      &config,
                      safety_get_ir_value(&safety),
                      safety_monotonic_ms());
    } else if (strcmp(command, "stop") == 0) {
        motor_stop(&motor);
        alert_manager_update(&alert,
                             motor.state,
                             temperature.status,
                             safety_monotonic_ms());
    } else if (strcmp(command, "status") == 0) {
        safety_print_status(&safety, &motor, &storage, &temperature, &config);
    } else if (strcmp(command, "faults") == 0) {
        print_faults();
    } else if (strcmp(command, "reset") == 0) {
        safety_reset_lockout(&safety, &motor, &temperature, &alert, &config);
    } else if (strcmp(command, "clear-faults") == 0) {
        if (eeprom_clear_fault_history(&storage, &config) == 0)
            printf("Stored fault history cleared.\n");
    } else if (strcmp(command, "help") == 0) {
        print_help();
    } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
        keep_running = 0;
    } else if (command[0] != '\0') {
        printf("Unknown command: %s\n", command);
        print_help();
    }
}

static int hardware_init(void)
{
    if (config_load(CONFIG_FILE_PATH, &config) == -1)
        return -1;

    if (motor_init(&motor, &config) == -1)
        return -1;

    if (safety_manager_init(&safety, &config, &motor) == -1)
        return -1;

    if (temperature_monitor_init(&temperature, &config) == -1)
        return -1;

    if (alert_manager_init(&alert, &config) == -1)
        return -1;

    if (eeprom_storage_init(&storage, &config) == -1)
        return -1;

    return 0;
}

static void cleanup(void)
{
    alert_manager_cleanup(&alert);
    motor_cleanup(&motor);
    eeprom_storage_close(&storage);
    safety_manager_cleanup(&safety);
}

int main(void)
{
    struct pollfd input_poll = {
        .fd = STDIN_FILENO,
        .events = POLLIN
    };
    char command[128];

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    if (hardware_init() == -1) {
        cleanup();
        return EXIT_FAILURE;
    }

    log_event("SYSTEM_BOOT boot_count=%u", storage.counters.boot_count);

    printf("\nYocto-Based Closed-Loop Motor Control, Stall Detection, Thermal Monitoring, Persistent Fault Logging and Automatic Safety Shutdown System\n");
    printf("Motor is initially OFF. Configuration loaded from %s\n", CONFIG_FILE_PATH);
    print_help();

    while (keep_running) {
        int poll_result;

        safety_process(&safety, &motor, &storage, &temperature, &alert, &config);

        poll_result = poll(&input_poll, 1, 100);
        if (poll_result < 0) {
            if (errno == EINTR)
                continue;
            perror("poll");
            break;
        }

        if (poll_result > 0 && (input_poll.revents & POLLIN)) {
            if (fgets(command, sizeof(command), stdin) == NULL) {
                keep_running = 0;
                break;
            }
            handle_command(command);
        }
    }

    log_event("SYSTEM_SHUTDOWN");
    cleanup();
    printf("Industrial monitor stopped safely. Motor, LED and buzzer outputs are OFF.\n");
    return EXIT_SUCCESS;
}

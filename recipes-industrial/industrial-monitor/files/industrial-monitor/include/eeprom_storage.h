#ifndef EEPROM_STORAGE_H
#define EEPROM_STORAGE_H

#include "config.h"

#include <stdint.h>

typedef struct {
    uint8_t boot_count;
    uint8_t stall_count;
    uint8_t fire_count;
    uint8_t thermal_count;
    uint8_t last_fault;
} fault_counters_t;

typedef struct {
    int fd;
    fault_counters_t counters;
} eeprom_storage_t;

int eeprom_storage_init(eeprom_storage_t *storage, const app_config_t *config);
void eeprom_storage_close(eeprom_storage_t *storage);
int eeprom_save_fault(eeprom_storage_t *storage,
                      const app_config_t *config,
                      fault_code_t fault);
int eeprom_clear_fault_history(eeprom_storage_t *storage,
                               const app_config_t *config);

#endif

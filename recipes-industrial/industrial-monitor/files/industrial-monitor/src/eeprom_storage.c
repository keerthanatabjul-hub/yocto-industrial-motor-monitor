#define _POSIX_C_SOURCE 200809L

#include "eeprom_storage.h"
#include "logger.h"

#include <errno.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

static void sleep_ms(long delay_ms)
{
    struct timespec req;

    if (delay_ms <= 0)
        return;

    req.tv_sec = delay_ms / 1000;
    req.tv_nsec = (delay_ms % 1000) * 1000000L;

    while (nanosleep(&req, &req) == -1) {
        /* retry if interrupted */
    }
}

static int eeprom_read_byte(eeprom_storage_t *storage,
                            const app_config_t *config,
                            uint16_t mem_addr,
                            uint8_t *value)
{
    uint8_t addr_buf[2];
    struct i2c_msg msgs[2];
    struct i2c_rdwr_ioctl_data data;

    addr_buf[0] = (uint8_t)(mem_addr >> 8);
    addr_buf[1] = (uint8_t)(mem_addr & 0xFF);

    msgs[0].addr = config->eeprom_i2c_address;
    msgs[0].flags = 0;
    msgs[0].len = 2;
    msgs[0].buf = addr_buf;

    msgs[1].addr = config->eeprom_i2c_address;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = 1;
    msgs[1].buf = value;

    data.msgs = msgs;
    data.nmsgs = 2;

    int ret = ioctl(storage->fd, I2C_RDWR, &data);

if (ret != 2) {
    fprintf(stderr,
            "EEPROM read failed at 0x%04x: ret=%d errno=%d (%s)\n",
            mem_addr, ret, errno, strerror(errno));
    return -1;
}

    return 0;
}

static int eeprom_write_byte(eeprom_storage_t *storage,
                             const app_config_t *config,
                             uint16_t mem_addr,
                             uint8_t value)
{
    uint8_t buf[3];
    struct i2c_msg msg;
    struct i2c_rdwr_ioctl_data data;

    buf[0] = (uint8_t)(mem_addr >> 8);
    buf[1] = (uint8_t)(mem_addr & 0xFF);
    buf[2] = value;

    msg.addr = config->eeprom_i2c_address;
    msg.flags = 0;
    msg.len = sizeof(buf);
    msg.buf = buf;

    data.msgs = &msg;
    data.nmsgs = 1;

    int ret = ioctl(storage->fd, I2C_RDWR, &data);

if (ret != 1) {
    fprintf(stderr,
            "EEPROM write failed at 0x%04x: ret=%d errno=%d (%s)\n",
            mem_addr, ret, errno, strerror(errno));
    return -1;
}

    /* AT24Cxx EEPROM needs write-cycle delay. */
    sleep_ms(6);
    return 0;
}

static uint8_t increment_u8(uint8_t value)
{
    return (uint8_t)(value + 1U);
}

int eeprom_storage_init(eeprom_storage_t *storage, const app_config_t *config)
{
    memset(storage, 0, sizeof(*storage));
    storage->fd = -1;

    storage->fd = open(config->eeprom_device, O_RDWR);
    if (storage->fd == -1) {
        fprintf(stderr, "Unable to open %s: %s\n",
                config->eeprom_device, strerror(errno));
        return -1;
    }

    if (eeprom_read_byte(storage, config,
                         config->eeprom_boot_count_addr,
                         &storage->counters.boot_count) == -1 ||
        eeprom_read_byte(storage, config,
                         config->eeprom_stall_count_addr,
                         &storage->counters.stall_count) == -1 ||
        eeprom_read_byte(storage, config,
                         config->eeprom_fire_count_addr,
                         &storage->counters.fire_count) == -1 ||
        eeprom_read_byte(storage, config,
                         config->eeprom_thermal_count_addr,
                         &storage->counters.thermal_count) == -1 ||
        eeprom_read_byte(storage, config,
                         config->eeprom_last_fault_addr,
                         &storage->counters.last_fault) == -1) {
        close(storage->fd);
        storage->fd = -1;
        return -1;
    }

    storage->counters.boot_count = increment_u8(storage->counters.boot_count);
    if (eeprom_write_byte(storage, config,
                          config->eeprom_boot_count_addr,
                          storage->counters.boot_count) == -1) {
        close(storage->fd);
        storage->fd = -1;
        return -1;
    }

    log_event("EEPROM_INIT boot=%u stall=%u fire=%u thermal=%u last_fault=%u",
              storage->counters.boot_count,
              storage->counters.stall_count,
              storage->counters.fire_count,
              storage->counters.thermal_count,
              storage->counters.last_fault);

    return 0;
}

void eeprom_storage_close(eeprom_storage_t *storage)
{
    if (storage != NULL && storage->fd != -1) {
        close(storage->fd);
        storage->fd = -1;
    }
}

int eeprom_save_fault(eeprom_storage_t *storage,
                      const app_config_t *config,
                      fault_code_t fault)
{
    if (fault == FAULT_STALL) {
        storage->counters.stall_count = increment_u8(storage->counters.stall_count);
        if (eeprom_write_byte(storage, config,
                              config->eeprom_stall_count_addr,
                              storage->counters.stall_count) == -1) {
            return -1;
        }
    } else if (fault == FAULT_FIRE) {
        storage->counters.fire_count = increment_u8(storage->counters.fire_count);
        if (eeprom_write_byte(storage, config,
                              config->eeprom_fire_count_addr,
                              storage->counters.fire_count) == -1) {
            return -1;
        }
    } else if (fault == FAULT_THERMAL) {
        storage->counters.thermal_count = increment_u8(storage->counters.thermal_count);
        if (eeprom_write_byte(storage, config,
                              config->eeprom_thermal_count_addr,
                              storage->counters.thermal_count) == -1) {
            return -1;
        }
    }

    storage->counters.last_fault = (uint8_t)fault;
    if (eeprom_write_byte(storage, config,
                          config->eeprom_last_fault_addr,
                          storage->counters.last_fault) == -1) {
        return -1;
    }

    log_event("EEPROM_FAULT_SAVE fault=%s stall=%u fire=%u thermal=%u last_fault=%u",
              fault_name(fault),
              storage->counters.stall_count,
              storage->counters.fire_count,
              storage->counters.thermal_count,
              storage->counters.last_fault);

    return 0;
}

int eeprom_clear_fault_history(eeprom_storage_t *storage,
                               const app_config_t *config)
{
    storage->counters.stall_count = 0;
    storage->counters.fire_count = 0;
    storage->counters.thermal_count = 0;
    storage->counters.last_fault = FAULT_NONE;

    if (eeprom_write_byte(storage, config,
                          config->eeprom_stall_count_addr, 0) == -1 ||
        eeprom_write_byte(storage, config,
                          config->eeprom_fire_count_addr, 0) == -1 ||
        eeprom_write_byte(storage, config,
                          config->eeprom_thermal_count_addr, 0) == -1 ||
        eeprom_write_byte(storage, config,
                          config->eeprom_last_fault_addr, FAULT_NONE) == -1) {
        return -1;
    }

    log_event("EEPROM_FAULT_HISTORY_CLEARED");
    return 0;
}

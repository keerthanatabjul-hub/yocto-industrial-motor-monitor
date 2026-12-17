CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -Wpedantic -std=c11
override CPPFLAGS += -I$(CURDIR)/include
LDLIBS += -lgpiod
SYSTEMD_DIR ?= /lib/systemd/system

TARGET = industrial-monitor
SRCS = src/main.c \
       src/config.c \
       src/gpio_hal.c \
       src/motor_control.c \
       src/safety_manager.c \
       src/eeprom_storage.c \
       src/temperature_monitor.c \
       src/alert_manager.c \
       src/logger.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

install: all
	install -d $(DESTDIR)/usr/bin
	install -m 0755 $(TARGET) $(DESTDIR)/usr/bin/$(TARGET)
	install -d $(DESTDIR)/etc
	install -m 0644 industrial-monitor.conf $(DESTDIR)/etc/industrial-monitor.conf
	install -d $(DESTDIR)$(SYSTEMD_DIR)
	install -m 0644 systemd/industrial-monitor.service $(DESTDIR)$(SYSTEMD_DIR)/industrial-monitor.service

uninstall:
	rm -f $(DESTDIR)/usr/bin/$(TARGET)
	rm -f $(DESTDIR)/etc/industrial-monitor.conf
	rm -f $(DESTDIR)$(SYSTEMD_DIR)/industrial-monitor.service

clean:
	rm -f $(TARGET) $(OBJS)

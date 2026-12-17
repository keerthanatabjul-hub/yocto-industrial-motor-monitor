# Yocto-Based Closed-Loop Motor Control, Stall Detection, Thermal Monitoring, Persistent Fault Logging and Automatic Safety Shutdown System

## Hardware

- BeagleBone Black running custom Yocto image
- L298N motor driver
- TT DC motor
- IR sensor on P8_16 for movement/stall feedback
- Flame sensor on P8_17 for emergency shutdown
- LM35 temperature sensor on P9_39 / AIN0
- Red LED on P8_18 for fault indication
- Green LED on P8_26 for running indication
- Active buzzer module on P9_12 for audible fault indication
- AT24Cxx EEPROM on I2C2: P9_19=SCL, P9_20=SDA, address 0x50
- Motor control: P8_12 -> L298N IN1, P8_14 -> L298N IN2

MPU6050 is intentionally excluded because it was tested but not stable in this version.

## Important electrical warnings

- BeagleBone Black GPIO is 3.3 V only. Do not feed 5 V into GPIO pins.
- BeagleBone Black analog inputs are 1.8 V maximum. Do not connect 3.3 V or 5 V directly to AIN pins.
- Connect LM35 OUT to P9_39/AIN0 only. Connect LM35 VCC to 3.3 V and GND to GND/AGND.
- Use current-limiting resistors for LEDs, typically 330 ohm to 1 k ohm.
- Prefer an active buzzer module or transistor driver. Do not overload BeagleBone GPIO with a high-current buzzer.

## Software architecture

```text
include/ and src/
  main.c                 command handling and main loop
  config.c               reads /etc/industrial-monitor.conf
  gpio_hal.c             libgpiod GPIO abstraction
  motor_control.c        forward, reverse, stop, fault lockout
  safety_manager.c       IR stall, flame shutdown, thermal shutdown
  temperature_monitor.c  LM35 ADC reading and temperature thresholds
  alert_manager.c        red LED, green LED and buzzer output logic
  eeprom_storage.c       boot/fault counters using AT24Cxx EEPROM
  logger.c               appends events to /var/log/industrial-monitor.log
```

## Pin mapping

```text
P8_12 -> L298N IN1
P8_14 -> L298N IN2
P8_16 -> IR sensor digital output
P8_17 -> Flame sensor digital output
P8_18 -> Red fault LED
P8_26 -> Green running LED
P9_12 -> Active buzzer module
P9_39 -> LM35 OUT / AIN0
P9_19 -> EEPROM SCL / I2C2
P9_20 -> EEPROM SDA / I2C2
```

## Build on BeagleBone

Use this only if your Yocto image contains gcc, make and libgpiod development headers.

```sh
make clean
make
cp industrial-monitor.conf /etc/industrial-monitor.conf
./industrial-monitor
```

## Commands inside application

```text
forward
reverse
stop
status
faults
reset
clear-faults
help
quit
```

## LED and buzzer behavior

```text
IDLE              -> Green OFF, Red OFF, Buzzer OFF
RUNNING_FORWARD   -> Green ON,  Red OFF, Buzzer OFF
RUNNING_REVERSE   -> Green ON,  Red OFF, Buzzer OFF
STALL_FAULT       -> Green OFF, Red ON,  Buzzer slow beep
FIRE_FAULT        -> Green OFF, Red fast blink, Buzzer ON
THERMAL_FAULT     -> Green OFF, Red ON,  Buzzer fast beep
TEMP_WARNING      -> Red slow blink, motor still allowed
```

## LM35 temperature logic

The code reads:

```text
/sys/bus/iio/devices/iio:device0/in_voltage0_raw
```

Formula used:

```text
millivolts = raw * 1800 / 4095
temperature_c = millivolts / 10
```

Default thresholds:

```text
warning  = 60 deg C
shutdown = 75 deg C
```

If temperature reaches shutdown limit, the application stops the motor, enters `THERMAL_FAULT`, stores the fault in EEPROM, and enables LED/buzzer alert.

## Important checks

```sh
gpioinfo | grep -E "P8_|P9_"
ls -l /sys/bus/iio/devices/iio:device0/in_voltage0_raw
cat /sys/bus/iio/devices/iio:device0/in_voltage0_raw
ls -l /dev/i2c-2
i2cdetect -y 2
tail -f /var/log/industrial-monitor.log
```

If LED and buzzer are not connected yet, edit:

```sh
vi /etc/industrial-monitor.conf
```

and set:

```ini
alert_outputs_enable=0
```

If LM35/ADC path is not ready yet, set:

```ini
temperature_enable=0
```

## Test flow

1. Run `status` and confirm flame status is SAFE.
2. Confirm LM35 temperature is displayed.
3. Run `forward` and confirm motor rotates and green LED turns ON.
4. Keep IR sensor output changing while motor runs; no stall fault should occur.
5. Stop IR change for more than `stall_timeout_ms`; motor should stop, red LED should turn ON, buzzer should beep, and `STALL_FAULT` should lock the system.
6. Run `reset` only after clearing the problem.
7. Trigger flame input; motor should stop immediately and `FIRE_FAULT` should lock the system.
8. Raise LM35 temperature above shutdown threshold or temporarily lower `temperature_shutdown_c` in config for safe testing; motor should stop with `THERMAL_FAULT`.
9. Restart the application and confirm EEPROM boot/fault counters persist.

## Yocto integration

Copy `yocto/meta-industrial-monitor` into your Poky workspace, then:

```sh
cd ~/yocto-bbb
bitbake-layers add-layer meta-industrial-monitor
bitbake industrial-monitor-image
```

Generated image path:

```text
tmp/deploy/images/beaglebone-yocto/industrial-monitor-image-beaglebone-yocto.rootfs.wic
```

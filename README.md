<div align="center">

# ⚙️ Yocto-Based Industrial Motor Monitoring & Safety System

### BeagleBone Black | Yocto Project | Embedded C | Linux | GPIO | I2C | systemd

**A Linux-based industrial motor monitoring system with motor control, stall detection, flame monitoring, temperature monitoring, fault indication, and EEPROM logging.**

![Platform](https://img.shields.io/badge/Platform-BeagleBone%20Black-orange)
![Yocto](https://img.shields.io/badge/Yocto-Scarthgap%205.0.18-blue)
![Linux](https://img.shields.io/badge/Linux-Embedded%20Linux-black)
![Language](https://img.shields.io/badge/Language-Embedded%20C-blue)
![GPIO](https://img.shields.io/badge/GPIO-libgpiod-green)
![I2C](https://img.shields.io/badge/Communication-I2C-yellow)
![Service](https://img.shields.io/badge/Service-systemd-lightgrey)

</div>

---

## 📑 Table of Contents

1. [Project Overview](#-project-overview)
2. [Project Objectives](#-project-objectives)
3. [Implemented Features](#-implemented-features)
4. [System Architecture](#-system-architecture)
5. [Working Principle](#-working-principle)
6. [Motor Control](#-motor-control)
7. [IR-Based Motor Stall Monitoring](#-ir-based-motor-stall-monitoring)
8. [Flame Detection](#-flame-detection)
9. [Temperature Monitoring Using LM35](#-temperature-monitoring-using-lm35)
10. [EEPROM Data Logging](#-eeprom-data-logging)
11. [Command-Line Interface](#-command-line-interface)
12. [LED and Buzzer Indications](#-led-and-buzzer-indications)
13. [Hardware Requirements](#-hardware-requirements)
14. [GPIO and Peripheral Pin Mapping](#-gpio-and-peripheral-pin-mapping)
15. [Electrical Safety Considerations](#-electrical-safety-considerations)
16. [Software Architecture](#-software-architecture)
17. [Project Directory Structure](#-project-directory-structure)
18. [Yocto Project Setup](#-yocto-project-setup)
19. [Build Instructions](#-build-instructions)
20. [Deploying the Image](#-deploying-the-image)
21. [Application Configuration](#-application-configuration)
22. [systemd Service](#-systemd-service)
23. [USB ECM Networking and SSH](#-usb-ecm-networking-and-ssh)
24. [Testing and Verification](#-testing-and-verification)
25. [Troubleshooting](#-troubleshooting)
26. [Tools and Technologies](#-tools-and-technologies)
27. [Screenshots and Demonstration](#-screenshots-and-demonstration)
28. [Future Enhancements](#-future-enhancements)
29. [Learning Outcomes](#-learning-outcomes)
30. [Developer](#-developer)

---

# 📌 Project Overview

The **Yocto-Based Industrial Motor Monitoring and Safety System** is an embedded Linux project developed using the BeagleBone Black platform.

The objective of this project is to control a DC motor and monitor important operating conditions such as:

- Motor operating status.
- Motor stall condition using an IR sensor.
- Flame detection using a flame sensor.
- Temperature monitoring using an LM35 sensor.
- Fault indication using red and green LEDs.
- Audible fault indication using a buzzer.
- Event and system information storage using an I2C EEPROM.

The project uses the Yocto Project to build a customized embedded Linux image for the BeagleBone Black.

The application is developed in Embedded C and uses Linux interfaces for hardware interaction.

### Main technologies

- **Yocto Project:** Custom embedded Linux image generation.
- **Embedded C:** Motor monitoring and safety application.
- **Linux GPIO:** Hardware input and output handling using libgpiod.
- **Linux IIO:** Analog temperature sensor data acquisition.
- **I2C:** EEPROM communication.
- **systemd:** Automatic application startup and service management.
- **USB ECM:** USB-based Ethernet networking.
- **Dropbear:** Lightweight SSH server.

---

# 🎯 Project Objectives

1. Build a customized Linux image for BeagleBone Black using Yocto.
2. Develop a modular Embedded C application.
3. Control a DC motor through an L298N motor driver.
4. Monitor motor stall conditions using an IR sensor.
5. Monitor flame sensor input for fire-related fault indication.
6. Monitor motor/environment temperature using an LM35 sensor.
7. Generate warning and shutdown conditions based on temperature thresholds.
8. Store relevant system information using an I2C EEPROM.
9. Indicate system conditions using LEDs and a buzzer.
10. Automatically start the monitoring application during Linux boot.
11. Configure USB Ethernet networking and SSH access.

---

# 🚀 Implemented Features

| Feature | Description | Interface |
|---|---|---|
| Motor Control | Forward, reverse and stop operations | GPIO + L298N |
| IR Monitoring | Monitor IR sensor for stall-related conditions | GPIO |
| Flame Monitoring | Monitor flame sensor input | GPIO |
| Temperature Monitoring | Read LM35 temperature data | ADC / Linux IIO |
| Temperature Warning | Warning threshold at 60°C | Application logic |
| Thermal Shutdown | Shutdown threshold at 75°C | Application logic |
| EEPROM | I2C-based storage | I2C |
| Green LED | Motor running indication | GPIO |
| Red LED | Fault indication | GPIO |
| Buzzer | Audible fault indication | GPIO |
| CLI | User commands and status information | UART / terminal |
| Automatic Startup | Start application during Linux boot | systemd |
| USB Networking | USB ECM network interface | USB / configfs |
| SSH | Remote access using Dropbear | Ethernet |

> **Implementation note:** The features above describe the project design and intended functionality. Actual hardware behavior, sensor calibration, EEPROM persistence, and fault responses must be verified on the target board before being described as validated.

---

# 🏗️ System Architecture

The system is divided into hardware, embedded Linux, and application layers.

```mermaid
flowchart TB
    A[BeagleBone Black] --> B[Yocto Embedded Linux]
    B --> C[Industrial Monitor Application]

    C --> D[Motor Control]
    C --> E[Safety Manager]
    C --> F[Temperature Monitor]
    C --> G[EEPROM Storage]
    C --> H[Logger and CLI]

    D --> I[L298N Motor Driver]
    I --> J[DC Motor]

    E --> K[IR Sensor]
    E --> L[Flame Sensor]

    F --> M[LM35 Sensor]
    G --> N[I2C EEPROM]

    C --> O[LED Indicators]
    C --> P[Buzzer]
```

### Architecture explanation

**1. Hardware layer**

Contains the motor, motor driver, sensors, EEPROM, LEDs, and buzzer.

**2. Embedded Linux layer**

The BeagleBone Black runs a customized Yocto Linux image.

**3. Hardware abstraction layer**

The GPIO, ADC, and I2C interfaces provide access to hardware peripherals.

**4. Application layer**

The Embedded C application handles motor operations, sensor monitoring, fault detection, and event logging.

**5. Service layer**

systemd manages automatic application startup and restart behavior.

---

# ⚙️ Working Principle

The application starts automatically after the embedded Linux system boots.

The general working sequence is:

1. Linux boots on the BeagleBone Black.
2. systemd starts the industrial monitoring application.
3. The application initializes its configuration and hardware interfaces.
4. The application reads sensor inputs.
5. The motor operates according to user commands.
6. The IR sensor is monitored for stall-related conditions.
7. The flame sensor is monitored for flame-related input.
8. The LM35 sensor provides temperature information through the ADC.
9. The safety manager evaluates warning and fault conditions.
10. LEDs and buzzer indicate the operating or fault condition.
11. Relevant information can be stored in EEPROM.

### Application flow

```mermaid
flowchart TD
    A[Power ON] --> B[BeagleBone Black Boot]
    B --> C[Yocto Linux Starts]
    C --> D[systemd Starts Application]
    D --> E[Initialize GPIO, IIO and I2C]
    E --> F[Read Configuration]
    F --> G[Monitor User Commands and Sensors]

    G --> H{Motor Command?}
    H -->|Forward| I[Run Motor Forward]
    H -->|Reverse| J[Run Motor Reverse]
    H -->|Stop| K[Stop Motor]

    I --> L[Monitor Safety Conditions]
    J --> L
    K --> L

    L --> M{Fault Detected?}
    M -->|No| G
    M -->|Yes| N[Stop Motor]
    N --> O[Activate LED and Buzzer]
    O --> P[Log Fault Information]
    P --> G
```

---

# 🔄 Motor Control

The DC motor is controlled using an L298N motor driver.

The BeagleBone Black GPIO pins provide control signals to the motor driver. The motor driver handles the higher-current motor supply.

### Motor control signals

| IN1 | IN2 | Motor Operation |
|---|---|---|
| HIGH | LOW | Forward |
| LOW | HIGH | Reverse |
| LOW | LOW | Stop / Coast |
| HIGH | HIGH | Driver-dependent braking behavior |

The exact stop/braking behavior depends on the L298N wiring and enable configuration.

### Motor control sequence

1. Receive a motor command.
2. Validate the command.
3. Check whether a safety fault is active.
4. Set the required motor direction signals.
5. Monitor sensor inputs while the motor is operating.
6. Stop the motor if a configured safety fault requires it.

### Direction change delay

A direction change delay of **300 ms** is configured.

This provides a delay between direction changes to avoid an immediate forward-to-reverse transition.

```text
Forward Command
      |
      v
Stop Motor
      |
      v
Wait 300 ms
      |
      v
Set Reverse Signals
      |
      v
Start Reverse Operation
```

---

# 🔍 IR-Based Motor Stall Monitoring

An IR sensor is used to monitor a motor-related condition.

The application monitors the IR sensor input and uses a configured timeout to identify a possible stall-related condition.

### Configuration

```ini
ir_stall_timeout_ms=3000
```

The configured timeout is 3000 milliseconds.

### General working principle

1. Motor starts operating.
2. IR sensor input is monitored.
3. The application evaluates the sensor condition.
4. If the expected sensor condition is not observed within the configured timeout, a stall-related fault may be raised.
5. The safety manager can stop the motor and activate the fault indication.

```mermaid
flowchart TD
    A[Motor Running] --> B[Read IR Sensor]
    B --> C{Expected Sensor Activity?}
    C -->|Yes| D[Continue Monitoring]
    C -->|No| E[Check Timeout]
    E --> F{Timeout Reached?}
    F -->|No| B
    F -->|Yes| G[Raise Stall Fault]
    G --> H[Stop Motor]
    H --> I[Red LED and Buzzer]
```

**Important:** An IR sensor alone does not necessarily measure motor RPM or prove that the motor has physically stalled. The actual detection logic depends on sensor placement, target movement, signal polarity, and the implemented application logic.

---

# 🔥 Flame Detection

A flame sensor is connected to a BeagleBone Black GPIO input.

The application monitors the sensor state and evaluates whether a flame-related input condition has occurred.

### Configuration

```ini
flame_active_level=0
```

The configured active level is LOW.

This means the application treats a LOW input as the active condition, provided the sensor output and wiring match this configuration.

### Working principle

1. Read the flame sensor GPIO.
2. Compare the input with the configured active level.
3. If the input indicates an active flame condition, raise a flame-related fault.
4. Stop the motor if required by the safety logic.
5. Activate the red LED and buzzer.
6. Record the fault information where supported.

```mermaid
flowchart TD
    A[Read Flame Sensor] --> B{Input LOW?}
    B -->|No| C[Continue Monitoring]
    B -->|Yes| D[Raise Flame Fault]
    D --> E[Stop Motor]
    E --> F[Activate Red LED]
    F --> G[Activate Buzzer]
    G --> H[Record Fault]
```

### Sensor calibration note

The flame sensor module may contain a sensitivity adjustment potentiometer.

Its response must be checked under controlled conditions. The sensor should be tested with appropriate precautions and should not be treated as a certified fire detection system.

**This project is an educational/engineering monitoring prototype, not a replacement for industrial fire detection or protection equipment.**

---

# 🌡️ Temperature Monitoring Using LM35

The LM35 temperature sensor provides an analog voltage proportional to temperature.

The sensor output is connected to the BeagleBone Black ADC input.

The Linux IIO subsystem is used to read the ADC value.

### ADC interface

```text
/sys/bus/iio/devices/iio:device0/in_voltage0_raw
```

The application reads the raw ADC value from the IIO sysfs interface.

### LM35 conversion

The LM35 output is approximately 10 mV per degree Celsius.

For the configured ADC reference:

```text
ADC Reference Voltage = 1800 mV
ADC Maximum Raw Value = 4095
```

The conversion is:

```c
millivolts = (raw * 1800) / 4095;

temperature_c = millivolts / 10;
```

### Example

Assume the ADC raw value is 2276.

```text
millivolts = (2276 * 1800) / 4095

millivolts ≈ 1000 mV

temperature = 1000 / 10

temperature ≈ 100°C
```

This is an illustrative calculation, not a measured project result.

### Temperature thresholds

| Condition | Temperature |
|---|---:|
| Normal operating range | Below 60°C |
| Temperature warning | 60°C |
| Thermal shutdown | 75°C |

### Temperature monitoring flow

```mermaid
flowchart TD
    A[Read ADC Raw Value] --> B[Convert to Millivolts]
    B --> C[Calculate Temperature]
    C --> D{Temperature >= 75°C?}
    D -->|Yes| E[Thermal Fault]
    D -->|No| F{Temperature >= 60°C?}
    F -->|Yes| G[Temperature Warning]
    F -->|No| H[Normal Condition]
    E --> I[Stop Motor and Indicate Fault]
    G --> J[Warning Indication]
    H --> K[Continue Monitoring]
```

### Sampling interval

```ini
temperature_sample_interval_ms=1000
```

The configured sampling interval is 1000 milliseconds.

**ADC safety:** The BeagleBone Black ADC input has a maximum voltage of 1.8 V. The LM35 output must be conditioned so that the ADC input never exceeds this limit.

The ADC reference, raw-value range, channel mapping, and temperature conversion must be confirmed against the actual board configuration and hardware.

---

# 💾 EEPROM Data Logging

An I2C EEPROM is used for storing system information.

The EEPROM communicates with the BeagleBone Black through the I2C interface.

### EEPROM configuration

```ini
eeprom_device=/dev/i2c-2
eeprom_address=0x50
```

### Communication details

| Parameter | Value |
|---|---|
| Interface | I2C |
| Linux device | `/dev/i2c-2` |
| EEPROM address | `0x50` |
| Device type | AT24Cxx family |

### General EEPROM operation

```mermaid
flowchart TD
    A[Application Event] --> B[Prepare Data]
    B --> C[Open I2C Device]
    C --> D[Select EEPROM Address]
    D --> E[Write Data]
    E --> F[Wait for Write Completion]
    F --> G[Read Back Data]
    G --> H[Verify Stored Information]
```

### Possible information to store

- System boot information.
- Fault information.
- Motor operating events.
- Temperature-related events.
- Error information.

The exact EEPROM record format and boot-counter persistence depend on the implementation in `eeprom_storage.c`.

### EEPROM verification

Use the following commands to inspect the I2C bus:

```bash
i2cdetect -l
```

To scan the I2C bus:

```bash
i2cdetect -y 2
```

To read EEPROM contents, use an appropriate read-only procedure for the actual EEPROM type and address layout.

**Note:** Do not assume that a displayed boot count is persistent or correctly incremented until the EEPROM write, read-back, and reboot behavior have been verified.

---

# 🖥️ Command-Line Interface

The application provides a command-line interface for interacting with the motor monitoring system.

### Supported commands

| Command | Description |
|---|---|
| `forward` | Run motor in forward direction |
| `reverse` | Run motor in reverse direction |
| `stop` | Stop the motor |
| `status` | Display system status |
| `faults` | Display fault information |
| `reset` | Reset the application/system state as implemented |
| `clear-faults` | Clear faults when clearing conditions are satisfied |
| `help` | Display available commands |
| `quit` | Exit the CLI |

### Example usage

```text
industrial-monitor> help

Available Commands:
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

### Example status output

```text
PROJECT      : Yocto-Based Motor Control, Stall, Flame, Thermal Safety and EEPROM Logging
STATE        : IDLE
IR_RAW       : 0
FLAME_RAW    : 0
```

This is an illustrative status format. Actual output depends on the application implementation and sensor readings.

### Example command sequence

```text
industrial-monitor> status

industrial-monitor> forward

industrial-monitor> status

industrial-monitor> stop

industrial-monitor> faults

industrial-monitor> quit
```

---

# 🚨 LED and Buzzer Indications

LEDs and a buzzer provide local indications of system operating conditions.

### Intended indication table

| System Condition | Green LED | Red LED | Buzzer |
|---|---|---|---|
| IDLE | OFF | OFF | OFF |
| RUNNING | ON | OFF | OFF |
| STALL_FAULT | OFF | ON | Slow beep |
| FIRE_FAULT | OFF | ON | ON |
| THERMAL_FAULT | OFF | ON | Fast beep |
| TEMP_WARNING | As configured | As configured | As configured |

The actual output behavior must be checked against the implementation in `alert_manager.c` and `safety_manager.c`.

### Fault indication principle

```mermaid
flowchart TD
    A[Safety Manager] --> B{Fault Type}
    B -->|No Fault| C[Normal LED State]
    B -->|Stall| D[Red LED + Slow Beep]
    B -->|Flame| E[Red LED + Buzzer]
    B -->|Thermal| F[Red LED + Fast Beep]
    B -->|Temperature Warning| G[Warning Indication]
```

---

# 🔌 Hardware Requirements

| Component | Purpose |
|---|---|
| BeagleBone Black | Main embedded Linux controller |
| L298N Motor Driver | DC motor control |
| DC Motor | Motor under monitoring |
| IR Sensor | Motor-related activity monitoring |
| Flame Sensor | Flame-related input monitoring |
| LM35 Temperature Sensor | Analog temperature measurement |
| AT24Cxx EEPROM | Non-volatile I2C storage |
| Red LED | Fault indication |
| Green LED | Running indication |
| Buzzer | Audible indication |
| Battery / Power Supply | Motor and system power |
| FTDI232 USB-to-UART | Serial console/debugging |
| Jumper Wires | Hardware connections |

### Hardware overview

```text
                  +----------------------+
                  |   BeagleBone Black   |
                  |                      |
                  |  Embedded Linux      |
                  |  Yocto Application   |
                  +----------+-----------+
                             |
          +------------------+------------------+
          |                  |                  |
          v                  v                  v
     L298N Driver       Sensors             I2C EEPROM
          |             |                     |
          v             +-- IR Sensor         |
       DC Motor          +-- Flame Sensor      |
                         +-- LM35 ADC          |
                                              |
          +------------------+------------------+
                             |
                             v
                    LEDs and Buzzer
```

---

# 📍 GPIO and Peripheral Pin Mapping

The following table represents the project pin mapping.

| Function | BeagleBone Black Pin | Interface |
|---|---|---|
| Motor IN1 | P8_12 | GPIO |
| Motor IN2 | P8_14 | GPIO |
| IR Sensor | P8_16 | GPIO |
| Flame Sensor | P8_17 | GPIO |
| Red LED | P8_18 | GPIO |
| Green LED | P8_26 | GPIO |
| Buzzer | P9_12 | GPIO |
| LM35 Output | P9_39 / AIN0 | ADC |
| EEPROM SDA/SCL | I2C2 | I2C |

### Important pin configuration checks

Before using the pins:

1. Verify the BeagleBone Black pin multiplexing.
2. Confirm that the selected pins are configured for the required GPIO, ADC, or I2C function.
3. Confirm the Linux GPIO chip and line mapping.
4. Confirm that the I2C bus is enabled.
5. Confirm that the ADC channel is enabled in the kernel/device tree.
6. Verify that no two peripherals are assigned to conflicting pins.

The physical header pin and Linux GPIO line number are not interchangeable. Confirm the correct mapping on the running kernel before configuring libgpiod.

---

# ⚠️ Electrical Safety Considerations

The BeagleBone Black uses 3.3 V GPIO logic and has ADC inputs with a maximum input voltage of 1.8 V.

Important precautions:

- Never apply 5 V directly to a BeagleBone Black GPIO.
- Never exceed the ADC input voltage limit.
- Use a suitable voltage divider or signal-conditioning circuit when required.
- Do not connect a DC motor directly to a GPIO.
- Use the L298N motor driver for motor current handling.
- Use current-limiting resistors for LEDs.
- Use a suitable transistor/driver circuit if the buzzer requires more current than a GPIO can provide.
- Ensure common ground where required.
- Verify the power supply voltage and polarity before connecting hardware.
- Disconnect power before changing wiring.
- Use appropriate isolation and protection for real industrial motor installations.

This prototype is not a certified industrial safety controller.

---

# 🧱 Software Architecture

The application is divided into multiple modules to improve maintainability and separation of responsibilities.

| Module | Responsibility |
|---|---|
| `main.c` | Application entry point and main control flow |
| `gpio_hal.c` | GPIO hardware abstraction |
| `motor_control.c` | Motor direction and stop control |
| `safety_manager.c` | Safety conditions and fault evaluation |
| `temperature_monitor.c` | LM35 ADC reading and temperature conversion |
| `alert_manager.c` | LED and buzzer indication |
| `eeprom_storage.c` | EEPROM access and storage |
| `logger.c` | Application logging |
| `config.c` | Configuration loading and handling |

### Module interaction

```mermaid
flowchart TD
    A[main.c] --> B[config.c]
    A --> C[motor_control.c]
    A --> D[safety_manager.c]
    A --> E[temperature_monitor.c]
    A --> F[eeprom_storage.c]
    A --> G[logger.c]

    C --> H[gpio_hal.c]
    D --> H
    D --> I[alert_manager.c]
    E --> J[Linux IIO]
    F --> K[Linux I2C]
```

### Design approach

- Keep hardware access separate from application logic.
- Use configuration values instead of hardcoding thresholds throughout the application.
- Centralize fault evaluation in the safety manager.
- Keep motor control independent from sensor-reading logic.
- Use logging to help with debugging and fault analysis.
- Use systemd for application lifecycle management.

---

# 📁 Project Directory Structure

```text
yocto-industrial-motor-monitor/
│
├── meta-industrial-monitor/
│   │
│   ├── conf/
│   │   └── layer.conf
│   │
│   ├── recipes-connectivity/
│   │   └── bbb-usb-ssh/
│   │       ├── bbb-usb-ssh_1.0.bb
│   │       └── files/
│   │           ├── setup-usb-ssh.sh
│   │           └── bbb-usb-ssh.service
│   │
│   ├── recipes-core/
│   │   └── images/
│   │       └── industrial-monitor-image.bb
│   │
│   ├── recipes-industrial/
│   │   └── industrial-monitor/
│   │       ├── industrial-monitor_1.0.bb
│   │       └── files/
│   │           └── industrial-monitor/
│   │               │
│   │               ├── include/
│   │               │   ├── alert_manager.h
│   │               │   ├── config.h
│   │               │   ├── eeprom_storage.h
│   │               │   ├── gpio_hal.h
│   │               │   ├── logger.h
│   │               │   ├── motor_control.h
│   │               │   ├── safety_manager.h
│   │               │   └── temperature_monitor.h
│   │               │
│   │               ├── src/
│   │               │   ├── alert_manager.c
│   │               │   ├── config.c
│   │               │   ├── eeprom_storage.c
│   │               │   ├── gpio_hal.c
│   │               │   ├── logger.c
│   │               │   ├── main.c
│   │               │   ├── motor_control.c
│   │               │   ├── safety_manager.c
│   │               │   └── temperature_monitor.c
│   │               │
│   │               ├── industrial-monitor.conf
│   │               ├── Makefile
│   │               ├── README.md
│   │               └── systemd/
│   │                   └── industrial-monitor.service
│   │
│   └── recipes-kernel/
│       └── linux/
│           ├── linux-yocto_%.bbappend
│           └── linux-yocto/
│               └── files/
│                   ├── 0001-am335x-enable-adc0.patch
│                   ├── lm35-adc.cfg
│                   ├── usb-configfs-gadget.cfg
│                   └── usb-gadget.cfg
│
└── docs/
    └── images/
        ├── industrial-motor-guardian-overview.png
        ├── system-architecture.png
        ├── application-status.png
        ├── motor-operation.jpg
        ├── flame-detection.jpg
        ├── lm35-temperature.png
        ├── eeprom-output.png
        ├── led-buzzer-alert.jpg
        ├── industrial-motor-guardian-hardware.png
        ├── yocto-boot.png
        ├── yocto-usb-networking.png
        └── hardware-setup.jpg
```

---

# 🐧 Yocto Project Setup

The project uses the Yocto Project with the Poky Scarthgap release.

### Development environment

| Component | Version / Platform |
|---|---|
| Host OS | Ubuntu Linux |
| Yocto Distribution | Poky |
| Yocto Release | Scarthgap |
| Yocto Version | 5.0.18 |
| Target Board | BeagleBone Black |
| Linux Kernel | 6.6.21+git |
| Application Language | Embedded C |
| Build System | BitBake |
| Init System | systemd |

### Clone Poky

```bash
git clone -b scarthgap https://git.yoctoproject.org/poky
```

Enter the Poky directory:

```bash
cd poky
```

Initialize the build environment:

```bash
source oe-init-build-env build
```

The command creates or enters the build directory and prepares the BitBake environment.

### Add the BeagleBone Black BSP layer

The BeagleBone Black BSP is provided through the appropriate Yocto/OpenEmbedded BSP layer.

For example, clone the meta-ti layer using a branch compatible with Scarthgap:

```bash
git clone -b scarthgap https://git.yoctoproject.org/meta-ti
```

The exact BSP dependencies and branch compatibility should be checked before building.

### Add the custom layer

The custom layer is:

```text
meta-industrial-monitor
```

Add it to the build configuration:

```bash
bitbake-layers add-layer ../meta-industrial-monitor
```

Add the BSP and any required dependency layers using their actual paths.

Check the available layers:

```bash
bitbake-layers show-layers
```

---

# 🛠️ Build Instructions

### Step 1: Initialize the Yocto build environment

```bash
source oe-init-build-env build
```

### Step 2: Add required layers

```bash
bitbake-layers add-layer ../meta-industrial-monitor
```

Add the required BSP and OpenEmbedded dependency layers as appropriate.

### Step 3: Configure the machine

The machine must be set to the BeagleBone Black BSP machine supported by the selected meta-ti release.

Check the BSP documentation for the exact machine identifier.

Set the machine in `conf/local.conf`:

```ini
MACHINE = "beaglebone-yocto"
```

> The machine identifier above is an example. Use the exact machine name provided by the BSP layer selected for your build.

### Step 4: Configure the image

The custom image recipe is:

```text
industrial-monitor-image.bb
```

### Step 5: Build the image

```bash
bitbake industrial-monitor-image
```

BitBake performs the following operations:

1. Parses configuration files and recipes.
2. Resolves dependencies.
3. Fetches source files.
4. Applies patches.
5. Configures and compiles software.
6. Packages application binaries.
7. Generates the final root filesystem image.

### Step 6: Locate generated images

```bash
find tmp/deploy/images -type f
```

The generated image location depends on the selected machine and image configuration.

---

# 📦 Custom Yocto Layer and Recipe Structure

The custom layer contains recipes for the application, image, USB networking, and kernel configuration.

### 1. Layer configuration

File:

```text
meta-industrial-monitor/conf/layer.conf
```

This file defines the layer's metadata, collection name, priority, and recipe search paths.

### 2. Application recipe

File:

```text
recipes-industrial/industrial-monitor/industrial-monitor_1.0.bb
```

The recipe is responsible for:

- Fetching or locating application source files.
- Compiling the Embedded C application.
- Installing the executable.
- Installing the configuration file.
- Installing the systemd service.
- Declaring runtime dependencies.

### 3. Image recipe

File:

```text
recipes-core/images/industrial-monitor-image.bb
```

The image recipe includes the application and required packages.

Example image recipe structure:

```bitbake
SUMMARY = "Industrial Motor Monitoring Image"
DESCRIPTION = "Custom Yocto image for BeagleBone Black motor monitoring"
LICENSE = "MIT"

inherit core-image

IMAGE_INSTALL:append = " \
    industrial-monitor \
    libgpiod \
    libgpiod-tools \
    i2c-tools \
"

IMAGE_FEATURES += "ssh-server-dropbear debug-tweaks"
```

**Production note:** `debug-tweaks` is intended for development convenience. Review and remove development-oriented settings before creating a production image.

### 4. Kernel append recipe

File:

```text
recipes-kernel/linux/linux-yocto_%.bbappend
```

The append recipe adds kernel configuration fragments and patches to the selected Linux kernel recipe.

The project includes:

- ADC configuration fragment.
- USB configfs gadget configuration fragment.
- ADC device-tree patch.

Example files:

```text
0001-am335x-enable-adc0.patch
lm35-adc.cfg
usb-configfs-gadget.cfg
usb-gadget.cfg
```

The actual files included in a recipe are determined by its `SRC_URI`.

**Important:** The presence of `usb-gadget.cfg` in the layer does not automatically mean it is applied. Verify the `.bbappend` `SRC_URI` and the final kernel configuration. The listed append configuration includes `usb-configfs-gadget.cfg`, `lm35-adc.cfg`, and the ADC patch.

---

# ⚙️ Application Configuration

The application configuration file is:

```text
industrial-monitor.conf
```

The following values describe the project's configured operating parameters.

```ini
# Motor monitoring configuration

ir_stall_timeout_ms=3000

direction_change_delay_ms=300

# Flame sensor configuration
flame_active_level=0

# Temperature monitoring
temperature_warning_c=60
temperature_shutdown_c=75
temperature_sample_interval_ms=1000

# ADC configuration
adc_reference_mv=1800
adc_max_raw=4095

# EEPROM configuration
eeprom_device=/dev/i2c-2
eeprom_address=0x50

# Future RPM-related configuration
minimum_rpm=300
maximum_rpm=1800
```

### Configuration explanation

| Parameter | Value | Purpose |
|---|---:|---|
| `ir_stall_timeout_ms` | 3000 | IR monitoring timeout |
| `direction_change_delay_ms` | 300 | Delay between direction changes |
| `flame_active_level` | 0 | Active-low flame sensor configuration |
| `temperature_warning_c` | 60 | Temperature warning threshold |
| `temperature_shutdown_c` | 75 | Thermal shutdown threshold |
| `temperature_sample_interval_ms` | 1000 | Temperature sampling interval |
| `adc_reference_mv` | 1800 | Configured ADC reference |
| `adc_max_raw` | 4095 | Configured ADC maximum raw value |
| `eeprom_device` | `/dev/i2c-2` | EEPROM I2C device |
| `eeprom_address` | `0x50` | EEPROM I2C address |
| `minimum_rpm` | 300 | Reserved for future RPM enhancement |
| `maximum_rpm` | 1800 | Reserved for future RPM enhancement |

**RPM note:** The minimum and maximum RPM values are reserved configuration values for a possible future enhancement. They do not establish that RPM feedback or closed-loop speed control is currently implemented.

---

# 🔁 systemd Service

The industrial monitoring application is configured to run as a systemd service.

Service file:

```text
systemd/industrial-monitor.service
```

Example service configuration:

```ini
[Unit]
Description=Industrial Motor Monitoring Application
After=multi-user.target

[Service]
ExecStart=/usr/bin/industrial-monitor
Restart=on-failure
RestartSec=2
User=root

[Install]
WantedBy=multi-user.target
```

### Service explanation

| Parameter | Description |
|---|---|
| `Description` | Identifies the service |
| `After` | Defines service startup ordering |
| `ExecStart` | Application executable |
| `Restart=on-failure` | Restarts the service after failure |
| `RestartSec=2` | Waits two seconds before restart |
| `User=root` | Runs the service with root privileges |
| `WantedBy` | Enables startup through the selected target |

### Useful systemd commands

Check service status:

```bash
systemctl status industrial-monitor
```

Start the service:

```bash
systemctl start industrial-monitor
```

Stop the service:

```bash
systemctl stop industrial-monitor
```

Restart the service:

```bash
systemctl restart industrial-monitor
```

Enable automatic startup:

```bash
systemctl enable industrial-monitor
```

Disable automatic startup:

```bash
systemctl disable industrial-monitor
```

View service logs:

```bash
journalctl -u industrial-monitor
```

Follow logs continuously:

```bash
journalctl -u industrial-monitor -f
```

---

# 🌐 USB ECM Networking and SSH

The project includes USB Ethernet networking support using the USB ECM gadget interface.

The intended USB network interface is:

```text
usb0
```

### Intended network configuration

| Device | IP Address |
|---|---|
| BeagleBone Black | `192.168.7.2/24` |
| Host computer | `192.168.7.1/24` |

The addresses must be configured and verified on both the BeagleBone Black and the host computer.

### USB networking setup script

File:

```text
setup-usb-ssh.sh
```

The script is intended to configure the USB networking and SSH-related setup.

### USB networking service

File:

```text
bbb-usb-ssh.service
```

The service is configured as a one-shot service.

Example service structure:

```ini
[Unit]
Description=BeagleBone Black USB Networking Setup
After=multi-user.target

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/usr/bin/setup-usb-ssh.sh

[Install]
WantedBy=multi-user.target
```

### Check USB network interface

```bash
ip addr show usb0
```

### Check network connectivity

From the host computer:

```bash
ping 192.168.7.2
```

### SSH access

If Dropbear is running and the network is configured:

```bash
ssh root@192.168.7.2
```

### Verify SSH service

```bash
systemctl status dropbear
```

The exact service name can vary with the image configuration.

### Verify USB service

```bash
systemctl status bbb-usb-ssh
```

**Note:** USB ECM operation depends on the kernel gadget configuration, configfs setup, USB cable, host network configuration, and the setup script. Verify all these components on the target board.

---

# 🧪 Testing and Verification

The following is a verification checklist for testing the project.

It is not a claim that every test has already passed.

| Test ID | Test Scenario | Expected Result |
|---|---|---|
| TC01 | Power ON the board | Linux boots successfully |
| TC02 | Application startup | systemd starts application |
| TC03 | Execute `status` | Application displays status |
| TC04 | Execute `forward` | Motor runs forward |
| TC05 | Execute `reverse` | Motor runs in reverse |
| TC06 | Execute `stop` | Motor stops |
| TC07 | Trigger IR monitoring condition | Stall-related logic responds as configured |
| TC08 | Activate flame sensor | Flame-related fault logic responds |
| TC09 | Increase temperature to warning range | Temperature warning is generated |
| TC10 | Increase temperature to shutdown threshold | Thermal fault logic is triggered |
| TC11 | Check red LED | Fault indication works |
| TC12 | Check green LED | Running indication works |
| TC13 | Check buzzer | Configured audible indication works |
| TC14 | Read EEPROM | EEPROM communication works |
| TC15 | Store and read back EEPROM data | Data integrity is verified |
| TC16 | Reboot the board | Application starts automatically |
| TC17 | Check USB ECM | `usb0` interface is configured |
| TC18 | Check SSH | Remote login works |

### Recommended verification commands

Check the application:

```bash
systemctl status industrial-monitor
```

Check application logs:

```bash
journalctl -u industrial-monitor -f
```

Check GPIO tools:

```bash
gpiodetect
```

List GPIO lines:

```bash
gpioinfo
```

Check I2C buses:

```bash
i2cdetect -l
```

Check ADC devices:

```bash
ls /sys/bus/iio/devices/
```

Read ADC raw value:

```bash
cat /sys/bus/iio/devices/iio:device0/in_voltage0_raw
```

Check USB network:

```bash
ip addr show
```

---

# 🛠️ Troubleshooting

### 1. Application does not start

Check service status:

```bash
systemctl status industrial-monitor
```

Inspect logs:

```bash
journalctl -u industrial-monitor -n 100
```

Check whether the executable exists:

```bash
ls -l /usr/bin/industrial-monitor
```

### 2. GPIO access problem

Check available GPIO chips:

```bash
gpiodetect
```

Check GPIO lines:

```bash
gpioinfo
```

Verify pin multiplexing, line offsets, permissions, and whether another process has already requested the GPIO line.

### 3. ADC device is unavailable

Check IIO devices:

```bash
ls /sys/bus/iio/devices/
```

Check the ADC raw-value file:

```bash
ls /sys/bus/iio/devices/iio:device0/
```

Verify the device-tree configuration, kernel configuration, ADC pin mapping, and voltage range.

### 4. EEPROM is not detected

Check the I2C bus:

```bash
i2cdetect -l
```

Scan the expected bus:

```bash
i2cdetect -y 2
```

Verify:

- EEPROM power supply.
- SDA and SCL connections.
- Pull-up resistors.
- I2C bus enablement.
- Correct EEPROM address.
- Correct device path.

### 5. Flame sensor is not responding reliably

Check:

- Sensor power supply.
- Output signal polarity.
- GPIO pin configuration.
- Sensor sensitivity potentiometer.
- Sensor placement.
- Active-level configuration.

Do not rely on the flame sensor for real fire protection without proper validation and a certified safety system.

### 6. Temperature readings are incorrect

Check:

- LM35 wiring.
- ADC input voltage.
- ADC reference voltage.
- ADC raw-value range.
- IIO channel configuration.
- Sensor calibration.
- Conversion formula.

### 7. USB networking is unavailable

Check:

```bash
ip link show
```

Check the service:

```bash
systemctl status bbb-usb-ssh
```

Check the kernel gadget configuration and inspect the setup script logs.

---

# 🧰 Tools and Technologies

| Category | Technology |
|---|---|
| Target Hardware | BeagleBone Black |
| Host OS | Ubuntu Linux |
| Embedded OS | Yocto Embedded Linux |
| Yocto Release | Scarthgap |
| Build System | BitBake |
| Programming Language | Embedded C |
| Kernel | Linux 6.6.21+git |
| GPIO | libgpiod |
| ADC | Linux IIO |
| Communication | I2C |
| Storage | AT24Cxx EEPROM |
| Motor Driver | L298N |
| Init System | systemd |
| Remote Access | Dropbear SSH |
| USB Networking | USB ECM / configfs |
| Debugging | FTDI232 USB-to-UART |
| Build Tool | Make |

---

# 📸 Screenshots and Demonstration

Add actual screenshots and photographs to the `docs/images/` directory in the repository.

The following sections use example paths. Images will display after the corresponding files are uploaded with matching names.

<details>
<summary><strong>1. Overall Project Architecture</strong></summary>

![Industrial Motor Monitoring Overview](docs/images/industrial-motor-guardian-overview.png)

</details>

<details>
<summary><strong>2. System Architecture</strong></summary>

![System Architecture](docs/images/system-architecture.png)

</details>

<details>
<summary><strong>3. Application Status</strong></summary>

![Application Status](docs/images/application-status.png)

</details>

<details>
<summary><strong>4. Motor Operation</strong></summary>

![Motor Operation](docs/images/motor-operation.jpg)

</details>

<details>
<summary><strong>5. Flame Sensor Monitoring</strong></summary>

![Flame Detection](docs/images/flame-detection.jpg)

</details>

<details>
<summary><strong>6. LM35 Temperature Monitoring</strong></summary>

![Temperature Monitoring](docs/images/lm35-temperature.png)

</details>

<details>
<summary><strong>7. EEPROM Output</strong></summary>

![EEPROM Output](docs/images/eeprom-output.png)

</details>

<details>
<summary><strong>8. LED and Buzzer Indication</strong></summary>

![LED and Buzzer](docs/images/led-buzzer-alert.jpg)

</details>

<details>
<summary><strong>9. Complete Hardware Setup</strong></summary>

![Industrial Motor Hardware](docs/images/industrial-motor-guardian-hardware.png)

</details>

<details>
<summary><strong>10. Yocto Linux Boot</strong></summary>

![Yocto Boot](docs/images/yocto-boot.png)

</details>

<details>
<summary><strong>11. USB Networking</strong></summary>

![USB Networking](docs/images/yocto-usb-networking.png)

</details>

<details>
<summary><strong>12. Hardware Connections</strong></summary>

![Hardware Setup](docs/images/hardware-setup.jpg)

</details>

---

# 🎥 Project Demonstration

A project demonstration video can be added here after uploading it to a video hosting service.

**Demonstration sequence:**

1. BeagleBone Black power-on.
2. Yocto Linux boot.
3. Automatic application startup.
4. Motor forward and reverse operation.
5. IR sensor monitoring.
6. Flame sensor input monitoring.
7. LM35 temperature monitoring.
8. LED and buzzer fault indication.
9. EEPROM communication.
10. USB ECM networking and SSH access.

**Video link:** Add the actual demonstration URL here.

---

# 🔮 Future Enhancements

The following enhancements can extend the project:

1. Add an encoder-based RPM measurement system.
2. Implement actual RPM feedback and speed monitoring.
3. Add closed-loop motor speed control.
4. Add MQTT-based remote monitoring.
5. Develop a web dashboard for motor status.
6. Add a historical fault log viewer.
7. Add secure remote configuration.
8. Add watchdog-based application recovery.
9. Improve EEPROM wear management and event record integrity.
10. Add a more robust sensor calibration mechanism.
11. Add industrial-grade isolation and protection circuits.
12. Add automated hardware-in-the-loop testing.

---

# 🎓 Learning Outcomes

This project provides practical experience in:

- Embedded Linux development.
- Yocto Project and BitBake.
- Custom Yocto layer creation.
- BitBake recipe development.
- Linux kernel configuration.
- Device-tree configuration.
- Embedded C application development.
- Linux GPIO access using libgpiod.
- Linux IIO subsystem and ADC access.
- I2C communication and EEPROM storage.
- systemd service configuration.
- USB gadget networking.
- Dropbear SSH configuration.
- Modular software architecture.
- Hardware-software integration.
- Embedded system debugging and troubleshooting.

---

# 👨‍💻 Developer

**Tabjul Laxmi Keerthana**

Embedded Software Engineer

### Technical Interests

- Embedded C / C++
- Embedded Linux
- Yocto Project
- Linux Kernel
- Device Drivers
- ARM-based Microcontrollers
- RTOS
- GPIO, ADC, I2C, SPI and UART
- Hardware-Software Integration
- Embedded System Testing and Automation

### GitHub

[GitHub Profile](https://github.com/keerthanatabjul-hub)

### Project Repository

[Yocto Industrial Motor Monitor](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor)

---

<div align="center">

### ⚙️ Built with Embedded C, Yocto Linux and BeagleBone Black

**Industrial Motor Monitoring | Embedded Linux | Hardware Integration**

</div>

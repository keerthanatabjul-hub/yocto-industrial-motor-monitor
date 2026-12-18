# ⚙️ Yocto-Based Industrial Motor Monitoring & Safety System

\<p align="center">
&#x20; \<img width="1060" alt="Yocto-Based Industrial Motor Monitoring and Safety System Banner" src="[https://github.com/user-attachments/assets/fc8ef1b7-cb7e-491f-b405-5ff9202eae0d](https://github.com/user-attachments/assets/fc8ef1b7-cb7e-491f-b405-5ff9202eae0d)" />
\</p>

\<p align="center">   \<strong>BeagleBone Black | Yocto Project | Embedded C | Embedded Linux | GPIO | I2C | systemd\</strong> \</p>

\<p align="center">   A Linux-based industrial motor monitoring prototype featuring motor control, stall-related monitoring, flame detection, temperature monitoring, fault indication, and EEPROM data logging. \</p>

\<p align="center">   \<img src="[https://img.shields.io/badge/Platform-BeagleBone%20Black-orange](https://img.shields.io/badge/Platform-BeagleBone%20Black-orange)" alt="Platform" />   \<img src="[https://img.shields.io/badge/Yocto-Scarthgap%205.0.18-blue](https://img.shields.io/badge/Yocto-Scarthgap%205.0.18-blue)" alt="Yocto" />   \<img src="[https://img.shields.io/badge/Linux-Embedded%20Linux-black](https://img.shields.io/badge/Linux-Embedded%20Linux-black)" alt="Linux" />   \<img src="[https://img.shields.io/badge/Language-Embedded%20C-blue](https://img.shields.io/badge/Language-Embedded%20C-blue)" alt="Language" />   \<img src="[https://img.shields.io/badge/GPIO-libgpiod-green](https://img.shields.io/badge/GPIO-libgpiod-green)" alt="GPIO" />   \<img src="[https://img.shields.io/badge/Communication-I2C-yellow](https://img.shields.io/badge/Communication-I2C-yellow)" alt="I2C" />   \<img src="[https://img.shields.io/badge/Service-systemd-lightgrey](https://img.shields.io/badge/Service-systemd-lightgrey)" alt="systemd" /> \</p>

---

## 📑 Table of Contents

1. [Project Overview](#-project-overview)
2. [Project Objectives](#-project-objectives)
3. [Feature Summary](#-feature-summary)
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
17. [Source Code Navigation](#-source-code-navigation)
18. [Project Directory Structure](#-project-directory-structure)
19. [Yocto Project Setup](#-yocto-project-setup)
20. [Build Instructions](#-build-instructions)
21. [Deploying the Image](#-deploying-the-image)
22. [Custom Yocto Layer and Recipe Structure](#-custom-yocto-layer-and-recipe-structure)
23. [Application Configuration](#-application-configuration)
24. [systemd Service](#-systemd-service)
25. [USB ECM Networking and SSH](#-usb-ecm-networking-and-ssh)
26. [Testing and Verification](#-testing-and-verification)
27. [Troubleshooting](#-troubleshooting)
28. [Tools and Technologies](#-tools-and-technologies)
29. [Screenshots and Demonstration](#-screenshots-and-demonstration)
30. [Video Demonstration](#-video-demonstration)
31. [Future Enhancements](#-future-enhancements)
32. [Learning Outcomes](#-learning-outcomes)
33. [Developer](#-developer)

---

## 📌 Project Overview

The **Yocto-Based Industrial Motor Monitoring and Safety System** is an Embedded Linux project developed using the BeagleBone Black platform.

The objective is to control a DC motor and monitor important operating conditions such as:

- Motor operating status.
- Motor-related activity and stall conditions using an IR sensor.
- Flame sensor input.
- Temperature monitoring using an LM35 sensor.
- Fault indication using red and green LEDs.
- Audible fault indication using a buzzer.
- System information and event storage using an I2C EEPROM.

The project uses the Yocto Project to build a customized Embedded Linux image for the BeagleBone Black.

The monitoring application is developed in Embedded C and uses Linux interfaces for hardware interaction.

### 🖼️ Project Visual Representation

\<p align="center">
&#x20; \<img width="1100" alt="Industrial Motor Guardian - Smart Safety System" src="[https://github.com/user-attachments/assets/384288cf-da0d-408f-84a7-bd12bfa9ed59](https://github.com/user-attachments/assets/384288cf-da0d-408f-84a7-bd12bfa9ed59)" />
\</p>

\<p align="center">
&#x20; \<em>Overall project representation showing the BeagleBone Black, motor driver, DC motor, sensors, monitoring application, and safety indication components.\</em>
\</p>

### Main Technologies

- **Yocto Project:** Custom Embedded Linux image generation.
- **Embedded C:** Motor monitoring and safety application.
- **Linux GPIO:** Hardware input and output using libgpiod.
- **Linux IIO:** Analog temperature sensor data acquisition.
- **I2C:** EEPROM communication.
- **systemd:** Automatic application startup and service management.
- **USB ECM:** USB-based Ethernet networking.
- **Dropbear:** Lightweight SSH server.

---

## 🎯 Project Objectives

1. Build a customized Linux image for BeagleBone Black using Yocto.
2. Develop a modular Embedded C application.
3. Control a DC motor through an L298N motor driver.
4. Monitor motor-related activity using an IR sensor.
5. Monitor flame sensor input for flame-related fault indication.
6. Monitor temperature using an LM35 sensor.
7. Generate warning and shutdown conditions based on configured temperature thresholds.
8. Store relevant system information using an I2C EEPROM.
9. Indicate system conditions using LEDs and a buzzer.
10. Automatically start the monitoring application during Linux boot.
11. Configure USB Ethernet networking and SSH access.

---

## 🚀 Feature Summary

| Feature                | Description                                    | Interface         |
| ---------------------- | ---------------------------------------------- | ----------------- |
| Motor Control          | Forward, reverse and stop operations           | GPIO + L298N      |
| IR Monitoring          | Monitor IR sensor for stall-related conditions | GPIO              |
| Flame Monitoring       | Monitor flame sensor input                     | GPIO              |
| Temperature Monitoring | Read LM35 temperature data                     | ADC / Linux IIO   |
| Temperature Warning    | Configured warning threshold at 60°C           | Application logic |
| Thermal Shutdown       | Configured shutdown threshold at 75°C          | Application logic |
| EEPROM                 | I2C-based storage                              | I2C               |
| Green LED              | Running indication                             | GPIO              |
| Red LED                | Fault indication                               | GPIO              |
| Buzzer                 | Audible fault indication                       | GPIO              |
| CLI                    | User commands and status information           | Terminal          |
| Automatic Startup      | Application startup during Linux boot          | systemd           |
| USB Networking         | USB ECM network interface                      | USB / configfs    |
| SSH                    | Remote access using Dropbear                   | Ethernet          |

> **Implementation note:** This table describes the project's design and configured functionality. Actual hardware behavior, sensor calibration, EEPROM persistence, and fault responses should be verified on the target board before being described as validated.

---

## 🏗️ System Architecture

The system is divided into hardware, Embedded Linux, hardware abstraction, application, and service layers.

### System Architecture Diagram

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

### 🖼️ Detailed Architecture Figure

\<p align="center">
&#x20; \<img width="1100" alt="Industrial Motor System Architecture" src="[https://github.com/user-attachments/assets/2e750cad-33d9-4340-b08b-fdb81b55b03d](https://github.com/user-attachments/assets/2e750cad-33d9-4340-b08b-fdb81b55b03d)" />
\</p>

\<p align="center">
&#x20; \<em>Detailed architecture showing hardware interfaces, Embedded Linux application modules, motor control, monitoring, and safety components.\</em>
\</p>

### Architecture Explanation

**1. Hardware Layer**

Contains the motor, motor driver, sensors, EEPROM, LEDs, and buzzer.

**2. Embedded Linux Layer**

The BeagleBone Black runs a customized Yocto Linux image.

**3. Hardware Abstraction Layer**

GPIO, ADC, and I2C interfaces provide access to hardware peripherals.

**4. Application Layer**

The Embedded C application handles motor operations, sensor monitoring, fault evaluation, and event logging.

**5. Service Layer**

systemd manages automatic application startup and service lifecycle.

---

## ⚙️ Working Principle

The application is designed to start automatically after Embedded Linux boots.

The general working sequence is:

1. Linux boots on the BeagleBone Black.
2. systemd starts the industrial monitoring application.
3. The application initializes configuration and hardware interfaces.
4. The application reads sensor inputs.
5. The motor operates according to user commands.
6. The IR sensor is monitored for stall-related conditions.
7. The flame sensor is monitored for flame-related input.
8. The LM35 sensor provides temperature information through the ADC.
9. The safety manager evaluates warning and fault conditions.
10. LEDs and the buzzer indicate operating or fault conditions.
11. Relevant information can be stored in EEPROM.

### Application Flow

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

## 🔄 Motor Control

The DC motor is controlled using an L298N motor driver.

The BeagleBone Black GPIO pins provide control signals to the motor driver. The motor driver handles the higher-current motor supply.

### Motor Control Signals

| IN1  | IN2  | Motor Operation                   |
| ---- | ---- | --------------------------------- |
| HIGH | LOW  | Forward                           |
| LOW  | HIGH | Reverse                           |
| LOW  | LOW  | Stop / Coast                      |
| HIGH | HIGH | Driver-dependent braking behavior |

The exact stop/braking behavior depends on the L298N wiring and enable configuration.

### Motor Control Sequence

1. Receive a motor command.
2. Validate the command.
3. Check whether a safety fault is active.
4. Set the required motor direction signals.
5. Monitor sensor inputs while the motor is operating.
6. Stop the motor if a configured safety fault requires it.

### Direction Change Delay

A direction change delay of **300 ms** is configured.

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

## 🔍 IR-Based Motor Stall Monitoring

An IR sensor is used to monitor a motor-related condition.

The application monitors the IR sensor input and uses a configured timeout to identify a possible stall-related condition.

### Configuration

```ini
ir_stall_timeout_ms=3000
```

The configured timeout is 3000 milliseconds.

### General Working Principle

1. Motor starts operating.
2. IR sensor input is monitored.
3. The application evaluates the sensor condition.
4. If the expected sensor condition is not observed within the configured timeout, a stall-related fault may be raised.
5. The safety manager can stop the motor and activate fault indication.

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

**Important:** An IR sensor alone does not necessarily measure motor RPM or prove that the motor has physically stalled. The actual detection logic depends on sensor placement, target movement, signal polarity, and implemented application logic.

---

## 🔥 Flame Detection

A flame sensor is connected to a BeagleBone Black GPIO input.

The application monitors the sensor state and evaluates whether a flame-related input condition has occurred.

### Configuration

```ini
flame_active_level=0
```

The configured active level is LOW.

This means the application treats a LOW input as the active condition, provided the sensor output and wiring match this configuration.

### Working Principle

1. Read the flame sensor GPIO.
2. Compare the input with the configured active level.
3. If the input indicates an active flame condition, raise a flame-related fault.
4. Stop the motor if required by the safety logic.
5. Activate the red LED and buzzer.
6. Record fault information where supported.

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

### Sensor Calibration Note

The flame sensor module may contain a sensitivity adjustment potentiometer.

Its response must be checked under controlled conditions. The sensor should not be treated as a certified fire detection system.

**This project is an educational/engineering monitoring prototype, not a replacement for industrial fire detection or protection equipment.**

---

## 🌡️ Temperature Monitoring Using LM35

The LM35 temperature sensor provides an analog voltage proportional to temperature.

The sensor output is connected to the BeagleBone Black ADC input.

The Linux IIO subsystem is used to read the ADC value.

### ADC Interface

```text
/sys/bus/iio/devices/iio:device0/in_voltage0_raw
```

The application reads the raw ADC value from the IIO sysfs interface.

### LM35 Conversion

The LM35 output is approximately 10 mV per degree Celsius.

For the configured ADC parameters:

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

### Temperature Thresholds

| Condition              | Temperature |
| ---------------------- | ----------: |
| Normal operating range |  Below 60°C |
| Temperature warning    |        60°C |
| Thermal shutdown       |        75°C |

### Temperature Monitoring Flow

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

### Sampling Interval

```ini
temperature_sample_interval_ms=1000
```

The configured sampling interval is 1000 milliseconds.

**ADC safety:** The BeagleBone Black ADC input has a maximum input voltage of 1.8 V. The LM35 output must be conditioned so that the ADC input never exceeds this limit.

The ADC reference, raw-value range, channel mapping, and temperature conversion must be confirmed against the actual board configuration and hardware.

---

## 💾 EEPROM Data Logging

An I2C EEPROM is used for storing system information.

The EEPROM communicates with the BeagleBone Black through the I2C interface.

### EEPROM Configuration

```ini
eeprom_device=/dev/i2c-2
eeprom_address=0x50
```

### Communication Details

| Parameter      | Value          |
| -------------- | -------------- |
| Interface      | I2C            |
| Linux device   | `/dev/i2c-2`   |
| EEPROM address | `0x50`         |
| Device type    | AT24Cxx family |

### General EEPROM Operation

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

### Possible Information to Store

- System boot information.
- Fault information.
- Motor operating events.
- Temperature-related events.
- Error information.

The exact EEPROM record format and boot-counter persistence depend on the implementation in `eeprom_storage.c`.

### EEPROM Verification

Inspect available I2C buses:

```bash
i2cdetect -l
```

Scan the expected bus:

```bash
i2cdetect -y 2
```

To demonstrate persistence, write a known value, read it back, reboot the board, and read it again.

**Note:** Do not assume that a displayed boot count is persistent until EEPROM write, read-back, and reboot behavior have been verified.

---

## 🖥️ Command-Line Interface

The application provides a command-line interface for interacting with the motor monitoring system.

### Supported Commands

| Command        | Description                                         |
| -------------- | --------------------------------------------------- |
| `forward`      | Run motor in forward direction                      |
| `reverse`      | Run motor in reverse direction                      |
| `stop`         | Stop the motor                                      |
| `status`       | Display system status                               |
| `faults`       | Display fault information                           |
| `reset`        | Reset application/system state as implemented       |
| `clear-faults` | Clear faults when clearing conditions are satisfied |
| `help`         | Display available commands                          |
| `quit`         | Exit the CLI                                        |

### Example Usage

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

### Example Status Output

```text
PROJECT      : Yocto-Based Motor Monitoring
STATE        : IDLE
IR_RAW       : 0
FLAME_RAW    : 0
```

This is an illustrative status format. Actual output depends on application implementation and sensor readings.

### Example Command Sequence

```text
industrial-monitor> status

industrial-monitor> forward

industrial-monitor> status

industrial-monitor> stop

industrial-monitor> faults

industrial-monitor> quit
```

---

## 🚨 LED and Buzzer Indications

LEDs and a buzzer provide local indications of system operating conditions.

### Intended Indication Table

| System Condition | Green LED     | Red LED       | Buzzer        |
| ---------------- | ------------- | ------------- | ------------- |
| IDLE             | OFF           | OFF           | OFF           |
| RUNNING          | ON            | OFF           | OFF           |
| STALL_FAULT      | OFF           | ON            | Slow beep     |
| FIRE_FAULT       | OFF           | ON            | ON            |
| THERMAL_FAULT    | OFF           | ON            | Fast beep     |
| TEMP_WARNING     | As configured | As configured | As configured |

The actual output behavior must be checked against `alert_manager.c` and `safety_manager.c`.

### Fault Indication Principle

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

## 🔌 Hardware Requirements

| Component               | Purpose                           |
| ----------------------- | --------------------------------- |
| BeagleBone Black        | Main Embedded Linux controller    |
| L298N Motor Driver      | DC motor control                  |
| DC Motor                | Motor under monitoring            |
| IR Sensor               | Motor-related activity monitoring |
| Flame Sensor            | Flame-related input monitoring    |
| LM35 Temperature Sensor | Analog temperature measurement    |
| AT24Cxx EEPROM          | Non-volatile I2C storage          |
| Red LED                 | Fault indication                  |
| Green LED               | Running indication                |
| Buzzer                  | Audible indication                |
| Power Supply            | Motor and system power            |
| FTDI232 USB-to-UART     | Serial console/debugging          |
| Jumper Wires            | Hardware connections              |

---

## 📍 GPIO and Peripheral Pin Mapping

The following table represents the project's configured pin mapping.

| Function       | BeagleBone Black Pin | Interface |
| -------------- | -------------------- | --------- |
| Motor IN1      | P8_12                | GPIO      |
| Motor IN2      | P8_14                | GPIO      |
| IR Sensor      | P8_16                | GPIO      |
| Flame Sensor   | P8_17                | GPIO      |
| Red LED        | P8_18                | GPIO      |
| Green LED      | P8_26                | GPIO      |
| Buzzer         | P9_12                | GPIO      |
| LM35 Output    | P9_39 / AIN0         | ADC       |
| EEPROM SDA/SCL | I2C2                 | I2C       |

### Important Pin Configuration Checks

Before using the pins:

1. Verify BeagleBone Black pin multiplexing.
2. Confirm that selected pins are configured for the required GPIO, ADC, or I2C function.
3. Confirm the Linux GPIO chip and line mapping.
4. Confirm that the I2C bus is enabled.
5. Confirm that the ADC channel is enabled in the kernel/device tree.
6. Verify that no two peripherals are assigned to conflicting pins.

The physical header pin and Linux GPIO line number are not interchangeable. Confirm the correct mapping on the running kernel before configuring libgpiod.

---

## ⚠️ Electrical Safety Considerations

The BeagleBone Black uses 3.3 V GPIO logic and has ADC inputs with a maximum input voltage of 1.8 V.

Important precautions:

- Never apply 5 V directly to a BeagleBone Black GPIO.
- Never exceed the ADC input voltage limit.
- Use a suitable voltage divider or signal-conditioning circuit when required.
- Do not connect a DC motor directly to a GPIO.
- Use the L298N motor driver for motor current handling.
- Use current-limiting resistors for LEDs.
- Use a suitable driver circuit if the buzzer requires more current than a GPIO can provide.
- Ensure common ground where required.
- Verify power supply voltage and polarity before connecting hardware.
- Disconnect power before changing wiring.
- Use appropriate isolation and protection for real industrial motor installations.

This prototype is not a certified industrial safety controller.

---

## 🧱 Software Architecture

The application is divided into multiple modules to improve maintainability and separation of responsibilities.

| Module                  | Responsibility                                |
| ----------------------- | --------------------------------------------- |
| `main.c`                | Application entry point and main control flow |
| `gpio_hal.c`            | GPIO hardware abstraction                     |
| `motor_control.c`       | Motor direction and stop control              |
| `safety_manager.c`      | Safety conditions and fault evaluation        |
| `temperature_monitor.c` | LM35 ADC reading and temperature conversion   |
| `alert_manager.c`       | LED and buzzer indication                     |
| `eeprom_storage.c`      | EEPROM access and storage                     |
| `logger.c`              | Application logging                           |
| `config.c`              | Configuration loading and handling            |

### Module Interaction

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

### Design Approach

- Keep hardware access separate from application logic.
- Use configuration values instead of hardcoding thresholds throughout the application.
- Centralize fault evaluation in the safety manager.
- Keep motor control independent from sensor-reading logic.
- Use logging to support debugging and fault analysis.
- Use systemd for application lifecycle management.

---

## 📂 Source Code Navigation

This section provides direct access to the project's Embedded C source files, header files, configuration files, and Yocto build metadata.

Click a filename to open its corresponding file in GitHub.

### 1. Embedded C Source Files

Location:

```text
meta-industrial-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/
```

| Source File                                                                                                                                                                                                                     | Description                                                                                                        |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------ |
| [main.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/main.c)                                     | Main application entry point. Coordinates initialization, command handling, monitoring, and application execution. |
| [motor_control.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/motor_control.c)                   | Handles motor forward, reverse, and stop operations using GPIO control signals.                                    |
| [gpio_hal.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/gpio_hal.c)                       | Provides the GPIO hardware abstraction layer.                                                                      |
| [safety_manager.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/safety_manager.c)           | Evaluates safety conditions and coordinates fault handling.                                                        |
| [temperature_monitor.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/temperature_monitor.c) | Reads temperature-related ADC information through Linux IIO.                                                       |
| [alert_manager.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/alert_manager.c)             | Manages LED and buzzer indications.                                                                                |
| [eeprom_storage.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/eeprom_storage.c)           | Handles I2C EEPROM communication and storage operations.                                                           |
| [logger.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/logger.c)                           | Provides application logging functionality.                                                                        |
| [config.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/src/config.c)                           | Handles application configuration loading and parameter management.                                                |

### 2. Header Files

Location:

```text
meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/
```

| Header File                                                                                                                                                                                                                         | Description                              |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------- |
| [Header directory](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/tree/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include)                            | Open the complete header directory.      |
| [alert_manager.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/alert_manager.h)             | LED and buzzer management interfaces.    |
| [config.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/config.h)                           | Configuration structures and parameters. |
| [eeprom_storage.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/eeprom_storage.h)           | EEPROM storage interfaces.               |
| [gpio_hal.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/gpio_hal.h)                       | GPIO abstraction interfaces.             |
| [logger.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/logger.h)                           | Logging interfaces.                      |
| [motor_control.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/motor_control.h)             | Motor control interfaces.                |
| [safety_manager.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/safety_manager.h)           | Safety manager and fault interfaces.     |
| [temperature_monitor.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/include/temperature_monitor.h) | Temperature monitoring interfaces.       |

### 3. Application Configuration and Build Files

| File                                                                                                                                                                                                                                          | Description                          |
| --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------ |
| [industrial-monitor.conf](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/industrial-monitor.conf)               | Runtime configuration.               |
| [Makefile](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/Makefile)                                             | Compilation rules and build targets. |
| [Application README](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/README.md)                                  | Application-level documentation.     |
| [industrial-monitor.service](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/files/industrial-monitor/systemd/industrial-monitor.service) | systemd service definition.          |

### 4. Yocto Layer and BitBake Recipes

| File                                                                                                                                                                                                       | Description                 |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------- |
| [layer.conf](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-monitor/conf/layer.conf)                                                                      | Custom layer metadata.      |
| [industrial-monitor_1.0.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-industrial/industrial-monitor/industrial-monitor_1.0.bb) | Application BitBake recipe. |
| [industrial-monitor-image.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-core/images/industrial-monitor-image.bb)               | Custom Yocto image recipe.  |
| [bbb-usb-ssh_1.0.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-monitor/recipes-connectivity/bbb-usb-ssh/bbb-usb-ssh_1.0.bb)                          | USB networking recipe.      |

### 5. USB Networking Files

| File                                                                                                                                                                                            | Description                               |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------- |
| [setup-usb-ssh.sh](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-connectivity/bbb-usb-ssh/files/setup-usb-ssh.sh)       | USB ECM networking setup script.          |
| [bbb-usb-ssh.service](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-connectivity/bbb-usb-ssh/files/bbb-usb-ssh.service) | systemd service for USB networking setup. |

### 6. Linux Kernel Configuration and Device Tree

| File                                                                                                                                                                                                                | Description                                       |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------- |
| [Linux kernel recipe directory](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/tree/main/meta-industrial-motor-monitor/recipes-kernel/linux)                                                 | Kernel append recipe and configuration files.     |
| [0001-am335x-enable-adc0.patch](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-kernel/linux/linux-yocto/files/0001-am335x-enable-adc0.patch) | Device-tree patch intended to enable ADC support. |
| [lm35-adc.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-kernel/linux/linux-yocto/files/lm35-adc.cfg)                                   | ADC-related kernel configuration fragment.        |
| [usb-configfs-gadget.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-kernel/linux/linux-yocto/files/usb-configfs-gadget.cfg)             | USB configfs gadget configuration fragment.       |
| [usb-gadget.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/meta-industrial-motor-monitor/recipes-kernel/linux/linux-yocto/files/usb-gadget.cfg)                               | Additional USB gadget configuration file.         |

> **Note:** These descriptions explain the intended responsibilities based on the project file structure. Check the source implementation and recipe contents for exact behavior. A file is not necessarily included in the final image or kernel unless the corresponding recipe references it.

---

## 📁 Project Directory Structure

```text
yocto-industrial-motor-monitor/
│
├── meta-industrial-monitor/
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
        ├── application-status.png
        ├── motor-operation.jpg
        ├── flame-detection.jpg
        ├── lm35-temperature.png
        ├── eeprom-output.png
        ├── led-buzzer-alert.jpg
        ├── industrial-motor-guardian-hardware.png
        ├── yocto-boot.png
        └── yocto-usb-networking.png
```

---

## 🐧 Yocto Project Setup

The project uses the Yocto Project with the Poky Scarthgap release.

### Development Environment

| Component            | Version / Platform |
| -------------------- | ------------------ |
| Host OS              | Ubuntu Linux       |
| Yocto Distribution   | Poky               |
| Yocto Release        | Scarthgap          |
| Yocto Version        | 5.0.18             |
| Target Board         | BeagleBone Black   |
| Linux Kernel         | 6.6.21+git         |
| Application Language | Embedded C         |
| Build System         | BitBake            |
| Init System          | systemd            |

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

### Add the BeagleBone Black BSP Layer

The BeagleBone Black BSP is provided through the appropriate Yocto/OpenEmbedded BSP layer.

For example:

```bash
git clone -b scarthgap https://git.yoctoproject.org/meta-ti
```

The exact BSP dependencies and branch compatibility should be checked before building.

### Add the Custom Layer

The custom layer is:

```text
meta-industrial-monitor
```

Add it to the build configuration:

```bash
bitbake-layers add-layer ../meta-industrial-monitor
```

Add the BSP and any required dependency layers using their actual paths.

Check available layers:

```bash
bitbake-layers show-layers
```

---

## 🛠️ Build Instructions

### Step 1: Initialize the Yocto Build Environment

```bash
source oe-init-build-env build
```

### Step 2: Add Required Layers

```bash
bitbake-layers add-layer ../meta-industrial-monitor
```

Add the required BSP and OpenEmbedded dependency layers as appropriate.

### Step 3: Configure the Machine

The machine must be set to the BeagleBone Black BSP machine supported by the selected meta-ti release.

Check the BSP documentation for the exact machine identifier.

Example:

```ini
MACHINE = "beaglebone-yocto"
```

> The machine identifier above is an example. Use the exact machine name provided by the BSP layer selected for your build.

### Step 4: Configure the Image

The custom image recipe is:

```text
industrial-monitor-image.bb
```

### Step 5: Build the Image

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

### Step 6: Locate Generated Images

```bash
find tmp/deploy/images -type f
```

The generated image location depends on the selected machine and image configuration.

---

## 📦 Deploying the Image

After a successful build, locate the generated image under:

```text
tmp/deploy/images/<machine>/
```

The exact output filename depends on the selected machine and image configuration.

### Deployment Procedure

1. Locate the generated image.
2. Identify the correct output format for BeagleBone Black.
3. Prepare the bootable SD card or supported boot media.
4. Write the image using an appropriate imaging tool.
5. Insert the media into the board.
6. Connect the required power and serial console.
7. Boot the board.
8. Verify Linux boot messages.
9. Check whether the industrial monitoring application starts.

**Important:** Confirm the image format and target device before writing. Selecting the wrong disk can erase data.

---

## 🧩 Custom Yocto Layer and Recipe Structure

The custom layer contains recipes for the application, image, USB networking, and kernel configuration.

### 1. Layer Configuration

File:

```text
meta-industrial-monitor/conf/layer.conf
```

Defines layer metadata, collection name, priority, and recipe search paths.

### 2. Application Recipe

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

### 3. Image Recipe

File:

```text
recipes-core/images/industrial-monitor-image.bb
```

Example structure:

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

### 4. Kernel Append Recipe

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

**Important:** The presence of `usb-gadget.cfg` in the layer does not automatically mean it is applied. Verify the `.bbappend` `SRC_URI` and final kernel configuration.

---

## ⚙️ Application Configuration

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

### Configuration Explanation

| Parameter                        |        Value | Purpose                               |
| -------------------------------- | -----------: | ------------------------------------- |
| `ir_stall_timeout_ms`            |         3000 | IR monitoring timeout                 |
| `direction_change_delay_ms`      |          300 | Delay between direction changes       |
| `flame_active_level`             |            0 | Active-low flame sensor configuration |
| `temperature_warning_c`          |           60 | Temperature warning threshold         |
| `temperature_shutdown_c`         |           75 | Thermal shutdown threshold            |
| `temperature_sample_interval_ms` |         1000 | Temperature sampling interval         |
| `adc_reference_mv`               |         1800 | Configured ADC reference              |
| `adc_max_raw`                    |         4095 | Configured ADC maximum raw value      |
| `eeprom_device`                  | `/dev/i2c-2` | EEPROM I2C device                     |
| `eeprom_address`                 |       `0x50` | EEPROM I2C address                    |
| `minimum_rpm`                    |          300 | Reserved for future RPM enhancement   |
| `maximum_rpm`                    |         1800 | Reserved for future RPM enhancement   |

**RPM note:** The minimum and maximum RPM values are reserved configuration values for a possible future enhancement. They do not establish that RPM feedback or closed-loop speed control is currently implemented.

---

## 🔁 systemd Service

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

### Service Explanation

| Parameter            | Description                                 |
| -------------------- | ------------------------------------------- |
| `Description`        | Identifies the service                      |
| `After`              | Defines service startup ordering            |
| `ExecStart`          | Application executable                      |
| `Restart=on-failure` | Restarts the service after failure          |
| `RestartSec=2`       | Waits two seconds before restart            |
| `User=root`          | Runs the service with root privileges       |
| `WantedBy`           | Enables startup through the selected target |

### Useful systemd Commands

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

## 🌐 USB ECM Networking and SSH

The project includes USB Ethernet networking support using the USB ECM gadget interface.

The intended USB network interface is:

```text
usb0
```

### Intended Network Configuration

| Device           | IP Address       |
| ---------------- | ---------------- |
| BeagleBone Black | `192.168.7.2/24` |
| Host computer    | `192.168.7.1/24` |

The addresses must be configured and verified on both devices.

### USB Networking Setup Script

File:

```text
setup-usb-ssh.sh
```

The script is intended to configure USB networking and SSH-related setup.

### USB Networking Service

File:

```text
bbb-usb-ssh.service
```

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

### Check USB Network Interface

```bash
ip addr show usb0
```

### Check Network Connectivity

From the host computer:

```bash
ping 192.168.7.2
```

### SSH Access

If Dropbear is running and networking is configured:

```bash
ssh root@192.168.7.2
```

### Verify SSH Service

```bash
systemctl status dropbear
```

The exact service name can vary with image configuration.

### Verify USB Service

```bash
systemctl status bbb-usb-ssh
```

**Note:** USB ECM operation depends on kernel gadget configuration, configfs setup, USB cable, host network configuration, and the setup script. Verify these components on the target board.

---

## 🧪 Testing and Verification

The following is a verification checklist for testing the project. It is not a claim that every test has already passed.

| Test ID | Test Scenario                              | Expected Result                            |
| ------- | ------------------------------------------ | ------------------------------------------ |
| TC01    | Power ON the board                         | Linux boots successfully                   |
| TC02    | Application startup                        | systemd starts application                 |
| TC03    | Execute `status`                           | Application displays status                |
| TC04    | Execute `forward`                          | Motor runs forward                         |
| TC05    | Execute `reverse`                          | Motor runs in reverse                      |
| TC06    | Execute `stop`                             | Motor stops                                |
| TC07    | Trigger IR monitoring condition            | Stall-related logic responds as configured |
| TC08    | Activate flame sensor                      | Flame-related fault logic responds         |
| TC09    | Increase temperature to warning range      | Temperature warning is generated           |
| TC10    | Increase temperature to shutdown threshold | Thermal fault logic is triggered           |
| TC11    | Check red LED                              | Fault indication works                     |
| TC12    | Check green LED                            | Running indication works                   |
| TC13    | Check buzzer                               | Configured audible indication works        |
| TC14    | Read EEPROM                                | EEPROM communication works                 |
| TC15    | Store and read back EEPROM data            | Data integrity is verified                 |
| TC16    | Reboot the board                           | Application starts automatically           |
| TC17    | Check USB ECM                              | `usb0` interface is configured             |
| TC18    | Check SSH                                  | Remote login works                         |

### Recommended Verification Commands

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

## 🛠️ Troubleshooting

### 1. Application Does Not Start

```bash
systemctl status industrial-monitor
journalctl -u industrial-monitor -n 100
ls -l /usr/bin/industrial-monitor
```

### 2. GPIO Access Problem

```bash
gpiodetect
gpioinfo
```

Verify pin multiplexing, line offsets, permissions, and whether another process has already requested the GPIO line.

### 3. ADC Device Is Unavailable

```bash
ls /sys/bus/iio/devices/
ls /sys/bus/iio/devices/iio:device0/
```

Verify device-tree configuration, kernel configuration, ADC pin mapping, and voltage range.

### 4. EEPROM Is Not Detected

```bash
i2cdetect -l
i2cdetect -y 2
```

Verify EEPROM power, SDA and SCL connections, pull-up resistors, I2C bus enablement, device address, and device path.

### 5. Flame Sensor Is Not Responding Reliably

Check:

- Sensor power supply.
- Output signal polarity.
- GPIO pin configuration.
- Sensor sensitivity potentiometer.
- Sensor placement.
- Active-level configuration.

Do not rely on the flame sensor for real fire protection without proper validation and a certified safety system.

### 6. Temperature Readings Are Incorrect

Check:

- LM35 wiring.
- ADC input voltage.
- ADC reference voltage.
- ADC raw-value range.
- IIO channel configuration.
- Sensor calibration.
- Conversion formula.

### 7. USB Networking Is Unavailable

```bash
ip link show
systemctl status bbb-usb-ssh
```

Check the kernel gadget configuration and inspect the setup script logs.

---

## 🧰 Tools and Technologies

| Category             | Technology           |
| -------------------- | -------------------- |
| Target Hardware      | BeagleBone Black     |
| Host OS              | Ubuntu Linux         |
| Embedded OS          | Yocto Embedded Linux |
| Yocto Release        | Scarthgap            |
| Build System         | BitBake              |
| Programming Language | Embedded C           |
| Kernel               | Linux 6.6.21+git     |
| GPIO                 | libgpiod             |
| ADC                  | Linux IIO            |
| Communication        | I2C                  |
| Storage              | AT24Cxx EEPROM       |
| Motor Driver         | L298N                |
| Init System          | systemd              |
| Remote Access        | Dropbear SSH         |
| USB Networking       | USB ECM / configfs   |
| Debugging            | FTDI232 USB-to-UART  |
| Build Tool           | Make                 |

---

## 📸 Screenshots and Demonstration

The following screenshots and videos demonstrate different aspects of the Industrial Motor Monitoring and Safety System.

Each section is collapsed by default. Click a heading to expand and view its screenshot or demonstration.

### 1. Application Status

\<details>
\<summary>📊 Application Status Dashboard\</summary>

\<img width="720" alt="Application Status" src="[https://github.com/user-attachments/assets/6d3271fc-0ccb-4d5d-b884-2cf98768881a](https://github.com/user-attachments/assets/6d3271fc-0ccb-4d5d-b884-2cf98768881a)" />

*Terminal output showing application startup, sensor readings, fault counters, configuration, and system status.*

\</details>

### 2. Motor Operation

\<details>
\<summary>⚙️ Motor Control and Operation\</summary>

\<img width="1080" alt="Motor Operations" src="[https://github.com/user-attachments/assets/1a181887-fc25-4cea-ab9a-d1492df48a5f](https://github.com/user-attachments/assets/1a181887-fc25-4cea-ab9a-d1492df48a5f)" />

*BeagleBone Black connected to the L298N motor driver and DC motor.*

\</details>

### 3. IR Sensor – Normal Motor Operation

\<details>
\<summary>🔍 IR Sensor Monitoring – Motor Running Normally\</summary>

#### Normal Operating Condition

In this demonstration, the DC motor is rotating while the IR sensor monitors motor-related activity.

When the expected IR sensor activity is detected within the configured monitoring period:

- The motor continues rotating.
- No stall-related fault is generated.
- The safety manager maintains the normal operating state.
- The green LED indicates normal motor operation, if configured.
- The red LED and buzzer remain inactive.

#### Hardware Demonstration

[https://github.com/user-attachments/assets/b3c381c8-c906-4d24-9280-96f617bd7420](https://github.com/user-attachments/assets/b3c381c8-c906-4d24-9280-96f617bd7420)

*IR sensor monitoring during normal motor rotation, with no stall-related fault detected.*

#### Expected Application Status

```text
Motor Status       : RUNNING
IR Sensor Status   : NORMAL
Stall Condition    : NOT DETECTED
Fault Status       : NO ERROR
Motor Operation    : CONTINUING
```

*The status above is illustrative. Replace it with actual terminal output if these exact values are not displayed by your application.*

\</details>

### 4. Flame Sensor Monitoring

\<details>
\<summary>🔥 Flame Sensor Detection\</summary>

**Flame Sensor Hardware and Status**

\<img width="889" alt="Flame Sensor" src="[https://github.com/user-attachments/assets/c3ff3a69-5c43-4ffa-8bd4-1de813eaa679](https://github.com/user-attachments/assets/c3ff3a69-5c43-4ffa-8bd4-1de813eaa679)" />

**Flame Detection Demonstration**

[▶️ Watch Flame Sensor Demonstration](https://github.com/user-attachments/assets/2fd8011b-411b-4635-8253-f41a0da7e496)

*Flame sensor hardware and application input/status output.*

\</details>

### 5. LM35 Temperature Monitoring

\<details>
\<summary>🌡️ LM35 Temperature Monitoring\</summary>

**LM35 Values – Read/Write Verification**

\<img width="273" alt="LM35 Values" src="[https://github.com/user-attachments/assets/39af721b-ffa2-4deb-917d-cd8e42587260](https://github.com/user-attachments/assets/39af721b-ffa2-4deb-917d-cd8e42587260)" />

**LM35 Hardware**

\<img width="760" alt="LM35 Hardware" src="[https://github.com/user-attachments/assets/7db3d6dd-79e9-4e62-99bf-541068577e40](https://github.com/user-attachments/assets/7db3d6dd-79e9-4e62-99bf-541068577e40)" />

*LM35 sensor wiring and terminal temperature readings.*

\</details>

### 6. EEPROM Read/Write

\<details>
\<summary>💾 I2C EEPROM Read/Write Output and Hardware\</summary>

**EEPROM Values – Read/Write Verification**

\<img width="776" alt="EEPROM Values" src="[https://github.com/user-attachments/assets/f91463b5-6408-43a2-9384-49f288d169dc](https://github.com/user-attachments/assets/f91463b5-6408-43a2-9384-49f288d169dc)" />

**EEPROM Hardware**

\<img width="1276" alt="EEPROM Hardware" src="[https://github.com/user-attachments/assets/2eba3e86-08b8-44e3-bfeb-117692d3cc91](https://github.com/user-attachments/assets/2eba3e86-08b8-44e3-bfeb-117692d3cc91)" />

*EEPROM hardware and available read/write verification evidence.*

\</details>

### 7. LED and Buzzer Indication

\<details>
\<summary>🚨 LED and Buzzer Alerts\</summary>

**Buzzer Demonstration**

[▶️ Watch Buzzer Demonstration](https://github.com/user-attachments/assets/52aa6a54-b306-4abc-99db-4d485c4c69ba)

**Green LED**

\<img width="720" alt="Green LED" src="[https://github.com/user-attachments/assets/824691f5-92eb-4799-8229-d35e6f4fe5fb](https://github.com/user-attachments/assets/824691f5-92eb-4799-8229-d35e6f4fe5fb)" />

**Red LED**

\<img width="445" alt="Red LED" src="[https://github.com/user-attachments/assets/6fa0d1c8-4858-4511-a2ee-ce40bf8c76e7](https://github.com/user-attachments/assets/6fa0d1c8-4858-4511-a2ee-ce40bf8c76e7)" />

*Red and green LED indicators and buzzer hardware.*

\</details>

### 8. Complete Hardware Setup and Connections

\<details>
\<summary>🔌 Complete Industrial Motor Hardware Setup and Wiring\</summary>

**Complete Hardware Setup**

\<img width="720" alt="Complete Hardware Setup" src="[https://github.com/user-attachments/assets/d5fb063a-6c3f-4d98-8dfd-f17e16c6f79e](https://github.com/user-attachments/assets/d5fb063a-6c3f-4d98-8dfd-f17e16c6f79e)" />

**Hardware Wiring and Peripheral Connections**

\<img width="720" alt="Hardware Connections" src="[https://github.com/user-attachments/assets/6704d377-48ae-4876-acaa-ab98f4649f94](https://github.com/user-attachments/assets/6704d377-48ae-4876-acaa-ab98f4649f94)" />

*Complete hardware arrangement and close-up view of wiring and peripheral connections. If these two images show the same view, retain only the clearer photograph.*

\</details>

### 9. Yocto Linux Boot

\<details>
\<summary>🐧 Yocto Linux Boot on BeagleBone Black\</summary>

[▶️ Watch Yocto Linux Boot Demonstration](https://github.com/user-attachments/assets/280bb0e3-f68d-4383-a296-9a465e2c1541)

*Serial console demonstration showing the customized Yocto Linux image booting on BeagleBone Black.*

\</details>

### 10. USB ECM Networking

\<details>
\<summary>🌐 USB ECM Networking\</summary>

\<img width="1032" alt="USB Networking" src="[https://github.com/user-attachments/assets/dacbcd08-0be8-47d9-8bb8-f0df7fc3e625](https://github.com/user-attachments/assets/dacbcd08-0be8-47d9-8bb8-f0df7fc3e625)" />

*Host and BeagleBone Black USB network configuration.*

\</details>

---

## 🎥 Video Demonstration

The following videos provide an end-to-end view of the project, including the Yocto Linux boot process and hardware demonstration.

### 1. Full Project Demonstration

\<details>
\<summary>▶️ Watch Full Yocto Industrial Motor Monitoring Project\</summary>

**YouTube Video**

[▶️ Watch Full Project Demonstration on YouTube](https://youtu.be/UPJE77HoSS8)

This video demonstrates the overall project and its hardware/software integration.

\</details>

### 2. Short Hardware Demonstration

\<details>
\<summary>🎬 Watch Short Project Demonstration\</summary>

[▶️ Watch Short Hardware Demonstration](https://github.com/user-attachments/assets/32f44e5d-c675-4488-abaa-1e3eedab8794)

*Short demonstration of the project hardware.*

\</details>

### Demonstration Sequence

The full demonstration is organized around the following sequence:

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

---

## 🔮 Future Enhancements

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

## 🎓 Learning Outcomes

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

## 👩‍💻 Developer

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

## 📊 Programming Languages Used



---

\<p align="center">
&#x20; \<strong>⚙️ Built with Embedded C, Yocto Linux and BeagleBone Black\</strong>
\</p>

\<p align="center">
&#x20; Industrial Motor Monitoring | Embedded Linux | Hardware Integration
\</p>

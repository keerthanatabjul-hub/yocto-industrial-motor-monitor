# 🐧⚙️ Yocto-Based Industrial Motor Monitoring & Safety System 🛡️🏭

<p align="center">
  <strong>BeagleBone Black | Yocto Project | Embedded Linux | Embedded C | GPIO | IIO | I2C | systemd</strong>
</p>

<p align="center">
  A Linux-based industrial motor monitoring prototype featuring motor control, IR-based stall monitoring, flame detection, temperature monitoring, fault indication, and EEPROM data logging.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-BeagleBone%20Black-orange" alt="Platform" />
  <img src="https://img.shields.io/badge/Yocto-Scarthgap%205.0.18-blue" alt="Yocto" />
  <img src="https://img.shields.io/badge/Linux-Embedded%20Linux-black" alt="Linux" />
  <img src="https://img.shields.io/badge/Language-Embedded%20C-blue" alt="Language" />
  <img src="https://img.shields.io/badge/GPIO-libgpiod-green" alt="GPIO" />
  <img src="https://img.shields.io/badge/Communication-I2C-yellow" alt="I2C" />
  <img src="https://img.shields.io/badge/Service-systemd-lightgrey" alt="systemd" />
</p>

---

<p align="center">
  <img width="1060" alt="Yocto-Based Industrial Motor Monitoring and Safety System Banner" src="https://github.com/user-attachments/assets/fc8ef1b7-cb7e-491f-b405-5ff9202eae0d" />
</p>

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
- Motor-related activity and stall-related conditions using an IR sensor.
- Flame sensor input.
- Temperature monitoring using an LM35 sensor.
- Fault indication using red and green LEDs.
- Audible fault indication using a buzzer.
- System information and fault-event storage using an I2C EEPROM.

The project uses the **Yocto Project** to build a customized Embedded Linux image for the BeagleBone Black.

The monitoring application is developed in **Embedded C** and uses Linux interfaces for hardware interaction.

### 🖼️ Project Visual Representation

<p align="center">
  <img width="1100" alt="Industrial Motor Guardian - Smart Safety System" src="https://github.com/user-attachments/assets/384288cf-da0d-408f-84a7-bd12bfa9ed59" />
</p>

<p align="center">
  <em>Overall project representation showing the BeagleBone Black, motor driver, DC motor, sensors, monitoring application, and safety indication components.</em>
</p>

### Main Technologies

- **Yocto Project:** Custom Embedded Linux image generation.
- **Embedded C:** Motor monitoring and safety application.
- **Linux GPIO:** Hardware input and output using libgpiod.
- **Linux IIO:** Analog temperature sensor data acquisition.
- **I2C:** EEPROM communication.
- **systemd:** Application startup and service lifecycle management.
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
8. Store relevant system and fault information using an I2C EEPROM.
9. Indicate system conditions using LEDs and a buzzer.
10. Configure automatic application startup through systemd.
11. Configure USB Ethernet networking and SSH access.

---

## 🚀 Feature Summary

| Feature | Description | Interface |
|---|---|---|
| Motor Control | Forward, reverse and stop operations | GPIO + L298N |
| IR Monitoring | Monitor IR sensor transitions for stall-related conditions | GPIO |
| Flame Monitoring | Monitor flame sensor input | GPIO |
| Temperature Monitoring | Read LM35 temperature data | ADC / Linux IIO |
| Temperature Warning | Configured warning threshold at 60°C | Application logic |
| Thermal Shutdown | Configured shutdown threshold at 75°C | Application logic |
| EEPROM | Persistent boot and fault information | I2C |
| Green LED | Running indication | GPIO |
| Red LED | Fault indication | GPIO |
| Buzzer | Audible fault indication | GPIO |
| CLI | User commands and status information | Terminal |
| Automatic Startup | Application startup through systemd | systemd |
| USB Networking | USB ECM network interface | USB / configfs |
| SSH | Remote access using Dropbear | Ethernet |

The above features represent the project's hardware and software functionality. The actual availability of each feature in a generated image depends on the corresponding recipe, kernel configuration, device-tree configuration, and image installation settings.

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

<p align="center">
  <img width="1100" alt="Industrial Motor System Architecture" src="https://github.com/user-attachments/assets/2e750cad-33d9-4340-b08b-fdb81b55b03d" />
</p>

<p align="center">
  <em>Detailed architecture showing hardware interfaces, Embedded Linux application modules, motor control, monitoring, and safety components.</em>
</p>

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

systemd manages application startup and service lifecycle.

---

## ⚙️ Working Principle

The application is packaged for startup through systemd after Embedded Linux boots.

The general application working sequence is:

1. Linux boots on the BeagleBone Black.
2. systemd attempts to start the industrial monitoring application.
3. The application initializes configuration and hardware interfaces.
4. The application reads sensor inputs.
5. The motor operates according to user commands.
6. The IR sensor is monitored for stall-related conditions.
7. The flame sensor is monitored for flame-related input.
8. The LM35 sensor provides temperature information through the ADC.
9. The safety manager evaluates warning and fault conditions.
10. LEDs and the buzzer indicate operating or fault conditions.
11. Relevant fault information is stored in EEPROM.

### Application Flow

```mermaid
flowchart TD
    A[Power ON] --> B[BeagleBone Black Boot]
    B --> C[Yocto Linux Starts]
    C --> D[systemd Starts Application]
    D --> E[Initialize GPIO, IIO and I2C]
    E --> F[Read Configuration]
    F --> G[Monitor Commands and Sensors]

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
    O --> P[Store Fault Information]
    P --> G
```

**Runtime note:** The current application reads commands from standard input. Running it manually in a terminal provides the interactive CLI. A systemd service normally does not provide an interactive terminal. The current application therefore needs a dedicated non-interactive runtime mode or another command interface before it can be considered a fully unattended background monitoring service. See the [systemd Service](#-systemd-service) section.

---

## 🔄 Motor Control

The DC motor is controlled using an L298N motor driver.

The BeagleBone Black GPIO pins provide control signals to the motor driver. The motor driver handles the higher-current motor supply.

### Motor Control Signals

| IN1 | IN2 | Motor Operation |
|---|---|---|
| HIGH | LOW | Forward |
| LOW | HIGH | Reverse |
| LOW | LOW | Stop / Coast or driver-dependent stop behavior |
| HIGH | HIGH | Driver-dependent braking behavior |

The exact stop/braking behavior depends on the L298N wiring, enable configuration, and motor-driver operating mode.

### Motor Control Sequence

1. Receive a motor command.
2. Validate the command.
3. Check whether a safety fault lockout is active.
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

The application stops the current direction before applying the opposite direction signals.

**Control limitation:** The current motor-control implementation uses GPIO direction signals. It does not implement PWM speed regulation, encoder feedback, or closed-loop RPM control.

---

## 🔍 IR-Based Motor Stall Monitoring

An IR sensor is used to monitor motor-related activity.

The application monitors the IR sensor input and uses a configured timeout to identify a possible stall-related condition.

### Configuration

```ini
stall_timeout_ms=3000
```

The configured timeout is 3000 milliseconds.

### General Working Principle

1. Motor starts operating.
2. The application records the current IR sensor state and timestamp.
3. The IR sensor input is monitored while the motor is running.
4. When the GPIO input changes, the application updates the last-transition timestamp.
5. If no GPIO transition is detected within the configured timeout, a stall-related fault is raised.
6. The safety manager stops the motor and activates fault indication.

```mermaid
flowchart TD
    A[Motor Running] --> B[Read IR Sensor]
    B --> C{GPIO State Changed?}
    C -->|Yes| D[Update Last Transition Time]
    D --> B
    C -->|No| E[Check Elapsed Time]
    E --> F{Timeout Reached?}
    F -->|No| B
    F -->|Yes| G[Raise Stall-Related Fault]
    G --> H[Stop Motor]
    H --> I[Red LED and Buzzer]
```

**Important technical distinction:**

The current implementation detects the absence of IR GPIO state transitions for the configured timeout while the motor is running.

It does not count pulses to calculate RPM, and it does not independently prove that the motor has physically stalled.

Actual detection performance depends on sensor placement, target movement, signal polarity, sensor response, and the implemented application logic.

An encoder or a properly designed pulse-counting mechanism would be required for actual RPM measurement.

---

## 🔥 Flame Detection

A flame sensor is connected to a BeagleBone Black GPIO input.

The application monitors the sensor state and evaluates whether a flame-related input condition has occurred.

### Configuration

```ini
flame_active_level=0
```

The configured active level is LOW.

This means the application treats a LOW input as the active condition, matching the configured sensor output and wiring.

### Working Principle

1. Read the flame sensor GPIO.
2. Compare the input with the configured active level.
3. If the input indicates an active flame condition, raise a flame-related fault.
4. Stop the motor.
5. Activate the red LED and buzzer.
6. Record fault information in EEPROM.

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

### Fault Priority

The current safety-manager implementation gives the flame fault the highest priority.

A flame-related input is evaluated before the thermal shutdown and IR stall-related checks.

### Sensor Calibration Note

The flame sensor module may contain a sensitivity adjustment potentiometer.

Its response should be checked under controlled conditions. The sensor should not be treated as a certified fire detection system.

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

The actual IIO device number and channel should be verified on the target board because device enumeration can vary with kernel and device-tree configuration.

### LM35 Conversion

The LM35 output scale is approximately 10 mV per degree Celsius.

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

The application uses the configured ADC reference voltage and maximum raw value to calculate the temperature.

### Example

Assume the ADC raw value is 2276.

```text
millivolts = (2276 * 1800) / 4095

millivolts ≈ 1000 mV

temperature = 1000 / 10

temperature ≈ 100°C
```

This is an illustrative calculation showing how the raw ADC value is converted into temperature.

### Temperature Thresholds

| Condition | Temperature |
|---|---:|
| Normal operating range | Below 60°C |
| Temperature warning | 60°C to below 75°C |
| Thermal shutdown | 75°C and above |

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
temperature_sample_period_ms=1000
```

The configured sampling interval is 1000 milliseconds.

### ADC and Sensor Electrical Safety

The BeagleBone Black ADC input has a maximum input voltage of 1.8 V.

The LM35 output must never exceed this limit.

The exact LM35 part number and supply voltage must be verified against its datasheet. The standard Texas Instruments LM35 specifies a 4 V to 30 V operating supply range; do not assume that a standard LM35 can be powered reliably from 3.3 V.

If the sensor is powered from a suitable higher voltage, ensure that its output is safely limited to the ADC's 1.8 V maximum under all expected conditions.

Reference: [Texas Instruments LM35 Datasheet](https://www.ti.com/lit/ds/symlink/lm35.pdf).

---

## 💾 EEPROM Data Logging

An I2C EEPROM is used for storing system information and fault counters.

The EEPROM communicates with the BeagleBone Black through the I2C interface.

### EEPROM Configuration

```ini
eeprom_device=/dev/i2c-2
eeprom_i2c_address=0x50
```

### Communication Details

| Parameter | Value |
|---|---|
| Interface | I2C |
| Linux device | `/dev/i2c-2` |
| EEPROM address | `0x50` |
| Device family | AT24Cxx-compatible EEPROM |

The exact I2C bus number and EEPROM address must be verified on the target board.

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

### Information Stored

- System boot counter.
- Stall fault counter.
- Flame fault counter.
- Thermal fault counter.
- Last fault code.

The EEPROM implementation uses byte-level read and write operations through Linux I2C device interfaces.

The current implementation uses a two-byte EEPROM memory address and a write-cycle delay. Verify that the selected EEPROM model supports this addressing format and timing.

### EEPROM Initialization Behavior

The application reads the stored counters during initialization and increments the boot counter.

EEPROM initialization is part of the application's hardware initialization. If EEPROM access fails, the current application initialization returns an error.

Therefore, the EEPROM device must be connected, enabled, and accessible for the current application startup path.

### EEPROM Verification

Inspect available I2C buses:

```bash
i2cdetect -l
```

Scan the expected bus:

```bash
i2cdetect -y 2
```

EEPROM read/write operation is demonstrated in the screenshots below. Read-back and persistence checks help demonstrate that stored information is retained as expected.

**Implementation note:** The current fault counters are stored as 8-bit values. They wrap around after reaching their maximum value. EEPROM endurance and write frequency should be considered for extended continuous operation.

---

## 🖥️ Command-Line Interface

The application provides a command-line interface for interacting with the motor monitoring system.

### Supported Commands

| Command | Description |
|---|---|
| `start` | Run motor in forward direction |
| `forward` | Run motor in forward direction |
| `reverse` | Run motor in reverse direction |
| `stop` | Stop the motor |
| `status` | Display system status |
| `faults` | Display stored fault counters |
| `reset` | Clear active fault lockout after fault removal |
| `clear-faults` | Clear EEPROM fault history |
| `help` | Display available commands |
| `quit` / `exit` | Stop the motor and exit the application |

### Example Usage

```text
Commands:
  start / forward  - run motor forward
  reverse          - run motor reverse
  stop             - stop motor
  status           - show motor, sensor, temperature, alert, config and EEPROM status
  faults           - show stored fault counters
  reset            - clear active lockout after fault removal
  clear-faults     - clear EEPROM fault history
  help             - show this menu
  quit / exit      - stop motor and exit
```

### Example Status Output

```text
PROJECT      : Yocto-Based Motor Monitoring
STATE        : IDLE
IR_RAW       : 0
FLAME_RAW    : 0
FLAME_STATUS : SAFE
TEMP_ENABLE  : 1
LM35_RAW     : 0
TEMPERATURE_C: 0.00
TEMP_STATUS  : NORMAL
BOOT_COUNT   : 1
STALL_COUNT  : 0
FIRE_COUNT   : 0
THERMAL_COUNT: 0
LAST_FAULT   : NONE
```

This illustrates the status information provided through the application CLI. The actual sensor values, counters, and system state depend on the connected hardware and application condition.

### Example Command Sequence

```text
industrial-monitor> status

industrial-monitor> forward

industrial-monitor> status

industrial-monitor> stop

industrial-monitor> faults

industrial-monitor> quit
```

### Important CLI and Service Distinction

The current `main.c` reads commands from `STDIN_FILENO` using `poll()` and `fgets()`.

Therefore:

- Running the executable manually from a terminal provides the interactive CLI.
- A normal systemd service does not provide an interactive terminal for typing commands.
- With the default systemd standard-input behavior, the application can receive EOF and exit rather than remain in a continuous monitoring loop.

For unattended monitoring, the application should be extended with a non-interactive service mode. A separate CLI, Unix-domain socket, or another controlled command interface can then be used to send motor commands to the running service.

---

## 🚨 LED and Buzzer Indications

LEDs and a buzzer provide local indications of system operating conditions.

### Intended Indication Table

| System Condition | Green LED | Red LED | Buzzer |
|---|---|---|---|
| IDLE | OFF | OFF | OFF |
| RUNNING | ON | OFF | OFF |
| STALL_FAULT | OFF | ON | Slow beep |
| FIRE_FAULT | OFF | ON | ON |
| THERMAL_FAULT | OFF | ON | Fast beep |
| TEMP_WARNING | As configured | As configured | As configured |

The indication behavior is implemented through `alert_manager.c` and coordinated with `safety_manager.c`.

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

The table represents the intended indication behavior. Actual output timing and buzzer patterns depend on the alert-manager implementation and the configured hardware.

---

## 🔌 Hardware Requirements

| Component | Purpose |
|---|---|
| BeagleBone Black | Main Embedded Linux controller |
| L298N Motor Driver | DC motor control |
| DC Motor | Motor under monitoring |
| IR Sensor | Motor-related activity monitoring |
| Flame Sensor | Flame-related input monitoring |
| LM35 Temperature Sensor | Analog temperature measurement |
| AT24Cxx EEPROM | Non-volatile I2C storage |
| Red LED | Fault indication |
| Green LED | Running indication |
| Buzzer | Audible indication |
| Power Supply | Motor and system power |
| FTDI232 USB-to-UART | Serial console/debugging |
| Jumper Wires | Hardware connections |

---

## 📍 GPIO and Peripheral Pin Mapping

The following table represents the project's configured pin mapping.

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
| EEPROM SDA/SCL | P9_20 / P9_19 | I2C |

### Important Pin Configuration Checks

Before using the pins:

1. Verify BeagleBone Black pin multiplexing.
2. Confirm that selected pins are configured for the required GPIO, ADC, or I2C function.
3. Confirm the Linux GPIO chip and line mapping.
4. Confirm that the required I2C bus is enabled.
5. Confirm that the ADC channel is enabled in the kernel/device tree.
6. Verify that no two peripherals are assigned to conflicting pins.

The physical header pin and Linux GPIO line number are not interchangeable. Confirm the correct mapping on the running kernel before configuring libgpiod.

The I2C adapter number exposed by Linux should also be verified. The configured `/dev/i2c-2` path must correspond to the physical I2C connection used by the EEPROM.

---

## ⚠️ Electrical Safety Considerations

The BeagleBone Black uses 3.3 V GPIO logic and has ADC inputs with a maximum input voltage of 1.8 V.

Important precautions:

- Never apply 5 V directly to a BeagleBone Black GPIO.
- Never exceed the ADC input voltage limit.
- Use a suitable voltage divider or signal-conditioning circuit when required.
- Power the LM35 according to the exact sensor datasheet.
- Ensure the LM35 output remains within the ADC input range.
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

| Module | Responsibility |
|---|---|
| `main.c` | Application entry point, initialization, command handling, and monitoring loop |
| `gpio_hal.c` | GPIO hardware abstraction |
| `motor_control.c` | Motor direction and stop control |
| `safety_manager.c` | Safety conditions and fault evaluation |
| `temperature_monitor.c` | LM35 ADC reading and temperature conversion |
| `alert_manager.c` | LED and buzzer indication |
| `eeprom_storage.c` | EEPROM access and storage |
| `logger.c` | Application logging |
| `config.c` | Configuration loading and handling |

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

**Repository layout note:** The custom Yocto layer is stored directly at the repository root. The repository does not contain an additional `meta-industrial-monitor/` directory.

### 1. Embedded C Source Files

Location:

```text
recipes-industrial/industrial-monitor/files/industrial-monitor/src/
```

| Source File | Description |
|---|---|
| [main.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/main.c) | Main application entry point. Coordinates initialization, command handling, monitoring, and application execution. |
| [motor_control.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/motor_control.c) | Handles motor forward, reverse, and stop operations using GPIO control signals. |
| [gpio_hal.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/gpio_hal.c) | Provides the GPIO hardware abstraction layer. |
| [safety_manager.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/safety_manager.c) | Evaluates safety conditions and coordinates fault handling. |
| [temperature_monitor.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/temperature_monitor.c) | Reads temperature-related ADC information through Linux IIO. |
| [alert_manager.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/alert_manager.c) | Manages LED and buzzer indications. |
| [eeprom_storage.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/eeprom_storage.c) | Handles I2C EEPROM communication and storage operations. |
| [logger.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/logger.c) | Provides application logging functionality. |
| [config.c](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/src/config.c) | Handles application configuration loading and parameter management. |

### 2. Header Files

Location:

```text
recipes-industrial/industrial-monitor/files/industrial-monitor/include/
```

| Header File | Description |
|---|---|
| [Header directory](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/tree/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include) | Open the complete header directory. |
| [alert_manager.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/alert_manager.h) | LED and buzzer management interfaces. |
| [config.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/config.h) | Configuration structures and parameters. |
| [eeprom_storage.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/eeprom_storage.h) | EEPROM storage interfaces. |
| [gpio_hal.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/gpio_hal.h) | GPIO abstraction interfaces. |
| [logger.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/logger.h) | Logging interfaces. |
| [motor_control.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/motor_control.h) | Motor control interfaces. |
| [safety_manager.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/safety_manager.h) | Safety manager and fault interfaces. |
| [temperature_monitor.h](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/include/temperature_monitor.h) | Temperature monitoring interfaces. |

### 3. Application Configuration and Build Files

| File | Description |
|---|---|
| [industrial-monitor.conf](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/industrial-monitor.conf) | Runtime configuration. |
| [Makefile](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/Makefile) | Compilation rules and build targets. |
| [Application README](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/README.md) | Application-level documentation. |
| [industrial-monitor.service](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/files/industrial-monitor/systemd/industrial-monitor.service) | systemd service definition. |

### 4. Yocto Layer and BitBake Recipes

| File | Description |
|---|---|
| [layer.conf](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/conf/layer.conf) | Custom layer metadata. |
| [industrial-monitor_1.0.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-industrial/industrial-monitor/industrial-monitor_1.0.bb) | Application BitBake recipe. |
| [industrial-monitor-image.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-core/images/industrial-monitor-image.bb) | Custom Yocto image recipe. |
| [bbb-usb-ssh_1.0.bb](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-connectivity/bbb-usb-ssh/bbb-usb-ssh_1.0.bb) | USB networking recipe. |

### 5. USB Networking Files

| File | Description |
|---|---|
| [setup-usb-ssh.sh](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-connectivity/bbb-usb-ssh/files/setup-usb-ssh.sh) | USB ECM networking setup script. |
| [bbb-usb-ssh.service](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-connectivity/bbb-usb-ssh/files/bbb-usb-ssh.service) | systemd service for USB networking setup. |

### 6. Linux Kernel Configuration and Device Tree

| File | Description |
|---|---|
| [Linux kernel recipe directory](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/tree/main/recipes-kernel/linux) | Kernel append recipe and configuration files. |
| [0001-am335x-enable-adc0.patch](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-kernel/linux/linux-yocto/files/0001-am335x-enable-adc0.patch) | Device-tree patch intended to enable ADC support. |
| [lm35-adc.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-kernel/linux/linux-yocto/files/lm35-adc.cfg) | ADC-related kernel configuration fragment. |
| [usb-configfs-gadget.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-kernel/linux/linux-yocto/files/usb-configfs-gadget.cfg) | USB configfs gadget configuration fragment referenced by the current kernel append. |
| [usb-gadget.cfg](https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor/blob/main/recipes-kernel/linux/linux-yocto/files/usb-gadget.cfg) | Additional USB gadget configuration file. It is present in the layer but is not currently listed in the append recipe's `SRC_URI`. |

These files represent the project's source organization and build components. Their inclusion in the final image or kernel is controlled by the corresponding recipe configuration, selected kernel provider, `SRC_URI`, and image installation settings.

---

## 📁 Project Directory Structure

The custom layer is stored directly at the repository root.

```text
yocto-industrial-motor-monitor/
│
├── README.md
│
├── conf/
│   └── layer.conf
│
├── recipes-connectivity/
│   └── bbb-usb-ssh/
│       ├── bbb-usb-ssh_1.0.bb
│       └── files/
│           ├── setup-usb-ssh.sh
│           └── bbb-usb-ssh.service
│
├── recipes-core/
│   └── images/
│       └── industrial-monitor-image.bb
│
├── recipes-industrial/
│   └── industrial-monitor/
│       ├── industrial-monitor_1.0.bb
│       └── files/
│           └── industrial-monitor/
│               ├── include/
│               │   ├── alert_manager.h
│               │   ├── config.h
│               │   ├── eeprom_storage.h
│               │   ├── gpio_hal.h
│               │   ├── logger.h
│               │   ├── motor_control.h
│               │   ├── safety_manager.h
│               │   └── temperature_monitor.h
│               │
│               ├── src/
│               │   ├── alert_manager.c
│               │   ├── config.c
│               │   ├── eeprom_storage.c
│               │   ├── gpio_hal.c
│               │   ├── logger.c
│               │   ├── main.c
│               │   ├── motor_control.c
│               │   ├── safety_manager.c
│               │   └── temperature_monitor.c
│               │
│               ├── industrial-monitor.conf
│               ├── Makefile
│               ├── README.md
│               └── systemd/
│                   └── industrial-monitor.service
│
└── recipes-kernel/
    └── linux/
        ├── linux-yocto_%.bbappend
        └── linux-yocto/
            └── files/
                ├── 0001-am335x-enable-adc0.patch
                ├── lm35-adc.cfg
                ├── usb-configfs-gadget.cfg
                └── usb-gadget.cfg
```

---

## 🐧 Yocto Project Setup

The project uses the Yocto Project with the Poky Scarthgap release.

### Development Environment

| Component | Version / Platform |
|---|---|
| Host OS | Ubuntu Linux |
| Yocto Distribution | Poky |
| Yocto Release | Scarthgap |
| Yocto Version | 5.0.18 |
| Target Board | BeagleBone Black |
| Linux Kernel | 6.6.x series; verify the exact built version on the target |
| Application Language | Embedded C |
| Build System | BitBake |
| Init System | systemd |

The kernel version should be confirmed from the actual build configuration and target using:

```bash
uname -r
```

### Install Host Dependencies

Install the packages required by the selected Yocto release and host environment. Follow the official Yocto Scarthgap host setup documentation for the complete dependency list.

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

The BeagleBone Black BSP can be provided through the appropriate Yocto/OpenEmbedded BSP layer.

For the TI BSP, clone the Scarthgap branch:

```bash
git clone -b scarthgap https://git.yoctoproject.org/meta-ti
```

The meta-ti repository contains individual layers. Add the appropriate BSP layer, such as `meta-ti-bsp`, and any required dependency layers according to its README and compatibility requirements.

Do not assume that the repository root itself is the BSP layer.

### Add the Custom Layer

The custom layer is this repository:

```text
yocto-industrial-motor-monitor
```

Clone it into the build workspace using the layer directory name:

```bash
git clone https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor.git ../meta-industrial-monitor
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

From the Poky directory:

```bash
source oe-init-build-env build
```

### Step 2: Add Required Layers

Add the custom layer:

```bash
bitbake-layers add-layer ../meta-industrial-monitor
```

Add the required BSP and OpenEmbedded dependency layers as appropriate.

Verify:

```bash
bitbake-layers show-layers
```

### Step 3: Configure the Machine

The machine must match the BeagleBone Black BSP selected for the build.

For the meta-ti BSP, the machine configuration is typically:

```ini
MACHINE = "beaglebone"
```

For the Yocto reference BSP, the machine may instead be:

```ini
MACHINE = "beaglebone-yocto"
```

**Important:** These machine names belong to different BSP configurations. Do not select one merely because it contains the words "BeagleBone Black." Confirm that the selected machine configuration exists in the BSP layer being used.

The kernel append in this repository is named:

```text
linux-yocto_%.bbappend
```

It applies only when the selected kernel recipe is `linux-yocto`.

Check the actual kernel provider:

```bash
bitbake -e virtual/kernel | grep '^PN='
```

If the selected BSP uses a different kernel recipe, such as `linux-ti-staging` or another provider, the current `linux-yocto_%.bbappend` will not automatically apply. The append filename and kernel configuration integration must match the selected kernel recipe.

### Step 4: Configure the Image

The custom image recipe is:

```text
recipes-core/images/industrial-monitor-image.bb
```

The image recipe currently installs:

- `industrial-monitor`
- `libgpiod`
- `libgpiod-tools`
- `i2c-tools`

It also enables Dropbear through the image feature configuration.

The USB networking recipe is separate. To include it in the generated image, add the package to the image installation list:

```bitbake
IMAGE_INSTALL:append = " bbb-usb-ssh"
```

The recipe must also be available through the configured layer and successfully built.

### Step 5: Build the Image

```bash
bitbake industrial-monitor-image
```

BitBake performs the following operations:

1. Parses configuration files and recipes.
2. Resolves dependencies.
3. Fetches source files.
4. Applies patches referenced by recipes.
5. Configures and compiles software.
6. Packages application binaries.
7. Generates the final root filesystem image.

### Step 6: Verify the Kernel Provider and Configuration

Check the selected kernel recipe:

```bash
bitbake -e virtual/kernel | grep '^PN='
```

Check the final kernel configuration after the relevant kernel tasks have run.

The presence of a `.cfg` file or `.bbappend` in a layer does not prove that it has been applied to the selected kernel.

### Step 7: Locate Generated Images

```bash
find tmp/deploy/images -type f
```

The generated image location depends on the selected machine, BSP, and image configuration.

---

## 📦 Deploying the Image

After a successful build, locate the generated image under the deploy directory.

Typical Yocto output location:

```text
tmp/deploy/images/<machine>/
```

The exact output filename and image format depend on the selected machine and image configuration.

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
10. Verify the GPIO, ADC, I2C, and network interfaces.

**Important:** Confirm the image format and target device before writing. Selecting the wrong disk can erase data.

---

## 🧩 Custom Yocto Layer and Recipe Structure

The custom layer contains recipes for the application, image, USB networking, and kernel configuration.

### 1. Layer Configuration

File:

```text
conf/layer.conf
```

Defines layer metadata, collection name, priority, compatibility, and recipe search paths.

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

Current image recipe structure:

```bitbake
SUMMARY = "Custom Yocto image for BeagleBone Black industrial motor monitor"
LICENSE = "MIT"

inherit core-image

IMAGE_FEATURES += "ssh-server-dropbear debug-tweaks"

IMAGE_INSTALL:append = " industrial-monitor libgpiod libgpiod-tools i2c-tools"
```

The `industrial-monitor` application and its dependencies are included through `IMAGE_INSTALL`.

The `bbb-usb-ssh` package is not currently included in this image recipe. To install the USB ECM networking service, add:

```bitbake
IMAGE_INSTALL:append = " bbb-usb-ssh"
```

**Production note:** `debug-tweaks` is intended for development convenience. Review and remove development-oriented settings before creating a production image.

### 4. Kernel Append Recipe

File:

```text
recipes-kernel/linux/linux-yocto_%.bbappend
```

The append recipe adds kernel configuration fragments and patches to the `linux-yocto` kernel recipe.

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

The current append recipe references:

```bitbake
FILESEXTRAPATHS:prepend := "${THISDIR}/linux-yocto/files:"

SRC_URI += "file://usb-configfs-gadget.cfg"
SRC_URI += "file://lm35-adc.cfg"
SRC_URI += "file://0001-am335x-enable-adc0.patch"
```

The actual files included in a recipe are determined by its `SRC_URI`.

**Important kernel configuration points:**

- The append filename must match the selected kernel recipe.
- `linux-yocto_%.bbappend` does not automatically modify a different kernel provider.
- `usb-configfs-gadget.cfg` is referenced by the current append.
- `lm35-adc.cfg` is referenced by the current append.
- `0001-am335x-enable-adc0.patch` is referenced by the current append.
- `usb-gadget.cfg` is present in the layer but is not currently listed in the append recipe's `SRC_URI`.
- The final kernel configuration must be checked to confirm that the requested options were applied.

---

## ⚙️ Application Configuration

The application configuration file is:

```text
industrial-monitor.conf
```

The following values describe the project's configured operating parameters.

```ini
# GPIO line names
motor_in1_name=P8_12
motor_in2_name=P8_14
ir_sensor_name=P8_16
flame_sensor_name=P8_17

# Local visual/audible alerts
alert_outputs_enable=1
buzzer_enable=1
red_led_name=P8_18
green_led_name=P8_26
buzzer_name=P9_12

# LM35 temperature sensor
temperature_enable=1
lm35_iio_device=/sys/bus/iio/devices/iio:device0
lm35_adc_channel=0
lm35_adc_reference_mv=1800
lm35_adc_max_raw=4095
temperature_sample_period_ms=1000
temperature_warning_c=60
temperature_shutdown_c=75

# AT24Cxx EEPROM
eeprom_device=/dev/i2c-2
eeprom_i2c_address=0x50

# Safety configuration
stall_timeout_ms=3000
direction_change_delay_ms=300

# Flame sensor configuration
flame_active_level=0

# Reserved for RPM calculation enhancement
minimum_rpm=300
maximum_rpm=1800
```

### Configuration Explanation

| Parameter | Value | Purpose |
|---|---:|---|
| `stall_timeout_ms` | 3000 | IR monitoring timeout |
| `direction_change_delay_ms` | 300 | Delay between direction changes |
| `flame_active_level` | 0 | Active-low flame sensor configuration |
| `temperature_enable` | 1 | Enable temperature monitoring |
| `temperature_warning_c` | 60 | Temperature warning threshold |
| `temperature_shutdown_c` | 75 | Thermal shutdown threshold |
| `temperature_sample_period_ms` | 1000 | Temperature sampling interval |
| `lm35_adc_reference_mv` | 1800 | Configured ADC reference |
| `lm35_adc_max_raw` | 4095 | Configured ADC maximum raw value |
| `eeprom_device` | `/dev/i2c-2` | EEPROM I2C device |
| `eeprom_i2c_address` | `0x50` | EEPROM I2C address |
| `minimum_rpm` | 300 | Reserved for future RPM enhancement |
| `maximum_rpm` | 1800 | Reserved for future RPM enhancement |

**RPM note:** The minimum and maximum RPM values are reserved configuration values for a possible future enhancement. They do not establish that RPM feedback or closed-loop speed control is currently implemented.

**Hardware note:** Verify the actual GPIO line names, IIO path, ADC channel, I2C adapter number, and sensor supply voltage on the target board.

---

## 🔁 systemd Service

The industrial monitoring application is packaged with a systemd service.

Service file:

```text
recipes-industrial/industrial-monitor/files/industrial-monitor/systemd/industrial-monitor.service
```

Current service configuration:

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

| Parameter | Description |
|---|---|
| `Description` | Identifies the service |
| `After` | Defines service startup ordering |
| `ExecStart` | Application executable |
| `Restart=on-failure` | Restarts the service after failure |
| `RestartSec=2` | Waits two seconds before restart |
| `User=root` | Runs the service with root privileges |
| `WantedBy` | Enables startup through the selected target |

`After` controls startup ordering. `WantedBy=multi-user.target` specifies the target relationship used when enabling the service.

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

### Important Runtime Consideration

The current `main.c` implementation reads user commands from standard input.

The systemd service shown above does not allocate an interactive terminal or provide a command prompt.

With the default systemd standard-input behavior, the application can receive EOF and exit instead of continuing as a background monitoring process.

Therefore, the service definition alone does not prove that continuous unattended monitoring is operational.

For a proper background service, the application should be updated to support a non-interactive mode that continues sensor monitoring without waiting for terminal input. A separate command interface can be added for remote or local motor commands.

Until that application behavior is implemented and verified, describe the current service as a systemd integration/startup configuration rather than claiming that it is a fully validated unattended monitoring daemon.

---

## 🌐 USB ECM Networking and SSH

The project includes a USB Ethernet networking implementation using the USB ECM gadget interface.

The intended USB network interface is:

```text
usb0
```

### Intended Network Configuration

| Device | IP Address |
|---|---|
| BeagleBone Black | `192.168.7.2/24` |
| Host computer | `192.168.7.1/24` |

### USB Networking Setup Script

File:

```text
recipes-connectivity/bbb-usb-ssh/files/setup-usb-ssh.sh
```

The script:

- Loads the `libcomposite` kernel module.
- Mounts configfs when required.
- Creates a USB gadget.
- Configures USB vendor/product identifiers.
- Creates an ECM network function.
- Connects the ECM function to the gadget configuration.
- Binds the gadget to an available USB device controller.
- Configures the `usb0` interface.
- Assigns the BeagleBone Black USB network address.

### USB Networking Service

File:

```text
recipes-connectivity/bbb-usb-ssh/files/bbb-usb-ssh.service
```

Current service configuration:

```ini
[Unit]
Description=BeagleBone USB SSH Network Gadget
After=sys-kernel-config.mount
Before=network.target dropbear.socket
Wants=dropbear.socket

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/usr/bin/setup-usb-ssh.sh

[Install]
WantedBy=multi-user.target
```

### Package Inclusion Requirement

The `bbb-usb-ssh` recipe is separate from the industrial-monitor application recipe.

The current image recipe does not include `bbb-usb-ssh` in `IMAGE_INSTALL`.

To install the USB networking script and service in the image, add:

```bitbake
IMAGE_INSTALL:append = " bbb-usb-ssh"
```

Then rebuild the image and verify the service installation on the target.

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

USB ECM operation depends on:

- Kernel gadget support.
- Configfs availability.
- The USB gadget setup script.
- The USB cable and device-controller connection.
- Host network configuration.
- Correct service and package installation.
- Dropbear SSH availability.

The presence of a USB networking recipe in the layer does not automatically mean that it is installed in the final image.

---

## 🧪 Testing and Verification

The project has been tested on the BeagleBone Black hardware. The following table summarizes the main functional verification scenarios and expected behavior.

| Test ID | Test Scenario | Expected Result |
|---|---|---|
| TC01 | Power ON the board | Linux boots successfully |
| TC02 | Application startup | systemd attempts to start application |
| TC03 | Execute `status` from interactive CLI | Application displays status |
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
| TC16 | Reboot the board | systemd attempts automatic application startup |
| TC17 | Check USB ECM | `usb0` interface is configured when its package is installed |
| TC18 | Check SSH | Remote login works when Dropbear and networking are configured |

**Verification distinction:** Application startup, continuous background monitoring, interactive CLI operation, and USB networking are separate behaviors. Verify each independently rather than treating successful service installation as proof of all runtime functions.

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

Check the configured EEPROM bus:

```bash
i2cdetect -y 2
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

Check the kernel version:

```bash
uname -r
```

Check the selected kernel recipe in the build environment:

```bash
bitbake -e virtual/kernel | grep '^PN='
```

---

## 🛠️ Troubleshooting

### 1. Application Does Not Start

```bash
systemctl status industrial-monitor
journalctl -u industrial-monitor -n 100
ls -l /usr/bin/industrial-monitor
```

Check:

- Whether the application package is installed.
- Whether the executable exists.
- Whether the service file is installed.
- Whether GPIO and I2C hardware initialization succeeds.
- Whether the EEPROM is accessible.
- Whether the application exits because of standard-input EOF.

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

Verify:

- Device-tree configuration.
- Kernel configuration.
- Selected kernel provider.
- ADC pin mapping.
- ADC voltage range.
- IIO device and channel numbering.

### 4. EEPROM Is Not Detected

```bash
i2cdetect -l
i2cdetect -y 2
```

Verify EEPROM power, SDA and SCL connections, pull-up resistors, I2C bus enablement, device address, and device path.

Also verify that the EEPROM model supports the memory-address format used by the application.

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

- LM35 part number and supply voltage.
- LM35 wiring.
- ADC input voltage.
- ADC reference voltage.
- ADC raw-value range.
- IIO channel configuration.
- Sensor calibration.
- Conversion formula.
- Sensor output voltage at the maximum expected temperature.

### 7. USB Networking Is Unavailable

```bash
ip link show
systemctl status bbb-usb-ssh
```

Check:

- Whether `bbb-usb-ssh` is installed in the image.
- Kernel gadget configuration.
- Configfs availability.
- USB device-controller binding.
- USB cable and host network configuration.
- Setup script logs.

### 8. Kernel Configuration Changes Are Not Applied

Check the selected kernel provider:

```bash
bitbake -e virtual/kernel | grep '^PN='
```

Confirm that the `.bbappend` filename matches the selected recipe.

Check that all required configuration files and patches are listed in `SRC_URI`.

Inspect the final kernel configuration after the kernel configuration task has completed.

---

## 🧰 Tools and Technologies

| Category | Technology |
|---|---|
| Target Hardware | BeagleBone Black |
| Host OS | Ubuntu Linux |
| Embedded OS | Yocto Embedded Linux |
| Yocto Release | Scarthgap |
| Build System | BitBake |
| Programming Language | Embedded C |
| Kernel | Linux 6.6.x series; verify exact build |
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

## 📸 Screenshots and Demonstration

The following screenshots and videos demonstrate different aspects of the Industrial Motor Monitoring and Safety System.

Each section is collapsed by default. Click a heading to expand and view its screenshot or demonstration.

### 1. Application Status

<details>
<summary>📊 Application Status Dashboard</summary>

<img width="720" alt="Application Status" src="https://github.com/user-attachments/assets/6d3271fc-0ccb-4d5d-b884-2cf98768881a" />

*Terminal output showing application startup, sensor readings, fault counters, configuration, and system status.*

</details>

### 2. Motor Operation

<details>
<summary>⚙️ Motor Control and Operation</summary>

<img width="1080" alt="Motor Operations" src="https://github.com/user-attachments/assets/1a181887-fc25-4cea-ab9a-d1492df48a5f" />

*BeagleBone Black connected to the L298N motor driver and DC motor.*

</details>

### 3. IR Sensor – Normal Motor Operation

<details>
<summary>🔍 IR Sensor Monitoring – Motor Running Normally</summary>

#### Normal Operating Condition

In this demonstration, the DC motor is rotating while the IR sensor monitors motor-related activity.

When the expected IR sensor transitions are detected within the configured monitoring period:

- The motor continues rotating.
- No stall-related fault is generated.
- The safety manager maintains the normal operating state.
- The green LED indicates normal motor operation, if configured.
- The red LED and buzzer remain inactive.

#### Hardware Demonstration

<img width="900" alt="IR Sensor Monitoring During Normal Motor Operation" src="https://github.com/user-attachments/assets/b3c381c8-c906-4d24-9280-96f617bd7420" />

*IR sensor monitoring during normal motor rotation, with no stall-related fault detected.*

#### Example Application Status

```text
Motor Status       : RUNNING
IR Sensor Status   : NORMAL
Stall Condition    : NOT DETECTED
Fault Status       : NO ERROR
Motor Operation    : CONTINUING
```

*The status above illustrates the monitoring information.*

</details>

### 4. Flame Sensor Monitoring

<details>
<summary>🔥 Flame Sensor Detection</summary>

**Flame Sensor Hardware and Status**

<img width="889" alt="Flame Sensor" src="https://github.com/user-attachments/assets/c3ff3a69-5c43-4ffa-8bd4-1de813eaa679" />

**Flame Detection Demonstration**

[▶️ Watch Flame Sensor Demonstration](https://github.com/user-attachments/assets/2fd8011b-411b-4635-8253-f41a0da7e496)

*Flame sensor hardware and application input/status output.*

</details>

### 5. LM35 Temperature Monitoring

<details>
<summary>🌡️ LM35 Temperature Monitoring</summary>

**LM35 Temperature Readings**

<img width="273" alt="LM35 Temperature Readings" src="https://github.com/user-attachments/assets/39af721b-ffa2-4deb-917d-cd8e42587260" />

**LM35 Hardware**

<img width="760" alt="LM35 Hardware" src="https://github.com/user-attachments/assets/7db3d6dd-79e9-4e62-99bf-541068577e40" />

*LM35 sensor wiring and terminal temperature readings.*

</details>

### 6. EEPROM Read/Write

<details>
<summary>💾 I2C EEPROM Read/Write Output and Hardware</summary>

**EEPROM Values – Read/Write Verification**

<img width="776" alt="EEPROM Values" src="https://github.com/user-attachments/assets/f91463b5-6408-43a2-9384-49f288d169dc" />

**EEPROM Hardware**

<img width="1276" alt="EEPROM Hardware" src="https://github.com/user-attachments/assets/2eba3e86-08b8-44e3-bfeb-117692d3cc91" />

*EEPROM hardware and read/write verification evidence.*

</details>

### 7. LED and Buzzer Indication

<details>
<summary>🚨 LED and Buzzer Alerts</summary>

**Buzzer Demonstration**

[▶️ Watch Buzzer Demonstration](https://github.com/user-attachments/assets/52aa6a54-b306-4abc-99db-4d485c4c69ba)

**Green LED**

<img width="720" alt="Green LED" src="https://github.com/user-attachments/assets/824691f5-92eb-4799-8229-d35e6f4fe5fb" />

**Red LED**

<img width="445" alt="Red LED" src="https://github.com/user-attachments/assets/6fa0d1c8-4858-4511-a2ee-ce40bf8c76e7" />

*Red and green LED indicators and buzzer hardware.*

</details>

### 8. Complete Hardware Setup and Connections

<details>
<summary>🔌 Complete Industrial Motor Hardware Setup and Wiring</summary>

**Complete Hardware Setup**

<img width="720" alt="Complete Hardware Setup" src="https://github.com/user-attachments/assets/d5fb063a-6c3f-4d98-8dfd-f17e16c6f79e" />

**Hardware Connections Close-up**

<img width="900" alt="Industrial Motor Hardware Connections Close-up" src="https://github.com/user-attachments/assets/6704d377-48ae-4876-acaa-ab98f4649f94" />

*Complete hardware setup and a closer view of the project connections.*

</details>

### 9. Yocto Linux Boot

<details>
<summary>🐧 Yocto Linux Boot on BeagleBone Black</summary>

[▶️ Watch Yocto Linux Boot Demonstration](https://github.com/user-attachments/assets/280bb0e3-f68d-4383-a296-9a465e2c1541)

*Serial console demonstration showing the customized Yocto Linux image booting on BeagleBone Black.*

</details>

### 10. USB ECM Networking

<details>
<summary>🌐 USB ECM Networking</summary>

<img width="1032" alt="USB Networking" src="https://github.com/user-attachments/assets/dacbcd08-0be8-47d9-8bb8-f0df7fc3e625" />

*Host and BeagleBone Black USB network configuration.*

</details>

---

## 🎥 Video Demonstration

The following videos provide an end-to-end view of the project, including the Yocto Linux boot process and hardware demonstration.

### 1. Full Project Demonstration

<details>
<summary>▶️ Watch Full Yocto Industrial Motor Monitoring Project</summary>

**YouTube Video**

[▶️ Watch Full Project Demonstration on YouTube](https://youtu.be/UPJE77HoSS8)

This video demonstrates the overall project and its hardware/software integration.

</details>

### 2. Short Hardware Demonstration

<details>
<summary>🎬 Watch Short Project Demonstration</summary>

[▶️ Watch Short Hardware Demonstration](https://github.com/user-attachments/assets/32f44e5d-c675-4488-abaa-1e3eedab8794)

*Short demonstration of the project hardware.*

</details>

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

![Top Languages](https://github-readme-stats.vercel.app/api/top-langs/?username=keerthanatabjul-hub&repo=yocto-industrial-motor-monitor&layout=compact&theme=tokyonight&langs_count=8)

---

<p align="center">
  <strong>⚙️ Built with Embedded C, Yocto Linux and BeagleBone Black</strong>
</p>

<p align="center">
  Industrial Motor Monitoring | Embedded Linux | Hardware Integration
</p>

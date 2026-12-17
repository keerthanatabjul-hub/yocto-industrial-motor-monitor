<div align="center">⚙️ 🛡️ Industrial Motor Guardian

Yocto-Based Industrial Motor Monitoring and Safety System

Industrial motor control • Smart monitoring • Fault detection • Safety protection

"BeagleBone Black" (https://img.shields.io/badge/Board-BeagleBone%20Black-333333?style=for-the-badge&logo=beagleboard)
"Yocto" (https://img.shields.io/badge/Yocto-Scarthgap-2E8B57?style=for-the-badge)
"Embedded C" (https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
"Linux" (https://img.shields.io/badge/Linux-Embedded%20Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
"GPIO" (https://img.shields.io/badge/Linux-GPIO-2563EB?style=for-the-badge)
"I2C" (https://img.shields.io/badge/Interface-I2C-9333EA?style=for-the-badge)
"systemd" (https://img.shields.io/badge/Service-systemd-16A34A?style=for-the-badge)

Motor Control · Stall Monitoring · Flame Detection · Thermal Protection · EEPROM Logging

"Features" (#-implemented-features) •
"Architecture" (#-system-architecture) •
"Hardware" (#-hardware-and-pin-mapping) •
"Firmware" (#-embedded-c-firmware-modules) •
"Yocto Linux" (#-yocto-linux-integration) •
"EEPROM" (#-i2c-eeprom-storage) •
"Demonstration" (#-project-demonstration) •
"Screenshots" (#-screenshots)

</div>---

📌 Project Overview

Industrial Motor Guardian is a Yocto-based industrial motor monitoring and safety system developed using the BeagleBone Black single-board computer and Embedded C.

The system controls a DC motor and monitors different operating conditions using multiple sensors. It is designed to detect abnormal conditions and initiate the configured safety response.

The project integrates:

- IR sensor for motor obstruction or stall monitoring.
- Flame sensor for fire detection.
- LM35 temperature sensor for thermal monitoring.
- I2C EEPROM for non-volatile data storage.
- L298N motor driver for DC motor control.
- Red and green LEDs for visual status indication.
- Buzzer for audible fault alerts.
- BeagleBone Black for embedded Linux-based control.

The application runs on a customized Yocto Linux image and uses Linux GPIO, IIO ADC, I2C interfaces, and systemd services.

The project also includes USB ECM gadget networking and Dropbear SSH support for development and remote access.

✨ Implemented Features

Feature| Description
Motor Control| Forward, reverse, and stop operations
IR Monitoring| Monitors configured obstruction or stall conditions
Stall Protection| Stops the motor when the implemented stall condition is detected
Flame Monitoring| Reads the flame sensor input
Fire Protection| Intended motor shutdown and alert on flame detection
Temperature Monitoring| Reads LM35 temperature through Linux IIO ADC
Temperature Warning| Configurable temperature warning threshold
Thermal Shutdown| Stops motor operation at the configured shutdown threshold
EEPROM Storage| I2C-based non-volatile storage
Boot Counter| Boot-count information, subject to application implementation
Fault Monitoring| Tracks supported motor and safety faults
LED Indication| Green and red LED status indication
Buzzer Alert| Audible fault indication
Status Monitoring| Displays current system information
Configuration| Uses an application configuration file
Yocto Integration| Custom Linux image and application recipes
systemd Service| Manages application startup
USB Networking| USB ECM gadget networking
SSH Access| Dropbear-based remote access

🏗️ System Architecture

The system is organized around the BeagleBone Black, which acts as the central controller for motor operation, sensor monitoring, and safety management.

Overall System Architecture

flowchart TD
    A[Power Supply] --> B[BeagleBone Black]
    B --> C[Yocto Linux]
    C --> D[Industrial Motor Application]

    D --> E[Motor Control]
    D --> F[Safety Manager]
    D --> G[Temperature Monitor]
    D --> H[EEPROM Storage]
    D --> I[Alert Manager]

    F --> J[IR Sensor]
    F --> K[Flame Sensor]
    G --> L[LM35 Sensor]

    E --> M[L298N Motor Driver]
    M --> N[DC Motor]

    I --> O[Red LED]
    I --> P[Green LED]
    I --> Q[Buzzer]

    H --> R[I2C EEPROM]

Main Controller – BeagleBone Black

Responsibilities:

- Runs the custom Yocto Linux operating system.
- Executes the industrial motor monitoring application.
- Controls motor direction through GPIO.
- Reads IR sensor status.
- Monitors flame sensor input.
- Reads LM35 temperature using Linux IIO.
- Communicates with the I2C EEPROM.
- Controls LED and buzzer outputs.
- Evaluates configured safety conditions.
- Provides status information through the application console.

Motor Driver – L298N

Responsibilities:

- Receives motor direction signals from the BeagleBone Black.
- Controls DC motor direction.
- Provides the motor-driving interface between the controller and motor power supply.
- Prevents the motor load from being driven directly by controller GPIO pins.

Sensor Monitoring

Sensor / Device| Purpose
IR Sensor| Motor obstruction or stall monitoring
Flame Sensor| Flame monitoring
LM35| Temperature measurement
AT24Cxx EEPROM| Non-volatile data storage

Alert System

- Green LED indicates normal motor operation.
- Red LED indicates a configured fault condition.
- Buzzer provides audible fault alerts.

⚙️ Working Principle

1. BeagleBone Black boots using the custom Yocto Linux image.
2. The systemd service starts the industrial motor application.
3. The application initializes the required GPIO, ADC, and I2C interfaces.
4. The controller monitors the IR sensor.
5. The controller checks the flame sensor input.
6. The LM35 temperature is periodically sampled through the Linux IIO interface.
7. The safety manager evaluates the monitored conditions.
8. Motor operation is controlled through the L298N driver.
9. If a configured fault condition occurs, the motor is stopped and the corresponding alert is requested.
10. Supported system information is stored through the EEPROM interface.
11. The application displays system status and fault information.

🔄 System Monitoring and Safety Flowchart

flowchart TD
    A([Power ON]) --> B[BeagleBone Black Boots]
    B --> C[Yocto Linux Starts]
    C --> D[systemd Starts Application]
    D --> E[Initialize GPIO ADC I2C]

    E --> F[Read IR Sensor]
    F --> G[Read Flame Sensor]
    G --> H[Read LM35 Temperature]

    H --> I{Evaluate Safety Conditions}

    I -->|Normal| J[Motor Operation]
    I -->|Stall| K[Stop Motor]
    I -->|Flame Detected| L[Fire Alert]
    I -->|High Temperature| M[Thermal Shutdown]

    J --> N[Update Status and Logs]
    K --> N
    L --> N
    M --> N

    N --> O[EEPROM Storage]
    O --> F

The diagram represents the intended application-level safety workflow. Actual behavior depends on the implemented firmware and configured sensor logic.

🖥️ Application Status and Commands

The application provides a command-line interface for motor control and system monitoring.

Available Commands

Command| Responsibility
"forward"| Runs the motor in the forward direction
"reverse"| Runs the motor in the reverse direction
"stop"| Stops the motor
"status"| Displays current system status
"faults"| Displays fault information
"reset"| Resets the supported application state
"clear-faults"| Clears supported fault records
"help"| Displays available commands
"quit"| Exits the application

Example Status Output

========================================
       INDUSTRIAL MOTOR GUARDIAN
========================================

PROJECT      : Yocto-Based Motor Control,
               Stall, Flame, Thermal Safety
               and EEPROM Logging

STATE        : IDLE

IR_RAW       : 0
FLAME_RAW    : 0

TEMPERATURE  : [Actual reading]

MOTOR        : STOPPED

FAULT        : NONE

EEPROM       : [Actual status]

BOOT_COUNT   : [Actual value]

========================================

Replace the example with the complete status output captured from the actual BeagleBone Black application.

⚙️ Motor Control and Stall Monitoring

The system uses an L298N motor driver to control the DC motor.

The BeagleBone Black controls the motor direction through GPIO signals.

Motor Control Operations

Command| Operation
"forward"| Forward rotation
"reverse"| Reverse rotation
"stop"| Motor stop

Motor Control Hardware

- BeagleBone Black
- L298N motor driver
- DC motor
- External motor power supply

IR-Based Stall Monitoring

The IR sensor is used to monitor the configured motor obstruction or stall condition.

Configuration

Parameter| Value
Stall Timeout| 3000 ms
Direction Change Delay| 300 ms

Intended Stall Detection Sequence

1. The application reads the IR sensor.
2. The sensor state is evaluated by the monitoring logic.
3. The configured timeout is used to identify a stall-related condition.
4. The motor is stopped when the implemented stall condition is satisfied.
5. Fault information is reported.

Motor Operation

Add actual photographs showing forward and reverse motor operation.

🔥 Flame Detection

The flame sensor is connected to a BeagleBone Black GPIO input.

The configured sensor logic uses an active-low detection level:

flame_active_level=0

Intended Flame Detection Sequence

1. The application reads the flame sensor GPIO.
2. The sensor value is compared with the configured active level.
3. When flame detection is recognized, the safety logic requests motor shutdown.
4. The red LED and buzzer provide fault indication.
5. The fault information is reported through the application status and logging mechanisms.

Flame Detection Configuration

Parameter| Configuration
Sensor| Flame Sensor
Interface| GPIO
Active Level| LOW
Fault Response| Intended motor shutdown and alert

Important: Flame sensor detection and threshold adjustment must be calibrated using the actual sensor module. The physical sensor response should be demonstrated before claiming reliable flame detection.

Flame Sensor Monitoring

Add an actual photograph showing the flame sensor and application response.

🌡️ LM35 Temperature Monitoring

The system uses an LM35 temperature sensor for motor-environment temperature monitoring.

The sensor produces an analog voltage proportional to temperature.

The BeagleBone Black reads this signal through its ADC interface using Linux IIO.

ADC Configuration

Parameter| Configuration
Sensor| LM35
Interface| BeagleBone Black ADC
IIO Device| "/sys/bus/iio/devices/iio:device0"
ADC Input| "in_voltage0_raw"
ADC Reference| 1800 mV
ADC Resolution| 12-bit
Maximum Raw Value| 4095
Sampling Interval| 1000 ms

Temperature Calculation

millivolts = (raw_value * 1800) / 4095;

temperature_c = millivolts / 10;

The LM35 produces approximately 10 mV per degree Celsius.

Temperature Protection

Condition| Temperature
Normal Operation| Below 60°C
Temperature Warning| 60°C
Thermal Shutdown| 75°C

The application is configured with a 60°C warning threshold and a 75°C thermal shutdown threshold.

Verify the sensor calibration, ADC scaling, and actual shutdown behavior on the physical board before describing them as validated results.

LM35 Temperature Monitoring

Add an actual terminal screenshot showing raw ADC, calculated voltage, and temperature.

💾 I2C EEPROM Storage

The project includes an I2C EEPROM interface for non-volatile storage.

EEPROM retains supported data even after the system is powered off.

EEPROM Configuration

Parameter| Configuration
Interface| I2C
Linux Device| "/dev/i2c-2"
I2C Address| "0x50"
Device Family| AT24Cxx

EEPROM Responsibilities

- Persistent system information.
- Boot-count storage, if implemented in the application.
- Supported fault or event information.
- Data retention across power cycles.

EEPROM Verification

1. Check I2C bus availability.
2. Detect the EEPROM address.
3. Write a test value to a safe, reserved EEPROM location.
4. Read back the same value.
5. Restart the application or board.
6. Verify that the stored value is retained.

Example Linux commands:

i2cdetect -y 2

Use the correct EEPROM address and a safe test location when performing read/write verification.

Do not use an application-managed EEPROM address for manual testing unless its storage layout is understood.

EEPROM Read and Write Verification

Add actual EEPROM read/write terminal output.

🚨 LED and Buzzer Indication

The project uses two LEDs and a buzzer to indicate system operating conditions.

Intended Indication Behavior

System Condition| Green LED| Red LED| Buzzer
IDLE| OFF| OFF| OFF
RUNNING| ON| OFF| OFF
STALL_FAULT| OFF| ON| Slow beep
FIRE_FAULT| OFF| ON| ON
THERMAL_FAULT| OFF| ON| Fast beep
TEMP_WARNING| As configured| Warning indication| As configured

This table describes the intended indication behavior. Confirm the actual alert patterns against the running application.

Fault Indication

Add photographs of normal and fault indication.

🔌 Hardware and Pin Mapping

Hardware Components

Component| Purpose
BeagleBone Black| Main controller
DC Motor| Motor control demonstration
L298N| Motor driver
IR Sensor| Stall or obstruction monitoring
Flame Sensor| Flame monitoring
LM35| Temperature measurement
AT24Cxx EEPROM| Non-volatile storage
Red LED| Fault indication
Green LED| Normal-operation indication
Buzzer| Audible alerts
Battery / Power Supply| Motor and system power
FTDI232| USB-to-UART serial debugging

BeagleBone Black Pin Mapping

Function| BeagleBone Black Pin
Motor IN1| P8_12
Motor IN2| P8_14
IR Sensor| P8_16
Flame Sensor| P8_17
Red LED| P8_18
Green LED| P8_26
Buzzer| P9_12
LM35 Output| P9_39 / ADC AIN0
EEPROM| I2C2 / "/dev/i2c-2"

Hardware Safety Notes

- BeagleBone Black GPIO uses 3.3 V logic.
- ADC inputs must not exceed the board's 1.8 V ADC input limit.
- Do not connect the DC motor directly to a GPIO pin.
- Use the L298N motor driver for motor power and direction control.
- Use current-limiting resistors for LEDs.
- Use an appropriate driver circuit for the buzzer if required.
- Verify common ground, supply voltage, and sensor output levels before powering the board.

Complete Hardware Setup

Add an actual photograph of the complete BeagleBone Black, motor driver, sensors, motor, and alert components.

🐧 Yocto Linux Integration

The project uses the Yocto Project to create a customized Linux image for BeagleBone Black.

Platform Configuration

Component| Version / Configuration
Hardware| BeagleBone Black
Yocto Release| Scarthgap
Yocto Version| 5.0.18
Linux Kernel| 6.6.21+git
Custom Layer| "meta-industrial-monitor"
Main Application| Embedded C
Build System| BitBake
Init System| systemd
GPIO Interface| libgpiod
ADC Interface| Linux IIO
EEPROM Interface| Linux I2C
Remote Access| Dropbear SSH

Custom Yocto Layer

The project includes a custom Yocto layer named:

meta-industrial-monitor

The layer contains recipes for:

- Industrial motor application.
- Custom Linux image.
- USB networking support.
- Kernel configuration and ADC enablement.

Yocto Layer Structure

meta-industrial-monitor/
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

The kernel append configuration includes the ADC patch and selected kernel configuration files. Confirm each configuration file is included in the recipe's "SRC_URI" before describing it as applied.

💻 Embedded C Firmware Modules

The application is divided into multiple modules to separate motor control, sensor monitoring, safety logic, alerts, and storage.

Main Application and Control

File| Responsibility
"main.c"| Main application entry point
"motor_control.c"| Motor direction and stop control
"gpio_hal.c"| GPIO hardware abstraction
"safety_manager.c"| Safety-condition evaluation

Sensor Monitoring

File| Responsibility
"temperature_monitor.c"| LM35 temperature monitoring
"gpio_hal.c"| Digital sensor input handling

Alert and Storage

File| Responsibility
"alert_manager.c"| LED and buzzer management
"eeprom_storage.c"| EEPROM read/write operations
"logger.c"| Application logging
"config.c"| Configuration handling

Supporting Header Files

Header File| Responsibility
"config.h"| Configuration declarations
"gpio_hal.h"| GPIO interface declarations
"motor_control.h"| Motor control declarations
"safety_manager.h"| Safety manager declarations
"temperature_monitor.h"| Temperature monitoring declarations
"alert_manager.h"| Alert manager declarations
"eeprom_storage.h"| EEPROM storage declarations
"logger.h"| Logging declarations

🔧 systemd Service Management

The industrial motor application is integrated with systemd.

The service starts the application automatically during system startup.

Application Service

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

Useful Commands

Check service status:

systemctl status industrial-monitor

Start service:

systemctl start industrial-monitor

Stop service:

systemctl stop industrial-monitor

Restart service:

systemctl restart industrial-monitor

View application logs:

journalctl -u industrial-monitor -f

🌐 USB ECM Networking and SSH

The project includes USB ECM gadget networking for communication between the BeagleBone Black and the development computer.

Network Configuration

Parameter| Configuration
USB Interface| "usb0"
BeagleBone Black IP| "192.168.7.2"
Host Peer IP| "192.168.7.1"
Network Type| USB ECM
Remote Access| Dropbear SSH

SSH Connection

ssh root@192.168.7.2

The USB networking setup is managed through the "bbb-usb-ssh" recipe and its associated systemd service.

Verify host-side USB networking and SSH connectivity on the actual setup.

USB ECM Networking

Add a screenshot showing the host-to-BeagleBone Black connection.

🧪 Testing and Verification

The following tests should be performed on the actual hardware.

Test| Expected Result
Yocto Boot| Custom Linux image boots successfully
Application Startup| systemd starts the application
Motor Forward| Motor rotates in forward direction
Motor Reverse| Motor rotates in reverse direction
Motor Stop| Motor stops
IR Monitoring| Sensor state is detected
Stall Protection| Configured stall condition stops the motor
Flame Monitoring| Flame sensor input is detected
Fire Protection| Configured flame fault triggers motor shutdown and alert
LM35 Monitoring| Temperature is read through IIO
Temperature Warning| Warning is generated at configured threshold
Thermal Shutdown| Motor is stopped at configured shutdown threshold
EEPROM Write| Supported data is stored
EEPROM Read| Stored data is re

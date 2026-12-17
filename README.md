⚙️ 🛡️ Industrial Motor Guardian

Yocto-Based Industrial Motor Monitoring and Safety System

Industrial motor control • Smart monitoring • Fault detection • Safety protection

BeagleBone Black · Yocto Linux · Embedded C · GPIO · I2C · ADC · systemd

Motor Control · Stall Detection · Flame Monitoring · Thermal Protection · EEPROM Logging

Features • Architecture • Hardware • Yocto Linux • Firmware • Safety Monitoring • Demonstration • Screenshots

---

📌 Project Overview

Industrial Motor Guardian is a Yocto-based industrial motor monitoring and safety system developed using the BeagleBone Black single-board computer and Embedded C.

The system monitors motor operation using multiple sensors and provides safety mechanisms to detect abnormal operating conditions.

It integrates:

- IR sensor for motor stall or obstruction monitoring.
- Flame sensor for fire detection.
- LM35 temperature sensor for thermal monitoring.
- I2C EEPROM for persistent data storage.
- L298N motor driver for DC motor control.
- Red and green LEDs for visual fault indication.
- Buzzer for audible alerts.

The application runs on a customized Yocto Linux image and uses Linux GPIO, IIO ADC, I2C interfaces, and systemd services.

The project also includes USB ECM gadget networking and Dropbear SSH support for development and remote access.

🖼️ Project Overview – Visual Representation

"Industrial Motor Guardian Overview" (docs/images/industrial-motor-guardian-overview.png)

Add your project overview illustration or actual system architecture image here.

---

✨ Implemented Features

Feature| Description
Motor Control| Forward, reverse, and stop operations
IR Monitoring| Detects configured motor obstruction or stall conditions
Stall Protection| Stops the motor when the configured stall condition occurs
Flame Monitoring| Monitors flame sensor input
Fire Protection| Intended to stop motor operation and activate alerts on flame detection
Temperature Monitoring| Reads LM35 temperature through Linux IIO ADC
Temperature Warning| Configurable temperature warning threshold
Thermal Shutdown| Stops motor operation at the configured shutdown threshold
EEPROM Storage| Stores supported system information using I2C EEPROM
Boot Counter| Maintains boot-count information, subject to application implementation
Fault Monitoring| Tracks motor and safety-related fault conditions
LED Indication| Green and red LED status indication
Buzzer Alert| Audible fault indication
Status Monitoring| Displays current system information
Configuration| Uses an application configuration file
Yocto Integration| Custom Linux image and application recipes
systemd Service| Automatically manages application startup
USB Networking| USB ECM gadget networking
SSH Access| Dropbear-based remote access

---

🏗️ System Architecture

Overall System Architecture

The system is organized around the BeagleBone Black, which acts as the central controller for motor operation, sensor monitoring, and fault management.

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
- Monitors system faults.
- Provides status information through the application console.

Motor Driver – L298N

Responsibilities:

- Receives motor direction signals from the BeagleBone Black.
- Controls DC motor direction.
- Provides the motor-driving interface between the controller and motor power supply.

Sensor Monitoring

IR Sensor

Monitors the configured motor obstruction or stall condition.

Flame Sensor

Monitors the surrounding environment for flame detection.

LM35 Temperature Sensor

Provides an analog temperature signal that is read through the BeagleBone Black ADC interface.

I2C EEPROM

Provides non-volatile storage for supported system information.

Alert System

- Green LED indicates normal motor operation.
- Red LED indicates a fault condition.
- Buzzer provides audible fault alerts.

🖼️ System Architecture Diagram

"Industrial Motor Guardian Architecture" (docs/images/system-architecture.png)

Add a block diagram showing BeagleBone Black, sensors, motor driver, DC motor, EEPROM, LEDs, and buzzer.

System Architecture Flow

flowchart TD
    A[Power Supply] --> B[BeagleBone Black]
    B --> C[Yocto Linux]
    C --> D[Industrial Motor Application]
    D --> E[Safety Manager]

    E --> F[IR Sensor]
    E --> G[Flame Sensor]
    E --> H[LM35 Temperature Sensor]

    D --> I[L298N Motor Driver]
    I --> J[DC Motor]

    D --> K[I2C EEPROM]
    D --> L[Red LED]
    D --> M[Green LED]
    D --> N[Buzzer]

---

⚙️ Working Principle

1. BeagleBone Black boots using the custom Yocto Linux image.
2. The systemd service starts the industrial motor application.
3. The application initializes the required GPIO, ADC, and I2C interfaces.
4. The controller monitors the IR sensor.
5. The controller checks the flame sensor input.
6. The LM35 temperature is periodically sampled through the Linux IIO interface.
7. The safety logic evaluates the monitored conditions.
8. Motor operation is controlled through the L298N driver.
9. If a configured fault condition occurs, the motor is stopped and the corresponding alert is activated.
10. Supported system information is stored through the EEPROM interface.
11. The application displays system status and fault information.

---

🔄 System Monitoring and Safety Flowchart

flowchart TD
    A[Power ON] --> B[BeagleBone Black Boots]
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

---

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

PROJECT      : Yocto-Based Motor Control, Stall, Flame,
               Thermal Safety and EEPROM Logging

STATE        : IDLE

IR_RAW       : 0

FLAME_RAW    : 0

Replace this example with the complete status output captured from the actual BeagleBone Black application.

🖼️ Application Status Screenshot

"Application Status" (docs/images/application-status.png)

---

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

🖼️ Motor Operation

"Motor Operation" (docs/images/motor-operation.jpg)

Add actual forward and reverse motor operation photographs.

---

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

🖼️ Flame Sensor Monitoring

"Flame Detection" (docs/images/flame-detection.jpg)

Add an actual photograph showing the flame sensor and application response.

---

🌡️ LM35 Temperature Monitoring

The system uses an LM35 temperature sensor for motor-environment temperature monitoring.

The sensor produces an analog voltage proportional to temperature.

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

🖼️ LM35 Temperature Monitoring

"LM35 Temperature Monitoring" (docs/images/lm35-temperature.png)

Add an actual terminal screenshot showing raw ADC, calculated voltage, and temperature.

---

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

Do not use an application-managed EEPROM address for manual testing unless its storage layout is understood.

🖼️ EEPROM Read and Write Verification

"EEPROM Verification" (docs/images/eeprom-output.png)

Add actual EEPROM read/write terminal output.

---

🚨 LED and Buzzer Indication

The project uses two LEDs and a buzzer to indicate system operating conditions.

System Condition| Green LED| Red LED| Buzzer
IDLE| OFF| OFF| OFF
RUNNING| ON| OFF| OFF
STALL_FAULT| OFF| ON| Slow beep
FIRE_FAULT| OFF| ON| ON
THERMAL_FAULT| OFF| ON| Fast beep
TEMP_WARNING| As configured| Warning indication| As configured

This table describes the intended indication behavior. Confirm the actual alert patterns against the running application.

🖼️ Fault Indication

"LED and Buzzer Indication" (docs/images/led-buzzer-alert.jpg)

Add photographs of normal and fault indication.

---

🔌 BeagleBone Black Hardware and Pin Mapping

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

Pin Mapping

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

🖼️ Complete Hardware Setup

"Industrial Motor Guardian Hardware" (docs/images/industrial-motor-guardian-hardware.png)

Add an actual photograph of the complete BeagleBone Black, motor driver, sensors, motor, and alert components.

---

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

The layer contains recipes for the industrial motor application, system image, and USB networking support.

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
│               ├── src/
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

---

💻 Embedded C Firmware Modules

The application is divided into multiple modules to separate motor control, sensor monitoring, safety logic, alerts, and storage.

Module| Responsibility
"main.c"| Main application entry point
"motor_control.c"| Motor direction and stop control
"gpio_hal.c"| GPIO hardware abstraction
"safety_manager.c"| Safety-condition evaluation
"temperature_monitor.c"| LM35 temperature monitoring
"alert_manager.c"| LED and buzzer management
"eeprom_storage.c"| EEPROM read/write operations
"logger.c"| Application logging
"config.c"| Configuration handling

Supporting Header Files

Header| Responsibility
"config.h"| Configuration declarations
"gpio_hal.h"| GPIO interface declarations
"motor_control.h"| Motor control declarations
"safety_manager.h"| Safety manager declarations
"temperature_monitor.h"| Temperature monitoring declarations
"alert_manager.h"| Alert manager declarations
"eeprom_storage.h"| EEPROM storage declarations
"logger.h"| Logging declarations

---

🔧 systemd Service Management

The industrial motor application is integrated with systemd.

The service starts the application automatically during system startup.

Application Service

[Service]
ExecStart=/usr/bin/industrial-monitor
Restart=on-failure
RestartSec=2
User=root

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

---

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

🖼️ USB Networking

"USB ECM Networking" (docs/images/yocto-usb-networking.png)

Add a screenshot showing the host-to-BeagleBone Black connection.

---

🧪 Testing and Verification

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
EEPROM Read| Stored data is read back
Boot Counter| Counter behavior is verified across restarts
LED Indication| Correct operating/fault indication
Buzzer| Correct alert behavior
USB Networking| Host and BeagleBone Black communicate
SSH| Remote terminal access works

Mark each test as passed only after capturing evidence from the actual hardware.

---

🛠️ Tools and Technologies

Tool / Technology| Purpose
BeagleBone Black| Main embedded Linux platform
Yocto Project| Custom Linux image development
Poky| Yocto reference distribution
BitBake| Image and recipe build system
Embedded C| Application development
Linux GPIO| Digital input/output
libgpiod| GPIO userspace interface
Linux IIO| ADC sensor interface
I2C| EEPROM communication
systemd| Application service management
Dropbear| SSH remote access
Makefile| Application build
Shell Script| USB networking setup
Device Tree / Kernel Configuration| Peripheral enablement
Ubuntu| Yocto development host
FTDI232| UART debugging
Git / GitHub| Version control

---

📁 Project Structure

yocto-industrial-motor-monitor/
│
├── README.md
│
└── meta-industrial-monitor/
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

---

🚀 How to Build and Run the Project

Step 1: Clone the Repository

git clone https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor.git

cd yocto-industrial-motor-monitor

Step 2: Prepare the Yocto Build Environment

Set up the Yocto Scarthgap environment and initialize the build directory according to your local Poky configuration.

Step 3: Add the Custom Layer

bitbake-layers add-layer \
  /path/to/meta-industrial-monitor

Step 4: Build the Custom Image

bitbake industrial-monitor-image

Step 5: Flash the Image

Write the generated image to the appropriate boot media using a suitable imaging tool.

Step 6: Boot BeagleBone Black

Connect the board and verify that the custom Yocto Linux image boots correctly.

Step 7: Verify the Application

systemctl status industrial-monitor

Step 8: Monitor Application Logs

journalctl -u industrial-monitor -f

Step 9: Test Motor and Sensors

Verify motor direction, sensor readings, temperature monitoring, EEPROM operations, and safety responses individually.

Build paths, machine configuration, image artifact names, and flashing procedures depend on the local Yocto build configuration.

---

🔄 EEPROM and Persistent Data Verification

EEPROM is used for non-volatile storage.

The verification process should include:

1. Check the I2C bus.
2. Detect the EEPROM address.
3. Write a test value to a reserved location.
4. Read the stored value.
5. Restart the board.
6. Verify data retention.
7. Compare the application boot counter before and after reboot.

---

🎥 Project Demonstration

▶️ Industrial Motor Guardian – Project Demonstration

Add your actual project video link here.

Suggested demonstration sequence:

1. Yocto Linux boot.
2. Application startup.
3. Motor forward and reverse operation.
4. IR sensor monitoring.
5. Flame sensor monitoring.
6. LM35 temperature reading.
7. EEPROM write and read.
8. Fault indication through LEDs and buzzer.
9. Application status and fault logs.

---

📸 Screenshots

All screenshots can be organized under "docs/images/".

🖥️ Application Status

"Application Status" (docs/images/application-status.png)

⚙️ Motor Forward and Reverse Operation

"Motor Operation" (docs/images/motor-operation.jpg)

🔥 Flame Sensor Monitoring

"Flame Detection" (docs/images/flame-detection.jpg)

🌡️ LM35 Temperature Monitoring

"Temperature Monitoring" (docs/images/lm35-temperature.png)

🚨 LED and Buzzer Fault Indication

"Fault Indication" (docs/images/led-buzzer-alert.jpg)

💾 EEPROM Read and Write Verification

"EEPROM Output" (docs/images/eeprom-output.png)

🐧 Yocto Linux Boot

"Yocto Boot" (docs/images/yocto-boot.png)

🌐 USB ECM Networking

"USB Networking" (docs/images/yocto-usb-networking.png)

🔌 Complete Hardware Setup

"Hardware Setup" (docs/images/hardware-setup.jpg)

The image paths above are placeholders. Upload the corresponding actual images to GitHub before expecting them to render.

---

🔮 Future Enhancements

- RPM measurement using a suitable speed sensor.
- Predictive maintenance using motor operating data.
- Historical fault and temperature logging.
- Web-based monitoring dashboard.
- Remote motor status monitoring.
- Secure remote configuration.
- MQTT-based industrial telemetry.
- Advanced motor protection algorithms.
- Watchdog-based application recovery.
- Improved flame sensor calibration and validation.
- Industrial-grade sensor integration.

---

🎯 Learning Outcomes

Through this project, I gained practical experience in:

- BeagleBone Black embedded Linux development.
- Yocto Project and Poky.
- BitBake recipes and custom layers.
- Linux kernel configuration.
- Device Tree and peripheral configuration.
- Embedded C application development.
- Linux GPIO and libgpiod.
- Linux IIO and ADC sensor interfacing.
- I2C communication and EEPROM storage.
- Motor driver interfacing.
- Sensor-based monitoring.
- Stall and thermal safety logic.
- systemd service integration.
- USB ECM gadget networking.
- Dropbear SSH.
- Linux application debugging.
- Hardware and software integration.
- Git and GitHub project management.

---

👩‍💻 Developed By

Tabjul Bharath Kumar

Embedded Systems | Embedded C | Embedded Linux | Yocto | BeagleBone Black | Motor Control

GitHub Profile: "keerthanatabjul-hub" (https://github.com/keerthanatabjul-hub)

Project Repository: "Industrial Motor Guardian" (https://github.com/keerthanatabjul-hub/yocto-industrial-motor-monitor)

Turning embedded Linux concepts into practical industrial monitoring and safety solutions.

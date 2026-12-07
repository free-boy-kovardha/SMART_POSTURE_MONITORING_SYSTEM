# SMART POSTURE MONITORING & HAPTIC ALERT SYSTEM
An embedded wearable posture-monitoring prototype developed using the **ESP32-WROOM-32** microcontroller and **MPU-6050 6-axis IMU sensor**.

The system monitors posture inclination using accelerometer readings and compares the measured angle with an upright reference position. When the posture deviation exceeds a configured threshold of **20 degrees for 30 continuous seconds**, the system activates local haptic feedback through a vibration motor and sends a notification using the **Blynk IoT platform**.

---

## TABLE OF CONTENTS

1. Project Overview
2. System Architecture
3. Technical Specifications
4. Hardware Components
5. Hardware Wiring and Pin Configuration
6. Tilt Estimation and Alert Logic
7. IoT Integration
8. Repository Structure
9. Software Requirements and Setup
10. Verification and Testing
11. Future Improvements
12. Author

---

## 1. PROJECT OVERVIEW

Maintaining proper posture is important during activities such as studying, working, and using electronic devices.

The Smart Posture Monitoring System is designed to monitor body inclination and provide feedback when an incorrect posture is maintained for a configured duration.

### Main Objectives

- Monitor posture inclination using an inertial measurement sensor.
- Establish an upright reference position through calibration.
- Detect prolonged posture deviations.
- Provide vibration-based feedback.
- Send posture-related notifications through an IoT platform.

### Key Features

- Real-time posture inclination monitoring.
- ESP32-based embedded processing.
- MPU-6050 sensor interfacing through I2C.
- Configurable angular deviation threshold.
- 30-second sustained-deviation detection.
- Local vibration-based feedback.
- Blynk IoT notification integration.

### Hardware Prototype

Add a photograph of your actual working prototype below.

![Hardware Setup](docs/hardware_setup.jpg)

---

## 2. SYSTEM ARCHITECTURE

The system consists of three major functional stages.

### Stage 1: Sensor Acquisition

The MPU-6050 collects acceleration data along three axes:

- X-axis (ax)
- Y-axis (ay)
- Z-axis (az)

The sensor communicates with the ESP32 through the I2C communication interface.

### Stage 2: Posture Estimation

The ESP32 processes the accelerometer readings to estimate the inclination angle.

During initial calibration, the system records an upright reference position. Subsequent measurements are compared with this reference to determine posture deviation.

### Stage 3: Alert and IoT Communication

When the configured posture deviation remains above the threshold for 30 continuous seconds:

- The vibration motor is activated through a motor driver.
- A posture alert notification is sent through Blynk IoT.

---

## 3. TECHNICAL SPECIFICATIONS

| Parameter | Specification |
|---|---|
| Microcontroller | ESP32-WROOM-32 |
| Sensor | MPU-6050 |
| Sensor Type | 6-Axis IMU |
| Accelerometer | 3-Axis |
| Gyroscope | 3-Axis |
| Communication | I2C |
| Posture Threshold | 20 degrees |
| Persistence Duration | 30 seconds |
| Haptic Feedback | Mini Coin Vibration Motor |
| Motor Control GPIO | GPIO 25 |
| IoT Platform | Blynk IoT |
| Wireless Connectivity | ESP32 Wi-Fi |

---

## 4. HARDWARE COMPONENTS

### Bill of Materials (BOM)

| S.No. | Component | Quantity |
|---|---|---|
| 1 | ESP32-WROOM-32 Development Board | 1 |
| 2 | MPU-6050 (GY-521) IMU Module | 1 |
| 3 | Mini Coin Vibration Motor | 1 |
| 4 | Jumper Wires | As required |
| 5 | Wearable Mounting Strap or Enclosure | 1 |
| 6 | Suitable Motor Driver Components | As required |

Additional driver components may include a transistor or logic-level MOSFET, appropriate resistors, and protection circuitry.

---

## 5. HARDWARE WIRING AND PIN CONFIGURATION

### MPU-6050 to ESP32 Connections

| MPU-6050 Pin | ESP32 Pin | Function |
|---|---|---|
| VCC | 3V3 | Power Supply |
| GND | GND | Common Ground |
| SDA | GPIO 21 | I2C Data |
| SCL | GPIO 22 | I2C Clock |
| AD0 | GND | I2C Address Selection |

Connecting AD0 to GND selects the MPU-6050 I2C address 0x68.

### Vibration Motor Interface

| Motor Driver Connection | ESP32 / Circuit Connection |
|---|---|
| Control Input | GPIO 25 |
| Ground | Common GND |
| Motor Output | Vibration Motor |

**Hardware Safety Note:**

The vibration motor should not be connected directly to an ESP32 GPIO pin.

Use a suitable transistor or MOSFET motor driver with correctly selected supporting components and appropriate flyback protection where required. Verify the motor and driver ratings before powering the circuit.

### Circuit Diagram

Add your actual circuit diagram here.

![Circuit Diagram](docs/circuit_diagram.png)

---

## 6. TILT ESTIMATION AND ALERT LOGIC

The system estimates the posture inclination angle using acceleration values received from the MPU-6050 sensor.

### 6.1 Pitch Angle Calculation

The pitch angle is estimated using:

```text
Pitch = atan2(-ax, sqrt(ay² + az²)) × (180 / π)
```

Where:

- ax = Acceleration along the X-axis
- ay = Acceleration along the Y-axis
- az = Acceleration along the Z-axis
- π = Mathematical constant (approximately 3.14159)

The calculation uses the static gravity vector to estimate inclination. The exact axis interpretation depends on how the sensor is mounted.

### 6.2 Angular Deviation

The system compares the current pitch angle with the initial upright reference angle.

```text
Angular Deviation = |Current Angle - Baseline Angle|
```

### 6.3 Alert Detection Logic

The system follows a sequence of operating states.

**1. Calibration State**

The ESP32 captures the initial upright reference posture.

**2. Monitoring State**

The MPU-6050 continuously provides acceleration readings, and the ESP32 estimates the current inclination.

**3. Deviation Detection**

The current angle is compared with the calibrated baseline.

```text
If Angular Deviation > 20 degrees:
    Start persistence timer
```

**4. Persistence Check**

The system checks whether the deviation remains above the configured threshold for 30 continuous seconds.

If the deviation returns to or below the threshold before the duration expires, the timer resets.

**5. Alert State**

If the deviation remains above the threshold for 30 seconds:

- The vibration motor is activated.
- The Blynk IoT posture alert event is triggered.

**6. Recovery**

The alert condition resets when the posture returns within the configured threshold, according to the firmware logic.

---

## 7. IoT INTEGRATION

The project uses the **Blynk IoT platform** to provide wireless communication and posture-related notifications.

The ESP32 connects to a Wi-Fi network and communicates with the Blynk cloud platform.

### IoT Functions

- Posture status monitoring.
- Cloud-based telemetry.
- Posture alert event notifications.
- Wireless communication through ESP32 Wi-Fi.

### Blynk Dashboard

Add a screenshot of your actual Blynk dashboard below.

![Blynk Dashboard](docs/blynk_dashboard.png)

**Note:** The dashboard image and notification screenshot should represent actual outputs from the working prototype.

---

## 8. REPOSITORY STRUCTURE

The project repository is organised into firmware, diagnostic tools, and documentation.

```text
SMART_POSTURE_MONITORING_SYSTEM/
│
├── README.md
│
├── firmware/
│   └── smart_posture_monitor.ino
│
├── tools/
│   └── i2c_bus_scanner.ino
│
└── docs/
    ├── hardware_setup.jpg
    ├── circuit_diagram.png
    ├── serial_telemetry.png
    ├── blynk_dashboard.png
    └── project_report.pdf
```

Only upload files that you have actually created.

If your filenames are different, update the corresponding image and document paths in this README.

---

## 9. SOFTWARE REQUIREMENTS AND SETUP

### Required Software

- Arduino IDE
- ESP32 Board Support Package
- MPU-6050 library used by the firmware
- Blynk IoT library
- USB data cable
- Wi-Fi connection

### Build and Upload Instructions

1. Install the Arduino IDE.
2. Install ESP32 board support through the Boards Manager.
3. Install the libraries required by the firmware.
4. Open `firmware/smart_posture_monitor.ino`.
5. Select the appropriate ESP32 development board.
6. Select the correct serial port.
7. Configure Wi-Fi credentials and Blynk authentication details locally.
8. Compile the firmware.
9. Upload the sketch to the ESP32.
10. Open the Serial Monitor to observe sensor readings and connection status.

### Credential Security

Never upload the following information to a public repository:

- Wi-Fi passwords.
- Blynk authentication tokens.
- Private API credentials.

Use a local configuration file or another secure method to store these credentials.

---

## 10. VERIFICATION AND TESTING

The following tests can be used to evaluate the system.

| Test Case | Expected Behaviour |
|---|---|
| Sensor Detection | MPU-6050 is detected by ESP32 |
| Initial Calibration | Upright reference is recorded |
| Normal Posture | No unnecessary posture alert |
| Short Deviation | No alert before 30 seconds |
| Sustained Deviation | Haptic alert is activated |
| IoT Communication | Blynk receives configured notification |

### Test Results

Add your actual test observations here.

You can also upload screenshots of:

- Arduino Serial Monitor output.
- Sensor readings.
- Blynk dashboard.
- Posture alert notification.
- Working hardware prototype.

![Serial Monitor Output](docs/serial_telemetry.png)

**Important:** Do not claim a test has passed unless you have actually performed and verified it.

---

## 11. FUTURE IMPROVEMENTS

Possible future enhancements include:

- Improved angle filtering for more stable measurements.
- Sensor-fusion techniques using accelerometer and gyroscope data.
- Configurable posture thresholds.
- Adjustable alert duration.
- Improved wearable enclosure and comfort.
- Mobile application integration.
- Posture history and long-term trend monitoring.
- Enhanced calibration and status indicators.

---

## 12. AUTHOR

**Name:** KOVARDHA S  
**Institution:** VIT Chennai  
**Degree:** B.Tech  
**Department:** Electronics and Communication Engineering (ECE)  
**Project Type:** Mini Project

### Areas of Learning

- Embedded Systems
- Microcontroller Programming
- Sensor Interfacing
- I2C Communication
- IoT Integration
- Hardware and Software Integration

---

## ACKNOWLEDGEMENT

This project was developed as part of an engineering mini-project to explore embedded systems, sensor interfacing, microcontroller programming, and IoT-based applications.

---

**Technologies Used:** ESP32 | MPU-6050 | Embedded C/C++ | I2C | Blynk IoT


# IoT-Gas-Leakage-Detection
IoT-Based Gas Leakage Detection and Monitoring System using ESP8266, gas sensor, buzzer, LED and Blynk IoT
# IoT-Based Gas Leakage Detection and Monitoring System

An IoT-based gas leakage detection system that continuously monitors gas levels, activates local alerts when readings exceed a predefined threshold, and sends monitoring data to the Blynk IoT platform over Wi-Fi.

## Project Overview

Gas leakage can create serious safety risks in homes, industries, and other environments. This project provides a system for detecting gas levels and notifying users when the sensor reading crosses a configurable threshold.

The system uses an **ESP8266 microcontroller**, a gas sensor, an LED, and a buzzer. Sensor readings are monitored through the Blynk IoT dashboard, allowing users to observe gas levels remotely.

> **Hardware implementation note:** The project report title refers to ESP32, but the current Arduino implementation provided for this repository uses an ESP8266 board.

## Features

- Continuous gas-level monitoring.
- Threshold-based gas detection.
- LED indication during danger conditions.
- Buzzer alert when the threshold is exceeded.
- Real-time sensor readings on the Blynk IoT dashboard.
- Remote monitoring through Wi-Fi.
- Adjustable gas threshold using a Blynk slider.
- Automatic Wi-Fi and Blynk reconnection attempts.
- Blynk event notification when a danger condition begins.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP8266 development board | Main controller |
| Gas sensor | Detects gas levels |
| LED | Visual warning indication |
| Buzzer | Audible warning |
| Jumper wires | Hardware connections |
| USB cable / power supply | Power and programming |

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP8266 Wi-Fi
- Blynk IoT Platform
- Serial Monitor

## System Architecture

```text
       Gas Sensor
            |
            v
         ESP8266
            |
      +-----+------+
      |            |
      v            v
     LED         Buzzer
      |
      |
   Wi-Fi Connection
      |
      v
   Blynk IoT
      |
      v
 Smartphone / Computer
```

## Pin Configuration

| Component | ESP8266 Pin |
|---|---|
| Gas sensor analog output | A0 |
| LED | GPIO 5 (D1) |
| Buzzer | GPIO 4 (D2) |

**Note:** Check your specific ESP8266 board's pin labels and the gas sensor's voltage/output compatibility before connecting the hardware.

## Blynk IoT Configuration

The project uses the following Blynk virtual pins:

| Virtual Pin / Event | Function |
|---|---|
| V0 | Gas sensor reading |
| V1 | Gas status indicator |
| V2 | Adjustable gas threshold |
| `gas_alert` | Gas leakage alert event |

- **SAFE:** Sensor reading is below the configured threshold.
- **DANGER:** Sensor reading is equal to or above the configured threshold.

The default threshold in the current code is `150`. It can be adjusted through the Blynk slider.

The program checks the sensor every second and sends readings to Blynk when connected. A Blynk event is triggered when the system changes from a safe condition to a danger condition.

## Working Principle

1. The ESP8266 initializes the gas sensor, LED, buzzer, and Wi-Fi connection.
2. The gas sensor continuously provides analog readings.
3. The ESP8266 compares each reading with the configured threshold.
4. If the reading is below the threshold, the system remains in the safe state.
5. If the reading reaches or exceeds the threshold, the LED and buzzer are activated.
6. The sensor reading and status are transmitted to the Blynk IoT platform when connected.
7. A Blynk event notification is generated when a new danger condition begins.

## Project Setup and Execution

### 1. Install Arduino IDE

Download and install the Arduino IDE.

### 2. Configure ESP8266

Install the ESP8266 board package in Arduino IDE and select the appropriate ESP8266 board.

### 3. Install Required Libraries

Install these libraries through the Arduino IDE Library Manager:

- Blynk
- ESP8266 board support package

### 4. Configure Credentials

Add your Wi-Fi credentials and Blynk authentication token securely. Do not upload real passwords or authentication tokens to a public GitHub repository.

### 5. Connect Hardware

Connect the gas sensor, LED, and buzzer according to the pin configuration.

### 6. Upload the Program

Connect the ESP8266 to the computer using a USB cable, select the correct board and port, and upload the Arduino sketch.

### 7. Monitor the Output

Open the Serial Monitor and set the baud rate to **115200**.

Observe gas sensor readings and status messages. Open the Blynk dashboard to monitor readings and alerts remotely.

## Sample Serial Monitor Output

```text
Gas Detection System Starting...
Gas: 85 | Status: SAFE
Gas: 102 | Status: SAFE
Gas: 165 | Status: DANGER
Gas alert event sent to Blynk.
```

*Illustrative output; actual readings depend on the sensor and environment.*

## Repository Structure

```text
IoT-Gas-Leakage-Detection/
│
├── README.md
├── Gas_Detection/
│   └── Gas_Detection.ino
├── .gitignore
└── images/
    ├── hardware-setup.jpg
    └── blynk-dashboard.jpg
```

## Applications

- Industrial safety monitoring
- Gas storage areas
- Laboratories
- Kitchens and other gas-using environments
- Remote gas-level monitoring

## Future Enhancements

- Add SMS or additional notification services.
- Improve sensor calibration and gas concentration measurement.
- Add data logging and historical monitoring.
- Integrate additional gas sensors.
- Improve alert reliability and system diagnostics.

## Safety Disclaimer

This is an academic prototype intended for demonstration and learning. It is not a certified gas safety device and should not replace approved gas detectors, industrial safety systems, or emergency procedures.

## Author

**KP Bharath**

## License

This project is available for educational and learning purposes. Add a suitable open-source license if you intend to permit reuse and redistribution.

# Smart Wireless Attack Awareness System (SWAS)

> ESP32-based Wireless Intrusion Detection System (WIDS) for real-time wireless threat awareness.

## Overview

SWAS is a low-cost cybersecurity hardware project that monitors Wi-Fi activity and detects suspicious wireless behavior in real time using an ESP32 microcontroller.

The system operates in passive monitoring mode and provides alerts for common wireless attacks without capturing user data or disrupting network communications.

## Features

* Deauthentication Attack Detection
* Evil Twin (Fake Access Point) Detection
* Traffic Anomaly Detection
* New Device Detection
* Real-Time OLED Alerts
* Passive Wireless Monitoring

## Hardware Components

* ESP32 Development Board
* SSD1306 OLED Display
* Breadboard
* Jumper Wires
* USB Power Supply

## Software Stack

* Arduino IDE
* ESP32 Wi-Fi Framework
* WiFiManager
* Adafruit SSD1306
* Adafruit GFX

## Detection Modules:

### Deauthentication Detection
Identifies excessive deauthentication frames that may indicate denial-of-service attacks.
### Evil Twin Detection
Detects duplicate SSIDs operating with different BSSIDs.
### Traffic Monitoring
Monitors packet activity and identifies unusual traffic spikes.
### Device Tracking
Detects new devices joining the monitored wireless network.

```
## Project Structure
SWAS-ESP32-Wireless-IDS/
│
├── code/
│   └── swas_ids.ino
│
├── docs/
│   └── SWAS_Project_Report.pdf
│
└── README.md
```

## Working Principle

1. Connect ESP32 to the target Wi-Fi network.
2. Enable promiscuous packet monitoring.
3. Analyze captured wireless frames.
4. Detect suspicious wireless activities.
5. Display alerts on the OLED screen.
6. Log information through the serial monitor.

## Applications

* Home Network Monitoring
* Small Office Security Awareness
* Wireless Security Education
* Cybersecurity Demonstrations
* Academic Research Projects

## Author:
* V. Ashwith

Department of Computer Science & Engineering (Cyber Security)

Malla Reddy University, Hyderabad

## License

This project is intended for educational and defensive cybersecurity awareness purposes only.

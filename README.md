# Drone Hardware System

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://github.com/TigGev/Drone_Hardware_System/blob/main/LICENSE)
[![C++](https://img.shields.io/badge/language-C%2B%2B-blue.svg)](https://github.com/TigGev/Drone_Hardware_System)
[![GitHub stars](https://img.shields.io/github/stars/TigGev/Drone_Hardware_System.svg?style=social)](https://github.com/TigGev/Drone_Hardware_System/stargazers)
[![GitHub forks](https://img.shields.io/github/forks/TigGev/Drone_Hardware_System.svg?style=social)](https://github.com/TigGev/Drone_Hardware_System/network)
[![Project Status](https://img.shields.io/badge/status-active-brightgreen.svg)](https://github.com/TigGev/Drone_Hardware_System)
[![Arduino](https://img.shields.io/badge/platform-Arduino-orange.svg)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)  
[![C++](https://img.shields.io/badge/language-C++-brightgreen.svg)](https://isocpp.org/)

A hardware + firmware system for a custom drone platform.  
This repository contains firmware sketches for the drone and the ground station, along with documentation and wiring schematics (if available).

## Table of Contents

- [Introduction](#introduction)  
- [Features](#features)  
- [Repository Structure](#repository-structure)  
- [Hardware Requirements](#hardware-requirements)  
- [Software Requirements](#software-requirements)  
- [Wiring / Connections](#wiring--connections)  
- [Usage](#usage)  
  - [Drone Firmware](#drone-firmware)  
  - [Ground Station Firmware](#ground-station-firmware)  
- [Calibration & Tuning](#calibration--tuning)  
- [Troubleshooting](#troubleshooting)  
- [Future Work](#future-work)  
- [Contributing](#contributing)  
- [License](#license)  
- [Contact](#contact)

## Introduction

This project aims to build a full-stack drone hardware and control system. It includes:

- The on-board firmware for the drone’s sensors, actuators, and control loops  
- The ground station firmware for remote control, telemetry, and data visualization  
- Interfaces and protocols between drone and ground station  

The goal is to provide a modular, extensible platform for experimentation in UAV control, navigation, and sensor integration.

## Features

- Real-time telemetry between drone and ground station  
- Basic flight control (e.g. PID loops for stabilization)  
- Support for sensors like IMU, barometer, etc.  
- Modular firmware sketches for easy extension  
- Open for future enhancements: GPS integration, autonomous modes, computer vision, etc.

## Repository Structure

```
├── Drone_programm.ino          # Main firmware sketch for the drone
├── Ground_station.ino          # Sketch for the ground station / base station
├── docs/                        # (optional) Additional documentation, diagrams
├── schematics/                  # (optional) Wiring diagrams or PCB layouts
├── README.md                    # This file
└── LICENSE                      # License file (MIT)
```

## Hardware Requirements

| Component              | Suggested Part / Notes                |
|-----------------------|----------------------------------------|
| Microcontroller / MCU   | E.g. Arduino, STM32, ESP32, etc.       |
| Inertial Measurement Unit (IMU) | Accelerometer + Gyroscope (e.g. MPU6050, MPU9250) |
| Barometer / Altimeter   | (Optional) for altitude hold            |
| ESCs & Motors           | Brushless motor + Electronic Speed Controller |
| Propellers              | Matched to motor / frame size           |
| Power Supply / Battery   | LiPo pack or other appropriate source  |
| Radio / Telemetry Module | e.g. 433 MHz, 2.4 GHz, LoRa, etc.     |
| Ground Station Hardware | E.g. PC, display, radio gateway module  |

## Software Requirements

- Arduino IDE (or compatible)  
- Required libraries (IMU library, sensor drivers, etc.)  
- Serial / telemetry communication library  
- (Optional) Processing / Python / GUI software on ground station side  

## Wiring / Connections

Provide a wiring diagram or textual explanation here. Example:

- IMU → I²C pins (SDA, SCL)  
- Barometer → I²C or SPI  
- ESCs → PWM pins  
- Radio / Telemetry → UART / Serial  
- Power rails (5 V, 3.3 V, ground)  

## Usage

### Drone Firmware

1. Open `Drone_programm.ino` in Arduino IDE  
2. Configure sensor pins, communication ports, PID gains, etc.  
3. Upload to the flight-controller board  
4. Power on sensors, motors, and radio modules  
5. Watch serial / telemetry output for status, calibration, sensor readings  

### Ground Station Firmware

1. Open `Ground_station.ino` in Arduino IDE (or whatever platform you're using)  
2. Configure communication (baud rate, radio pins)  
3. Upload to ground station controller  
4. Use a terminal / GUI / software to receive telemetry and send commands  

## Calibration & Tuning

- Perform sensor calibration (e.g. gyroscope zeroing, accelerometer leveling)  
- Tune PID gains (P/I/D) on roll, pitch, yaw loops  
- Test in safe environment (e.g. prop guards, tethered setup)  
- Gradually refine gains and perform test flights

## Troubleshooting

| Problem | Possible Cause | Solution |
|---|------------------|------------|
| No telemetry received | Wrong baud rate / wiring | Check serial settings, cable connections |
| Drone unstable / oscillating | Poor PID tuning | Lower gains, retune gradually |
| Sensor outputs zero / NaN | Faulty wiring or initialization | Confirm sensor address, wiring, power |
| Motors not spinning | ESC / signal issue | Validate PWM pins, ESC programming  |

## Future Work

- GPS module integration for autonomous navigation  
- Advanced flight modes (Loiter, Waypoint, Return-to-Home)  
- Sensor fusion (magnetometer, vision, etc.)  
- Ground station GUI on PC / mobile  
- Logging, data processing, visualization  
- Obstacle avoidance, SLAM, computer vision modules  

## Contributing

Contributions, issue reports, and feature requests are welcome! Steps:

1. Fork the repository  
2. Create a new branch (e.g. `feature/new-sensor`)  
3. Commit changes & test thoroughly  
4. Submit a pull request with description of your changes  

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

## Contact

Project maintained by **TigGev**  
If you have questions, feedback, or suggestions, feel free to open an issue or send me a message.

---

*Happy flying and safe experiments! 🚁*

# BCA152 - BLE Mesh Smart Home System

## Project Overview

The BLE Mesh Smart Home System is an embedded Internet of Things (IoT) project developed using three ESP32-S3 microcontrollers, ESP-IDF, and PlatformIO.

The project demonstrates wireless communication between sensor, actuator, and gateway devices through Bluetooth Low Energy (BLE) Mesh networking.

The system consists of three independent nodes:

- **Light Sensor Node** - Detects ambient light conditions using an LM393 LDR module and publishes light status messages through the BLE Mesh network.
- **Switch Node** - Receives BLE Mesh messages and controls a physical relay based on automatic sensor notifications or manual user commands.
- **Gateway Node** - Connects to a Wi-Fi network and provides a web interface for manually controlling the Switch node.

The system supports automatic and manual relay control. Darkness activates the relay, while brightness deactivates it. Users can also control the relay through the Gateway web interface.

The BLE Mesh network is provisioned and configured using the nRF Mesh mobile application. Non-Volatile Storage (NVS) retains BLE Mesh configuration after restarting the devices.

This project is based on Chapter 9, Making Your Home Smart, from Internet of Things with ESP32 by Packt Publishing.

The original implementation was adapted for ESP32-S3 hardware. An LM393 LDR module was used as an alternative to the TSL2561 light sensor for digital bright and dark detection.

Development, hardware integration, functional testing, and documentation were performed incrementally using Git and GitHub.

## Features

### BLE Mesh Networking

- Wireless communication between three independent ESP32-S3 nodes.
- Device provisioning and configuration using the nRF Mesh mobile application.
- Generic OnOff Server and Client model communication.
- Application Key binding and unicast message addressing.
- Attention LED identification for individual nodes.

### Automatic Relay Control

- Ambient light detection using an LM393 LDR module.
- Automatic relay activation when darkness is detected.
- Automatic relay deactivation when brightness is detected.
- BLE Mesh status publication when the detected light condition changes.

### Manual Relay Control

- Wi-Fi connectivity through the Gateway node.
- Web-based ON and OFF control interface.
- Acknowledged Generic OnOff commands.
- Switch state acknowledgment through the Gateway Serial Monitor.

### System Persistence and Reliability

- BLE Mesh configuration storage using Non-Volatile Storage (NVS).
- Retained provisioning information after device restart.
- Retained Light Sensor publication configuration.
- Automatic Gateway Wi-Fi reconnection.
- Continued Switch operation without repeated provisioning.

### Development and Diagnostics

- ESP-IDF firmware development using PlatformIO.
- Modular firmware organization for individual nodes.
- Serial logging for sensor and Gateway diagnostics.
- Incremental development using Git and GitHub.
- Physical hardware testing and video demonstration.

## Learning Objectives

Upon completing this laboratory activity, the following learning objectives were addressed:

1. Understand Bluetooth Low Energy Mesh networking and its application in smart home systems.
2. Develop independent sensor, actuator, and gateway nodes using ESP32-S3 microcontrollers.
3. Configure BLE Mesh networks through the nRF Mesh mobile application.
4. Understand Generic OnOff Server and Client models.
5. Implement BLE Mesh publication, Application Key binding, and unicast addressing.
6. Integrate a light sensor and relay module into a wireless embedded system.
7. Implement automatic control based on environmental conditions.
8. Develop a Wi-Fi web interface for manual device control.
9. Apply Non-Volatile Storage for persistent network configuration.
10. Perform functional testing, hardware verification, and restart testing.
11. Resolve hardware compatibility and firmware configuration issues.
12. Apply incremental development, technical documentation, and Git version control.

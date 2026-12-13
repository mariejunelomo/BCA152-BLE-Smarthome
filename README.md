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

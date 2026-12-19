# BCA152 - BLE Mesh Smart Home System

<p align="center">
  <img src="https://img.shields.io/badge/ESP32--S3%20%2B%20ESP32--WROOM-3%20boards-red">
  <img src="https://img.shields.io/badge/ESP--IDF-5.3.1-red">
  <img src="https://img.shields.io/badge/FreeRTOS-native%20APIs-brightgreen">
  <img src="https://img.shields.io/badge/PlatformIO-project-orange">
  <img src="https://img.shields.io/badge/BLE%20Mesh-3%20nodes-blue">
  <img src="https://img.shields.io/badge/unit%20tests-12%20native%20%2B%206%20on--device-brightgreen">
  <img src="https://img.shields.io/badge/cppcheck-0%20errors%20%7C%202%20warnings-yellow">
  <img src="https://img.shields.io/badge/builds-3%2F3%20passing-brightgreen">
  <img src="https://img.shields.io/badge/hardware-verified-brightgreen">
</p>

[Overview](#project-overview) · [Architecture](#system-architecture) · [Tasks](#task-design) · [Communication](#inter-task-communication) · [State Machine](#state-machine) · [Build](#building-the-project) · [Tests](#unit-testing) · [Verification](#functional-verification) · [Decisions](#engineering-decisions) · [Limits](#limitations) · [Demo Video](#demo-video)


## Project Overview

The BLE Mesh Smart Home System is an embedded Internet of Things (IoT) project developed using three ESP32 microcontrollers (two ESP32-S3 and one ESP32-WROOM-32), ESP-IDF, and PlatformIO.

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

- Wireless communication between three independent ESP32 nodes.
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

## System Architecture

The system follows a distributed IoT architecture consisting of three independent ESP32 nodes communicating through Bluetooth Low Energy Mesh.

Each node performs a dedicated function. The Light Sensor provides environmental input, the Switch controls the physical actuator, and the Gateway provides a Wi-Fi-based user interface.

### Architecture Diagram

![System Block Diagram](docs/architecture/system-block-diagram.png)

```mermaid
flowchart TD
    U[User / Web Browser]
    G[Gateway Node - ESP32-S3]
    L[Light Sensor Node - ESP32-S3]
    S[Switch Node - ESP32-WROOM-32]
    D[LM393 LDR Module]
    R[Active-Low Relay Module]
    N[nRF Mesh Mobile Application]

    U -->|Wi-Fi / HTTP| G
    G -->|BLE Mesh Generic OnOff Set| S
    S -->|Generic OnOff Status Acknowledgment| G
    D -->|Digital Input GPIO8| L
    L -->|BLE Mesh Generic OnOff Status| S
    S -->|GPIO4| R

    N -.->|Provisioning and Configuration| G
    N -.->|Provisioning and Configuration| L
    N -.->|Provisioning and Configuration| S
```

### Node Architecture

| Node | Unicast Address | Function |
|---|---|---|
| Gateway | 0x000A | Provides Wi-Fi connectivity and manual relay control |
| Switch | 0x000B | Receives BLE Mesh messages and controls the relay |
| Light Sensor | 0x0009 | Detects ambient light and publishes ON/OFF status |

### Automatic Control Flow

1. The LM393 LDR module detects the ambient light condition.
2. The Light Sensor reads the digital output through GPIO8.
3. The firmware detects a change between dark and bright conditions.
4. The Light Sensor publishes a Generic OnOff Status message.
5. The message is directed to the Switch node at address 0x000B.
6. The Switch receives the message and updates the relay output.
7. Darkness activates the relay, while brightness deactivates it.

### Manual Control Flow

1. The user connects to the Gateway through a web browser.
2. The user selects ON or OFF and submits the command.
3. The Gateway HTTP server processes the request.
4. The Gateway sends an acknowledged Generic OnOff Set message.
5. The Switch receives the command and updates the relay.
6. The Switch returns a Generic OnOff Status response.
7. The Gateway records the acknowledged state in its Serial Monitor.

### Network Configuration

The nRF Mesh mobile application is used to provision and configure the three nodes (two ESP32-S3 boards and one ESP32-WROOM-32).

All nodes operate within the same BLE Mesh network and use a shared Application Key for the relevant Generic OnOff models.

The Light Sensor publishes directly to the Switch unicast address. The Gateway also uses direct unicast addressing for acknowledged manual control commands.

### Configuration Persistence

Non-Volatile Storage (NVS) retains BLE Mesh provisioning information and model configuration.

Individual node restart tests verified that the devices could resume operation without requiring repeated provisioning.

### Communication Interfaces

| Interface | Purpose |
|---|---|
| BLE Mesh | Wireless communication between the ESP32 nodes |
| Wi-Fi | Gateway connection to the local wireless network |
| HTTP | Web-based manual relay control |
| GPIO | Light Sensor input, relay output, relay status LED, and attention LEDs |
| USB Serial | Firmware diagnostics and functional verification |
| NVS | Persistent BLE Mesh network configuration |

The Gateway is required for web-based manual control but is not required for direct Light Sensor-to-Switch communication.

## FreeRTOS Architecture

![FreeRTOS Architecture](docs/architecture/freertos-task-architecture.png)

The system uses the FreeRTOS kernel provided by ESP-IDF for task scheduling and concurrent operation.

| Task | Stack Size | Priority | Purpose |
|---|---|---|---|
| sensor_task | 4096 bytes | 5 | Monitor light conditions |
| reboot | configMINIMAL_STACK_SIZE | 1 | Restart after BLE Mesh reset |

The Light Sensor uses a 3-second initial delay and a 1-second sampling interval. BLE Mesh, Wi-Fi, and HTTP operations are handled through ESP-IDF services and callbacks.

## Hardware / Simulated Components

| Component | Quantity |
|---|---:|
| ESP32-S3 N16R8 (Light Sensor, Gateway) | 2 |
| ESP32-WROOM-32, 4 MB flash (Switch) | 1 |
| LM393 LDR module | 1 |
| 5V relay module | 1 |
| Attention / status LED | 3 |
| 330-ohm resistor | 3 |
| Arduino board (relay power supply) | 1 |
| Breadboards, jumper wires, and USB cables | As needed |

## Pin Configuration

![Hardware Wiring Diagram](docs/architecture/hardware-wiring-diagram.png)

### Light Sensor Node

| Component | ESP32-S3 Pin |
|---|---|
| LDR DO | GPIO8 |
| LDR VCC | 3.3V |
| LDR GND | GND |
| Attention LED | GPIO5 |

### Switch Node

| Component | ESP32-WROOM-32 Pin |
|---|---|
| Relay IN1 | GPIO4 |
| Relay logic VCC | 3.3V |
| Relay GND | GND |
| Relay status / attention LED | GPIO5 |

The GPIO5 LED follows the relay state (on while the relay is ON) and is forced on during BLE Mesh attention.

The active-low relay uses an external Arduino 5V supply connected to JD-VCC, with the jumper removed and common ground connected.

### Gateway Node

| Component | ESP32-S3 Pin |
|---|---|
| Attention LED | GPIO5 |

The Gateway communicates through Wi-Fi and BLE Mesh without additional sensors.

**Note:** The LM393 replaces the original TSL2561 sensor. Relay testing was performed without a mains load.

## Task Design

| Task | Function | Execution |
|---|---|---|
| sensor_task | Detect light changes and trigger BLE Mesh publication | Every 1 second |
| reboot | Restart the device after BLE Mesh reset | Event-triggered, with 5-second delay |

The Switch and Gateway use event-driven callbacks for relay control, BLE Mesh communication, Wi-Fi connectivity, and HTTP requests.

## Inter-Task Communication

![Data Flow Diagram](docs/architecture/data-flow-diagram.png)

The system uses callbacks and event-driven communication between application components.

| Communication | Mechanism |
|---|---|
| Light Sensor to BLE Mesh | Sensor state callback |
| BLE Mesh to Switch | Generic OnOff callback |
| Web Interface to BLE Mesh | HTTP request callback |
| Wi-Fi to Gateway | ESP-IDF event handler |
| BLE Mesh reset to reboot | FreeRTOS task creation |

No explicit application-level FreeRTOS queues, mutexes, or event groups were identified. Communication between physical nodes uses BLE Mesh messages.

## State Machine

![State Machine Diagram](docs/architecture/state-machine-diagram.png)

The system uses event-driven state transitions for automatic and manual relay control.

| Event | Resulting State |
|---|---|
| Light Sensor detects darkness | Relay ON |
| Light Sensor detects brightness | Relay OFF |
| Gateway receives ON command | Relay ON |
| Gateway receives OFF command | Relay OFF |

The relay starts in the OFF state. Subsequent sensor changes or manual commands update its state.

BLE Mesh provisioning and configuration are retained through NVS after restarting.

State transitions are implemented through callbacks and Boolean states rather than a dedicated state machine module.

## Repository Structure

```text
BCA152-BLE-Smarthome/
├── ch9/
│   ├── light_sensor/    # Light Sensor firmware
│   ├── switch/          # Relay Switch firmware
│   ├── gateway/         # Wi-Fi Gateway firmware
│   └── common/          # Shared BLE Mesh and LED modules
├── common/              # Shared libraries
├── docs/                # Technical documentation
├── .gitignore
└── README.md
```

Each node contains its own source files, PlatformIO configuration, and ESP-IDF settings.

## Getting Started

[Gateway Wi-Fi Configuration](docs/wifi-configuration.md)

Clone the repository:

```bash
git clone --recursive https://github.com/mariejunelomo/BCA152-BLE-Smarthome.git
cd BCA152-BLE-Smarthome
```

Install Visual Studio Code and PlatformIO.

## Building the Project

Build the Light Sensor:

```powershell
pio run -d ch9/light_sensor
```

Build the Switch:

```powershell
pio run -d ch9/switch
```

Configure Wi-Fi credentials and build the Gateway:

```powershell
$env:WIFI_SSID = "YOUR_WIFI_NAME"
$env:WIFI_PASS = "YOUR_WIFI_PASSWORD"
pio run -d ch9/gateway
```

Wi-Fi credentials are supplied through environment variables and must not be committed to GitHub.

### Final Build Results

| Node | RAM | Flash | Result |
|---|---:|---:|---|
| Light Sensor | 15.0% | 50.4% | PASS |
| Switch (ESP32-WROOM-32) | 16.6% | 50.4% | PASS |
| Gateway | 20.2% | 75.6% | PASS |

All three firmware projects compiled successfully.

[Detailed Build Verification](docs/build-verification.md)

## Running the Wokwi Simulation

Wokwi simulation was not implemented for this project.

Functional verification was performed using three physical ESP32 boards (two ESP32-S3, one ESP32-WROOM-32), an LM393 LDR module, a relay module, and the nRF Mesh mobile application.

Physical testing was used to verify BLE Mesh communication, Wi-Fi connectivity, and automatic and manual relay control.

## Unit Testing

Native C unit tests verify the shared hardware-independent logic using GCC.

| Test Category | Passed |
|---|---:|
| Light sensor interpretation | 4/4 |
| Light state transitions | 4/4 |
| Active-low relay control | 2/2 |
| Combined sensor and relay logic | 2/2 |
| **Total** | **12/12** |

Run the tests from the repository root:

```powershell
gcc -std=c11 -Wall -Wextra -Werror test/test_smarthome_logic/test_main.c -o "$env:TEMP\smarthome_tests.exe"
& "$env:TEMP\smarthome_tests.exe"
```

- [Unit Test Source](test/test_smarthome_logic/test_main.c)
- [Unit Test Results](docs/results/unit-test-results.txt)

These tests verify shared program logic without requiring physical hardware.

### On-Device Unit Tests (PlatformIO)

The Switch project also runs Unity tests for the shared `smarthome_logic.h` on the ESP32 board:

```powershell
cd ch9/switch
pio test
```

| Test | Result |
|---|---|
| Relay ON drives GPIO LOW (active-low) | PASSED |
| Relay OFF drives GPIO HIGH | PASSED |
| Dark detection, module HIGH when dark | PASSED |
| Dark detection, module LOW when dark | PASSED |
| Light change detected | PASSED |
| Same light state ignored | PASSED |
| **Total** | **6/6** |

`pio test` uploads a test firmware to the Switch, so upload the application again afterwards with `pio run -e esp32dev -t upload`. The same tests can run on the PC with `pio test -e native`.

- [On-Device Test Source](ch9/switch/test/test_logic/test_main.c)

## Static Code Analysis

Application source code was analyzed using Cppcheck 2.22.0.

| Metric | Initial | Updated |
|---|---:|---:|
| Files analyzed | 13 | 13 |
| Errors | 0 | 0 |
| Warnings | 12 | 2 |

Ten application warnings were resolved, resulting in an 83.3% warning reduction.

The remaining warnings relate to intentional unit test assertions.

- [Analysis Findings](docs/static-analysis.md)
- [Initial Results](docs/results/static-analysis-results.txt)
- [Updated Results](docs/results/static-analysis-updated.txt)

### PlatformIO Check (Switch)

Running `pio check` in `ch9/switch` reports 0 HIGH, 0 MEDIUM, and 5 LOW defects. All five are `unusedFunction` style notes for functions that are called by ESP-IDF (`app_main`) or from other source files and callbacks (`init_hw`, `init_ble`, `switch_set`, `switch_get`).

## Functional Verification

See the [Functional Test Plan](docs/test-plan.md) for test procedures and acceptance criteria.

| Test | Expected Result | Status |
|---|---|---|
| BLE Mesh provisioning | All three nodes provisioned | Passed |
| Attention LED | Individual node identification | Passed |
| Web interface ON | Relay activates | Passed |
| Web interface OFF | Relay deactivates | Passed |
| LDR dark detection | Relay activates automatically | Passed |
| LDR bright detection | Relay deactivates automatically | Passed |
| Gateway restart | Wi-Fi and manual control restored | Passed |
| Light Sensor restart | Publication configuration retained | Passed |
| Switch restart | Relay control restored | Passed |

All four primary relay control scenarios were successfully demonstrated.

The hardware setup, serial logs, screenshots, and video demonstration were collected as verification evidence.

Additional test records:

- [Light Sensor Integration](docs/light-sensor-integration.md)
- [BLE Mesh Persistence](docs/ble-mesh-persistence.md)

## Engineering Decisions

| Decision | Reason |
|---|---|
| ESP32-S3 migration | Adapt to available hardware |
| ESP-IDF 5.3.1 | Resolve BLE Mesh compatibility issues |
| LM393 LDR module | Substitute unavailable TSL2561 sensor |
| GPIO8 and GPIO5 | Adapt pin assignments for ESP32-S3 |
| External 5V relay supply | Ensure reliable relay operation |
| Direct unicast addressing | Improve targeted BLE Mesh communication |
| Acknowledged ON/OFF commands | Confirm Switch response |
| NVS configuration storage | Retain provisioning after restart |
| Environment variables | Keep Wi-Fi credentials out of source code |

## Limitations

- LM393 provides digital light detection instead of calibrated lux measurements.
- Relay operation was tested without a mains load.
- Light Sensor and Gateway flash configuration uses 8MB of the available 16MB; the Switch uses its full 4MB.
- Occasional BLE Mesh acknowledgment timeouts may occur.
- Gateway control requires a local Wi-Fi connection.

## Future Improvements

- Integrate the original TSL2561 light sensor.
- Resolve Switch serial diagnostics.
- Add configurable light thresholds and periodic status updates.
- Improve BLE Mesh communication reliability.
- Add web interface authentication and relay status feedback.
- Utilize the full ESP32-S3 flash capacity.

## References and Acknowledgments

- [Internet of Things with ESP32 - Chapter 9](https://github.com/PacktPublishing/Internet-of-Things-with-ESP32)
- [ESP-IDF Documentation](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32s3/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP BLE Mesh Documentation](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32s3/api-reference/bluetooth/esp-ble-mesh.html)
- [Nordic Semiconductor nRF Mesh](https://github.com/NordicSemiconductor/Android-nRF-Mesh-Library)

### Acknowledgments

This project was developed as part of the BCA152 laboratory activity, based on Chapter 9, Making Your Home Smart.

The original implementation was adapted for ESP32-S3 hardware and the available electronic components.

## Software Requirements

| Software | Configuration |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO | Build and upload |
| ESP-IDF | v5.3.1 |
| Espressif32 Platform | v6.9.0 |
| Board Profile | esp32-s3-devkitc-1 (Light Sensor, Gateway), esp32dev (Switch) |
| nRF Mesh | BLE Mesh provisioning |
| Git and GitHub | Version control |

## Node Design

| Node | Responsibilities |
|---|---|
| Light Sensor | Digital light detection and BLE Mesh publication |
| Switch | Message reception and active-low relay control |
| Gateway | Wi-Fi, HTTP server, and acknowledged ON/OFF commands |

Each node uses modular firmware for hardware control, BLE Mesh communication, and device initialization.

## BLE Mesh Models and Communication

| Node | BLE Mesh Model | Address |
|---|---|---|
| Light Sensor | Generic OnOff Server | 0x0009 |
| Gateway | Generic OnOff Client | 0x000A |
| Switch | Generic OnOff Server and Client | 0x000B |

### Communication Configuration

- Network: Primary Network Key
- Application Key: App Key 1 (index 0)
- Publication destination: Switch (0x000B)
- Message TTL: 3
- Addressing: Direct unicast
- Configuration storage: NVS

The Light Sensor publishes status messages, while the Gateway sends acknowledged ON/OFF commands to the Switch.

## System Operation

| Condition or Command | Relay State |
|---|---|
| Dark condition detected | ON |
| Bright condition detected | OFF |
| Web interface ON command | ON |
| Web interface OFF command | OFF |

The Light Sensor publishes messages when the light condition changes. The Gateway provides manual control and receives Switch acknowledgments.

BLE Mesh configuration is retained after device restarts through NVS.

## Firmware Upload

Identify the available USB ports:

```powershell
pio device list
```

Upload each node:

```powershell
pio run -d ch9/light_sensor -t upload --upload-port COM5
pio run -d ch9/switch -t upload --upload-port COM8
pio run -d ch9/gateway -t upload --upload-port COM4
```

Set the Gateway Wi-Fi environment variables before uploading.

## Serial Monitoring

```powershell
pio device monitor --port COM5 --baud 115200   # Light Sensor
pio device monitor --port COM4 --baud 115200   # Gateway
pio device monitor --port COM8 --baud 115200   # Switch
```

All three nodes provide diagnostic logs for BLE Mesh communication and relay control. The Switch logs each received command (`Received switch command: ON/OFF`) and light sensor update (`sensor state changed`).

COM port assignments may vary between computers. The Switch `platformio.ini` sets COM8 as its upload, monitor, and test port.

## BLE Mesh Provisioning

1. Open the nRF Mesh mobile application.
2. Provision the Gateway, Switch, and Light Sensor nodes.
3. Add and bind the Application Key to their Generic OnOff models.
4. Set the Light Sensor publication address to the Switch (0x000B) with TTL 3.
5. Verify each node using the attention LED identification feature.

## Web Interface

Connect to the same Wi-Fi network as the Gateway and open its assigned IP address in a web browser.

During testing, the Gateway used http://172.20.10.3/.

Select ON or OFF and press Submit to control the relay. Successful acknowledgments are displayed in the Gateway Serial Monitor.

The Gateway IP address may change depending on the network.

## Project Demonstration and Evidence

![Complete Hardware Setup](evidence/hardware/01-complete-system.jpg)

### Demo Video

https://github.com/user-attachments/assets/43be9eef-6698-473f-93a7-7b0889c4a042

Full-resolution version (1080p): [BCA152-Lab2-BLE-Mesh-Demo.mp4](evidence/video/BCA152-Lab2-BLE-Mesh-Demo.mp4)

The video covers provisioning, website control, light-sensor automation, the attention LED, persistence after reset, and `pio test` on the switch.

The system will be demonstrated live during the laboratory presentation.

- [Hardware Verification](docs/hardware-verification.md)
- [BLE Mesh Network](evidence/screenshots/09-ble-mesh-network.jpg)
- [Functional Test Plan](docs/test-plan.md)
- [Firmware Build Results](docs/build-verification.md)

## Project Status

Implementation, functional testing, and documentation are complete, subject to the documented limitations.












 - [Technical Report](docs/technical-report.pdf)


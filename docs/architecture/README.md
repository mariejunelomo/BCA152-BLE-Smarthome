# System Architecture Documentation

This directory contains architecture diagrams for the BCA152 BLE Mesh Smart Home System.

## Architecture Diagrams

| Diagram | Description |
|---|---|
| System Block Diagram | Three-node BLE Mesh architecture |
| Hardware Wiring Diagram | ESP32-S3 and peripheral connections |
| FreeRTOS Architecture | Application tasks and event-driven services |
| Data Flow Diagram | Automatic and manual control communication |
| State Machine Diagram | Relay ON and OFF state transitions |

The diagrams represent the actual ESP32-S3 implementation and physical hardware configuration.

## System Block Diagram

![System Block Diagram](system-block-diagram.png)

The diagram illustrates automatic sensor-based control, manual web control, and BLE Mesh communication between the three ESP32-S3 nodes.

## Hardware Wiring Diagram

![Hardware Wiring Diagram](hardware-wiring-diagram.png)

The system uses three ESP32-S3 boards, an LM393 LDR module, an active-low relay, and attention LEDs.

An external Arduino 5V supply powers the relay coil through JD-VCC. The jumper is removed, and the ESP32-S3 and Arduino share a common ground.

Relay verification was performed without a mains load.

## FreeRTOS Architecture Diagram

![FreeRTOS Architecture](freertos-task-architecture.png)

The Light Sensor uses a periodic FreeRTOS task for light detection. The shared BLE Mesh module creates a reboot task when required.

The Switch and Gateway rely on ESP-IDF services and event-driven callbacks for BLE Mesh, Wi-Fi, HTTP, and relay control.

## Data Flow Diagram

![Data Flow Diagram](data-flow-diagram.png)

The Light Sensor publishes status messages when light conditions change. The Gateway sends acknowledged ON/OFF commands through BLE Mesh.

The Switch processes both communication paths and updates the active-low relay through GPIO4.

## State Machine Diagram

![State Machine Diagram](state-machine-diagram.png)

The relay initializes in the OFF state. Light condition changes and manual BLE Mesh commands trigger transitions between ON and OFF.

The active-low relay uses GPIO4 LOW for ON and GPIO4 HIGH for OFF. State transitions are handled through callbacks and Boolean states.

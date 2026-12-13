# Hardware Verification

## Physical Implementation

The system consists of three ESP32-S3 nodes communicating through BLE Mesh.

### Complete System

![Complete System](../evidence/hardware/01-complete-system.jpg)

### Light Sensor Node

![Light Sensor](../evidence/hardware/02-light-sensor-node.jpg)

The LM393 LDR module detects dark and bright conditions.

### Switch Node

![Switch Node](../evidence/hardware/03-switch-node.jpg)

The ESP32-S3 controls an active-low relay module with an external 5V power supply provided by an Arduino board.

### Gateway Node

![Gateway Node](../evidence/hardware/04-gateway-node.jpg)

The Gateway provides Wi-Fi web access and BLE Mesh relay control.

## BLE Mesh Network

![BLE Mesh Network](../evidence/screenshots/09-ble-mesh-network.jpg)

| Node | Unicast Address |
|---|---|
| Gateway | 0x0007 |
| Switch | 0x0008 |
| Light Sensor | 0x0009 |

## Functional Verification Results

| ID | Test | Result |
|---|---|---|
| FT01 | BLE Mesh provisioning | PASS |
| FT02 | Attention LED identification | PASS |
| FT03 | Web interface relay ON | PASS |
| FT04 | Web interface relay OFF | PASS |
| FT05 | Dark condition relay ON | PASS |
| FT06 | Bright condition relay OFF | PASS |
| FT07 | Repeated automatic switching | PASS |
| FT08 | Gateway restart persistence | PASS |
| FT09 | Light Sensor restart persistence | PASS |
| FT10 | Switch restart persistence | PASS |
| FT11 | BLE Mesh command acknowledgment | PASS |

Results are based on previously completed physical hardware tests.

## Additional Evidence

- [Gateway Provisioning](../evidence/logs/06-gateway-provisioning.png)
- [Gateway Restart](../evidence/logs/07-gateway-restart-verification.png)
- [Manual Control](../evidence/logs/08-manual-control-verification.png)

## Project Demonstration

A live hardware demonstration will be conducted during the laboratory presentation.

A prerecorded demonstration video is not included in this repository.

## Limitations

- Switch serial monitoring remains unresolved.
- The LM393 module provides digital light detection instead of lux measurements.
- No mains-powered appliance was connected.
- Final corrected firmware has not been physically retested.

## Conclusion

Previously completed hardware testing demonstrated manual control, automatic light-based control, BLE Mesh communication, and provisioning persistence.

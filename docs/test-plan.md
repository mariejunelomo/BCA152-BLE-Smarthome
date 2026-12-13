# BLE Mesh Smart Home - Test Plan

## 1. Objective

Verify the functionality, communication, reliability, and control behavior of the three-node BLE Mesh Smart Home System.

## 2. Test Environment

- Three ESP32-S3 N16R8 boards
- LM393 LDR module
- Active-low relay module
- External Arduino 5V relay supply
- ESP-IDF 5.3.1
- PlatformIO
- nRF Mesh mobile application
- Local Wi-Fi network
- Web browser

## 3. Functional Test Cases

| Test ID | Test Case | Procedure | Expected Result |
|---|---|---|---|
| FT-01 | BLE Mesh provisioning | Provision all three nodes | All nodes join the network |
| FT-02 | Node identification | Activate Identify in nRF Mesh | Attention LED responds |
| FT-03 | Manual ON | Select ON in web interface | Relay activates |
| FT-04 | Manual OFF | Select OFF in web interface | Relay deactivates |
| FT-05 | Dark detection | Cover the LDR | Relay activates automatically |
| FT-06 | Bright detection | Uncover the LDR | Relay deactivates automatically |
| FT-07 | Repeated operation | Repeat dark and bright transitions three times | Relay responds correctly |
| FT-08 | Gateway restart | Restart Gateway | Wi-Fi and manual control restored |
| FT-09 | Light Sensor restart | Restart Light Sensor | Publication configuration retained |
| FT-10 | Switch restart | Restart Switch | Relay control restored |
| FT-11 | Command acknowledgment | Send manual ON/OFF commands | Gateway receives Switch status |

## 4. Unit Tests

| Test ID | Test Case | Expected Result |
|---|---|---|
| UT-01 | Dark input interpretation | ON state |
| UT-02 | Bright input interpretation | OFF state |
| UT-03 | Active-low relay ON | GPIO LOW |
| UT-04 | Active-low relay OFF | GPIO HIGH |
| UT-05 | Light condition changes | Publication triggered |
| UT-06 | Unchanged light condition | No new publication |

## 5. Static Code Analysis

- Inspect application source files using Cppcheck.
- Review warnings and potential defects.
- Record analysis findings.
- Rebuild all three firmware projects.

## 6. Acceptance Criteria

- All three nodes can communicate through BLE Mesh.
- Automatic and manual relay control operate correctly.
- Provisioning configuration survives individual node restarts.
- All three firmware projects compile successfully.
- Planned unit tests and static analysis results are recorded separately.

## 7. Existing Verification Evidence

- [Light Sensor Integration](light-sensor-integration.md)
- [BLE Mesh Persistence](ble-mesh-persistence.md)
- [Screenshots](../evidence/screenshots/)
- [Serial Logs](../evidence/logs/)

## 8. Test Limitations

Physical relay testing was performed without a mains load.

Switch serial output remained unresolved. Relay operation was verified through physical observation and Gateway acknowledgments.

Automated unit testing is complete with 12 passing tests. Static analysis is complete with zero reported errors and two remaining unit test warnings.



# BLE Mesh Persistence Verification

## Objective

Verify that the Smart Home nodes retain their BLE Mesh provisioning and configuration after restarting, without requiring repeated provisioning through the nRF Mesh application.

## Testing Environment

| Component | Configuration |
|---|---|
| Microcontroller | ESP32-S3 |
| Framework | ESP-IDF 5.3.1 |
| Platform | espressif32@6.9.0 |
| Provisioning application | nRF Mesh |
| Configuration storage | Non-Volatile Storage (NVS) |
| Gateway address | 0x0007 |
| Switch address | 0x0008 |
| Light Sensor address | 0x0009 |

## 1. Light Sensor Persistence Test

The Light Sensor was restarted to verify that its provisioning information and publication settings were retained.

### Serial Monitor Evidence

```text
app.ble: NVS initialization result: ESP_OK
app.ble: provisioned. addr: 0x0009
app.ble: Pub address: 0x0008, AppKey index: 0, TTL: 3
app.ble: Publishing sensor state: ON (dark)
app.ble: Publish accepted by BLE Mesh stack
app.ble: Publishing sensor state: OFF (bright)
app.ble: Publish accepted by BLE Mesh stack
```

### Results

- NVS initialization was successful.
- The assigned unicast address was retained.
- The publication destination was retained.
- The Application Key index and TTL were retained.
- Sensor status messages were accepted by the BLE Mesh stack after restarting.

Status: PASSED

## 2. Gateway Persistence Test

The Gateway was restarted to verify automatic Wi-Fi reconnection, retained BLE Mesh provisioning, and communication with the Switch.

### Serial Monitor Evidence

```text
app.ble: provisioned. addr: 0x0007
app.ble: Gateway already provisioned
app.ip: IP Address: 172.20.10.3
gateway: wifi connected
```

### Manual ON Command

```text
app.web: switch_state=ON
app.ble: Sending ON to Switch 0x0008
app.ble: Command submitted to BLE Mesh stack
app.ble: Switch acknowledged. State: ON
```

### Manual OFF Command

```text
app.web: switch_state=OFF
app.ble: Sending OFF to Switch 0x0008
app.ble: Command submitted to BLE Mesh stack
app.ble: Switch acknowledged. State: OFF
```

Status: PASSED

## 3. Switch Communication Verification

The Switch successfully acknowledged ON and OFF commands from the Gateway after the Gateway restart.

The native USB Serial JTAG console was configured for the Switch node. However, serial output remained unavailable during testing.

Independent Switch restart persistence and physical relay operation after restarting still require final confirmation.

## 4. Verification Summary

| Test | Result |
|---|---|
| Light Sensor NVS initialization | PASSED |
| Light Sensor provisioning persistence | PASSED |
| Light Sensor publication persistence | PASSED |
| Light Sensor message publication after restart | PASSED |
| Gateway provisioning persistence | PASSED |
| Gateway automatic Wi-Fi reconnection | PASSED |
| Gateway web interface accessibility | PASSED |
| Gateway ON command acknowledgment | PASSED |
| Gateway OFF command acknowledgment | PASSED |
| Independent Switch restart persistence | Pending confirmation |
| Physical relay operation after device restart | Pending confirmation |
| Switch Serial Monitor output | Unresolved |

## 5. Testing Observations

An intermittent BLE Mesh acknowledgment timeout occurred during the initial Gateway restart test.

```text
BLE_MESH: Receive generic status message timeout
```

The subsequent retest successfully received acknowledgments for both ON and OFF commands.

This indicates that communication was restored during retesting, although long-term communication reliability has not yet been established.

## 6. Engineering Limitations

- The Switch Serial Monitor output remains unresolved.
- An intermittent acknowledgment timeout was observed.
- The Gateway uses the configured Switch unicast address 0x0008.
- The ESP32-S3 boards have 16 MB of physical flash, while the firmware is configured for 8 MB.
- Relay testing was performed without a mains-voltage load.

## Conclusion

The Light Sensor and Gateway successfully retained their BLE Mesh configuration after restarting. The Gateway automatically reconnected to Wi-Fi and successfully communicated with the Switch without repeated provisioning.

Independent Switch restart persistence and physical relay verification remain part of the final functional demonstration.
## Final Switch Restart Verification

The Switch retained its BLE Mesh configuration after restarting.
Manual ON/OFF commands and physical relay operation were verified without re-provisioning.

Result: Passed based on physical observation and Gateway acknowledgments.
Switch serial output remains unresolved.

# Light Sensor Integration

## Objective

Verify automatic relay control through BLE Mesh communication between the Light Sensor and Switch nodes.

## Hardware Configuration

| Component | Configuration |
|---|---|
| Microcontroller | ESP32-S3 |
| Light sensor | LM393 LDR module |
| Digital output | GPIO8 |
| Sensor supply | 3.3V |
| Attention LED | GPIO5 |
| Relay control | GPIO4 |
| Relay logic | Active LOW |

## BLE Mesh Configuration

| Parameter | Value |
|---|---|
| Light Sensor address | 0x0009 |
| Switch address | 0x0008 |
| Gateway address | 0x0007 |
| Application Key index | 0 |
| Publication address | 0x0008 |
| Publication TTL | 3 |
| Publishing model | Generic OnOff Server (0x1000) |
| Receiving model | Generic OnOff Client (0x1001) |

## System Operation

The Light Sensor monitors the digital output of the LM393 LDR module approximately every second.

When darkness is detected, the sensor publishes an ON status message to the Switch node. When brightness is detected, it publishes an OFF status message.

The Switch processes the received BLE Mesh status and controls the relay accordingly.

## Functional Verification

| Test | Expected Result | Status |
|---|---|---|
| Cover the LDR | Relay ON | PASSED |
| Expose the LDR to light | Relay OFF | PASSED |
| Repeat dark and bright conditions | Correct relay response | PASSED |
| Sensor status publication | Accepted by BLE Mesh stack | PASSED |
| Manual Gateway control | Relay responds to ON and OFF commands | PASSED |

## Serial Monitor Evidence

### Dark Condition

```text
sensor: light is LOW (dark)
app.ble: Pub address: 0x0008, AppKey index: 0, TTL: 3
app.ble: Publishing sensor state: ON (dark)
app.ble: Publish accepted by BLE Mesh stack
```

### Bright Condition

```text
sensor: light is HIGH (bright)
app.ble: Pub address: 0x0008, AppKey index: 0, TTL: 3
app.ble: Publishing sensor state: OFF (bright)
app.ble: Publish accepted by BLE Mesh stack
```

## Engineering Decisions

The LM393 LDR module was used as an alternative to the original TSL2561 light sensor. GPIO8 was selected for compatibility with the ESP32-S3.

Direct unicast publication to the Switch address was configured to establish automatic relay control.

## Limitations

- The LM393 module provides digital bright and dark detection rather than calibrated lux measurements.
- The sensor publishes when the detected light condition changes.
- The Switch serial output remains unresolved despite configuring the native USB Serial JTAG console.
- Relay testing was performed without a mains-voltage load.

## Conclusion

Automatic light-based relay control was successfully implemented and verified using BLE Mesh communication between the Light Sensor and Switch nodes.
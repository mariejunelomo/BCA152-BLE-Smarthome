# Firmware Build Verification

## Build Environment

- Verification date: December 13, 2026
- Board: ESP32-S3-DevKitC-1
- Framework: ESP-IDF 5.3.1
- Platform: Espressif32 6.9.0
- Build system: PlatformIO
- Available RAM: 327680 bytes
- Application partition: 2097152 bytes
- Configured flash capacity: 8 MB

## Build Results

| Node | RAM Used | RAM Usage | Flash Used | Flash Usage | Build Time | Result |
|---|---:|---:|---:|---:|---:|---|
| Light Sensor | 48996 B | 15.0% | 1056208 B | 50.4% | 33.35 s | PASS |
| Switch | 48908 B | 14.9% | 1054552 B | 50.3% | 6.77 s | PASS |
| Gateway | 66068 B | 20.2% | 1584796 B | 75.6% | 201.78 s | PASS |

## Build Evidence

- [Light Sensor Build](results/light-sensor-build.txt)
- [Switch Build](results/switch-build.txt)
- [Gateway Build](results/gateway-build.txt)

## Observations

- All three firmware projects compiled successfully.
- All firmware images fit within the configured application partition.
- The Gateway has the highest memory usage.
- The Gateway uses both Wi-Fi and BLE Mesh communication.
- Build verification was performed after static analysis corrections.

## Limitations

- Placeholder Wi-Fi credentials were used for the Gateway build.
- Build success does not independently verify hardware operation.
- The reported flash percentages refer to the application partition.
- Build durations may vary depending on incremental compilation.

## Conclusion

All three firmware projects passed final compilation verification.

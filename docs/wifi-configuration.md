# Gateway Wi-Fi Configuration

## Requirements

- ESP32-S3 Gateway
- PlatformIO
- ESP-IDF 5.3.1
- 2.4 GHz Wi-Fi network

## Setup

Copy the example configuration to a local configuration file.

    Copy-Item ch9/gateway/wifi-config.example.ps1 ch9/gateway/wifi-config.ps1

Edit the local file and enter your Wi-Fi credentials.

    notepad ch9/gateway/wifi-config.ps1

Load the configuration and build the firmware.

    . .\ch9\gateway\wifi-config.ps1

    pio run -d ch9/gateway

## Security

- Only placeholder credentials are committed.
- The local configuration is excluded through .gitignore.
- Actual credentials must not be published.
- Credentials are embedded in the compiled Gateway firmware.

## Verification Results

| Metric | Result |
|---|---|
| Compilation | PASS |
| RAM usage | 20.2% |
| Flash usage | 75.6% |
| Build duration | 7.97 seconds |

The example configuration successfully compiled using placeholder credentials.

Actual Wi-Fi connectivity was not tested during this verification.

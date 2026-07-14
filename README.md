# ESP32 IR Remote

ESP32-based web server for sending IR commands.

## Overview
- **Hardware**: ESP32, IR LED.
- **Protocol**: NEC (configurable in code).
- **Interface**: Built-in web server served via HTTP.
- **Discovery**: Supports mDNS (`http://light-ir.local`).

## Setup
1. Define Wi-Fi credentials in `credentials.h`:
   ```cpp
   #define WIFI_SSID "..."
   #define WIFI_PASSWORD "..."

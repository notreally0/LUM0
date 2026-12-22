# LUM0


LUM0 is a Bluetooth-controlled smart-light project. An Android app sends commands to an ESP32, which controls a single-channel relay module.

## Circuit diagram

The project owner will add the final circuit image here:

<img width="1400" height="960" alt="LUM0-circuit-diagram" src="https://github.com/user-attachments/assets/11b7c61a-09a3-477f-9a5f-71255e69915c" />

## Hardware target

The firmware in this repository targets the **original ESP32 / ESP32-WROOM development board** and uses Bluetooth Classic SPP.

- ESP32 relay-control signal: **GPIO23**
- Bluetooth device name: **LUM0**
- Relay logic: **active-HIGH**, matching the behavior tested on this relay module
- Relay commands: `ON`, `OFF`, and `STATUS`

> **Board mismatch to resolve in the diagram:** the currently shared drawing labels the board as **ESP32-C3-DevKitC-02**. That is not the same chip as the original ESP32 target used by this firmware. ESP32-C3 does not support Bluetooth Classic SPP and does not have GPIO23. The diagram must be updated to show the actual original ESP32 board and its pinout before it is treated as the project's wiring reference.

## Repository layout

```
LUM0/
├── firmware/
│   └── esp32-classic/
│       └── LUM0.ino
└── assets/
    └── LUM0-circuit-diagram.png   # add the final diagram here
```

## Firmware

Open `firmware/esp32-classic/LUM0.ino` in the Arduino IDE.

Select an original ESP32 board target (not ESP32-C3). The sketch starts a Bluetooth Classic SPP device named **LUM0** and listens for newline-terminated commands.

### Bluetooth protocol

| Command | ESP32 response | Action |
|---|---|---|
| `ON` | `LIGHT:ON` | Request light ON |
| `OFF` | `LIGHT:OFF` | Request light OFF |
| `STATUS` | `LIGHT:ON` or `LIGHT:OFF` | Report the last commanded state |

The Android app is planned in MIT App Inventor and should connect to the paired **LUM0** Bluetooth device using Bluetooth Classic SPP.

## Status

- [x] ESP32 Classic firmware added
- [x] Bluetooth device name set to LUM0
- [x] ON / OFF / STATUS command handling
- [ ] Add final circuit diagram
- [ ] Build the MIT App Inventor Android app
- [ ] Test app-to-device communication

## Scope

This repository documents the low-voltage controller and its software. The AC mains/load portion is not a construction-ready wiring guide; mains-side design and installation must be completed and checked by a qualified electrician.

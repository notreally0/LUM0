# LUM0

A Bluetooth-controlled smart-light project built around an ESP32 development board and a single-channel relay module.

LUM0 is intended to let an Android phone switch a connected light ON and OFF over Bluetooth.

## Circuit diagram

![LUM0 circuit diagram](assets/LUM0-circuit-diagram.jpg)

## Components shown

- ESP32-C3-DevKitC-02 development board (the exact board named in the supplied diagram)
- Single-channel relay module
- AC light bulb / load
- AC supply symbol

## Connections represented in the supplied drawing

The diagram labels the relay control terminals as **VCC**, **SIG**, and **GND**, and shows the relay module beside an ESP32-C3-DevKitC-02 pinout.

**Important pinout correction:** this is an ESP32-C3 board, not the original ESP32 Classic. The ESP32-C3 does not have GPIO23. In the supplied drawing, the long SIG trace appears to meet a pad labelled GND rather than a GPIO. Therefore, the drawing is preserved as the supplied project reference, but its control wiring must not be treated as a verified working pin map.

Before building, identify the exact relay module and board revision, then verify every low-voltage connection against their manufacturer pinout documents. Do not infer a GPIO from the wire's visual route.

## Project status

- [x] Initial circuit concept documented
- [x] Reference diagram added
- [ ] Verify exact relay-module model and terminal labels
- [ ] Confirm the correct ESP32-C3 GPIO for the relay signal
- [ ] Complete and test the Android Bluetooth controller
- [ ] Validate the complete design

## Firmware / app protocol

Planned Bluetooth commands:

- `ON` — request light ON
- `OFF` — request light OFF
- `STATUS` — request the current state

Planned responses:

- `LIGHT:ON`
- `LIGHT:OFF`

The ESP32 Bluetooth device name and Android app name are **LUM0**.

## Notes

This repository documents the project and its current reference drawing. The AC load section is not a construction-ready mains wiring instruction. Have any mains-side design, wiring, enclosure, and testing handled and checked by a qualified electrician.

# a2-usb-joystick

Apple ][+ daughter board for USB HID Joystick

[Watch the USB joystick adapter in action on YouTube](https://youtube.com/shorts/lYhcLQRMNXE?si=I6Ws3qTPH41plsMq)

## Hardware

[View the schematic](hardware/a2-usb-joystick.svg) or [open the editable KiCad 10 project](hardware/a2-usb-joystick.kicad_pro).

The schematic uses the Apple II+ 16-pin game socket. Nano A4 connects to `/STROBE` on socket pin 5. A5 is unconnected. Nano D8 (BTN3) connects to socket pin 9, which serves as PB3 on the Apple IIgs only. For the 3.3 V USB Host Mini shown in the photos, the drawing adds SN74LVC125A and SN74AHCT125 level shifters and shows four 100 nF bypass capacitors. Check that the Mini's USB VBUS pad is isolated from its 3.3 V rail before connecting VBUS to +5 V.

### Reserved game-port signals

The joystick uses `PDL0` and `PDL1` for its axes and `BTN0` and `BTN1` for its buttons. The remaining signals below are reserved for future use.

- `PDL2` and `PDL3` are unconnected on the adapter.
- `BTN2` and `BTN3` are wired outputs that the firmware holds low.
- `ANN0` through `ANN3` and `/STROBE` are wired as Nano inputs. The current firmware leaves them idle.

### Bill of Materials

- Arduino Nano
- USB Host Shield for Arduino
- 2 x MCP42100 Digital Potentiometers
- 2 x 5.6 kΩ resistors (one in series with each paddle input)
- 2 x 570 ohm resistors
- Optional: 16pin DIP socket for Apple ][+ motherboard game port
- Optional: 2x5pin IDC Female Connector and and 2x5pin IDC to DB-9 cable
- Optional: DB-9 Female Connector and DB-9 cable for Apple ][+ Joystick port
- and USB HID Joystick

## Firmware

### Build

1. Install the Arduino IDE from https://www.arduino.cc/en/software
2. Install Arduino:AVR Board
3. Install USB Host Shield Library 2.0
4. Compile & Upload
5. Enjoy!

### USB serial configuration

Connect to the Nano at 115200 baud to map the joystick controls, trim both Apple
paddles, and save the profile. [USB serial configuration guide](CONFIGURATION.md)

## Build photos

**Component side** — The two MCP42100 digital potentiometers sit beside the USB Host Shield and Arduino Nano.

![Component side of the adapter with two socketed MCP42100 chips, the USB Host Shield, the Arduino Nano, and the ribbon cable](a2-usb-joystick-top.jpg)

**Solder side** — Point-to-point wiring on the underside of the perfboard.

![Underside of the perfboard showing the red hookup wires and solder joints](a2-usb-joystick-btm.jpg)

## References

- [Understanding Apple //e](https://www.callapple.org/books-3/understanding-the-apple-iie/)
- [RetroConnector](https://github.com/option8/RetroConnector)

---
May the **SOURCE** be with you...

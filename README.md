# a2-usb-joystick

Apple ][+ daughter board for USB HID Joystick

[Watch the USB joystick adapter in action on YouTube](https://youtube.com/shorts/lYhcLQRMNXE?si=I6Ws3qTPH41plsMq)

## Hardware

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

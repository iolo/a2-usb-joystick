## Paddle calibration

For serial monitor setup, axis and button mapping, paddle trims, and saving or
restoring the single profile, see the [USB serial configuration guide](../../CONFIGURATION.md).

The EEPROM header starts with `A2JS` and version `1`. On startup, a blank
EEPROM or an unrecognized format uses the built-in settings until you save.

## pinouts

### Apple ][+ game socket(16pin DIP)

```
          ^
          | rear(slot)
       -------
 BTN3 |9     8| GND
 PDL1 |10    7| PDL2
 PDL3 |11    6| PDL0
 ANN3 |12    5| /STROBE $C040
 ANN2 |13    4| BTN2
 ANN1 |14    3| BTN1
 ANN0 |15    2| BTN0
  N/C |16    1| +5V
       ---^---
          | front(keyboard)
          v
```

The adapter wires D8 (BTN3) to pin 9. Only the Apple IIgs uses that pin as PB3.
The firmware currently maps USB button presses to BTN0 and BTN1 and holds BTN2 and BTN3 low.

### Arduino Nano

```
                     USB
                  ---|  |---
 SCK UHS <-- SCK |16      15| D12 MISO --> UHS MISO
     UHS <-- 3V3 |17      14| D11 MOSI --> UHS MOSI
             REF |18      13| D10 SS --> UHS SS
 A2 ANN0  <-- A0 |19      12| D9 --> UHS INT
 A2 ANN1  <-- A1 |20      11| D8 --> A2 BTN3
 A2 ANN2  <-- A2 |21      10| D7 --> A2 BTN2
 A2 ANN3  <-- A3 |22       9| D6 --> A2 BTN1
 A2 /STRB <-- A4 |23       8| D5 --> A2 BTN0
      N/C <-- A5 |24       7| D4 --> POT (MO)SI
          x-- A6 |25       6| D3 --> POT SCK
          x-- A7 |26       5| D2 --> POT /CS
      UHS <-- 5V |27       4| GND
     UHS <-- RST |28       3| RST
             GND |29 x x x 2| RX0 -->
             VIN |30 x x x 1| TX1 -->
                  ----------
```

### USB Host Shield

```
                   USB
               ---|    |---
  Nano <-- SS |o   VBUS o o| INT --> Nano
Nano <-- MOSI |o    INT x x|
Nano <-- MISO |o    GPX x x|
 Nano <-- SCK |o    RST o x|
              |x        x x|
              |x          x|
              |x          x|
              |x          x|
Nano <-- 3.3V |o x x  x x x| GND
              |x x x  x x x| RST --> Nano
          GND |x x x  x x x|
              |x x x  x x x|
               -------------
```

### 2 x MCP42100

Fit one 5.6 kΩ series resistor between each PW1 output and its Apple paddle input
to keep wiper current below 1 mA at 5 V. R0 and R1 below are these resistors.

```
POT#1
                   ---v---
     Nano --> /CS |1    14| Vdd --- 5V
     Nano --> SCK |2    13| SO --> POT#2 SI
     Nano -->  SI |3    12| /SHDN --- 5V
      GND --- Vss |4    11| /RS --- 5V
      N/C --- PB1 |5    10| PB0 --- N/C
PDL1 -- R0 -- PW1 |6     9| PW0 --- PA1
      PW0 --- PA1 |7     8| PA0 --- 5V
                   -------

POT#2
                    ---v---
     Nano --> /CS |1    14| Vdd --- 5V
     Nano --> SCK |2    13| SO --- N/C
  POT#1 SO --> SI |3    12| /SHDN --- 5V
      GND --- Vss |4    11| /RS --- 5V
      N/C --- PB1 |5    10| PB0 --- N/C
PDL0 -- R1 -- PW1 |6     9| PW0 --- PA1
      PW0 --- PA1 |7     8| PA0 --- 5V
                   -------
```


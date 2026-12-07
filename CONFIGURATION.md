# Configure the joystick over USB serial

The Nano stores one joystick profile containing the USB axis and button mappings and the calibration for both Apple paddles. You can tune it with the adapter running, check the result on the Apple II, and send `save` when it feels right.

## Connect and inspect

1. Plug the joystick into the USB Host Shield’s USB-A socket. Connect the **Nano’s USB port** to your computer with a USB data cable.
2. In the Arduino IDE, select the Nano’s serial port and open **Serial Monitor**. Set the speed to **115200 baud** and the line ending to **Newline** or **Both NL & CR**.
3. Send `show`. Use lowercase commands and send one line at a time. With the built-in settings, you’ll see these three lines.

```text
map 3 2 2 3
x 0 255 127 170 255 71
y 0 255 127 173 255 71
```

Each output line is also a command. You can copy all three to a text file before experimenting and send them back one at a time to restore those settings.

## Map the physical controls

Move the stick horizontally while watching the serial log. In an entry such as `3=7F-> X`, **3** is the axis index, **7F** is its current value in hex, and **X** is its current assignment. Note which index changes most across the horizontal travel. Repeat vertically. Press each desired button separately and note the decimal index after `Dn:`.

Send `map X Y BTN0 BTN1`, replacing the four names with those indices in order. For example, if horizontal travel changes axis 1, vertical travel changes axis 0, and your two fire buttons report 5 and 7, use this command.

```text
map 1 0 5 7
```

Axis indices run from **0 to 4** and button indices from **0 to 11**. Check that the intended movements now carry the `-> X` and `-> Y` labels and that each button press shows `-> BTN0` or `-> BTN1`.

## Calibrate against the Apple II

At the Apple’s Applesoft BASIC prompt, enter `PRINT PDL(0),PDL(1)`. The first value is **X**, the second **Y**. Repeat at each stop and with the stick released. Aim for readings near **0, 127, and 255**. If they already track well, go straight to `save`.

Use the `x` or `y` line from `show` to tune one axis at a time. Its six numbers form three pairs.

| Position | First number in pair | Second number in pair |
|---|---|---|
| Low stop | Lowest USB reading | Wiper code for Apple reading near 0 |
| Released center | USB reading at rest | Wiper code for Apple reading near 127 |
| High stop | Highest USB reading | Wiper code for Apple reading near 255 |

For example, suppose the serial log shows X values of `04`, `81`, and `FA`. Start with those three readings and the existing X wiper codes.

```text
x 0x04 255 0x81 170 0xFA 71
```

The command accepts decimal or hex with a `0x` prefix. All values must be in **0–255**. The three USB readings must increase strictly, and the three wiper codes must decrease strictly.

With this adapter, **raising a wiper code lowers the Apple reading**. If only X center reads high, try changing `170` to `171` in the example and send the whole line again. Release the stick and recheck `PDL(0)`. Tune Y the same way using `y` and `PDL(1)`. A low stop a few counts above zero is plausible with the series protection resistor, even at wiper code 255.

## Save or undo

| Command | Effect |
|---|---|
| `show` | Print the active mapping and both calibration lines. |
| `save` | Store all three lines as the single EEPROM profile. The Nano replies `Saved profile.` and restores it on startup. |
| `load` | Discard unsaved edits and reapply the saved profile. If the Nano replies `No saved profile.`, the active settings stay in effect. |
| `defaults` | Apply the built-in mapping and trims immediately. Follow with `save` only if you want these settings at startup. |
| `help` | Print the command syntax. |

If joystick events are visible but commands get no reply, check the monitor’s line-ending setting. The Nano processes each command when it receives a carriage return or newline.

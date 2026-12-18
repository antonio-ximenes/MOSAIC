
# Arduino Firmware

This directory contains the three Arduino firmware programs used in the experimental validation of the MOSAIC system.

## Available Firmware

| Firmware | File |
|---|---|
| EEG | `Arduino_EEG.ino` |
| EMG | `Arduino_EMG.ino` |
| fNIRS | `Arduino_fNIRS.ino` |

## Hardware Requirements

- Arduino Leonardo
- ATmega32U4 microcontroller

## Software Requirements

- Arduino IDE 2.3.10

## Libraries

The firmware programs use the following Arduino libraries:

- Keyboard
- Mouse

These libraries are required depending on the firmware being uploaded.

## Installation

1. Install Arduino IDE 2.3.10.
2. Connect the corresponding Arduino Leonardo board to the computer.
3. Open the appropriate `.ino` file.
4. Select Arduino Leonardo as the board.
5. Select the corresponding COM port.
6. Compile and upload the firmware.

## Experimental Validation

All three firmware programs were used during the experimental validation of the MOSAIC synchronization system.


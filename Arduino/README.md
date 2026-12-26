# Arduino Firmware

This directory contains the three Arduino firmware programs developed for the MOSAIC synchronization system and used during its experimental validation.

Each firmware runs independently on an Arduino Leonardo board based on the ATmega32U4 microcontroller and generates synchronization events through USB Human Interface Device (HID) communication.

## Available Firmware

| Acquisition system | Firmware file | USB HID interface |
|---|---|---|
| EEG | `Arduino_EEG.ino` | Keyboard |
| EMG | `Arduino_EMG.ino` | Mouse |
| fNIRS | `Arduino_fNIRS.ino` | Keyboard |

## Hardware Requirements

- Arduino Leonardo board.
- ATmega32U4 microcontroller.
- USB connection to the corresponding data acquisition computer.

The physical triggering button and additional signaling components are described in the hardware documentation.

## Software Requirements

- Arduino IDE 2.3.10.

## Libraries

The firmware programs use the following Arduino libraries:

- **Keyboard:** Used by the EEG and fNIRS firmware programs for USB keyboard emulation.
- **Mouse:** Used by the EMG firmware program for USB mouse emulation.

These libraries are included in the Arduino environment for compatible boards such as the Arduino Leonardo.

## Installation and Upload

1. Install Arduino IDE 2.3.10.
2. Connect the Arduino Leonardo board to the computer through USB.
3. Open the corresponding `.ino` firmware file.
4. Select **Arduino Leonardo** under Tools → Board.
5. Select the appropriate serial port under Tools → Port.
6. Compile the firmware.
7. Upload the program to the Arduino board.

Repeat the procedure for each acquisition module using its corresponding firmware.

**Important:** Each firmware is intended for its respective acquisition system. Make sure to upload the correct program to each Arduino board.

## Firmware Documentation

For detailed information about the firmware architecture, pin assignments, button-detection logic, synchronization sequences and timing parameters, see:

[`FIRMWARE_DETAILS.md`](FIRMWARE_DETAILS.md)

## Hardware Documentation

For information about the electronic components, circuit configurations and electrical connections, see the [`Hardware`](../Hardware/README.md) directory.

## Experimental Validation

All three firmware programs provided in this directory correspond to the versions used during the experimental validation of the MOSAIC synchronization system.

The original source files are provided to support transparency, reproducibility and further development of the system.

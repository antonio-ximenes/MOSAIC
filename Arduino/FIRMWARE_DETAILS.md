
# MOSAIC – Arduino Firmware Technical Documentation

## 1. Overview

This document describes the three Arduino firmware programs developed for the MOSAIC synchronization system and used during its experimental validation.

The system uses independent Arduino Leonardo boards based on the ATmega32U4 microcontroller to generate synchronization events across EEG, EMG and fNIRS acquisition computers.

Each firmware is configured according to the communication requirements of its respective acquisition system.

## 2. Hardware and Software Requirements

### Hardware
- Arduino Leonardo
- ATmega32U4 microcontroller
- External push button connected to digital pin 2

### Software
- Arduino IDE 2.3.10
- Arduino Keyboard library (EEG and fNIRS)
- Arduino Mouse library (EMG)

## 3. Button Configuration

All three firmware programs use digital pin 2 to detect the physical push button.

The pin is configured using:

`pinMode(buttonPin, INPUT_PULLUP);`

Therefore, the button input is active LOW:
- HIGH: button released.
- LOW: button pressed.

## 4. EEG Firmware

**File:** `Arduino_EEG.ino`

**Communication:** USB HID Keyboard.

### 4.1. Pin Configuration

| Pin | Function |
|---|---|
| D2 | Push button input |
| D9 | External power output (TIP122 circuit) |
| D10 | Buzzer output |

### 4.2. Operation

The firmware waits for a physical button press and starts a programmed sequence after a 50 ms debounce interval.

The synchronization event is generated through the Keyboard library using:

`Keyboard.write('1');`

At each trigger, the firmware also:
- Activates the external output connected to pin 9.
- Activates the buzzer on pin 10 at 4000 Hz.
- Maintains the activation for 1000 ms.

The programmed sequence generates six synchronization events:
- Initial event: immediate.
- Second event: after 29 seconds.
- Third event: after 9 seconds.
- Remaining events: at intervals of 19 seconds.

The sequence then terminates automatically.

## 5. EMG Firmware

**File:** `Arduino_EMG.ino`

**Communication:** USB HID Mouse.

### 5.1. Pin Configuration

| Pin | Function |
|---|---|
| D2 | Push button input |

### 5.2. Operation

The firmware uses the Mouse library to generate synchronization events through two consecutive left mouse clicks.

The physical button is monitored using a 50 ms debounce interval.

The system requires the button to be released before it becomes armed and accepts a new click.

### 5.3. Synchronization Sequence

The programmed sequence consists of four cycles.

Each cycle includes three reference points:

| Reference point | Action |
|---|---|
| Point 0 | Mouse double-click |
| Point 1 | Mouse double-click |
| Point 2 | No synchronization trigger |

The programmed intervals are:
- 2 seconds between Point 0 and the following waiting period.
- 23 seconds of additional waiting before Point 1.
- 2 seconds after Point 1.
- 18 seconds of additional waiting before Point 2.
- 2 seconds after Point 2 before the next cycle.

After four cycles, the firmware terminates the sequence.

The firmware also provides serial messages at 115200 baud for monitoring its operating status.

## 6. fNIRS Firmware

**File:** `Arduino_fNIRS.ino`

**Communication:** USB HID Keyboard.

### 6.1. Pin Configuration

| Pin | Function |
|---|---|
| D2 | Push button input |
| D3 | Buzzer output |

### 6.2. Operation

The firmware uses the Keyboard library to generate synchronization events through the F1 key.

The physical button is monitored using a 50 ms debounce interval.

As in the EMG firmware, the system requires the button to be released before it becomes armed.

### 6.3. Synchronization Sequence

The programmed sequence consists of four cycles.

Each cycle includes three reference points:

| Reference point | Action |
|---|---|
| Point 0 | F1 key event and buzzer activation |
| Point 1 | F1 key event and buzzer activation |
| Point 2 | Buzzer activation without an F1 event |

The buzzer operates at 4000 Hz during the first two reference points and during Point 2.

Each buzzer activation lasts approximately 2000 ms.

At the end of the four cycles, a final 2000 Hz buzzer signal is generated for 2000 ms.

The firmware also provides serial messages at 115200 baud for monitoring its operating status.

## 7. Firmware Identification

| Acquisition system | Firmware | Communication |
|---|---|---|
| EEG | Arduino_EEG.ino | Keyboard HID |
| EMG | Arduino_EMG.ino | Mouse HID |
| fNIRS | Arduino_fNIRS.ino | Keyboard HID |

## 8. Experimental Validation

All three firmware programs documented in this directory were used during the experimental validation of the MOSAIC synchronization system.

The source files are provided to support transparency, reproducibility and further development of the system.


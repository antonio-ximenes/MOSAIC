# MOSAIC – Arduino Firmware Technical Documentation

## 1. Overview

This document describes the three Arduino firmware programs developed for the MOSAIC synchronization system and used during its experimental validation.

The system uses independent Arduino Leonardo boards based on the ATmega32U4 microcontroller to generate synchronization events across EEG, EMG and fNIRS acquisition computers.

Each Arduino operates independently and executes a firmware routine designed according to the communication requirements of its respective acquisition system.

The three firmware implementations use USB Human Interface Device (HID) communication to generate synchronization events through keyboard or mouse emulation.

## 2. Hardware and Software Requirements

### 2.1. Hardware

- Arduino Leonardo boards.
- ATmega32U4 microcontroller.
- Physical push button connected to digital pin 2.
- Additional signaling components, depending on the firmware and hardware configuration.

### 2.2. Software

- Arduino IDE 2.3.10.
- Arduino Keyboard library (EEG and fNIRS).
- Arduino Mouse library (EMG).

## 3. Button Configuration

All three firmware programs use digital pin 2 to detect the physical push button.

The pin is configured using:

`pinMode(buttonPin, INPUT_PULLUP);`

Therefore, the button input is active LOW:

- **HIGH:** button released.
- **LOW:** button pressed.

Although all three programs use the same input pin configuration, their button-detection routines differ.

The EEG firmware validates a button press after a 50 ms delay. In contrast, the EMG and fNIRS firmwares implement a 50 ms debounce routine and require the button to be initially released before arming the input. They subsequently detect a complete press-and-release operation.

Consequently, the three firmware routines do not necessarily begin at exactly the same software instant, even when their Arduino boards receive the same physical button input.

## 4. EEG Firmware

**File:** `Arduino_EEG.ino`

**Communication:** USB HID Keyboard.

### 4.1. Pin Configuration

| Pin | Function |
|---|---|
| D2 | Push button input |
| D9 | External power output |
| D10 | Buzzer output |

The D9 output controls an external transistor-based circuit. The firmware source code contains a comment identifying this component as TIP122; however, the hardware implementation documented for the system uses a TIP120 transistor.

### 4.2. Operation

The firmware waits for a physical button press. After detecting a LOW input, it applies a 50 ms delay and checks the input again before starting the synchronization sequence.

Synchronization events are generated through the Keyboard library using:

`Keyboard.write('1');`

At each trigger, the firmware also:

- Activates the external output connected to pin D9.
- Activates the buzzer connected to pin D10 at 4000 Hz.
- Maintains these activations for approximately 1000 ms.
- Deactivates the external output and buzzer after the activation period.

### 4.3. Synchronization Sequence

The programmed sequence consists of seven synchronization events:

| Event | Timing |
|---|---|
| Event 1 | Immediate after sequence initiation |
| Event 2 | 29 seconds after Event 1 |
| Event 3 | 9 seconds after Event 2 |
| Event 4 | 19 seconds after Event 3 |
| Event 5 | 19 seconds after Event 4 |
| Event 6 | 19 seconds after Event 5 |
| Event 7 | 19 seconds after Event 6 |

After the seventh event, the firmware terminates the sequence automatically.

The programmed intervals refer to the timing between successive trigger initiations. Each trigger also includes an approximately 1000 ms activation period.

## 5. EMG Firmware

**File:** `Arduino_EMG.ino`

**Communication:** USB HID Mouse.

### 5.1. Pin Configuration

| Pin | Function |
|---|---|
| D2 | Push button input |

### 5.2. Operation

The firmware uses the Mouse library to generate synchronization events through two consecutive left mouse clicks.

The physical button is monitored using a 50 ms debounce routine.

Before accepting a new triggering operation, the firmware requires the button to be released so that the input can be armed. A synchronization sequence is initiated only after a complete press-and-release operation has been detected.

The firmware also provides serial messages at 115200 baud for monitoring its operating status.

### 5.3. Synchronization Sequence

The programmed sequence consists of four cycles.

Each cycle includes three reference points:

| Reference point | Action |
|---|---|
| Point 0 | Two consecutive left mouse clicks |
| Point 1 | Two consecutive left mouse clicks |
| Point 2 | No HID synchronization event |

The programmed timing within each cycle is:

1. **Point 0:** The first double-click is generated.
2. **Waiting period:** 2 seconds, followed by an additional 23-second interval.
3. **Point 1:** The second double-click is generated, approximately 25 seconds after Point 0.
4. **Waiting period:** 2 seconds, followed by an additional 18-second interval.
5. **Point 2:** No HID event is generated, approximately 20 seconds after Point 1.
6. **Inter-cycle interval:** A further 2-second waiting period precedes the next cycle.

The next cycle begins approximately 47 seconds after the preceding cycle's Point 0.

After four cycles, the firmware terminates the sequence automatically.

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

The physical button is monitored using a 50 ms debounce routine.

As in the EMG firmware, the input must initially be released before the system becomes armed. A synchronization sequence is initiated after a complete press-and-release operation has been detected.

The firmware also provides serial messages at 115200 baud for monitoring its operating status.

### 6.3. Synchronization Sequence

The programmed sequence consists of four cycles.

Each cycle includes three reference points:

| Reference point | Action |
|---|---|
| Point 0 | F1 key event and buzzer activation |
| Point 1 | F1 key event and buzzer activation |
| Point 2 | Buzzer activation without an F1 event |

The programmed timing within each cycle is:

1. **Point 0:** The buzzer is activated at 4000 Hz, and an F1 key event is generated. The key is held for approximately 50 ms before being released. The buzzer remains active for approximately 2000 ms.
2. **Waiting period:** An additional 23-second interval follows the initial 2-second period.
3. **Point 1:** A second F1 key event is generated, accompanied by a 4000 Hz buzzer signal lasting approximately 2000 ms. This point occurs approximately 25 seconds after Point 0.
4. **Waiting period:** An additional 18-second interval follows the initial 2-second period.
5. **Point 2:** The buzzer is activated at 4000 Hz without generating an F1 key event. This point occurs approximately 20 seconds after Point 1.
6. **Inter-cycle interval:** The buzzer remains active for approximately 2000 ms before the next cycle begins.

The next cycle begins approximately 47 seconds after the preceding cycle's Point 0.

After four cycles, the firmware generates a final 2000 Hz buzzer signal lasting approximately 2000 ms and then terminates the sequence.

## 7. Firmware Comparison

| Feature | EEG | EMG | fNIRS |
|---|---|---|---|
| USB HID interface | Keyboard | Mouse | Keyboard |
| Synchronization command | `'1'` key | Double left-click | F1 key |
| Button input | D2 | D2 | D2 |
| Debounce implementation | 50 ms delay and recheck | 50 ms state-based debounce | 50 ms state-based debounce |
| Requires initial button release to arm | No | Yes | Yes |
| Triggering sequence | 7 events | 4 cycles | 4 cycles |
| Additional signaling | D9 output and D10 buzzer | None in firmware | D3 buzzer |
| Serial monitoring | Not implemented | 115200 baud | 115200 baud |

## 8. Experimental Validation

All three firmware programs documented in this directory were used during the experimental validation of the MOSAIC synchronization system.

The source files are provided to support transparency, reproducibility and further development of the system.

The firmware implementations should be interpreted together with the hardware schematic and connection documentation. In particular, differences in button-detection logic and synchronization sequences should be considered when evaluating the temporal relationship between events generated by the independent Arduino modules.

## 9. Timing Considerations

The time intervals described in this document correspond to the programmed delays and state transitions in the firmware source code.

Actual event timing may be affected by firmware execution, blocking delays and the independent operation of each Arduino board.

Therefore, the programmed intervals should not be interpreted as a guarantee of perfectly simultaneous event generation across acquisition systems.

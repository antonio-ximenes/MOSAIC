# MOSAIC – Hardware Connections

## 1. Overview

This document describes the hardware components, electrical interfaces and triggering connections of the MOSAIC synchronization system.

The system is represented by two configurations in the MOSAIC schematic:

- **Circuit A:** Single-computer configuration.
- **Circuit B:** Multi-computer configuration.

The experimental implementation used Arduino Leonardo boards based on the ATmega32U4 microcontroller. Each board operated independently and communicated with its respective data acquisition computer through a USB connection.

The schematic is a circuit representation of the system and should be interpreted together with the hardware description and firmware source files.

## 2. Circuit A – Single-computer Configuration

Circuit A represents the configuration in which one Arduino-based module communicates with a single data acquisition computer.

### 2.1. Identified Components

The schematic includes the following components:

- Arduino-based microcontroller module.
- Two 10 kΩ resistors.
- One 1N4007 diode.
- One TIP120 Darlington transistor.
- Visual signaling components.
- Auditory signaling component.
- Physical triggering button.
- 12 V external power supply.

### 2.2. Electrical Connections

The circuit includes an electronic triggering stage based on a TIP120 Darlington transistor and associated passive components.

The transistor-based stage is controlled by the Arduino firmware and is part of the system's external signaling and triggering circuitry.

The complete pin-to-pin wiring, component polarity and power connections are represented in the system schematic.

## 3. Circuit B – Multi-computer Configuration

Circuit B represents the configuration in which two independent Arduino-based modules communicate with separate data acquisition computers.

### 3.1. Identified Components

The schematic includes the following components:

- Two Arduino-based microcontroller modules.
- One 10 kΩ resistor.
- Two 220 Ω resistors.
- One 1N4007 diode.
- One TIP120 Darlington transistor.
- One red LED.
- One green LED.
- One passive buzzer.
- One physical triggering button.
- 12 V external power supply.

### 3.2. Communication Interfaces

The system uses USB Human Interface Device (HID) communication to generate synchronization events on the acquisition computers.

The three firmware implementations use the following interfaces:

- **EEG:** USB keyboard emulation.
- **EMG:** USB mouse emulation.
- **fNIRS:** USB keyboard emulation.

The corresponding HID events are generated independently by each Arduino according to its programmed sequence.

### 3.3. Shared Trigger – Multi-computer Configuration

In the multi-computer configuration, both Arduino Leonardo boards shared a single physical push button connected in parallel to digital pin D2 on each board. The button's other terminal was connected to a common ground (GND).

Both digital inputs were configured using the internal pull-up resistor (`INPUT_PULLUP`). A single button press therefore provided a common electrical input to both microcontrollers.

Each Arduino independently processed the button input and initiated its respective firmware routine according to its own button-detection logic. Consequently, sharing the physical button provided a common manual trigger but did not guarantee identical software start times.

## 4. Triggering Mechanism

A physical push button is used to initiate the synchronization routines.

The triggering mechanism provides a common manual input to the Arduino modules. In the multi-computer configuration, the same physical button is connected to both Arduino boards.

The button input is configured through the internal pull-up resistor of each microcontroller. The firmware independently detects the button operation and executes the corresponding synchronization sequence.

The button-detection logic differs among the firmware implementations. In particular, the EEG firmware detects a validated button press, whereas the EMG and fNIRS firmwares detect a complete press-and-release operation after the

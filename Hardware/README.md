# MOSAIC Hardware Documentation

This directory provides the hardware documentation of the MOSAIC synchronization system, including its schematic representation, component identification and electrical connection descriptions.

## 1. System Architecture

The MOSAIC system was developed to synchronize independent data acquisition systems through Arduino-based hardware and USB Human Interface Device (HID) communication.

The system uses independent Arduino Leonardo boards based on the ATmega32U4 microcontroller. Each board communicates with its respective acquisition computer through USB and generates synchronization events according to its dedicated firmware.

The hardware documentation presents two configurations:

- **Circuit A – Single-computer configuration:** one Arduino-based module connected to a single acquisition computer.
- **Circuit B – Multi-computer configuration:** two independent Arduino-based modules connected to separate acquisition computers.

## 2. Schematic Representation

The following figure illustrates the system architecture and its two configurations.

![MOSAIC System Schematic](MOSAIC_System_Schematic.png)

**Figure 1.** Schematic representation of the MOSAIC synchronization system. (a) Single-computer configuration, showing one microcontroller module connected to an acquisition computer through USB HID communication, with visual and auditory signaling components. (b) Multi-computer configuration, showing two independent microcontroller modules connected to separate acquisition computers through USB HID communication. Both modules share a common physical triggering button, providing a common manual input to their respective synchronization routines.

**Note:** Arduino UNO boards are shown as schematic representations of the microcontroller modules. Arduino Leonardo boards based on the ATmega32U4 microcontroller were used in the actual experimental implementation. The schematic is an illustrative representation of the hardware architecture and should be interpreted together with the detailed connection documentation.

## 3. Hardware Components

The hardware documentation identifies the following components and elements:

- Arduino Leonardo boards (ATmega32U4).
- Electronic triggering circuits.
- TIP120 Darlington transistors.
- 1N4007 diodes.
- Resistors.
- Visual signaling components (red and green LEDs).
- Auditory signaling component (passive buzzer).
- Physical push-button triggering mechanism.
- 12 V external power supply.
- USB connections to acquisition computers.

For component identification and quantities in the documented circuit configurations, see [`BILL_OF_MATERIALS.md`](BILL_OF_MATERIALS.md).

## 4. Electrical Connections

The electrical connection documentation describes the triggering mechanism, hardware interfaces and identified circuit components.

In the multi-computer configuration, both Arduino modules share a physical push button connected to digital pin D2 on each board, with a common ground connection.

The complete connection descriptions are available in [`CONNECTIONS.md`](CONNECTIONS.md).

## 5. Firmware Integration

The hardware modules operate through dedicated Arduino firmware programs.

The firmware implementations use different USB HID interfaces according to the acquisition system:

- **EEG:** USB keyboard emulation.
- **EMG:** USB mouse emulation.
- **fNIRS:** USB keyboard emulation.

The firmware source files and technical documentation are available in the [`Arduino`](../Arduino/) directory.

## 6. Reproducibility

This repository provides the schematic representation, firmware source code, component identification and technical documentation to support replication, adaptation and further development of the MOSAIC synchronization system.

The schematic, bill of materials, electrical connection documentation and firmware source files should be consulted together when reproducing the system.

The firmware programs provided in this repository correspond to the versions used during experimental validation. Modifications or adaptations should be documented separately to preserve the traceability of the original implementation.


# MOSAIC Hardware Documentation

This directory provides the hardware documentation of the MOSAIC synchronization system.

## 1. System Architecture

The MOSAIC system was developed to synchronize independent data acquisition systems through Arduino-based hardware and USB Human Interface Device (HID) communication.

The system supports different acquisition configurations, allowing synchronization across one or multiple computers.

## 2. Schematic Representation

The following figure illustrates the proposed hardware architecture and its two configurations.

![MOSAIC System Schematic](MOSAIC_System_Schematic.png)

**Figure 1.** Schematic representation of the MOSAIC synchronization system. (a) Single-computer configuration, showing one microcontroller module connected to an acquisition computer through USB keyboard emulation, with visual and auditory signaling components. (b) Multi-computer configuration, showing two independent microcontroller modules connected to separate acquisition computers through USB keyboard and mouse emulation, respectively. Both modules share a common triggering circuit, allowing simultaneous initiation of recording across acquisition systems.

**Note:** Arduino UNO boards are shown as schematic representations of the microcontroller modules. Arduino Leonardo boards based on the ATmega32U4 microcontroller were used in the actual experimental implementation.

## 3. Hardware Components

The system documentation includes the following hardware elements:

- Arduino Leonardo boards (ATmega32U4).
- Electronic triggering circuits.
- Visual signaling components (LEDs).
- Auditory signaling components (buzzers).
- Physical push-button triggering mechanism.
- USB connections to acquisition computers.

## 4. Firmware Integration

The hardware modules operate through dedicated Arduino firmware programs.

The firmware source files and technical documentation are available in the [`Arduino`](../Arduino/) directory.

## 5. Reproducibility

This repository provides the schematic representation, firmware source code and technical documentation to support replication and further development of the MOSAIC synchronization system.



# MOSAIC – Bill of Materials (BOM)

## 1. Overview

This document presents the components identified in the schematic representations of the MOSAIC synchronization system.

The bill of materials is organized according to the two proposed configurations:

- Circuit A: Single-computer configuration.
- Circuit B: Multi-computer configuration.

Component quantities are reported separately for each configuration. The document also includes additional hardware components used in the system implementation.

## 2. Microcontroller Modules

| Component | Specification | Description |
|---|---|---|
| Microcontroller board | Arduino Leonardo | Main microcontroller platform |
| Microcontroller | ATmega32U4 | Integrated microcontroller |
| USB cable | USB connection | Communication between the Arduino board and acquisition computer |

**Note:** Arduino UNO boards are used as illustrative representations in the schematic diagrams. Arduino Leonardo boards based on the ATmega32U4 microcontroller were used in the actual experimental implementation.

## 3. Electronic Components

### 3.1. Circuit A – Single-computer configuration

| Component | Specification | Quantity |
|---|---|---:|
| Resistor | 10 kΩ | 2 |
| Diode | 1N4007 | 1 |
| Darlington transistor | TIP120 | 1 |

### 3.2. Circuit B – Multi-computer configuration

| Component | Specification | Quantity |
|---|---|---:|
| Resistor | 10 kΩ | 1 |
| Resistor | 220 Ω | 2 |
| Diode | 1N4007 | 1 |
| Darlington transistor | TIP120 | 1 |

## 4. Additional Components

The following components are also identified in the schematic representations and system documentation.

| Component | Specification | Description |
|---|---|---|
| LED | Red | Visual signaling |
| LED | Green | Visual signaling |
| Buzzer | Passive buzzer | Auditory signaling |
| Push button | Momentary push button | Manual triggering mechanism |
| Breadboard | Solderless breadboard | Electronic prototyping and circuit assembly |
| Power supply | 12 V | External power supply |
| Jumper wires | Connecting wires | Electrical interconnections |

## 5. Component Quantities by Configuration

The following table summarizes the electronic components identified in the two schematic configurations.

| Component | Circuit A | Circuit B | Total |
|---|---:|---:|---:|
| 10 kΩ resistor | 2 | 1 | 3 |
| 220 Ω resistor | 0 | 2 | 2 |
| 1N4007 diode | 1 | 1 | 2 |
| TIP120 transistor | 1 | 1 | 2 |

**Note:** The quantities above refer exclusively to the components identified in the schematic representations. They should not be interpreted as the total procurement requirements for every possible system configuration.

## 6. System Configurations

### 6.1. Single-computer configuration

Circuit A represents the configuration in which a single Arduino-based module is connected to one data acquisition computer.

The schematic includes the electronic triggering circuit, visual and auditory signaling components, and the external power supply.

### 6.2. Multi-computer configuration

Circuit B represents the configuration in which two independent Arduino-based modules are connected to separate data acquisition computers.

The modules communicate with their respective computers through USB HID emulation, using keyboard and mouse interfaces.

Both modules are activated through a shared physical triggering mechanism.

## 7. Specifications Requiring Further Confirmation

The following information remains to be specified for complete hardware reproducibility:

- Exact LED models and electrical specifications.
- Exact passive buzzer model and electrical specifications.
- Push button specifications.
- Breadboard dimensions and model.
- Power supply current rating and electrical connections.
- Exact number of Arduino Leonardo boards required for each configuration.
- Complete wiring and pin-to-pin connection specifications.

## 8. Notes on Reproducibility

This bill of materials was compiled from the MOSAIC schematic representations and information regarding the experimental hardware implementation.

The schematic diagrams should be interpreted as representations of the system architecture and electronic components, rather than as complete manufacturing specifications.

The Arduino firmware source code and its technical documentation are available in the `Arduino` directory.

This documentation is intended to support hardware identification, transparency, reproducibility and further development of the MOSAIC synchronization system.

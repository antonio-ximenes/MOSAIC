# MOSAIC
### An Open-Source Arduino-Based System for Synchronizing EEG, EMG and fNIRS Signals

MOSAIC is a low-cost, open-source hardware and software system designed to synchronize independent electroencephalography (EEG), electromyography (EMG) and functional near-infrared spectroscopy (fNIRS) acquisition systems.

The system uses independent Arduino Leonardo boards based on the ATmega32U4 microcontroller to generate synchronization events across separate acquisition computers. Communication with each computer is established through USB Human Interface Device (HID) emulation, using keyboard or mouse events according to the requirements of each acquisition system.

MOSAIC provides an accessible alternative for researchers who need to coordinate data acquisition across independent systems without relying on a dedicated synchronization interface.

## System Overview

The MOSAIC architecture is based on independent Arduino modules, each connected to its respective data acquisition computer.

A shared physical push button provides a common manual input to initiate the programmed synchronization routines. Each Arduino independently detects and processes this input before executing its respective firmware sequence.

The system supports three acquisition interfaces:

- **EEG:** USB keyboard emulation.
- **EMG:** USB mouse emulation.
- **fNIRS:** USB keyboard emulation.

Each module generates synchronization events according to its specific firmware implementation.

## Hardware Architecture

The experimental implementation used Arduino Leonardo boards based on the ATmega32U4 microcontroller.

The hardware documentation includes two configurations:

- **Circuit A – Single-computer configuration:** one Arduino-based module connected to a single acquisition computer.
- **Circuit B – Multi-computer configuration:** two independent Arduino-based modules connected to separate acquisition computers.

The multi-computer configuration uses a shared physical push button connected to both Arduino modules, providing a common electrical input for initiating their synchronization routines.

The system also incorporates external electronic components for visual and auditory signaling, as described in the hardware documentation.

**Important:** The circuit schematic is an illustrative representation of the electronic architecture. The experimental implementation used Arduino Leonardo boards; the Arduino UNO shown in the schematic is a graphical representation and was not used in the experimental implementation.

## Arduino Firmware

The `Arduino/` directory contains the three firmware programs used during the experimental validation of MOSAIC.

| Acquisition system | Firmware | USB HID interface |
|---|---|---|
| EEG | `Arduino_EEG.ino` | Keyboard |
| EMG | `Arduino_EMG.ino` | Mouse |
| fNIRS | `Arduino_fNIRS.ino` | Keyboard |

The firmware programs were developed using Arduino IDE 2.3.10.

For detailed information about pin assignments, button-detection routines, synchronization sequences and timing parameters, see:

- [`Arduino/README.md`](Arduino/README.md)
- [`Arduino/FIRMWARE_DETAILS.md`](Arduino/FIRMWARE_DETAILS.md)

## Hardware Documentation

The `Hardware/` directory contains the circuit schematic and supporting documentation describing the system's electronic components and connections.

Available resources include:

- [`MOSAIC_System_Schematic.png`](Hardware/MOSAIC_System_Schematic.png) – schematic representation of the system.
- [`BILL_OF_MATERIALS.md`](Hardware/BILL_OF_MATERIALS.md) – identified electronic components.
- [`CONNECTIONS.md`](Hardware/CONNECTIONS.md) – hardware interfaces and electrical connection documentation.
- [`Hardware/README.md`](Hardware/README.md) – overview of the hardware documentation.

## Experimental Validation

The MOSAIC system was developed and experimentally evaluated as part of a research project investigating the synchronization of independent EEG, EMG and fNIRS acquisition systems.

The firmware source files and hardware documentation are provided to promote transparency, reproducibility and further development by the research community.

## Reproducibility and Further Development

Researchers interested in reproducing or adapting the MOSAIC system should consult the hardware schematic, component list, connection documentation and corresponding Arduino firmware.

The firmware programs are provided as the versions used during experimental validation. Any modifications or adaptations should be documented separately to preserve the traceability of the original implementation.

## License

MOSAIC is distributed under two open licenses, according to the type of material:

- **Arduino firmware:** [MIT License](LICENSE).
- **Documentation, diagrams and schematics:** [Creative Commons Attribution 4.0 International (CC BY 4.0)](LICENSE-DOCUMENTATION).

The materials may be used, modified and redistributed under the terms of their respective licenses. Appropriate attribution and preservation of license notices are required.

## How to Cite

If you use MOSAIC in your research, please cite the software using its DOI. When available, the associated scientific publication should also be cited.

**Concept DOI (all versions):**  
[https://doi.org/10.5281/zenodo.25666942](https://doi.org/10.5281/zenodo.25666942)

**Version 1.0.1 DOI:**  
[https://doi.org/10.5281/zenodo.25666943](https://doi.org/10.5281/zenodo.25666943)

Citation metadata are provided in [`CITATION.cff`](CITATION.cff).

## Acknowledgments

The general concept of developing a synchronization system emerged through discussions with Fabio Augusto Barbieri and Carlos Augusto Kalva-Filho, whose contributions helped shape the initial idea of MOSAIC.

The technical development, implementation and experimental validation of MOSAIC were carried out by Antonio Henrique Ximenes de Andrade.

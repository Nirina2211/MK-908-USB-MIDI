# MK-908 USB MIDI Controller

A DIY project to convert a MK-908 electronic keyboard into a USB MIDI controller using an ESP32-S3 development board.

## About the Project

The goal of this project is to convert an existing MK-908 electronic keyboard into a USB MIDI controller without replacing its original keyboard mechanism.

An ESP32-S3 is connected to the keyboard's internal 8×8 key matrix. It scans the matrix, detects key presses and releases, and converts them into MIDI messages transmitted through USB.

The controller is intended to work with MIDI-compatible software such as Synthesia and virtual instruments.

## Hardware

- MK-908 electronic keyboard
- ESP32-S3 USB-OTG development board
- Original 8×8 keyboard matrix
- USB data cable

## Features

- 8×8 keyboard matrix scanning
- Calibrated GPIO configuration
- MIDI note mapping
- Note On / Note Off detection
- USB MIDI communication

## GPIO Configuration

### Rows (Outputs)

| Row | ESP32-S3 GPIO |
|---|---:|
| R1 | 8 |
| R2 | 18 |
| R3 | 17 |
| R4 | 16 |
| R5 | 15 |
| R6 | 7 |
| R7 | 6 |
| R8 | 5 |

### Columns (Inputs)

| Column | ESP32-S3 GPIO |
|---|---:|
| C1 | 14 |
| C2 | 13 |
| C3 | 12 |
| C4 | 11 |
| C5 | 10 |
| C6 | 9 |
| C7 | 46 |
| C8 | 3 |

## Software

- Arduino IDE
- ESP32 Arduino Core
- USB MIDI library support

## Installation

1. Install the ESP32 board package in Arduino IDE.
2. Open `MK908_USB_MIDI.ino`.
3. Select the appropriate ESP32-S3 board and USB configuration.
4. Connect the ESP32-S3 using a USB data cable.
5. Upload the program.
6. Connect the controller to MIDI-compatible software.

## Project Status

Calibrated keyboard matrix and MIDI note mapping. USB MIDI operation should be verified with the target ESP32-S3 board and computer configuration.

## Repository Structure

- `MK908_USB_MIDI.ino` - Main Arduino program
- `README.md` - Project documentation
- `docs/` - Project photos and wiring documentation

## Author

Created as a personal electronics and embedded systems project.

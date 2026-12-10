# STM32 Memory Game

Embedded systems academic project — SASTRA Deemed to be University, ECE201R01, 2025–2026.

## Overview
An interactive memory game that displays a generated numeric sequence and challenges the player to reproduce it using a matrix keypad.

## Hardware
- STM32F103C8T6 microcontroller
- 16×2 LCD
- 4×3 matrix keypad
- Buzzer
- ST-Link programmer

## Firmware
Embedded C using STM32 HAL. The documented firmware defines ten levels, LCD routines, keypad scanning, sequence generation, countdown and success/failure feedback.

## Game flow
```mermaid
flowchart TD
 A[Initialize peripherals] --> B[Generate sequence]
 B --> C[Display sequence]
 C --> D[Read keypad input]
 D --> E{Sequence matches?}
 E -->|Yes| F[Success feedback]
 F --> G{Final level?}
 G -->|No| B
 G -->|Yes| H[Finish]
 E -->|No| I[Game over]
```

## Engineering skills
GPIO interfacing, parallel LCD control, matrix keypad scanning, embedded game logic and audible feedback.

## Reproducibility
The academic report includes firmware listings and an interfacing diagram. The original STM32CubeIDE project is not currently available in this repository. Source extraction, pin verification and build testing remain pending.

## Author
Deepika Suravarapu — B.Tech Electronics and Communication Engineering.

# STM32 Memory Guess Game

![STM32](https://img.shields.io/badge/MCU-STM32F103C8T6-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-green)
![HAL](https://img.shields.io/badge/Library-STM32%20HAL-orange)
![Levels](https://img.shields.io/badge/Game%20Levels-10-purple)
![Hardware](https://img.shields.io/badge/Hardware-Prototype-brightgreen)

Academic Embedded Systems Project

SASTRA Deemed to be University | April 2026

## Project Overview

An interactive embedded memory game developed using
the STM32F103C8T6 microcontroller.

The system generates pseudorandom numeric sequences,
displays them on a 16x2 LCD and challenges the player
to reproduce the sequence using a matrix keypad.

The difficulty increases progressively across ten levels,
with audio and visual feedback for correct and incorrect inputs.

![Hardware implementation](Images/Hardware-Setup.png)

## Key Features

- Physical STM32-based embedded system implementation
- Ten progressive difficulty levels
- Pseudorandom numeric sequence generation
- Sequence lengths ranging from 3 to 12 digits
- 16x2 LCD with 8-bit parallel communication
- 4x3 matrix keypad interfacing
- Software-based keypad debouncing
- Animated startup screen
- 3-2-1 countdown
- Distinct success and failure tones
- Immediate input validation
- Correct-answer display
- Automatic game restart

## System Architecture

```mermaid
flowchart TD
    A["4x3 Matrix Keypad"] --> B["STM32F103C8T6"]
    B --> C["16x2 LCD"]
    B --> D["Buzzer"]
    E["ST-Link Programmer"] --> B
    B --> F["Sequence Generator"]
    B --> G["Input Validation"]
    B --> H["Level Management"]
```

## Hardware Components

| Component | Function |
|---|---|
| STM32F103C8T6 | Main microcontroller |
| STM32 Sparrow | Development platform |
| 16x2 LCD | Visual feedback |
| 4x3 Matrix Keypad | User input |
| Buzzer | Audio feedback |
| ST-Link | Programming and debugging |
| Breadboard and jumper wires | Hardware prototyping |

## Hardware Interfacing

![Interfacing diagram](Images/Interfacing-Diagram.png)

## GPIO Pin Configuration

| Peripheral | Signal | STM32 Pin |
|---|---|---|
| LCD | D0-D7 | PA0-PA7 |
| LCD | RS | PB13 |
| LCD | RW | PB14 |
| LCD | EN | PB12 |
| Keypad | Rows | PB9, PB8, PB7, PB6 |
| Keypad | Columns | PB3, PB4, PB5 |
| Buzzer | Output | PA10 |

[Detailed GPIO mapping](Documentation/GPIO-Pin-Mapping.md)

## STM32CubeIDE Configuration

![STM32 configuration](Images/STM32CubeIDE-Configuration.png)

## Firmware Architecture

The application firmware is developed using Embedded C
and the STM32 HAL library.

| Firmware Module | Implementation |
|---|---|
| LCD driver | GPIO-based 8-bit parallel communication |
| Keypad driver | Row-column matrix scanning |
| Input processing | Software debouncing |
| Buzzer driver | GPIO pulse generation |
| Random sequence | Standard C pseudorandom generator |
| Game controller | Level management and input comparison |
| Timing | HAL_Delay and HAL_GetTick |
| User interface | Animated LCD messages |

[View application firmware](Source/main.c)

[Source documentation](Source/README.md)

## Game Algorithm

```mermaid
flowchart TD
    A["Initialize System"] --> B["Startup Screen"]
    B --> C["Wait for Key Press"]
    C --> D["Display Level"]
    D --> E["Countdown"]
    E --> F["Generate Random Sequence"]
    F --> G["Display Sequence"]
    G --> H["Read Keypad Input"]
    H --> I{"Correct Digit?"}
    I -->|No| J["Game Over"]
    J --> K["Display Correct Answer"]
    K --> L["Reset to Level 1"]
    L --> D
    I -->|Yes| M{"Sequence Complete?"}
    M -->|No| H
    M -->|Yes| N{"Final Level?"}
    N -->|No| O["Success Feedback"]
    O --> P["Increment Level"]
    P --> D
    N -->|Yes| Q["YOU WIN"]
    Q --> L
```

## Difficulty Progression

Sequence length is calculated as:

    Sequence length = Current level + 2

| Level | Number of Digits |
|---|---:|
| 1 | 3 |
| 2 | 4 |
| 3 | 5 |
| 4 | 6 |
| 5 | 7 |
| 6 | 8 |
| 7 | 9 |
| 8 | 10 |
| 9 | 11 |
| 10 | 12 |

## Hardware Demonstration

### Game Initialization

![Startup screen](Images/Hardware-Setup.png)

The LCD displays the memory game startup screen.

### Random Sequence Display

![Sequence display](Images/Sequence-Display.png)

The generated numeric sequence is displayed one digit
at a time for the player to memorize.

### Incorrect Input Detection

![Game over](Images/Game-Over.png)

Incorrect input triggers game-over feedback.
The firmware displays the correct answer and restarts the game.

### Demonstration Video

[Download original hardware demonstration video](Demo/STM32-Memory-Game-Demo.mp4)

## Engineering Contributions

- Embedded C firmware development
- STM32 GPIO configuration and interfacing
- LCD driver implementation
- Matrix keypad scanning algorithm
- Software input debouncing
- Pseudorandom sequence generation
- Embedded game logic development
- Software-based buzzer tone generation
- Physical hardware integration
- Functional hardware demonstration

## Technical Documentation

| Document | Description |
|---|---|
| [Hardware Architecture](Documentation/Hardware-Architecture.md) | System architecture and components |
| [GPIO Pin Mapping](Documentation/GPIO-Pin-Mapping.md) | Peripheral pin assignments |
| [Game Algorithm](Documentation/Game-Algorithm.md) | Game logic and level progression |
| [Testing and Validation](Documentation/Testing-and-Validation.md) | Hardware demonstration |
| [Firmware Documentation](Source/README.md) | Application source and dependencies |

## Repository Structure

```text
STM32-Memory-Game/
├── Source/
│   ├── main.c
│   └── README.md
├── Documentation/
│   ├── Hardware-Architecture.md
│   ├── GPIO-Pin-Mapping.md
│   ├── Game-Algorithm.md
│   └── Testing-and-Validation.md
├── Images/
│   ├── Hardware-Setup.png
│   ├── Sequence-Display.png
│   ├── Game-Over.png
│   ├── Interfacing-Diagram.png
│   └── STM32CubeIDE-Configuration.png
├── Demo/
│   └── STM32-Memory-Game-Demo.mp4
├── .gitignore
└── README.md
```

## Tools and Technologies

- STM32CubeIDE
- STM32 HAL
- Embedded C
- ST-Link
- Git and GitHub

## Source Availability

The application firmware is recovered from the original
academic project report and formatted for readability.

The original generated STM32CubeIDE initialization files,
HAL dependencies and build configuration are not included.

The repository documents the original hardware implementation
and application logic rather than a standalone buildable firmware package.

## Author

**Deepika Suravarapu**

B.Tech Electronics and Communication Engineering

SASTRA Deemed to be University

Embedded Systems | Hardware Development | PCB Design

[GitHub Profile](https://github.com/Deepika272006)

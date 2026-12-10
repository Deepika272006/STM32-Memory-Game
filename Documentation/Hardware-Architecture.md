# Hardware Architecture

## System Overview

The project implements an interactive memory game
using the STM32F103C8T6 microcontroller.

## Block Diagram

```mermaid
flowchart TD
    A["4x3 Matrix Keypad"] --> B["STM32F103C8T6"]
    B --> C["16x2 LCD - 8-bit Interface"]
    B --> D["Buzzer"]
    E["ST-Link Programmer"] --> B
    B --> F["Sequence Generation"]
    B --> G["Input Validation"]
    B --> H["Level Management"]
```

## Hardware Components

| Component | Function |
|---|---|
| STM32F103C8T6 | Main processing and control |
| 16x2 LCD | Sequence and status display |
| 4x3 matrix keypad | User input |
| Buzzer | Audible feedback |
| ST-Link | Firmware programming and debugging |

## Firmware Architecture

- STM32 HAL-based peripheral control
- Parallel LCD communication
- Matrix keypad scanning
- Software keypad debouncing
- Pseudorandom sequence generation
- Sequence comparison
- Level progression
- Audio and visual feedback

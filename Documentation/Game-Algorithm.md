# Game Algorithm

## Game Configuration

- Maximum levels: 10
- Sequence buffer: 20 characters
- Sequence length: level + 2
- Generated digits: 1 to 9
- Random seed: HAL_GetTick()

## Difficulty Progression

| Level | Sequence Length |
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

## Game Flow

```mermaid
flowchart TD
    A["Power On"] --> B["Initialize Peripherals"]
    B --> C["Splash Screen"]
    C --> D["Wait for Key Press"]
    D --> E["Seed Random Generator"]
    E --> F["Display Level"]
    F --> G["3-2-1 Countdown"]
    G --> H["Generate Random Sequence"]
    H --> I["Display Digits Sequentially"]
    I --> J["Read Keypad Input"]
    J --> K{"Correct Digit?"}
    K -->|No| L["Game Over"]
    L --> M["Display Correct Answer"]
    M --> N["Reset to Level 1"]
    N --> F
    K -->|Yes| O{"Sequence Complete?"}
    O -->|No| J
    O -->|Yes| P{"Level 10?"}
    P -->|No| Q["Success Tone and Next Level"]
    Q --> F
    P -->|Yes| R["YOU WIN"]
    R --> N
```

## Firmware Features

- Pseudorandom numeric sequence generation
- Increasing difficulty
- Sequential digit visualization
- Countdown animation
- Matrix keypad scanning
- Software debouncing
- Immediate input comparison
- Success and failure tones
- Correct-answer display
- Automatic game restart

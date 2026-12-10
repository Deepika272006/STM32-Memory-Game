# GPIO Pin Mapping

Pin assignments are extracted from the firmware
listing in the original academic project report.

## LCD Interface

| LCD Signal | STM32 Pin |
|---|---|
| D0 | PA0 |
| D1 | PA1 |
| D2 | PA2 |
| D3 | PA3 |
| D4 | PA4 |
| D5 | PA5 |
| D6 | PA6 |
| D7 | PA7 |
| RS | PB13 |
| RW | PB14 |
| EN | PB12 |

The LCD operates in 8-bit parallel mode.

## Matrix Keypad

| Signal | STM32 Pin |
|---|---|
| Row 1 | PB9 |
| Row 2 | PB8 |
| Row 3 | PB7 |
| Row 4 | PB6 |
| Column 1 | PB3 |
| Column 2 | PB4 |
| Column 3 | PB5 |

## Firmware Key Mapping

| Row | Column 1 | Column 2 | Column 3 |
|---|---|---|---|
| 1 | 3 | 2 | 1 |
| 2 | 6 | 5 | 4 |
| 3 | 9 | 8 | 7 |
| 4 | # | 0 | * |

## Buzzer

| Signal | STM32 Pin |
|---|---|
| Buzzer output | PA10 |

The buzzer is controlled through software-generated
GPIO pulses and delay loops.

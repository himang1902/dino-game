
# Dino Run on an 8x8 LED Matrix

A version of the Chrome dinosaur game for the Arduino Uno, played on a 1588BS 8x8 LED matrix with one button.

## Features

- Jump over cacti that are 1 or 2 LEDs tall, and sometimes 2 LEDs wide
- The game speeds up as your score rises
- Score (up to 99) shown on the matrix after a crash, and printed to the Serial Monitor
- Optional restart button
- No libraries needed

## Components

| Qty | Part |
|---|---|
| 1 | Arduino Uno |
| 1 | 1588BS 8x8 LED matrix |
| 8 | 220 Ω resistors |
| 1 | Push button (jump) |
| 1 | Push button (restart, optional) |
| - | Breadboard and jumper wires |

## Wiring

Each row line needs its own 220 Ω resistor in series. Columns connect directly.

| Matrix pin | Function | Arduino pin | 220 Ω resistor |
|---|---|---|---|
| 1 | Row 5 | D13 | Yes |
| 2 | Row 7 | D12 | Yes |
| 3 | Column 2 | D11 | No |
| 4 | Column 3 | D10 | No |
| 5 | Row 8 | A2 | Yes |
| 6 | Column 5 | A3 | No |
| 7 | Row 6 | A4 | Yes |
| 8 | Row 3 | A5 | Yes |
| 9 | Row 1 | D2 | Yes |
| 10 | Column 4 | D3 | No |
| 11 | Column 6 | D4 | No |
| 12 | Row 4 | D5 | Yes |
| 13 | Column 1 | D6 | No |
| 14 | Row 2 | D7 | Yes |
| 15 | Column 7 | D8 | No |
| 16 | Column 8 | D9 | No |

| Button | Connect between |
|---|---|
| Jump | A1 and GND |
| Restart | A0 and GND |

The buttons use the Arduino's internal pull-ups, so they need no resistors.

**Finding pin 1:** with the printed side of the matrix facing you and the LEDs up, pins 1 to 8 run left to right along that edge. Pins 9 to 16 run right to left along the far edge.

## Schematic

<img width="1137" height="812" alt="image" src="https://github.com/user-attachments/assets/0477f8c1-84c0-4ab6-a3b3-66325f5ad61e" />
## Demo


https://github.com/user-attachments/assets/1c4aaae1-b922-43c0-89fe-bd7642b31a66



## Upload

1. Open `dino_game.ino` in the Arduino IDE. If it asks to move the file into a `dino_game` folder, accept.
2. Select **Arduino Uno** and the correct port.
3. Click **Upload**.

## How to play

Press the jump button to start, then press it again to jump each cactus. After a crash, wait for your score to appear and press jump to reset.

## Settings

Change these near the top of `dino_game.ino`:

| Setting | Default | Effect |
|---|---|---|
| `START_SPEED` | 220 | Milliseconds per cactus step. Higher is slower. |
| `FAST_SPEED` | 120 | Fastest step time the game reaches |
| `ROW_ON` / `COL_ON` | `HIGH` / `LOW` | LED polarity |

## Troubleshooting

| Problem | What to check |
|---|---|
| Nearly every LED glows | Swap the `ROW_ON` and `COL_ON` values |
| Picture looks scrambled | Row or column wires are on the wrong pins |
| One line stays dim or dark | Loose wire or resistor on that line |

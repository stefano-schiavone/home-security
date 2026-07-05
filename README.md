# Arduino Home Security & Monitoring System

Multi‑sensor alert system using an Arduino Uno. Monitors temperature (NTC thermistor), light intensity (photoresistor), and tilt (tilt switch). Displays temperature on a 16×2 LCD and sounds a buzzer when tilt is detected (house door is opened) OR light exceeds a threshold.

## Features
- Real‑time temperature display (°C) with HOT/COOLING status above 49°C
- Light and tilt sensors trigger audible alarm
- LCD updates every 1.5 seconds
- Serial debug output for calibration

## Components
- Arduino Uno
- 16×2 LCD (parallel)
- NTC thermistor (10kΩ, B=3950) + 10kΩ pull‑up resistor
- Photoresistor + 10kΩ resistor
- Tilt switch + 10kΩ pull‑down resistor
- Buzzer

## Wiring (quick reference)
- LCD RS→7, E→6, D4→5, D5→4, D6→3, D7→2
- Thermistor → A0 (with 10kΩ to 5V)
- Photoresistor → A1 (voltage divider with 10kΩ to GND)
- Tilt switch → 12 (one end to 5V, 10kΩ pull‑down to GND)
- Buzzer → 13

## Setup
1. Clone the repo and open the .ino file in Arduino IDE.
2. Select board (Uno) and port, then upload.
3. Adjust `LIGHT_THRESHOLD` (default 20) and `TEMP_THRESHOLD` (default 49.0) as needed via Serial Monitor (9600 baud).

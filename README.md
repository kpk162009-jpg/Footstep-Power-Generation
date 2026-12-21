# Footstep Power Generation System (Arduino UNO)

![Footstep Power Generator](project.jpg)

An Arduino UNO project that harvests mechanical energy from footsteps using piezoelectric discs, counts steps, flashes an LED strip indicator, and displays real-time generated voltage on a 16x2 I2C LCD.

## Components Required
- Arduino UNO
- 35mm Piezoelectric discs
- 16x2 LCD display with I2C module
- 1N4007 diodes (bridge rectifier)
- 10µF capacitor
- 100kΩ and 10kΩ resistors
- BC547 transistor & LED strip
- 2 × 18650 batteries with holder
- Mini breadboard and jumper wires

## Wiring Connections

| Arduino Pin | Component Connection |
|---|---|
| A0 | Voltage divider midpoint (100kΩ / 10kΩ) after bridge rectifier & 10µF capacitor |
| D8 | BC547 transistor base (via 10kΩ resistor) for LED strip |
| A4 | I2C LCD SDA |
| A5 | I2C LCD SCL |
| 5V / GND | I2C LCD VCC and GND |
| Vin / GND | 2 × 18650 battery pack (+ / -) |

## Setup & Upload
1. Open `footstep_power_generator.ino` in the Arduino IDE.
2. Go to **Sketch → Include Library → Manage Libraries** and install **LiquidCrystal I2C** by Frank de Brabander.
3. Select **Arduino UNO** and the correct COM port under **Tools**, then click **Upload**.
4. If the LCD stays blank, adjust the contrast potentiometer on the back of the I2C module or change the address from `0x27` to `0x3F` in the code.

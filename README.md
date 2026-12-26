# Ultrasonic Proximity Alarm

An Arduino Nano project that measures distance with an HC-SR04 ultrasonic sensor, shows it on a 16x2 LCD, and sounds a two-tone alarm when an object is closer than **20 cm**.

## Demo

[![Demo of the proximity alarm](media/demo.gif)](media/demo.mp4)

*Click the animation for the [video with sound](media/demo.mp4).*

| Normal reading | Alert |
|---|---|
| <img src="media/distance.jpg" width="350" alt="LCD showing 136.1 cm"> | <img src="media/alert.jpg" width="350" alt="LCD showing 9.1 cm ALERT"> |

## Features

- Live distance readout in centimeters (one decimal place)
- Visual (`ALERT!!`) and audible (C5/C4 tones) warning below the threshold
- `Out of range` message when no echo returns within 30 ms

## Hardware

- Arduino Nano
- HC-SR04 ultrasonic sensor
- 16x2 character LCD (LCD1602, HD44780-compatible)
- Piezo buzzer
- 220 Ω resistor (LCD backlight)
- Breadboard, jumper wires, USB cable

## Wiring

![Circuit schematic](media/schematic2.png)

| Component pin | Connects to |
|---|---|
| LCD RS / E | D12 / D11 |
| LCD D4, D5, D6, D7 | D5, D4, D3, D2 |
| LCD VSS, R/W, V0, backlight cathode | GND |
| LCD VDD | 5V |
| LCD backlight anode | 5V through 220 Ω |
| HC-SR04 Trig / Echo | D9 / D10 |
| HC-SR04 VCC / GND | 5V / GND |
| Buzzer + / − | D6 / GND |

## Code Structure

| File | Purpose |
|---|---|
| `ultrasonicProxAlarm.ino` | Setup, main loop, LCD output, alert threshold |
| `sensor.h` | Sensor pins, trigger and echo timing |
| `alarm.h` | Buzzer pin, note frequencies, alarm tones |

## Getting Started

1. Wire the circuit as shown above.
2. Put all three code files in a folder named `ultrasonicProxAlarm`.
3. Open the sketch in the Arduino IDE. `LiquidCrystal` is the only library used.
4. Select **Arduino Nano**, choose the port, and upload. Some Nano clones need the **Old Bootloader** processor option.

To change the trigger distance, edit `ALERTDISTANCE` in the `.ino` file.

## How It Works

1. A 10 µs pulse on `TRIG` makes the sensor emit a 40 kHz ultrasonic burst.
2. `pulseIn()` times how long `ECHO` stays HIGH, which is the round-trip travel time.
3. The time is converted to distance and shown on the LCD.
4. Below 20 cm, the buzzer alternates between 523 Hz and 262 Hz.

## Equations

**Distance from echo time** (divided by 2 because the sound travels there and back):

$$d = \frac{v \cdot t}{2} = \frac{0.0343 \cdot t}{2}$$

where *d* is in cm, *t* is in µs, and *v* = 0.0343 cm/µs (speed of sound at about 20 °C).

**Echo time at the alert threshold:**

$$t = \frac{2d}{v} = \frac{2 \times 20}{0.0343} \approx 1166\ \mu s$$

**Maximum distance allowed by the 30,000 µs timeout:**

$$d_{max} = \frac{0.0343 \times 30000}{2} \approx 515\ cm$$

This is a software limit. The HC-SR04 is typically rated to about 400 cm.

**Temperature dependence of sound speed** (not used in the code, but useful for better accuracy), with *T* in °C and *v* in m/s:

$$v \approx 331.3 + 0.606\,T$$

**Period of each alarm tone:**

$$T = \frac{1}{f} \quad\Rightarrow\quad T_{C5} \approx 1.91\ ms,\quad T_{C4} \approx 3.82\ ms$$

## Concepts Learned

- Time-of-flight distance measurement
- Digital I/O and microsecond-level timing (`delayMicroseconds`, `pulseIn`)
- Handling sensor timeouts
- Driving a character LCD in 4-bit mode, including overwriting leftover characters
- Generating sound with `tone()` and `noTone()`
- Splitting a program into header files
- Using `const` values and `#define` for pins and settings
- Breadboard prototyping and schematic design in EasyEDA

## Known Limitations and Future Improvements

### Combined blocking delays

Reading the sensor, sounding the alarm and updating the display all run
one after another in `loop()`, so their delays add up:

| Step | Approximate blocking time |
|---|---|
| `readSensor()` | Echo round-trip time, limited by a 30 ms timeout |
| Display update | A few milliseconds |
| `alertSystem()` (alert) | 1000 ms (two 500 ms tones) |
| `delay(DELAY)` (normal reading) | 1000 ms |

As a result, the system takes a new reading only about once per second.
An object that enters and leaves the alert zone between readings can be
missed, and the display can't update while the alarm is playing.

**Planned fix:** I plan to separate these into independent tasks using a
real-time operating system (RTOS), such as FreeRTOS:

- **Sensor task:** reads the distance at a fixed rate and shares the result
- **Alarm task:** plays the tones when the distance is below the threshold
- **Display task:** updates the LCD with the latest reading

Each task will use `vTaskDelay()` instead of `delay()`, so one task can run
while another is waiting.

### Other issues

- `delay()` blocks the program. Timing with `millis()` would make it more responsive.

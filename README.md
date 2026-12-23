# ESP32 Button LED Toggle

An ESP32 Arduino sketch that toggles a red LED on each press of a momentary pushbutton, using non-blocking software debouncing and serial logging. Designed and wired for simulation in [Wokwi](https://wokwi.com) with no external libraries required.

## Features

- **Edge-triggered toggle:** Toggles the LED once per button press rather than repeating while held down.
- **Non-blocking debounce:** Filters mechanical switch bounce using `millis()` with a configurable 50 ms delay (no `delay()` calls).
- **Internal pull-up wiring:** Uses the ESP32's built-in `INPUT_PULLUP` resistor so no external pull-up resistor is needed for the button.
- **Serial feedback:** Logs `pressed` to the Serial Monitor at `115200` baud on every debounced press.

## Components

| Part ID | Component | Details |
| --- | --- | --- |
| `esp` | ESP32 DevKitC V4 | `board-esp32-devkit-c-v4` |
| `led1` | Red LED | `wokwi-led` (`color: red`) |
| `r1` | 220 Ω Resistor | `wokwi-resistor` (current-limiting resistor for LED) |
| `btn1` | Green Pushbutton | `wokwi-pushbutton` (`color: green`, `xray: 1`) |

## Wiring

| From | To | Purpose |
| --- | --- | --- |
| `esp:26` (GPIO 26) | `r1:2` | LED control output through resistor |
| `r1:1` | `led1:A` (Anode) | Current-limited power to LED |
| `led1:C` (Cathode) | `esp:GND.2` | LED ground return |
| `esp:14` (GPIO 14) | `btn1:1.l` | Button signal input (`INPUT_PULLUP`) |
| `btn1:2.l` | `esp:GND.1` | Button ground return (active-low) |
| `esp:TX` / `esp:RX` | `$serialMonitor:RX` / `$serialMonitor:TX` | Serial Monitor connection in Wokwi |

> Because GPIO 14 is configured as `INPUT_PULLUP`, it reads `HIGH` while released and `LOW` when the button connects it to `GND`.

## How It Works

1. On startup (`setup()`), GPIO 26 is configured as `OUTPUT` (initialized `LOW`, so the LED starts off), GPIO 14 is configured as `INPUT_PULLUP`, and Serial starts at `115200` baud.
2. Each iteration of `loop()` reads GPIO 14 and compares it to `previousReading`. Whenever the raw reading changes, `lastDebounceTime` resets to `millis()`.
3. Once the reading remains unchanged for at least `debounceDelay` (`50` ms), it is accepted as the new `stableButtonState`.
4. If the new stable state is `LOW` (button pressed), `ledState` is inverted, written to `ledPin`, and `"pressed"` is printed over Serial.

## Getting Started

### Run in Wokwi

1. Open a new ESP32 project at [wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32).
2. Copy the contents of `sketch.ino` into the code editor.
3. Replace the contents of the `diagram.json` tab with this project's `diagram.json`.
4. Start the simulation, open the Serial Monitor (115200 baud), and click the green pushbutton to toggle the LED.

### Run on Hardware (Arduino IDE)

1. Open `sketch.ino` in the Arduino IDE with ESP32 board support installed.
2. Wire the LED, 220 Ω resistor, and pushbutton according to the **Wiring** table above (using a breadboard and jumper wires).
3. Select your ESP32 board and serial port, then upload the sketch.
4. Open the Serial Monitor at **115200 baud** and press the button to toggle the LED and observe `pressed` messages.

## Project Structure

```text
button_led_toggle/
├── sketch.ino          # Main ESP32 debounce & toggle sketch
├── diagram.json        # Wokwi circuit parts and wiring
└── wokwi-project.txt   # Wokwi project reference URL
```

## Customization

- **Debounce timing:** Adjust `const unsigned long debounceDelay = 50;` (in milliseconds) in `sketch.ino`.
- **Changing pins:** Update `ledPin` and `buttonPin` at the top of `sketch.ino`, as well as the hardcoded pin numbers `26` and `14` inside `pinMode()` in `setup()` (and the corresponding connections in `diagram.json` if simulating in Wokwi).

## Dependencies

None — uses only built-in ESP32/Arduino core functions (`pinMode`, `digitalRead`, `digitalWrite`, `millis`, and `Serial`).

## Author

- **Aiden Stalin** (from `diagram.json`)
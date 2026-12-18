# TurnAP firmware

Phase 1 firmware for the ESP32: two synced steppers, a current-spike stop, and an e-stop, all on the machine with no network needed.

> **Status:** written to the [requirements](../docs/requirements.md), not yet run on hardware. Follow the test order in [docs/safety.md](../docs/safety.md): no rope attached, then low speed, then full speed.

## Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the ESP32 board package.
2. From the Library Manager, install **AccelStepper** and **Adafruit INA219**.
3. Open `turnap_esp32/turnap_esp32.ino`, pick your ESP32 board, and upload.
4. Open the Serial Monitor at 115200 baud with line endings on.

## Files

| File | Contents |
|---|---|
| `config.h` | Pins, speeds, and the current-stop threshold |
| `safety_stop.h/.cpp` | Stop logic in its own module: e-stop and current checks |
| `turnap_esp32.ino` | Main loop: safety check, motion, commands, status |

## Commands

| Command | Effect |
|---|---|
| `start` | Ramp up to the set speed |
| `stop` | Stop both motors |
| `speed <sps>` | Set speed in steps per second |
| `status` | Print one status line |

While running, it prints a JSON status line every 250 ms: state, stop reason, speed, turns (jump count), shaft angle, and current. The phone app will later read the same status over BLE.

## Things to check on first build

- **Current threshold.** `HIT_THRESHOLD_MA` is a placeholder. Calibrate it as described in [docs/safety.md](../docs/safety.md).
- **Direction.** If the two ends twist the rope instead of turning it, flip `RIGHT_DIR_INVERTED`.
- **INA219 voltage.** The INA219 reads up to 26 V on the bus, so a 24 V supply is close to its limit. Check the supply's real output.
- **Top speed.** AccelStepper drives steps from the main loop. If the motors stutter near `MAX_SPEED_SPS`, lower it or move to a timer-based stepper library.

# TurnAP requirements

## Vision and goals

TurnAP (working name) is a motorized jump rope: two synced posts turn the rope, and the machine stops itself the moment you hit it. It starts as a personal cardio tool and is designed to grow into a funded product.

- Bring back the communal, block-party feel of double dutch, where it is always someone's turn.
- Stop automatically and safely on any rope hit, with no dependence on the internet.
- Coach the jumper with camera form feedback, live voice, and adaptive daily workouts.
- Prove the single-rope version first, then extend to true double dutch (two ropes per side, phase-offset).
- Defensible value comes from the hardware, the per-user workout data, and the sensor-to-app-to-AI workflow, not from the AI model itself.

## System overview

Three layers are kept apart so safety never waits on the network. See the [architecture diagram](architecture.svg).

1. **Safety layer: ESP32 on the machine.** Drives both motors, reads the current sensor and e-stop. Stops on any hit. Works with no internet.
2. **Phone app (Android).** BLE control, camera and mic capture, session log. Talks only to the backend, never to Gemini. Bluetooth carries commands down and status up.
3. **Backend (Cloud Run).** The Gemini proxy holds the API key; Firestore stores workouts. Logs every prompt and response. Reached over HTTPS for sessions and clips.
4. **Gemini API (Google cloud).** Vision coaching, live voice, adaptive programs. Never in the stop loop. The API key stays on the server.

## Hardware

Two motorized posts hold the rope ends at hand height, about 6 to 8 feet apart; both motors share one controller. See the [concept sketch](concept.svg) and the [parts list](parts-list.md).

Start with a single rope to prove the spin, sense, and stop loop, then add a second rope per post for double dutch.

## Safety

See [safety.md](safety.md).

## ESP32 firmware

One ESP32 runs both motors from a single control loop, so they stay in sync by construction. Starter code: [firmware/turnap_esp32](../firmware/turnap_esp32).

- Drive two NEMA17 steppers through TMC2209 drivers using STEP/DIR pins (left 25/26, right 32/33) with the AccelStepper library.
- Read the INA219 current sensor over I2C (SDA 21, SCL 22) every loop and stop both motors when current exceeds a calibrated threshold in mA.
- Read the e-stop button on pin 27 every loop and stop on press.
- Accept commands: start, stop, set speed (steps per second). First over Serial, later over BLE.
- Report status to the app: running or stopped, stop reason, current speed, jump count.
- Write all stop logic as its own module so it can later watch both motors independently.
- Build around shaft angle, not only RPM, so a second rope can be added as a phase offset for double dutch.

## Phone app

Android first, built in Google AI Studio and exported to Antigravity when BLE and auth need deeper work.

- Connect to the ESP32 over Bluetooth Low Energy and send start, stop, and speed commands.
- Show live jump count, speed, and stop reason.
- Capture short camera clips (2 to 4 frames per second, 3 to 5 second buffers) for form coaching.
- Optionally hold a live audio session for voice coaching.
- Log every session locally, then sync to the backend.
- Never call Gemini directly or ship an API key; all AI calls go through the backend.
- iOS is out of scope for v1 because AI Studio generates native Android only.

## Backend and data

The backend holds the Gemini API key, proxies every AI call, and stores workout history. Prototype on Cloud Run with Firestore in AI Studio, then harden in Antigravity. Tables and rules: [data-model.md](data-model.md).

## AI features

Four features, all through the backend proxy and none in the safety loop. Prompts and schema: [ai/](../ai).

| Feature | How it works | Latency expectation |
|---|---|---|
| Form coaching | Short video clip plus session context sent to a Gemini vision model; returns one cue under 15 words and a category tag as JSON | 1 to 3 seconds, so periodic (every 20 to 30 seconds) |
| Live voice coaching | Persistent Live API audio session fed jump count, speed, and stop events | Near real time |
| Adaptive programming | Last 7 to 14 sessions sent as JSON; structured output returns tomorrow's intervals and a one-line difficulty note | End of session |
| Camera body and rope tracking | Spatial vision-language model; future layer only | Not a replacement for the current-sensor stop |

## Open questions

- [ ] Which parts are already on hand, and which still need buying?
- [ ] Rope length and post spacing (about 6 to 8 feet apart is the working assumption).
- [ ] Final product name: TurnAP is the working choice; check domain, social handles, and trademark conflicts.
- [ ] Android only for v1, or plan an iOS path?
- [ ] Does the app need user accounts at launch? Firebase Auth is not yet supported in AI Studio's Android mode.
- [ ] Current-stop threshold in mA: to be measured during calibration.

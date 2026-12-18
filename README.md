# TurnAP

**An open source motorized jump rope. Two synced posts turn the rope, and the machine stops itself the moment you hit it.**

TurnAP (working name) starts as a personal cardio tool and is designed to grow into true double dutch. It brings back the communal, block-party feel of double dutch, where it is always someone's turn.

![TurnAP hardware concept: two synced posts turn one rope, one control box drives both](docs/concept.svg)

## Goals

- **Always someone's turn.** Bring back the communal, block-party feel of double dutch.
- **Safe by itself.** Stop automatically on any rope hit, with no dependence on the internet.
- **A coach, not just a turner.** Camera form feedback, live voice, and adaptive daily workouts.
- **Single rope first.** Prove spin, sense, and stop on one rope, then extend to true double dutch (two ropes per side, phase-offset).
- **Value in the system.** The hardware, the per-user workout data, and the sensor-to-app-to-AI workflow, not the AI model itself.

## How it works

Three layers are kept apart so safety never waits on the network.

![TurnAP system architecture: safety on the ESP32, phone app, backend, Gemini API](docs/architecture.svg)

| Layer | What it does |
|---|---|
| **Safety layer: ESP32 on the machine** | Drives both motors, reads the current sensor and e-stop. Stops on any hit. Works with no internet. |
| **Phone app (Android)** | BLE control, camera and mic capture, session log. Talks only to the backend. |
| **Backend (Cloud Run + Firestore)** | Holds the Gemini API key, proxies every AI call, stores workouts, logs every prompt and response. |
| **Gemini API** | Vision coaching, live voice, adaptive programs. Never in the stop loop. |

The ESP32 stops the motors on its own; the phone and backend only add coaching and data on top.

## Safety first

Safety never depends on software outside the ESP32 or on any network connection. A current spike stops both motors, a physical e-stop cuts power even if code hangs, and the AI layer may advise and coach but can never delay or override a stop. Read the full list in [docs/safety.md](docs/safety.md) before building or testing.

## Repository

| Path | Contents |
|---|---|
| [docs/requirements.md](docs/requirements.md) | Full requirements: hardware, firmware, app, backend, AI |
| [docs/parts-list.md](docs/parts-list.md) | Parts for the single rope prototype |
| [docs/safety.md](docs/safety.md) | Safety requirements and test procedure |
| [docs/data-model.md](docs/data-model.md) | Backend tables and data rules |
| [docs/roadmap.md](docs/roadmap.md) | Build phases and the gate each must pass |
| [firmware/turnap_esp32](firmware/turnap_esp32) | Starter ESP32 firmware: synced motors, current stop, e-stop |
| [ai/](ai) | Coaching prompts and the workout response schema |

## Status

Pre-prototype. Phase 1 is the mechanical and safety loop: both motors spinning in sync with no rope attached, with the e-stop and current stop working every time. See the [roadmap](docs/roadmap.md).

The firmware in this repo is a starting point written to the requirements. It has not yet been run on hardware.

## Contributing

TurnAP is early. Ideas, questions, and feedback are welcome: open an issue to start a conversation. See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

Code is released under the [MIT License](LICENSE). An open hardware license for the physical designs will be added when the hardware files are published.

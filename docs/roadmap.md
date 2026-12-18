# Roadmap

Each phase is done when its gate passes.

| # | Phase | Tools | Gate |
|---|---|---|---|
| 1 | Mechanical and safety loop | Arduino IDE, AccelStepper, Adafruit INA219 | Both motors spin in sync with no rope, and e-stop and current stop work every time |
| 2 | Single rope between two posts | | Stable arc at jump speed; a deliberate hit stops both motors within a fraction of a second |
| 3 | Phone app and BLE control | Google AI Studio, Android | Start, stop, and speed from the phone on a real device |
| 4 | Backend and data layer | AI Studio, then Antigravity; Cloud Run and Firestore | Sessions saved and Gemini calls routed through the proxy |
| 5 | AI coaching | Gemini | Form cues, adaptive programs, then live voice |
| 6 | Double dutch | | Second rope per post, phase-offset 180 degrees, one motor per post |
| 7 | Brand, demo, and pitch materials | | |

**Current phase:** 1.

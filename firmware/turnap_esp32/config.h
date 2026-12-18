// TurnAP ESP32 configuration.
// Change values here, not in the code. Re-run the safety test order
// (no rope, then low speed, then full speed) after any change.
#pragma once

// ---- Pins (see docs/parts-list.md) ----
constexpr int PIN_LEFT_STEP  = 25;
constexpr int PIN_LEFT_DIR   = 26;
constexpr int PIN_RIGHT_STEP = 32;
constexpr int PIN_RIGHT_DIR  = 33;
constexpr int PIN_I2C_SDA    = 21;
constexpr int PIN_I2C_SCL    = 22;
constexpr int PIN_ESTOP      = 27;   // button to GND, internal pull-up

// The posts face each other, so one motor usually needs its direction
// flipped for both ends to turn the rope the same way. Check with no rope.
constexpr bool RIGHT_DIR_INVERTED = true;

// ---- Motion ----
// NEMA17 = 200 full steps per turn. TMC2209 in standalone mode with
// MS1 and MS2 both low = 8 microsteps, so 1600 steps per shaft turn.
constexpr long  STEPS_PER_REV     = 200L * 8;
constexpr float MAX_SPEED_SPS     = 3200.0f;  // steps per second (2 turns/s)
constexpr float DEFAULT_SPEED_SPS = 800.0f;   // start slow
constexpr float RAMP_SPS_PER_SEC  = 1600.0f;  // how fast speed changes

// ---- Safety ----
// NOT CALIBRATED. Measure normal running current on your build and set
// this a safe margin above it (see docs/safety.md). Compile-time only on
// purpose: nothing over Serial or BLE can raise it.
constexpr float HIT_THRESHOLD_MA = 1500.0f;

// ---- Reporting ----
constexpr unsigned long STATUS_INTERVAL_MS = 250;

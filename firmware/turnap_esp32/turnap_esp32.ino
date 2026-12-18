// TurnAP ESP32 firmware: phase 1, mechanical and safety loop.
//
// One loop drives both posts, so they stay in sync by construction.
// Every pass it checks the e-stop and the current sensor, and on any trip
// it stops BOTH motors at once. Nothing from Serial (or BLE, later) can
// delay or override a stop.
//
// STATUS: starting point written to docs/requirements.md. Not yet run on
// hardware. First test with NO ROPE attached, then low speed, then full.
//
// Libraries (Arduino Library Manager): AccelStepper, Adafruit INA219.
//
// Serial commands, 115200 baud, one per line:
//   start          start turning at the set speed (ramps up)
//   stop           stop both motors
//   speed <sps>    set speed in steps per second (0 to MAX_SPEED_SPS)
//   status         print one status line now
//
// Status lines are JSON, for example:
//   {"state":"running","reason":"none","speed_sps":800,"target_sps":800,
//    "turns":12,"angle_deg":90.0,"current_ma":412.0,"peak_ma":530.0}

#include <AccelStepper.h>

#include "config.h"
#include "safety_stop.h"

AccelStepper leftMotor(AccelStepper::DRIVER, PIN_LEFT_STEP, PIN_LEFT_DIR);
AccelStepper rightMotor(AccelStepper::DRIVER, PIN_RIGHT_STEP, PIN_RIGHT_DIR);
SafetyStop safety;

void printStatus();

bool running = false;
StopReason lastStop = StopReason::Boot;
float targetSps = DEFAULT_SPEED_SPS;
float currentSps = 0;
long sessionStartPos = 0;
unsigned long lastRampUs = 0;
unsigned long lastStatusMs = 0;

// ---- Motion ----

void applySpeed(float sps) {
  currentSps = sps;
  leftMotor.setSpeed(sps);
  rightMotor.setSpeed(sps);
}

// Stops both motors together. Step pulses end at once; the TMC2209s stay
// powered, so the shafts hold position, which brakes the rope instead of
// letting it coast.
void stopAll(StopReason reason) {
  bool wasRunning = running;
  running = false;
  applySpeed(0);
  lastStop = reason;
  if (wasRunning) printStatus();
}

void startTurning() {
  if (running) return;
  if (!safety.readyToStart()) {
    Serial.println(F("{\"error\":\"not ready: check e-stop and current sensor\"}"));
    return;
  }
  sessionStartPos = leftMotor.currentPosition();
  safety.resetPeak();
  lastStop = StopReason::None;
  applySpeed(0);
  lastRampUs = micros();
  running = true;
  printStatus();
}

// Moves currentSps toward targetSps at RAMP_SPS_PER_SEC, about once a ms.
void updateRamp() {
  unsigned long now = micros();
  unsigned long dt = now - lastRampUs;
  if (dt < 1000) return;
  lastRampUs = now;
  if (currentSps == targetSps) return;
  float step = RAMP_SPS_PER_SEC * (dt / 1e6f);
  float next = currentSps < targetSps ? min(currentSps + step, targetSps)
                                      : max(currentSps - step, targetSps);
  applySpeed(next);
}

// Shaft angle, not just speed, so a second rope can later run at a
// 180 degree phase offset for double dutch.
float shaftAngleDeg() {
  long p = leftMotor.currentPosition() % STEPS_PER_REV;
  if (p < 0) p += STEPS_PER_REV;
  return p * 360.0f / STEPS_PER_REV;
}

// One full rope turn = one jump.
long turnsThisSession() {
  return labs(leftMotor.currentPosition() - sessionStartPos) / STEPS_PER_REV;
}

// ---- Reporting and commands ----

void printStatus() {
  Serial.printf(
      "{\"state\":\"%s\",\"reason\":\"%s\",\"speed_sps\":%.0f,"
      "\"target_sps\":%.0f,\"turns\":%ld,\"angle_deg\":%.1f,"
      "\"current_ma\":%.1f,\"peak_ma\":%.1f}\n",
      running ? "running" : "stopped", stopReasonName(lastStop), currentSps,
      targetSps, turnsThisSession(), shaftAngleDeg(), safety.lastCurrentMa(),
      safety.peakCurrentMa());
}

void handleCommand(String line) {
  line.trim();
  line.toLowerCase();
  if (line == "start") {
    startTurning();
  } else if (line == "stop") {
    stopAll(StopReason::User);
  } else if (line.startsWith("speed ")) {
    float sps = line.substring(6).toFloat();
    if (sps < 0 || sps > MAX_SPEED_SPS) {
      Serial.printf("{\"error\":\"speed must be 0 to %.0f\"}\n", MAX_SPEED_SPS);
      return;
    }
    targetSps = sps;
    printStatus();
  } else if (line == "status") {
    printStatus();
  } else if (line.length() > 0) {
    Serial.println(F("{\"error\":\"unknown command\"}"));
  }
}

// Reads Serial without blocking so the step loop never waits on it.
void pollSerial() {
  static String buffer;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (buffer.length()) handleCommand(buffer);
      buffer = "";
    } else if (buffer.length() < 32) {
      buffer += c;
    }
  }
}

// ---- Setup and loop ----

void setup() {
  Serial.setTxBufferSize(1024);  // status prints must not stall stepping
  Serial.begin(115200);

  leftMotor.setMaxSpeed(MAX_SPEED_SPS);
  rightMotor.setMaxSpeed(MAX_SPEED_SPS);
  rightMotor.setPinsInverted(RIGHT_DIR_INVERTED, false, false);
  applySpeed(0);

  if (!safety.begin()) {
    lastStop = StopReason::SensorFault;
    Serial.println(F("{\"error\":\"INA219 not found: motors locked out\"}"));
  }
  printStatus();
}

void loop() {
  // 1. Safety, every pass, before anything else.
  StopReason trip = safety.check();
  if (running && trip != StopReason::None) stopAll(trip);

  // 2. Motion. Both motors step from the same loop at the same speed.
  if (running) {
    updateRamp();
    leftMotor.runSpeed();
    rightMotor.runSpeed();
  }

  // 3. Commands and status, which never block.
  pollSerial();
  if (millis() - lastStatusMs >= STATUS_INTERVAL_MS) {
    lastStatusMs = millis();
    if (running) printStatus();
  }
}

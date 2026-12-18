#include "safety_stop.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

const char* stopReasonName(StopReason r) {
  switch (r) {
    case StopReason::None:        return "none";
    case StopReason::User:        return "user";
    case StopReason::EStop:       return "estop";
    case StopReason::OverCurrent: return "overcurrent";
    case StopReason::SensorFault: return "sensor_fault";
    case StopReason::Boot:        return "boot";
  }
  return "unknown";
}

bool SafetyStop::begin() {
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Wire.setClock(400000);  // fast I2C keeps each reading short
  sensorOk_ = ina219_.begin(&Wire);
  return sensorOk_;
}

bool SafetyStop::readyToStart() {
  return sensorOk_ && digitalRead(PIN_ESTOP) == HIGH;
}

StopReason SafetyStop::check() {
  // E-stop first: it needs no I2C and cannot be slowed by the sensor.
  if (digitalRead(PIN_ESTOP) == LOW) return StopReason::EStop;
  if (!sensorOk_) return StopReason::SensorFault;

  lastCurrentMa_ = fabsf(ina219_.getCurrent_mA());
  if (lastCurrentMa_ > peakCurrentMa_) peakCurrentMa_ = lastCurrentMa_;
  if (lastCurrentMa_ > HIT_THRESHOLD_MA) return StopReason::OverCurrent;

  return StopReason::None;
}

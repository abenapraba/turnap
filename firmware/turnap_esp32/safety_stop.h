// Stop logic, kept in its own module so it can later watch each motor
// separately. It only decides whether to stop; the main loop acts on it
// by stopping both motors together.
#pragma once
#include <Adafruit_INA219.h>

enum class StopReason {
  None,
  User,         // "stop" command
  EStop,        // e-stop button pressed
  OverCurrent,  // current spike: likely a rope hit or stall
  SensorFault,  // current sensor missing at boot
  Boot          // initial state after power-up
};

const char* stopReasonName(StopReason r);

class SafetyStop {
 public:
  // Sets up the e-stop pin and the INA219. Returns false if the sensor
  // is missing; the machine must then refuse to start.
  bool begin();

  // Call every loop. Returns the reason to stop now, or StopReason::None.
  StopReason check();

  // True when it is safe to start: sensor present and e-stop released.
  bool readyToStart();

  float lastCurrentMa() const { return lastCurrentMa_; }
  float peakCurrentMa() const { return peakCurrentMa_; }
  void resetPeak() { peakCurrentMa_ = 0; }

 private:
  Adafruit_INA219 ina219_;
  bool sensorOk_ = false;
  float lastCurrentMa_ = 0;
  float peakCurrentMa_ = 0;
};

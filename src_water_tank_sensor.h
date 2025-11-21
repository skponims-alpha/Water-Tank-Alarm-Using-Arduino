#ifndef WATER_TANK_SENSOR_H
#define WATER_TANK_SENSOR_H

#include <Arduino.h>

class WaterTankSensor {
public:
  WaterTankSensor(uint8_t trigPin, uint8_t echoPin, uint16_t tankHeightCm = 175);
  void begin(unsigned long baud = 115200);
  float readDistanceCm();           // raw distance from sensor in cm
  float readLevelCm();              // computed water level in cm
  float readLevelPercent();         // computed percent full
  bool isValidReading(float r);     // simple validation
  void setLowLevelThresholdPercent(uint8_t p);
  bool isLow();
  void update();                    // perform a measurement and update internal state
  unsigned long lastDuration() const;
private:
  uint8_t _trig, _echo;
  uint16_t _tankHeight;
  float _lastDistance;
  unsigned long _lastDuration;
  uint8_t _lowThreshold;
};

#endif // WATER_TANK_SENSOR_H

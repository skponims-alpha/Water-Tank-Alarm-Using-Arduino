#include "water_tank_sensor.h"

WaterTankSensor::WaterTankSensor(uint8_t trigPin, uint8_t echoPin, uint16_t tankHeightCm)
: _trig(trigPin), _echo(echoPin), _tankHeight(tankHeightCm), _lastDistance(0), _lastDuration(0), _lowThreshold(20) {}

void WaterTankSensor::begin(unsigned long baud) {
  Serial.begin(baud);
  pinMode(_trig, OUTPUT);
  pinMode(_echo, INPUT);
  digitalWrite(_trig, LOW);
}

float WaterTankSensor::readDistanceCm() {
  digitalWrite(_trig, LOW);
  delayMicroseconds(2);
  digitalWrite(_trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(_trig, LOW);
  unsigned long duration = pulseIn(_echo, HIGH, 30000); // timeout 30ms
  _lastDuration = duration;
  if (duration == 0) return -1;
  float distance = (duration * 0.0343) / 2.0;
  _lastDistance = distance;
  return distance;
}

float WaterTankSensor::readLevelCm() {
  float d = readDistanceCm();
  if (!isValidReading(d)) return -1;
  return max(0.0f, (float)_tankHeight - d);
}

float WaterTankSensor::readLevelPercent() {
  float level = readLevelCm();
  if (level < 0) return -1;
  return (level / (float)_tankHeight) * 100.0;
}

bool WaterTankSensor::isValidReading(float r) {
  return (r > 0 && r <= _tankHeight);
}

void WaterTankSensor::setLowLevelThresholdPercent(uint8_t p) {
  _lowThreshold = p;
}

bool WaterTankSensor::isLow() {
  float perc = readLevelPercent();
  if (perc < 0) return false;
  return perc < _lowThreshold;
}

void WaterTankSensor::update() {
  readLevelPercent(); // updates internal state
}

unsigned long WaterTankSensor::lastDuration() const { return _lastDuration; }

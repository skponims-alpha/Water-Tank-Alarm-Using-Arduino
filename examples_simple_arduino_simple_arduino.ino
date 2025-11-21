#include <Arduino.h>
#include "water_tank_sensor.h"

WaterTankSensor tank(5, 18, 175); // TRIG, ECHO, tank height

void setup() {
  tank.begin(115200);
  pinMode(4, OUTPUT); // buzzer
  digitalWrite(4, LOW);
  tank.setLowLevelThresholdPercent(20);
  Serial.println("Water Tank Sensor Example");  
}

void loop() {
  float percent = tank.readLevelPercent();
  if (percent < 0) {
    Serial.println("Invalid reading");
  } else {
    Serial.print("Water Level: ");
    Serial.print(percent);
    Serial.println(" %");
    digitalWrite(4, percent < 20 ? HIGH : LOW);
  }
  delay(2000);
}

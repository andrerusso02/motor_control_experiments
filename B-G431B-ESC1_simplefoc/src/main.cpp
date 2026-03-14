#include <Arduino.h>

#include <SimpleFOC.h>

MagneticSensorPWM sensor = MagneticSensorPWM(PA15, 40, 1000);

void setup() {
  Serial.begin(115200);

  sensor.init();
  
  // Override the default 1200us timeout to match your successful digital input test
  sensor.timeout_us = 50000; 

  // Do not call sensor.enableInterrupt() for blocking mode

  Serial.println("Sensor ready in blocking mode");
  _delay(1000);
}

void loop() {
  sensor.update();
  Serial.print(sensor.getAngle());
  Serial.print("\t");
  Serial.println(sensor.getVelocity());
  
  _delay(10); 
}
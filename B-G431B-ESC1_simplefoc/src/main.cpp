#include <Arduino.h>

#include <SimpleFOC.h>


// ========================= POS SENSING ===============================

MagneticSensorPWM sensor = MagneticSensorPWM(PA15, 40, 1000);
void doPWM(){sensor.handlePWM();}

void setup() {
  Serial.begin(115200);

  sensor.init();
  sensor.enableInterrupt(doPWM);
  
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
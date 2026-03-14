#include <Arduino.h>

#include <SimpleFOC.h>

#define POS_SENSING_PWM_MIN 31
#define POS_SENSING_PWM_MAX 1046 


// ========================= POS SENSING ===============================

MagneticSensorPWM sensor = MagneticSensorPWM(PA15, POS_SENSING_PWM_MIN, POS_SENSING_PWM_MAX);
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


// ========================= FIND MIN MAX ===============================

// #define SENSOR_PIN PA15

// unsigned long min_pwm = 999999;
// unsigned long max_pwm = 0;

// void setup() {
//   Serial.begin(115200);
//   pinMode(SENSOR_PIN, INPUT);
  
//   Serial.println("Rotate the sensor fully a few times...");
//   delay(2000);
// }

// void loop() {
//   // Read the pulse width with a 50ms timeout
//   unsigned long pulseDuration = pulseIn(SENSOR_PIN, HIGH, 50000);

//   if (pulseDuration > 0) {
//     // Update min and max values
//     if (pulseDuration < min_pwm) min_pwm = pulseDuration;
//     if (pulseDuration > max_pwm) max_pwm = pulseDuration;

//     // Print the results
//     Serial.print("Current: ");
//     Serial.print(pulseDuration);
//     Serial.print(" us | Min: ");
//     Serial.print(min_pwm);
//     Serial.print(" us | Max: ");
//     Serial.println(max_pwm);
//   } else {
//     Serial.println("No pulse detected.");
//   }

//   // Small delay to make the serial output readable
//   delay(50);
// }


// ========================= DRIVER TESTING ===============================
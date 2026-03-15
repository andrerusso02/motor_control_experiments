#include <Arduino.h>

#include <SimpleFOC.h>

#define POS_SENSING_PWM_MIN 31
#define POS_SENSING_PWM_MAX 1046 


// ========================= POS SENSING ===============================

// MagneticSensorPWM sensor = MagneticSensorPWM(PA15, POS_SENSING_PWM_MIN, POS_SENSING_PWM_MAX);
// void doPWM(){sensor.handlePWM();}

// void setup() {
//   Serial.begin(115200);

//   sensor.init();
//   sensor.enableInterrupt(doPWM);
  
//   Serial.println("Sensor ready in blocking mode");
//   _delay(1000);
// }

// void loop() {
//   sensor.update();
//   Serial.print(sensor.getAngle());
//   Serial.print("\t");
//   Serial.println(sensor.getVelocity());
  
//   _delay(10); 
// }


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

#include <SimpleFOC.h>

BLDCDriver6PWM driver = BLDCDriver6PWM(A_PHASE_UH, A_PHASE_UL, A_PHASE_VH, A_PHASE_VL, A_PHASE_WH, A_PHASE_WL);


void setup() {

  Serial.begin(115200);
  _delay(5000);
  SimpleFOCDebug::enable(&Serial);
  
  // power supply voltage [V]
  driver.voltage_power_supply = 20.f;
  // Max DC voltage allowed - default voltage_power_supply
  driver.voltage_limit = 6.f;
  // dead_zone [0,1] - default 0.02f - 2%
  // driver.dead_zone = 0.05f;

  // driver init
  int ret = driver.init();
  if (ret == 0) {
    Serial.println("Driver init failed!");
    while(1);
  }
  // enable driver
  driver.enable();
  Serial.println("Driver ready!");
  _delay(1000);
}

void loop() {
    // setting pwm
    // phase A: 3V
    // phase B: 6V
    // phase C: 5V
    driver.setPwm(3,6,5);
    _delay(1000);
    Serial.println("PWM set to 3V, 6V, 5V");
}

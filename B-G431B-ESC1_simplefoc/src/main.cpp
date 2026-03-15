#include <Arduino.h>

#include <SimpleFOC.h>

#define POS_SENSING_PWM_MIN 31
#define POS_SENSING_PWM_MAX 1046 

# define N_PAIRS 18

BLDCDriver6PWM driver = BLDCDriver6PWM(A_PHASE_UH, A_PHASE_UL, A_PHASE_VH, A_PHASE_VL, A_PHASE_WH, A_PHASE_WL);
BLDCMotor motor = BLDCMotor(N_PAIRS);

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




// void setup() {

//   Serial.begin(115200);
//   _delay(5000);
//   SimpleFOCDebug::enable(&Serial);
  
//   // power supply voltage [V]
//   driver.voltage_power_supply = 20.f;
//   // Max DC voltage allowed - default voltage_power_supply
//   driver.voltage_limit = 6.f;
//   // dead_zone [0,1] - default 0.02f - 2%
//   // driver.dead_zone = 0.05f;

//   // driver init
//   int ret = driver.init();
//   if (ret == 0) {
//     Serial.println("Driver init failed!");
//     while(1);
//   }
//   // enable driver
//   driver.enable();
//   Serial.println("Driver ready!");
//   _delay(1000);
// }

// void loop() {
//     // setting pwm
//     // phase A: 3V
//     // phase B: 6V
//     // phase C: 5V
//     driver.setPwm(3,6,5);
//     _delay(1000);
//     Serial.println("PWM set to 3V, 6V, 5V");
// }

// ========================= OPEN LOOP TESTING ===============================


// instantiate the commander
Commander command = Commander(Serial);
void doTarget(char* cmd) { command.scalar(&motor.target, cmd); }
void doLimit(char* cmd) { command.scalar(&motor.voltage_limit, cmd); }

void setup() {

  // use monitoring with serial 
  Serial.begin(115200);
  SimpleFOCDebug::enable(&Serial);

  _delay(2000);

  // driver config
  // power supply voltage [V]
  driver.voltage_power_supply = 20.f; //set your power supply voltage;
  // limit the maximal dc voltage the driver can set
  driver.voltage_limit = 6.f; //set your voltage limit; Usually half of power supply voltage is a good 
  if(!driver.init()){
    Serial.println("Driver init failed!");
    return;
  }
  // link the motor and the driver
  motor.linkDriver(&driver);

  // limiting motor movements
  // start very low for high resistance motors
  // current = voltage / resistance, so try to be well under 1Amp
  // default voltage_power_supply
  motor.voltage_limit = 1.f;   // [V]
 
  // open loop control config
  motor.controller = MotionControlType::velocity_openloop;

  // init motor hardware
  if(!motor.init()){
    Serial.println("Motor init failed!");
    return;
  }

  // set the target velocity [rad/s]
  motor.target = 6.28; // one rotation per second

  // add target command T
  command.add('T', doTarget, "target velocity");
  command.add('L', doLimit, "voltage limit");

  Serial.println("Motor ready!");
  Serial.println("Set target velocity [rad/s]");
  _delay(1000);
}

int cnt_freq = 0;
int time_prev = -1;

void loop() {

  // loop FOC algorithm, should be called as 
  // frequently as possible for best 
  // performance (e.g. 1kHz+)
  motor.loopFOC();

  // open loop velocity movement
  motor.move();

  // user communication
  command.run();

  // monitoring
  cnt_freq++;
  if(cnt_freq >= 10000){
    if (time_prev > 0){
      unsigned long time_now = micros();
      unsigned long loop_time = time_now - time_prev;
      
      Serial.print("Loop FOC frequency: ");
      // Calculate frequency: (Number of loops * 1 million microseconds) / total time taken
      Serial.print((10000.0f * 1000000.0f) / loop_time);
      Serial.println(" Hz");
      
      time_prev = time_now;
    } else {
      time_prev = micros();
    }
    cnt_freq = 0; // Reset counter
  }
}

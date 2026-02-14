#include <QTRSensors.h>

#define NUM_SENSORS 5
#define EMITTER_PIN 2

QTRSensors qtr;

// Fixed threshold for detecting the line
int lineThreshold = 850;

// Proportional control constant
float Kp = 0.02; 

// Function declaration for motor control
void controlMotor(int motorSpeed, int steeringAngle);

void setup() {
  Serial.begin(115200);

  qtr.setTypeRC();
  unsigned char sensorPins[NUM_SENSORS] = {A0, A1, A2, A3, A4};
  qtr.setSensorPins(sensorPins, NUM_SENSORS);
  qtr.setTimeout(1000);

  Serial.println("Sensor Array Setup complete");

  // Automatic calibration
  qtr.calibrate();

  
  // qtr.printCalibration();
}

void loop() {
  // Read sensor values
  unsigned int sensorValues[NUM_SENSORS];
  qtr.read(sensorValues);

  // Send sensor values to the general driver
  Serial.print("S,");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print(sensorValues[i]);
    Serial.print(",");
  }
  Serial.println();

  // Debugging output: Print sensor values
  Serial.println("Sensor Values:");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(": ");
    Serial.println(sensorValues[i]);
  }

 // Determine if the robot is over the line
  bool onWhiteLine = sensorValues[2] < lineThreshold && sensorValues[3] < lineThreshold;

// Motor control logic
int motorSpeed;
int steeringAngle;

// Check if the robot is on a white line
if (onWhiteLine) {
    // Calculate the line position (weighted average of sensor values)
    float linePosition = (sensorValues[0] * -3 + sensorValues[1] * -1 + sensorValues[2] * 0 + sensorValues[3] * 1 + sensorValues[4] * 3) / 1000.0;

    // Proportional control to adjust steering based on line position
    steeringAngle = 90 + int(Kp * linePosition);

    // Adjust the steering angle within a desired range
    steeringAngle = constrain(steeringAngle, 70, 110);

    // Set the motor speed when on a white line
    motorSpeed = 50; 

  // Debugging output: Print line position
  Serial.print("Line Position: ");
  Serial.println(linePosition);

// Debugging output: Print whether on a white line
  Serial.print("On White Line: ");
  Serial.println(onWhiteLine);

  controlMotor(motorSpeed, steeringAngle);
  delay(50);

 }else {
    // Set default motor speed and steering angle when not on a white line
    motorSpeed = 0; // Stop the robot
    steeringAngle = 90; // Keep the wheels straight
}
}
// Function definition for motor control
void controlMotor(int motorSpeed, int steeringAngle) {
  // Motor control logic here, later
  Serial.print("M,");
  Serial.print(motorSpeed);
  Serial.print(",");
  Serial.print(steeringAngle);
  Serial.println();
}

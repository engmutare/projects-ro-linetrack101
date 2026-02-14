#include <SCServo.h>
#include <ESP32Servo.h>

SMS_STS st;

//const int servoPin = 19;

#define S_RXD 18
#define S_TXD 19

Servo steeringServo;

const uint16_t PWMA = 25;
const uint16_t AIN2 = 17;
const uint16_t AIN1 = 21;

const uint16_t ANALOG_WRITE_BITS = 8;

int freq = 100000;
int channel_A = 0;
int resolution = ANALOG_WRITE_BITS;

void initMotors() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  ledcSetup(channel_A, freq, resolution);
  ledcAttachPin(PWMA, channel_A);

}

void forwardA(uint16_t pwm) {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  ledcWrite(channel_A, pwm);
}

void controlMotor(int motorSpeed) {
  Serial.print("Received Motor Speed: ");
  Serial.println(motorSpeed);

  if (motorSpeed >= 0) {
    Serial1.println("Motor Direction: Forward");
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
  } else {
    Serial1.println("Motor Direction: Reverse");
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
  }
}

void controlServo(int steeringAngle) {
  // Apply servo control using SCServo library
  Serial.print("Control Servo with Angle: ");
  Serial.println(steeringAngle);
  steeringServo.write(map(steeringAngle, 0, 180, 0, 180));
}

void setup() {
  Serial.begin(115200);
  Serial.begin(1000000, SERIAL_8N1, S_RXD, S_TXD);
  st.pSerial = &Serial1;
  delay(1000);

  //steeringServo.attach(servoPin);

  initMotors();
}

void loop() {
  Serial.println("Inside loop");
  if (Serial.available() > 0) {
    // Read sensor data from the Arduino
    String data = Serial1.readStringUntil('\n');
    Serial.print("Raw data received: ");
    Serial.println(data);


    // Check if the received data is for motor and servo control
    if (data.startsWith("M")) {
      Serial.println("Inside if block");
      // Extract motorSpeed and steeringAngle from the received data
      int motorSpeed = 0;
      int steeringAngle = 90;

      // Check if sscanf successfully extracts values
      if (sscanf(data.c_str(), "M,%d,%d", &motorSpeed, &steeringAngle) == 2) {
        Serial.println("sscanf successful");
        // Call the motor and servo control functions
        controlMotor(motorSpeed);
        controlServo(steeringAngle);

        // Print the received command for debugging (optional)
        Serial.print("Received command: ");
        Serial.println(data);
      } else {
        // Handle parsing error, if any
        Serial.println("Error parsing motor and servo data.");
      }
    }
  }
}

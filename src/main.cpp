#include <Arduino.h>
#include "HCPCA9685.h"

#define I2CAdd 0x40

// создаём объект
HCPCA9685 pwm(I2CAdd);

// ----------- ПРОТОТИПЫ ФУНКЦИЙ (ВАЖНО!) -----------
void baseRotateLeft();
void baseRotateRight();
void shoulderServoForward();
void shoulderServoBackward();
void elbowServoForward();
void elbowServoBackward();
void wristServo1Forward();
void wristServo1Backward();
void wristServoCW();
void wristServoCCW();
void gripperServoForward();
void gripperServoBackward();

// ----------- НАСТРОЙКИ -----------

char state = 0;

const int dirPin = 3;
const int stepPin = 4;

int servo_pos = 100;

// ----------- SETUP -----------

void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);

  pwm.Init(SERVO_MODE);
  pwm.Sleep(false);

  Serial.begin(4800);
}

// ----------- LOOP -----------

void loop() {

  if (Serial.available() > 0) {
    state = Serial.read();

    if (state == 'r') baseRotateLeft();
    if (state == 't') baseRotateRight();

    if (state == 'y') shoulderServoForward();
    if (state == 'u') shoulderServoBackward();

    if (state == 'f') elbowServoForward();
    if (state == 'g') elbowServoBackward();

    if (state == 'h') wristServo1Backward();
    if (state == 'j') wristServo1Forward();

    if (state == 'v') wristServoCW();
    if (state == 'b') wristServoCCW();

    if (state == 'n') gripperServoBackward();
    if (state == 'm') gripperServoForward();
  }
}

// ----------- ФУНКЦИИ -----------

void baseRotateLeft() {
  digitalWrite(dirPin, HIGH);

  for (int i = 0; i < 100; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(4000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(4000);
  }
}

void baseRotateRight() {
  digitalWrite(dirPin, LOW);

  for (int i = 0; i < 100; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(4000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(4000);
  }
}

void shoulderServoForward() {
  servo_pos += 10;
  pwm.Servo(2, servo_pos);
}

void shoulderServoBackward() {
  servo_pos -= 10;
  pwm.Servo(2, servo_pos);
}

void elbowServoForward() {
  servo_pos += 10;
  pwm.Servo(0, servo_pos);
}

void elbowServoBackward() {
  servo_pos -= 10;
  pwm.Servo(0, servo_pos);
}

void wristServo1Forward() {
  servo_pos += 10;
  pwm.Servo(8, servo_pos);
}

void wristServo1Backward() {
  servo_pos -= 10;
  pwm.Servo(8, servo_pos);
}

void wristServoCW() {
  servo_pos += 10;
  pwm.Servo(4, servo_pos);
}

void wristServoCCW() {
  servo_pos -= 10;
  pwm.Servo(4, servo_pos);
}

void gripperServoForward() {
  servo_pos += 10;
  pwm.Servo(5, servo_pos);
}

void gripperServoBackward() {
  servo_pos -= 10;
  pwm.Servo(5, servo_pos);
}
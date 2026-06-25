#include <Arduino.h>
#include "HCPCA9685.h"

#define I2CAdd 0x40

HCPCA9685 pwm(I2CAdd);

// ----------- ПРОТОТИПЫ -----------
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

// ----------- ПИНЫ ШАГОВОГО МОТОРА -----------
const int dirPin  = 3;
const int stepPin = 4;

// ----------- ПОЗИЦИИ СЕРВОПРИВОДОВ (каждый отдельно!) -----------
//   Канал 0 = локоть (elbow)
//   Канал 2 = плечо  (shoulder)
//   Канал 4 = запястье вращение (wrist rotate)
//   Канал 5 = захват  (gripper)
//   Канал 8 = запястье наклон (wrist tilt)

int pos_elbow    = 240;   // канал 0  (середина диапазона)
int pos_shoulder = 240;   // канал 2
int pos_wristRot = 240;   // канал 4
int pos_gripper  = 240;   // канал 5
int pos_wristTlt = 240;   // канал 8

// Ограничения: 0..480 это полный диапазон библиотеки
const int POS_MIN = 0;
const int POS_MAX = 480;
const int STEP    = 10;

// ----------- SETUP -----------
void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin,  OUTPUT);

  pwm.Init(SERVO_MODE);
  pwm.Sleep(false);

  Serial.begin(4800);
  Serial.println("Ready! Keys: r/t=base, y/u=shoulder, f/g=elbow, h/j=wrist, v/b=rotate, n/m=gripper");
}

// ----------- LOOP -----------
void loop() {
  if (Serial.available() > 0) {
    char state = Serial.read();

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

// ----------- ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ -----------
// Ограничивает значение в пределах [POS_MIN, POS_MAX]
int clamp(int val) {
  if (val < POS_MIN) return POS_MIN;
  if (val > POS_MAX) return POS_MAX;
  return val;
}

// ----------- ШАГОВЫЙ МОТОР (основание) -----------
void baseRotateLeft() {
  digitalWrite(dirPin, HIGH);
  for (int i = 0; i < 100; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(4000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(4000);
  }
  Serial.println("Base <- LEFT");
}

void baseRotateRight() {
  digitalWrite(dirPin, LOW);
  for (int i = 0; i < 100; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(4000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(4000);
  }
  Serial.println("Base -> RIGHT");
}

// ----------- ПЛЕЧО (канал 2) -----------
void shoulderServoForward() {
  pos_shoulder = clamp(pos_shoulder + STEP);
  pwm.Servo(2, pos_shoulder);
  Serial.print("Shoulder: "); Serial.println(pos_shoulder);
}

void shoulderServoBackward() {
  pos_shoulder = clamp(pos_shoulder - STEP);
  pwm.Servo(2, pos_shoulder);
  Serial.print("Shoulder: "); Serial.println(pos_shoulder);
}

// ----------- ЛОКОТЬ (канал 0) -----------
void elbowServoForward() {
  pos_elbow = clamp(pos_elbow + STEP);
  pwm.Servo(0, pos_elbow);
  Serial.print("Elbow: "); Serial.println(pos_elbow);
}

void elbowServoBackward() {
  pos_elbow = clamp(pos_elbow - STEP);
  pwm.Servo(0, pos_elbow);
  Serial.print("Elbow: "); Serial.println(pos_elbow);
}

// ----------- ЗАПЯСТЬЕ НАКЛОН (канал 8) -----------
void wristServo1Forward() {
  pos_wristTlt = clamp(pos_wristTlt + STEP);
  pwm.Servo(8, pos_wristTlt);
  Serial.print("Wrist tilt: "); Serial.println(pos_wristTlt);
}

void wristServo1Backward() {
  pos_wristTlt = clamp(pos_wristTlt - STEP);
  pwm.Servo(8, pos_wristTlt);
  Serial.print("Wrist tilt: "); Serial.println(pos_wristTlt);
}

// ----------- ЗАПЯСТЬЕ ВРАЩЕНИЕ (канал 4) -----------
void wristServoCW() {
  pos_wristRot = clamp(pos_wristRot + STEP);
  pwm.Servo(4, pos_wristRot);
  Serial.print("Wrist rot: "); Serial.println(pos_wristRot);
}

void wristServoCCW() {
  pos_wristRot = clamp(pos_wristRot - STEP);
  pwm.Servo(4, pos_wristRot);
  Serial.print("Wrist rot: "); Serial.println(pos_wristRot);
}

// ----------- ЗАХВАТ (канал 5) -----------
void gripperServoForward() {
  pos_gripper = clamp(pos_gripper + STEP);
  pwm.Servo(5, pos_gripper);
  Serial.print("Gripper: "); Serial.println(pos_gripper);
}

void gripperServoBackward() {
  pos_gripper = clamp(pos_gripper - STEP);
  pwm.Servo(5, pos_gripper);
  Serial.print("Gripper: "); Serial.println(pos_gripper);
}
#include <Arduino.h>
#include "HCPCA9685.h"

#define I2CAdd 0x40
HCPCA9685 pwm(I2CAdd);

// ----------- ПИНЫ ШАГОВОГО МОТОРА -----------
const int dirPin  = 3;
const int stepPin = 4;

// ----------- НАСТРОЙКА ПЛАВНОСТИ -----------
const int POS_MIN = 0;
const int POS_MAX = 480;
const int STEP = 30; // шаг за одно нажатие клавиши
const int SMOOTH_STEP = 1; // размер микро-шага (меньше = плавнее)
const int SMOOTH_MS = 12; // пауза между микро-шагами в мс

// ----------- СТРУКТУРА СУСТАВА -----------
struct Joint {
  byte channel;
  int current;
  int target;
  const char* name;
};

// ----------- СУСТАВЫ -----------
// канал текущая цель имя
Joint shoulder = {2, 240, 240, "S"};
Joint elbow = {0, 240, 240, "E"};
Joint wristTlt = {8, 240, 240, "WT"};
Joint wristRot = {4, 240, 240, "WR"};
Joint gripper = {5, 240, 240, "G"};

unsigned long lastStepTime = 0;

// ----------- СТРУКТУРА ПОЗЫ -----------
struct Pose {
  int shoulder;
  int elbow;
  int wristTlt;
  int wristRot;
  int gripper;
};

// =============================================================
//   ПОЗЫ — заполни сама после калибровки!
//   Как найти числа:
//     1. Запусти Serial Monitor
//     2. Клавишами доведи руку в нужное положение
//     3. Нажми пробел — увидишь текущие числа
//     4. Скопируй их сюда
// =============================================================

// ----------- S E WT WR G -----------
Pose HOME = {240, 240, 240, 240, 240}; //нейтраль (default)
Pose POSE1 = {240, 240, 240, 240, 240}; //=== поза 1 - замени числа!!! ===
Pose POSE2 = {240, 240, 240, 240, 240}; //=== поза 2 - замени числа!!! ===
Pose POSE3 = {240, 240, 240, 240, 240}; //=== поза 3 - замени числа!!! ===
Pose POSE4 = {240, 240, 240, 240, 240}; //=== поза 4 - замени числа!!! ===

// =============================================================

// ----------- ВСПОМОГАТЕЛЬНЫЕ -----------
int clamp(int val) {
  return val < POS_MIN ? POS_MIN : (val > POS_MAX ? POS_MAX : val);
}

void setTarget(Joint &j, int delta) {
  j.target = clamp(j.target + delta);
}

// ----------- ПРИМЕНИТЬ ПОЗУ -----------
void goToPose(Pose p) {
  shoulder.target = clamp(p.shoulder);
  elbow.target = clamp(p.elbow);
  wristTlt.target = clamp(p.wristTlt);
  wristRot.target = clamp(p.wristRot);
  gripper.target = clamp(p.gripper);
}

// ----------- ВЫВОД ТЕКУЩЕЙ ПОЗИЦИИ -----------
void printCurrentPose() {
  Serial.println("--- current position ---");
  Serial.print(" S:"); Serial.print(shoulder.current);
  Serial.print(" E:"); Serial.print(elbow.current);
  Serial.print(" WT:"); Serial.print(wristTlt.current);
  Serial.print(" WR:"); Serial.print(wristRot.current);
  Serial.print(" G:"); Serial.println(gripper.current);
  Serial.println(" (скопируй в нужную Pose!!!)");
}

// ----------- ОБНОВЛЕНИЕ ОДНОГО СУСТАВА -----------
bool updateJoint(Joint &j) {
  if (j.current == j.target) return false;

  if (j.current < j.target) j.current = min(j.current + SMOOTH_STEP, j.target);
  else j.current = max(j.current - SMOOTH_STEP, j.target);

  pwm.Servo(j.channel, j.current);
  return true;
}

// ----------- SETUP -----------
void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);

  pwm.Init(SERVO_MODE);
  pwm.Sleep(false);

  Serial.begin(4800);

  // При включении едем в HOME — рука должна стоять там же физически!
  goToPose(HOME);

  Serial.println("=== DUMM-E is ready! ===");
  Serial.println("");
  Serial.println("-- КАЛИБРОВКА (найти позиции) --");
  Serial.println(" y/u = shoulder f/g = elbow");
  Serial.println(" h/j = wristTlt v/b = wristRot");
  Serial.println(" n/m = gripper r/t = base");
  Serial.println("");
  Serial.println("-- ПОЗЫ --");
  Serial.println(" 1=HOME 2=POSE1 3=POSE2 4=POSE3 5=POSE4");
}

// ----------- LOOP -----------
void loop() {

  //1. Читаем команду
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    
    //--- калибровка клавишами ---
    if (cmd == 'y') setTarget(shoulder, +STEP);
    if (cmd == 'u') setTarget(shoulder, -STEP);

    if (cmd == 'f') setTarget(elbow, +STEP);
    if (cmd == 'g') setTarget(elbow, -STEP);
    
    if (cmd == 'h') setTarget(wristTlt, +STEP);
    if (cmd == 'j') setTarget(wristTlt, -STEP);

    if (cmd == 'v') setTarget(wristRot, +STEP);
    if (cmd == 'b') setTarget(wristRot, -STEP);

    if (cmd == 'n') setTarget(gripper, +STEP);
    if (cmd == 'm') setTarget(gripper, -STEP);

    //--- основание ---
    if (cmd == 'r') {
      digitalWrite(dirPin, HIGH);
      for (int i = 0; i < 100; i++) {
        digitalWrite(stepPin, HIGH); delayMicroseconds(4000);
        digitalWrite(stepPin, LOW);  delayMicroseconds(4000);
      }
      Serial.println("Base <- LEFT");
    }

    if (cmd == 't') {
      digitalWrite(dirPin, LOW);
      for (int i = 0; i < 100; i++) {
        digitalWrite(stepPin, HIGH); delayMicroseconds(4000);
        digitalWrite(stepPin, LOW);  delayMicroseconds(4000);
      }
      Serial.println("Base -> RIGHT");
    }

    // --- показать позицию (для калибровки) ---
    if (cmd == ' ') printCurrentPose();
 
    // --- позы ---
    if (cmd == '1') { goToPose(HOME);  Serial.println("-> HOME");  }
    if (cmd == '2') { goToPose(POSE1); Serial.println("-> POSE1"); }
    if (cmd == '3') { goToPose(POSE2); Serial.println("-> POSE2"); }
    if (cmd == '4') { goToPose(POSE3); Serial.println("-> POSE3"); }
    if (cmd == '5') { goToPose(POSE4); Serial.println("-> POSE4"); }
  }
 
  // 2. Каждые SMOOTH_MS мс — двигаем все суставы на один микро-шаг
  unsigned long now = millis();
  if (now - lastStepTime >= SMOOTH_MS) {
    lastStepTime = now;
 
    bool moving = false;
    moving |= updateJoint(shoulder);
    moving |= updateJoint(elbow);
    moving |= updateJoint(wristTlt);
    moving |= updateJoint(wristRot);
    moving |= updateJoint(gripper);

    // Печатаем позиции только пока движемся
    if (moving) {
      Serial.print("S:"); Serial.print(shoulder.current);
      Serial.print(" E:"); Serial.print(elbow.current);
      Serial.print(" WT:"); Serial.print(wristTlt.current);
      Serial.print(" WR:"); Serial.print(wristRot.current);
      Serial.print(" G:"); Serial.println(gripper.current);
    }
  }
}
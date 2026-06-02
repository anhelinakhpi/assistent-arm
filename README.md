# Assistant Robot Arm

## Description

This project is a robotic arm built with Arduino and controlled via Serial Monitor.
It uses a PCA9685 PWM driver to control multiple servo motors.

## Features

* Base rotation (stepper motor)
* Shoulder, elbow, and wrist control
* Gripper control
* Keyboard-based control via Serial Monitor

## Controls

| Key | Action            |
| --- | ----------------- |
| r   | base left         |
| t   | base right        |
| y   | shoulder forward  |
| u   | shoulder backward |
| f   | elbow forward     |
| g   | elbow backward    |
| h   | wrist up          |
| j   | wrist down        |
| v   | wrist rotate CW   |
| b   | wrist rotate CCW  |
| n   | open gripper      |
| m   | close gripper     |

## Wiring

PCA9685 → Arduino:

* SDA → A4
* SCL → A5
* VCC → 5V
* GND → GND

Servos require external power!

## How to Run

1. Open project in PlatformIO
2. Upload code to Arduino
3. Open Serial Monitor
4. Send commands using keyboard

## Project Preview

...

## Future Improvements

* OpenCV 
* Speaking
* AI-based control

## Author

Angelina.
Inspired by a YouTube channel Eben Kouao

#include <Arduino.h>
#include <ESP32Servo.h>

#define motor1pin1 21
#define motor1pin2 22
#define motor2pin1 23
#define motor2pin2 19
#define enableA 5
#define enableB 18
#define TRIG 32
#define ECHO 33

const int freq = 1000;
const int pwmChannelA = 0;
const int pwmChannelB = 1;
const int resolution = 8;

Servo myServo;
int servoPin = 25;
float distance;
long duration;
int targetDistance = 10;
int servoAngle = 90;
int scanDirection = 1;
bool targetLocked = false;

float getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH, 20000);
  if (duration == 0) return 100;

  return duration * 0.034 / 2;
}

void setMotor(int leftSpeed, int rightSpeed) {

  if (leftSpeed >= 0) {
    digitalWrite(motor1pin1, HIGH);
    digitalWrite(motor1pin2, LOW);
  } else {
    digitalWrite(motor1pin1, LOW);
    digitalWrite(motor1pin2, HIGH);
    leftSpeed = -leftSpeed;
  }

  if (rightSpeed >= 0) {
    digitalWrite(motor2pin1, HIGH);
    digitalWrite(motor2pin2, LOW);
  } else {
    digitalWrite(motor2pin1, LOW);
    digitalWrite(motor2pin2, HIGH);
    rightSpeed = -rightSpeed;
  }

  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  ledcWrite(pwmChannelA, leftSpeed);
  ledcWrite(pwmChannelB, rightSpeed);
}

void setup() {
  Serial.begin(460800);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);

  ledcSetup(pwmChannelA, freq, resolution);
  ledcAttachPin(enableA, pwmChannelA);

  ledcSetup(pwmChannelB, freq, resolution);
  ledcAttachPin(enableB, pwmChannelB);

  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);
  myServo.write(servoAngle);

  Serial.println("=== OBJECT FOLLOWING ROBOT STARTED ===");
}

void loop() {

  distance = getDistance();

  if (!targetLocked && distance <= 25 && distance > 2) {
    targetLocked = true;
  } 
  else if (targetLocked && distance > 30) {
    targetLocked = false;
  }

  if (!targetLocked) {
    servoAngle += scanDirection * 3;

    if (servoAngle >= 130 || servoAngle <= 60) {
      scanDirection *= -1;
    }
  } 
  else {
    if (servoAngle > 95) servoAngle -= 1;
    if (servoAngle < 85) servoAngle += 1;
  }

  myServo.write(servoAngle);

  // -------- CONTROL SYSTEM --------
  float distError = distance - targetDistance;
  float angleError = servoAngle - 90;

  float Kd = 8;    // smoother speed
  float Ka = 1.5;  // turning sensitivity

  int baseSpeed = Kd * distError;
  int turn = Ka * angleError;

  // FIXED TURN DIRECTION
  int leftSpeed = baseSpeed + turn;
  int rightSpeed = baseSpeed - turn;

  leftSpeed = constrain(leftSpeed, -200, 200);
  rightSpeed = constrain(rightSpeed, -200, 200);

  // -------- SEARCH ROTATION --------
  if (!targetLocked) {
    leftSpeed = 80;
    rightSpeed = -80;
  }

  setMotor(leftSpeed, rightSpeed);
  Serial.print("Mode: ");
  Serial.print(targetLocked ? "LOCK" : "SEARCH");

  Serial.print(" | Dist: ");
  Serial.print(distance);

  Serial.print(" | Servo: ");
  Serial.print(servoAngle);

  Serial.print(" | L:");
  Serial.print(leftSpeed);

  Serial.print(" R:");
  Serial.print(rightSpeed);

  Serial.print(" | ErrD:");
  Serial.print(distError);

  Serial.print(" ErrA:");
  Serial.println(angleError);

  delay(50);
}
#include <AFMotor.h>
#include <NewPing.h>
#include <Servo.h>

#define TRIG_PIN A0
#define ECHO_PIN A1
#define MAX_DISTANCE 200

#define button A2
#define SERVO_PIN 10

#define MAX_SPEED 80
#define TURN_SPEED 110

#define CENTER_POS 115
#define RIGHT_POS 50
#define LEFT_POS 170

char value;

boolean goesForward = false;

int distance = 100;
int speedSet = 0;
int Left = 0, Right = 0;

// Mode flags
bool isObstacleMode = false;
bool isBluetoothMode = false;

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

Servo servo;

AF_DCMotor M1(1, MOTOR12_1KHZ);
AF_DCMotor M2(2, MOTOR12_1KHZ);
AF_DCMotor M3(3, MOTOR34_1KHZ);
AF_DCMotor M4(4, MOTOR34_1KHZ);

void setup() {

  Serial.begin(9600);

  pinMode(button, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(CENTER_POS);

  delay(2000);

  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);

  Serial.println("Robot Started");
  Serial.println("Press Button To Change Mode");
}

void loop() {

  checkButton();

  if (isObstacleMode) {

    Obstacle();

  } else if (isBluetoothMode) {

    Bluetoothcontrol();

  } else {

    Stop();
  }
}

void checkButton() {

  if (digitalRead(button) == LOW) {

    while (digitalRead(button) == LOW)
      delay(10);

    delay(100);

    // NONE -> OBSTACLE -> BLUETOOTH -> NONE

    if (!isObstacleMode && !isBluetoothMode) {

      isObstacleMode = true;
      isBluetoothMode = false;

      Serial.println("Obstacle Mode");

    } else if (isObstacleMode) {

      isObstacleMode = false;
      isBluetoothMode = true;

      Serial.println("Bluetooth Mode");

    } else {

      isObstacleMode = false;
      isBluetoothMode = false;

      Serial.println("No Mode");
    }

    Stop();
  }
}

// ================= OBSTACLE MODE =================

void Obstacle() {

  int distanceR = 0;
  int distanceL = 0;

  delay(40);

  if (distance <= 15) {

    Stop();
    delay(100);

    backward();
    delay(300);

    Stop();
    delay(200);

    distanceR = lookRight();
    delay(200);

    distanceL = lookLeft();
    delay(200);

    if (distanceR >= distanceL) {

      right();
      delay(500);

    } else {

      left();
      delay(500);
    }

    Stop();

  } else {

    forward();
  }

  distance = readPing();
}

// ================= BLUETOOTH MODE =================

void Bluetoothcontrol() {

  if (Serial.available() > 0) {

    value = Serial.read();

    Serial.print("BT Command: ");
    Serial.println(value);

    if (value == 'U') {

      forward();

    } else if (value == 'D') {

      backward();

    } else if (value == 'L') {

      left();

    } else if (value == 'R') {

      right();

    } else if (value == 'S') {

      Stop();
    }
  }
}

// ================= SENSOR FUNCTIONS =================

int lookRight() {

  servo.write(RIGHT_POS);
  delay(500);

  int distance = readPing();

  delay(100);

  servo.write(CENTER_POS);

  return distance;
}

int lookLeft() {

  servo.write(LEFT_POS);
  delay(500);

  int distance = readPing();

  delay(100);

  servo.write(CENTER_POS);

  return distance;
}

int readPing() {

  delay(70);

  int cm = sonar.ping_cm();

  if (cm == 0) {

    cm = 250;
  }

  return cm;
}

// ================= MOTOR FUNCTIONS =================

void Stop() {

  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);
}

void forward() {

  if (!goesForward) {

    goesForward = true;

    M1.run(FORWARD);
    M2.run(FORWARD);
    M3.run(FORWARD);
    M4.run(FORWARD);

    for (speedSet = 0; speedSet < MAX_SPEED; speedSet += 2) {

      M1.setSpeed(speedSet);
      M2.setSpeed(speedSet);
      M3.setSpeed(speedSet);
      M4.setSpeed(speedSet);

      delay(5);
    }
  }
}

void backward() {

  goesForward = false;

  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);

  for (speedSet = 0; speedSet < MAX_SPEED; speedSet += 2) {

    M1.setSpeed(speedSet);
    M2.setSpeed(speedSet);
    M3.setSpeed(speedSet);
    M4.setSpeed(speedSet);

      delay(5);
    }
}

void right() {

  M1.setSpeed(TURN_SPEED);
  M2.setSpeed(TURN_SPEED);
  M3.setSpeed(TURN_SPEED);
  M4.setSpeed(TURN_SPEED);

  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void left() {

  M1.setSpeed(TURN_SPEED);
  M2.setSpeed(TURN_SPEED);
  M3.setSpeed(TURN_SPEED);
  M4.setSpeed(TURN_SPEED);

  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}
// Arduino Standard PWM Pins Configuration
// Pin Definitions for 3 HC-SR04 Sensors on Arduino
const int trigL = 2, echoL = 3;
const int trigC = 4, echoC = 5;
const int trigR = 6, echoR = 7;

// L298N Motor Driver Pins (Standard PWM pins)
const int enA = 9, in1 = 8, in2 = 10; 
const int enB = 11, in3 = 12, in4 = 13;

int threshold = 20; // Distance in cm

void setup() {
  Serial.begin(9600); // Standard Arduino baud rate
  pinMode(trigL, OUTPUT); pinMode(echoL, INPUT);
  pinMode(trigC, OUTPUT); pinMode(echoC, INPUT);
  pinMode(trigR, OUTPUT); pinMode(echoR, INPUT);
  
  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
}

long getDistance(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 25000); // 25ms timeout
  if (duration == 0) return 400; // No obstacle detected
  return duration * 0.034 / 2;
}

void moveForward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); analogWrite(enA, 200);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW); analogWrite(enB, 200);
}

void turnLeft() {
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH); analogWrite(enA, 180);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);  analogWrite(enB, 180);
}

void turnRight() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);  analogWrite(enA, 180);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH); analogWrite(enB, 180);
}

void stopRobot() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}

void loop() {
  int distL = getDistance(trigL, echoL);
  int distC = getDistance(trigC, echoC);
  int distR = getDistance(trigR, echoR);

  if (distC > threshold) {
    moveForward();
  } else {
    stopRobot();
    delay(200);
    if (distL > distR) {
      turnLeft();
    } else {
      turnRight();
    }
    delay(400); // Turn for a moment
  }
}

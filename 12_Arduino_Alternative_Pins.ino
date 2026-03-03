// Arduino Configuration (Alternative Pin Layout)
// Ultrasonic sensor pins
const int trigFront = 12;
const int echoFront = 4;
const int trigLeft = A1;
const int echoLeft = A0;
const int trigRight = 3;
const int echoRight = 2;

// Motor pins for L298N
const int motorLeftForward = 6; //in1 
const int motorLeftBackward = 8; //in2
const int motorRightForward = 11; //in3
const int motorRightBackward = 7; //in4

const int enA = 9;
const int enB = 5;

int motorSpeed = 120; 

int distanceFront, distanceLeft, distanceRight;

void setup() {
  Serial.begin(9600);

  // Sensor pin modes
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  // Motor pin modes
  pinMode(motorLeftForward, OUTPUT);
  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT);
  pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
}

int getDistance(int trigPin, int echoPin) {
  long duration;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 25000); 
  if (duration == 0) return 200; 
  return duration * 0.034 / 2;
}

void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

void moveForward() {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void moveBackward() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void turnLeft() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, motorSpeed); 
  analogWrite(enB, motorSpeed);
  delay(250); 
  stopMotors();
}

void turnRight() {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
  delay(250);
  stopMotors();
}

void loop() {
  distanceFront = getDistance(trigFront, echoFront);
  delay(10); 
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(10);
  distanceRight = getDistance(trigRight, echoRight);

  Serial.print("F: "); Serial.print(distanceFront);
  Serial.print("L: "); Serial.print(distanceLeft);
  Serial.print("R: "); Serial.println(distanceRight);

  if (distanceFront < 20) {
    stopMotors();
    delay(200);

    moveBackward();
    delay(400);
    stopMotors();
    delay(200);

    if (distanceLeft > distanceRight && distanceLeft > 10) {
      turnLeft();
    } else if (distanceRight > distanceLeft && distanceRight > 10) {
      turnRight();
    } else {
      moveBackward();
    }
  } else {
    moveForward();
  }
}

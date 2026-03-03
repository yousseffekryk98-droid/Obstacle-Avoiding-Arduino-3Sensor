// Full Obstacle Avoidance System - Pins: Triggers (7,5,9) Echoes (8,6,10)
// Ultrasonic sensor pins
const int trigFront = 7;
const int echoFront = 8;
const int trigLeft = 5;
const int echoLeft = 6;
const int trigRight = 9;
const int echoRight = 10;

// Motor pins for L298N
const int motorLeftForward = 12;  
const int motorLeftBackward = 4;
const int motorRightForward = 2;
const int motorRightBackward = 13;

const int enA = 3;
const int enB = 11;

int distanceFront, distanceLeft, distanceRight;

void setup() {
  Serial.begin(9600);

  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  pinMode(motorLeftForward, OUTPUT);
  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT);
  pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  
  stopMotors();
  delay(2000); 
}

int getDistance(int trigPin, int echoPin) {
  long duration;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 18000); 

  int dist = duration * 0.034 / 2;

  if (duration == 0 || dist > 300) {
    return 300; 
  }
  return dist;
}

void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

void moveForward(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

void moveBackward(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

void turnLeft(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  
  analogWrite(enA, speed); 
  analogWrite(enB, speed);
  
  delay(400);
  stopMotors();
}

void turnRight(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  
  delay(400);
  stopMotors();
}

void loop() {
  distanceFront = getDistance(trigFront, echoFront);
  delay(5); 
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(5);
  distanceRight = getDistance(trigRight, echoRight);

  Serial.print("F: "); Serial.print(distanceFront);

  if (distanceFront < 15) {
    Serial.println(" -> Obstacle!");
    stopMotors();
    delay(200);

    moveBackward(180); 
    
    delay(500); 
    stopMotors();
    delay(200);

    if (distanceLeft > distanceRight) {
      turnLeft(255); 
    } else {
      turnRight(255);
    }
  } else {
    Serial.println(" -> Moving Forward.");
    moveForward(180); 
  }
}

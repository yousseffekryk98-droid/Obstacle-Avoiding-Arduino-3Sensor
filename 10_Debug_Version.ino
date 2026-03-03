// Simple Debug Version - Print all sensor readings
// --- Ultrasonic sensor pins ---
const int trigFront = 7;
const int echoFront = 8;
const int trigLeft = A1;
const int echoLeft = A0;
const int trigRight = 9;
const int echoRight = 10;

// --- Motor pins for L298N ---
const int motorLeftForward = 12;  
const int motorLeftBackward = 4;
const int motorRightForward = 2;
const int motorRightBackward = 13;
const int enA = 3;
const int enB = 11;

int distanceFront, distanceLeft, distanceRight;

void setup() {
  Serial.begin(9600);
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT); pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);
  
  pinMode(motorLeftForward, OUTPUT); pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT); pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  
  stopMotors();
  delay(2000); 
}

int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Measures the bounce back time
  long duration = pulseIn(echoPin, HIGH, 30000); 
  
  // Calculate raw distance in cm
  int dist = duration * 0.034 / 2;
  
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

void turnLeftPivot(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, 0);
  analogWrite(enB, speed);
  delay(600); 
}

void turnRightPivot(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, speed);
  analogWrite(enB, 0);
  delay(600);
}

void loop() {
  distanceFront = getDistance(trigFront, echoFront);
  delay(50); // Small delay to prevent sensor interference
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(50);
  distanceRight = getDistance(trigRight, echoRight);

  // DEBUG: See what the robot sees in the Serial Monitor
  Serial.print("L: "); Serial.print(distanceLeft);
  Serial.print(" F: "); Serial.print(distanceFront);
  Serial.print(" R: "); Serial.println(distanceRight);

  // OBSTACLE DETECTED
  if (distanceFront < 20 && distanceFront > 0) { 
    stopMotors();
    delay(200); 

    // Decision Logic
    if (distanceLeft > distanceRight) {
      turnLeftPivot(200);
    } 
    else {
      turnRightPivot(200);
    }
  } 
  // CLEAR PATH
  else {
    moveForward(170); 
  }
}

// Improved Obstacle Avoidance - Enhanced Structure
// --- Ultrasonic sensor pins ---
const int trigFront = 7;
const int echoFront = 8;
const int trigLeft = 5;
const int echoLeft = 6;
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
  Serial.println("System Starting... Reading 3 Sensors");
  delay(2000); 
}

// --- Function to calculate distance ---
int getDistance(int trigPin, int echoPin) {
  long duration;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 25000); // Increased timeout for stability

  int dist = duration * 0.034 / 2;

  if (duration == 0 || dist > 400) {
    return 400; 
  }
  return dist;
}

// --- Motor Control Functions ---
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
  delay(500);
  stopMotors();
}

void turnRight(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(500);
  stopMotors();
}

// --- MAIN LOOP ---
void loop() {
  // 1. READ ALL 3 SENSORS
  distanceFront = getDistance(trigFront, echoFront);
  delay(10); 
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(10);
  distanceRight = getDistance(trigRight, echoRight);

  // 2. PRINT DISTANCES TO SERIAL MONITOR
  Serial.print("F: "); Serial.print(distanceFront);
  Serial.print("cm | L: "); Serial.print(distanceLeft);
  Serial.print("cm | R: "); Serial.print(distanceRight);
  Serial.println("cm");

  // 3. DECISION LOGIC
  if (distanceFront < 15) { 
    Serial.println("  -> Obstacle! Choosing path...");
    stopMotors();
    delay(200);

    moveBackward(180); 
    delay(400); 
    stopMotors();
    delay(200);

    if (distanceLeft > distanceRight) {
      Serial.println("  -> Turning LEFT");
      turnLeft(250); 
    } else {
      Serial.println("  -> Turning RIGHT");
      turnRight(250);
    }
  } 
  else {
    moveForward(180); 
  }
}

// Obstacle Avoiding Robot - Triple Sensor System
// Main autonomous obstacle avoidance code
// Author: Youssef Mohamed Fekry
// 
// Three Fixed Ultrasonic Sensors (Left, Center, Right)
// L298N Motor Driver for 2WD/4WD Robot
//
// SENSOR CONFIGURATION:
// - Center Sensor: Front detection (primary trigger)
// - Left & Right: Side path analysis for decision making

// ============== PIN DEFINITIONS ==============
// Ultrasonic Sensor Pins
const int trigFront = 7;      // Center sensor trigger
const int echoFront = 8;      // Center sensor echo
const int trigLeft = A1;      // Left sensor trigger
const int echoLeft = A0;      // Left sensor echo
const int trigRight = 9;      // Right sensor trigger
const int echoRight = 10;     // Right sensor echo

// Motor Control Pins (L298N)
const int motorLeftForward = 12;    // Left motor forward
const int motorLeftBackward = 4;    // Left motor backward
const int motorRightForward = 2;    // Right motor forward
const int motorRightBackward = 13;  // Right motor backward
const int enA = 3;                  // Left motor speed (PWM)
const int enB = 11;                 // Right motor speed (PWM)

// ============== PARAMETERS ==============
const int OBSTACLE_THRESHOLD = 20;  // cm - triggers turn decision
const int SIDE_PROTECTION = 10;     // cm - avoid scraping walls
const int FORWARD_SPEED = 170;      // 0-255 PWM
const int TURN_SPEED = 200;         // 0-255 PWM
const int TURN_DURATION = 600;      // milliseconds
const int MAX_DISTANCE = 400;       // cm - sensor max range

// ============== SENSOR READING VARIABLES ==============
int distanceFront, distanceLeft, distanceRight;

// ============== SETUP ==============
void setup() {
  Serial.begin(9600);
  
  // Configure sensor pins
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT);  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);
  
  // Configure motor pins
  pinMode(motorLeftForward, OUTPUT);  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT); pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  
  stopMotors();
  Serial.println(F("=== Obstacle Avoiding Robot Initialized ==="));
  Serial.println(F("Waiting 2 seconds before startup..."));
  delay(2000);
  Serial.println(F("Starting autonomous navigation"));
}

// ============== SENSOR FUNCTIONS ==============
/**
 * Measure distance using HC-SR04 ultrasonic sensor
 * @param trigPin - Trigger pin number
 * @param echoPin - Echo pin number
 * @return Distance in centimeters
 */
int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Measure echo pulse duration
  long duration = pulseIn(echoPin, HIGH, 25000);
  
  // Calculate distance: time * speed_of_sound / 2
  // Speed of sound = 0.034 cm/µs
  int distance = duration * 0.034 / 2;
  
  // Filter out invalid readings
  if (duration == 0 || distance > MAX_DISTANCE) {
    return MAX_DISTANCE;
  }
  return distance;
}

// ============== MOTOR CONTROL FUNCTIONS ==============
/**
 * Stop all motors
 */
void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

/**
 * Move forward at specified speed
 * @param speed - PWM value (0-255)
 */
void moveForward(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

/**
 * Move backward at specified speed
 * @param speed - PWM value (0-255)
 */
void moveBackward(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

/**
 * Pivot turn left (right wheels only)
 * @param speed - PWM value (0-255)
 * @param duration - Turn time in milliseconds
 */
void turnLeftPivot(int speed, int duration) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, speed);
  delay(duration);
  stopMotors();
}

/**
 * Pivot turn right (left wheels only)
 * @param speed - PWM value (0-255)
 * @param duration - Turn time in milliseconds
 */
void turnRightPivot(int speed, int duration) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, speed);
  analogWrite(enB, 0);
  delay(duration);
  stopMotors();
}

// ============== DECISION LOGIC ==============
/**
 * Determine best direction after obstacle detected
 * Compares left and right distances
 * @return true if turn left, false if turn right
 */
boolean shouldTurnLeft() {
  return (distanceLeft >= distanceRight);
}

/**
 * Main navigation logic
 * Implements three-level decision system
 */
void navigateObstacles() {
  // PRIORITY 1: Side Protection
  if (distanceLeft < SIDE_PROTECTION || distanceRight < SIDE_PROTECTION) {
    Serial.println(F("ALERT: Wall too close! Backing up..."));
    stopMotors();
    moveBackward(150);
    delay(400);
    stopMotors();
    delay(200);
    return;
  }
  
  // PRIORITY 2: Obstacle Detection
  if (distanceFront < OBSTACLE_THRESHOLD) {
    Serial.print(F("OBSTACLE at "));
    Serial.print(distanceFront);
    Serial.println(F("cm - Evaluating path..."));
    stopMotors();
    delay(200);
    
    // Choose direction based on side sensors
    if (shouldTurnLeft()) {
      Serial.print(F("Turning LEFT (space: "));
      Serial.print(distanceLeft);
      Serial.println(F("cm)"));
      turnLeftPivot(TURN_SPEED, TURN_DURATION);
    } else {
      Serial.print(F("Turning RIGHT (space: "));
      Serial.print(distanceRight);
      Serial.println(F("cm)"));
      turnRightPivot(TURN_SPEED, TURN_DURATION);
    }
    return;
  }
  
  // PRIORITY 3: Clear Path
  moveForward(FORWARD_SPEED);
}

// ============== DEBUG FUNCTION ==============
/**
 * Print sensor readings to Serial Monitor
 */
void printSensorData() {
  Serial.print(F("L:"));
  Serial.print(distanceLeft);
  Serial.print(F("cm | F:"));
  Serial.print(distanceFront);
  Serial.print(F("cm | R:"));
  Serial.print(distanceRight);
  Serial.println(F("cm"));
}

// ============== MAIN LOOP ==============
void loop() {
  // Read sensors with small delays to prevent crosstalk
  distanceFront = getDistance(trigFront, echoFront);
  delay(10);
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(10);
  distanceRight = getDistance(trigRight, echoRight);
  
  // Print sensor data
  printSensorData();
  
  // Execute navigation logic
  navigateObstacles();
  
  // Small delay before next cycle
  delay(50);
}

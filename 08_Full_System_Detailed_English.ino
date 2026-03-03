// Obstacle Avoidance Robot - Fully Commented English Version
// --- Ultrasonic sensor pins ---
// These lines tell the Arduino which physical pins the sensors are plugged into
const int trigFront = 7;      // Pin to send the sound pulse (Front sensor)
const int echoFront = 8;      // Pin to receive the sound pulse (Front sensor)
const int trigLeft = A1;      // Pin to send pulse (Left sensor - using Analog pin A1 as digital)
const int echoLeft = A0;      // Pin to receive pulse (Left sensor - using Analog pin A0 as digital)
const int trigRight = 9;      // Pin to send pulse (Right sensor)
const int echoRight = 10;     // Pin to receive pulse (Right sensor)

// --- Motor pins for L298N ---
// These pins control the direction and speed of the wheels
const int motorLeftForward = 12;   // High makes left wheels go forward
const int motorLeftBackward = 4;   // High makes left wheels go backward
const int motorRightForward = 2;   // High makes right wheels go forward
const int motorRightBackward = 13; // High makes right wheels go backward
const int enA = 3;                 // Speed control for left motor (PWM pin)
const int enB = 11;                // Speed control for right motor (PWM pin)

// Variables to store the distance measured by each sensor (in centimeters)
int distanceFront, distanceLeft, distanceRight;

// The setup function runs once when you power on the Arduino
void setup() {
  Serial.begin(9600);              // Start communication with the computer to show messages
  
  // Define which pins are sending signals (OUTPUT) and which are receiving (INPUT)
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT); pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);
  
  // Set all motor pins as OUTPUT so they can send power to the motors
  pinMode(motorLeftForward, OUTPUT); pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT); pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  
  stopMotors();                    // Ensure the robot is still when it starts
  delay(2000);                     // Wait 2 seconds before moving
}

// Custom function to measure distance using the ultrasonic sensor
int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);      // Clear the trigger pin
  delayMicroseconds(2);            // Short pause
  digitalWrite(trigPin, HIGH);     // Send a 10-microsecond burst of sound
  delayMicroseconds(10);           
  digitalWrite(trigPin, LOW);      // Stop sending sound
  
  // Measure how long the echo pin stays HIGH (how long the sound took to bounce back)
  // 20000 is a timeout so it doesn't wait forever if there's no wall
  long duration = pulseIn(echoPin, HIGH, 20000); 
  
  // Calculate distance: Time * Speed of Sound / 2 (there and back)
  int dist = duration * 0.034 / 2;
  
  // If the sensor times out (0) or distance is impossible, assume the path is clear (400cm)
  if (duration == 0 || dist > 400) return 400; 
  return dist;                     // Return the final distance value
}

// Function to stop all motor activity
void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);             // Set speed to 0
  analogWrite(enB, 0);             // Set speed to 0
}

// Function to move both motors forward
void moveForward(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, speed);         // Apply the speed value (0-255)
  analogWrite(enB, speed);
}

// Function to turn Left by only moving the right-side wheels forward
void turnLeftPivot(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, 0);             // Left motor stays off
  analogWrite(enB, speed);         // Right motor pushes the robot left
  delay(600);                      // Turn for 0.6 seconds
}

// Function to turn Right by only moving the left-side wheels forward
void turnRightPivot(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, speed);         // Left motor pushes the robot right
  analogWrite(enB, 0);             // Right motor stays off
  delay(600);                      // Turn for 0.6 seconds
}

// The main loop runs over and over forever
void loop() {
  // Update distance variables by calling our getDistance function
  distanceFront = getDistance(trigFront, echoFront);
  delay(10);                       // Tiny delay to prevent sensor interference
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(10);
  distanceRight = getDistance(trigRight, echoRight);

  // LOGIC 1: Side Protection (If robot is about to scrape a wall)
  if (distanceLeft < 10 || distanceRight < 10) {
    stopMotors();                  // Stop immediately
    // Set pins to move backward
    digitalWrite(motorLeftForward, LOW);
    digitalWrite(motorLeftBackward, HIGH);
    digitalWrite(motorRightForward, LOW);
    digitalWrite(motorRightBackward, HIGH);
    analogWrite(enA, 150);         // Move back slowly
    analogWrite(enB, 150);
    delay(400);                    // Back up for 0.4 seconds
    stopMotors();                  // Stop again to prepare for the next move
  } 
  
  // LOGIC 2: Front Obstacle (If something is ahead within 20cm)
  else if (distanceFront < 20) {
    stopMotors();                  // Stop to "think"
    delay(200); 

    // Compare sides to find the path with more room
    if (distanceLeft >= distanceRight) {
      Serial.println("More space on Left. Turning Left...");
      turnLeftPivot(200);          // Turn left if there is more room there
    } 
    else {
      Serial.println("More space on Right. Turning Right...");
      turnRightPivot(200);         // Otherwise, turn right
    }
  } 
  
  // LOGIC 3: The path is clear
  else {
    moveForward(170);              // Drive forward at moderate speed
  }
}

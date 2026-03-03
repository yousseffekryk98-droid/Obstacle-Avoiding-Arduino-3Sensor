// Basic HC-SR04 ultrasonic sensor test

const int trigPin = 9;   // Connect TRIG to D9
const int echoPin = 10;  // Connect ECHO to D10

long duration;           // Time for echo pulse (microseconds)
float distance;          // Calculated distance (cm)

void setup() {
  Serial.begin(9600);           // Open Serial Monitor at 9600 baud
  pinMode(trigPin, OUTPUT);     // TRIG is an output
  pinMode(echoPin, INPUT);      // ECHO is an input
}

void loop() {
  // Ensure TRIG is LOW for a short time
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  // Send a 10 µs HIGH pulse on TRIG to start measurement
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the length of the HIGH pulse on ECHO
  duration = pulseIn(echoPin, HIGH, 30000); // timeout 30 ms

  if (duration == 0) {
    // No echo received within timeout
    Serial.println("No echo (check wiring / sensor may be bad)");
  } else {
    // Convert time to distance in cm (speed of sound ≈ 0.034 cm/µs)
    distance = duration * 0.034 / 2.0;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(500);  // Wait 0.5s between readings
}

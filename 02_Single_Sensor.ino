// Single HC-SR04 sensor with simple distance calculation
// Define pins
const int trigPin = 9;
const int echoPin = 10;

// Variables for math
long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT); // Sends the sound wave
  pinMode(echoPin, INPUT);  // Receives the sound wave
  Serial.begin(9600);       // Starts the serial monitor
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a 10 microsecond pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the travel time in microseconds
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance: (time * speed of sound) / 2
  // Speed of sound is ~0.034 cm/us
  distance = duration * 0.034 / 2;

  // Print to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // Wait half a second before next reading
}

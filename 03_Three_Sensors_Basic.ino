// Three Sensors - Basic version with helper function
// Define Pins for 3 Sensors
const int trig1 = 2; const int echo1 = 3;
const int trig2 = 4; const int echo2 = 5;
const int trig3 = 6; const int echo3 = 7;

void setup() {
  Serial.begin(9600);
  
  // Set all Trig pins as Output and Echo pins as Input
  pinMode(trig1, OUTPUT); pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT); pinMode(echo2, INPUT);
  pinMode(trig3, OUTPUT); pinMode(echo3, INPUT);
}

void loop() {
  // Get distances using the custom function below
  int dist1 = getDistance(trig1, echo1);
  int dist2 = getDistance(trig2, echo2);
  int dist3 = getDistance(trig3, echo3);

  // Print all values on one line for easy reading
  Serial.print("S1: "); Serial.print(dist1); Serial.print("cm | ");
  Serial.print("S2: "); Serial.print(dist2); Serial.print("cm | ");
  Serial.print("S3: "); Serial.print(dist3); Serial.println("cm");

  delay(200); // Short delay for stability
}

// Function to calculate distance for any sensor
int getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  
  long duration = pulseIn(echo, HIGH);
  int distance = duration * 0.034 / 2;
  
  // Return 0 if sensor is out of range (to avoid huge numbers)
  if (distance > 400 || distance <= 0) return 0;
  return distance;
}

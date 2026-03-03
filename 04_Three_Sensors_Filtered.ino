// Three Sensors - Clean Distance with filtering
// Define Pins for 3 Sensors
const int trig1 = 2; const int echo1 = 3;
const int trig2 = 4; const int echo2 = 5;
const int trig3 = 6; const int echo3 = 7;

void setup() {
  Serial.begin(9600);
  pinMode(trig1, OUTPUT); pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT); pinMode(echo2, INPUT);
  pinMode(trig3, OUTPUT); pinMode(echo3, INPUT);
}

void loop() {
  // Read each sensor with a small delay between them to prevent interference
  int dist1 = getCleanDistance(trig1, echo1);
  delay(30); 
  int dist2 = getCleanDistance(trig2, echo2);
  delay(30);
  int dist3 = getCleanDistance(trig3, echo3);

  // Print results
  Serial.print("L: "); Serial.print(dist1); Serial.print("cm | ");
  Serial.print("C: "); Serial.print(dist2); Serial.print("cm | ");
  Serial.print("R: "); Serial.print(dist3); Serial.println("cm");

  delay(100); 
}

int getCleanDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  // pulseIn(pin, HIGH, timeout) - 30000us is about 5 meters max
  long duration = pulseIn(echo, HIGH, 30000); 
  
  // Math: duration * speed of sound / 2
  int distance = duration * 0.034 / 2;

  // FILTER: If reading is 0 (timeout) or > 400, it's an error
  if (distance <= 0 || distance > 400) {
    return 400; // Return 400 (max) instead of 900
  }
  return distance;
}

// With Side Protection and Serial Output
// --- تعريف دبابيس (Pins) مستشعرات الموجات فوق الصوتية ---
const int trigFront = 7;      
const int echoFront = 8;      
const int trigLeft = A1;      
const int echoLeft = A0;      
const int trigRight = 9;      
const int echoRight = 10;     

// --- تعريف دبابيس التحكم في المحركات (L298N) ---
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
  
  long duration = pulseIn(echoPin, HIGH, 25000); 
  int dist = duration * 0.034 / 2;
  
  // إذا كانت القراءة صفر أو خارج النطاق نعتبرها مساحة مفتوحة
  if (duration == 0 || dist > 400) return 400; 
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
  // قراءة الحساسات
  distanceFront = getDistance(trigFront, echoFront);
  delay(20);                       
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(20);
  distanceRight = getDistance(trigRight, echoRight);

  // --- طباعة جميع القراءات على Serial Monitor ---
  Serial.print("L: "); Serial.print(distanceLeft);
  Serial.print("cm | F: "); Serial.print(distanceFront);
  Serial.print("cm | R: "); Serial.print(distanceRight);
  Serial.println("cm");

  // 1. حماية الجوانب (إذا كان الحائط قريباً جداً من اليمين أو اليسار)
  if (distanceLeft < 10 || distanceRight < 10) {
    stopMotors();                  
    Serial.println("Warning: Side Obstacle! Backing up...");
    digitalWrite(motorLeftForward, LOW);
    digitalWrite(motorLeftBackward, HIGH);
    digitalWrite(motorRightForward, LOW);
    digitalWrite(motorRightBackward, HIGH);
    analogWrite(enA, 150);
    analogWrite(enB, 150);
    delay(400);                    
    stopMotors();                  
  } 
  
  // 2. عائق أمام الروبوت
  else if (distanceFront < 20) {
    stopMotors();                  
    delay(200); 

    if (distanceLeft >= distanceRight) {
      Serial.println("Action: Turning Left");
      turnLeftPivot(200);
    } 
    else {
      Serial.println("Action: Turning Right");
      turnRightPivot(200);
    }
  } 
  
  // 3. الطريق خالٍ
  else {
    moveForward(170);              
  }
}

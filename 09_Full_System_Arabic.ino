// --- تعريف دبابيس (Pins) مستشعرات الموجات فوق الصوتية ---
const int trigFront = 7;      // دبوس إرسال النبضة للمستشعر الأمامي
const int echoFront = 8;      // دبوس استقبال النبضة للمستشعر الأمامي
const int trigLeft = A1;      // دبوس الإرسال للمستشعر الأيسر (استخدام مدخل تناظري كرقُمي)
const int echoLeft = A0;      // دبوس الاستقبال للمستشعر الأيسر
const int trigRight = 9;      // دبوس الإرسال للمستشعر الأيمن
const int echoRight = 10;     // دبوس الاستقبال للمستشعر الأيمن

// --- تعريف دبابيس التحكم في المحركات (L298N) ---
const int motorLeftForward = 12;   // تحريك العجلات اليسرى للأمام
const int motorLeftBackward = 4;   // تحريك العجلات اليسرى للخلف
const int motorRightForward = 2;   // تحريك العجلات اليمنى للأمام
const int motorRightBackward = 13; // تحريك العجلات اليمنى للخلف
const int enA = 3;                 // التحكم في سرعة المحرك الأيسر (PWM)
const int enB = 11;                // التحكم في سرعة المحرك الأيمن (PWM)

// متغيرات لتخزين المسافات التي تقرأها الحساسات (بالسنتيمتر)
int distanceFront, distanceLeft, distanceRight;

// دالة الإعداد: تعمل مرة واحدة فقط عند تشغيل الأردوينو
void setup() {
  Serial.begin(9600);              // بدء الاتصال التسلسلي لعرض البيانات على الكمبيوتر
  
  // ضبط دبابيس الحساسات (إرسال واستقبال)
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT); pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);
  
  // ضبط دبابيس المحركات كمخرجات لإرسال الكهرباء إليها
  pinMode(motorLeftForward, OUTPUT); pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT); pinMode(motorRightBackward, OUTPUT);
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  
  stopMotors();                    // التأكد من توقف المحركات عند البدء
  delay(2000);                     // انتظار لمدة ثانيتين قبل بدء الحركة
}

// دالة مخصصة لحساب المسافة باستخدام قانون سرعة الصوت
int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);      // إغلاق النبضة للتأكد من نظافة الإشارة
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);     // إرسال نبضة صوتية لمدة 10 ميكروثانية
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);      // إيقاف الإرسال
  
  // قياس زمن ارتداد النبضة (بالتوقيت المجهري)
  long duration = pulseIn(echoPin, HIGH, 20000); 
  
  // تحويل الزمن إلى مسافة: (الزمن * سرعة الصوت 0.034) تقسيم 2
  int dist = duration * 0.034 / 2;
  
  // إذا لم يرتد الصوت أو كانت المسافة بعيدة جداً، نعتبر الطريق مفتوحاً (400 سم)
  if (duration == 0 || dist > 400) return 400; 
  return dist;                     // إرجاع قيمة المسافة النهائية
}

// دالة لإيقاف جميع المحركات تماماً
void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, 0);             // ضبط السرعة على صفر
  analogWrite(enB, 0);
}

// دالة لتحريك الروبوت للأمام بسرعة معينة
void moveForward(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(enA, speed);         // إعطاء السرعة المطلوبة للمحركات
  analogWrite(enB, speed);
}

// دالة للدوران يساراً: تعتمد على تحريك الجهة اليمنى فقط للأمام
void turnLeftPivot(int speed) {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, 0);             // الجهة اليسرى ثابتة
  analogWrite(enB, speed);         // الجهة اليمنى تتحرك
  delay(600);                      // استمرار الدوران لمدة 0.6 ثانية
}

// دالة للدوران يميناً: تعتمد على تحريك الجهة اليسرى فقط للأمام
void turnRightPivot(int speed) {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW); 
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW); 
  analogWrite(enA, speed);         // الجهة اليسرى تتحرك
  analogWrite(enB, 0);             // الجهة اليمنى ثابتة
  delay(600);                      // استمرار الدوران لمدة 0.6 ثانية
}

// الدالة المتكررة: هي عقل الروبوت الذي يعمل باستمرار
void loop() {
  // قراءة المسافات من الحساسات الثلاثة وتحديث المتغيرات
  distanceFront = getDistance(trigFront, echoFront);
  delay(10);                       // تأخير بسيط لمنع تداخل الموجات
  distanceLeft = getDistance(trigLeft, echoLeft);
  delay(10);
  distanceRight = getDistance(trigRight, echoRight);

  // المنطق 1: حماية الجوانب (إذا اقترب الروبوت جداً من جدار جانبي)
  if (distanceLeft < 10 || distanceRight < 10) {
    stopMotors();                  // توقف فوراً
    // الرجوع للخلف قليلاً للابتعاد عن العائق
    digitalWrite(motorLeftForward, LOW);
    digitalWrite(motorLeftBackward, HIGH);
    digitalWrite(motorRightForward, LOW);
    digitalWrite(motorRightBackward, HIGH);
    analogWrite(enA, 150);
    analogWrite(enB, 150);
    delay(400);                    // التراجع لمدة 0.4 ثانية
    stopMotors();                  // التوقف للاستعداد للحركة التالية
  } 
  
  // المنطق 2: وجود عائق أمامي (أقل من 20 سم)
  else if (distanceFront < 20) {
    stopMotors();                  // التوقف للتفكير
    delay(200); 

    // مقارنة المسافات الجانبية لاختيار الطريق الأوسع
    if (distanceLeft >= distanceRight) {
      Serial.println("المساحة أكبر يساراً. دوران لليسار...");
      turnLeftPivot(200);          // دوران لليسار
    } 
    else {
      Serial.println("المساحة أكبر يميناً. دوران لليمن...");
      turnRightPivot(200);         // دوران لليمن
    }
  } 
  
  // المنطق 3: الطريق خالٍ تماماً
  else {
    moveForward(170);              // التحرك للأمام بسرعة متوسطة
  }
}

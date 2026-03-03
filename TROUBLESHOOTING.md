# 🔧 Troubleshooting Guide

Common issues and solutions for the Obstacle Avoiding Robot.

---

## 🚫 Robot Doesn't Move at All

### Symptom
Robot powers on, sensors work, but wheels don't turn.

### Possible Causes & Solutions

#### 1. **Low Battery Voltage**
```
Check: Use multimeter to measure battery voltage
Required: 7.4V - 12V minimum
Solution: Recharge or replace battery pack
```

#### 2. **Motors Not Connected Properly**
```
Check: Verify motor wires to L298N output pins
     Make sure wires are crimped/soldered securely
Solution: Reconnect motors, test each separately with battery
```

#### 3. **Motor Control Pins Not Configured**
```
Check: Serial Monitor - any error messages?
Solution: Verify these pins in code are correct:
  - motorLeftForward = 12
  - motorLeftBackward = 4
  - motorRightForward = 2
  - motorRightBackward = 13
  - enA = 3
  - enB = 11
```

#### 4. **L298N Not Powered**
```
Check: Does L298N have power LED?
        Verify +12V and GND connected
Solution: Connect power supply directly to L298N
          Bypass Arduino first to test L298N
```

#### 5. **Motor Direction Reversed**
```
Check: Does robot move but in circles?
Solution: Swap motor wires on one side
          OR adjust code to reverse motor logic
```

---

## 📡 Sensors Reading Maximum Distance (400cm)

### Symptom
Serial Monitor shows all distances as 400cm (out of range).

### Possible Causes & Solutions

#### 1. **Sensor Not Getting 5V Power**
```
Diagnosis:
  - Multimeter on VCC pin should show ~5V
  - Check if Arduino USB cable is properly connected

Solution:
  - Verify power supply to breadboard
  - Try different USB cable
  - Use external 5V power if Arduino self-power insufficient
```

#### 2. **Loose or Incorrect Wiring**
```
Check the following connections:

CENTER SENSOR:
  Trig → Pin 7 (not 6 or 8)
  Echo → Pin 8 (not 7 or 9)
  VCC → Arduino 5V
  GND → Arduino GND

LEFT SENSOR:
  Trig → Pin A1 (analog pin, used as digital)
  Echo → Pin A0
  
RIGHT SENSOR:
  Trig → Pin 9
  Echo → Pin 10

Solution: Carefully re-check each connection
```

#### 3. **Sensor Defective**
```
Test each sensor individually:
  
1. Upload: 01_Basic_HC-SR04_Test.ino
2. Change trigPin and echoPin to test one sensor
3. If readings are still 400cm for all sensors:
   - Sensor might be defective
   - Try replacement sensor
```

#### 4. **Poor Ground Connection**
```
Very Common Issue!

Check:
  - All GND pins connected to same ground rail
  - Double-check every GND wire
  
Solution:
  - Use thicker wires for GND
  - Add extra jumper wires from sensors to breadboard GND
  - Test with continuity meter between all GND points
```

#### 5. **Wrong Arduino Board Selected**
```
Check: 
  Tools → Board → Should match your board
  (Arduino Uno, Mega, Nano, etc.)
  
Solution:
  - Select correct board
  - Re-upload code
```

---

## 🔊 Sensor Readings are Inconsistent/Noisy

### Symptom
Serial Monitor shows jumping values, occasionally correct, mostly wrong.

### Possible Causes & Solutions

#### 1. **Electromagnetic Interference (EMI)**
```
Common Sources:
  - WiFi interference
  - USB cables near sensors
  - PC monitor nearby
  - Motor noise

Solution:
  - Keep sensor wires SHORT and TWISTED
  - Add ferrite cores to sensor wires
  - Shield wires with aluminum foil connected to GND
  - Move away from computers/routers
```

#### 2. **Insufficient Delay Between Sensors**
```
Current Code: delay(10) between sensors
Issue: May be too short causing crosstalk

Solution:
  - Increase to delay(30) or delay(50)
  - Test which delay works best
  - Or read sensors sequentially, not in loop
```

#### 3. **Power Supply Noise**
```
Check: Battery voltage stays stable under load
Solution:
  - Use capacitor on sensor power (0.1µF ceramic)
  - Add 10µF capacitor on motor power
  - Use separate power supply for motors vs sensors
```

#### 4. **Ultrasonic Wave Reflection Issues**
```
Physics: Ultrasonic sensors have ~15° cone angle
         Some angles won't detect properly
         
Solution:
  - Angle sensors slightly forward
  - Avoid pointing directly at parallel walls
  - Mount on dampening material (foam, felt)
  - Keep distance between sensors >15cm
```

---

## 🔄 Robot Moves in Circles

### Symptom
Robot spins in one direction or moves diagonally.

### Possible Causes & Solutions

#### 1. **Motors Have Different Speeds**
```
Check: Observe wheel speed difference

Causes:
  - Different motor models
  - One motor has internal damage
  - Battery voltage drops on one side
  
Solutions:
  - Adjust PWM values separately for each motor
  - Use analogWrite(enA, 170) and analogWrite(enB, 180)
  - Or balance motor power in the code
  
Code Fix:
  // Adjust speeds individually
  analogWrite(enA, 170);  // Left motor
  analogWrite(enB, 180);  // Right motor (slightly higher)
```

#### 2. **Wheels Not Aligned**
```
Check: Roll robot freely, does it veer?
Solution:
  - Adjust wheel bearings
  - Check wheel is not bent
  - Ensure axle is straight
```

#### 3. **Motor Direction Logic Reversed**
```
Check: Does robot turn in opposite direction than intended?
Solution:
  Swap forward/backward wires for one motor:
  
  Instead of:
    digitalWrite(motorLeftForward, HIGH);
    digitalWrite(motorLeftBackward, LOW);
    
  Use:
    digitalWrite(motorLeftForward, LOW);
    digitalWrite(motorLeftBackward, HIGH);
```

#### 4. **Friction Is High on One Side**
```
Check: Do wheels spin freely when lifted?
Solution:
  - Clean wheels
  - Lubricate axles
  - Check bearings aren't too tight
  - Check for debris in wheel area
```

---

## ⚡ Arduino USB Connection Issues

### Symptom
Arduino IDE can't upload code, "Port Not Found" error.

### Possible Causes & Solutions

#### 1. **Arduino Not Recognized by Computer**
```
Solution:
  1. Try different USB cable
  2. Try different USB port on computer
  3. Restart Arduino IDE
  4. Restart computer
  5. Install CH340 drivers if using Nano/Uno clone
```

#### 2. **Wrong COM Port Selected**
```
Check: Tools → Port

Solution:
  1. Unplug Arduino
  2. Open Tools → Port (note available ports)
  3. Plug Arduino in
  4. Check Tools → Port again (should see new port)
  5. Select that port
```

#### 3. **Arduino Bootloader Corrupted**
```
Last Resort Solution:
  1. Download Arduino IDE
  2. Use Tools → Burn Bootloader
  3. Requires ICSP programmer (advanced)
```

---

## 🎛️ Serial Monitor Shows Garbage Text

### Symptom
Serial Monitor displays "▬▬▬▬" or random characters instead of data.

### Possible Causes & Solutions

#### 1. **Wrong Baud Rate**
```
Check: Bottom right of Serial Monitor window

Solution:
  - Ensure baud rate matches code: Serial.begin(9600);
  - Change Serial Monitor to 9600 baud
  - Click Tools → Serial Monitor → Set to 9600
```

#### 2. **Arduino Disconnected During Communication**
```
Solution:
  - Reconnect USB cable
  - Restart Arduino IDE
  - Re-upload sketch
```

---

## 🚗 Robot Doesn't Turn When It Should

### Symptom
Sensor detects obstacle but robot doesn't turn, keeps moving forward.

### Possible Causes & Solutions

#### 1. **Sensor Readings Never Below Threshold**
```
Debug:
  1. Open Serial Monitor
  2. Bring hand close to center sensor
  3. Watch if distance drops below 20cm
  
If not below 20cm:
  - Sensor might be faulty
  - Threshold too low (20cm might be too small)
  - Sensor not positioned forward enough

Solution:
  - Increase threshold: const int OBSTACLE_THRESHOLD = 25;
  - Turn sensor slightly forward
  - Test sensor independently
```

#### 2. **Turn Functions Not Executing**
```
Debug:
  - Add this to code after stopMotors():
    Serial.println("TURNING LEFT!");
    
  - Run and check if message prints
  
If message doesn't print:
  - Issue is in decision logic
  - Check if distanceFront condition is met
```

#### 3. **Turn Time Too Short**
```
Check: const int TURN_DURATION = 600;

If robot doesn't turn enough:
  Solution: Increase to 800 or 1000 milliseconds
  
If robot turns too much:
  Solution: Decrease to 400 or 300 milliseconds
```

---

## 🔥 Arduino Gets Hot

### Symptom
Arduino board gets uncomfortably warm.

### Possible Causes & Solutions

#### 1. **Short Circuit**
```
Danger! Potential problem.

Solution:
  1. POWER OFF IMMEDIATELY
  2. Check all wiring for shorts
  3. Use multimeter to check for shorts
  4. Don't power back on until fixed
```

#### 2. **Voltage Regulator Overload**
```
Cause: Too much current drawn from Arduino 5V pin

Solution:
  - Power sensors from external 5V supply instead
  - Power motors directly from battery
  - Only power Arduino logic from Arduino 5V
```

---

## 🎯 Robot Works but Behavior is Strange

### Symptom
Robot does unexpected movements or logic seems off.

### Solution: Reset and Test

```cpp
// 1. First, test sensors independently
Upload: 01_Basic_HC-SR04_Test.ino

// 2. If sensors work, test motors
Upload: Simple forward movement:
void loop() {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorRightForward, HIGH);
  analogWrite(enA, 200);
  analogWrite(enB, 200);
}

// 3. If motors work, reload main code
Upload: MAIN_Obstacle_Avoidance_Robot.ino
```

### Check Calibration Values
```cpp
// Adjust these based on your robot's behavior:
const int OBSTACLE_THRESHOLD = 20;  // 15-30cm recommended
const int SIDE_PROTECTION = 10;     // 5-15cm recommended
const int FORWARD_SPEED = 170;      // 0-255 range
const int TURN_SPEED = 200;         // Usually higher than forward
const int TURN_DURATION = 600;      // 400-800ms
```

---

## 📱 Serial Monitor Tips

### View Real-Time Sensor Data
```
1. Upload code
2. Tools → Serial Monitor
3. Set baud to 9600
4. Watch distance readings
5. Use to debug behavior
```

### Save Serial Data to File
```
1. Click Serial Monitor settings (≡)
2. Check "Timestamp"
3. Select and copy all text
4. Paste into text file
```

---

## 🆘 Still Stuck?

**Before asking for help, gather this information:**

```
1. What error message appears in Arduino IDE?
2. What happens in Serial Monitor?
3. Have you tested sensors individually?
4. Have you tested motors individually?
5. What code are you using? (filename)
6. What Arduino board model?
7. What robot chassis?
8. Provide photos of wiring if possible
```

### Get Help

- Check [GitHub Issues](../../issues) for similar problems
- Post detailed question on [Arduino Forum](https://forum.arduino.cc/)
- DM: [@yousseffekryk98-droid](https://github.com/yousseffekryk98-droid)
- Email: yoursefekryy@gmail.com

---

**Remember:** Most issues are wiring-related. Triple-check connections! ✅

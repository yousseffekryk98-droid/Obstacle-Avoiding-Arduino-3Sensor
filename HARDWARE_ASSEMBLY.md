# 🔩 Hardware Assembly Guide

Complete step-by-step instructions for assembling the Obstacle Avoiding Robot.

---

## 📦 Components Checklist

Before starting, verify you have:

### Electronics
- [ ] Arduino Uno (or compatible)
- [ ] 3x HC-SR04 Ultrasonic Sensors
- [ ] 1x L298N Motor Driver Module
- [ ] 2x DC Motors (3-6V, from robot kit)
- [ ] 1x Robot Chassis (2WD or 4WD)
- [ ] 1x Battery Pack (7.4V or 12V)
- [ ] 1x USB Cable (USB-A to USB-B)
- [ ] Breadboard (400 points)
- [ ] Jumper Wires (40-50 pieces)
- [ ] Power Switch (optional)
- [ ] Diode (optional, for reverse polarity protection)

### Tools
- [ ] Soldering iron and solder
- [ ] Wire strippers
- [ ] Hot glue gun and glue sticks
- [ ] Multimeter
- [ ] Screwdrivers
- [ ] Double-sided tape or velcro

### Optional Accessories
- [ ] LED and resistor (power indicator)
- [ ] Capacitors (0.1µF, 10µF) for power filtering

---

## 📐 Step 1: Prepare the Chassis

### 1.1 Motor Installation

```
Most robot kits come with pre-assembled motors and wheels.
If not, follow your kit's instructions:

1. Insert motor shafts into wheel hubs
2. Secure with set screws
3. Mount motors on chassis using brackets
4. Test wheel rotation is smooth
5. Ensure motors spin in opposite directions for forward movement
```

### 1.2 Sensor Mount Preparation

```
Create sensor mounting brackets:

For Front-Mounted Sensors (Recommended):
┌─────────────────────┐ (Front of robot)
│    LEFT  CENTER RIGHT│ 45° angle each
│     \ |  /           │
│      \|/            │
└─────────────────────┘

Options:
A) Hot glue sensors directly to chassis (not recommended - hard to remove)
B) Use 3D printed brackets (best)
C) Use zip ties and foam blocks (quick solution)
D) Custom wooden or metal brackets

Positioning:
- Center: Straight ahead at 0°
- Left: Point 45° to the left
- Right: Point 45° to the right
- Height: Front of chassis, level with ground
```

### 1.3 Breadboard Mounting

```
Mount breadboard on top of chassis:

┌─────────────────────────┐
│   BREADBOARD (Front)    │ Secure with double-sided tape
│   (Arduino, wires)      │ or velcro strips
├─────────────────────────┤
│   L298N Motor Driver    │
│   (Rear section)        │
└─────────────────────────┘
```

---

## 🔌 Step 2: DC Motor Connections

### 2.1 Motor-to-L298N Wiring

```
LEFT MOTOR (Motor A):
  - Motor +(Red)   → L298N OUT1
  - Motor -(Black) → L298N OUT2

RIGHT MOTOR (Motor B):
  - Motor +(Red)   → L298N OUT3
  - Motor -(Black) → L298N OUT4

Note: If motors spin wrong direction, swap OUT wires
```

### 2.2 L298N Power Connections

```
POWER FROM BATTERY:

12V Battery Pack:
  (+)12V → L298N +12V in
  (-)GND → L298N GND in

DC Jack (optional for easier connection):
  + → L298N +12V
  - → L298N GND

POWER SWITCH (optional):
  Battery + → Switch → L298N +12V
  (Prevents accidental drain)
```

### 2.3 Arduino Control Connections

```
L298N CONTROL PINS:

IN1 (Pin 1)  → Arduino Pin 12
IN2 (Pin 2)  → Arduino Pin 4
ENA (Pin 6)  → Arduino Pin 3
IN3 (Pin 5)  → Arduino Pin 2
IN4 (Pin 4)  → Arduino Pin 13
ENB (Pin 10) → Arduino Pin 11

-5V to Arduino (for logic reference):
L298N GND → Arduino GND
```

---

## 📡 Step 3: Ultrasonic Sensor Connections

### 3.1 HC-SR04 Sensor Pinout

```
   HC-SR04
┌─ ─ ─ ─ ─┐
│ VCC GND │
│ TRIG ECH│
└┬─ ─ ─ ─┬┘
 │ │ │ │
 1 2 3 4

Pin 1: VCC (5V)
Pin 2: GND (Ground)
Pin 3: TRIG (Trigger - Output from Arduino)
Pin 4: ECHO (Echo - Input to Arduino)
```

### 3.2 Center Sensor Wiring

```
CENTER ULTRASONIC SENSOR:
  VCC  → Arduino 5V
  GND  → Arduino GND
  TRIG → Arduino Pin 7
  ECHO → Arduino Pin 8

Testing pin: Verify with multimeter
```

### 3.3 Left Sensor Wiring

```
LEFT ULTRASONIC SENSOR:
  VCC  → Arduino 5V
  GND  → Arduino GND
  TRIG → Arduino Pin A1 (Analog 1, used as Digital)
  ECHO → Arduino Pin A0 (Analog 0, used as Digital)
```

### 3.4 Right Sensor Wiring

```
RIGHT ULTRASONIC SENSOR:
  VCC  → Arduino 5V
  GND  → Arduino GND
  TRIG → Arduino Pin 9
  ECHO → Arduino Pin 10
```

---

## 🔋 Step 4: Power Supply Setup

### 4.1 Battery Pack Connection

```
For 7.4V LiPo Battery (2S - 2 cells):
  Red (Positive)   → 7.4V input
  Black (Negative) → Ground
  Balance Connector → Charger only

For 12V Lead-Acid Battery:
  Red → +12V
  Black → GND

For 8-9V Battery Pack (6xAA):
  Same as above
```

### 4.2 Power Distribution Diagram

```
Battery Pack (12V)
  │
  ├─→ [Optional Power Switch]
  │
  └─→ L298N Module
       │
       ├─→ +12V to motor supply
       ├─→ GND to all grounds
       └─→ 5V out (optional) to Arduino
  
Arduino Uno:
  ├─→ USB Power (for programming)
  │   OR
  └─→ Barrel Jack (external power)
       └─→ 7-12V DC

IMPORTANT:
- All components must share common GROUND
- Use separate power rails on breadboard
- Add capacitors for stability (recommended)
```

### 4.3 Capacitors for Power Stability (Optional but Recommended)

```
Install near L298N and sensors:

0.1µF ceramic capacitor:
  Between +5V and GND (close to each sensor)
  
10µF electrolytic capacitor:
  Between +12V and GND (on L298N power supply)

Benefits:
  - Reduces power supply noise
  - Improves sensor accuracy
  - Protects components from voltage spikes
```

---

## 📋 Complete Wiring Summary Table

### Arduino Pin Assignments

| Pin | Function | Connection |
|-----|----------|-----------|
| 2 | Motor Right Forward (IN3) | L298N pin IN3 |
| 3 | Motor Left Speed (ENA) | L298N pin ENA |
| 4 | Motor Left Backward (IN2) | L298N pin IN2 |
| 7 | Sensor Center Trigger | HC-SR04 Trig |
| 8 | Sensor Center Echo | HC-SR04 Echo |
| 9 | Sensor Right Trigger | HC-SR04 Trig |
| 10 | Sensor Right Echo | HC-SR04 Echo |
| 11 | Motor Right Speed (ENB) | L298N pin ENB |
| 12 | Motor Left Forward (IN1) | L298N pin IN1 |
| 13 | Motor Right Backward (IN4) | L298N pin IN4 |
| A0 | Sensor Left Echo | HC-SR04 Echo |
| A1 | Sensor Left Trigger | HC-SR04 Trig |
| 5V | Power Supply | Sensors VCC |
| GND | Ground | All grounds |

---

## 🔧 Step 5: Sensor Mounting Details

### 5.1 Bracket Fabrication (3D Print/DIY)

```
Recommended bracket dimensions:

CENTER SENSOR (Forward-facing):
  - Point straight ahead (0°)
  - Height: ~5cm above ground
  - Distance from front edge: ~5cm

SIDE SENSORS (45° angled):
  - Left points 45° left
  - Right points 45° right
  - Same height as center
  - ~10cm from center on each side

Mount securely but allow adjustment:
- Use M3 screws with washers
- Drill holes to allow angle adjustment
- Mount with anti-vibration pads
```

### 5.2 Sensor Cable Organization

```
Prevent interference:
- Keep sensor wires SHORT
- Twist signal wires together
- Shield wires with aluminum foil
- Run away from motor power wires
- No sharp bends (>2cm radius)

Strain relief:
- Use hot glue to secure wires to chassis
- Add zip ties to prevent movement
- Leave loop slack for vibration absorption
```

---

## 🔌 Step 6: Breadboard Layout

### 6.1 Breadboard Organization

```
Typical 400-point breadboard layout:

   Positive Rail (5V)
   ││││││││││││││││││
   ┌──────────────────┐
   │ Power:   Signals:│
   │ +5V LED  A0 Trig│
   │ GND     A1 Echo │
   │ +12V    D2 Mot1 │
   │         D3 ENA  │
   │ L298N   D4 Mot2 │
   │ Module  D7 Trig │
   │         D8 Echo │
   │         D9 Trig │
   │         D10 Echo│
   │         D11 ENB │
   │         D12 Mot3│
   │         D13 Mot4│
   └──────────────────┘
   ││││││││││││││││││
   Negative Rail (GND)

Wiring style:
- Use long red wires for +5V distribution
- Use long black wires for GND distribution
- Use colored wires for signal organization
- Blue: Sensor signals
- Yellow: Motor control
- Green: Misc
```

### 6.2 Arduino Placement

```
Ideal position:
  - At the front or back of breadboard
  - Leave space for sensor plug-ins
  - Keep safe from moisture

Consider:
  - Easy access to USB port
  - Good airflow for cooling
  - Protected from vibration
  - Away from motors (EMI protection)
```

---

## ✅ Verification Checklist

### Electrical Continuity Tests

```
Before powering on:

Using Multimeter (Ohms setting):

1. Check shorts:
   [ ] +5V to GND should show high resistance
   [ ] +12V to GND should show high resistance
   
2. Check connections:
   [ ] Arduino pin 2 to L298N IN3
   [ ] Arduino pin 3 to L298N ENA
   [ ] All sensor VCC to +5V
   [ ] All grounds connected together
```

### Visual Inspection

```
Before powering up:

[ ] No exposed solder joints
[ ] No loose wires touching each other
[ ] All jumper wires firmly inserted
[ ] Sensors making solid contact
[ ] L298N module secure on breadboard
[ ] No components lying on top of each other
[ ] USB cable not stressed
```

### Power-On Test (No Code Yet)

```
Initial power supply test:

1. Don't connect Arduino USB yet
2. Connect battery to L298N +12V only
3. Check:
   [ ] L298N power LED lights
   [ ] No smoke or smell
   [ ] Battery voltage correct

4. Disconnect battery
5. Connect Arduino USB (no battery)
6. Check:
   [ ] Arduino powers on (green LED)
   [ ] Arduino can be programmed
   
7. Disconnect Arduino
8. Reconnect battery to L298N
9. Final check for any issues
```

---

## 🚀 Next Steps

### After Assembly is Complete:

1. **Upload Code**
   - Connect Arduino via USB
   - Upload `MAIN_Obstacle_Avoidance_Robot.ino`

2. **Test Motors**
   - Upload simple forward test
   - Verify both wheels spin
   - Check direction is correct

3. **Test Sensors**
   - Upload `01_Basic_HC-SR04_Test.ino`
   - Open Serial Monitor
   - Verify distance readings

4. **Calibrate**
   - Adjust `OBSTACLE_THRESHOLD` if needed
   - Test turning behavior
   - Fine-tune motor speeds

5. **Full Test**
   - Upload main code
   - Power robot on
   - Place in test environment
   - Watch it navigate!

---

## 🆘 Troubleshooting During Assembly

### Motors Don't Turn
- Check L298N power supply (12V present?)
- Verify motor connections to OUT pins
- Test motors directly with battery

### Sensors Show 400cm
- Check sensor power supply (5V present?)
- Verify GND connections
- Test each sensor individually

### Arduino Won't Upload
- Check USB cable connection
- Verify correct board selected
- Try different USB port

### See [TROUBLESHOOTING.md](TROUBLESHOOTING.md) for more help

---

## 📸 Reference Photos

Include photos in the GitHub repo:
- Complete assembly from above
- Wiring diagram photo
- Sensor mounting detail
- L298N connections
- Breadboard layout

(Consider adding these as issues or images folder when available)

---

## 💡 Pro Tips

1. **Wire Management**
   - Use cable ties to organize wires
   - Leave slack for vibration absorption
   - Color code wires for quick troubleshooting

2. **Testing Strategy**
   - Test each component independently first
   - Verify all connections before power-on
   - Use multimeter frequently

3. **Power Supply Safety**
   - Never reverse polarity
   - Use power switch to prevent drain
   - Add diode for reverse protection
   - Check voltage before connecting

4. **Sensor Accuracy**
   - Mount level (not tilted)
   - Avoid reflective surfaces nearby
   - Keep away from WiFi RFI
   - Use twisted cable pairs

5. **Cable runs**
   - Separate power and signal wires
   - Use ferrite cores on sensor lines
   - Keep motor power lines away from sensors
   - Shield sensitive wires with foil

---

## 📚 Reference Datasheets

- [HC-SR04 Ultrasonic Sensor Datasheet](link)
- [L298N Motor Driver Datasheet](link)
- [Arduino Pin Diagram](https://www.arduino.cc/en/uploads/main/ArduinoUnoSMD_r3_front_1MB.jpg)

---

**Assembly Complete! ✅ Proceed to upload code and test your robot!**

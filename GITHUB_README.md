# 🤖 Obstacle Avoiding Robot - Triple Sensor System

**An autonomous Arduino-based robot that navigates around obstacles using three fixed ultrasonic sensors.**

![Arduino](https://img.shields.io/badge/Arduino-IDE-blue) ![License](https://img.shields.io/badge/License-MIT-green) ![Status](https://img.shields.io/badge/Status-Active-brightgreen)

---

## 📋 Project Overview

This is an autonomous robot built with **Arduino** that navigates its environment by detecting obstacles in real-time using **three dedicated ultrasonic sensors**. 

Unlike basic robots that use a single sensor on a servo motor to scan, this project utilizes **three fixed HC-SR04 ultrasonic sensors** (Left, Center, and Right). By having three simultaneous "eyes," the robot can process distance data from multiple angles at once, allowing for:

✅ **Faster reaction times** - No scanning delay
✅ **Smoother movement** - Continuous path analysis  
✅ **Better decision making** - Instant comparison of three paths
✅ **Modular design** - Easy to adapt and expand

---

## 🎯 Key Features

- **Three-Way Detection** - Continuous polling of Left, Center, and Right paths simultaneously
- **Instant Decision Making** - Compares side distances to choose the widest path when center is blocked
- **Non-Blocking Logic** - Efficient timing ensures processor never hangs waiting for sensors
- **Modular Design** - Built with L298N motor driver for compatibility with various chassis types
- **Priority-Based Navigation** - Three-level decision system (Side Protection → Obstacle Detection → Move Forward)
- **Serial Monitor Debugging** - Real-time sensor readings and decision logging

---

## 🛠️ Hardware Components Required

| Component | Specification | Quantity |
|-----------|---------------|----------|
| Microcontroller | Arduino Uno/Mega | 1 |
| Ultrasonic Sensor | HC-SR04 | 3 |
| Motor Driver | L298N Dual H-Bridge | 1 |
| DC Motors | 3-6V (standard robot car) | 2 |
| Robot Chassis | 2WD or 4WD Robot Car Kit | 1 |
| Battery Pack | 7.4V - 12V (2S or 3S LiPo) | 1 |
| Breadboard | 400 points | 1 |
| Jumper Wires | Assorted | ~40 |

**Optional:**
- Servo motor (for sensor scanning)
- Bluetooth module (HC-05) for remote control
- Obstacle course kit

---

## 🔌 Pin Configuration

### Sensor Connections (HC-SR04)

```
CENTER SENSOR:          LEFT SENSOR:            RIGHT SENSOR:
Trigger → Pin 7         Trigger → Pin A1        Trigger → Pin 9
Echo    → Pin 8         Echo    → Pin A0        Echo    → Pin 10
VCC     → 5V            VCC     → 5V            VCC     → 5V
GND     → GND           GND     → GND           GND     → GND
```

### Motor Connections (L298N)

```
L298N MODULE            LEFT MOTOR              RIGHT MOTOR
IN1 → Pin 12            OUT1 & OUT2             OUT3 & OUT4
IN2 → Pin 4
ENA → Pin 3
IN3 → Pin 2
IN4 → Pin 13
ENB → Pin 11
VCC → +12V
GND → GND
```

### Arduino Pin Summary

| Pin | Function |
|-----|----------|
| 2 | Right Motor Forward (IN3) |
| 3 | Left Motor Speed Control (ENA) |
| 4 | Left Motor Backward (IN2) |
| 7 | Center Sensor Trigger |
| 8 | Center Sensor Echo |
| 9 | Right Sensor Trigger |
| 10 | Right Sensor Echo |
| 11 | Right Motor Speed Control (ENB) |
| 12 | Left Motor Forward (IN1) |
| 13 | Right Motor Backward (IN4) |
| A0 | Left Sensor Echo |
| A1 | Left Sensor Trigger |

---

## 🚀 How It Works

### Navigation Algorithm

The robot follows a **three-level decision system**:

```
┌─────────────────────────────────────┐
│   Read All Three Sensors            │
│ (Left, Center, Right) Distances     │
└──────────────┬──────────────────────┘
               │
               ▼
    ┌──────────────────────┐
    │ Is side < 10cm?      │  PRIORITY 1: Side Protection
    │ (Wall too close?)    │
    └──────┬──────────────┘
           │
           ├─ YES → Back up & pause
           │
           └─ NO ▼
              ┌──────────────────────┐
              │ Is center < 20cm?    │  PRIORITY 2: Obstacle Detection
              │ (Obstacle ahead?)    │
              └──────┬──────────────┘
                     │
                     ├─ YES → Compare Left & Right
                     │         Turn toward wider path
                     │
                     └─ NO ▼
                        ┌──────────────┐
                        │ Move Forward │  PRIORITY 3: Clear Path
                        │ at full speed│
                        └──────────────┘
```

### Decision Flow Example

```
Scenario: Obstacle detected in center
────────────────────────────────────

Sensor Readings:    Left: 45cm | Front: 12cm | Right: 25cm

Decision: Center blocked (12 < 20) → Compare sides
          Left (45cm) > Right (25cm) → Turn LEFT
          
Result: Robot pivots left on right wheel, then continues forward
```

---

## 📝 Code Files

| File | Purpose |
|------|---------|
| `MAIN_Obstacle_Avoidance_Robot.ino` | **Primary code** - Full featured version with comments |
| `01_Basic_HC-SR04_Test.ino` | Sensor testing utility |
| `02_Single_Sensor.ino` | Basic single sensor example |
| `03_Three_Sensors_Basic.ino` | Three sensors without filtering |
| `04_Three_Sensors_Filtered.ino` | Three sensors with error handling |
| `05-13_Full_System_*.ino` | Various complete systems (different pins) |

### Choosing the Right Version

- **Getting started?** → Use `MAIN_Obstacle_Avoidance_Robot.ino`
- **Testing sensors?** → Use `01_Basic_HC-SR04_Test.ino`
- **Different pin layout?** → Check files 05-13 for alternatives
- **Learning?** → See `08_Full_System_Detailed_English.ino`

---

## 🔧 Installation & Setup

### 1. **Hardware Assembly**
- Mount the three HC-SR04 sensors on the front of your robot:
  - **Center** - Front and center
  - **Left** - Left side (45° angle recommended)
  - **Right** - Right side (45° angle recommended)
- Connect L298N motor driver to DC motors
- Mount L298N on robot chassis
- Connect breadboard for sensor and motor connections

### 2. **Arduino Installation**
1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Connect Arduino to computer via USB
3. Select **Tools → Board → Arduino Uno** (or your board type)
4. Select **Tools → Port → COM X**

### 3. **Upload Code**
1. Open `MAIN_Obstacle_Avoidance_Robot.ino` in Arduino IDE
2. Click **Sketch → Upload**
3. Wait for upload to complete

### 4. **Testing**
1. Open **Tools → Serial Monitor**
2. Set baud rate to **9600**
3. Power on robot
4. Watch sensor readings in Serial Monitor
5. Robot should navigate around obstacles automatically

---

## ⚙️ Customization

### Adjust Navigation Behavior

```cpp
// In the code, modify these constants:

const int OBSTACLE_THRESHOLD = 20;  // cm - how close before turning
const int SIDE_PROTECTION = 10;     // cm - wall safety distance
const int FORWARD_SPEED = 170;      // 0-255 PWM (0=stop, 255=max)
const int TURN_SPEED = 200;         // 0-255 PWM for turns
const int TURN_DURATION = 600;      // milliseconds to turn
```

**Examples:**
- Robot turns too sharply? ↓ Decrease `TURN_SPEED`
- Slow movement? ↑ Increase `FORWARD_SPEED`
- Hits obstacles? ↓ Decrease `OBSTACLE_THRESHOLD`
- Scrapes walls? ↓ Decrease `SIDE_PROTECTION`

### Adding New Sensors
See code comments - functions are modular and easily expandable

### Changing Pin Layout
1. Update `const int` definitions at top of sketch
2. Ensure no pin conflicts
3. Re-upload to Arduino

---

## 📊 Performance Metrics

| Metric | Value |
|--------|-------|
| Sensor Range | 2cm - 400cm |
| Refresh Rate | ~100ms (3 sensors × 30ms + processing) |
| Reaction Time | < 100ms |
| Turn Time | 600ms (adjustable) |
| Battery Life | 2-4 hours (depends on battery) |
| Forward Speed | ~30cm/s (adjustable via PWM) |

---

## 🐛 Troubleshooting

### Robot doesn't move
- Check battery voltage (7-12V required)
- Verify motor connections to L298N
- Test motors separately first

### Sensors reading max distance (400cm)
- Check wiring (especially GND connections)
- Verify correct pins in code
- Test with `01_Basic_HC-SR04_Test.ino`

### Robot moves in circles
- Check if motors have same speed
- Adjust PWM values for each motor
- Verify wheel alignment

### Inconsistent sensor readings
- Add felt insulation around sensors
- Increase delay between sensor reads
- Verify 5V power supply to sensors

See [Troubleshooting Guide](TROUBLESHOOTING.md) for more help.

---

## 🚀 Future Improvements

- [ ] PWM speed ramp-down before collision
- [ ] Integration with Fire-Fighting Swarm project
- [ ] Bluetooth HC-05 module for manual remote control
- [ ] OLED display for real-time statistics
- [ ] Path memory and mapping capability
- [ ] Machine learning for obstacle prediction
- [ ] WiFi connectivity for web interface
- [ ] LiDAR upgrade for better accuracy

---

## 📚 Theory & Resources

### HC-SR04 Distance Calculation
```
Distance = (duration × speed_of_sound) / 2

Where:
  duration = echo pulse time (microseconds)
  speed_of_sound = 0.034 cm/µs (at room temperature)
  ÷2 = accounts for sound traveling there and back
```

### Ultrasonic Sensor Limitations
- **Minimum range:** ~2-3cm
- **Maximum range:** ~4-5 meters (depends on object size)
- **Detection angle:** ~15 degrees (cone shape)
- **Speed:** ~343 m/s in air at 20°C

### L298N Motor Driver
- Dual H-Bridge configuration
- PWM speed control through enable pins
- Max current: ~2A per channel
- Logic voltage: 5V (Arduino compatible)

---

## 📜 License

This project is open source under the **MIT License**.
See [LICENSE](LICENSE) file for details.

---

## 👥 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch (`git checkout -b amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing-feature'`)
4. Push to branch (`git push origin amazing-feature`)
5. Open a Pull Request

---

## 📧 Contact & Support

**Author:** Youssef Mohamed Fekry  
**GitHub:** [@yousseffekryk98-droid](https://github.com/yousseffekryk98-droid)  
**Email:** [yoursefekryy@gmail.com](mailto:yoursefekryy@gmail.com)

Found a bug? Have a suggestion? Open an [Issue](../../issues) on GitHub.

---

## 🙏 Acknowledgments

- Arduino community for excellent documentation
- HC-SR04 sensor manufacturers for detailed datasheets
- L298N driver documentation
- All contributors and testers

---

## 📄 Related Projects

- [Fire-Fighting Swarm Robot](link-to-project) - Advanced autonomous swarm robotics
- My other Arduino projects on [GitHub](https://github.com/yousseffekryk98-droid)

---

**Last Updated:** March 2026  
**Status:** ✅ Active Development

⭐ **If you find this project helpful, please star the repository!**

---

## Quick Start

```bash
# Clone the repository
git clone https://github.com/yousseffekryk98-droid/Obstacle-Avoiding-Arduino-3Sensor.git

# Open in Arduino IDE
# Upload MAIN_Obstacle_Avoidance_Robot.ino to your Arduino
# Power on your robot and watch it navigate!
```

**Happy robotics! 🤖**

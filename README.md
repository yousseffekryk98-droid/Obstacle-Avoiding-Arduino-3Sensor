# 🤖 Obstacle Avoiding Robot - Triple Sensor System

**An autonomous Arduino-based robot that navigates around obstacles using three fixed ultrasonic sensors.**

![Arduino](https://img.shields.io/badge/Arduino-IDE-blue) ![License](https://img.shields.io/badge/License-MIT-green) ![Status](https://img.shields.io/badge/Status-Active-brightgreen)

---

## ⚡ Quick Start (5 Minutes)

```bash
1. Upload: MAIN_Obstacle_Avoidance_Robot.ino to Arduino
2. Wire: Check HARDWARE_ASSEMBLY.md for pin connections
3. Power: Connect 7-12V battery
4. Test: Open Serial Monitor at 9600 baud
5. Go: Robot starts navigating obstacles!
```

**Full quick start guide:** [QUICK_START.md](QUICK_START.md)

---

## 📚 Documentation Overview

| Document | Purpose | Time |
|----------|---------|------|
| **[QUICK_START.md](QUICK_START.md)** | 5-minute setup & go | 5 min |
| **[GITHUB_README.md](GITHUB_README.md)** | Complete project docs | 15 min |
| **[HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md)** | Wiring & assembly | 30 min |
| **[TROUBLESHOOTING.md](TROUBLESHOOTING.md)** | Problem solving | 10 min |
| **[FILE_INDEX.md](FILE_INDEX.md)** | Navigate all files | 5 min |
| **[CONTRIBUTING.md](CONTRIBUTING.md)** | How to contribute | 10 min |

---

## 🎯 Key Features

✅ **Three Fixed Ultrasonic Sensors** (Left, Center, Right)  
✅ **Instant Decision Making** (< 100ms reaction time)  
✅ **Smooth Navigation** (Non-blocking logic)  
✅ **Modular Design** (Easy to customize)  
✅ **Well Documented** (14+ guides and examples)  
✅ **13 Code Variations** (For different setups)  

---

## 🔧 What You Need

- Arduino Uno (or compatible)
- 3x HC-SR04 Ultrasonic Sensors
- L298N Motor Driver
- 2WD/4WD Robot Chassis
- 7.4-12V Battery Pack

Full parts list: [GITHUB_README.md → Hardware Components](GITHUB_README.md#-hardware-components-required)

---

## 📁 File Organization

### 🎯 Code Files

**Start with:** [`MAIN_Obstacle_Avoidance_Robot.ino`](MAIN_Obstacle_Avoidance_Robot.ino) ⭐

**Alternatives (different pins/setups):**
- Files 05-13: Different pin configurations and variations
- [See FILE_INDEX.md](FILE_INDEX.md) for when to use each

**Testing & Learning:**
- `01_Basic_HC-SR04_Test.ino` - Test individual sensors
- `08_Full_System_Detailed_English.ino` - Learn how code works
- `10_Debug_Version.ino` - Debug sensor readings

---

## 🎓 Learning Path

### Beginner (Start here)
1. Read this README.md (5 min)
2. Follow [QUICK_START.md](QUICK_START.md) (5 min)
3. Upload [MAIN_Obstacle_Avoidance_Robot.ino](MAIN_Obstacle_Avoidance_Robot.ino) (3 min)
4. Test robot (10 min)

**Total: ~23 minutes to working robot!**

### Want to Build Hardware First?
→ Follow [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md) (30 min)
→ Then upload code above

### Troubleshooting Issues?
→ Check [TROUBLESHOOTING.md](TROUBLESHOOTING.md) (varies)

### Want Deep Understanding?
→ Read [GITHUB_README.md](GITHUB_README.md) - Full documentation
→ Study [08_Full_System_Detailed_English.ino](08_Full_System_Detailed_English.ino) - Heavily commented

---

## 💻 How It Works

The robot has **three ultrasonic sensors** that continuously measure distances:

```
    LEFT  CENTER  RIGHT
      \ |  /
       \|/
    ┌──────────┐
    │  ROBOT   │
    └──────────┘
```

**Decision Logic:**
1. Is front clear (>20cm)? → Move forward
2. Is front blocked? → Compare left/right distances
3. Turn toward the wider path
4. Repeat!

---

## 🔌 Pin Configuration

| Function | Pin | Notes |
|----------|-----|-------|
| Center Trig | 7 | Ultrasonic |
| Center Echo | 8 | Ultrasonic |
| Left Trig | A1 | Analog pin as digital |
| Left Echo | A0 | Analog pin as digital |
| Right Trig | 9 | Ultrasonic |
| Right Echo | 10 | Ultrasonic |
| Left Motor FWD | 12 | Motor control |
| Left Motor BWD | 4 | Motor control |
| Right Motor FWD | 2 | Motor control |
| Right Motor BWD | 13 | Motor control |
| Left Speed | 3 | PWM (0-255) |
| Right Speed | 11 | PWM (0-255) |

**Different pins needed?** → See [FILE_INDEX.md](FILE_INDEX.md) for alternative versions

---

## 📊 Performance

- **Sensor Range:** 2-400cm
- **Reaction Time:** <100ms
- **Obstacle Detection:** 20cm threshold
- **Forward Speed:** ~30cm/s (adjustable)
- **Battery Life:** 2-4 hours

---

## 🚀 Customize It

Change behavior by editing constants in code:

```cpp
const int OBSTACLE_THRESHOLD = 20;  // When to turn (20cm)
const int FORWARD_SPEED = 170;      // Forward speed (0-255)
const int TURN_SPEED = 200;         // Turn speed (0-255)
const int TURN_DURATION = 600;      // Turn time (milliseconds)
const int SIDE_PROTECTION = 10;     // Wall safety (cm)
```

---

## 🎁 Bonus Features

- 13 different code variations for different setups
- 6 complete documentation guides
- Serial monitor debugging
- Extensive comments and explanations
- Hardware assembly instructions
- Troubleshooting guide

---

## 📄 Files Included

```
14 Code Files (1 main + 13 variations)
6 Documentation Files
Detailed Wiring Guide
Troubleshooting Reference
Contribution Guidelines
MIT License
```

See [FILE_INDEX.md](FILE_INDEX.md) for complete file descriptions.

---

## ⚠️ Requirements

✓ Arduino Uno/Mega  
✓ 3x HC-SR04 Sensors (no LiDAR cost overhead!)  
✓ L298N Motor Driver  
✓ Robot chassis with 2-4 DC motors  
✓ 7.4-12V battery pack  
✓ Arduino IDE (free)

---

## 🔗 Project Details

**Full documentation:** [GITHUB_README.md](GITHUB_README.md)  
**Hardware setup:** [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md)  
**Get help:** [TROUBLESHOOTING.md](TROUBLESHOOTING.md)  
**All files:** [FILE_INDEX.md](FILE_INDEX.md)

---

## 🤝 Contributing

Found a bug? Have an idea? [See CONTRIBUTING.md](CONTRIBUTING.md) for how to help!

---

## 📜 License

MIT License - See [LICENSE](LICENSE) for details

---

## ✨ Next Steps

👉 **New to this?** → [QUICK_START.md](QUICK_START.md)  
👉 **Building hardware?** → [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md)  
👉 **Having issues?** → [TROUBLESHOOTING.md](TROUBLESHOOTING.md)  
👉 **Want deep dive?** → [GITHUB_README.md](GITHUB_README.md)  
👉 **Need file help?** → [FILE_INDEX.md](FILE_INDEX.md)
<img width="960" height="1280" alt="WhatsApp Image 2026-04-29 at 2 09 28 AM" src="https://github.com/user-attachments/assets/9e8f3f8f-3512-4f0a-9994-50c03ecdb30c" />

---

**Happy building! 🤖**

*Made with ❤️ by Youssef Mohamed Fekry*

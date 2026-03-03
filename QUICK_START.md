# ⚡ Quick Start Guide

Get your Obstacle Avoiding Robot up and running in 5 minutes!

---

## 🚀 Pre-Requirements

**Hardware Ready?**
- [ ] Arduino Uno connected to computer via USB
- [ ] All components wired (see [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md))
- [ ] Battery pack installed and powered on

**Software Ready?**
- [ ] Arduino IDE installed from [arduino.cc](https://www.arduino.cc/en/software)
- [ ] Board drivers installed

---

## ⏱️ 5-Minute Setup

### Step 1: Open Arduino IDE (30 seconds)
```
1. Launch Arduino IDE
2. File → Open
3. Navigate to project folder
4. Select: MAIN_Obstacle_Avoidance_Robot.ino
```

### Step 2: Select Board (30 seconds)
```
1. Tools → Board → Arduino Uno
2. Tools → Port → COM X (whichever appears)
3. Tools → Processor → ATmega328P
```

### Step 3: Upload Code (1 minute)
```
1. Click the Upload button (→ icon)
   OR use Sketch → Upload
2. Wait for "Done uploading" message
3. You'll see:
   - Compiling...
   - Uploading...
   - Done uploading ✓
```

### Step 4: Open Serial Monitor (30 seconds)
```
1. Tools → Serial Monitor
   OR press Ctrl+Shift+M
2. Set baud to: 9600 (bottom right)
3. You should see:
   === Obstacle Avoiding Robot Initialized ===
   Waiting 2 seconds before startup...
   Starting autonomous navigation
```

### Step 5: Place & Power On Robot (2 minutes)
```
1. Ensure all motors are connected
2. Power on battery
3. Robot should light up and beep (if equipped)
4. Watch Serial Monitor for sensor readings:
   L:45cm | F:25cm | R:50cm
```

**That's it! Your robot is now running! 🎉**

---

## ✅ What Should Happen

### Immediately After Upload:
- Serial Monitor shows initialization message
- Arduino LED blinks briefly
- Motors should be still (waiting for sensors)

### As You Place Robot Down:
- Serial Monitor updates with distance readings
- Left, Front, Right distances shown
- All distances should be > 20cm for movement

### When Powered On:
- Robot moves forward smoothly
- When approaching obstacle:
  - Serial shows: "OBSTACLE at Xcm"
  - Robot stops
  - Serial shows turn direction
  - Robot turns toward open space
  - Continues forward

### Troubleshooting First Issues

**Serial Monitor shows garbage?**
```
Solution: Change baud rate to 9600
Window: Tools → Serial Monitor
Corner: Bottom right dropdown
```

**Serial Monitor shows 400cm for all sensors?**
```
Check: All sensor wires connected properly
See: TROUBLESHOOTING.md → "Sensors showing max distance"
```

**Robot doesn't move?**
```
Check: Battery voltage (7-12V required)
Check: Motor connections to L298N
See: TROUBLESHOOTING.md → "Robot doesn't move"
```

---

## 🎮 Testing Commands

### In Serial Monitor, type and press Enter:

```cpp
// Note: Current version doesn't accept serial input
// But you can use these to test specific functions
// (Edit code to add these if needed)

forward   // Move forward
stop      // Stop all motors
left      // Turn left
right     // Turn right
```

*(These commands require code modification - use for learning)*

---

## 🎛️ Customizing Behavior

### Change How Robot Responds to Obstacles

**Edit these values in the code:**

```cpp
// Around line 20-25 in MAIN_Obstacle_Avoidance_Robot.ino

const int OBSTACLE_THRESHOLD = 20;  // Distance to trigger turn (20cm)
const int SIDE_PROTECTION = 10;     // Wall safety distance (10cm)
const int FORWARD_SPEED = 170;      // Forward speed (0-255)
const int TURN_SPEED = 200;         // Turn speed (0-255)
const int TURN_DURATION = 600;      // Turn time (600ms)
```

### Examples of Customization

**Robot Too Slow?**
```cpp
const int FORWARD_SPEED = 200;  // Increase from 170 to 200
```

**Robot Hits Obstacles?**
```cpp
const int OBSTACLE_THRESHOLD = 25;  // Increase from 20 to 25
```

**Turning Too Much?**
```cpp
const int TURN_DURATION = 400;  // Decrease from 600 to 400
```

**After Editing:**
1. Save file (Ctrl+S)
2. Upload code (Ctrl+U)
3. Watch behavior change

---

## 📊 Reading Serial Monitor

### Understanding the Output

```
=== Obstacle Avoiding Robot Initialized ===
Waiting 2 seconds before startup...
Starting autonomous navigation

L:45cm | F:120cm | R:50cm    ← Normal, moving forward
L:45cm | F:120cm | R:50cm
L:42cm | F:30cm | R:48cm     ← Approach detected
OBSTACLE at 30cm - Evaluating path...
Turning LEFT (space: 42cm)
L:45cm | F:120cm | R:50cm    ← Resumed forward
```

### What Each Line Means

| Line | Meaning |
|------|---------|
| `L:45cm` | Left sensor distance: 45cm |
| `F:25cm` | Front sensor distance: 25cm |
| `R:50cm` | Right sensor distance: 50cm |
| `OBSTACLE at Xcm` | Front obstacle detected at Xcm |
| `Turning LEFT` | Robot turning left because left side is more open |
| `ALERT: Wall too close` | Robot is too close to side wall |

---

## 🐛 Common First-Run Issues

### Issue: No serial output

**Possible Cause:** Arduino isn't connected
```
Solution: 
  1. Check USB cable is plugged in both sides
  2. Check Tools → Port shows a COM port
  3. Try different USB port on computer
```

**Possible Cause:** Wrong baud rate
```
Solution:
  1. Change Serial Monitor baud to 9600 (bottom right)
  2. May need to restart Serial Monitor
```

### Issue: Sensor readings all 400cm

**Possible Cause:** Sensor not getting 5V power
```
Solution:
  1. Check red wire from sensor to Arduino 5V
  2. Verify GND wire (black) is connected
  3. Test with multimeter: 5V between sensor VCC and GND
```

### Issue: Robot doesn't move

**Possible Cause:** Motors not powered
```
Solution:
  1. Check battery is connected to L298N
  2. Check battery voltage (7-12V minimum)
  3. Verify motor wires to L298N outputs
  4. Test motor separately with battery
```

### Issue: Robot turns constantly

**Possible Cause:** Motors have different speeds
```
Solution:
  1. Adjust TURN_SPEED or FORWARD_SPEED values
  2. Check if motors are same model
  3. Check wheel alignment
  4. Check for mechanical friction
```

---

## 🚗 Next Steps After Setup

### 1. **Test in Open Space**
```
- Clear test area (3m × 3m minimum)
- Place robot in center
- Watch it navigate around obstacles
- Add obstacles gradually
- Note any strange behavior
```

### 2. **Calibrate for Your Environment**
```
- Adjust OBSTACLE_THRESHOLD based on real obstacles
- Adjust motor speeds if movement is uneven
- Adjust turn duration based on your chassis
- Test on different surfaces
```

### 3. **Build Obstacle Course**
```
Examples:
- Cardboard boxes
- Plastic bottles
- Tennis balls
- Walls (cardboard setup)
- Stairs (simple test)
```

### 4. **Monitor and Optimize**
```
1. Watch Serial Monitor output
2. Note when robot makes mistakes
3. Adjust constants accordingly
4. Re-upload and test
5. Repeat until satisfied
```

### 5. **Advanced Features** (Optional)
```
- Add Bluetooth control (HC-05)
- Add OLED display
- Add LED status indicator
- Integrate WiFi connectivity
- Build autonomous charging dock
```

---

## 📚 Learning Resources

**Want to understand the code better?**

See these files:
- [GITHUB_README.md](GITHUB_README.md) - Full documentation
- [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md) - Wiring details
- [TROUBLESHOOTING.md](TROUBLESHOOTING.md) - Problem solving

**Arduino Basics:**
- [Arduino Getting Started](https://www.arduino.cc/en/Guide/ArduinoUno)
- [Arduino Language Reference](https://www.arduino.cc/reference/en/)
- [HC-SR04 Sensor Guide](https://randomnerdtutorials.com/complete-guide-for-ultrasonic-distance-sensor-hc-sr04/)

---

## 🎯 Success Checklist

After completing setup, verify:

- [ ] Serial Monitor shows sensor readings
- [ ] Robot moves forward smoothly in open space
- [ ] Robot stops when obstacle is near (< 20cm)
- [ ] Robot turns left or right based on sensor data
- [ ] Robot doesn't scrape walls (side distance > 10cm)
- [ ] Motors spin at similar speeds
- [ ] No unusual noises or vibrations
- [ ] Battery lasts at least 30 minutes of operation
- [ ] Serial Monitor shows clean output (no errors)
- [ ] Robot returns to forward motion after obstacle avoided

**All checked? ✅ Your robot is ready to explore!**

---

## 💡 Pro Tips for Success

1. **Test Components First**
   - Verify each motor works
   - Check each sensor responds
   - Confirm L298N powers motors

2. **Use Serial Monitor**
   - Watch sensor readings in real-time
   - Diagnose issues quickly
   - Verify code is working

3. **Start Simple**
   - Upload basic test code first
   - Gradually add features
   - Don't change too much at once

4. **Document Your Setup**
   - Write down your pin configuration
   - Note motor speeds you used
   - Save working versions of code

5. **Safety First**
   - Keep robot in controlled environment
   - Remove obstacles before testing new code
   - Stop motors immediately if problem arises

---

## ❓ Still Having Issues?

**Check these files in order:**

1. [TROUBLESHOOTING.md](TROUBLESHOOTING.md) - Most common issues
2. [HARDWARE_ASSEMBLY.md](HARDWARE_ASSEMBLY.md) - Wiring verification
3. [GITHUB_README.md](GITHUB_README.md) - Full documentation
4. GitHub Issues - Search for similar problems
5. Arduino Forum - Post detailed question

---

## 🎉 You Did It!

Your Obstacle Avoiding Robot is now running! 

**Congratulations on completing the setup! 🎊**

Now go build amazing things with it! 🚀

---

**Questions? Issues? Check [TROUBLESHOOTING.md](TROUBLESHOOTING.md)**

**Want to contribute improvements? See [CONTRIBUTING.md](CONTRIBUTING.md)**

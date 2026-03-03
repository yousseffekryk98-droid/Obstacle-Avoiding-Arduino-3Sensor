# 🤝 Contributing to Obstacle Avoiding Robot

Thank you for your interest in contributing! This document explains how to contribute to this project.

---

## 📋 Ways to Contribute

### 1. **Code Improvements**
- Bug fixes and optimizations
- New features (Bluetooth control, LCD display, etc.)
- Better obstacle avoidance algorithms
- More efficient sensor reading

### 2. **Documentation**
- Fix typos or unclear explanations
- Add new tutorials or examples
- Create hardware assembly guides
- Translate to other languages

### 3. **Hardware Variations**
- Code for different sensor types (LiDAR, IR)
- Alternative motor driver configurations
- Support for different Arduino boards

### 4. **Bug Reports**
- Report issues you encounter
- Provide detailed reproduction steps
- Include Serial Monitor output

### 5. **Ideas & Suggestions**
- Suggest improvements
- Propose new features
- Share use cases

---

## 🚀 Getting Started

### 1. Fork the Repository
```bash
# Click "Fork" on GitHub
# Creates your own copy
```

### 2. Clone Your Fork
```bash
git clone https://github.com/YOUR-USERNAME/Obstacle-Avoiding-Arduino-3Sensor.git
cd Obstacle-Avoiding-Arduino-3Sensor
```

### 3. Create a Feature Branch
```bash
git checkout -b feature/your-feature-name
# Examples:
# git checkout -b feature/bluetooth-control
# git checkout -b fix/sensor-crosstalk
# git checkout -b docs/assembly-guide
```

### 4. Make Your Changes
- Edit files in your favorite editor
- Test thoroughly before committing
- Ensure code follows project style

### 5. Commit Changes
```bash
git add .
git commit -m "Descriptive commit message"
# Examples:
# git commit -m "Add Bluetooth HC-05 module support"
# git commit -m "Fix sensor interference issue with delays"
# git commit -m "Update pin documentation"
```

### 6. Push to Your Fork
```bash
git push origin feature/your-feature-name
```

### 7. Create Pull Request
- Go to GitHub
- Click "Compare & Pull Request"
- Fill in description
- Submit

---

## 📝 Code Style Guidelines

### File Naming
```cpp
// Arduino sketches
MAIN_Feature_Name.ino
Example_Use_Case.ino

// Not:
myRobot.ino
test123.ino
```

### Code Comments
```cpp
// Good: Clear and concise
// Move forward at specified speed
void moveForward(int speed) {
  // Set left motor direction to forward
  digitalWrite(motorLeftForward, HIGH);
  // ... more code
}

// Avoid: Obvious or unclear
void moveForward(int speed) {
  // going forward now
  digitalWrite(motorLeftForward, HIGH);
}
```

### Variable Naming
```cpp
// Good: Descriptive names
int distanceFront;
int motorLeftForward;
const int OBSTACLE_THRESHOLD = 20;

// Avoid: Single letters or unclear
int d;
int mL;
const int OBS_THRS = 20;  // Acronyms ok but be consistent
```

### Function Documentation
```cpp
/**
 * Descriptive function purpose
 * @param paramName - What this parameter does
 * @return What the function returns
 */
int getDistance(int trigPin, int echoPin) {
  // Function implementation
}
```

### Indentation & Formatting
```cpp
// Use 2 spaces for indentation
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Leave blank line between logical sections
  Serial.begin(9600);
}

// Keep lines reasonably short (< 80 characters)
// Use line breaks for long statements
digitalWrite(motorLeftForward, HIGH);
digitalWrite(motorLeftBackward, LOW);
```

---

## 🧪 Testing Requirements

### Before Submitting PR

#### 1. **Code Compiles Without Errors**
```
- Upload to Arduino IDE
- Check Tools → Verify (Ctrl+R)
- No compilation errors should appear
```

#### 2. **Functionality Works as Described**
```
- Feature does what you claim
- Doesn't break existing features
- Test on actual hardware if possible
```

#### 3. **Comments Are Clear**
```
- Other developers can understand code
- Complex logic is explained
- Parameter usage is documented
```

#### 4. **Serial Output is Useful**
```
- Debug statements are helpful
- No spam/excessive printing
- Messages clearly describe what's happening
```

---

## 📝 Commit Message Guidelines

### Format
```
[TYPE] Brief description (50 chars max)

Optional detailed explanation (wrap at 72 chars)
- Explain WHY, not WHAT
- Reference issue numbers: Fixes #123
- Keep it professional
```

### Types
```
[FEATURE]  - New functionality
[FIX]      - Bug fix
[DOCS]     - Documentation updates
[STYLE]    - Code style/formatting
[REFACTOR] - Code restructuring
[PERF]     - Performance improvements
[TEST]     - Test additions/updates
```

### Examples
```
[FEATURE] Add Bluetooth HC-05 module support

[FIX] Prevent sensor interference with 50ms delays

[DOCS] Add detailed wiring diagram

[PERF] Optimize distance calculation by 15%
```

---

## 📄 Documentation Style

### README Updates
- Use clear headings
- Include code examples
- Add diagrams where helpful
- Keep sections organized

### New Tutorials
```markdown
# How to Add Bluetooth Control

## What You'll Learn
- Connect HC-05 module
- Receive commands
- Control robot movement

## Hardware Setup
[Include wiring diagram]

## Code Example
[Include well-commented code]

## Testing
[Describe how to test]

## Troubleshooting
[Common issues and fixes]
```

---

## 🔄 Pull Request Process

### Before Submission
- [ ] Code compiles without warnings
- [ ] Feature works as intended
- [ ] Comments are clear
- [ ] No unnecessary changes
- [ ] Commit messages are descriptive
- [ ] Updated relevant documentation

### PR Description Template
```markdown
## Description
Brief description of changes

## Type of Change
- [ ] Bug fix (non-breaking)
- [ ] New feature (non-breaking)
- [ ] Breaking change
- [ ] Documentation update

## Testing Done
- [ ] Arduino compilation successful
- [ ] Hardware testing completed
- [ ] Serial output verified

## Related Issues
Fixes #123

## Additional Notes
Any other relevant information
```

### Review Process
- Maintainer will review code
- May request changes
- Please respond promptly
- Once approved, PR will be merged

---

## ✅ Contributor Checklist

Before submitting a Pull Request:

```
Code Quality:
[ ] Code compiles without errors
[ ] Code follows style guidelines
[ ] Variable names are descriptive
[ ] Comments explain complex logic
[ ] No commented-out code remaining
[ ] No debug console.log() statements

Testing:
[ ] Tested on Arduino hardware
[ ] Feature works as intended
[ ] Doesn't break existing features
[ ] Serial Monitor output is useful
[ ] Edge cases considered

Documentation:
[ ] Updated README if needed
[ ] Added inline code comments
[ ] Provided clear commit messages
[ ] Included unit tests if applicable

Git:
[ ] Created feature branch
[ ] Committed with descriptive messages
[ ] No merge conflicts
[ ] All commits are logical
```

---

## 🏆 All Contributors

We recognize all contributions! Your name will be added to:
- [CONTRIBUTORS.md](CONTRIBUTORS.md)
- GitHub Contributors graph
- Project acknowledgments

---

## 💡 Ideas for Contributing

### Features We're Looking For

1. **Alternative Sensors**
   - LiDAR integration
   - Infrared distance sensors
   - Vision-based obstacle detection

2. **Control Methods**
   - Bluetooth remote control (HC-05)
   - WiFi control (future ESP8266 version)
   - Manual smartphone app control

3. **Displays**
   - LCD/OLED status display
   - Real-time sensor visualization
   - Navigation statistics

4. **Algorithms**
   - More efficient obstacle avoidance
   - Path memory and mapping
   - Swarm robotics coordination

5. **Hardware**
   - Different robot chassis support
   - Motor driver alternatives
   - Power management improvements

---

## ❓ Questions?

- Check [FAQs](FAQ.md)
- Read [Troubleshooting Guide](TROUBLESHOOTING.md)
- Open a [Discussion](../../discussions)
- Email: yoursefekryy@gmail.com

---

## 📜 Code of Conduct

This project adheres to the [Contributor Covenant](https://www.contributor-covenant.org).

By participating, you agree to:
- Be respectful and inclusive
- Welcome diverse perspectives
- Provide constructive feedback
- Keep discussions technical and helpful

---

## 🙏 Thank You!

Every contribution, big or small, helps make this project better. Thank you for helping! 

**Happy coding! 🚀**

---

*Remember: All contributions are made under the MIT License. By submitting code, you agree it will be distributed under this license.*

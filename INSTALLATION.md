# Installation Guide

Complete installation instructions for Hector Core Audio.

---

## 📋 Requirements

### Hardware
- ✅ M5Stack Core (ESP32-D0WDQ6-V3)
- ✅ V829 I2S MEMS Microphone
- ✅ 6 jumper wires (male-to-female)
- ✅ USB-C cable for programming

### Software
Choose one method:
- **Method 1**: [M5Burner](https://m5burner.m5stack.com/) (easiest)
- **Method 2**: [esptool.py](https://github.com/espressif/esptool) (command line)
- **Method 3**: [PlatformIO](https://platformio.org/) (build from source)

---

## 🔌 Step 1: Wiring

### Connection Table

| V829 Pin | Function | Connect To | M5Stack Core Pin |
|----------|----------|------------|------------------|
| SD | Serial Data | → | GPIO26 |
| WS | Word Select | → | GPIO16 |
| SCK | Serial Clock | → | GPIO17 |
| VDO | Power (3.3V) | → | 3V |
| GND | Ground | → | G |
| LR | Left/Right | → | GND |

### Wiring Diagram

```
    V829 Microphone              M5Stack Core
    ┌─────────────┐             ┌──────────────┐
    │             │             │              │
    │  SD   ──────┼────────────→│  GPIO26     │
    │  WS   ──────┼────────────→│  GPIO16     │
    │  SCK  ──────┼────────────→│  GPIO17     │
    │  VDO  ──────┼────────────→│  3V         │
    │  GND  ──────┼────────────→│  G          │
    │  LR   ──────┼────────────→│  GND        │
    │             │             │              │
    └─────────────┘             └──────────────┘
```

### ⚠️ Important Notes

- **DO NOT use GPIO25** - This is the speaker output!
- **Use GPIO26 for SD** - Not GPIO25 (common mistake)
- **Tie LR to GND** - For mono operation
- **Double-check connections** - Incorrect wiring can damage hardware
- **Use proper jumper wires** - Ensure solid connections

### Tips
- Label your wires with tape
- Use different colored wires for easier troubleshooting
- Test continuity with multimeter if available
- Take a photo of your wiring for reference

---

## 💾 Step 2: Flash Firmware

### Method 1: M5Burner (Recommended)

**For beginners and quick flashing**

1. **Download M5Burner**
   - Visit: https://m5burner.m5stack.com/
   - Download for your OS (Windows/Mac/Linux)
   - Install and launch

2. **Get the Binary**
   - Download from [releases/](releases/)
   - File: `HectorCoreAudio-v1.0-MERGED.bin`

3. **Connect M5Stack Core**
   - Plug USB-C cable into computer
   - Turn on M5Stack Core

4. **Flash in M5Burner**
   - Select "M5Stack Core" as device type
   - Click "Custom" or "Browse"
   - Select the downloaded .bin file
   - Click "Burn"
   - Wait for completion (30-60 seconds)

5. **Done!**
   - Disconnect USB
   - Power cycle the M5Stack Core
   - You should see the startup screen

### Method 2: esptool.py (Command Line)

**For advanced users who prefer command line**

1. **Install esptool**
   ```bash
   pip install esptool
   ```

2. **Find Serial Port**
   
   **Linux:**
   ```bash
   ls /dev/ttyUSB* /dev/ttyACM*
   # Usually /dev/ttyUSB0 or /dev/ttyACM0
   ```
   
   **macOS:**
   ```bash
   ls /dev/cu.*
   # Usually /dev/cu.usbserial-*
   ```
   
   **Windows:**
   ```
   Check Device Manager → Ports (COM & LPT)
   Usually COM3, COM4, etc.
   ```

3. **Flash the Binary**
   ```bash
   esptool.py --chip esp32 --port /dev/ttyUSB0 \
     --baud 921600 write_flash -z 0x0 \
     HectorCoreAudio-v1.0-MERGED.bin
   ```
   
   Replace `/dev/ttyUSB0` with your port.

4. **Verify**
   ```bash
   esptool.py --chip esp32 --port /dev/ttyUSB0 verify_flash \
     0x0 HectorCoreAudio-v1.0-MERGED.bin
   ```

### Method 3: PlatformIO (Build from Source)

**For developers who want to modify the code**

1. **Install PlatformIO**
   - Install [VS Code](https://code.visualstudio.com/)
   - Install [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode)

2. **Clone Repository**
   ```bash
   git clone https://github.com/coreymillia/HectorCoreAudio.git
   cd HectorCoreAudio
   ```

3. **Open in VS Code**
   - File → Open Folder
   - Select the cloned folder
   - PlatformIO will auto-detect the project

4. **Build**
   - Click PlatformIO icon in sidebar
   - Under "Project Tasks"
   - Click "Build"
   - Wait for compilation

5. **Upload**
   - Connect M5Stack Core via USB
   - Click "Upload" under Project Tasks
   - Wait for flash completion

6. **Monitor (Optional)**
   - Click "Monitor" to see serial output
   - Useful for debugging

---

## ✅ Step 3: Verification

### Power On Test

1. **Power on** the M5Stack Core
2. You should see:
   ```
   ESP32 Hector
   M5Stack Core + V829 Mic
   A:Style  B:Wave  C:Speed
   Real Sound Reactive!
   ```
3. After 3 seconds, waves should start animating

### Button Test

- **Press Button A** - Display style should change
- **Press Button B** - Wave pattern should change
- **Press Button C** - Speed should adjust
- **Hold Button C** - "AUDIO" should appear in red

### Microphone Test

1. **Hold Button C** for 1 second
2. Status bar shows "AUDIO" in red
3. Waves should freeze flat
4. **Clap your hands** near the microphone
5. Waves should burst into motion!
6. Stop making sound → waves freeze again

---

## 🐛 Troubleshooting

### Flash Failed

**Issue**: "Failed to connect to ESP32"

**Solutions:**
1. Hold the left button (BOOT) while connecting USB
2. Try different USB cable (some are charge-only)
3. Try different USB port
4. Install CH340/CP2102 drivers
5. Check Device Manager (Windows) for COM port

---

**Issue**: "Timeout waiting for packet header"

**Solutions:**
1. Press and hold BOOT button
2. Press RESET button (right side)
3. Release RESET, keep holding BOOT
4. Start flash, release BOOT when connecting

---

### Display Issues

**Issue**: Black screen after flash

**Solutions:**
1. Power cycle the device
2. Check LCD connection (if modular)
3. Reflash firmware
4. Try original M5Stack firmware to test LCD

---

**Issue**: Distorted display

**Solutions:**
1. Clean LCD contacts
2. Reseat LCD module
3. Check for physical damage

---

### Microphone Issues

**Issue**: No audio response in AUDIO mode

**Solutions:**
1. ✅ Verify wiring: SD→26, WS→16, SCK→17
2. ✅ Check power: VDO→3V
3. ✅ Confirm LR→GND
4. ✅ Check for loose connections
5. ✅ Try different jumper wires
6. ✅ Test with multimeter for continuity
7. ✅ Make louder sounds

---

**Issue**: Static noise from speaker

**Solutions:**
1. Should be fixed in firmware (GPIO25 disabled)
2. If present, reflash firmware
3. Check serial monitor for errors

---

**Issue**: Too sensitive / not sensitive

**Solutions:**
1. Sensitivity is optimized for most mics
2. To adjust, edit `src/main.cpp`:
   - Line ~300: `soundLevel * 3.0` (amplification)
   - Line ~315: `soundLevel < 0.01` (noise gate)
3. Rebuild and reflash

---

### Button Issues

**Issue**: Buttons not responding

**Solutions:**
1. Press firmly
2. Check battery level
3. Test with original M5Stack firmware
4. Clean button contacts

---

**Issue**: Can't enter AUDIO mode

**Solutions:**
1. Hold Button C for FULL 1 second
2. Watch for "AUDIO" on status bar
3. If using SOUND pattern, try different pattern first

---

### Performance Issues

**Issue**: Low FPS (< 30)

**Solutions:**
1. Use GRID display style (fastest)
2. Use SINE or FLAT pattern
3. Check power supply (use good USB adapter)
4. Reduce brightness

---

**Issue**: Waves stuttering

**Solutions:**
1. Normal for complex patterns (PLASMA, INTER)
2. Switch to simpler pattern
3. Use GRID style

---

## 📞 Getting Help

Still having issues?

1. **Check existing issues**: [GitHub Issues](https://github.com/coreymillia/HectorCoreAudio/issues)
2. **Ask for help**: [Discussions](https://github.com/coreymillia/HectorCoreAudio/discussions)
3. **Provide details**:
   - Hardware version
   - Wiring configuration
   - Error messages
   - Serial monitor output
   - Photos of setup

---

## 🎉 Success!

If everything works, you should have:
- ✅ Smooth wave animations
- ✅ Responsive buttons
- ✅ Working AUDIO mode
- ✅ Real-time sound reaction
- ✅ No speaker static

**Enjoy your audio visualizer!** 🎤🌊✨

---

## 📚 Next Steps

- Read the [User Guide](README.md#controls)
- Try all wave patterns
- Experiment with AUDIO mode
- Try playing music
- Share your setup!

---

**Need help?** Open an [issue](https://github.com/coreymillia/HectorCoreAudio/issues) or [discussion](https://github.com/coreymillia/HectorCoreAudio/discussions)!

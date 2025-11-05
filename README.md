# Hector Core Audio Visualizer v1.0

## 🎤 Real-Time I2S Microphone Audio Reactive 3D Wave Visualizer

**M5Stack Core + V829 I2S Microphone**

---

## 🚀 Quick Start

### What You Need:
- ✅ M5Stack Core (ESP32)
- ✅ V829 I2S MEMS Microphone
- ✅ Wires for connections
- ✅ M5Burner app (for flashing)

### Wiring:
```
V829 Mic Pin    →    M5Stack Core GPIO
────────────────────────────────────────
SD  (data)      →    GPIO26
WS  (word sel)  →    GPIO16
SCK (clock)     →    GPIO17
VDO (power)     →    3V
GND             →    G
LR  (L/R sel)   →    GND (for mono)
```

⚠️ **Critical:** GPIO25 is the speaker - DO NOT use it for microphone!

### Installation:
1. Download `HectorCoreAudio-v1.0-MERGED.bin`
2. Open M5Burner
3. Select M5Stack Core device
4. Flash the binary
5. Power on and enjoy!

---

## ✨ Features

### 🎵 Audio Reactive Mode
The star feature! **Hold Button C** to toggle AUDIO mode:
- **Normal Mode**: Waves animate continuously
- **AUDIO Mode**: Waves **freeze flat** when silent
- **Sound Detected**: Waves **explode into motion**
- Volume responsive - louder = bigger/faster waves!

### 🌊 10 Wave Patterns
All patterns work in both normal and AUDIO modes:

1. **SINE** - Classic sine wave ripples
2. **DRIP** - Water droplet effect
3. **FLAT** - Baseline reference
4. **TILT** - Animated tilting plane
5. **SOUND** - Always sound reactive
6. **SPIRAL** - Hypnotic vortex
7. **INTER** - Wave interference
8. **MOUNT** - Mountain terrain
9. **RIPPLE** - Multiple sources
10. **PLASMA** - Energy field

### 🎨 4 Display Styles

1. **GRID** - Wireframe mesh (fastest)
2. **DOTS** - Particle cloud (smooth)
3. **ZEBRA** - Horizontal stripes
4. **CHECK** - Checkerboard pattern

---

## 🎮 Controls

| Button | Action | Description |
|--------|--------|-------------|
| **Button A** | Quick Press | Cycle display styles |
| **Button B** | Quick Press | Cycle wave patterns |
| **Button C** | Quick Press | Adjust speed/amplitude |
| **Button C** | Hold 1 sec | **Toggle AUDIO Mode** |

---

## 🎯 Status Bar

```
FPS:45  Style:GRID  SINE  AUDIO!
 ▲       ▲          ▲      ▲
 │       │          │      └─ AUDIO mode active
 │       │          └─ Current wave pattern
 │       └─ Display style
 └─ Frame rate
```

- **S1.0** = Normal mode (speed indicator)
- **AUDIO** = Audio mode active (red)
- **AUDIO!** = Sound detected (red with !)

---

## 🎤 How to Use AUDIO Mode

### Step-by-Step:

1. **Press Button B** until you find a pattern you like
2. **Press Button A** to choose a display style
3. **Hold Button C** for 1 second
4. Status bar shows **"AUDIO"** in red
5. Waves **freeze** and go flat
6. **Make some noise!**
   - 👏 Clap your hands
   - 🗣️ Talk or sing
   - 🎵 Play music
   - 🥁 Tap on desk
7. Watch the waves **react in real-time!**
8. Silence = waves freeze again
9. **Hold Button C** again to return to normal mode

---

## 💡 Pro Tips

### Best Combinations:

**For Music Visualization:**
- **RIPPLE + GRID** = Classic audio visualizer
- **SPIRAL + DOTS** = Pulsing vortex
- **PLASMA + ZEBRA** = Energy stripes

**For Voice/Claps:**
- **DRIP + GRID** = Rhythmic droplets
- **SINE + DOTS** = Expanding particles
- **INTER + CHECK** = Complex patterns

### Audio Tips:
- 🎸 Bass and drums have the most impact
- 🎤 Clear sounds work better than background noise
- 🔊 Louder = faster/bigger animation
- 🎵 Rhythmic music creates pulsing patterns
- 📢 Hold mic close for best response

---

## 📊 Technical Specifications

### Hardware:
- **Platform**: M5Stack Core (ESP32-D0WDQ6-V3)
- **Display**: 320×240 pixels, 16-bit color
- **Microphone**: V829 I2S MEMS
- **Flash**: 4MB
- **RAM**: 320KB

### Audio Processing:
- **Sample Rate**: 44.1kHz (CD quality)
- **Bit Depth**: 16-bit
- **Channel**: Mono
- **Processing**: Real-time RMS power
- **DC Offset**: Removed
- **Noise Gate**: 1% threshold
- **Smoothing**: 80% filter

### Performance:
- **Grid Size**: 50×50 vertices
- **Frame Rate**: 30-60 FPS
- **Animation Delay**: 30ms
- **Memory**: 12% RAM (39KB), 33% Flash (434KB)
- **Response Time**: <50ms audio latency

---

## 🔧 Files Included

```
releases/
├── HectorCoreAudio-v1.0-MERGED.bin  (489KB - Flash this!)
├── m5burner_config.json             (M5Burner metadata)
└── README.md                        (This file)
```

### Binary Details:
- **Size**: 500,480 bytes
- **MD5**: c9284dfc9e79befbf373de1617891a23
- **Flash Address**: 0x0
- **Includes**: Bootloader + Partitions + App (merged)

---

## 🔌 Wiring Details

### Pin Functions:

| V829 Pin | Purpose | Connect To | Notes |
|----------|---------|------------|-------|
| SD | Serial Data | GPIO26 | Audio data stream |
| WS | Word Select | GPIO16 | Left/Right channel clock |
| SCK | Serial Clock | GPIO17 | Bit clock |
| VDO | Power | 3V | 3.3V power supply |
| GND | Ground | G | Common ground |
| LR | L/R Channel | GND | Tie to GND for mono |

### Important Notes:
- ⚠️ **DO NOT** use GPIO25 - it's the speaker output!
- ✅ Microphone is on GPIO26/16/17 (safe pins)
- ✅ Speaker is fully disabled in firmware
- ✅ No static noise from speaker

---

## 🌟 What Makes This Special

This isn't just an audio visualizer - it's an **interactive audio sculpture**:

### Normal Mode:
- Beautiful continuous 3D wave animations
- 10 different mathematical patterns
- 4 unique rendering styles
- Smooth 30-60 FPS performance

### AUDIO Mode:
- Waves become **completely still**
- Like a **sleeping surface**
- Waiting for sound...
- Then **explodes into life** with your voice/music!
- Returns to silence and freezes again
- Every pattern has unique audio character

It's mesmerizing to watch the frozen surface suddenly burst into animated waves when you clap or speak! 🎵✨

---

## 🎨 Pattern Descriptions

### SINE
Classic mathematical sine wave propagating from center. Smooth ripples.

### DRIP
Water droplet effect with timed drips. Great for rhythmic music.

### FLAT
Baseline flat grid. Best for testing or as reference.

### TILT
Animated tilting plane that sways. Interesting perspective shifts.

### SOUND
Always reacts to sound (even in normal mode). Double audio reactive!

### SPIRAL
Hypnotic rotating spiral vortex. Trippy with pulsing music.

### INTER
Multiple wave sources creating interference patterns. Complex beauty.

### MOUNT
Mountain range landscape that shifts. Great for ambient visualization.

### RIPPLE
Multiple ripple sources like raindrops on water. Organic feel.

### PLASMA
Energy field with plasma-like movement. Chaotic and energetic.

---

## 🐛 Troubleshooting

### No Audio Response
- ✅ Check wiring: SD→26, WS→16, SCK→17
- ✅ Verify power: VDO→3V
- ✅ Make sure you're in AUDIO mode (hold Button C)
- ✅ Try making louder sounds

### Static from Speaker
- ✅ Should be fixed - GPIO25 fully disabled
- ✅ If still present, reflash firmware

### Waves Not Freezing in AUDIO Mode
- ✅ Hold Button C for full 1 second
- ✅ Look for "AUDIO" in red on status bar
- ✅ Make sure it's not the SOUND pattern (always reactive)

### Too Sensitive / Not Sensitive Enough
- Sensitivity is hardcoded for good balance
- Can adjust in source code if needed
- Noise gate at 1%, amplification at 3x

---

## 📦 Flash Instructions

### Using M5Burner (Recommended):
1. Open M5Burner application
2. Select "M5Stack Core" device
3. Browse and select `HectorCoreAudio-v1.0-MERGED.bin`
4. Click "Burn"
5. Wait for completion
6. Power cycle your M5Stack Core

### Using esptool.py (Advanced):
```bash
esptool.py --chip esp32 --port /dev/ttyUSB0 \
  write_flash -z 0x0 HectorCoreAudio-v1.0-MERGED.bin
```

Replace `/dev/ttyUSB0` with your serial port.

---

## 🔄 Version History

### v1.0.0 (2024-11-04)
- ✅ Initial release
- ✅ I2S microphone support (V829)
- ✅ 10 wave patterns
- ✅ 4 display styles
- ✅ Audio toggle mode (hold Button C)
- ✅ Sound-only animation (freeze when silent)
- ✅ Volume-responsive scaling
- ✅ Speaker fully disabled (no static)
- ✅ Wiring: GPIO26/16/17
- ✅ Status bar indicators
- ✅ Smooth 30-60 FPS
- ✅ Real-time audio processing

---

## 🎯 Future Ideas

Potential features for future versions:
- FFT spectrum analysis
- Beat detection
- Multiple color schemes
- Save/load patterns
- WiFi audio streaming
- LED strip output sync

---

## 👨‍💻 Credits

**Developed by:** coreymillia + GitHub Copilot CLI  
**Based on:** ESP32-Hector by tobozo (MIT License)  
**Platform:** M5Stack Core (ESP32)  
**Date:** November 4, 2024

---

## 📄 License

MIT License - Free to use, modify, and distribute.

---

## 🙏 Acknowledgments

- Original Hector concept by tobozo
- M5Stack for the amazing hardware
- ESP32 community for I2S examples
- Everyone who tests and provides feedback!

---

## 🌐 Links

- **GitHub**: https://github.com/coreymillia/HectorCoreAudio
- **M5Stack**: https://m5stack.com
- **M5Burner**: https://m5burner.m5stack.com

---

**Version**: 1.0.0  
**Date**: November 4, 2024  
**Status**: ✅ Fully Tested & Working  
**File**: HectorCoreAudio-v1.0-MERGED.bin  
**Size**: 489KB  
**MD5**: c9284dfc9e79befbf373de1617891a23

---

🎤 **Enjoy your audio reactive visualizer!** 🌊✨

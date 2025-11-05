# Changelog

All notable changes to Hector Core Audio will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2024-11-04

### Added
- ✨ Initial release
- 🎤 Real I2S microphone support (V829 MEMS)
- 🌊 10 wave patterns (SINE, DRIP, FLAT, TILT, SOUND, SPIRAL, INTER, MOUNT, RIPPLE, PLASMA)
- 🎨 4 display styles (GRID, DOTS, ZEBRA, CHECKBOARD)
- 🔊 AUDIO mode toggle (hold Button C for 1 second)
- 📊 Sound-reactive animation (freeze when silent, animate with sound)
- 📈 Volume-responsive scaling (louder = bigger/faster waves)
- 🎮 Full button control (A=style, B=wave, C=speed/audio)
- 📺 Status bar with FPS, style, pattern, and audio indicators
- ⚡ Real-time audio processing with <50ms latency
- 🔇 Speaker fully disabled (no static noise)
- 📍 Safe GPIO pin configuration (26/16/17, avoiding speaker on GPIO25)
- 📊 44.1kHz CD quality audio sampling
- 🎯 RMS power calculation with DC offset removal
- 🔊 Noise gate (1% threshold) and smoothing (80% filter)
- ✨ Smooth 30-60 FPS rendering
- 📝 Comprehensive documentation
- 🔧 M5Burner-ready merged binary
- 🌐 Complete wiring diagrams

### Technical Details
- **Platform**: M5Stack Core (ESP32-D0WDQ6-V3)
- **Display**: 320×240 pixels, 16-bit RGB565
- **Grid**: 50×50 vertices
- **Memory**: 12% RAM (39KB), 33% Flash (434KB)
- **Audio**: I2S Master RX, 16-bit mono
- **Processing**: Real-time RMS power calculation
- **Response**: <50ms audio latency

### Known Issues
- None reported yet

---

## [Unreleased]

### Planned Features
- FFT spectrum analysis
- Beat detection
- Multiple color schemes
- Pattern presets
- WiFi audio streaming
- LED strip output sync
- Configuration save/load

---

## Version History Format

### [Version] - YYYY-MM-DD

#### Added
- New features

#### Changed
- Changes to existing features

#### Deprecated
- Features that will be removed

#### Removed
- Removed features

#### Fixed
- Bug fixes

#### Security
- Security patches

---

**Legend:**
- ✨ New Feature
- 🐛 Bug Fix
- 🔧 Improvement
- 📝 Documentation
- ⚡ Performance
- 🔒 Security

---

[1.0.0]: https://github.com/coreymillia/HectorCoreAudio/releases/tag/v1.0.0

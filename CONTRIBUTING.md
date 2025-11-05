# Contributing to Hector Core Audio

First off, thank you for considering contributing to Hector Core Audio! 🎉

## How Can I Contribute?

### 🐛 Reporting Bugs

Before creating bug reports, please check existing issues. When creating a bug report, include:

- **Clear title** - Brief description of the issue
- **Description** - Detailed explanation of the problem
- **Steps to reproduce** - How to trigger the bug
- **Expected behavior** - What should happen
- **Actual behavior** - What actually happens
- **Hardware** - M5Stack Core version, microphone model
- **Wiring** - Pin connections used
- **Software** - PlatformIO version, Arduino framework version
- **Logs** - Serial monitor output if applicable

### 💡 Suggesting Enhancements

Enhancement suggestions are welcome! Please include:

- **Use case** - Why is this enhancement useful?
- **Description** - Clear explanation of the feature
- **Examples** - How would it work?
- **Alternatives** - Any alternative solutions considered?

### 🔧 Pull Requests

1. **Fork** the repository
2. **Create a branch** from `main`:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. **Make your changes**
4. **Test thoroughly**
5. **Commit** with clear messages:
   ```bash
   git commit -m "Add feature: brief description"
   ```
6. **Push** to your fork:
   ```bash
   git push origin feature/your-feature-name
   ```
7. **Open a Pull Request**

### Code Style

- Use descriptive variable names
- Comment complex algorithms
- Keep functions focused and small
- Follow existing code structure
- Test on actual hardware before submitting

### Testing

Before submitting:
- ✅ Code compiles without errors
- ✅ Flashes successfully to M5Stack Core
- ✅ All 10 wave patterns work
- ✅ All 4 display styles work
- ✅ AUDIO mode toggles correctly
- ✅ Microphone responds to sound
- ✅ No speaker static
- ✅ Buttons respond properly

## Development Setup

1. Install [PlatformIO](https://platformio.org/)
2. Clone your fork
3. Open in VS Code with PlatformIO extension
4. Build: `pio run`
5. Upload: `pio run --target upload`
6. Monitor: `pio device monitor`

## Project Structure

```
src/
  main.cpp              # Main application code
platformio.ini          # Build configuration
releases/               # Pre-built binaries
CORRECT_WIRING.txt      # Wiring reference
```

## Areas for Contribution

### High Priority
- [ ] FFT spectrum analysis
- [ ] Beat detection algorithm
- [ ] Color scheme selection
- [ ] Performance optimization

### Medium Priority
- [ ] Additional wave patterns
- [ ] New display styles
- [ ] Pattern presets
- [ ] Configuration saving

### Documentation
- [ ] Video tutorials
- [ ] Wiring diagrams
- [ ] Screenshots of all patterns
- [ ] Troubleshooting guide expansion

## Community

- Be respectful and constructive
- Help others in issues and discussions
- Share your creations and modifications
- Provide feedback on pull requests

## Questions?

Open a [Discussion](https://github.com/coreymillia/HectorCoreAudio/discussions) or [Issue](https://github.com/coreymillia/HectorCoreAudio/issues).

Thank you for contributing! 🎤🌊✨

/*
  ESP32-Hector Interactive for M5Stack Core
  
  Original ESP32-Hector is placed under the MIT license
  Copyleft (c+) 2020 tobozo 
  M5Stack Core Interactive adaptation 2024
  
  Features:
  - 10 wave patterns (button controlled)
  - 4 display styles
  - Button controls:
    * Button A - Cycle display styles
    * Button B - Cycle wave patterns
    * Button C - Adjust animation speed
  
  Note: This version works without IMU or microphone
  Button-controlled parameters simulate motion/sound effects
*/

#include <M5Stack.h>
#include <math.h>
#include <driver/i2s.h>

// Remove conflicting definitions
#ifdef PI
#undef PI
#endif
#ifdef TWO_PI
#undef TWO_PI
#endif

#define PI 3.14159265359
#define TWO_PI 6.28318530718

float romsin(float x) { return sin(x); }
float romcos(float x) { return cos(x); }
float romsqrt(float x) { return sqrt(x); }
float romlog(float x) { return log(x); }
float rompow(float x) { return x * x; }

// Scaled up for M5Stack Core's display (320x240)
#define SIZE 100
#define STEP 2
#define GRID_SIZE (SIZE/STEP)

// 3D animation parameters
static float size = SIZE;
static float step = STEP * 1.2;
static float doublestep = STEP * 2;
static float speed = 0.15;
static float tsize = 0.85 * size;
static float halfsize = size * 0.5;
static float zoom = 1.33;
static float k = 0;
static float romcosav, romsinav, romcosah, romsinah;

static int num = GRID_SIZE;
static int fps = 0;

static uint16_t screenWidth = 320;
static uint16_t screenHeight = 200; // Leave room for status bar
static uint16_t screenHalfWidth = screenWidth / 2;
static uint16_t screenHalfHeight = screenHeight / 2;

static uint8_t maxrangecolor = 255;
static uint8_t minrangecolor = 0;
static uint8_t green, red, blue;

static unsigned long framecount = 0;
static uint32_t fstart = 0;

bool paused = false;

struct Coords {
  int16_t x = -1;
  int16_t y = -1;
  uint16_t color = 0;
};

static Coords HectorGrid[GRID_SIZE + 1][GRID_SIZE + 1];

enum DisplayStyle {
  DISPLAY_GRID,
  DISPLAY_DOTS,
  DISPLAY_ZEBRA,
  DISPLAY_CHECKBOARD
};

enum WaveStyle {
  DRIP_WAVE,
  SIN_WAVE,
  FLAT_GRID,
  TILT_REACTIVE,
  SOUND_REACTIVE,
  SPIRAL_WAVE,
  INTERFERENCE,
  MOUNTAIN_RANGE,
  RIPPLE_TANK,
  PLASMA_FIELD
};

WaveStyle waveStyle = SIN_WAVE;
WaveStyle oldWaveStyle = FLAT_GRID;
DisplayStyle displayStyle = DISPLAY_GRID;

// Manual control variables (simulated sensors)
float manual_tiltX = 0;  // Controlled by animation
float manual_tiltY = 0;  // Controlled by animation
float manual_amplitude = 0.5; // Button C adjusts this
float animationSpeed = 1.0;   // Speed multiplier

// I2S Microphone Configuration for V829 - SAFE PINS!
// GPIO25 is SPEAKER - DO NOT USE!
#define I2S_SAMPLE_RATE 44100
#define I2S_SAMPLE_BITS 16
#define I2S_READ_LEN 512
#define I2S_MIC_SERIAL_DATA_PIN 26    // SD - You have this connected
#define I2S_MIC_WORD_SELECT_PIN 16    // WS - Safe pin
#define I2S_MIC_SERIAL_CLOCK_PIN 17   // SCK - Safe pin

// Sound variables
float soundLevel = 0;
float soundPower = 0;
unsigned long lastSoundRead = 0;
bool globalSoundReactive = false;  // Toggle to make ALL waves react to sound

// Function declarations
void setupScale();
void resetCoords();
void drawPath(int scan_y);
void project(float x, float y, float z, int scan_x, int scan_y);
void checkButtons();
void updateManualControls();
void initI2S();
void updateSound();

// Function pointer to wave function
float (*surfaceFunction)(float x, float y, float k);

// f(x,y) equation for sin wave
float sinwave(float x, float y, float k) {
  float r = 0.001 * (rompow(x) + rompow(y));
  float wave = 100 * romcos(-k + r) / (2 + r);
  if (globalSoundReactive) {
    // In AUDIO mode, scale entirely by sound
    wave *= soundLevel * 3.0; // No sound = flat!
  }
  return wave;
}

// f(x,y) equation for water drip wave
float dripwave(float x, float y, float k) {
  float r = 1.5 * romsqrt(rompow(x) + rompow(y));
  const float amplitude = 2.5;
  const float a = 200.0;
  const float b = (amplitude - fmod(k / 3, amplitude)) - amplitude / 2;
  float wave = (a / (1 + r)) * romcos((b / romlog(r + 2)) * r);
  if (globalSoundReactive) {
    wave *= soundLevel * 3.0; // No sound = flat!
  }
  return wave;
}

// f(x,y) equation for flat grid
float flatgrid(float x, float y, float k) {
  return 0;
}

// f(x,y) equation for tilt-reactive surface (button animated)
float tiltwave(float x, float y, float k) {
  float tiltX = manual_tiltX * 20;
  float tiltY = manual_tiltY * 20;
  float baseHeight = (x * tiltX + y * tiltY) * 0.5;
  
  float gyroEffect = romsin(k * 0.5) * 10;
  float r = romsqrt(rompow(x) + rompow(y)) * 0.1;
  float ripple = gyroEffect * romcos(k + r) * 0.3;
  
  float wave = baseHeight + ripple;
  if (globalSoundReactive) {
    wave *= soundLevel * 3.0; // No sound = flat!
  }
  return wave;
}

// f(x,y) equation for sound-reactive surface (real microphone!)
float soundwave(float x, float y, float k) {
  // Use real sound level from microphone
  if (soundLevel < 0.01) {
    return 0;
  }
  
  float r = romsqrt(rompow(x) + rompow(y)) * 0.1;
  float soundAmplitude = soundLevel * 100; // Increased for larger display
  
  float wave = soundAmplitude * romcos(-k * 2 + r * 3);
  
  if (soundLevel > 0.1) {
    wave += soundAmplitude * 0.3 * romcos(-k * 3 + r * 2);
  }
  
  return wave / (1 + r * 0.05);
}

// Spiral wave pattern
float spiralwave(float x, float y, float k) {
  float r = romsqrt(rompow(x) + rompow(y));
  float theta = atan2(y, x);
  float spiral = romsin(theta * 3 + r * 0.2 - k * 2) * 50;
  float wave = spiral / (1 + r * 0.1);
  if (globalSoundReactive) wave *= soundLevel * 3.0;
  return wave;
}

// Interference pattern
float interferencewave(float x, float y, float k) {
  float wave1 = romsin(romsqrt(rompow(x + 30) + rompow(y + 30)) * 0.3 - k) * 40;
  float wave2 = romsin(romsqrt(rompow(x - 30) + rompow(y - 30)) * 0.3 - k * 1.2) * 40;
  float wave3 = romsin(romsqrt(rompow(x) + rompow(y + 40)) * 0.25 - k * 0.8) * 35;
  float wave = (wave1 + wave2 + wave3) * 0.6;
  if (globalSoundReactive) wave *= soundLevel * 3.0;
  return wave;
}

// Mountain range landscape
float mountainwave(float x, float y, float k) {
  float mountain1 = 60 * romcos((x + k * 5) * 0.1) * romcos(y * 0.15);
  float mountain2 = 40 * romsin((x - k * 3) * 0.08) * romsin((y + 10) * 0.12);
  float noise = 15 * romsin(x * 0.3 + k) * romcos(y * 0.25 + k * 0.7);
  float wave = mountain1 + mountain2 + noise;
  if (globalSoundReactive) {
    wave *= soundLevel * 3.0; // No sound = flat!
  }
  return wave;
}

// Ripple tank (multiple sources)
float ripplewave(float x, float y, float k) {
  float r1 = romsqrt(rompow(x + 25) + rompow(y + 15));
  float r2 = romsqrt(rompow(x - 30) + rompow(y - 25));
  float r3 = romsqrt(rompow(x - 15) + rompow(y + 35));
  
  float ripple1 = 50 * romcos(-k * 2 + r1 * 0.3) / (1 + r1 * 0.1);
  float ripple2 = 40 * romcos(-k * 2.5 + r2 * 0.28) / (1 + r2 * 0.12);
  float ripple3 = 35 * romcos(-k * 1.8 + r3 * 0.35) / (1 + r3 * 0.08);
  
  float wave = ripple1 + ripple2 + ripple3;
  if (globalSoundReactive) wave *= soundLevel * 3.0;
  return wave;
}

// Plasma field energy
float plasmawave(float x, float y, float k) {
  float plasma1 = romsin(x * 0.2 + k) + romcos(y * 0.25 + k * 1.3);
  float plasma2 = romsin((x + y) * 0.15 + k * 0.8) + romcos((x - y) * 0.18 + k * 1.1);
  float plasma3 = romsin(romsqrt(x * x + y * y) * 0.1 + k * 0.6);
  
  float wave = (plasma1 + plasma2 + plasma3) * 25;
  if (globalSoundReactive) wave *= soundLevel * 3.0;
  return wave;
}

// Update manual control animations (simulates sensors)
void updateManualControls() {
  // Animate tilt values smoothly
  manual_tiltX = romsin(k * 0.2) * 0.5;
  manual_tiltY = romcos(k * 0.15) * 0.5;
}

// Initialize I2S for V829 microphone
void initI2S() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = I2S_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S_MSB,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };
  
  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_MIC_SERIAL_CLOCK_PIN,   // SCK - GPIO2
    .ws_io_num = I2S_MIC_WORD_SELECT_PIN,     // WS - GPIO1
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_MIC_SERIAL_DATA_PIN    // SD - GPIO25
  };
  
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  i2s_set_clk(I2S_NUM_0, I2S_SAMPLE_RATE, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_MONO);
  
  Serial.println("I2S Microphone initialized on GPIO26(SD), GPIO16(WS), GPIO17(SCK)");
}

// Update sound level from I2S microphone
void updateSound() {
  if (millis() - lastSoundRead > 50) {
    lastSoundRead = millis();
    
    // Read I2S audio data
    int16_t i2s_data[I2S_READ_LEN];
    size_t bytes_read;
    
    esp_err_t result = i2s_read(I2S_NUM_0, (char*)i2s_data, I2S_READ_LEN * sizeof(int16_t), &bytes_read, portMAX_DELAY);
    
    if (result == ESP_OK && bytes_read > 0) {
      int samples_read = bytes_read / sizeof(int16_t);
      
      // Calculate DC offset
      int32_t dc_offset = 0;
      for (int i = 0; i < samples_read; i++) {
        dc_offset += i2s_data[i];
      }
      dc_offset /= samples_read;
      
      // Calculate RMS power
      float power = 0;
      for (int i = 0; i < samples_read; i++) {
        int32_t sample = i2s_data[i] - dc_offset;
        power += (float)(sample * sample);
      }
      
      if (samples_read > 0) {
        soundPower = sqrt(power / samples_read);
        
        // Convert to normalized level (0.0 to 1.0)
        soundLevel = soundPower / 32768.0;
        
        // Apply noise gate
        if (soundLevel < 0.01) {
          soundLevel = 0;
        }
        
        // Apply smoothing
        static float smoothSound = 0;
        smoothSound = smoothSound * 0.8 + soundLevel * 0.2;
        soundLevel = smoothSound;
        
        // Scale for better visual effect
        soundLevel = min(0.8f, soundLevel * 3.0f);
      }
    }
  }
}

void resetCoords() {
  for (uint16_t x = 0; x < GRID_SIZE + 1; x++) {
    for (uint16_t y = 0; y < GRID_SIZE + 1; y++) {
      HectorGrid[x][y].x = -1;
      HectorGrid[x][y].y = -1;
      HectorGrid[x][y].color = 0;
    }
  }
}

void setupScale() {
  num = GRID_SIZE;
  doublestep = step * 2;
  speed = 0.15;
  tsize = 0.85 * size;
  halfsize = size * 0.5;
  zoom = 1.33;
  resetCoords();
}

// projection
void project(float x, float y, float z, int scan_x, int scan_y) {
  if (scan_x >= GRID_SIZE + 1 || scan_y >= GRID_SIZE + 1) return;
  
  float x1 = x * romcosah - y * romsinah;
  float y1 = x * romsinah + y * romcosah;
  float z2 = z * romcosav - x1 * romsinav;
  if ((tsize - x1) == 0) return;
  float s = size / (tsize - x1);
  HectorGrid[scan_x][scan_y].x = screenHalfWidth - (zoom * (y1 * s));
  HectorGrid[scan_x][scan_y].y = screenHalfHeight - (zoom * (z2 * s));
}

void drawPath(int scan_y) {
  if (scan_y == 0) return;
  
  for (int pathindex = 1; pathindex < num && pathindex < GRID_SIZE; pathindex++) {
    if (scan_y >= GRID_SIZE) break;
    
    int16_t x0 = HectorGrid[pathindex-1][scan_y].x;
    int16_t y0 = HectorGrid[pathindex-1][scan_y].y;
    int16_t x1 = HectorGrid[pathindex][scan_y].x;
    int16_t y1 = HectorGrid[pathindex][scan_y].y;
    int16_t x2 = HectorGrid[pathindex][scan_y-1].x;
    int16_t y2 = HectorGrid[pathindex][scan_y-1].y;
    
    uint16_t color = HectorGrid[pathindex][scan_y].color;
    
    if (color == 0 || x1 < 0 || y1 < 0) continue;
    
    // Draw based on display style with proper coordinate bounds checking
    switch (displayStyle) {
      case DISPLAY_GRID:
        // Always draw grid lines
        if (x0 >= 0 && y0 >= 0) {
          M5.Lcd.drawLine(constrain(x0, 0, 319), constrain(y0 + 20, 20, 219), 
                         constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), color);
        }
        if (x2 >= 0 && y2 >= 0) {
          M5.Lcd.drawLine(constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), 
                         constrain(x2, 0, 319), constrain(y2 + 20, 20, 219), color);
        }
        break;
        
      case DISPLAY_DOTS:
        // Draw just the vertices as dots - minimal redraw, very fast!
        if (x1 >= 0 && y1 >= 0) {
          // Draw a small circle at each vertex
          int dotSize = 3;
          M5.Lcd.fillCircle(constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), dotSize, color);
        }
        break;
        
      case DISPLAY_ZEBRA:
        // Original's zebra pattern: alternating lines
        if (scan_y % 2 == 1 - pathindex % 2) continue;
        
        if (x0 >= 0 && y0 >= 0) {
          M5.Lcd.drawLine(constrain(x0, 0, 319), constrain(y0 + 20, 20, 219), 
                         constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), color);
        }
        if (x2 >= 0 && y2 >= 0) {
          M5.Lcd.drawLine(constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), 
                         constrain(x2, 0, 319), constrain(y2 + 20, 20, 219), color);
        }
        break;
        
      case DISPLAY_CHECKBOARD:
        // Smaller checkerboard pattern: mod 2 for tighter squares
        if ((pathindex + scan_y) % 2 == 0) {
          // Render this section as filled triangles
          if (pathindex >= STEP) {
            int16_t x3 = HectorGrid[pathindex-STEP][scan_y].x;
            int16_t y3 = HectorGrid[pathindex-STEP][scan_y].y;
            int16_t x4 = HectorGrid[pathindex-STEP][scan_y-1].x;
            int16_t y4 = HectorGrid[pathindex-STEP][scan_y-1].y;
            
            if (x3 >= 0 && y3 >= 0 && x4 >= 0 && y4 >= 0) {
              M5.Lcd.fillTriangle(
                constrain(x3, 0, 319), constrain(y3 + 20, 20, 219),
                constrain(x1, 0, 319), constrain(y1 + 20, 20, 219), 
                constrain(x2, 0, 319), constrain(y2 + 20, 20, 219), color);
              M5.Lcd.fillTriangle(
                constrain(x3, 0, 319), constrain(y3 + 20, 20, 219),
                constrain(x2, 0, 319), constrain(y2 + 20, 20, 219),
                constrain(x4, 0, 319), constrain(y4 + 20, 20, 219), color);
            }
          }
        }
        break;
    }
  }
}

void sinLoop() {
  if (paused) return;

  // In AUDIO mode, only advance time when there's sound
  if (globalSoundReactive) {
    if (soundLevel > 0.02) {
      k += speed * animationSpeed * soundLevel * 3.0; // Speed scales with volume
    }
    // Don't advance k if no sound - stays frozen!
  } else {
    k += speed * animationSpeed; // Normal continuous animation
  }
  
  // Update sensors
  updateManualControls();  // For tilt animation
  updateSound();           // Real microphone!

  setupScale();

  // Use animated camera angle
  float ah = romsin(k * 0.1) * 0.5;
  float av = romcos(k * 0.08) * 0.3;

  romcosav = romcos(av);
  romsinav = romsin(av);
  romcosah = romcos(ah);
  romsinah = romsin(ah);

  M5.Lcd.fillRect(0, 20, 320, 200, BLACK);

  int scan_y = 0;

  for (float x = halfsize; x >= -halfsize; x -= doublestep) {
    blue = map(x, -halfsize, halfsize, minrangecolor, maxrangecolor);

    int scan_x = 0;

    for (float y = -halfsize; y <= halfsize; y += step) {
      if (scan_x >= GRID_SIZE || scan_y >= GRID_SIZE) break;

      float z = surfaceFunction(x, y, k);
      green = map(y, -halfsize, halfsize, minrangecolor, maxrangecolor);
      // Reduced brightness variation to minimize pulsing effect
      float brightnessfactor = float(map(int(z), -80, 80, 90, 60)) / 100.0;
      red = maxrangecolor - (green - minrangecolor);
      green *= brightnessfactor;
      red *= brightnessfactor;
      blue *= brightnessfactor;

      HectorGrid[scan_x][scan_y].color = M5.Lcd.color565(red, green, blue);
      project(x, y, z * 1.2, scan_x, scan_y);
      scan_x++;
    }
    
    drawPath(scan_y);
    scan_y++;
  }

  // FPS display
  unsigned long nowmillis = millis();
  if (nowmillis - fstart >= 1000) {
    fps = (framecount * 1000) / (nowmillis - fstart);
    fstart = nowmillis;
    framecount = 0;
  } else {
    framecount++;
  }
  
  // Status bar at top
  M5.Lcd.fillRect(0, 0, 320, 20, BLACK);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(5, 5);
  M5.Lcd.printf("FPS:%2d", fps);
  
  // Display style indicator
  M5.Lcd.setCursor(75, 5);
  const char* styleNames[] = {"GRID", "DOTS", "ZEBRA", "CHECK"};
  M5.Lcd.printf("Style:%s", styleNames[displayStyle]);
  
  // Wave type indicator
  M5.Lcd.setCursor(200, 5);
  M5.Lcd.setTextColor(GREEN);
  switch(waveStyle) {
    case FLAT_GRID: M5.Lcd.printf("FLAT"); break;
    case TILT_REACTIVE: M5.Lcd.printf("TILT"); break;
    case SOUND_REACTIVE: 
      M5.Lcd.printf("SOUND");
      // Show sound indicator when sound detected
      if (soundLevel > 0.05) {
        M5.Lcd.setTextColor(RED);
        M5.Lcd.printf("*");
      }
      break;
    case SPIRAL_WAVE: M5.Lcd.printf("SPIRAL"); break;
    case INTERFERENCE: M5.Lcd.printf("INTER"); break;
    case MOUNTAIN_RANGE: M5.Lcd.printf("MOUNT"); break;
    case RIPPLE_TANK: M5.Lcd.printf("RIPPLE"); break;
    case PLASMA_FIELD: M5.Lcd.printf("PLASMA"); break;
    case SIN_WAVE: M5.Lcd.printf("SINE"); break;
    case DRIP_WAVE: M5.Lcd.printf("DRIP"); break;
  }
  
  // Speed/Amplitude indicator OR Sound Reactive indicator
  M5.Lcd.setCursor(245, 5);
  if (globalSoundReactive) {
    M5.Lcd.setTextColor(RED);
    M5.Lcd.printf("AUDIO");
    if (soundLevel > 0.05) {
      M5.Lcd.printf("!");
    }
  } else {
    M5.Lcd.setTextColor(YELLOW);
    M5.Lcd.printf("S%.1f", animationSpeed);
  }
  
  // Paused indicator
  if (paused) {
    M5.Lcd.setCursor(295, 5);
    M5.Lcd.setTextColor(RED);
    M5.Lcd.printf("||");
  }
}

void checkButtons() {
  M5.update();
  
  // Button A - Cycle through display styles
  if (M5.BtnA.wasPressed()) {
    switch (displayStyle) {
      case DISPLAY_GRID: displayStyle = DISPLAY_DOTS; break;
      case DISPLAY_DOTS: displayStyle = DISPLAY_ZEBRA; break;
      case DISPLAY_ZEBRA: displayStyle = DISPLAY_CHECKBOARD; break;
      case DISPLAY_CHECKBOARD: displayStyle = DISPLAY_GRID; break;
    }
  }
  
  // Button B - Cycle through wave types
  if (M5.BtnB.wasPressed()) {
    switch (waveStyle) {
      case FLAT_GRID: 
        waveStyle = TILT_REACTIVE;
        surfaceFunction = &tiltwave;
        break;
      case TILT_REACTIVE: 
        waveStyle = SOUND_REACTIVE;
        surfaceFunction = &soundwave;
        break;
      case SOUND_REACTIVE: 
        waveStyle = SPIRAL_WAVE;
        surfaceFunction = &spiralwave;
        break;
      case SPIRAL_WAVE:
        waveStyle = INTERFERENCE;
        surfaceFunction = &interferencewave;
        break;
      case INTERFERENCE:
        waveStyle = MOUNTAIN_RANGE;
        surfaceFunction = &mountainwave;
        break;
      case MOUNTAIN_RANGE:
        waveStyle = RIPPLE_TANK;
        surfaceFunction = &ripplewave;
        break;
      case RIPPLE_TANK:
        waveStyle = PLASMA_FIELD;
        surfaceFunction = &plasmawave;
        break;
      case PLASMA_FIELD:
        waveStyle = SIN_WAVE;
        size = SIZE;
        step = STEP * 1.5;
        setupScale();
        surfaceFunction = &sinwave;
        break;
      case SIN_WAVE: 
        waveStyle = DRIP_WAVE;
        setupScale();
        surfaceFunction = &dripwave;
        break;
      case DRIP_WAVE: 
        waveStyle = FLAT_GRID;
        surfaceFunction = &flatgrid;
        break;
    }
    oldWaveStyle = waveStyle;
  }
  
  // Button C - Adjust speed/amplitude (quick press)
  if (M5.BtnC.wasPressed()) {
    // Cycle through speed/amplitude presets
    manual_amplitude += 0.25;
    if (manual_amplitude > 1.0) {
      manual_amplitude = 0.25;
      animationSpeed += 0.5;
      if (animationSpeed > 2.0) {
        animationSpeed = 0.5;
      }
    }
  }
  
  // Button C held - Toggle Global Sound Reactive Mode!
  if (M5.BtnC.pressedFor(1000)) {
    static bool wasHeld = false;
    if (!wasHeld) {
      globalSoundReactive = !globalSoundReactive;
      wasHeld = true;
      delay(200); // Debounce
    }
  } else {
    static bool wasHeld = false;
    wasHeld = false;
  }
}

void setup() {
  M5.begin();
  
  // Mute speaker to be safe
  M5.Speaker.setVolume(0);
  
  // Initialize I2S microphone on safe pins (GPIO32/33/26)
  initI2S();
  
  // Set up display
  M5.Lcd.setBrightness(128);
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(2);
  
  // Splash screen
  M5.Lcd.setCursor(80, 80);
  M5.Lcd.println("ESP32 Hector");
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(40, 120);
  M5.Lcd.println("M5Stack Core + V829 Mic");
  M5.Lcd.setCursor(30, 140);
  M5.Lcd.println("A:Style  B:Wave  C:Speed");
  M5.Lcd.setCursor(50, 160);
  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.println("Real Sound Reactive!");
  
  delay(3000);

  surfaceFunction = &sinwave;
  setupScale();

  fstart = millis() - 1;

  M5.Lcd.fillScreen(BLACK);

  Serial.begin(115200);
  Serial.println("Hector M5Stack Core Button-Controlled initialized");
}

void loop() {
  checkButtons();
  sinLoop();
  
  delay(30); // Increased from 10 to reduce strobe effect
}

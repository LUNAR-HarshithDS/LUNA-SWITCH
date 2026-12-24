/*
 * Luna_Board firmware (STM32WB5MMG, U6)
 * Cortex-M4 runs HE matrix scan, WS2812B RGB, and EMR digitizer.
 * BLE HID is dispatched over IPCC to the M0+ radio core (not yet wired up in this build).
 */

#include <Arduino.h>
#include <Wire.h>
#include <Keyboard.h>
#include <FastLED.h>
#include "luna_hardware_map.h"

bool g_bleMode = false;

static inline void bleSendPacket(uint8_t cmd, uint8_t arg) {
  // TODO: forward to STM32CubeWB IPCC HOGP service once M0+ wireless stack is flashed
  (void)cmd;
  (void)arg;
}

CRGB leds[NUM_LEDS_TOTAL];

enum RgbMode : uint8_t {
  RGB_ANALOG_DEPTH = 0,
  RGB_RAINBOW_WAVE,
  RGB_WHITE_CONTOUR,
  RGB_BREATHING,
  RGB_OFF,
  RGB_MODE_COUNT
};

enum AppContext : uint8_t {
  CTX_TEXT = 0,
  CTX_CODE,
  CTX_DRAW,
  CTX_BROWSER,
  CTX_COUNT
};

struct KeyRuntime {
  uint16_t restAdc;
  uint16_t maxDeltaAdc;
  float    filteredDelta;
  float    travelMm;
  float    peakMm;
  float    valleyMm;
  bool     pressed;
  bool     hidSent;
  uint32_t pressTimeMs;
};

KeyRuntime keys[NUM_KEYS];

float      g_actuationMm   = 1.80f;
float      g_hysteresisMm  = 0.15f;
float      g_rtPressMm     = 0.15f;
float      g_rtReleaseMm   = 0.15f;
bool       g_rapidTrigger  = true;
bool       g_socdSnapTap   = true;
bool       g_fnHeld        = false;
RgbMode    g_rgbMode       = RGB_ANALOG_DEPTH;
uint8_t    g_rgbBrightness = 160;
AppContext g_activeContext = CTX_TEXT;

// Non-blocking debounce state for SW_REW, SW_PLAY, SW_FWD (25 ms)
constexpr uint32_t MEDIA_DEBOUNCE_MS = 25;
bool     g_mediaRaw[3]      = {false, false, false};
bool     g_mediaStable[3]   = {false, false, false};
uint32_t g_mediaChangeMs[3] = {0, 0, 0};

// RV1 wiper smoothing state
float    g_volFilt     = 0.0f;
uint8_t  g_lastVolPct  = 0;

uint32_t g_lastRgbMs    = 0;
uint32_t g_lastTabletMs = 0;
uint32_t g_lastLcdMs    = 0;
uint8_t  g_rgbHue       = 0;

// Fixed buffer instead of String to avoid heap fragmentation
char     g_serialBuf[48];
uint8_t  g_serialLen = 0;

static constexpr uint8_t LCD_I2C_ADDR = 0x3C;

static constexpr float    TAB_PHYS_W_MM   = 318.0f;
static constexpr float    TAB_PHYS_H_MM   = 178.875f; // 16:9
static constexpr uint8_t  TAB_NX_COILS    = 64;
static constexpr uint8_t  TAB_NY_COILS    = 38;
static constexpr float    TAB_X_PITCH_MM  = TAB_PHYS_W_MM / TAB_NX_COILS;
static constexpr float    TAB_Y_PITCH_MM  = TAB_PHYS_H_MM / TAB_NY_COILS;
static constexpr uint16_t TAB_LOGICAL_MAX = 16383;

enum TabAlign : uint8_t { TAB_ALIGN_CENTER = 0, TAB_ALIGN_LEFT, TAB_ALIGN_RIGHT };

struct TabletScreenMap {
  uint16_t screenW = 1920;
  uint16_t screenH = 1080;
  float    scale   = 1.00f;
  TabAlign align   = TAB_ALIGN_CENTER;
  float    xMinMm  = 0.00f;
  float    xMaxMm  = TAB_PHYS_W_MM;
  float    yMinMm  = 0.00f;
  float    yMaxMm  = TAB_PHYS_H_MM;
  float    filtX   = 0.0f;
  float    filtY   = 0.0f;
  bool     inHover = false;
};

TabletScreenMap g_tabMap;

static inline void selectMux(uint8_t ch) {
  digitalWrite(PIN_SEL[0], (ch >> 0) & 1);
  digitalWrite(PIN_SEL[1], (ch >> 1) & 1);
  digitalWrite(PIN_SEL[2], (ch >> 2) & 1);
  digitalWrite(PIN_SEL[3], (ch >> 3) & 1);
  delayMicroseconds(2); // CD74HC4067 + muxed ADC sample-cap settle
}

void recomputeTabletScreenMapping() {
  float rScreen = (float)g_tabMap.screenW / max(1.0f, (float)g_tabMap.screenH);
  float rTab    = TAB_PHYS_W_MM / TAB_PHYS_H_MM;

  float effW, effH;
  if (rScreen >= rTab) {
    effW = TAB_PHYS_W_MM * g_tabMap.scale;
    effH = effW / rScreen;
  } else {
    effH = TAB_PHYS_H_MM * g_tabMap.scale;
    effW = effH * rScreen;
  }

  float remX = max(0.0f, TAB_PHYS_W_MM - effW);
  float remY = max(0.0f, TAB_PHYS_H_MM - effH);

  if (g_tabMap.align == TAB_ALIGN_LEFT)       g_tabMap.xMinMm = 0.0f;
  else if (g_tabMap.align == TAB_ALIGN_RIGHT) g_tabMap.xMinMm = remX;
  else                                        g_tabMap.xMinMm = remX * 0.5f;

  g_tabMap.xMaxMm = g_tabMap.xMinMm + effW;
  g_tabMap.yMinMm = remY * 0.5f;
  g_tabMap.yMaxMm = g_tabMap.yMinMm + effH;
}

void calibrateRestBaselines() {
  // Initial nominal delta for DRV5055 + Geon Lucifer HE; tweak per switch after bench logging
  for (uint8_t i = 0; i < NUM_KEYS; ++i) {
    keys[i].maxDeltaAdc   = 920;
    keys[i].filteredDelta = 0.0f;
    keys[i].travelMm      = 0.0f;
    keys[i].peakMm        = 0.0f;
    keys[i].valleyMm      = 0.0f;
    keys[i].pressed       = false;
    keys[i].hidSent       = false;
  }

  uint32_t sums[NUM_KEYS] = {0};
  for (uint8_t s = 0; s < 16; ++s) {
    for (uint8_t ch = 0; ch < 16; ++ch) {
      selectMux(ch);
      uint16_t readings[5];
      for (uint8_t m = 0; m < 5; ++m) readings[m] = analogRead(PIN_AM_ADC[m]);
      for (uint8_t i = 0; i < NUM_KEYS; ++i) {
        if (LUNA_KEYS[i].ch == ch) sums[i] += readings[LUNA_KEYS[i].mux];
      }
    }
  }
  for (uint8_t i = 0; i < NUM_KEYS; ++i) {
    keys[i].restAdc = (uint16_t)(sums[i] / 16);
  }
}

void applySocdPair(uint8_t kA, uint8_t kB, bool &outA, bool &outB) {
  if (!g_socdSnapTap) {
    outA = keys[kA].pressed;
    outB = keys[kB].pressed;
    return;
  }
  if (keys[kA].pressed && keys[kB].pressed) {
    if (keys[kA].pressTimeMs >= keys[kB].pressTimeMs) {
      outA = true;  outB = false;
    } else {
      outA = false; outB = true;
    }
  } else {
    outA = keys[kA].pressed;
    outB = keys[kB].pressed;
  }
}

void handleFnHotkey(uint8_t idx) {
  switch (idx) {
    case K_R:
      g_rapidTrigger = !g_rapidTrigger;
      Serial.printf("RT:%d\n", g_rapidTrigger);
      break;
    case K_S:
      g_socdSnapTap = !g_socdSnapTap;
      Serial.printf("SOCD:%d\n", g_socdSnapTap);
      break;
    case K_B:
      g_bleMode = !g_bleMode;
      Keyboard.releaseAll();
      bleSendPacket(0x03, 0x00);
      Serial.printf("OUTPUT:%s\n", g_bleMode ? "BLE" : "USB");
      break;
    case K_TAB:
      g_rgbMode = (RgbMode)((g_rgbMode + 1) % RGB_MODE_COUNT);
      Serial.printf("RGB_MODE:%d\n", g_rgbMode);
      break;
    case K_C:
      g_activeContext = (AppContext)((g_activeContext + 1) % CTX_COUNT);
      Serial.printf("CTX:%d\n", g_activeContext);
      break;
    case K_UP:
      g_actuationMm = min(3.60f, g_actuationMm + 0.20f);
      Serial.printf("ACT_MM:%.2f\n", g_actuationMm);
      break;
    case K_DOWN:
      g_actuationMm = max(0.20f, g_actuationMm - 0.20f);
      Serial.printf("ACT_MM:%.2f\n", g_actuationMm);
      break;
    case K_RIGHT:
      g_rgbBrightness = (uint8_t)min(220, (int)g_rgbBrightness + 25);
      FastLED.setBrightness(g_rgbBrightness);
      break;
    case K_LEFT:
      g_rgbBrightness = (uint8_t)max(20, (int)g_rgbBrightness - 25);
      FastLED.setBrightness(g_rgbBrightness);
      break;
    case K_BSPC:
      recomputeTabletScreenMapping();
      calibrateRestBaselines();
      Serial.println("CAL:OK");
      break;
    default:
      break;
  }
}

void scanHallEffectMatrix() {
  uint16_t raw[5][16];
  for (uint8_t ch = 0; ch < 16; ++ch) {
    selectMux(ch);
    for (uint8_t m = 0; m < 5; ++m) {
      raw[m][ch] = analogRead(PIN_AM_ADC[m]);
    }
  }

  uint32_t now = millis();
  for (uint8_t i = 0; i < NUM_KEYS; ++i) {
    uint16_t adc = raw[LUNA_KEYS[i].mux][LUNA_KEYS[i].ch];
    int16_t diff = (int16_t)adc - (int16_t)keys[i].restAdc;
    if (diff < 0) diff = -diff; // Handles either magnet polarity

    keys[i].filteredDelta = 0.5f * keys[i].filteredDelta + 0.5f * (float)diff;
    float mm = (keys[i].filteredDelta / (float)keys[i].maxDeltaAdc) * 4.0f;
    if (mm < 0.0f) mm = 0.0f;
    if (mm > 4.0f) mm = 4.0f;
    keys[i].travelMm = mm;

    bool prevPressed = keys[i].pressed;
    if (g_rapidTrigger) {
      if (!keys[i].pressed) {
        if (mm < keys[i].valleyMm) keys[i].valleyMm = mm;
        if (mm >= g_actuationMm || (mm > 0.25f && (mm - keys[i].valleyMm) >= g_rtPressMm)) {
          keys[i].pressed = true;
          keys[i].peakMm  = mm;
        }
      } else {
        if (mm > keys[i].peakMm) keys[i].peakMm = mm;
        if (mm < 0.15f || (keys[i].peakMm - mm) >= g_rtReleaseMm) {
          keys[i].pressed  = false;
          keys[i].valleyMm = mm;
        }
      }
    } else {
      if (!keys[i].pressed && mm >= g_actuationMm) {
        keys[i].pressed = true;
      } else if (keys[i].pressed && mm <= (g_actuationMm - g_hysteresisMm)) {
        keys[i].pressed = false;
      }
    }

    if (keys[i].pressed && !prevPressed) {
      keys[i].pressTimeMs = now;
      if (g_fnHeld && i != K_FN) {
        handleFnHotkey(i);
      }
    }
  }

  g_fnHeld = keys[K_FN].pressed;

  bool effA, effD, effW, effS;
  applySocdPair(K_A, K_D, effA, effD);
  applySocdPair(K_W, K_S, effW, effS);

  for (uint8_t i = 0; i < NUM_KEYS; ++i) {
    if (i == K_FN) continue;
    bool want = keys[i].pressed;
    if (i == K_A) want = effA;
    else if (i == K_D) want = effD;
    else if (i == K_W) want = effW;
    else if (i == K_S) want = effS;

    uint8_t code = (g_fnHeld && LUNA_KEYS[i].fnHidCode != 0) ? LUNA_KEYS[i].fnHidCode : LUNA_KEYS[i].hidCode;
    if (code == 0) continue;

    if (want && !keys[i].hidSent) {
      if (g_bleMode) bleSendPacket(0x01, code);
      else           Keyboard.press(code);
      keys[i].hidSent = true;
    } else if (!want && keys[i].hidSent) {
      if (g_bleMode) bleSendPacket(0x02, code);
      else           Keyboard.release(code);
      keys[i].hidSent = false;
    }
  }

  // Smooth RV1 wiper before threshold check to stop 1-LSB flicker over serial
  float rawVol = (float)raw[3][AM3_VOL_POT_CH];
  g_volFilt += 0.2f * (rawVol - g_volFilt);
  uint8_t volPct = (uint8_t)map((long)(g_volFilt + 0.5f), 0, 4095, 0, 100);
  if (abs((int)volPct - (int)g_lastVolPct) >= 2) {
    if (g_bleMode) bleSendPacket(0x11, (volPct > g_lastVolPct) ? 0x01 : 0x02);
    g_lastVolPct = volPct;
    Serial.printf("VOL:%u\n", volPct);
  }

  const uint8_t mCh[3]  = {AM4_REW_CH, AM4_PLAY_CH, AM4_FWD_CH};
  const char*   mCmd[3] = {"MEDIA:PREV", "MEDIA:PLAY", "MEDIA:NEXT"};
  for (uint8_t m = 0; m < 3; ++m) {
    bool reading = (raw[4][mCh[m]] < 1200); // Active-LOW (ext 10k pull-ups on PCB)
    if (reading != g_mediaRaw[m]) {
      g_mediaRaw[m] = reading;
      g_mediaChangeMs[m] = now;
    }
    if ((now - g_mediaChangeMs[m]) >= MEDIA_DEBOUNCE_MS && reading != g_mediaStable[m]) {
      g_mediaStable[m] = reading;
      if (reading) {
        if (g_bleMode) bleSendPacket(0x10, (uint8_t)(m + 1));
        Serial.println(mCmd[m]);
      }
    }
  }
}

static inline void setKeyDualColor(uint8_t keyIdx, CRGB southColor, CRGB northColor) {
  leds[LUNA_KEYS[keyIdx].ledSouth] = southColor;
  leds[LUNA_KEYS[keyIdx].ledNorth] = northColor;
}

static inline void highlightKeyList(const uint8_t* list, uint8_t count, CRGB southCol, CRGB northCol) {
  for (uint8_t i = 0; i < count; ++i) {
    setKeyDualColor(list[i], southCol, northCol);
  }
}

void renderModifierDualModeRgb(bool ctrl, bool alt, bool shift, bool gui, bool fn) {
  fill_solid(leds, UNDERGLOW_START, CRGB::Black);
  CRGB underglow = CRGB(10, 20, 45);

  if (fn) {
    const uint8_t fnKeys[] = {
      K_ESC, K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9, K_0, K_MINUS, K_EQUAL, K_BSPC,
      K_TAB, K_R, K_S, K_C, K_B, K_DEL, K_PGUP, K_PGDN, K_UP, K_DOWN, K_LEFT, K_RIGHT
    };
    highlightKeyList(fnKeys, sizeof(fnKeys), CRGB(0, 220, 255), CRGB(180, 245, 255));
    setKeyDualColor(K_R, g_rapidTrigger ? CRGB::Lime : CRGB::Red, g_rapidTrigger ? CRGB::Lime : CRGB::Red);
    setKeyDualColor(K_S, g_socdSnapTap  ? CRGB::Lime : CRGB::Red, g_socdSnapTap  ? CRGB::Lime : CRGB::Red);
    setKeyDualColor(K_B, g_bleMode ? CRGB(0, 90, 255) : CRGB::White, g_bleMode ? CRGB(0, 90, 255) : CRGB::White);
    setKeyDualColor(K_FN, CRGB::White, CRGB::White);
    underglow = CRGB(0, 40, 60);
  } else if (ctrl && alt) {
    const uint8_t ctrlAltKeys[] = {K_TAB, K_DEL};
    highlightKeyList(ctrlAltKeys, sizeof(ctrlAltKeys), CRGB(255, 60, 40), CRGB(255, 190, 80));
    setKeyDualColor(K_LCTL, CRGB(255, 140, 0), CRGB(120, 60, 0));
    setKeyDualColor(K_LALT, CRGB(255, 140, 0), CRGB(120, 60, 0));
    if (keys[K_RCTL].pressed) setKeyDualColor(K_RCTL, CRGB(255, 140, 0), CRGB(120, 60, 0));
    if (keys[K_RALT].pressed) setKeyDualColor(K_RALT, CRGB(255, 140, 0), CRGB(120, 60, 0));
    underglow = CRGB(60, 15, 10);
  } else if (ctrl && shift) {
    const uint8_t ctrlShiftKeys[] = {K_ESC, K_T, K_N, K_Z, K_C, K_V};
    highlightKeyList(ctrlShiftKeys, sizeof(ctrlShiftKeys), CRGB(180, 80, 255), CRGB(230, 180, 255));
    setKeyDualColor(K_LCTL, CRGB(140, 40, 220), CRGB(80, 20, 120));
    setKeyDualColor(K_LSFT, CRGB(140, 40, 220), CRGB(80, 20, 120));
    underglow = CRGB(40, 10, 60);
  } else if (ctrl) {
    if (g_activeContext == CTX_TEXT) {
      const uint8_t textKeys[] = {K_A, K_C, K_V};
      highlightKeyList(textKeys, sizeof(textKeys), CRGB(0, 255, 180), CRGB(180, 255, 230));
      underglow = CRGB(0, 50, 35);
    } else if (g_activeContext == CTX_DRAW) {
      const uint8_t drawKeys[] = {K_Z, K_Y, K_S, K_C, K_V, K_T, K_D, K_E, K_MINUS, K_EQUAL};
      highlightKeyList(drawKeys, sizeof(drawKeys), CRGB(255, 80, 200), CRGB(255, 180, 240));
      underglow = CRGB(55, 15, 45);
    } else if (g_activeContext == CTX_CODE) {
      const uint8_t codeKeys[] = {K_A, K_C, K_V, K_X, K_Z, K_F, K_H, K_S, K_P, K_SLSH};
      highlightKeyList(codeKeys, sizeof(codeKeys), CRGB(60, 170, 255), CRGB(180, 220, 255));
      underglow = CRGB(10, 35, 60);
    } else {
      const uint8_t webKeys[] = {K_T, K_W, K_R, K_L, K_F, K_C, K_V, K_TAB};
      highlightKeyList(webKeys, sizeof(webKeys), CRGB(80, 220, 255), CRGB(200, 245, 255));
      underglow = CRGB(15, 45, 55);
    }
    if (keys[K_LCTL].pressed) setKeyDualColor(K_LCTL, CRGB::White, CRGB(100, 100, 100));
    if (keys[K_RCTL].pressed) setKeyDualColor(K_RCTL, CRGB::White, CRGB(100, 100, 100));
  } else if (alt) {
    const uint8_t altKeys[] = {K_TAB, K_4, K_LEFT, K_RIGHT};
    highlightKeyList(altKeys, sizeof(altKeys), CRGB(255, 190, 0), CRGB(255, 235, 140));
    if (keys[K_LALT].pressed) setKeyDualColor(K_LALT, CRGB::White, CRGB(120, 100, 0));
    if (keys[K_RALT].pressed) setKeyDualColor(K_RALT, CRGB::White, CRGB(120, 100, 0));
    underglow = CRGB(55, 40, 0);
  } else if (gui) {
    const uint8_t guiKeys[] = {K_D, K_E, K_L, K_R, K_S, K_V, K_TAB, K_LEFT, K_RIGHT};
    highlightKeyList(guiKeys, sizeof(guiKeys), CRGB(90, 150, 255), CRGB(210, 230, 255));
    setKeyDualColor(K_LGUI, CRGB::White, CRGB(80, 120, 255));
    underglow = CRGB(15, 30, 65);
  }

  fill_solid(&leds[UNDERGLOW_START], NUM_LEDS_TOTAL - UNDERGLOW_START, underglow);
}

void updateRgb() {
  uint32_t now = millis();
  if (now - g_lastRgbMs < 16) return;
  g_lastRgbMs = now;
  g_rgbHue++;

  bool ctrl  = keys[K_LCTL].pressed || keys[K_RCTL].pressed;
  bool alt   = keys[K_LALT].pressed || keys[K_RALT].pressed;
  bool shift = keys[K_LSFT].pressed || keys[K_RSFT].pressed;
  bool gui   = keys[K_LGUI].pressed;

  if (g_fnHeld || ctrl || alt || gui) {
    renderModifierDualModeRgb(ctrl, alt, shift, gui, g_fnHeld);
    FastLED.show();
    return;
  }

  if (g_rgbMode == RGB_OFF) {
    fill_solid(leds, NUM_LEDS_TOTAL, CRGB::Black);
  } else if (g_rgbMode == RGB_ANALOG_DEPTH) {
    for (uint8_t i = 0; i < NUM_KEYS; ++i) {
      uint8_t depth = (uint8_t)min(255, (int)(keys[i].travelMm * 64.0f));
      CRGB sCol = blend(CRGB(45, 55, 70), CRGB(0, 240, 255), depth);
      CRGB nCol = blend(CRGB(15, 18, 30), CRGB(255, 60, 200), depth);
      setKeyDualColor(i, sCol, nCol);
    }
    fill_rainbow(&leds[UNDERGLOW_START], NUM_LEDS_TOTAL - UNDERGLOW_START, g_rgbHue, 5);
  } else if (g_rgbMode == RGB_RAINBOW_WAVE) {
    for (uint8_t i = 0; i < NUM_KEYS; ++i) {
      uint8_t h = g_rgbHue + i * 3;
      setKeyDualColor(i, CHSV(h, 210, 220), CHSV(h + 24, 240, 150));
    }
    fill_rainbow(&leds[UNDERGLOW_START], NUM_LEDS_TOTAL - UNDERGLOW_START, g_rgbHue, 5);
  } else if (g_rgbMode == RGB_WHITE_CONTOUR) {
    for (uint8_t i = 0; i < NUM_KEYS; ++i) {
      setKeyDualColor(i, CRGB(210, 220, 235), CRGB(30, 80, 120));
    }
    fill_solid(&leds[UNDERGLOW_START], NUM_LEDS_TOTAL - UNDERGLOW_START, CRGB(20, 55, 85));
  } else if (g_rgbMode == RGB_BREATHING) {
    uint8_t v = beatsin8(18, 40, 220);
    for (uint8_t i = 0; i < NUM_KEYS; ++i) {
      setKeyDualColor(i, CHSV(140, 120, v), CHSV(170, 200, v / 2));
    }
    fill_solid(&leds[UNDERGLOW_START], NUM_LEDS_TOTAL - UNDERGLOW_START, CHSV(160, 200, v / 2));
  }
  FastLED.show();
}

static inline void selectEmrCoil(bool isY, uint8_t coilIdx) {
  digitalWrite(PIN_TAB_XY_SEL, isY ? HIGH : LOW);
  uint8_t bank = coilIdx >> 4;
  uint8_t ch   = coilIdx & 0x0F;
  for (uint8_t b = 0; b < 4; ++b) digitalWrite(PIN_TAB_S[b], (ch >> b) & 1);
  for (uint8_t b = 0; b < 4; ++b) digitalWrite(PIN_TAB_X_EN[b], (!isY && bank == b) ? LOW : HIGH);
  for (uint8_t b = 0; b < 3; ++b) digitalWrite(PIN_TAB_Y_EN[b], (isY  && bank == b) ? LOW : HIGH);
}

static inline uint16_t sampleEmrCoil(bool isY, uint8_t coilIdx) {
  selectEmrCoil(isY, coilIdx);
  digitalWrite(PIN_TAB_TX_RX_SEL, HIGH);
  delayMicroseconds(18);
  digitalWrite(PIN_TAB_TX_RX_SEL, LOW);
  delayMicroseconds(4);
  return analogRead(PIN_TAB_RX_ADC);
}

static float parabolicCentroidMm(const uint16_t* vals, uint8_t count, uint8_t peakIdx, float pitchMm) {
  float offset = 0.0f;
  if (peakIdx > 0 && peakIdx + 1 < count) {
    float a = (float)vals[peakIdx - 1];
    float b = (float)vals[peakIdx];
    float c = (float)vals[peakIdx + 1];
    float denom = (a - 2.0f * b + c);
    if (fabsf(denom) > 1e-3f) {
      offset = 0.5f * (a - c) / denom;
      if (offset < -0.5f) offset = -0.5f;
      if (offset >  0.5f) offset =  0.5f;
    }
  }
  return ((float)peakIdx + 0.5f + offset) * pitchMm;
}

void scanEmrTablet() {
  uint32_t now = millis();
  if (now - g_lastTabletMs < 4) return;
  g_lastTabletMs = now;

  static uint16_t xEnv[TAB_NX_COILS];
  static uint16_t yEnv[TAB_NY_COILS];
  uint8_t  xPeak = 0, yPeak = 0;
  uint16_t xMax  = 0, yMax  = 0;

  for (uint8_t i = 0; i < TAB_NX_COILS; ++i) {
    uint16_t v = sampleEmrCoil(false, i);
    xEnv[i] = v;
    if (v > xMax) { xMax = v; xPeak = i; }
  }
  if (xMax < 220) {
    g_tabMap.inHover = false;
    return;
  }

  for (uint8_t j = 0; j < TAB_NY_COILS; ++j) {
    uint16_t v = sampleEmrCoil(true, j);
    yEnv[j] = v;
    if (v > yMax) { yMax = v; yPeak = j; }
  }

  float rawXmm = parabolicCentroidMm(xEnv, TAB_NX_COILS, xPeak, TAB_X_PITCH_MM);
  float rawYmm = parabolicCentroidMm(yEnv, TAB_NY_COILS, yPeak, TAB_Y_PITCH_MM);

  if (!g_tabMap.inHover) {
    g_tabMap.filtX = rawXmm;
    g_tabMap.filtY = rawYmm;
    g_tabMap.inHover = true;
  } else {
    float speed = hypotf(rawXmm - g_tabMap.filtX, rawYmm - g_tabMap.filtY);
    float alpha = min(0.85f, max(0.22f, 0.22f + speed * 0.20f));
    g_tabMap.filtX += alpha * (rawXmm - g_tabMap.filtX);
    g_tabMap.filtY += alpha * (rawYmm - g_tabMap.filtY);
  }

  float u = (g_tabMap.filtX - g_tabMap.xMinMm) / max(1.0f, (g_tabMap.xMaxMm - g_tabMap.xMinMm));
  float v = (g_tabMap.filtY - g_tabMap.yMinMm) / max(1.0f, (g_tabMap.yMaxMm - g_tabMap.yMinMm));
  u = min(1.0f, max(0.0f, u));
  v = min(1.0f, max(0.0f, v));

  uint16_t hidX = (uint16_t)(u * TAB_LOGICAL_MAX);
  uint16_t hidY = (uint16_t)(v * TAB_LOGICAL_MAX);

  // Rough frequency check (~500 kHz idle, ~455 kHz btn1, ~410 kHz btn2).
  // Swap to TIM3 input capture if pulseIn jitter causes missed side-button edges.
  uint32_t halfPeriodUs = pulseIn(PIN_TAB_RX_PHASE, HIGH, 20);
  uint16_t estFreqKhz   = (halfPeriodUs > 0) ? (uint16_t)(500 / max((uint32_t)1, halfPeriodUs)) : 500;
  uint8_t  btn1         = (estFreqKhz < 475 && estFreqKhz >= 430) ? 1 : 0;
  uint8_t  btn2         = (estFreqKhz < 430 && estFreqKhz >= 385) ? 1 : 0;
  uint16_t pressure     = (xMax > 450) ? (uint16_t)min(4095, (int)((xMax - 450) * 2)) : 0;

  Serial.printf("TAB:%u,%u,%u,%u,%u\n", hidX, hidY, pressure, btn1, btn2);
}

static void handleSerialLine(char* line) {
  if (strcmp(line, "CTX:TEXT") == 0)         g_activeContext = CTX_TEXT;
  else if (strcmp(line, "CTX:CODE") == 0)    g_activeContext = CTX_CODE;
  else if (strcmp(line, "CTX:DRAW") == 0)    g_activeContext = CTX_DRAW;
  else if (strcmp(line, "CTX:BROWSER") == 0) g_activeContext = CTX_BROWSER;
  else if (strncmp(line, "ACT:", 4) == 0) {
    float v = strtof(line + 4, nullptr);
    if (v >= 0.2f && v <= 3.6f) g_actuationMm = v;
  } else if (strncmp(line, "SCREEN:", 7) == 0) {
    char* comma = strchr(line + 7, ',');
    if (comma) {
      long sw = strtol(line + 7, nullptr, 10);
      long sh = strtol(comma + 1, nullptr, 10);
      if (sw >= 320 && sh >= 240) {
        g_tabMap.screenW = (uint16_t)sw;
        g_tabMap.screenH = (uint16_t)sh;
        recomputeTabletScreenMapping();
        Serial.printf("TAB_MAP:%.1f..%.1f,%.1f..%.1f\n",
                      g_tabMap.xMinMm, g_tabMap.xMaxMm, g_tabMap.yMinMm, g_tabMap.yMaxMm);
      }
    }
  } else if (strncmp(line, "SCALE:", 6) == 0) {
    float sc = strtof(line + 6, nullptr);
    if (sc >= 0.50f && sc <= 1.00f) {
      g_tabMap.scale = sc;
      recomputeTabletScreenMapping();
    }
  } else if (strcmp(line, "ALIGN:LEFT") == 0) {
    g_tabMap.align = TAB_ALIGN_LEFT;
    recomputeTabletScreenMapping();
  } else if (strcmp(line, "ALIGN:RIGHT") == 0) {
    g_tabMap.align = TAB_ALIGN_RIGHT;
    recomputeTabletScreenMapping();
  } else if (strcmp(line, "ALIGN:CENTER") == 0) {
    g_tabMap.align = TAB_ALIGN_CENTER;
    recomputeTabletScreenMapping();
  }
}

void pollHostContextSerial() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (g_serialLen > 0) {
        g_serialBuf[g_serialLen] = '\0';
        handleSerialLine(g_serialBuf);
        g_serialLen = 0;
      }
    } else if (g_serialLen < sizeof(g_serialBuf) - 1) {
      g_serialBuf[g_serialLen++] = c;
    }
  }
}

void probeStatusOled() {
  uint32_t now = millis();
  if (now - g_lastLcdMs < 200) return;
  g_lastLcdMs = now;
  // OLED driver (SSD1306/SH1106) isn't linked yet; just track ACK on 0x3C for bring-up
  Wire.beginTransmission(LCD_I2C_ADDR);
  (void)Wire.endTransmission();
}

void setup() {
  analogReadResolution(12);
  for (uint8_t b = 0; b < 4; ++b) pinMode(PIN_SEL[b], OUTPUT);
  pinMode(PIN_TAB_TX_PWM, OUTPUT);
  pinMode(PIN_TAB_TX_RX_SEL, OUTPUT);
  pinMode(PIN_TAB_XY_SEL, OUTPUT);
  for (uint8_t b = 0; b < 4; ++b) pinMode(PIN_TAB_S[b], OUTPUT);
  for (uint8_t b = 0; b < 4; ++b) pinMode(PIN_TAB_X_EN[b], OUTPUT);
  for (uint8_t b = 0; b < 3; ++b) pinMode(PIN_TAB_Y_EN[b], OUTPUT);
  pinMode(PIN_TAB_RX_PHASE, INPUT);

  FastLED.addLeds<WS2812B, PIN_RGB_DATA, GRB>(leds, NUM_LEDS_TOTAL);
  FastLED.setBrightness(g_rgbBrightness);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 900); // Keep under USB-C 5V/900mA budget

  // PB6/PB7 already have external 2.2k pull-ups (R1/R2) to +3.3V_QWIIC
  Wire.setSDA(PB7);
  Wire.setSCL(PB6);
  Wire.begin();
  Wire.setClock(400000);
  delay(20); // Let J1 OLED rail settle after cold boot

  Serial.begin(115200);
  Keyboard.begin();
  recomputeTabletScreenMapping();
  calibrateRestBaselines();
  g_volFilt = (float)analogRead(PIN_AM_ADC[3]);
}

void loop() {
  pollHostContextSerial();
  scanHallEffectMatrix();
  scanEmrTablet();
  updateRgb();
  probeStatusOled();
}

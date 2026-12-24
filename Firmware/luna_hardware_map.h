#pragma once
/*
 * Luna_Board pin map for U6 (STM32WB5MMG, LGA-86)
 * Pad numbers match submission/keyboard/PCB/luna_board_keyboard.kicad_pcb.
 * USB: PA11/PA12 (pads 30/29)  |  SWD: PA13/PA14 (pads 25/26)
 * I2C1 (J1 OLED @ 0x3C): PB6_SCL1 (pad 39), PB7_SDA1 (pad 18) — ext 2.2k pull-ups R1/R2
 */

#include <Arduino.h>

// CD74HC4067 address bus (SELECT0..3 -> pads 27, 21, 20, 19) & ADC commons (AM0..4 -> pads 3, 2, 1, 56, 55)
constexpr uint8_t PIN_SEL[4]      = {PA15, PB3, PB4, PB5};
constexpr uint8_t PIN_AM_ADC[5]   = {PA0, PA1, PA2, PA3, PA4};

// Media controls routed on spare mux channels; switches are active-LOW with ext 10k pull-ups (R_REW/R_PLAY/R_FWD)
constexpr uint8_t AM3_VOL_POT_CH  = 0;   // RV1 Bourns PTV09A wiper (VOL_POT)
constexpr uint8_t AM4_REW_CH      = 2;   // SW_REW
constexpr uint8_t AM4_PLAY_CH     = 12;  // SW_PLAY
constexpr uint8_t AM4_FWD_CH      = 14;  // SW_FWD

// 186x WS2812B-2020 chain (0..139 per-key dual LEDs, 140..185 underglow); pad 47 via R14 -> RGB_D0
constexpr uint8_t  PIN_RGB_DATA     = PB10;
constexpr uint16_t NUM_LEDS_TOTAL   = 186;
constexpr uint16_t UNDERGLOW_START  = 140;
constexpr uint16_t NUM_KEYS         = 70;

// EMR digitizer front-end (64 X x 38 Y coils, 318.0 x 178.875 mm)
constexpr uint8_t PIN_TAB_TX_PWM    = PA8;   // pad 50 (TIM1_CH1 500 kHz burst)
constexpr uint8_t PIN_TAB_TX_RX_SEL = PA9;   // pad 51 (HIGH=TX, LOW=RX)
constexpr uint8_t PIN_TAB_XY_SEL    = PA10;  // pad 28 (LOW=X, HIGH=Y)
constexpr uint8_t PIN_TAB_S[4]      = {PB0, PB1, PB8, PB9};    // pads 44, 43, 14, 11
constexpr uint8_t PIN_TAB_X_EN[4]   = {PB2, PB12, PB13, PB14}; // pads 48, 41, 35, 37
constexpr uint8_t PIN_TAB_Y_EN[3]   = {PB15, PA7, PC13};       // pads 38, 52, 40
constexpr uint8_t PIN_TAB_RX_ADC    = PA5;   // pad 54 (envelope ADC)
constexpr uint8_t PIN_TAB_RX_PHASE  = PA6;   // pad 53 (pen resonant freq capture, ext analog front-end)

enum KeyId : uint8_t {
  K_ESC, K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9, K_0, K_MINUS, K_EQUAL, K_BSPC, K_TAB, K_Q, K_W, K_E, K_R, K_T, K_Y, K_U, K_I, K_O, K_P, K_LBRC, K_RBRC, K_BSLS, K_DEL, K_CAPS, K_A, K_S, K_D, K_F, K_G, K_H, K_J, K_K, K_L, K_SCLN, K_QUOT, K_ENTER, K_PGUP, K_LSFT, K_Z, K_X, K_C, K_V, K_B, K_N, K_M, K_COMM, K_DOT, K_SLSH, K_RSFT, K_UP, K_PGDN, K_LCTL, K_LGUI, K_LALT, K_FN, K_SPC_L, K_SPC_R, K_RALT, K_RCTL, K_HOME, K_LEFT, K_DOWN, K_RIGHT, K_END,
  KEY_COUNT_CHECK
};

struct LunaKeyDef {
  uint8_t mux;
  uint8_t ch;
  uint8_t ledSouth;
  uint8_t ledNorth;
  uint8_t hidCode;
  uint8_t fnHidCode;
  uint8_t row;
  const char* name;
};

#ifndef KEY_LEFT_CTRL
#define KEY_LEFT_CTRL   0x80
#define KEY_LEFT_SHIFT  0x81
#define KEY_LEFT_ALT    0x82
#define KEY_LEFT_GUI    0x83
#define KEY_RIGHT_CTRL  0x84
#define KEY_RIGHT_SHIFT 0x85
#define KEY_RIGHT_ALT   0x86
#define KEY_UP_ARROW    0xDA
#define KEY_DOWN_ARROW  0xD9
#define KEY_LEFT_ARROW  0xD8
#define KEY_RIGHT_ARROW 0xD7
#define KEY_BACKSPACE   0xB2
#define KEY_TAB         0xB3
#define KEY_RETURN      0xB0
#define KEY_ESC         0xB1
#define KEY_INSERT      0xD1
#define KEY_DELETE      0xD4
#define KEY_PAGE_UP     0xD3
#define KEY_PAGE_DOWN   0xD6
#define KEY_HOME        0xD2
#define KEY_END         0xD5
#define KEY_CAPS_LOCK   0xC1
#define KEY_F1          0xC2
#define KEY_F2          0xC3
#define KEY_F3          0xC4
#define KEY_F4          0xC5
#define KEY_F5          0xC6
#define KEY_F6          0xC7
#define KEY_F7          0xC8
#define KEY_F8          0xC9
#define KEY_F9          0xCA
#define KEY_F10         0xCB
#define KEY_F11         0xCC
#define KEY_F12         0xCD
#endif
#ifndef KEY_GRAVE
#define KEY_GRAVE       '`'
#endif

static const LunaKeyDef LUNA_KEYS[NUM_KEYS] = {
  {0,  5,  27,   0, KEY_ESC         , KEY_GRAVE     , 0, "Esc"},
  {0,  7,  26,   1, '1'             , KEY_F1        , 0, "1"},
  {0, 10,  25,   2, '2'             , KEY_F2        , 0, "2"},
  {0,  9,  24,   3, '3'             , KEY_F3        , 0, "3"},
  {1,  6,  23,   4, '4'             , KEY_F4        , 0, "4"},
  {1,  7,  22,   5, '5'             , KEY_F5        , 0, "5"},
  {1,  9,  21,   6, '6'             , KEY_F6        , 0, "6"},
  {2,  7,  20,   7, '7'             , KEY_F7        , 0, "7"},
  {2,  8,  19,   8, '8'             , KEY_F8        , 0, "8"},
  {2, 10,  18,   9, '9'             , KEY_F9        , 0, "9"},
  {3,  7,  17,  10, '0'             , KEY_F10       , 0, "0"},
  {3,  8,  16,  11, '-'             , KEY_F11       , 0, "-"},
  {3, 10,  15,  12, '='             , KEY_F12       , 0, "="},
  {4,  6,  14,  13, KEY_BACKSPACE   , KEY_DELETE    , 0, "Bksp"},
  {0,  4,  57,  28, KEY_TAB         , 0             , 1, "Tab"},
  {0,  6,  56,  29, 'q'             , 0             , 1, "Q"},
  {0,  8,  55,  30, 'w'             , 0             , 1, "W"},
  {0, 11,  54,  31, 'e'             , 0             , 1, "E"},
  {1,  5,  53,  32, 'r'             , 0             , 1, "R"},
  {1,  8,  52,  33, 't'             , 0             , 1, "T"},
  {1, 10,  51,  34, 'y'             , 0             , 1, "Y"},
  {2,  6,  50,  35, 'u'             , 0             , 1, "U"},
  {2,  9,  49,  36, 'i'             , 0             , 1, "I"},
  {2, 11,  48,  37, 'o'             , 0             , 1, "O"},
  {3,  6,  47,  38, 'p'             , 0             , 1, "P"},
  {3,  9,  46,  39, '['             , 0             , 1, "["},
  {3, 11,  45,  40, ']'             , 0             , 1, "]"},
  {4,  7,  44,  41, '\\'            , 0             , 1, "\\"},
  {4, 12,  43,  42, KEY_DELETE      , KEY_INSERT    , 1, "Del"},
  {0,  3,  85,  58, KEY_CAPS_LOCK   , 0             , 2, "Caps"},
  {0, 12,  84,  59, 'a'             , 0             , 2, "A"},
  {0, 13,  83,  60, 's'             , 0             , 2, "S"},
  {1,  4,  82,  61, 'd'             , 0             , 2, "D"},
  {1,  0,  81,  62, 'f'             , 0             , 2, "F"},
  {1, 13,  80,  63, 'g'             , 0             , 2, "G"},
  {1, 11,  79,  64, 'h'             , 0             , 2, "H"},
  {2,  3,  78,  65, 'j'             , 0             , 2, "J"},
  {2, 12,  77,  66, 'k'             , 0             , 2, "K"},
  {3,  5,  76,  67, 'l'             , 0             , 2, "L"},
  {3,  2,  75,  68, ';'             , 0             , 2, ";"},
  {3, 12,  74,  69, '\''            , 0             , 2, "'"},
  {4,  4,  73,  70, KEY_RETURN      , 0             , 2, "Enter"},
  {4, 13,  72,  71, KEY_PAGE_UP     , KEY_HOME      , 2, "PgUp"},
  {0,  2, 113,  86, KEY_LEFT_SHIFT  , 0             , 3, "LShift"},
  {0, 14, 112,  87, 'z'             , 0             , 3, "Z"},
  {1,  3, 111,  88, 'x'             , 0             , 3, "X"},
  {1,  1, 110,  89, 'c'             , 0             , 3, "C"},
  {1, 15, 109,  90, 'v'             , 0             , 3, "V"},
  {1, 12, 108,  91, 'b'             , 0             , 3, "B"},
  {2,  5, 107,  92, 'n'             , 0             , 3, "N"},
  {2,  2, 106,  93, 'm'             , 0             , 3, "M"},
  {2, 13, 105,  94, ','             , 0             , 3, ","},
  {3,  4, 104,  95, '.'             , 0             , 3, "."},
  {3,  1, 103,  96, '/'             , 0             , 3, "/"},
  {4,  5, 102,  97, KEY_RIGHT_SHIFT , 0             , 3, "RShift"},
  {4,  1, 101,  98, KEY_UP_ARROW    , 0             , 3, "Up"},
  {4, 14, 100,  99, KEY_PAGE_DOWN   , KEY_END       , 3, "PgDn"},
  {0,  1, 139, 114, KEY_LEFT_CTRL   , 0             , 4, "LCtrl"},
  {0,  0, 138, 115, KEY_LEFT_GUI    , 0             , 4, "LWin"},
  {0, 15, 137, 116, KEY_LEFT_ALT    , 0             , 4, "LAlt"},
  {1,  2, 136, 117, 0               , 0             , 4, "Fn"},
  {1, 14, 135, 118, ' '             , 0             , 4, "SpaceL"},
  {2,  4, 134, 119, ' '             , 0             , 4, "SpaceR"},
  {2, 14, 133, 120, KEY_RIGHT_ALT   , 0             , 4, "RAlt"},
  {3,  3, 132, 121, KEY_RIGHT_CTRL  , 0             , 4, "RCtrl"},
  {3, 14, 131, 122, KEY_HOME        , 0             , 4, "Home"},
  {3, 13, 130, 123, KEY_LEFT_ARROW  , 0             , 4, "Left"},
  {4,  3, 129, 124, KEY_DOWN_ARROW  , 0             , 4, "Down"},
  {4,  0, 128, 125, KEY_RIGHT_ARROW , 0             , 4, "Right"},
  {4, 15, 127, 126, KEY_END         , 0             , 4, "End"},
};

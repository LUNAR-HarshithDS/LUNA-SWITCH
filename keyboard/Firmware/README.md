# Luna_Board Firmware (Unified STM32WB5MMG Dual-Core STM32 + BLE 5.0/5.4)

## Files
- `luna_hardware_map.h` — Unified **STM32WB5MMG** (68 GPIOs, SiP-LGA86) 1-to-1 pinout and 70-key `(AMx, ch, ledSouth, ledNorth)` table.
- `luna_board_firmware.ino` — Hall-effect keyboard + Rapid Trigger + SOCD Snap Tap + EMR digitizer + dual-LED FastLED RGB firmware (BLE HOGP dispatch over M0+ IPCC is stubbed for wireless bring-up).
- `luna_context_daemon.py` — Optional host companion (macOS/Windows/Linux) that streams active foreground app context (`CTX:TEXT`, `CTX:CODE`, `CTX:DRAW`, `CTX:BROWSER`) and display resolution (`SCREEN:W,H`) over USB Serial.
- `platformio.ini` — PlatformIO build & ST-Link flash config (`nucleo_wb55rg_p` target, installs `FastLED`).

## Hall-Effect, BLE & RGB Hotkeys (`Fn + ...`)
| Shortcut | Function |
| --- | --- |
| `Fn + B` | Toggle **USB HID ↔ Native Bluetooth (BLE 5.0)** on `STM32WB5MMG` (`B` glows Blue = BLE, White = USB) |
| `Fn + R` | Toggle **Rapid Trigger** (Green = ON, Red = OFF on `R` key) |
| `Fn + S` | Toggle **SOCD / Snap Tap** on `A/D` & `W/S` (Green = ON, Red = OFF on `S` key) |
| `Fn + Up / Down` | Adjust actuation point (`0.20 mm` – `3.60 mm` in `0.20 mm` steps) |
| `Fn + Tab` | Cycle FastLED RGB modes (Analog Depth Glow, Rainbow, White Contour, Breathing, Off) |
| `Fn + C` | Manually cycle Ctrl context (`TEXT` / `CODE` / `DRAW` / `BROWSER`) without host daemon |
| `Fn + Left / Right` | Decrease / Increase RGB brightness |
| `Fn + Backspace` | Re-calibrate zero-field Hall-effect rest baselines |

## Razer-Style Dual-Mode Modifier RGB
Holding a modifier immediately turns off incompatible keys and illuminates only valid shortcuts on both LEDs per key:
- **`Ctrl + Alt`**: Illuminates **only `Tab` and `Delete`**
- **`Ctrl` alone**: Context-aware (`TEXT` -> **`A`, `C`, `V`**; `DRAW` -> `Z, Y, S, C, V, T, D, E, -, =`; `CODE` -> `A, C, V, X, Z, F, H, S, P, /`; `BROWSER` -> `T, W, R, L, F, C, V, Tab`)
- **`Ctrl + Shift`**: `Esc, T, N, Z, C, V`
- **`Alt`**: `Tab, 4, Left, Right`
- **`Win / Cmd`**: `D, E, L, R, S, V, Tab, Left, Right`
- **`Fn`**: All active Fn-layer keys (`F1–F12`, BLE, RT, SOCD, RGB, Actuation, Calibrate)

## Natural 1:1 Force-Proportions EMR Tablet Mapping
The physical EMR coil grid is **`318.0 × 178.875 mm`** (exact `16:9`). Stretching it raw across a `16:10` or `21:9` monitor would distort circles into ovals, so the firmware + companion daemon preserve 1:1 physical proportions automatically:
- `luna_context_daemon.py` reads your active monitor's resolution (`W × H`) and sends `SCREEN:W,H` to the STM32WB5MMG.
- The STM32 computes the largest **exact 1:1 proportion-matched** active zone inside `318.0 × 178.875 mm` (full `318.0 × 178.875 mm` on `16:9`, `286.2 × 178.875 mm` on `16:10`, `318.0 × 136.3 mm` on `21:9`), applies 3-point parabolic sub-coil interpolation + velocity-adaptive smoothing, and outputs 14-bit (`0..16383`) coordinates.
- Optional alignment & scale flags: `python3 luna_context_daemon.py --align center|left|right --scale 1.0` (or send `ALIGN:RIGHT` / `SCALE:0.85` over serial).

## Building & Flashing
1. **STM32WB5MMG (`U6`)**: Flash the ST BLE Full Stack binary to the Cortex-M0+ core once via STM32CubeProgrammer (USB DFU or SWD on `PA13/PA14`), then flash the Cortex-M4 application firmware (`luna_board_firmware.ino` / STM32CubeIDE or PlatformIO). Pair with **"Luna_Board 65% HE"** and press `Fn + B` to switch to Bluetooth.
2. **Host Companion (Context RGB + Auto Screen Mapping)**: `pip install pyserial && python3 luna_context_daemon.py`.

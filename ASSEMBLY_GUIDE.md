# Luna_Board Assembly Guide

Step-by-step order to assemble Luna_Board without trapping screws, pinching the FFC ribbon, or blocking the pop-out AAA battery tray.

## Before You Start (3D Prints & Hardware Check)
- **3D Prints (`CAD/`):** `KB_Lower_Tray_Base.step`, `KB_Upper_5deg_Shell.step`, `Tablet_Slide_Drawer_Armrest.step`, `EMR_Clear_PETG_Drawing_Plate.step`, `Stylus_Side_C_Clip_Modular.step`, and `KB_Battery_Popout_Tray.step` (Clear PETG for the transparent top deck panel and 1.5 mm drawing plate).
- **Test-Fit Clearances:**
  - Verify the rear USB-C cutout aligns with `J_USBC` (`X = 428 mm`) and the top-deck pill slot (`X = 258 mm, Y = -127 mm`) aligns with `SW_PWR`.
  - Test-slide `KB_Battery_Popout_Tray` dry into the rear bay (`X = 161..215 mm`) before soldering leads. It should click gently past the `0.45 mm` detent bumps (`KB_BatteryBay_SnapStop_L/R`) and travel **`10.0 mm`** outward when released.
- **Heat-Set Inserts:** Press all M3×6 mm brass heat-set inserts while parts are empty and flat:
  - **6×** into the underside perimeter pilot bores (`Ø4.60 mm × 6.50 mm` at `Z = 16.0–22.5 mm`) of `KB_Upper_5deg_Shell` (2× front corners + 4× rear wall)
  - **4×** into the internal keyboard PCB mounting standoffs
  - **8×** into the top-deck perimeter bosses (for the exposed Nothing-style M3×8 mm bolts + anodized red washers)

> **Safety Warning:** Insert a **3.7V 10440 Li-Ion rechargeable cell (AAA size, Ø10.4 × 44.0 mm) ONLY**. Never insert a 1.5V alkaline/NiMH AAA battery or 3.2V LiFePO4 cell into the charging bay.

## 1. Lower Tray & Retractable 16:9 EMR Tablet Drawer
1. Install the **16:9 EMR Tablet PCB** (`../tablet/PCB/luna_board_tablet.kicad_pcb`) into `Tablet_Slide_Drawer_Armrest` with the ferrite shield sheet underneath and the Clear PETG drawing plate on top.
2. Latch the **12-pin 0.5 mm FFC ribbon cable** into `J_TAB_FFC`, keeping the U-bend flat along the internal cable channel (no sharp creases).
3. Lower `Tablet_Slide_Drawer_Armrest` **straight down from the open top** into `KB_Lower_Tray_Base` so its T-rail carriage rests on `KB_RailLip_Bottom_L/R` behind the 2× front corner bosses (`Y = -238.50 mm`). (The wider T-rail tongues won't pass the front bosses horizontally, so always drop the drawer in from above before attaching `KB_Upper_5deg_Shell`.)
4. *(Optional)* Thread the **2× M3×10 mm steel stop-pin screws** up from the underside of `KB_Lower_Tray_Base` (`Y = -232.65 mm`) for an exact `95.0 mm` hard stop—the 2× front corner bosses already act as a built-in retention stop.
5. Test the **dual compliant seesaw end-locks**: pull the drawer to `95.0 mm` until both hooks latch, then pinch the left/right side thumb pads (`KB_EndLock_PinchReleasePad_L/R`) to confirm smooth release and retraction.
6. Attach `Stylus_Side_C_Clip_Modular` to the right side if desired.

## 2. Mating `KB_Lower_Tray_Base` to `KB_Upper_5deg_Shell`
1. Feed the free end of the **12-pin FFC ribbon** up through the bay-ceiling slot in `KB_Upper_5deg_Shell`.
2. Lower `KB_Upper_5deg_Shell` straight down onto `KB_Lower_Tray_Base` along the **`Z = 16.0 mm` clamshell seam** so the downward internal flanges (`KB_UpperShell_CaptureLip_Mid/Top_L/R` and `KB_UpperShell_LockChannelBack_L/R`) drop cleanly inside the lower tray's side walls and capture the drawer rails from above.
3. Flip the assembly over and fasten the two halves with **6× M3×18 mm or M3×20 mm screws** (2× front corners, 4× rear wall) through the underside recessed clearance holes (`Ø6.00 mm × 1.80 mm` recess, `Ø3.30 mm` bore) into the 6× M3×6 mm brass heat-set inserts in `KB_Upper_5deg_Shell`. Tighten evenly without over-torquing PETG.
4. Stick the **4× 3M Bumpon SJ5303 rubber feet** into the underside recesses of `KB_Lower_Tray_Base` (plus 2× on the front underside of the tablet drawer).

## 3. Keyboard PCB & Electronics
1. Inspect the matte-black **4-layer Keyboard PCB** (`PCB/luna_board_keyboard.kicad_pcb`) for solder bridges on `STM32WB5MMG` (`U6`), the **1S BMS** (`DW01A` + `8205A`, `R_BMS1 100Ω`, `R_BMS2 1 kΩ`, `C_BMS 100 nF`), `TP4056` (`R_PROG = 3.9 kΩ` for `~300 mA` charge current), `F1` (`500 mA` PPTC), and `SW_PWR` on `F.Cu` (`258.0, 127.0`).
2. Check the underside `B.Cu` height of **`LED178`, `LED179`, and `LED180`** (`WS2812B-2020`, `~0.9 mm` tall) directly above the AAA battery bay—seat them flush so the **`+0.31 mm` clearance** over the 10440 cell stays intact.
3. Latch the **12-pin FFC ribbon** into `J_FFC` on the keyboard PCB.
4. Route the **1× AAA holder leads** cleanly along the side channel (clear of the drawer rails and ejector springs) and plug into `J_BAT` (JST-PH 2P, double-check polarity).
5. Seat the keyboard PCB onto the `KB_Upper_5deg_Shell` PCB ledges and secure with **4× M3×6 mm black countersunk screws**.
6. Connect the `0.91"` SSD1306 I2C OLED (`0x3C`) to `J1` (Qwiic / `PB6`/`PB7`).

## 4. Top Deck Panel, Switches, Keycaps & Controls
1. Lower the transparent Clear PETG top deck over the keyboard PCB, aligning the `0.91"` OLED window, `RV1` rotary pot shaft, media keys (`SW_REW`, `SW_PLAY`, `SW_FWD`), and the top-deck `SW_PWR` slide actuator (`X = 258 mm, Y = -127 mm`).
2. Fasten the top deck with the **8× exposed SS304 M3×8 mm socket head bolts** seated in the **anodized red M3 countersunk washers**.
3. Press all **70× Geon Lucifer HE magnetic switches** into the plate/PCB, mount the side-printed Contour PBT keycaps, and press the two-piece black + silver volume knob onto `RV1`.

## 5. Spring-Loaded Pop-Out AAA Battery Tray
1. Seat the **1× AAA battery holder** inside `KB_Battery_Popout_Tray` and dress its wire loop inside the rear relief slot so it never snags during the `10.0 mm` stroke.
2. Slip the **2× EasyMech stainless compression springs** (`OD 6 mm × ID 5 mm × L 15 mm`) onto the two internal guide posts inside the rear battery pocket.
3. Align the tray straight with the rear bay rails (`X = 161..215 mm`) and push straight in until `StopLug_L/R` clicks past the `0.45 mm` `SnapStop_L/R` detent bumps.
4. **Installing/swapping the cell:** Press the rear tray face to pop it out (`+10.0 mm`), load the **10440 3.7V Li-Ion cell** negative-end first against the holder spring, and push flush until latched.

## 6. Flashing Firmware, Host Companion & First Power-On

### 6.1 Pre-Flash Power & Charging Check
1. Slide `SW_PWR` **OFF** and plug a **USB-C** cable into `J_USBC`.
2. Measure `+3V3` and `GND` with a multimeter to confirm there are no shorts and the `3.3 V` regulator output is clean before connecting a programmer.
3. Verify `TP4056` charges the 10440 cell cleanly (`~300 mA`, set by `R_PROG = 3.9 kΩ`) with no excessive heat on `TP4056`, `DW01A`, or `8205A`.

### 6.2 Flashing the Cortex-M4 Firmware (`STM32WB5MMG`)
The main keyboard, Hall-effect, RGB, and EMR digitizer firmware lives in `Firmware/luna_board_firmware.ino` with pin mappings in `Firmware/luna_hardware_map.h` and build settings in `Firmware/platformio.ini`.

#### Option A — PlatformIO + ST-Link V2 (Recommended)
1. **Install PlatformIO:** Install the [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode) in VS Code, or install the CLI via `pip install platformio`.
2. **Wire the ST-Link V2** to the keyboard PCB's SWD pads on `U6` (`STM32WB5MMG`):
   - `SWDIO` → `PA13` (pad 25)
   - `SWCLK` → `PA14` (pad 26)
   - `GND` → `GND`
   - Power the board over **USB-C** (or connect `3.3 V` from the ST-Link—do not connect both `3.3 V` and USB power simultaneously if using a non-isolated supply).
3. **Build & Flash** from `submission/keyboard/Firmware/`:
   ```bash
   cd submission/keyboard/Firmware
   pio run -e luna_wb55 -t upload
   ```
   PlatformIO automatically pulls `ststm32` and `fastled/FastLED@^3.7.0` and compiles with USB CDC + HID enabled (`VID 0x0483`, `PID 0x5740`).
   > **Board Variant Note:** `platformio.ini` targets `nucleo_wb55rg_p` (same STM32WB55xx Cortex-M4 64 MHz core) because `platform-ststm32` has no stock `STM32WB5MMG` manifest yet. If you switch to a custom board JSON or Arduino IDE with `stm32duino`, select `STM32WBxx/WB5MMGH/variant_STM32WB5MM_DK` for exact SiP-LGA86 pin definitions.

#### Option B — USB DFU + STM32CubeProgrammer (No ST-Link)
1. Compile the `.bin` image first without uploading:
   ```bash
   cd submission/keyboard/Firmware
   pio run -e luna_wb55
   ```
   The compiled binary is written to `.pio/build/luna_wb55/firmware.bin`.
2. Put `U6` into the STM32 system USB DFU bootloader (`BOOT0` high during reset) and connect over **USB-C** (`PA11`/`PA12`).
3. Open **STM32CubeProgrammer**, select **USB**, connect, and flash `.pio/build/luna_wb55/firmware.bin` at `0x08000000`.

#### Optional — Cortex-M0+ BLE Wireless Stack
The `STM32WB5MMG` runs Bluetooth on its dedicated Cortex-M0+ radio core (BLE HOGP dispatch in `luna_board_firmware.ino` is stubbed for wireless bring-up). Once ready to enable BLE:
1. Open **STM32CubeProgrammer** (over SWD or USB DFU) → **Firmware Upgrade Services (FUS)**.
2. Read the FUS version, update FUS if required, and flash ST's `stm32wb5x_BLE_Stack_full_fw.bin` from `STM32CubeWB` to the M0+ flash region.
3. Re-flash the Cortex-M4 application if needed, then press **`Fn + B`** to toggle USB HID ↔ BLE (`B` key glows Blue = BLE, White = USB).

### 6.3 Running the Host Companion Daemon (Optional)
`Firmware/luna_context_daemon.py` runs on macOS, Windows, or Linux to stream your active foreground app (`CTX:TEXT`, `CTX:CODE`, `CTX:DRAW`, `CTX:BROWSER`) for context-aware Ctrl RGB and your monitor's resolution (`SCREEN:W,H`) for 1:1 physical EMR aspect-ratio mapping.

1. **Install the only dependency:**
   ```bash
   pip install pyserial
   ```
2. **Start the daemon** (auto-detects the Luna_Board USB CDC port):
   ```bash
   python3 submission/keyboard/Firmware/luna_context_daemon.py
   ```
3. **Optional flags & manual port:**
   ```bash
   # Pass a specific serial port and pin the 1:1 drawing zone to the right at 85% scale
   python3 submission/keyboard/Firmware/luna_context_daemon.py /dev/cu.usbmodem14101 --align right --scale 0.85
   ```
   - `--align center|left|right` — positions the 1:1 active drawing area inside the `318.0 × 178.875 mm` coil grid.
   - `--scale 0.50..1.00` — shrinks the active drawing area for faster wrist strokes.
   - **Without the daemon:** The keyboard and tablet still work standalone over USB HID; press **`Fn + C`** to manually cycle `TEXT` / `CODE` / `DRAW` / `BROWSER` Ctrl lighting.

### 6.4 First Power-On & Bring-Up Verification
Slide `SW_PWR` **ON** (and optionally open a `115200` baud serial monitor on the USB CDC port) and run through this checklist:
1. **Hall-Effect Zero-Field Calibration:** Hands off all keys, press **`Fn + Backspace`** to capture clean rest baselines for all 70 Hall sensors.
2. **Switch & Lighting Hotkeys:**
   - **`Fn + R`** — Toggle Rapid Trigger (`R` key: Green = ON, Red = OFF).
   - **`Fn + S`** — Toggle SOCD / Snap Tap on `A/D` & `W/S` (`S` key: Green = ON, Red = OFF).
   - **`Fn + Up / Down`** — Step actuation point (`0.20 mm` – `3.60 mm` in `0.20 mm` increments).
   - **`Fn + Tab`** / **`Fn + Left / Right`** — Cycle RGB modes and adjust brightness.
   - Hold **`Ctrl`** (highlights active-context shortcuts) and **`Ctrl + Alt`** (highlights only `Tab` and `Delete`).
3. **Top-Deck Controls & OLED:** Confirm the `0.91"` SSD1306 OLED (`0x3C` on `PB6`/`PB7`) initializes, `RV1` adjusts volume smoothly, and `SW_REW` / `SW_PLAY` / `SW_FWD` register.
4. **Retractable 16:9 EMR Tablet:** Pull the drawer to `95.0 mm` until both seesaw end-locks engage, confirm cursor tracking and pressure across the `318.0 × 178.875 mm` coil grid, and test pinch-release retraction.
5. **Pop-Out AAA Battery Tray:** Press and release the rear tray face to confirm smooth `10.0 mm` pop-out with no wire snagging or scraping against `LED178/179/180`.

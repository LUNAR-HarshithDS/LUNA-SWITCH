# Luna_SWITCH — Keyboard + EMR Drawing Tablet
<img width="1013" height="813" alt="Screenshot 2026-12-24 at 19 24 44" src="https://github.com/user-attachments/assets/fa20c4b3-2c62-4115-b36a-4146b2dcadd6" />


## What is this project?
it's a cool hall effect keyboard with a drawing tablet for my art needs


## Assembly Guide
See [`ASSEMBLY_GUIDE.md`](ASSEMBLY_GUIDE.md) for the step-by-step theoretical build order, snap-in spring-loaded AAA battery tray notes, and first power-on checklist.



## Repository Structure
- `CAD/` — `LUNA_BOARD_COMPLETE_assembled.step`/`.sc`, `LUNA_BOARD_COMPLETE_disassembled.step`/`.sc`, `KB_Lower_Tray_Base.step`, `KB_Upper_5deg_Shell.step`, `KB_Battery_Popout_Tray.step`, `Tablet_Slide_Drawer_Armrest.step`, `Stylus_Side_C_Clip_Modular.step`, and `SolidCraft_Interactive/`.
- `PCB/` — Matte-black 4-layer KiCad keyboard PCB (`luna_board_keyboard.kicad_pcb`, **0 DRC errors / 0 unconnected**, 20 library-only warnings), synced schematic (`luna_board_keyboard.kicad_sch`), 3D STEP (`luna_board_keyboard.step`), and `gerbers.zip`. (Board 2 16:9 EMR tablet PCB is in `../tablet/PCB/`.)
- `Firmware/` — STM32WB5MMG firmware (`luna_board_firmware.ino`, `luna_hardware_map.h`).
- `Images/` — Rendered 3D assembly, exploded, top, and rear battery tray views.
- `ASSEMBLY_GUIDE.md` — Theoretical step-by-step build and verification guide.
- `BOM.csv` — Complete India-sourced Tier 2 Bill of Materials (`₹22,934 / ~$248.26 USD` incl. 5-pc PCB MOQ & GST; `₹16,545 / ~$179.10 USD` amortized; 46 individually itemized parts with live links).

## Details about some parts 

 GEON Lucifer HE: It's a Hall effect (analog) switch.
NERD STUFF: has an initial force of 40g and a bottom-out force of 45g(whatever that means), a total travel length of 3.7mm; since it's a hall effect switch, it has an infinitely variable pre-travel length of .1 to .37 mm.

<img width="200" height="191" alt="Screenshot 2026-12-23 at 19 04 49" src="https://github.com/user-attachments/assets/c9f97afc-b985-4d65-8813-459fb899bc9b" />

STM32WB5MMG: The brain of the Keyboard
NERD STUFF: 64 MHz dual-core Cortex-M4 and 32 MHz Cortex-M0+ BLE 5.0/5.4 radio, 1 MB Flash memory, 256 KB SRAM, 68 GPIOs, and chip antenna.

 <img width="238" height="154" alt="Screenshot 2026-12-23 at 19 06 12" src="https://github.com/user-attachments/assets/ac6984b4-d7fc-47b8-9ed1-97df832cc5cc" />:

DRV5055A2QDBZR: The actual hall effect sensor(I thought it would come pre-installed with the switch, apparently not)
NERD STUFF:Ratiometric analog Hall sensors (1 per key) that read continuous magnetic field strength for adjustable actuation, Rapid Trigger, and SOCD Snap Tap.

 <img width="211" height="211" alt="Screenshot 2026-12-23 at 19 08 02" src="https://github.com/user-attachments/assets/1e4c21f8-9c1a-41ac-9313-8eb71b735310" />

 CD74HC4067SM96:16-Channel Analog Multiplexers to scan all 70 switches

 <img width="222" height="222" alt="Screenshot 2026-12-23 at 20 46 31" src="https://github.com/user-attachments/assets/f72e88e6-5f4a-4c41-9b95-7d2fc88424c9" />

 Contour Side-Printed Keycap Set: Side-Printed Keycap for pressing(ye, no shi sherlock, what else is a keycap used for)

 <img width="514" height="129" alt="Screenshot 2026-12-23 at 20 48 14" src="https://github.com/user-attachments/assets/ad95c84c-ff43-4a2f-ba9a-9b96d89b3d0b" />
 
 WorldSemi WS2812B-2020 Addressable RGB LEDs: THE BEST PART, COOL SHINY RGB LIGHT(Very Healthy)

 <img width="363" height="274" alt="Screenshot 2026-12-23 at 20 48 44" src="https://github.com/user-attachments/assets/3716ea4f-11ca-443e-91d9-5d772878b20e" />

 GoldenMorning 0.91" 128×32 I2C White OLED: OOOooOOO A screen
 
 <img width="342" height="173" alt="Screenshot 2026-12-23 at 20 49 51" src="https://github.com/user-attachments/assets/26ded7e9-ba69-4ccb-871c-611d9840e7c9" />

 PTV09A-4020F-B103 10kΩ Potentiameter: FOR SOUND
 
 <img width="211" height="225" alt="Screenshot 2026-12-23 at 20 50 36" src="https://github.com/user-attachments/assets/da1e0478-bd4b-47f6-92e9-0c5b2cbc0d8b" />
 
 KKG TK-066 6×6 mm SMD Tactile Switches: Playback buttons, I'm too cool for arrow keys
 
 <img width="155" height="119" alt="Screenshot 2026-12-23 at 20 52 02" src="https://github.com/user-attachments/assets/35748b70-0eb7-4c19-8491-fb3f61ac6a00" />

## Bill of Materials (BOM)
See [`BOM.csv`](BOM.csv) for full itemized pricing, GST/import calculations, and live India distributor links (total **₹22,934 / ~$248.26 USD**, within Hack Club Fabricate Tier 2's $250 limit).


## Declaration of AI 

AI was used in this project to debug, analyse code, and verify whether it would be accepted by fabricate according to their docs

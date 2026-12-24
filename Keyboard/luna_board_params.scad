// ============================================================================
// Luna_Board Shared Parametric Constants (Single Source of Truth — Zero Magic Numbers)
// Synchronized 1:1 with SolidCraft native 2_Tablet_Slide_Drawer.sc & 1_Keyboard_Chassis_Grounded.sc
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================

// --- Board 1 & Board 2 PCB Reference Envelope ---
PCB_X0          = 123.091;
PCB_X1          = 454.141;
PCB_W           = PCB_X1 - PCB_X0;              // 331.050 mm
PCB_THICK       = 1.595;
PCB_CLEAR       = 0.25;

// --- X-Axis Captive C-Channel Rail & FDM PETG Clearances ---
DRAWER_BEZEL    = 2.20;
DRAWER_X0       = PCB_X0 - DRAWER_BEZEL;        // 120.891 mm
DRAWER_X1       = PCB_X1 + DRAWER_BEZEL;        // 456.341 mm
BAY_CLEAR_X     = 0.50;                         // Running clearance between drawer & rail lips
BAY_IN_X0       = DRAWER_X0 - BAY_CLEAR_X;      // 120.391 mm
BAY_IN_X1       = DRAWER_X1 + BAY_CLEAR_X;      // 456.841 mm
TONGUE_PROTR    = 3.20;                         // Captive T-rail carriage protrusion
TONGUE_X0       = DRAWER_X0 - TONGUE_PROTR;     // 117.691 mm
TONGUE_X1       = DRAWER_X1 + TONGUE_PROTR;     // 459.541 mm
RAIL_CLEAR_X    = 0.40;                         // Clearance to outer chassis wall
RAIL_BACK_X0    = TONGUE_X0 - RAIL_CLEAR_X;     // 117.291 mm
RAIL_BACK_X1    = TONGUE_X1 + RAIL_CLEAR_X;     // 459.941 mm
OUTER_WALL_T    = 3.60;
OUT_X0          = RAIL_BACK_X0 - OUTER_WALL_T;  // 113.691 mm
OUT_X1          = RAIL_BACK_X1 + OUTER_WALL_T;  // 463.541 mm
IN_X0           = PCB_X0 - PCB_CLEAR;           // 122.841 mm
IN_X1           = PCB_X1 + PCB_CLEAR;           // 454.391 mm

// --- Y-Axis Keyboard Envelope & Retractable 95.0 mm Travel ---
Y_KB_FRONT_PCB  = -242.100;
Y_KB_REAR_PCB   = -115.337;
KB_WALL         = 4.00;
KB_IN_Y0        = Y_KB_FRONT_PCB - PCB_CLEAR;   // -242.350 mm
KB_IN_Y1        = Y_KB_REAR_PCB  + PCB_CLEAR;   // -115.087 mm
KB_OUT_Y0       = KB_IN_Y0 - KB_WALL;           // -246.350 mm
KB_OUT_Y1       = KB_IN_Y1 + KB_WALL;           // -111.087 mm

PLATE_W         = PCB_W - 0.40;                 // 330.650 mm
PLATE_H_169     = 185.99;                       // Exact 16:9 drawing surface
RAMP_DEPTH      = 14.00;
DRAWER_BODY     = PLATE_H_169 + 6.00;           // 191.99 mm
Y_REAR_STOWED   = -119.00;
SLIDE_TRAVEL    = 95.00;                        // Positive lock at longest point (95.0 mm)
Y_REAR_EXT      = Y_REAR_STOWED - SLIDE_TRAVEL; // -214.00 mm
CARRIAGE_LEN    = 17.00;                        // Captive T-rail carriage length

// --- ISO M3 Hardware & Removable Steel Stop Pins ---
M3_CLEAR_R      = 1.65;                         // ISO M3 clearance hole (Ø3.30 mm)
M3_INSERT_R     = 2.30;                         // M3x6mm brass heat-set insert pilot (Ø4.60 mm)
STOP_PIN_R      = 1.50;                         // M3x10mm SS304 socket-head stop screw
STOP_PIN_CLEAR  = 0.15;                         // Axial clearance before carriage hard-stop
STOP_PIN_Y      = Y_REAR_EXT - CARRIAGE_LEN - STOP_PIN_CLEAR - STOP_PIN_R; // -232.65 mm
STOP_PIN_X_L    = (RAIL_BACK_X0 + BAY_IN_X0) / 2.0; // 118.841 mm
STOP_PIN_X_R    = (BAY_IN_X1 + RAIL_BACK_X1) / 2.0; // 458.391 mm

// --- Z-Axis Vertical Stackup (Z_desk = 0.00 mm) ---
Z_FOOT_H        = 1.50;
Z_BASE_BOT      = 1.50;
Z_BASE_TOP      = 4.20;
Z_DRAWER_Z0     = 4.60;
Z_DRAWER_FLR    = 7.40;
Z_TAB_PCB_B     = 9.90;
Z_PETG_Z0       = 11.65;
Z_PETG_Z1       = 13.15;
Z_BAY_CEIL      = 16.00;
Z_BAY_WALL_T    = 18.00;
Z_KB_RIM        = 11.595;

// --- First-Class Compliant PETG Seesaw Rocker End-Lock (Longest Point = 95.0 mm) ---
RATCHET_Z0      = 9.00;
RATCHET_Z1      = 11.80;
LOCK_Z0         = 9.20;                         // 0.20 mm vertical clearance in channel
LOCK_Z1         = 11.60;
LOCK_PROTR      = 1.80;                         // Drawer lock rib protrusion (1.26 mm radial engagement)
LOCK_PLAY_Y     = 0.35;                         // 0.35 mm axial clearance on both faces of hook
HOOK_Y0         = -226.00;                      // 90-deg front locking wall (blocks +Y retraction)
HOOK_FLAT_Y1    = -223.20;                      // 2.80 mm full-depth shear flat
HOOK_Y1         = -222.00;                      // Lead-in ramp ends strictly at -222.00 (0.35 mm clear of rear rib)
HOOK_CLEAR_WALL = 0.54;                         // 0.54 mm radial clearance to drawer wall
LEVER_T         = 1.20;
FULCRUM_Y0      = -216.00;
FULCRUM_Y1      = -212.50;
RELEASE_BTN_Y0  = -210.00;
RELEASE_BTN_Y1  = -201.00;
RELEASE_BTN_CLR = 0.35;
RELEASE_BTN_PRO = 0.80;

// --- Radii ---
R_CASE_OUT      = 11.0;
R_CASE_IN       = 6.0;
R_DRAWER_OUT    = 8.5;
R_PLATE         = 6.0;

// --- Top Control Strip: Two-Tone Rotary Potentiometer Knob & Top Slide Switch ---
RV1_X               = 154.00;
RV1_Y               = -127.50;
KNOB_OD             = 14.00;                    // Cylindrical black sleeve + silver cap OD
KNOB_SHAFT_BORE_D   = 6.25;                     // 0.25 mm slip-fit over Ø6.00 mm Bourns PTV09A shaft
KNOB_BUSHING_BORE_D = 7.50;                     // 0.50 mm clearance over Ø7.00 mm bushing
KNOB_BASE_Z         = 12.20;                    // 0.605 mm running air gap above top plate (Z=11.595)
KNOB_BODY_H         = 10.60;                    // Black cylindrical body (Z=12.20..22.80, encloses 21.60 mm shaft)
KNOB_CAP_H          = 2.00;                     // Brushed silver flat circular cap (Z=22.80..24.80)

SLIDER_X            = 258.00;                   // Clear of X=232 shroud screw & X=305..343 OLED
SLIDER_Y            = -127.00;                  // Aligned with SW_REW / SW_PLAY / SW_FWD row
SLIDER_SLOT_L       = 16.00;
SLIDER_SLOT_W       = 4.40;
SLIDER_BEZEL_L      = 19.60;
SLIDER_BEZEL_W      = 7.60;
SLIDER_ACT_X        = 254.40;                   // Left detent position
SLIDER_ACT_L        = 6.20;
SLIDER_ACT_W        = 3.60;                     // 0.40 mm per-side running clearance in 4.40 mm slot
SLIDER_ACT_R        = 0.90;

// --- Lower-Tray to Upper-Shell 6x Perimeter M3 Fasteners (M3x20mm CSK + M3x6mm Brass Inserts) ---
CASE_M3_CLEAR_R     = M3_CLEAR_R;               // Ø3.30 mm through-bore in lower tray (Z=1.50..16.00)
CASE_M3_CSK_R       = 3.00;                     // Ø6.00 mm x 1.80 mm underside head recess (Z=1.50..3.30)
CASE_M3_INSERT_R    = M3_INSERT_R;              // Ø4.60 mm x 6.50 mm brass heat-set bore in upper shell (Z=16.00..22.50)
CASE_BOSS_FRONT_R   = 2.75;                     // Ø5.50 mm front corner pillar (clear of drawer & R11 fillet)
CASE_BOSS_REAR_R    = 3.50;                     // Ø7.00 mm rear wall pillar (0.90 mm clear of stowed drawer)
CASE_MOUNT_FRONT    = [[117.80, -238.50], [459.432, -238.50]];
CASE_MOUNT_REAR     = [[135.00, -114.60], [240.00, -114.60], [335.00, -114.60], [442.00, -114.60]];

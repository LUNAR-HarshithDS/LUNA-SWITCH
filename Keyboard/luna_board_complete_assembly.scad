// ============================================================================
// Luna_Board Master Assembly — Slide-Out 16:9 EMR Tablet + 5.0° G2 Keyboard
//   - Slide SLIDE_OUT between 0.0 (Stowed under keyboard)
//     and 1.0 (Fully slid out 95.0 mm & positively locked into dual seesaw end-locks)!
//   - Right-side snap-on compliant stylus C-clip (NO magnets!)
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
SLIDE_OUT = 0.0;   // [0.0 : 0.05 : 1.0]
EXPLODED  = false;

use <luna_g2_lib.scad>
use <luna_board_casing_16x9.scad>
use <tablet_slide_drawer_16x9.scad>
use <media_control_shroud_and_caps.scad>

dz_case   = EXPLODED ? -16.0 : 0.0;
dz_drawer = EXPLODED ? -4.0  : 0.0;
dz_shroud = EXPLODED ?  24.0 : 0.0;
dz_caps   = EXPLODED ?  38.0 : 0.0;

// 1. 5.0° G2 Keyboard Housing + Drawer Bay + Side Pen C-Clip + 4x Silicone Feet
translate([0, 0, dz_case]) {
    color([0.22, 0.24, 0.28]) luna_board_casing_16x9();
    silicone_desk_feet_4x();
}

// 2. Retractable 16:9 EMR Tablet Drawer (Board 2 PCB + Clear PETG + 4x Nothing Screws)
translate([0, 0, dz_drawer])
    tablet_slide_drawer(SLIDE_OUT);

// 3. Board 1: 65% Keyboard 4-Layer PCB (tilted 5.0° inside upper bay)
kb_deck_5deg()
    color([0.13, 0.44, 0.27])
        translate([123.091, -242.100, 0.0])
            cube([331.05, 126.76, 1.595]);

// 4. Single-Body G2 Media Control Shroud + 3.2" IPS LCD + 4x Nothing Screws (tilted 5.0°)
translate([0, 0, dz_shroud])
    kb_deck_5deg() {
        color([0.17, 0.19, 0.22]) media_shroud_panel();
        ips_lcd_module();
        shroud_nothing_screws();
    }
translate([0, 0, dz_caps])
    kb_deck_5deg()
        media_caps_and_knob();

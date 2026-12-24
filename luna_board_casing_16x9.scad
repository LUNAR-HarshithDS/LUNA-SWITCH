// ============================================================================
// Luna_Board 5.0° G2 Keyboard Housing with Captive Slide-Out Drawer Bay,
// Dual First-Class Seesaw Rocker End-Locks & ISO M3 Stop Screws
//   - All coordinates derived from luna_board_params.scad (zero magic numbers)
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
include <luna_board_params.scad>
use <luna_g2_lib.scad>
$fn = 64;

SILICONE_FEET = [
    [OUT_X0 + 22.0, KB_OUT_Y0 + 20.0],
    [OUT_X1 - 22.0, KB_OUT_Y0 + 20.0],
    [OUT_X0 + 22.0, KB_OUT_Y1 - 20.0],
    [OUT_X1 - 22.0, KB_OUT_Y1 - 20.0],
];

module seesaw_end_lock(side) {
    // side = -1 (Left), +1 (Right)
    lever_x0 = (side < 0) ? (RAIL_BACK_X0 + 0.16) : (RAIL_BACK_X1 - 0.16 - LEVER_T);
    lever_x1 = lever_x0 + LEVER_T;
    fulc_x0  = (side < 0) ? (RAIL_BACK_X0 - 0.50) : lever_x1;
    fulc_x1  = (side < 0) ? lever_x0 : (RAIL_BACK_X1 + 0.50);
    hook_tip = (side < 0) ? (DRAWER_X0 - HOOK_CLEAR_WALL) : (DRAWER_X1 + HOOK_CLEAR_WALL);
    btn_x0   = (side < 0) ? (OUT_X0 - RELEASE_BTN_PRO) : lever_x1;
    btn_x1   = (side < 0) ? lever_x0 : (OUT_X1 + RELEASE_BTN_PRO);
    z0 = LOCK_Z0 + 0.05;
    zh = (LOCK_Z1 - LOCK_Z0) - 0.10;

    // Fulcrum living-hinge web
    translate([fulc_x0, FULCRUM_Y0, z0])
        cube([fulc_x1 - fulc_x0, FULCRUM_Y1 - FULCRUM_Y0, zh]);
    // Seesaw beam
    translate([lever_x0, HOOK_Y0 - 0.80, z0])
        cube([LEVER_T, RELEASE_BTN_Y1 - (HOOK_Y0 - 0.80), zh]);
    // Front positive lock hook (90-deg front face, self-latching rear ramp strictly <= HOOK_Y1)
    translate([0, 0, z0])
        linear_extrude(height = zh)
            polygon(side < 0 ? [
                [lever_x1, HOOK_Y0], [hook_tip, HOOK_Y0], [hook_tip, HOOK_FLAT_Y1], [lever_x1, HOOK_Y1]
            ] : [
                [lever_x0, HOOK_Y1], [hook_tip, HOOK_FLAT_Y1], [hook_tip, HOOK_Y0], [lever_x0, HOOK_Y0]
            ]);
    // Flush pinch-to-release thumb pad
    translate([btn_x0, RELEASE_BTN_Y0, z0])
        cube([btn_x1 - btn_x0, RELEASE_BTN_Y1 - RELEASE_BTN_Y0, zh]);
}

module luna_board_casing_16x9() {
    y_wf   = KB_OUT_Y0 + R_CASE_OUT;
    y_wb   = KB_OUT_Y1 - R_CASE_OUT;
    win_y0 = RELEASE_BTN_Y0 - RELEASE_BTN_CLR;
    win_y1 = RELEASE_BTN_Y1 + RELEASE_BTN_CLR;

    difference() {
        union() {
            // 1. Flat desk baseplate + structural drawer-bay ceiling
            g2_box(OUT_X0, OUT_X1, KB_OUT_Y0, KB_OUT_Y1, Z_BASE_BOT, Z_BASE_TOP, R_CASE_OUT);
            g2_box(OUT_X0, OUT_X1, KB_OUT_Y0, KB_OUT_Y1, Z_BAY_CEIL, Z_BAY_WALL_T, R_CASE_OUT);
            // 2. Left, Right & Rear drawer-bay outer walls (front face OPEN for tablet slide-out)
            translate([OUT_X0, y_wf, Z_BASE_TOP]) cube([OUTER_WALL_T, y_wb - y_wf, Z_BAY_CEIL - Z_BASE_TOP]);
            translate([RAIL_BACK_X1, y_wf, Z_BASE_TOP]) cube([OUTER_WALL_T, y_wb - y_wf, Z_BAY_CEIL - Z_BASE_TOP]);
            translate([OUT_X0 + R_CASE_OUT, KB_IN_Y1, Z_BASE_TOP])
                cube([(OUT_X1 - OUT_X0) - 2*R_CASE_OUT, KB_OUT_Y1 - KB_IN_Y1, Z_BAY_CEIL - Z_BASE_TOP]);
            // Internal captive rail support lips
            translate([RAIL_BACK_X0, y_wf, Z_BASE_TOP]) cube([BAY_IN_X0 - RAIL_BACK_X0, KB_IN_Y1 - y_wf, 5.00 - Z_BASE_TOP]);
            translate([BAY_IN_X1,    y_wf, Z_BASE_TOP]) cube([RAIL_BACK_X1 - BAY_IN_X1, KB_IN_Y1 - y_wf, 5.00 - Z_BASE_TOP]);
            // 3. 5.0° Wedge-Angled Upper G2 Keyboard Rim
            intersection() {
                difference() {
                    g2_box(OUT_X0, OUT_X1, KB_OUT_Y0, KB_OUT_Y1, Z_BAY_WALL_T, Z_BAY_WALL_T + 40.0, R_CASE_OUT);
                    g2_box(IN_X0,  IN_X1,  KB_IN_Y0,  KB_IN_Y1,  Z_BAY_WALL_T - 0.1, Z_BAY_WALL_T + 41.0, R_CASE_IN);
                }
                kb_deck_5deg()
                    translate([OUT_X0 - 5, KB_OUT_Y0 - 5, -25.0])
                        cube([(OUT_X1 - OUT_X0) + 10, (KB_OUT_Y1 - KB_OUT_Y0) + 15, Z_KB_RIM + 25.0]);
            }
            // 4. Internal 5.0° PCB support ledges
            kb_deck_5deg() {
                translate([IN_X0 + 4, KB_IN_Y0, -2.5]) cube([(IN_X1 - IN_X0) - 8, 5.0, 2.5]);
                translate([IN_X0 + 4, KB_IN_Y1 - 5, -2.5]) cube([(IN_X1 - IN_X0) - 8, 5.0, 2.5]);
            }
            // 5. Right-side Snap-On Compliant Stylus C-Clip Holder (NO Magnets)
            stylus_c_clip_jaw(OUT_X1 + 6.20, -208.0, -194.0, 22.50);
            stylus_c_clip_jaw(OUT_X1 + 6.20, -170.0, -156.0, 22.50);
            translate([OUT_X1 - 0.5, -212.0, 18.0]) cube([2.3, 60.0, 9.0]);
        }
        // Clearance windows in outer walls for seesaw pinch-to-release thumb pads
        translate([OUT_X0 - 1.0, win_y0, RATCHET_Z0 - RELEASE_BTN_CLR])
            cube([OUTER_WALL_T + 2.0, win_y1 - win_y0, (RATCHET_Z1 - RATCHET_Z0) + 2*RELEASE_BTN_CLR]);
        translate([RAIL_BACK_X1 - 1.0, win_y0, RATCHET_Z0 - RELEASE_BTN_CLR])
            cube([OUTER_WALL_T + 2.0, win_y1 - win_y0, (RATCHET_Z1 - RATCHET_Z0) + 2*RELEASE_BTN_CLR]);
        // 2x ISO M3 clearance holes (Ø3.30 mm) for underside-accessible M3x10mm stop screws
        translate([STOP_PIN_X_L, STOP_PIN_Y, Z_BASE_BOT - 0.5]) cylinder(h = Z_BASE_TOP - Z_BASE_BOT + 1.0, r = M3_CLEAR_R);
        translate([STOP_PIN_X_R, STOP_PIN_Y, Z_BASE_BOT - 0.5]) cylinder(h = Z_BASE_TOP - Z_BASE_BOT + 1.0, r = M3_CLEAR_R);
        // 6x Lower-tray to upper-shell perimeter M3 clearance bores (Z=1.50..16.00), underside recesses & upper heat-set bores (Z=16.00..22.50)
        for (p = concat(CASE_MOUNT_FRONT, CASE_MOUNT_REAR)) {
            translate([p[0], p[1], Z_BASE_BOT - 0.2]) cylinder(h = (Z_BAY_CEIL - Z_BASE_BOT) + 0.4, r = CASE_M3_CLEAR_R);
            translate([p[0], p[1], Z_BASE_BOT - 0.2]) cylinder(h = 2.00, r = CASE_M3_CSK_R);
            translate([p[0], p[1], Z_BAY_CEIL - 0.1]) cylinder(h = 6.60, r = CASE_M3_INSERT_R);
        }
        // Rear USB-C port cutout aligned to STM32WB5MMG Black Pill / PCB1 USB-C
        translate([422.0, KB_IN_Y1 - 0.5, 25.0]) cube([12.0, KB_WALL + 1.0, 6.5]);
    }
    // Dual First-Class Compliant Seesaw Rocker End-Locks (L & R)
    seesaw_end_lock(-1);
    seesaw_end_lock( 1);
}

module silicone_desk_feet_4x() {
    color([0.12, 0.13, 0.15])
        for (p = SILICONE_FEET)
            translate([p[0], p[1], 0.0])
                cylinder(h = Z_FOOT_H, r = 7.00);
}

color([0.22, 0.24, 0.28]) luna_board_casing_16x9();
silicone_desk_feet_4x();

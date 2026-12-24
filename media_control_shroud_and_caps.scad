// ============================================================================
// Luna_Board Single-Body G2 Media Control Shroud Panel + Nothing-Style Screws
// Synchronized 1:1 with SolidCraft 1_Keyboard_Chassis_Grounded.sc
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
include <luna_board_params.scad>
use <luna_g2_lib.scad>
$fn = 64;

X0 = 123.091; X1 = 454.141;
Y0 = -141.000; Y1 = -115.337;
Y_SKIRT = -139.200; Z_TOP = 11.595; Z_BOT = 9.395; Z_SKIRT_BOT = 2.095;
RV1_R = 7.80;
SW_POS = [[174.00, -127.00], [188.00, -127.00], [202.00, -127.00]];
BTN_W  = 9.20;
SHROUD_SCREWS = [[131.19, -123.29], [232.00, -123.29], [416.00, -123.29], [445.52, -123.29]];
LCD_X = 324.00; LCD_Y = -127.60; LCD_W = 80.00; LCD_H = 18.00;

module _pill_slot_2d(cx, cy, length, width) {
    r = width / 2.0;
    dx = max(0.0, length / 2.0 - r);
    hull() {
        translate([cx - dx, cy]) circle(r = r);
        translate([cx + dx, cy]) circle(r = r);
    }
}

module media_shroud_panel() {
    difference() {
        union() {
            g2_box(X0, X1, Y0, Y1, Z_BOT, Z_TOP, 5.5);
            translate([X0 + 5.5, Y0, Z_SKIRT_BOT])
                cube([(X1 - X0) - 2*5.5, Y_SKIRT - Y0, Z_BOT - Z_SKIRT_BOT]);
        }
        translate([RV1_X, RV1_Y, Z_BOT - 1.0]) cylinder(h = (Z_TOP - Z_BOT) + 2.0, r = RV1_R);
        for (p = SHROUD_SCREWS) translate([p[0], p[1], Z_BOT - 1.0]) cylinder(h = (Z_TOP - Z_BOT) + 2.0, r = 1.60);
        for (p = SW_POS) g2_box(p[0]-BTN_W/2, p[0]+BTN_W/2, p[1]-BTN_W/2, p[1]+BTN_W/2, Z_BOT - 1.0, Z_TOP + 1.0, 2.0);
        translate([0, 0, Z_BOT - 1.0]) linear_extrude(height = (Z_TOP - Z_BOT) + 2.0)
            _pill_slot_2d(SLIDER_X, SLIDER_Y, SLIDER_SLOT_L, SLIDER_SLOT_W);
        g2_box(LCD_X-LCD_W/2, LCD_X+LCD_W/2, LCD_Y-LCD_H/2, LCD_Y+LCD_H/2, Z_BOT - 1.0, Z_TOP + 1.0, 3.2);
    }
}
module media_caps_and_knob() {
    // Two-piece cylindrical matte-black rotary potentiometer knob + brushed silver flat cap
    color([0.08, 0.085, 0.095])
        difference() {
            translate([RV1_X, RV1_Y, KNOB_BASE_Z])
                cylinder(h = KNOB_BODY_H, d = KNOB_OD);
            translate([RV1_X, RV1_Y, KNOB_BASE_Z - 0.2])
                cylinder(h = 9.90, d = KNOB_SHAFT_BORE_D);
            translate([RV1_X, RV1_Y, KNOB_BASE_Z - 0.2])
                cylinder(h = 1.50, d = KNOB_BUSHING_BORE_D);
        }
    color([0.84, 0.855, 0.88])
        translate([RV1_X, RV1_Y, KNOB_BASE_Z + KNOB_BODY_H])
            cylinder(h = KNOB_CAP_H, d = KNOB_OD);
    // 3x tactile media switch caps
    color([0.08, 0.085, 0.095])
        for (p = SW_POS) g2_box(p[0]-4.0, p[0]+4.0, p[1]-4.0, p[1]+4.0, Z_BOT - 2.0, Z_BOT + 4.2, 2.0);
    // Top-mounted horizontal slide switch recessed bezel + actuator
    color([0.08, 0.085, 0.095]) {
        difference() {
            translate([0, 0, 7.20]) linear_extrude(height = 2.195)
                _pill_slot_2d(SLIDER_X, SLIDER_Y, SLIDER_BEZEL_L, SLIDER_BEZEL_W);
            translate([0, 0, 8.00]) linear_extrude(height = 2.00)
                _pill_slot_2d(SLIDER_X, SLIDER_Y, SLIDER_SLOT_L, SLIDER_SLOT_W);
        }
        g2_box(SLIDER_ACT_X - SLIDER_ACT_L/2, SLIDER_ACT_X + SLIDER_ACT_L/2,
               SLIDER_Y - SLIDER_ACT_W/2, SLIDER_Y + SLIDER_ACT_W/2,
               8.30, 14.80, SLIDER_ACT_R);
    }
}
module ips_lcd_module() {
    color([0.11, 0.37, 0.24]) translate([LCD_X-43.0, LCD_Y-10.3, Z_BOT - 2.4]) cube([86.0, 20.6, 2.0]);
    color([0.07, 0.68, 0.86]) translate([LCD_X-39.8, LCD_Y-8.8,  Z_BOT - 0.4]) cube([79.6, 17.6, (Z_TOP-0.2)-(Z_BOT-0.4)]);
}
module shroud_nothing_screws() {
    for (p = SHROUD_SCREWS) nothing_exposed_m3_fastener(p[0], p[1], Z_TOP);
}

color([0.17, 0.19, 0.22]) media_shroud_panel();
media_caps_and_knob(); ips_lcd_module(); shroud_nothing_screws();

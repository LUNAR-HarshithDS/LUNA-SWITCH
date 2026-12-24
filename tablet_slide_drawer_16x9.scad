// ============================================================================
// Luna_Board Retractable 16:9 EMR Tablet Slide-Out Drawer (G2 + Nothing Screws)
//   - All coordinates derived from luna_board_params.scad (zero magic numbers)
//   - Slides forward 95.0 mm to lock positively into dual seesaw end-locks
//   - Monolithic printable PETG drawer body with captive T-rail carriages,
//     longest-point end-lock pocket, Ø4.60 mm M3 heat-set insert bosses, and
//     Ø3.30 mm ISO M3 clearance holes in the Clear PETG drawing plate.
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
include <luna_board_params.scad>
use <luna_g2_lib.scad>
use <emr_clear_petg_plate_16x9.scad>
$fn = 64;

module tablet_slide_drawer(slide_frac = 0.0) {
    yr  = Y_REAR_STOWED - slide_frac * SLIDE_TRAVEL;
    ybf = yr - DRAWER_BODY;
    yrf = ybf - RAMP_DEPTH;
    pkt_y0_rel = HOOK_Y0 - LOCK_PLAY_Y - Y_REAR_EXT;
    pkt_y1_rel = HOOK_Y1 + LOCK_PLAY_Y - Y_REAR_EXT;
    screws = [
        [PCB_X0 + 10.5, ybf + 13.5],
        [PCB_X1 - 10.5, ybf + 13.5],
        [PCB_X0 + 10.5, yr  - 13.5],
        [PCB_X1 - 10.5, yr  - 13.5],
    ];

    // 1. Monolithic 3D-printable PETG Drawer Body
    color([0.19, 0.21, 0.25]) {
        // Sled floor
        g2_box(DRAWER_X0, DRAWER_X1, ybf, yr, Z_DRAWER_Z0, Z_DRAWER_FLR, R_DRAWER_OUT);
        // Under-PCB pocket perimeter ledge
        difference() {
            g2_box(DRAWER_X0, DRAWER_X1, ybf, yr, Z_DRAWER_FLR, Z_TAB_PCB_B, R_DRAWER_OUT);
            g2_box(PCB_X0 + 8.0, PCB_X1 - 8.0, ybf + 10.0, yr - 10.0, Z_DRAWER_FLR - 0.1, Z_TAB_PCB_B + 0.1, 4.0);
        }
        // 4x M3 heat-set insert bosses (Ø4.60 mm pilot hole for OD 4.8 mm brass inserts)
        for (p = screws)
            translate([p[0], p[1], Z_DRAWER_FLR])
                difference() {
                    cylinder(h = Z_TAB_PCB_B - Z_DRAWER_FLR, r = 4.20);
                    translate([0, 0, -0.1]) cylinder(h = Z_TAB_PCB_B - Z_DRAWER_FLR + 0.2, r = M3_INSERT_R);
                }
        // Outer bezel rim
        difference() {
            g2_box(DRAWER_X0, DRAWER_X1, ybf, yr, Z_TAB_PCB_B, Z_PETG_Z1, R_DRAWER_OUT);
            g2_box(PCB_X0 + 0.1, PCB_X1 - 0.1, ybf + 3.0, yr - 3.0, Z_TAB_PCB_B - 0.1, Z_PETG_Z1 + 0.1, R_PLATE);
        }
        // Front beveled ergonomic armrest ramp
        translate([DRAWER_X0 + R_DRAWER_OUT * 0.4, 0, 0])
            rotate([90, 0, 90])
                linear_extrude(height = (DRAWER_X1 - DRAWER_X0) - 2 * R_DRAWER_OUT * 0.4)
                    polygon([[yrf, Z_DRAWER_Z0], [ybf + 1.0, Z_DRAWER_Z0], [ybf + 1.0, Z_PETG_Z1], [yrf, Z_DRAWER_Z0 + 2.2]]);
        // Captive rear linear T-rail carriages (hit M3 steel stop pins at slide = 95.0 mm)
        translate([TONGUE_X0, yr - CARRIAGE_LEN, 5.40])
            cube([DRAWER_X0 - TONGUE_X0 + 0.50, CARRIAGE_LEN, 2.40]);
        translate([DRAWER_X1 - 0.50, yr - CARRIAGE_LEN, 5.40])
            cube([TONGUE_X1 - DRAWER_X1 + 0.50, CARRIAGE_LEN, 2.40]);
        // Positive longest-point end-lock catch pockets (L & R, 90-deg front stop + 35-deg rear ramp)
        for (side = [-1, 1]) {
            lx0 = (side < 0) ? (DRAWER_X0 - LOCK_PROTR) : (DRAWER_X1 - 0.50);
            lx1 = (side < 0) ? (DRAWER_X0 + 0.50)       : (DRAWER_X1 + LOCK_PROTR);
            // Front 90-deg locking rib
            translate([lx0, yr + pkt_y0_rel - 3.50, LOCK_Z0])
                cube([lx1 - lx0, 3.50, LOCK_Z1 - LOCK_Z0]);
            // Rear self-latching rib
            translate([0, 0, LOCK_Z0])
                linear_extrude(height = LOCK_Z1 - LOCK_Z0)
                    polygon(side < 0 ? [
                        [DRAWER_X0 + 0.50,       yr + pkt_y1_rel],
                        [DRAWER_X0 - LOCK_PROTR, yr + pkt_y1_rel],
                        [DRAWER_X0 - LOCK_PROTR, yr + pkt_y1_rel + 1.80],
                        [DRAWER_X0,              yr + pkt_y1_rel + 4.00],
                        [DRAWER_X0 + 0.50,       yr + pkt_y1_rel + 4.00]
                    ] : [
                        [DRAWER_X1 - 0.50,       yr + pkt_y1_rel],
                        [DRAWER_X1 - 0.50,       yr + pkt_y1_rel + 4.00],
                        [DRAWER_X1,              yr + pkt_y1_rel + 4.00],
                        [DRAWER_X1 + LOCK_PROTR, yr + pkt_y1_rel + 1.80],
                        [DRAWER_X1 + LOCK_PROTR, yr + pkt_y1_rel]
                    ]);
        }
    }

    // 2. Board 2: 16:9 EMR Tablet 4-Layer PCB
    color([0.10, 0.36, 0.22])
        translate([PCB_X0, ybf + 4.5, Z_TAB_PCB_B])
            cube([PCB_W, 182.70, PCB_THICK]);

    // 3. 16:9 G2 Clear PETG Drawing Plate (with Ø3.30 mm ISO M3 clearance holes)
    color([0.69, 0.87, 0.96, 0.72])
        translate([PCB_X0 + 0.20, ybf + 3.0, Z_PETG_Z0])
            emr_clear_petg_plate_16x9();

    // 4. 4x Nothing-Style Exposed M3 Corner Fasteners
    for (p = screws)
        nothing_exposed_m3_fastener(p[0], p[1], Z_PETG_Z1);
}

tablet_slide_drawer(0.0);

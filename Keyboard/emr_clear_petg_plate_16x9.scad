// ============================================================================
// Luna_Board 16:9 3D-Printable Clear PETG Drawing Plate (G2 Corners + Exposed M3)
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
use <luna_g2_lib.scad>
$fn = 64;
PLATE_W = 330.65; PLATE_H = 185.99; THICK = 1.50; INSET = 10.30;

module emr_clear_petg_plate_16x9() {
    difference() {
        linear_extrude(height = THICK) g2_rect_2d(PLATE_W, PLATE_H, 6.0);
        for (p = [[INSET, INSET], [PLATE_W-INSET, INSET], [INSET, PLATE_H-INSET], [PLATE_W-INSET, PLATE_H-INSET]])
            translate([p[0], p[1], -0.5]) cylinder(h = THICK + 1.0, r = 1.60);
    }
}
color([0.69, 0.87, 0.96, 0.72]) emr_clear_petg_plate_16x9();

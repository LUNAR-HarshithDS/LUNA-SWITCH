// ============================================================================
// Luna_Board G2 Curvature, 5.0° Keyboard Transform, Side Pen C-Clip & Nothing Screws
// Units: millimeters (mm) | OpenSCAD 2021.01+
// ============================================================================
$fn = 64;
G2_P       = 3.2;
KB_TILT    = 5.0;
Y_PIVOT    = -242.100;
Z_KB_PCB0  = 16.80;

function _g2_corner_pts(cx, cy, r, a0, a1, n=12, p=G2_P) = [
    for (k = [0 : n])
        let(
            t  = a0 + (a1 - a0) * (k / n),
            ct = cos(t), st = sin(t),
            sx = (ct >= 0 ? 1 : -1) * pow(abs(ct), 2 / p),
            sy = (st >= 0 ? 1 : -1) * pow(abs(st), 2 / p)
        )
        [cx + r * sx, cy + r * sy]
];

module g2_rect_2d(w, h, r, n=12, p=G2_P) {
    rr = min(r, w * 0.45, h * 0.45);
    pts = concat(
        _g2_corner_pts(w - rr, rr,     rr, -90,   0, n, p),
        _g2_corner_pts(w - rr, h - rr, rr,   0,  90, n, p),
        _g2_corner_pts(rr,     h - rr, rr,  90, 180, n, p),
        _g2_corner_pts(rr,     rr,     rr, 180, 270, n, p)
    );
    polygon(points = pts);
}

module g2_box(x0, x1, y0, y1, z0, z1, r, n=12) {
    translate([x0, y0, z0])
        linear_extrude(height = z1 - z0)
            g2_rect_2d(x1 - x0, y1 - y0, r, n);
}

module kb_deck_5deg() {
    translate([0, Y_PIVOT, Z_KB_PCB0])
        rotate([KB_TILT, 0, 0])
            translate([0, -Y_PIVOT, 0])
                children();
}

// Compliant snap-on C-clip stylus jaw (Ø9.5mm EMR pen, opens outward +X, NO magnets!)
module stylus_c_clip_jaw(cx, y0, y1, cz, r_in=4.70, wall=2.40, open_deg=52) {
    translate([cx, y0, cz])
        rotate([-90, 0, 0])
            linear_extrude(height = y1 - y0)
                difference() {
                    circle(r = r_in + wall);
                    circle(r = r_in);
                    polygon([[0, 0], [(r_in+wall+2)*cos(open_deg), (r_in+wall+2)*sin(open_deg)],
                             [(r_in+wall+2), 0], [(r_in+wall+2)*cos(-open_deg), (r_in+wall+2)*sin(-open_deg)]]);
                }
}

module nothing_exposed_m3_fastener(cx, cy, z_surf) {
    translate([cx, cy, z_surf]) {
        color([0.78, 0.80, 0.84])
            difference() {
                union() {
                    translate([0, 0, -0.15]) cylinder(h = 0.40, r = 4.20);
                    translate([0, 0,  0.25]) cylinder(h = 0.20, r1 = 4.20, r2 = 3.95);
                }
                translate([0, 0, -0.30]) cylinder(h = 1.00, r = 3.00);
            }
        color([0.90, 0.20, 0.16])
            difference() {
                translate([0, 0, 0.05]) cylinder(h = 0.50, r = 3.20);
                translate([0, 0, 0.00]) cylinder(h = 0.65, r = 2.75);
            }
        color([0.88, 0.90, 0.93])
            difference() {
                union() {
                    cylinder(h = 0.75, r = 2.70);
                    translate([0, 0, 0.75]) cylinder(h = 0.30, r1 = 2.70, r2 = 2.35);
                }
                translate([0, 0, 0.35]) cylinder(h = 0.80, r = 1.10, $fn = 6);
            }
    }
}

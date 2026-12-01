// GD IRL Bot - SayoDevice O3C / O3C++ Cradle + 3-Piston Gantry
// The Sayo drops into a pocket so it CANNOT move. A bridge (gantry) goes over
// the key row and holds 3 vertical piston solenoids, one over each key:
//   Piston 1 (left key)   = LEFT   in platformer, or JUMP in normal levels
//   Piston 2 (middle key) = JUMP   in platformer, or JUMP in normal levels
//   Piston 3 (right key)  = RIGHT  in platformer
// For normal-only levels you can build just the middle piston.
//
// O3C++ size from its manual: 85 x 55 x 32 mm. Keys are standard ~18mm caps.
// VERIFY on yours: key_row_y = distance from front edge to centre of key row,
// and key_spacing. Adjust before printing if yours differs.
// Print flat, PLA, no supports for the base. Gantry prints on its side.

$fn = 32;

// ===== SAYO O3C DIMENSIONS - CHECK YOURS =====
device_w = 85;
device_d = 55;
pocket_clearance = 1.0;      // drop-in wiggle room
key_row_y = 14;              // front edge -> centre of the 3 keys, mm (measure!)
key_spacing = 21;            // centre-to-centre of keys, mm (measure!)
key_row_x = device_w / 2;    // centre key X (keys are centred on most O3Cs)
// =============================================

wall = 4;
base_w = device_w + pocket_clearance + wall * 2;
base_d = device_d + pocket_clearance + wall * 2 + 16; // extra at back for cable + legs
base_t = 3;
lip_h = 10;                  // pocket wall height - grips the Sayo's lower body

// ---- BASE / CRADLE ----
difference() {
    cube([base_w, base_d, base_t]);
    // USB-C cable slot at the back
    translate([base_w/2 - 8, base_d - 18, -1]) cube([16, 20, base_t + 2]);
}
union() {
    // Pocket walls: left, front, right (back is lower for the cable)
    translate([0, 0, base_t]) cube([wall, device_d + wall, lip_h]);
    translate([0, 0, base_t]) cube([base_w, wall, lip_h]);
    translate([base_w - wall, 0, base_t]) cube([wall, device_d + wall, lip_h]);
    translate([0, device_d + wall, base_t]) cube([base_w, wall, 5]); // low back lip
    // Rubber-band / strap slots to strap the Sayo down for 20 CPS work
    // (cut these as notches visually - use zip ties through the base slots in the BOM build)
}

// ---- GANTRY (separate piece - glue/screw to base sides) ----
// Bridge legs stand OUTSIDE the device, top bar passes over the key row.
// Piston carriages slide along the bar so each piston lines up with its key.
gantry_h = 62;               // enough for a JF-0530B (~30mm body) + tip + stroke above a 32mm-tall Sayo
leg_w = 8;
bar_h = 10;
bar_len = base_w;

translate([0, wall + key_row_y - leg_w/2, base_t + 40]) { // shown floating for preview - print separately
    // legs
    translate([0, 0, 0]) cube([leg_w, leg_w, gantry_h - 40]);
    translate([bar_len - leg_w, 0, 0]) cube([leg_w, leg_w, gantry_h - 40]);
    // top bar with 3 piston holes (6mm plunger + mount screws)
    difference() {
        translate([0, -6, gantry_h - 40 - bar_h]) cube([bar_len, leg_w + 12, bar_h]);
        for (i = [-1, 0, 1]) {
            cx = wall + key_row_x + i * key_spacing;
            translate([cx, leg_w/2 - 6, gantry_h - 40 - bar_h - 1]) cylinder(d = 7, h = bar_h + 2);
        }
    }
}

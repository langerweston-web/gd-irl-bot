// GD IRL Bot - SayoDevice + Servo Shared Base Plate
// Locks the Sayo and the servo to the SAME plate so the tip can never
// drift off the key and the Sayo can't slide away when it's hit.
//
// Default size = SayoDevice O3C / O3C++ (85 x 55 mm, from its manual).
// Measure yours and change device_w / device_d if it's an O2 or other model.
// Print flat, PLA, no supports. Or just trace this onto cardboard - same idea.

$fn = 32;

// ===== MEASURE YOUR SAYO AND EDIT =====
device_w = 85;   // left-right, mm
device_d = 55;   // front-back, mm
device_h = 14;   // height of the base lip to clamp (not full device height)
// ======================================

wall = 4;
plate_w = device_w + wall*2 + 55; // extra room on the right for the servo tower
plate_d = device_d + wall*2 + 20;
plate_t = 3;
lip_h = 8;

difference() {
    cube([plate_w, plate_d, plate_t]);
    // screw / zip-tie slots for an adjustable clamp strap over the Sayo
    for (x = [10, device_w - 10])
        translate([wall + x, -1, -1]) cube([4, plate_d + 2, plate_t + 2]);
}

union() {
    // Low lip walls around the Sayo pocket (left, front, back) - open on the
    // right where the USB-C cable comes out on most models
    translate([0, 0, plate_t]) cube([wall, plate_d, lip_h]);
    translate([0, 0, plate_t]) cube([device_w + wall*2, wall, lip_h]);
    translate([0, plate_d - wall, plate_t]) cube([device_w + wall*2, wall, lip_h]);

    // Servo tower block - mount the SG90 on its side here, arm reaching
    // left over the Sayo's key row. Move / resize to line up with YOUR key.
    translate([device_w + wall*2 + 8, plate_d/2 - 14, plate_t])
        cube([34, 28, 6]);
}

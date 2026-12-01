// GD IRL Bot - Universal Tip Holder
// Print this, push in a standard replacement stylus tip, screw it to the SG90 horn.
// Fits: 8mm conductive silicone / mesh replacement stylus tips (the cheap 10-packs)
// No supports needed. Print flat side down, PLA, 0.2mm, 30% infill.

$fn = 48;

tip_diameter = 8;      // hole for the stylus tip shaft
tip_ball_diameter = 10; // recess for the ball end
disc_diameter = 16;    // rigid backing disc - this is what lets it press a spacebar
disc_thickness = 3;
arm_length = 22;       // tab that mounts to the servo horn
arm_width = 10;
arm_thickness = 3;
screw_hole = 1.6;      // for the small screws that come with SG90 horns

difference() {
    union() {
        // Backing disc
        cylinder(d = disc_diameter, h = disc_thickness);
        // Mounting tab to servo horn
        translate([-arm_width/2, 0, 0])
            cube([arm_width, arm_length + disc_diameter/2, arm_thickness]);
    }
    // Tip recess (ball + shaft)
    translate([0, 0, -0.5])
        cylinder(d = tip_ball_diameter, h = disc_thickness - 0.8);
    translate([0, 0, disc_thickness - 1.5])
        cylinder(d = tip_diameter, h = 2);
    // Servo horn screw holes in the tab
    translate([0, disc_diameter/2 + 7, -1]) cylinder(d = screw_hole, h = arm_thickness + 2);
    translate([0, disc_diameter/2 + 16, -1]) cylinder(d = screw_hole, h = arm_thickness + 2);
    // Copper tape / ground wire channel along the tab
    translate([-1.5, 0, arm_thickness - 0.6]) cube([3, arm_length + disc_diameter/2, 1]);
}

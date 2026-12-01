/*
  GD IRL Bot - PC + Phone version
  Weston edition

  One Arduino, one SG90 servo, one start button.
  - PC mode:    servo arm presses your spacebar
  - Phone mode: servo arm with a capacitive stylus tip taps your screen
  The ONLY difference is the arm tip and the press angles - switch with MODE below.

  Wiring:
    Servo signal (orange) -> D9
    Servo power  (red)    -> 5V
    Servo ground (brown)  -> GND
    Start button          -> D2 and GND (no resistor needed, uses INPUT_PULLUP)
    LED (optional)        -> D13 (built-in LED works)

  How it works:
    1. Upload, open GD, get to the level start screen
    2. Press the start button AND click Play in GD at the same instant
       (or use the 3-2-1 countdown mode below to do it solo)
    3. The servo plays back the tap list in `macro[]` exactly on time

  Calibrate first:
    Set CALIBRATE = true, upload, and tweak PRESS_ANGLE / REST_ANGLE
    until it makes a clean, firm press/tap without slamming.
    Then set CALIBRATE = false.
*/

#include <Servo.h>

// ============ CONFIG - EDIT THESE ============
bool CALIBRATE = false;        // true = test-press once per second

// UNIVERSAL TIP: one grounded conductive tip works on BOTH a touchscreen
// and a spacebar / Sayo key - no mode switching, no tip swapping. See README.
// TARGET: pressing a SayoDevice (rapid-trigger hall-effect keys actuate
// with a very short, light press - slamming it will bottom out the switch
// and shove the little device across the desk). Use a much shallower press
// for the Sayo than for a normal keyboard.
bool USE_SAYO = true;
int REST_ANGLE  = 75;
int PRESS_ANGLE = USE_SAYO ? 90 : 95;  // Sayo: ~15 deg. Keyboard/screen: ~20-25 deg. Flip if mounted the other way
// A touchscreen needs ~80ms+ of contact to reliably register, a keyboard
// doesn't care if the press is a bit longer - so we enforce this floor for both.
int MIN_HOLD_MS = 90;

int SERVO_PIN   = 9;
int BUTTON_PIN  = 2;
bool USE_COUNTDOWN = true;     // 3 sec countdown after button press, so you can click Play yourself
int COUNTDOWN_MS = 3000;
// =============================================

Servo finger;

// A macro is a list of {time_ms_from_start, hold_ms}
// Example below is a DEMO pattern (not a full level) so you can test it works.
// Replace it with output from record_macro.py for a real level.
struct Tap { unsigned long at; unsigned int hold; };
Tap macro[] = {
  { 1000, 80 }, { 2000, 80 }, { 3000, 80 }, { 3500, 250 }, // tap, tap, tap, hold
  { 5000, 80 }, { 6000, 80 }, { 7000, 80 },
};
const int MACRO_LEN = sizeof(macro) / sizeof(macro[0]);

void pressKey(unsigned int holdMs) {
  if (holdMs < MIN_HOLD_MS) holdMs = MIN_HOLD_MS; // screens won't register shorter taps
  finger.write(PRESS_ANGLE);
  delay(holdMs);
  finger.write(REST_ANGLE);
}

void setup() {
  finger.attach(SERVO_PIN);
  finger.write(REST_ANGLE);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("GD IRL Bot ready. Press button to start.");
}

void loop() {
  if (CALIBRATE) {
    pressKey(100);
    delay(1000);
    return;
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50); // debounce
    if (USE_COUNTDOWN) {
      for (int i = 0; i < 3; i++) { digitalWrite(LED_BUILTIN, HIGH); delay(200); digitalWrite(LED_BUILTIN, LOW); delay(800); }
      delay(COUNTDOWN_MS - 3000 > 0 ? COUNTDOWN_MS - 3000 : 0);
    }
    playMacro();
    Serial.println("Done. Press button to run again.");
  }
}

void playMacro() {
  unsigned long start = millis();
  for (int i = 0; i < MACRO_LEN; i++) {
    unsigned long target = start + macro[i].at;
    while (millis() < target) { /* wait precisely */ }
    pressKey(macro[i].hold);
    Serial.print("Tap "); Serial.print(i); Serial.print(" at "); Serial.println(macro[i].at);
  }
}

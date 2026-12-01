/*
  GD IRL Bot - PISTON version (v2)
  3 solenoids ("pistons") smack the 3 keys of a SayoDevice O3C/O3C++.
  A servo is too slow for this job - a piston is a straight up/down slam.

  NORMAL levels:    middle piston = JUMP (or use left piston, your choice)
  PLATFORMER:       left piston = LEFT, middle = JUMP, right = RIGHT
                    Set the 3 Sayo keys to A / Space / D (or Left / Up / Right) in the Sayo app.
  PHONE:            put the universal grounded tip on the jump piston - same code.

  WIRING (repeat x3, one per piston):
    12V supply (+) -----------------------> solenoid (+)
    solenoid (-) -> MOSFET Drain | Source -> GND | Gate -> Arduino pin (220 ohm, + 10k gate->GND)
    Flyback diode ACROSS each solenoid: cathode (stripe) to +12V, anode to MOSFET drain side.
    Arduino GND MUST join 12V supply GND. Arduino is powered by USB, NOT by the 12V supply.
    Pins: LEFT = D9, JUMP = D10, RIGHT = D11   (all PWM pins - needed for kick-and-hold)
    Start button: D2 -> GND. Optional STOP button: D3 -> GND.

  20 CPS REALITY CHECK:
    20 clicks/sec = 50ms per full cycle (25ms down, 25ms up).
    A common JF-0530B solenoid takes ~45-50ms to pull in at its full 10mm stroke - too slow.
    So you MUST limit the piston travel: mount it so the tip sits only 2-3mm above the key
    (add a stop screw / spacer). Short stroke = fast. Test with the spam test below.
    Keep spam in bursts - the coil heats up fast at 20 CPS.

  GEODE SYNC (best way to start):
    The GD IRL Bot Geode mod (in /geode_mod) sends over USB serial at 115200:
      'S' = attempt started  -> play macro NOW (no countdown, frame-sync start)
      'R' = died / reset     -> stop everything, wait for next 'S'
      'C' = level complete   -> stop, celebrate blink
    Manual fallback: press the D2 button = play with 3s countdown.

  Serial commands for testing (Arduino Serial Monitor, 115200):
    '1' '2' '3' = fire piston L / JUMP / R once    'X' = 20 CPS spam test on JUMP (3 sec)
    'P' = play macro    'S'/'R'/'C' as above
*/

const int PIN_LEFT = 9, PIN_JUMP = 10, PIN_RIGHT = 11;
const int PIN_BTN = 2, PIN_STOP = 3;
const int PINS[3] = {PIN_LEFT, PIN_JUMP, PIN_RIGHT};
enum Input { IN_LEFT = 0, IN_JUMP = 1, IN_RIGHT = 2, IN_SPAM_JUMP = 3, IN_SPAM_END = 4 };

// ---- Macro format: a list of press/release events. Works for normal AND platformer. ----
// {time_ms, input, down?}   A tap = a down event + an up event a bit later.
// Generate this from a real macro with converter/convert_macro.py - don't hand-type a Top 1.
struct Event { unsigned long at; uint8_t input; bool down; };
Event macro[] = {
  // DEMO ONLY (platformer-flavoured): hold RIGHT 1s, jump, hold LEFT, jump, then 1s of 20 CPS spam
  { 500, IN_RIGHT, true }, { 1500, IN_RIGHT, false },
  { 1600, IN_JUMP, true }, { 1700, IN_JUMP, false },
  { 2000, IN_LEFT, true }, { 3000, IN_LEFT, false },
  { 3100, IN_JUMP, true }, { 3200, IN_JUMP, false },
  { 4000, IN_SPAM_JUMP, true }, { 5000, IN_SPAM_END, false },
};
const int MACRO_LEN = sizeof(macro) / sizeof(macro[0]);

// Kick-and-hold: full power to slam down, then low PWM to hold without cooking the coil.
// Only matters for long holds (platformer movement). Short taps just get full power.
const int HOLD_PWM = 90;            // ~35% of 255
const unsigned long KICK_MS = 30;
unsigned long downSince[3] = {0,0,0};
bool isDown[3] = {false,false,false};

void pistonDown(int i) { digitalWrite(PINS[i], HIGH); isDown[i] = true; downSince[i] = millis(); }
void pistonUp(int i)   { digitalWrite(PINS[i], LOW);  isDown[i] = false; }
void allUp() { for (int i = 0; i < 3; i++) pistonUp(i); }

// Call often: drops a long-held piston from full power to hold PWM
void serviceHolds() {
  for (int i = 0; i < 3; i++)
    if (isDown[i] && millis() - downSince[i] > KICK_MS) analogWrite(PINS[i], HOLD_PWM);
}

volatile bool stopFlag = false;
void onStop() { stopFlag = true; }

void setup() {
  for (int i = 0; i < 3; i++) { pinMode(PINS[i], OUTPUT); digitalWrite(PINS[i], LOW); }
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_STOP, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_STOP), onStop, FALLING);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("GD Piston Bot ready. Waiting for Geode 'S', button, or serial command.");
}

bool checkSerialStop() { // returns true if playback should abort
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'R' || c == 'C') { allUp(); return true; }
  }
  return false;
}

void spamJump(unsigned long durationMs) { // 20 CPS = 25ms down / 25ms up
  unsigned long end = millis() + durationMs;
  while (millis() < end) {
    pistonDown(IN_JUMP); delay(25);
    pistonUp(IN_JUMP);   delay(25);
    if (stopFlag || checkSerialStop()) break;
  }
  pistonUp(IN_JUMP);
}

void playMacro() {
  stopFlag = false;
  bool spamming = false; unsigned long spamNext = 0; bool spamPhase = false;
  unsigned long start = millis();
  int idx = 0;
  while (idx < MACRO_LEN || spamming) {
    unsigned long now = millis() - start;
    while (idx < MACRO_LEN && macro[idx].at <= now) {
      Event e = macro[idx++];
      if (e.input == IN_SPAM_JUMP) { spamming = true; spamNext = millis(); }
      else if (e.input == IN_SPAM_END) { spamming = false; pistonUp(IN_JUMP); }
      else if (e.down) pistonDown(e.input); else pistonUp(e.input);
    }
    if (spamming && millis() >= spamNext) { // non-blocking 20 CPS while other events can still fire
      spamPhase = !spamPhase;
      if (spamPhase) pistonDown(IN_JUMP); else pistonUp(IN_JUMP);
      spamNext = millis() + 25;
    }
    serviceHolds();
    if (stopFlag || checkSerialStop()) break;
  }
  allUp();
  Serial.println("Playback ended.");
}

void loop() {
  serviceHolds();
  if (digitalRead(PIN_BTN) == LOW) { // manual start with countdown
    for (int i = 0; i < 3; i++) { digitalWrite(LED_BUILTIN, HIGH); delay(200); digitalWrite(LED_BUILTIN, LOW); delay(800); }
    playMacro();
  }
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'S' || c == 'P') playMacro();                    // Geode attempt start / manual play
    else if (c == '1') { pistonDown(0); delay(100); pistonUp(0); }
    else if (c == '2') { pistonDown(1); delay(100); pistonUp(1); }
    else if (c == '3') { pistonDown(2); delay(100); pistonUp(2); }
    else if (c == 'X') spamJump(3000);                        // 20 CPS test - watch it, feel for heat after
    else if (c == 'R' || c == 'C') allUp();
  }
}

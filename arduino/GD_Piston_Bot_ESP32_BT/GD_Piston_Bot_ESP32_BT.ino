/*
  GD IRL Bot - PISTON version, ESP32 + BLUETOOTH + SCREEN (v4)
  Same 3-piston Sayo bot, brain = ESP32, Geode mod plays levels wired or
  wirelessly - NOW WITH A LITTLE SCREEN on the box.

  THE SCREEN (new in v4):
    A 0.96" OLED (SSD1306, I2C, 128x64) screwed to the front of the box.
    It shows you, live:
      - PC link:  "PC: Bluetooth" / "PC: USB" / "PC: not connected"
                  (Bluetooth = a PC is paired+connected right now;
                   USB = the last command arrived over the USB cable)
      - MODE:     HARD (wired) or EASY (Bluetooth)
      - STATUS:   READY / PLAYING + how far through the macro (%), or the
                  last thing that happened ("Died - stopped", "Complete!")
    And you can CHANGE SETTINGS ON THE BOT - no PC needed:
      SET button (GPIO13) = move to the next setting
      +   button (GPIO14) = change it
      Settings:  MODE (HARD/EASY) - BT COMP (0-60ms, steps of 5) -
                 BURST CPS (10-20) - PHONE TAP (60-150ms, steps of 10)
      Settings SAVE themselves (ESP32 Preferences) - they survive power off.
    Wiring: screen VCC -> 3.3V, GND -> GND, SDA -> GPIO21, SCL -> GPIO22.
    Buttons: one leg -> GPIO13 / GPIO14, other leg -> GND (no resistors).
    Arduino IDE: install "Adafruit SSD1306" + "Adafruit GFX Library"
    from the Library Manager. If the screen stays black, its I2C address
    is 0x3D instead of 0x3C on some clones - change SCREEN_ADDR below.

  How the link works:
    ESP32 advertises as a Classic Bluetooth device named "GD-IRL-Bot".
    Windows pairs to it and gives it a virtual COM port (SPP).
    The Geode mod opens THAT COM port instead of a USB one - the protocol
    is identical:
      'S' start attempt / play    'R' died/stop    'C' complete
      'P' play from mod hotkey    'X' burst test   '1' '2' '3' test pistons
      'W' HARD profile            'B' EASY profile
    USB serial still works at the same time (same commands) - keep USB as
    your zero-latency fallback for frame-perfect levels.

  BLUETOOTH LATENCY - READ THIS:
    Bluetooth SPP adds roughly 15-40ms, and it jitters. Compensation: when a
    start arrives over Bluetooth, playback begins as if it had started
    BT_COMP_MS ago. Calibrate it ON THE SCREEN now: run a level, if the bot
    is consistently ~20ms late, set BT COMP to 20. Jitter can't be removed -
    for Thinking Space II frame-perfects, USB will always be tighter.

  WIRING (ESP32):
    MOSFET gates: LEFT = GPIO25, JUMP = GPIO26, RIGHT = GPIO27
    (MOSFET / solenoid / 12V wiring is IDENTICAL to GD_Piston_Bot.ino)
    Start button: GPIO32 -> GND.  Mode switch: GPIO33 -> GND = HARD.
    ESP32 powered by USB / a power bank - it does NOT power the solenoids,
    the separate 12V supply does.
    In Arduino IDE: board = ESP32 Dev Module, upload, then pair in Windows.
*/

#include "BluetoothSerial.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

BluetoothSerial BT;
Preferences prefs;

// ---- Screen ----
#define SCREEN_ADDR 0x3C
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool oledOK = false;

const int PIN_LEFT = 25, PIN_JUMP = 26, PIN_RIGHT = 27;
const int PIN_BTN = 32;          // start/play button -> GND
const int PIN_SET = 13;          // settings: next setting -> GND
const int PIN_PLUS = 14;         // settings: change value -> GND
const int PINS[3] = {PIN_LEFT, PIN_JUMP, PIN_RIGHT};
enum Input { IN_LEFT = 0, IN_JUMP = 1, IN_RIGHT = 2, IN_SPAM_JUMP = 3, IN_SPAM_END = 4 };

// ---- Settings you can change on the screen (saved) ----
int BT_COMP_MS = 25;   // Bluetooth latency compensation
int BURST_CPS  = 20;   // burst speed for 'X' test and spam sections (10-20)
int PHONE_TAP_MS = 90; // minimum hold so a phone screen feels the tap (60-150)
int settingSel = 0;    // 0=MODE 1=BT COMP 2=BURST CPS 3=PHONE TAP
const char* SETTING_NAMES[4] = {"MODE", "BT COMP ms", "BURST CPS", "PHONE TAP ms"};

enum Profile { PROFILE_EASY_BT, PROFILE_HARD_WIRED };
Profile profile = PROFILE_EASY_BT;
const int PIN_MODE_SWITCH = 33;

// ---- PC link + status, shown on the screen ----
String pcLink = "not connected";   // "Bluetooth" / "USB" / "not connected"
String botStatus = "READY";        // READY / PLAYING / last event
int playPercent = -1;              // -1 = not playing

struct Event { unsigned long at; uint8_t input; bool down; };
Event macro[] = { // DEMO - replace with converter output for a real level (see converter/)
  { 500, IN_RIGHT, true }, { 1500, IN_RIGHT, false },
  { 1600, IN_JUMP, true }, { 1700, IN_JUMP, false },
  { 2000, IN_LEFT, true }, { 3000, IN_LEFT, false },
  { 3100, IN_JUMP, true }, { 3200, IN_JUMP, false },
  { 4000, IN_SPAM_JUMP, true }, { 5000, IN_SPAM_END, false },
};
const int MACRO_LEN = sizeof(macro) / sizeof(macro[0]);

const int HOLD_PWM = 90;
const unsigned long KICK_MS = 30;
unsigned long downSince[3] = {0,0,0};
bool isDown[3] = {false,false,false};
bool stopFlag = false;
int startCompMs = 0;

void pistonDown(int i) { digitalWrite(PINS[i], HIGH); isDown[i] = true; downSince[i] = millis(); }
void pistonUp(int i)   { digitalWrite(PINS[i], LOW);  isDown[i] = false; }
void allUp() { for (int i = 0; i < 3; i++) pistonUp(i); }
void serviceHolds() {
  for (int i = 0; i < 3; i++)
    if (isDown[i] && millis() - downSince[i] > KICK_MS) analogWrite(PINS[i], HOLD_PWM);
}

// ---------- SCREEN ----------
void drawScreen() {
  if (!oledOK) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);  oled.println("GD-IRL-Bot");
  oled.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  oled.setCursor(0, 14); oled.print("PC:   "); oled.println(pcLink);
  oled.setCursor(0, 24); oled.print("MODE: ");
  oled.println(profile == PROFILE_HARD_WIRED ? "HARD (wired)" : "EASY (bluetooth)");
  oled.setCursor(0, 34); oled.print(botStatus);
  if (playPercent >= 0) { oled.print(" "); oled.print(playPercent); oled.print("%"); }
  oled.println();
  oled.drawLine(0, 46, 127, 46, SSD1306_WHITE);
  oled.setCursor(0, 50); oled.print(">"); oled.print(SETTING_NAMES[settingSel]); oled.print(": ");
  if (settingSel == 0) oled.print(profile == PROFILE_HARD_WIRED ? "HARD" : "EASY");
  else if (settingSel == 1) oled.print(BT_COMP_MS);
  else if (settingSel == 2) oled.print(BURST_CPS);
  else oled.print(PHONE_TAP_MS);
  oled.display();
}

void saveSettings() {
  prefs.putInt("btcomp", BT_COMP_MS);
  prefs.putInt("cps", BURST_CPS);
  prefs.putInt("tap", PHONE_TAP_MS);
  prefs.putInt("hard", profile == PROFILE_HARD_WIRED ? 1 : 0);
}

void changeSetting() { // the + button was pressed
  if (settingSel == 0) {
    profile = (profile == PROFILE_HARD_WIRED) ? PROFILE_EASY_BT : PROFILE_HARD_WIRED;
    digitalWrite(LED_BUILTIN, profile == PROFILE_HARD_WIRED ? HIGH : LOW);
  } else if (settingSel == 1) { BT_COMP_MS += 5;  if (BT_COMP_MS > 60) BT_COMP_MS = 0; }
  else if (settingSel == 2)    { BURST_CPS += 2;  if (BURST_CPS > 20) BURST_CPS = 10; }
  else                         { PHONE_TAP_MS += 10; if (PHONE_TAP_MS > 150) PHONE_TAP_MS = 60; }
  saveSettings();
  drawScreen();
}

// Simple button reader with debounce: true once per press.
bool pressed(int pin) {
  static unsigned long lastHit[40] = {0};
  if (digitalRead(pin) == LOW && millis() - lastHit[pin] > 250) { lastHit[pin] = millis(); return true; }
  return false;
}

// Read a command byte from EITHER link. Sets 'viaBT' so stop/start handling knows the source.
int readCmd(bool &viaBT) {
  if (BT.available())     { viaBT = true;  return BT.read(); }
  if (Serial.available()) { viaBT = false; return Serial.read(); }
  return -1;
}
bool linkStopSeen() {
  bool bt; int c;
  if (BT.available() || Serial.available()) {
    c = readCmd(bt);
    pcLink = bt ? "Bluetooth" : "USB";
    if (c == 'R') { botStatus = "Died - stopped"; allUp(); return true; }
    if (c == 'C') { botStatus = "Complete!";      allUp(); return true; }
  }
  return false;
}

void spamJump(unsigned long durationMs) { // burst at BURST_CPS
  botStatus = "BURST TEST"; drawScreen();
  int half = 500 / BURST_CPS; // 20 CPS -> 25ms down + 25ms up
  unsigned long end = millis() + durationMs;
  while (millis() < end) {
    pistonDown(IN_JUMP); delay(half);
    pistonUp(IN_JUMP);   delay(half);
    if (stopFlag || linkStopSeen()) break;
  }
  pistonUp(IN_JUMP);
  if (botStatus == "BURST TEST") botStatus = "READY";
}

void playMacro() {
  stopFlag = false;
  botStatus = "PLAYING"; playPercent = 0; drawScreen();
  bool spamming = false; unsigned long spamNext = 0; bool spamPhase = false;
  int spamHalf = 500 / BURST_CPS;
  unsigned long totalMs = macro[MACRO_LEN - 1].at + 100;
  unsigned long start = millis() - startCompMs; // latency compensation happens here
  int idx = 0;
  while (idx < MACRO_LEN || spamming) {
    unsigned long now = millis() - start;
    playPercent = min(100UL, now * 100 / totalMs);
    while (idx < MACRO_LEN && macro[idx].at <= now) {
      Event e = macro[idx++];
      if (e.input == IN_SPAM_JUMP) { spamming = true; spamNext = millis(); }
      else if (e.input == IN_SPAM_END) { spamming = false; pistonUp(IN_JUMP); }
      else if (e.down) pistonDown(e.input); else pistonUp(e.input);
    }
    if (spamming && millis() >= spamNext) {
      spamPhase = !spamPhase;
      if (spamPhase) pistonDown(IN_JUMP); else pistonUp(IN_JUMP);
      spamNext = millis() + spamHalf;
    }
    serviceHolds();
    if (stopFlag || linkStopSeen()) break;
  }
  allUp();
  playPercent = -1;
  if (botStatus == "PLAYING") botStatus = "READY";
  drawScreen();
  BT.println("Playback ended."); Serial.println("Playback ended.");
}

void setProfile(Profile p) {
  profile = p;
  digitalWrite(LED_BUILTIN, p == PROFILE_HARD_WIRED ? HIGH : LOW);
  Serial.print("Profile: "); Serial.println(p == PROFILE_HARD_WIRED ? "HARD (wired)" : "EASY (bluetooth)");
  BT.print("Profile: "); BT.println(p == PROFILE_HARD_WIRED ? "HARD (wired)" : "EASY (bluetooth)");
  drawScreen();
}

void handleCmd(char c, bool viaBT) {
  pcLink = viaBT ? "Bluetooth" : "USB";
  if (c == 'W') { setProfile(PROFILE_HARD_WIRED); return; }
  if (c == 'B') { setProfile(PROFILE_EASY_BT); return; }
  // HARD = never compensate (wired start, exact timing). EASY = compensate only for BT starts.
  startCompMs = (profile == PROFILE_HARD_WIRED) ? 0 : (viaBT ? BT_COMP_MS : 0);
  if (c == 'S' || c == 'P') playMacro();
  else if (c == '1') { pistonDown(0); delay(100); pistonUp(0); }
  else if (c == '2') { pistonDown(1); delay(max(100, PHONE_TAP_MS)); pistonUp(1); } // jump piston = phone tapper too
  else if (c == '3') { pistonDown(2); delay(100); pistonUp(2); }
  else if (c == 'X') spamJump(3000);
  else if (c == 'R') { botStatus = "Died - stopped"; allUp(); drawScreen(); }
  else if (c == 'C') { botStatus = "Complete!"; allUp(); drawScreen(); }
}

void setup() {
  for (int i = 0; i < 3; i++) { pinMode(PINS[i], OUTPUT); digitalWrite(PINS[i], LOW); }
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_SET, INPUT_PULLUP);
  pinMode(PIN_PLUS, INPUT_PULLUP);
  pinMode(PIN_MODE_SWITCH, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  BT.begin("GD-IRL-Bot"); // pair this in Windows Bluetooth settings

  prefs.begin("gd-bot", false);
  BT_COMP_MS   = prefs.getInt("btcomp", 25);
  BURST_CPS    = prefs.getInt("cps", 20);
  PHONE_TAP_MS = prefs.getInt("tap", 90);

  Wire.begin(21, 22); // SDA, SCL
  oledOK = oled.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR);
  if (!oledOK) Serial.println("Screen not found - check SDA/SCL and SCREEN_ADDR (0x3C / 0x3D). Bot still works!");

  setProfile(digitalRead(PIN_MODE_SWITCH) == LOW ? PROFILE_HARD_WIRED
             : (prefs.getInt("hard", 0) ? PROFILE_HARD_WIRED : PROFILE_EASY_BT));
  botStatus = "READY";
  drawScreen();
  Serial.println("GD Piston Bot v4 (ESP32 + screen) ready. Bluetooth: GD-IRL-Bot, USB serial also live.");
}

void loop() {
  serviceHolds();
  static int lastSwitch = -1; // physical HARD/EASY switch flipped by hand
  int sw = digitalRead(PIN_MODE_SWITCH);
  if (lastSwitch != -1 && sw != lastSwitch)
    setProfile(sw == LOW ? PROFILE_HARD_WIRED : PROFILE_EASY_BT);
  lastSwitch = sw;

  // Screen buttons: SET = next setting, + = change it
  if (pressed(PIN_SET))  { settingSel = (settingSel + 1) % 4; drawScreen(); }
  if (pressed(PIN_PLUS)) { changeSetting(); }

  // PC link line: Bluetooth connected right now beats "last heard"
  static unsigned long lastDraw = 0;
  if (millis() - lastDraw > 500) {
    lastDraw = millis();
    if (BT.hasClient()) pcLink = "Bluetooth";
    drawScreen();
  }

  if (digitalRead(PIN_BTN) == LOW) {
    for (int i = 0; i < 3; i++) { digitalWrite(LED_BUILTIN, HIGH); delay(200); digitalWrite(LED_BUILTIN, LOW); delay(800); }
    startCompMs = 0; playMacro();
  }
  bool viaBT; int c = readCmd(viaBT);
  if (c > 0) handleCmd((char)c, viaBT);
}

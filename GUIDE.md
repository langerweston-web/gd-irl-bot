# GD IRL Bot — PC + Phone

A physical robot that plays Geometry Dash by actually pressing your spacebar / tapping your phone screen. No mods, no TAS software in the game — it's a real finger.

## How it works
GD levels are identical every run. So the bot doesn't need a camera — it plays back a perfect list of taps at exact millisecond timings. Record a good run once, play it back forever.

## Parts (~$25-35)
- Arduino Uno or Nano (any clone is fine) — ~$10-15
- SG90 micro servo — ~$5 (get 2, they're fragile)
- Push button — ~$1 / in any starter kit
- Jumper wires + USB cable for the Arduino
- Hot glue / tape / cardboard / LEGO — for the mount. Seriously, cardboard works best for v1.
- **Universal tip (one tip for BOTH):** a pack of 8-10mm conductive silicone replacement stylus tips (~$6 for 10), copper tape, and a coin / small plastic disc for backing

Most of this is in a $25 Arduino starter kit if you don't have parts.

## The Universal Tip — hits a screen AND a spacebar
This is the key part. One tip, no swapping:

**Why a normal stylus on a robot often fails on phones:** your finger works because it's wide (~10mm), soft, conductive, *and* connected to your body's capacitance. A plastic servo arm is none of that — it's electrically floating, so a lot of phone taps just don't register. The fix is to **ground the tip**.

**Build it (5 min, no printer):**
1. Take one conductive silicone stylus tip (the soft ball kind, 8-10mm wide — wide = looks like a fingertip to the screen).
2. Push / glue its back onto a coin or small plastic disc. This rigid backing is what lets the same soft tip actually press a spacebar down instead of just squishing.
3. Wrap a strip of copper tape around the base of the tip, run it along the top of the servo arm, and solder / tape a thin wire from the end of that tape to **Arduino GND**. Now the tip is grounded and registers on a screen every time, like a real finger.
4. Glue / screw that disc to the end of the longest servo horn.

**Or 3D print it:** `tip_holder/universal_tip_holder.scad` — a holder with that backing disc built in, a recess for a standard 8mm stylus tip, screw holes for the SG90 horn, and a channel for the copper tape / ground wire.

Same tip rules for both surfaces:
- Contact patch must stay ~10mm wide and flat-ish — don't sharpen it to a point
- Hold at least 90ms (enforced in the code now) — screens ignore super-short taps
- Keep the arm short — a long arm flexes and the tip gets too squishy to press a key

## Wiring (same for PC + Phone)
| Part | Pin |
|---|---|
| Servo orange (signal) | D9 |
| Servo red (power) | 5V |
| Servo brown (ground) | GND |
| Button leg 1 | D2 |
| Button leg 2 | GND |

No resistors needed.

## Build

One build for both — only the mount position changes:

### PC
Mount the servo right above / beside your spacebar, universal tip hovering just over the key. Hot-glue it to a small cardboard tower taped to your desk — NOT to your keyboard.

### Phone
Lay the phone flat. Mount the servo next to it, same universal tip over the screen where you'd tap. Same angles, same code — nothing to change.

## Using a SayoDevice (instead of your keyboard)
Perfect choice for GD — that's literally what they're made for. But it changes 3 things:

1. **Press WAY gentler.** Most Sayos (O3C / O3C++ etc.) use rapid-trigger hall-effect switches — they actuate after a tiny bit of travel, not a full key press. A spacebar-style slam will bottom it out, be slower to release, and can mess up fast repeated taps. In the code `USE_SAYO = true` is now default: only ~15° of press. Calibrate so the key *just* actuates + 1-2° more.
2. **It will slide if you don't lock it down.** It's tiny and light (an O3C++ is only about 85 × 55 mm). Mount the Sayo AND the servo to the *same* base — cardboard, wood, or the printable plate in `sayo_base/sayo_base_plate.scad` (default sized for O3C/O3C++, measure yours and edit `device_w`/`device_d` if it's a different model). Same base = tip can never drift off the key.
3. **Aim for ONE key only.** Center the universal tip on the one key you've mapped to jump in the Sayo app (usually Space / left-click). A keycap is ~18mm wide, the tip is ~10mm, so centered = clean hit, no risk of clipping the next key, the knob, or the little screen. Keep the arm clear of the knob/screen side.

Set that one Sayo key to Space (or mouse left click) in the Sayo config, at its most sensitive rapid-trigger setting if yours has one — the bot is doing short, consistent presses, so sensitive + shallow is fastest and most reliable.

Phone still works exactly as before — unplug / move the bot over to the phone, same universal grounded tip, just set `USE_SAYO = false` for the slightly deeper screen press if your phone taps feel light.

## V2 — PISTONS, a Sayo cradle, platformers, and Geode (current design)

The servo version above still works for slow levels / phones, but the main build is now this:

### The cradle (a place for the device)
` sayo_cradle/sayo_o3c_piston_gantry.scad ` — sized exactly for the **O3C / O3C++ (85 × 55 mm)**. The Sayo drops into a pocket with walls + a strap slot so it *cannot* slide or twist, there's a USB-C slot at the back, and a bridge (gantry) goes over the key row holding the pistons. Measure your key row (`key_row_y`, `key_spacing` at the top of the file) before printing — or trace it onto thick cardboard/foam board, same layout works.

### The pistons (instead of a servo arm)
A servo takes ~100ms to swing — useless at high CPS. A piston (small push solenoid, e.g. JF-0530B 12V, 10mm stroke / 5N) just slams straight down.
- **1 piston** over the jump key = normal levels
- **3 pistons**, one over each Sayo key = **platformers too**: set the Sayo keys to **Left / Jump / Right** (A / Space / D), pistons fire them independently, including holding Left/Right while tapping Jump
- Each piston needs its own MOSFET (IRLZ44N or TIP120) + flyback diode, powered from a separate **12V supply** (common ground with the Arduino). Full wiring is in the header of `arduino/GD_Piston_Bot/GD_Piston_Bot.ino` — do NOT power a solenoid from the Arduino.
- Long holds use kick-and-hold in the code (full power to slam, ~35% PWM to hold) so platformer movement holds don't cook the coils.
- Put the universal grounded tip on the jump piston and it still taps a phone screen.

### 20 CPS — read this before you expect it
20 CPS = a full down+up every 50ms. That JF-0530B needs ~45-50ms just to pull in at its *full 10mm stroke*, so at full stroke 20 CPS is impossible — anyone who tells you otherwise hasn't timed it. To actually hit 20 CPS in bursts:
1. Mount the piston so the tip hovers only **2-3mm above the key** (stop screw / spacer to limit travel)
2. Set the Sayo key to its **most sensitive rapid-trigger point** — it only needs a hair of travel to fire
3. Use the code's spam test (serial `X`) — 25ms down / 25ms up for 3 seconds — and check the Sayo actually registered every hit (a CPS counter / the Sayo app). If hits drop, shorten the stroke more.
4. Bursts only. At 20 CPS the coil gets hot fast; let it cool between attempts.

### Thinking Space II
Level ID **119544028**, ~1:06 long. Real macros exist — e.g. on [GD Macro List](https://www.gdmacrolist.com/level/119544028/thinking-space-ii): 240 FPS, **198-214 clicks** versions as `.gdr` / `.gdr2`. Honest note: it's a Top-1 Extreme Demon full of frame-perfects, so whether a physical piston clears it depends on your stroke/sync being dialled in — the design above is built for it, but expect a *lot* of calibration attempts, and some runs will die to a single late piston. That's the fun of it.
1. Download a TS2 macro there, export/convert it to JSON or CSV (see `converter/convert_macro.py`)
2. `python converter/convert_macro.py ts2.json --fps 240` → paste the output into `GD_Piston_Bot.ino`
3. Use the Geode sync below — manual button sync is not tight enough for this level.

### Geode connection (game ↔ bot)
`geode_mod/` is a Geode mod that talks to the Arduino over USB serial (115200):
- Attempt starts / retry → sends `S` → bot plays from 0, synced to the actual attempt
- Death → sends `R` → pistons stop immediately instead of smacking through a dead run
- Complete → sends `C` → bot stops
Build/install instructions are in `geode_mod/README.md`. The macro still lives on the Arduino, so there's zero per-click lag from the mod.

## V3 — Bluetooth + play from the mod
Swap the Arduino Uno for an **ESP32** (same MOSFET/solenoid/12V wiring, gates move to GPIO 25/26/27) and upload `arduino/GD_Piston_Bot_ESP32_BT/`. Now there's no cable between your PC and the bot.

**Pair it:**
1. Power the ESP32 — it shows up in Windows Bluetooth settings as **GD-IRL-Bot**. Pair it.
2. Windows creates a virtual COM port for it. Find the **Outgoing** one in Device Manager > Ports (e.g. COM5).
3. In GD, open the Geode mod's settings and set the COM port to that number. Done — the mod opens a COM port exactly like USB, it doesn't care that it's Bluetooth underneath.
4. USB serial still works simultaneously on the ESP32, same commands.

**Play the level from the mod (in-game keys, in a level):**
| Key | Does |
|---|---|
| F9 | Play the macro now |
| F10 | 20 CPS spam test (3 sec) |
| F11 | Stop everything |
| F8 | Test pistons 1-2-3 |
Plus the automatic stuff from before: attempt start → play, death → stop, complete → stop.

**Latency — the one trade-off:** Bluetooth adds ~15-40ms with a bit of jitter. The ESP32 code compensates for the *average* delay (`BT_COMP_MS`, default 25 — calibrate it: if clicks land consistently late, raise it). Jitter can't be fully removed, so: Bluetooth for platformers, normal levels, and convenience; plug in USB for Thinking Space II frame-perfect attempts. Both links are always live, so switching is just changing the mod's COM port setting.

## Two modes: WIRED for hard, BLUETOOTH for easy
| | HARD mode | EASY mode |
|---|---|---|
| Link | USB cable | Bluetooth (GD-IRL-Bot) |
| For | Demons, 10★, frame-tight levels — Thinking Space II | Easy/Normal/Harder, platformers, casual runs |
| Bot compensation | 0ms — exact timing | `BT_COMP_MS` (default 25ms) |
| Bot LED | Solid on | Off / slow blink |
| Mod port setting | Wired COM Port | Bluetooth COM Port |

**Auto by default:** the Geode mod checks the level when it loads — 10 stars or Demon → it opens the wired port and sends the bot `W` (HARD profile). Anything else → Bluetooth port + `B` (EASY profile). It re-picks every time you enter a level, closing/reopening the port if it changed.

**Force it your way:**
- Mod setting `Link Mode`: `auto` / `wired` / `bluetooth` (applies to every level)
- In a level: **F6** = force HARD profile on the bot, **F7** = force EASY profile
- On the bot itself: a physical switch — wire **GPIO33 to GND = HARD**, leave it open = EASY. Flip it and the bot changes profile live (watch the LED).

One bot, one macro — the mode only changes *how the start signal travels and how timing is compensated*, not the level data.

## Setup & calibration (do this first!)
1. Open `arduino/GD_IRL_Bot/GD_IRL_Bot.ino` in Arduino IDE, set `CALIBRATE = true`, upload.
2. It will press once per second. Tweak `REST_ANGLE` and `PRESS_ANGLE` until:
   - PC: spacebar clicks cleanly, every time, without bottoming out hard
   - Phone: a tap registers in a notes/tap-test app, every time
3. If it presses the wrong direction, swap the two angles.
4. Set `CALIBRATE = false`, re-upload.

## Make a macro for a real level
1. On PC: `pip install pynput`, then `python pc_recorder/record_macro.py`
2. Get GD ready on a level. Press **F8 and Play at the exact same instant**.
3. Play your best run (practice mode is fine for building it section by section).
4. Press F8 to stop. It writes `macro.txt`.
5. Paste that `macro[]` into the Arduino code, replacing the demo one. Re-upload.
6. For phone playback of a PC-recorded macro: same macro works — timings are identical. Just mount the phone version and run it.

**Pro tip:** Start with Stereo Madness. Expect 5-10 tries of tiny timing tweaks (`at` values ±20-50ms, and syncing your start) before a full clear. The start sync is everything — use the 3-second countdown in the code so your hands are free.

## Syncing the start (solo method)
1. Press the Arduino button → LED blinks 3 times over 3 seconds
2. Click Play in GD on the last blink
3. Bot takes over

## Troubleshooting
- **Servo jitters / Arduino resets:** power the servo from a separate 5V USB charger (share GND with Arduino). SG90s spike current.
- **Taps drift late by the end of a level:** your PC/phone is running a different FPS. Lock GD to a fixed FPS if you can, and record + play back on the same device/settings.
- **Phone taps don't register:** check the ground wire first — a floating (ungrounded) tip is the #1 cause. Then check the tip is ~10mm wide and hold is >=90ms.
- **Double presses:** arm is bouncing — raise REST_ANGLE a few degrees so it lifts clear.

## Files
- `arduino/GD_IRL_Bot/GD_IRL_Bot.ino` — the bot (universal tip, no modes)
- `tip_holder/universal_tip_holder.scad` — 3D-printable tip holder
- `sayo_base/sayo_base_plate.scad` — printable Sayo + servo base plate (O3C size by default)
- `arduino/GD_Piston_Bot/GD_Piston_Bot.ino` — **V2 piston bot: normal + platformer + 20 CPS spam + Geode sync**
- `sayo_cradle/sayo_o3c_piston_gantry.scad` — O3C cradle + 3-piston gantry
- `geode_mod/` — Geode mod (source + build files) that starts/stops the bot from inside GD
- `converter/convert_macro.py` — macro JSON/CSV → Arduino events (for Thinking Space II etc.)
- `arduino/GD_Piston_Bot_ESP32_BT/GD_Piston_Bot_ESP32_BT.ino` — **V3: ESP32 + Bluetooth piston bot (dual USB/BT)**
- `wood_build/WOOD_BUILD.md` — wooden box version: cut list + assembly, no 3D printer needed (recommended base material)
- `pc_recorder/record_macro.py` — record your own levels
- `pc_recorder/macro.txt` — created when you record

Have fun — film the first clear, it's hilarious watching a $5 servo beat a level.

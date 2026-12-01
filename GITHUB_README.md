# GD IRL Bot

A physical robot that plays **Geometry Dash**. Three solenoid pistons smack the keys of a **SayoDevice O3C/O3C++** sitting in a wooden box, driven by an **ESP32** and synced to the game by a **Geode mod**.

*There is an interactive 3D model of this exact wooden box in Muse, called "GD IRL Bot - 3D Wood Model" — spin it, explode it, and watch the pistons play a level.*

## What it does
- **Normal levels** — middle piston = jump
- **Platformers** — 3 pistons = Left / Jump / Right, with kick-and-hold for long movement holds
- **Up to 20 CPS bursts** — pistons hover 2–3 mm above the keys (short stroke = fast), Sayo set to its most sensitive rapid-trigger point
- **Two link modes, auto-picked by the Geode mod:**
  - **HARD (wired USB)** — for Demons / 10★ / frame-tight levels, 0 ms compensation
  - **EASY (Bluetooth)** — for easy/normal levels and platformers, ~25 ms compensation (`BT_COMP_MS`)
  - Forceable: mod setting, F6/F7 in-game, or a physical switch (GPIO33 → GND = HARD)
- **Phone tapping** — the jump piston carries a universal grounded conductive stylus tip, so it can also tap a touchscreen
- **Target level:** Thinking Space II (ID 119544028) — 240 FPS macros from gdmacrolist.com, converted with `converter/convert_macro.py`

## How the game talks to the bot
The Geode mod (`geode_mod/`) opens a COM port (USB or the Bluetooth virtual port) at 115200 baud and sends single characters:
`W` = HARD profile · `B` = EASY profile · `S` = attempt started, play · `R` = died/stop · `C` = complete · `P` = play (F9) · `X` = 20 CPS test (F10) · `1/2/3` = test pistons (F8) · F11 = stop

The macro lives on the ESP32, so there's no per-click lag from the mod.

## Repo layout
- `arduino/GD_Piston_Bot_ESP32_BT/` — main bot code (ESP32 + Bluetooth + OLED screen, dual mode)
- `arduino/GD_Piston_Bot/` — Arduino version (USB only)
- `arduino/GD_IRL_Bot/` — original servo version (slow levels / phone)
- `geode_mod/` — Geode mod source (build with `geode build`)
- `converter/convert_macro.py` — macro JSON/CSV → ESP32 event list
- `pc_recorder/record_macro.py` — record your own taps on PC
- `wood_build/WOOD_BUILD.md` — wooden box cut list + assembly
- `sayo_cradle/`, `sayo_base/`, `tip_holder/` — 3D-printable (OpenSCAD) alternatives
- `SHOPPING_AND_STEPS.md` — full shopping list + step-by-step build
- `GET_IT_DONE_FOR_YOU.md` — get the wood cut and the soldering done by someone else

## Build it
Follow `SHOPPING_AND_STEPS.md` (also published as a Google Doc). Short version: set up the Sayo → build the box → mount pistons 2–3 mm over the keys → wire 3 MOSFET channels → upload the ESP32 code → install the Geode mod → pair Bluetooth → play.

## Safety
12 V only ever goes to the solenoids/MOSFETs — never to an ESP32 pin. ESP32 and 12 V supply must share a ground. Solenoids get hot during 20 CPS bursts and long holds: bursts + cool-downs, and no closed lid on the box.

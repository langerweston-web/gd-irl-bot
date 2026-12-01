# GD IRL Bot — Shopping List & Build Steps

Your bot: 3 pistons smacking a SayoDevice O3C/O3C++ in a wooden box, run by an ESP32, synced to Geometry Dash by a Geode mod. Wired mode for hard levels, Bluetooth mode for easy levels. Normal levels + platformers. Target: Thinking Space II, up to 20 CPS bursts.

---

## PART 1 — SHOPPING LIST

## Buy links (tap to open the shop page — prices move, check on the page)
- SayoDevice O3C (Newegg): https://www.newegg.com/btxetuel-sayodevice-o3c-magnetic/p/32N-04U2-00G94?item=9SIC7S4M2F1322&utm_source=facebook&utm_medium=organic+shopping&utm_campaign=snc-facebook-api-dpa-_-gaming%20keyboard-_-generic%20brand-_-9SIC7S4M2F1322&source=region&negg_topt=1
- ESP32 boards (Amazon search): https://www.amazon.com/esp32/s?k=esp32
- JF-0530B pistons (eBay listing): https://picclick.com/DC-12V-03A-Solenoid-Electromagnet-Push-Pull-Type-157658459721.html
- IRLZ44N MOSFETs 10-pack (Amazon listing): https://pricehistory.app/p/irlz44n-irlz44-mosfet-transistors-47a-55v-irlz44npbf-0Lhfqumb
- 12V 3A power supply (Facmogu, Amazon): https://www.amazon.com/dp/B073WSWT34/ref=cm_sw_r_fa_ud_ct_KAG96XRV01TTD81YCT2S
- OLED screen SSD1306 (DIYmall, Amazon): https://www.amazon.com/dp/B00O2LLT30/ref=pfb_NUL_1_2_1452960779169uj
- ELEGOO kit — resistors, 1N4007 diodes, push buttons, breadboard, jumper wires all in one: https://www.amazon.com/dp/B09YRJQRFF
- 1000uF capacitors (Panasonic, Amazon): https://www.amazon.com/dp/B073YQB9X2
- Conductive stylus tips (Amazon): https://www.amazon.com/dp/B0BVW21L4G
- Copper tape (Amazon): https://www.amazon.com/dp/B085VXS4PT/ref=exports_top_sellers_mobile_cart_rec_m_sccl_1
- Baltic birch plywood 12mm sheets (Woodpeckers, Amazon): https://www.amazon.com/dp/B0CQKHLFL9/ref=cm_sw_r_cso_cp_apin_dp_YSZNX13TVXZTNABVS3X6
- Wood cut to size for you (MakerStock custom cuts): https://makerstock.com/collections/custom-cuts/products/1-2-baltic-birch-plywood-custom-cuts-1
- Mini slide/toggle switch (Amazon): https://www.amazon.com/dp/B0FNRDWD4B/ref=sr_1_11
- Rubber feet (Amazon): https://www.amazon.com/dp/B085DMB1XV/ref=cm_sw_r_cso_cp_apin_dp_F9JWFMQYSGRE3X9KQ16R
- Felt pads (Amazon): https://www.amazon.com/dp/B09KL6N4QK/ref=cm_sw_r_cso_cp_apin_dp_S6APJ91R4HE9YKYMYWSN_1


### A. The stuff that does the work
| # | Buy | Qty | What to search for | Rough price | Notes |
|---|---|---|---|---|---|
| 1 | SayoDevice O3C or O3C++ | 1 | "SayoDevice O3C++" | $30–45 | You may already have this. 3 keys + knob, 85 × 55mm |
| 2 | ESP32 dev board | 1 | "ESP32 DevKit V1" / "ESP32 WROOM" | $8–12 | The brain. Has Bluetooth built in — do NOT buy a separate Bluetooth module |
| 3 | Push solenoid (piston) | 3 (+1 spare) | "JF-0530B 12V solenoid" | $4–7 each | One per Sayo key. Spare because they're cheap and you'll abuse them at 20 CPS |
| 4 | MOSFET | 3 (+ spares) | "IRLZ44N" | ~$1 each / 10-pack $8 | One per piston. Must be logic-level (the "L" in IRLZ44N matters) |
| 5 | 12V power supply | 1 | "12V 2A DC adapter" | $10–12 | Powers ONLY the pistons. 2A minimum |
| 6 | Flyback diodes | 3+ | "1N4007 diode" | in kits / $5 pack | One across each solenoid — skipping these can kill the MOSFET/ESP32 |

### B. Electronics bits
| # | Buy | Qty | Notes |
|---|---|---|---|
| 7 | Resistors 220Ω + 10kΩ | 3 of each | Gate resistors + pulldowns, one set per piston. A resistor assortment kit covers both |
| 8 | Capacitor 1000µF (16V+) | 1 | Across the 12V rail, stops dips when pistons fire together |
| 9 | Breadboard or perfboard + jumper wires | 1 set | Perfboard is better for the final build (breadboard wires pop out when pistons smack) |
| 10 | USB cables | 2 | One for ESP32 (check if yours is USB-C or Micro-USB), one USB-C for the Sayo |
| 11 | Toggle switch (small) | 1 | The HARD/EASY physical switch (GPIO33 → GND = HARD) |
| 12 | Push button | 1 | Manual start button |
| 13 | Barrel jack / screw terminals | 1–2 | To connect the 12V adapter neatly |

### C. The wooden box
| # | Buy | Qty | Notes |
|---|---|---|---|
| 14 | Plywood, 12mm (1/2") | 1 small sheet / offcut | Baltic birch best, MDF also OK. Cut list is in wood_build/WOOD_BUILD.md — base is 180 × 120mm, so you don't need much |
| 15 | Wood screws + wood glue | small box | Pre-drill plywood or it splits |
| 16 | Rubber feet | 4 | Stops the box buzzing/walking at 20 CPS |
| 17 | Felt or thin foam pads | 1 sheet | Anywhere wood touches the Sayo |
| 18 | Rubber / silicone tips | 3 | On the piston tips — quieter, protects keycaps |

### D. The universal tip (for phone tapping too)
| # | Buy | Qty | Notes |
|---|---|---|---|
| 19 | Conductive stylus tips, 8–10mm | 1 pack | "replacement mesh/silicone stylus tips" — for the jump piston, so it can also tap a phone screen |
| 20 | Copper tape | 1 roll | Grounds the tip (wire it to ESP32 GND) — without this, phone taps often don't register |

### E. Tools you need (borrow if you don't own)
Saw (for the wood), drill + bits (7mm for piston holes), screwdriver, soldering iron + solder (strongly recommended for the MOSFET board), wire cutters, hot glue gun, ruler/caliper, sandpaper.

### F. Free — software, no buying
Geometry Dash (you own it), Geode (free mod loader), Arduino IDE (free), the bot code + Geode mod + macro converter (in this kit), Thinking Space II macro file (free from gdmacrolist.com, level 119544028).

| 25 | OLED screen, 0.96", SSD1306, I2C | 1 | ~$6 | NEW in v4: mounts on the front of the box. Shows PC link (Bluetooth/USB/none), MODE, and status, and lets you change settings ON THE BOT with 2 buttons — SET (GPIO13) cycles settings, + (GPIO14) changes them: MODE, BT COMP 0–60ms, BURST CPS 10–20, PHONE TAP 60–150ms. Settings save themselves. Wiring: VCC→3.3V, GND→GND, SDA→GPIO21, SCL→GPIO22. Install "Adafruit SSD1306" + "Adafruit GFX Library" in Arduino IDE. Black screen? Change SCREEN_ADDR 0x3C → 0x3D in the code |
| 26 | Small push buttons | 2 | ~$1 | The SET and + buttons next to the screen (start button + mode switch are already on the list) |

**Estimated total (not counting the Sayo + tools): roughly $77–117.**

---

## PART 2 — BUILD STEPS (in order — don't skip ahead)

### Stage 1 — Set up the Sayo (10 min)
1. Plug the Sayo into your PC.
2. In the Sayo app/web config, set the 3 keys to: **Left key = A (Left), Middle key = Space (Jump), Right key = D (Right)**.
3. Set the keys to their **most sensitive rapid-trigger** setting if yours has one.
4. Test in GD: each key should work by hand first. If it doesn't work by hand, the bot can't fix it.

### Stage 2 — Build the wooden box (1–2 hrs)
5. Cut the wood using the cut list in `wood_build/WOOD_BUILD.md`.
6. Sand everything, stick felt pads where the Sayo will sit.
7. Glue + screw the 4 pocket strips onto the base, leaving an **86 × 56mm** gap. Drop the Sayo in — snug, no rocking, with a 16mm gap at the back for its USB-C cable.
8. Fit the 2 uprights either side of the pocket, lined up with the Sayo's key row (measure your key row position first).
9. Fit the top bar across the uprights, about **62mm** above the base.
10. Drill the 3 piston holes in the top bar at your measured key spacing (~21mm). Make the middle (jump) hole a short slot so you can nudge it left/right.
11. Stick the 4 rubber feet under the base.

### Stage 3 — Mount the pistons (30 min)
12. Bolt (don't just screw — wood compresses) the 3 solenoids to the top bar, plungers pointing straight down at the centre of each key.
13. Set the height so each piston tip hovers only **2–3mm above its key**. This is THE most important step for speed — full 10mm travel is too slow for 20 CPS. Use spacers/stop screws.
14. Fit rubber tips. Fit the conductive stylus tip + copper tape ground wire on the middle (jump) piston if you want phone mode.
15. Push each piston down by hand: it should click its key cleanly and spring back. Fix alignment now, not later.

### Stage 4 — Wire the electronics (1 hr, take it slow)
16. Build 3 identical MOSFET channels on perfboard (diagram is in the header of the ESP32 code file):
    - 12V (+) → solenoid (+) … solenoid (−) → MOSFET Drain … MOSFET Source → GND
    - ESP32 pin → 220Ω → MOSFET Gate, plus 10kΩ from Gate → GND
    - Diode across each solenoid: stripe end → +12V side
    - Pins: **Left = GPIO25, Jump = GPIO26, Right = GPIO27**
17. Join the grounds: ESP32 GND, 12V supply GND, and MOSFET sources must ALL connect. The ESP32 is powered by USB — never by the 12V supply.
18. Add the 1000µF capacitor across the 12V + and GND (mind the +/− legs).
19. Wire the toggle switch: GPIO33 → switch → GND (closed = HARD mode). Wire the start button: GPIO32 → button → GND.
20. **Double-check the diode direction and the MOSFET legs before you power anything.** One backwards diode can end the project early.

### Stage 5 — Load the bot code (20 min)
21. Install Arduino IDE, add the ESP32 board package (Boards Manager → "esp32 by Espressif").
22. Open `arduino/GD_Piston_Bot_ESP32_BT/GD_Piston_Bot_ESP32_BT.ino`, select your ESP32 board + port, upload.
23. Open Serial Monitor (115200). Send `1`, `2`, `3` — each piston should fire once. Send `X` — jump piston does the 3-second 20 CPS test. **If a piston doesn't fire, stop and fix wiring — don't move on.**

### Stage 6 — Test on the Sayo (30 min)
24. Put the Sayo in the pocket, plug it in, open a CPS counter or the Sayo test page.
25. Run `1` `2` `3` again — every press must register on the correct key, every time.
26. Run `X` (20 CPS test) and check the counter: if clicks are missing, lower the piston (shorter gap) and check the Sayo's rapid-trigger sensitivity. Repeat until it registers cleanly. Let the coil cool between tests.

### Stage 7 — Install the Geode mod (20 min)
27. Install Geode in GD if you haven't.
28. Build + install the mod in `geode_mod/` (steps in `geode_mod/README.md` — Geode SDK + `geode build`).
29. In the mod's settings set BOTH ports: **Wired COM Port** (ESP32's USB port) and **Bluetooth COM Port** (see Stage 8). Leave Link Mode on **auto**.

### Stage 8 — Bluetooth pairing (10 min)
30. Power the bot, open Windows Bluetooth settings, pair **GD-IRL-Bot**.
31. Find its **Outgoing** COM port in Device Manager → Ports, put that number in the mod settings (Stage 7).

### Stage 9 — First real level (easy mode)
32. Flip the bot to EASY (switch open), open an easy level in GD.
33. Start the level — the mod sends the start, the bot should play. Die on purpose: the pistons must stop the instant you die. If they don't, check the mod is connected to the right port.
34. In-level keys: **F9** play, **F10** spam test, **F11** stop, **F6** force HARD, **F7** force EASY, **F8** test pistons.

### Stage 10 — Platformers
35. Same bot, nothing to rebuild — the 3 Sayo keys are already Left/Jump/Right. Load a platformer macro (Stage 11 method) and run it. Long Left/Right holds are handled by kick-and-hold in the code so the coils don't overheat.

### Stage 11 — Thinking Space II (hard / wired mode)
36. Plug in the USB cable. Flip the switch to HARD (or just enter the level — auto mode picks wired for a Demon).
37. Download a Thinking Space II macro from gdmacrolist.com (level **119544028**, 240 FPS version).
38. Export/convert it to JSON or CSV, then run: `python converter/convert_macro.py ts2.json --fps 240`
39. Paste the output into the ESP32 code where the demo macro is, re-upload.
40. Run it. Expect deaths from single late clicks while you calibrate: adjust `BT_COMP_MS` (Bluetooth only — wired should be 0), piston height, and the macro's first-click timing in small steps. This level is the final boss of this whole project — Stereo Madness → a Hard Demon → TS2 is the sane order.

### Safety / don't-fry-things checklist
- 12V only ever goes to the solenoids + MOSFET drains — never to an ESP32 pin.
- Common ground between ESP32 and 12V supply, always.
- Solenoids get hot at 20 CPS and during long holds — bursts, cool-downs, no closed lid on the box.
- If anything smells hot or a MOSFET is too hot to touch, power off and re-check Stage 4 wiring.

# Shopping list — GD IRL Bot v3 (ESP32 + 3 pistons + wood box)

This is the final build as of 2026-11-30: ESP32 brain, Bluetooth for easy
levels, USB wired for hard levels (Thinking Space II), 3 pistons over a
SayoDevice O3C / O3C++, wooden box instead of a 3D-printed cradle.
Prices below are rough US typical prices, not checked live — the exact
part numbers are what matters most.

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

## You already have (don't buy again)
- [ ] SayoDevice O3C / O3C++ (3 keys + knob) — user confirmed
- [ ] PC with Geometry Dash + Geode installed (for the mod in `geode_mod/`)
- [ ] USB cable for the Sayo (USB-C)

## Electronics — the core
- [ ] **ESP32 DevKit board ×1** (~$8–12) — must be a classic-Bluetooth
      board (ESP32, not ESP32-C3/S2 — those have no Bluetooth Classic/SPP).
      This replaces the Arduino Uno from v1/v2. Gates are GPIO 25/26/27.
- [ ] **Push solenoids JF-0530B, 12V, 10mm stroke ×3** (~$3–5 each)
      — one per Sayo key: Left / Jump / Right. Buy 4 if you want a spare;
      they are cheap and easy to kill while calibrating the 2–3mm stroke.
- [ ] **MOSFETs IRLZ44N ×3** (~$1 each) — one per solenoid. TIP120 also
      works, per the README, but IRLZ44N runs cooler with the ESP32's 3.3V gate.
- [ ] **Flyback diodes 1N4007 ×3** — one across each solenoid, stripe
      (cathode) to +12V. Do not skip these; without them the solenoid
      spike can kill the MOSFET/ESP32.
- [ ] **Resistors: 220Ω ×3, 10kΩ ×3** — 220Ω in series with each MOSFET
      gate, 10kΩ gate-to-GND. Usually included in an Arduino starter kit.
- [ ] **12V power supply, 3A** (~$10) — powers the solenoids ONLY.
      Do NOT power solenoids from the ESP32/USB. Join its GND to ESP32 GND.
      2A is the bare minimum; 3A is safer when two pistons fire together
      in a platformer hold.
- [ ] **Push button ×1** — start button, GPIO32 → GND (manual start).
- [ ] **Toggle switch ×1** — HARD/EASY switch, GPIO33 → GND = HARD
      (wired), open = EASY (Bluetooth). Mount it on a front corner of
      the wood box where you can reach it.
- [ ] **USB cable for the ESP32** — micro-USB or USB-C depending on your
      board; this is also the wired link for HARD mode.
- [ ] **Breadboard / perfboard + jumper wires** — to mount the 3 MOSFET
      circuits. A small perfboard soldered up is sturdier than a breadboard
      once the pistons start smacking at 20 CPS.
- [ ] **USB cable, PC → ESP32 (wired mode)** — same cable as above;
      plus a Bluetooth-capable Windows PC for EASY mode (no extra module).

## The tip (phone + Sayo, one tip)
- [ ] **Conductive silicone stylus tips, 8–10mm ×1–3** (~$6 for a pack)
      — put one on the Jump piston; it also taps a phone screen.
- [ ] **Copper tape + thin wire** — wrap the tip base, run to ESP32 GND.
      This grounding is what makes phone taps register.
- [ ] **Coin / small plastic disc ×1** — rigid backing behind the soft tip
      so it can press a Sayo key instead of just squishing.

## Wood box — see `wood_build/WOOD_BUILD.md` for the cut list
- [ ] **12mm (1/2") plywood, one small sheet** — Baltic birch if you can
      get it. Base 180×120mm, gantry top bar 140×30mm, uprights, pocket
      strips. MDF also works but seal/paint it and mind the dust.
- [ ] **Wood screws + wood glue** — pre-drill every hole near an edge
      or plywood splits. Use bolts + nuts through the top bar for the
      pistons if you can — wood compresses and screws loosen over time.
- [ ] **Rubber feet ×4** — under the base; at 20 CPS a hard base on a
      hard desk buzzes and walks.
- [ ] **Felt / rubber pads** — anywhere the Sayo or a phone touches wood.
- [ ] **Thin foam pad** (optional) — under the Sayo to cut the smack noise.

## Tools you may already have
- Drill + small bits (piston holes ~7mm in the top bar, middle hole
  filed into a short slot so Jump can slide a mm to centre it)
- Screwdriver, saw, sandpaper, soldering iron + solder

## If you have an Arduino starter kit already
Skip: resistors, push button, jumper wires, breadboard. You still need
the ESP32, the 3 solenoids + MOSFETs + diodes, the 12V supply, the wood,
and the stylus tip — those are not in a standard kit.

## Order of buying (if you want to test before committing)
1. ESP32 + 1 solenoid + 1 MOSFET + 1 diode + 12V supply — prove one
   piston fires the Jump key and the 20 CPS spam test (`X`) registers.
2. Then the other 2 solenoids/MOSFETs/diodes for platformers.
3. Wood last — measure your real key spacing first (~21mm) before
   drilling the gantry top bar.

## Rough total
About $50–70 for everything new (not counting the Sayo, PC, or GD),
plus wood/screws if you don't have scraps. The v1 servo version was
$25–35; the pistons + ESP32 + 12V supply are the extra cost, and they
are what make 20 CPS and Thinking Space II attemptable at all.

## Safety — read before wiring
- 12V goes to the solenoids only, never to the ESP32.
- Common ground: 12V supply GND joined to ESP32 GND.
- Flyback diode on every solenoid, stripe to +12V.
- Solenoids get hot at 20 CPS — bursts only, let them cool between attempts.

# Get Someone Else To Do It — copy-paste pack

Two jobs, two different kinds of people. Both texts below are ready to copy.

---

## JOB 1 — Wood pieces (online, ships to you)

**Who: MakerStock** — maker stock.com, product: "1/2" / 12mm Baltic Birch Plywood Cut-to-Size"
They cut to your exact sizes online, no minimum order, typical lead time 2–4 business days, $12 flat-rate shipping in the US. Custom cuts are non-returnable, so check the list twice.

**Paste this list into their custom-cut order (all 12mm / 1/2" Baltic birch):**

| Qty | Size (inches) | Size (mm) | Part |
|---|---|---|---|
| 1 | 7.09" × 4.72" | 180 × 120 | Base board |
| 1 | 3.70" × 0.39" | 94 × 10 | Pocket strip — front |
| 2 | 1.54" × 0.39" | 39 × 10 | Pocket strip — back, left + right (leaves a 16mm gap in the middle for the USB-C cable) |
| 2 | 0.39" × 2.20" | 10 × 56 | Pocket strips — sides |
| 2 | 0.79" × 2.76" | 20 × 70 | Gantry uprights |
| 1 | 5.51" × 1.18" | 140 × 30 | Gantry top bar (you / a drill owner still drills the 3 piston holes later — they need to line up with YOUR Sayo key row) |

Or email it to support@makerstock.com / sales@makerstock.com and ask for a quote with those exact sizes.

**Backup options:** Home Depot / Lowe's cut plywood free in store if you bring this list. Ponoko laser-cuts wood but their birch plywood is thin (up to ~6mm) — good for a thinner lid/plate, NOT for this 12mm base.

---

## JOB 2 — Soldering (a local electronics person)

**Who to look for, in order:**
1. A local **makerspace** — most have electronics nights and members who'll solder a small board for cheap / pizza money. Google "makerspace near me".
2. A **phone / electronics repair shop** — they solder all day. Walk in with the parts + the text below.
3. **Taskrabbit** (search "electronics" / handyman with soldering) or a local Facebook maker / Arduino group.

**Copy-paste this job post / message:**

> Hi! I need a small electronics board soldered for a hobby robot project. I will supply ALL the parts and a simple diagram. The job:
>
> Build 3 identical channels on a perfboard. Each channel is: one IRLZ44N MOSFET, one 220Ω resistor, one 10kΩ resistor, and one 1N4007 diode. Each channel connects an ESP32 pin (GPIO 25, 26, 27) to a small 12V solenoid (a little piston).
>
> Also solder: one 1000µF capacitor across the 12V + and ground rails, a common ground rail joining everything, a small toggle switch, and a push button, with wires long enough to reach the solenoids (about 20cm).
>
> I have a wiring diagram with every connection written out — no design work needed, just clean soldering. Nothing gets plugged into power until we test it together / I test it. About 1 hour of work. Happy to pay your normal rate. Thanks!

**What to hand them:** ESP32, 3× solenoids, 3× IRLZ44N, 3× 1N4007, resistors, capacitor, perfboard, switch, button, wire — plus a printout of the wiring header from `arduino/GD_Piston_Bot_ESP32_BT/GD_Piston_Bot_ESP32_BT.ino`.

**Safety note for whoever does it:** the diode stripe goes to the +12V side on every channel, and 12V must never touch an ESP32 pin. If they ask about either of those unprompted, they're the right person.

---

## What YOU still do (it's easy, no tools)
- Glue/screw the wood pieces together when they arrive (Stage 2 in the doc — felt pads, pocket strips around the Sayo)
- Plug everything in, upload the code, run the tests (Stages 5–9 in the doc)

## Links
- Wood cut to size for you — MakerStock custom cuts: https://makerstock.com/collections/custom-cuts/products/1-2-baltic-birch-plywood-custom-cuts-1
- Hire someone by the hour — Taskrabbit (look for "Electrical help"): https://www.taskrabbit.com
- Find a makerspace near you — directory (USA): https://venturefounders.com/maker-and-hacker-spaces-directory-usa/

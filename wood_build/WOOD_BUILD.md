# Wooden Box Build — no 3D printer needed

Yes, wood is a *good* choice for this box — arguably better than plastic for the base. It's heavy (the box won't walk across your desk when the pistons fire at 20 CPS), it soaks up vibration/noise, it's cheap, and you can drill/screw into it as you adjust things. Cardboard flexes, printed PLA can crack at screw holes — plywood just works.

## Use this wood
- **Best: 12mm (1/2") plywood** — Baltic birch if you can get it. Flat, stable, doesn't split when you screw near an edge.
- **Also fine: MDF** (heavier, even deader for vibration — but seal/paint it, the dust is nasty when cutting and edges crumble if you over-tighten screws).
- **Avoid:** balsa (too soft), thick solid pine for the gantry bar (can warp/flex), and anything under ~9mm for the base.

## Don't rout a pocket — build the pocket UP
Routing an exact 85×55mm hole is the hard way. Instead, glue/screw 4 thin strips *on top of* a flat base board, leaving an 86×56mm gap in the middle. The Sayo drops into that gap. Same result, only a saw needed.

## Cut list (all 12mm plywood unless noted)
| # | Piece | Size (mm) | What it is |
|---|---|---|---|
| 1 | Base board | 180 × 120 | Everything mounts to this |
| 2 | Pocket strip — front | 94 × 10 × ~10 high* | Front wall of the Sayo pocket |
| 3 | Pocket strip — back | 94 × 10 × ~10 high* | Back wall (leave a 16mm gap in the middle for the USB-C cable) |
| 4 | Pocket strips — sides ×2 | 10 × 56 | Side walls of the pocket |
| 5 | Gantry uprights ×2 | 20 × 70 high | Stand either side of the Sayo |
| 6 | Gantry top bar | 140 × 30 | Goes over the key row, holds the 3 pistons |
| 7 | Phone ledge (optional) | 120 × 80, 6mm | Slides/clamps next to the pocket for phone mode |

*Pocket strips: rip a thinner strip or stack two 6mm pieces — you want ~10mm wall height, enough to grip the Sayo's body without covering its keys/screen/knob.

Pocket inside dimensions: **86 × 56mm** (Sayo O3C/O3C++ is 85 × 55mm — that 1mm is wiggle room; add a felt/rubber pad inside if yours rattles).

## Assembly
1. Sand everything. Wood + a glass phone screen / nice keypad = put felt or rubber pads anywhere the Sayo or phone touches wood.
2. Lay the Sayo in the centre-front of the base, mark around it, then glue + screw the 4 pocket strips to those marks. Test-fit: it should drop in snug, not need forcing, and not rock.
3. Screw the 2 uprights to the base, either side of the pocket, lined up with the **key row** (measure from the front edge of *your* Sayo to the centre of its keys — that's where the top bar needs to sit).
4. Screw the top bar across the uprights, ~62mm above the base top (Sayo is ~32mm tall, piston body ~30mm — check your stack height before final screws).
5. Drill the 3 piston holes in the top bar: centre-to-centre = your key spacing (measure it, ~21mm), hole ~7mm for the plunger + 2 small screw holes per solenoid body. **Make the middle hole a short slot** (file it oval) so you can slide the jump piston a mm left/right to perfectly centre it.
6. Add rubber feet under the base. At 20 CPS a hard base on a hard desk will buzz and walk — feet + wood weight fixes it.
7. Mount the ESP32 + MOSFETs on the back half of the base (behind the pocket), and the HARD/EASY toggle switch on a front corner where you can reach it. Keep the 12V wiring short and away from where your hands go.

## Wood-specific tips
- Pre-drill every screw hole in plywood near an edge, or it *will* split.
- If a piston mount loosens over time (wood compresses), use threaded inserts or just bolts + nuts through the top bar instead of wood screws for the pistons.
- Don't build a full closed lid over the top — solenoids get hot during spam sections and need air. The open gantry design is on purpose.
- Want it quieter? A thin foam pad under the Sayo and rubber tips on the pistons cut the "smack" noise a lot, without slowing the piston (keep foam out of the piston's travel path).

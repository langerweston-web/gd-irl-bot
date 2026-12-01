"""
GD IRL Bot - Macro Converter
Turns a recorded macro into the Event[] list for GD_Piston_Bot.ino.

Supports:
  1. CSV:  time_ms,input,down     input = jump/left/right (or 1/2/3 for player1 buttons in normal levels)
           e.g.  1234,jump,1
  2. JSON: a list of {"frame": N, "button": 1|2|3, "down": true} at a known FPS
           (the shape most GD macro tools can export / be converted to)
           button 1 = jump, 2 = left, 3 = right  (GD's internal button IDs)

For .gdr / .gdr2 files (e.g. Thinking Space II from gdmacrolist.com):
  Those are binary replay files for xdBot etc. Convert them to JSON/CSV first
  with your macro tool's export, or a gdr->json converter, then run this.
  This script deliberately doesn't guess at the binary format.

Usage:
  python convert_macro.py macro.csv  --fps 240 --out macro_events.h
  python convert_macro.py macro.json --fps 240 --out macro_events.h
Then paste macro_events.h's contents into GD_Piston_Bot.ino, replacing the demo macro[].
"""
import argparse, csv, json, sys

NAME = {"jump": "IN_JUMP", "left": "IN_LEFT", "right": "IN_RIGHT",
        "1": "IN_JUMP", "2": "IN_LEFT", "3": "IN_RIGHT"}

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    ap.add_argument("--fps", type=float, default=240.0, help="FPS for frame-based JSON (GD macros are usually 240)")
    ap.add_argument("--out", default="macro_events.h")
    args = ap.parse_args()

    events = []  # (at_ms, input_name, down_bool)
    if args.file.endswith(".csv"):
        with open(args.file) as f:
            for row in csv.DictReader(f):
                events.append((int(row["time_ms"]), NAME[row["input"].strip().lower()],
                               row["down"].strip() in ("1", "true", "True")))
    elif args.file.endswith(".json"):
        data = json.load(open(args.file))
        items = data.get("inputs", data) if isinstance(data, dict) else data
        for it in items:
            at = int(it["frame"] / args.fps * 1000)
            events.append((at, NAME[str(it["button"])], bool(it["down"])))
    else:
        sys.exit("Use a .csv or .json file - see the docstring for .gdr files.")

    events.sort()
    lines = ["Event macro[] = {"]
    for at, name, down in events:
        lines.append(f"  {{ {at}, {name}, {'true' if down else 'false'} }},")
    lines.append("};")
    out = "\n".join(lines) + "\n"
    open(args.out, "w").write(out)
    print(f"Wrote {len(events)} events to {args.out}")
    print(out[:600])

if __name__ == "__main__":
    main()

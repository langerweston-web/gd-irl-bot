"""
GD IRL Bot - Macro Recorder (PC)
Records your spacebar / mouse clicks while you play (or while you watch a
perfect run / use practice mode), then outputs an Arduino-ready macro[].

Install:  pip install pynput
Run:      python record_macro.py
Controls:
  F8  = start / stop recording (press F8 at the SAME moment you click Play)
  Space / Left Click = the taps being recorded
Output:
  macro.txt  - paste this straight into GD_IRL_Bot.ino, replacing the demo macro[]
"""
import time
from pynput import keyboard, mouse

recording = False
start_time = 0.0
events = []  # (at_ms, is_press, timestamp)
press_start = None

def now_ms():
    return int((time.time() - start_time) * 1000)

def on_press(key):
    global recording, start_time, events, press_start
    if key == keyboard.Key.f8:
        if not recording:
            recording = True
            start_time = time.time()
            events = []
            print("RECORDING... press F8 again to stop. Play the level NOW.")
        else:
            recording = False
            save()
        return
    if recording and key == keyboard.Key.space and press_start is None:
        press_start = now_ms()

def on_release(key):
    global press_start
    if recording and key == keyboard.Key.space and press_start is not None:
        hold = max(30, now_ms() - press_start)
        events.append((press_start, hold))
        print(f"  tap at {press_start}ms, hold {hold}ms")
        press_start = None

def on_click(x, y, button, pressed):
    global press_start
    if not recording or button != mouse.Button.left:
        return
    if pressed and press_start is None:
        press_start = now_ms()
    elif not pressed and press_start is not None:
        hold = max(30, now_ms() - press_start)
        events.append((press_start, hold))
        print(f"  click at {press_start}ms, hold {hold}ms")
        press_start = None

def save():
    lines = ["Tap macro[] = {"]
    for at, hold in sorted(events):
        lines.append(f"  {{ {at}, {hold} }},")
    lines.append("};")
    out = "\n".join(lines)
    with open("macro.txt", "w") as f:
        f.write(out + "\n")
    print(f"\nSaved {len(events)} taps to macro.txt\n")
    print(out)
    print("\nPaste that into GD_IRL_Bot.ino, re-upload, and run it back.")

print("GD Macro Recorder ready. Focus GD, press F8 + Play at the same instant.")
with keyboard.Listener(on_press=on_press, on_release=on_release) as kl, \
     mouse.Listener(on_click=on_click) as ml:
    kl.join()

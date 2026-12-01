# GD IRL Bot Link — Geode mod

Makes the game itself start/stop the physical piston bot, over the Arduino's USB cable. No more pressing a button and clicking Play at the same time — this is what makes frame-tight levels like Thinking Space II even *attemptable* with a real bot.

## What it does
| Game event | Sends | Bot does |
|---|---|---|
| Attempt starts / retry | `S` | Plays the macro from 0, synced to the attempt |
| You die | `R` | All pistons up, stops instantly |
| Level complete | `C` | Stops |

Works for normal *and* platformer levels — platformer attempts/checkpoints also go through PlayLayer, and the macro format already carries Left/Right/Jump separately.

## Install
1. Install [Geode](https://geode-sdk.org) in GD (if you haven't already).
2. Install the Geode SDK + CLI on your PC (docs on the Geode site), open a terminal in this `geode_mod` folder, run: `geode build`
3. Copy / install the built `.geode` file via Geode in-game (or `geode install` if the CLI offers it).
4. Plug in the Arduino, note its COM port in Arduino IDE (Tools > Port), set that port in this mod's settings in Geode. Baud is 115200 on both sides — don't change one without the other.
5. Upload `GD_Piston_Bot.ino`, start a level. The pistons should fire in sync, die when you die, and retry when the game retries.

## Notes
- Windows only right now (it uses Win32 serial). Mac would need a termios version of `openSerial`/`sendCmd`.
- If GD updates and the mod stops compiling, it's almost always a renamed PlayLayer function — check Geode's current bindings. The S/R/C protocol doesn't change.
- The mod only *starts/stops* the bot. The macro itself still lives in the Arduino code — the game isn't sending individual clicks, so there's no extra lag per click.

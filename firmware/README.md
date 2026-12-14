# Firmware

Open [plotbot.ino](plotbot/plotbot.ino) in Arduino IDE and pick Arduino Uno. `maxX` and `maxY` start at zero. Before homing, measure the safe travel on each axis from 2 mm past the home switch and put those numbers in the sketch. Both need to be above 2 mm.

Set Serial Monitor to **9600 baud** and **Newline**. Check that both switches work and keep a way to cut motor power during the first run. Send `H` and wait for `homed`. If an axis moves away from its switch while homing, stop and flip its `TowardHome` setting before trying again.

| Send | What it does |
|---|---|
| `H` | Enable the motors and home X and Y |
| `X 20` | Move X to 20 mm |
| `Y 30` | Move Y to 30 mm |
| `U` | Pen up |
| `D` | Pen down |
| `S` | Turn off the motors and lift the pen |

Send one command at a time. X and Y take whole millimetres and move independently. After `S`, send `H` before drawing again. For a first test, try the [20 mm square](square-20mm.txt) and skip `D` to keep the pen up.

# Wiring

These are the pins the Uno sketch uses with the CNC Shield V3.

| From | To |
|---|---|
| 12 V adapter positive | CNC Shield VMOT and buck IN+ |
| 12 V adapter negative | CNC Shield motor ground and buck IN- |
| Buck OUT+ set to 5 V | Servo V+ and 5 V fan positive |
| Buck OUT- | Servo and fan grounds, shared with Uno ground |
| USB | Uno logic power |
| Uno D2 / D5 | X driver STEP / DIR through the CNC Shield |
| Uno D3 / D6 | Y driver STEP / DIR through the CNC Shield |
| Uno D8 | Both driver enable pins, active low |
| Uno D9 / D10 | X / Y normally open limit switches to ground |
| Uno D11 | Servo signal |
| X and Y driver motor outputs | The matching bipolar motor coil pairs |

Set the buck to 5 V with a meter before plugging in the servo or fan. That 5 V goes to the servo and fan only. The Uno gets power over USB, and everything shares ground.

With the power off, match each driver's pins to the shield and find the two coil pairs on each motor. Set the driver current for your motors and the jumpers for 16 microsteps. Check which shield header goes to Uno D11 before plugging in the servo signal.

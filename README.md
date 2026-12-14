# PlotBot

I wanted a machine that could write my notes for me, so I'm building a pen plotter. I had an Arduino Uno collecting dust at home, so I'm putting it to use and Hack Club doesn't have to pay for one. The Uno gets the drawing over USB. Two stepper motors move the pen, and a little SG90 servo lifts it between strokes.

![Current FreeCAD assembly with the electronics box open](images/assembly.png)

[Open the full FreeCAD assembly](cad/PlotBot.FCStd) · [STLs](cad/stl/) · [Editable parts](cad/source/) · [STEP files](cad/step/) · [BOM](bom.csv)

The cover is hidden in this view so I can see the Uno, shield and drivers. In FreeCAD, expand **Electronics box** and toggle **Box Cover** to put it back. The assembly also has the buck converter, fan, both switches, both motors and the pen lift.

## Parts

I already have the shield and all 11 printed pieces. There are ten STL files, and the finger knob is the only one I need two of. I moved the screw posts out of the way of the Arduino stack and raised the rail seat on the sled. The sled, box and lid have updated STEP and STL files.

I haven't built it yet. I still need to sort out the motor and idler mounts, belt anchors and pen-lift linkage. The hardware in the file is there to check space and positioning. I'll start by checking how the bearings sit in the sled and how the servo fits in the cradle.

## Wiring

USB powers the Uno. The motors run off 12 V and a buck converter supplies 5 V to the servo and fan. They all share ground. Keep the buck's 5 V output separate from the Uno's 5 V pin.

![Uno pins, power connections and limit switches](images/wiring.png)

The [KiCad drawing](electronics/plotbot-wiring.kicad_sch) shows power, the switches, and the servo. Use the [wiring table](electronics/README.md) for the CNC Shield and motors.

## First drawing

I'm going to draw a [20 mm square](firmware/square-20mm.txt) and measure both sides with a ruler. That should tell me if one axis is moving farther than the other.

Both travel limits start at zero in the [Arduino sketch](firmware/plotbot/plotbot.ino). Before the motors can move, I'll need to measure the usable travel on each axis and enter those numbers. The [setup notes](firmware/README.md) cover homing and the commands to send over USB.

## Project history

I submitted an earlier version of this project and it was rejected. After making changes, I pushed the revised project to this repo in one commit.

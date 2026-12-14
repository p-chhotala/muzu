# MUZU: MP3 Player Journal

## 11 December 2026: Getting started (30m)

Started my new project for "FABRICATE", an MP3 player. I was thinking about this for a long time and finally I am making it. Firstly, I am making a list of components that are required for the project.

I need:

- ESP32-C3
- PCB
- 0.96" OLED display
- Push buttons
- DFPlayer
- AUX jack output module (TRRS)

I also just started tinkering with some music. I didn't get all the components in the simulation, but it's a good start.

![Simulation with the OLED showing a Now Playing screen](images/01-simulation.png)

## 12 December 2026: Getting on the PCB (2h)

I started designing the PCB for the project. I am using KiCad for it. I was gathering components in the schematic editor and found that some components were not available, so I started digging and found the symbol and footprint files for all the remaining components.

I had forgotten how to add external footprints in KiCad, so I went through some tutorials on YouTube. After approximately 45 minutes I could finally put my hands on the circuit diagram. After 2 hours of work the schematic is ready. The next step is PCB design.

![Schematic in KiCad](images/02-schematic.png)

## 13 December 2026: PCB design is ready! (3h 30m)

After a lot of trial and error, the final PCB design is here. I learned many new things about PCB designing. It took almost three and a half hours to completely finish the circuit. It was a very fun experience and I have to do more work on the PCB.

![PCB layout in KiCad](images/03-pcb.png)

## 14 December 2026: Making the case

Now the electrical work is done and it's time for some CAD work. I am using Onshape (a browser-based CAD software) to design the case. It was very complicated for me, so I took some help from Claude AI for the measurements and the base case.

This design was inspired by the game "Cyberpunk 2077" and the final result was fascinating. The goal is to keep it cyber-style and as compact as possible. My next step is to make MUZU into real hardware.

![MUZU case in Onshape](images/04-case.png)

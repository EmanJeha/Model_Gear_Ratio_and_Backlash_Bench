GEAR RATIO AND BACKLASH BENCH - MIS Project 07 (Science + Math + ICT) - one-link version

Files (upload ALL of them side by side to one GitHub repository, no folders), e.g. repository GearBench:
  index.html          the website (Install + Connect + Demo mode + analysis)
  gear_program.hex    the program the website installs (it is also inside index.html)
  gear_logger.ino     the same logger for the Arduino IDE (optional)
  sample_run1.csv     sample run 1 (12 / 36 teeth, 2400 counts per turn)
  sample_run2.csv     sample run 2
  wiring.jpg          wiring diagram
Settings > Pages > Deploy from a branch > main > / (root) > Save.
Open https://emanjeha.github.io/GearBench/ in Chrome or Edge on a laptop.

1. Install: plug in the Arduino Uno and press "Install on Arduino" - no Arduino IDE (once per Arduino).
   It connects by itself; next time press Connect. Turn a gear: the counts change in the badge.
2. Type the tooth counts and the mesh (two gears touching = opposite directions).
3. Calibrate the counts per turn: press Calibrate, turn the INPUT exactly 5 turns, press again
   (KY-040 about 80 counts per turn; a 600 P/R optical encoder 2400).
4. Record: turn the crank slowly and steadily, pause, reverse - at least 5 times - then Stop.
   The page finds stable intervals (speed ratio) and measures the backlash at every reversal.
5. Save several runs with labels (e.g. "aligned", "shafts 1 mm apart") and compare them.

No hardware? "Demo mode" simulates a 12:36 gear pair with adjustable backlash and two 2400-count
encoders (runs are labelled demo). "Sample run 1 / 2" load the sample files.

Wiring (see wiring.jpg)
  Input-shaft encoder:   CLK (A) -> D2   DT (B) -> D3   + -> 5V   GND -> GND
  Output-shaft encoder:  CLK (A) -> D4   DT (B) -> D5   + -> 5V   GND -> GND
  Use the breadboard rails so both encoders share 5V and GND. Fix each encoder shaft firmly to its
  gear axle (tight tube or hot glue) so it does not slip.

Resolution: the backlash can only be measured to about one encoder step (360 / counts per turn).
KY-040 = 4.5 degrees - use optical encoders or a large output gear for better readings.
Install works with the Arduino Uno R3 / Nano (ATmega328P); other boards: gear_logger.ino in the IDE.
Scientific note: this bench measures kinematics and backlash, not forces.

GEAR RATIO AND BACKLASH BENCH - SETUP (MIS Science + Math + ICT, Project 07)

Files: index.html, gear_logger.ino, sample_run1.csv, sample_run2.csv
Website: upload index.html and the two sample CSV files, side by side (no folders).
1. Create a GitHub repository, e.g. GearBench, and upload the files.
2. Settings > Pages > Deploy from a branch > main > / (root) > Save.
3. Open https://emanjeha.github.io/GearBench/ in Chrome or Edge on a laptop.

Arduino wiring (two quadrature rotary encoders, e.g. KY-040 or an optical encoder):
   Input-shaft encoder:   A (CLK) -> D2   B (DT) -> D3   + -> 5V   GND -> GND
   Output-shaft encoder:  A (CLK) -> D4   B (DT) -> D5   + -> 5V   GND -> GND
Open gear_logger.ino in the Arduino IDE, choose Arduino Uno and the port, Upload. No library is needed.
Close the Serial Monitor before using the page. Fix each encoder shaft firmly to its gear axle
(tight tube or hot glue) so it does not slip.

How to use: Connect. Type the tooth counts and choose the mesh type (two gears touching = opposite
directions). Calibrate the counts per turn: press Calibrate, turn the INPUT crank exactly 5 turns
using your tooth mark, press again (KY-040 gives about 80 counts per turn; an optical 600 P/R encoder
gives 2400). Press Record and turn the crank slowly and steadily, pause, reverse, and repeat at least
5 times; press Stop. The page finds stable intervals (steady turning) and computes the signed speed
ratio for each; intervals with almost no movement are listed separately. At every reversal it
measures how far the input turns before the output starts to move again: that is the backlash.
Save several runs; label them (e.g. "aligned", "shafts 1 mm further apart") to compare.

Resolution: the backlash can only be measured to about one encoder step (360 / counts per turn).
With KY-040 encoders that is 4.5 degrees - use an optical encoder or a large output gear for
better readings.

No hardware yet? Press Sample run 1 or 2 (12-tooth input, 36-tooth output, 2400 counts per turn).

Scientific note: this bench measures kinematics and backlash. Changing shaft alignment can alter the
backlash reading.

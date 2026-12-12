# Ara REV A enclosure with an upward-facing speaker

This version has a solid, flat base and a speaker grille in the shallow bowl lid. The speaker bolts to the underside of the lid and faces upwards. A separate 2 mm printed frame separates its front face from the grille. There are no feet and no holes in the base.

The rim is **106 mm wide**, the base is 88 mm wide and the assembled pot is **98 mm tall**. The PCB remains upright and uses no screws. It sits lower in this body, beneath the speaker. A removable PCB retainer has two tall end arms that meet the lid beside the speaker.

Created on 12 December 2026. Nominal CAD clearance checks pass. No physical print, speaker flange measurement, screw-stack check, acoustic test or retention test has been completed.

## Files to print

`ara-rev-a-upward-print-plate.stl` contains the four main parts: body, grille lid, PCB retainer and speaker spacer frame. Its dimensions are **207 × 152 × 80 mm**. Keep the scale at **100%, in millimetres**. Individual STLs are also supplied. Print the combined file or the individual parts, not both.

Use the complete matched set for this version. Its body, PCB retainer and lid differ from the previously ordered enclosure. The USB opening is lower because the PCB has moved down. The earlier designs remain in their own folders.

`ara-rev-a-upward-pcb-slot-test.stl` is an optional small test of the lower PCB guides. It uses the same nominal gap and width as the previous upright version's slot sample. It is not part of the final assembly.

For this indoor prototype, start with PLA, 0.20 mm layers, four perimeters and 15–20% infill. Parts are oriented for printing. The printer should inspect the 14 mm USB-opening bridge, 18 mm rim-window bridges, retainer's underside channel and blind peg holes. The lid and spacer print flat on the bed. The spacer is separate so that the lid has no downward-projecting mounting pads. Support settings and slicer preview remain unverified.

## Speaker screws

The intended speaker hardware is **four M2.5 × 10 mm pan-head bolts, four matching nuts and four small washers**. The bolt heads should be no more than 5.5 mm across. They enter from the bowl side of the lid, through four shallow recesses beside the grille. The washers and nuts fit on the rear of the speaker's mounting flange. Screw heads remain visible; the recesses reduce how far they project above the bowl floor.

The screw stack, from top to bottom, is:

1. Bolt head in its 1.5 mm deep lid recess.
2. The remaining 2.5 mm of the lid's 4 mm floor.
3. The 2 mm printed spacer frame.
4. The speaker's front mounting flange.
5. A small washer and nut on the rear of that flange.

The actual flange thickness, speaker hole diameter, bolt-head dimensions and nut thickness remain unmeasured. For a 2 mm flange, 0.5 mm washer and 2 mm nut, that stack takes 9 mm below the head. A 10 mm bolt would project about 1 mm past the nut. Check the actual hardware against the speaker before tightening. The bolt heads must bear on the recess floor, not catch on its sides. Keep washers on the mounting flange, clear of the speaker diaphragm and housing.

The nominal speaker is the [CQRobot CQRLB4O3W-A](https://cqrobot.com/product/CQRLB4O3W-A), 70 × 31 × 16 mm with a 63 × 24 mm mounting-hole pattern. The lid and spacer have 4 × 3 mm slots, which also allow a 63.6 mm long-axis pitch. These are nominal allowances. Verify the actual speaker.

Two M3 × 8 mm thread-forming screws for plastic secure the lid. The PCB and retainer require no screws. Fasteners shown in the preview are illustrative and are not included in the STL.

## Assembly

1. With the lid off the pot, insert the four speaker bolts from its bowl side.
2. Turn the lid over and place the thin spacer frame over the bolts. Align its large opening with the grille.
3. Place the speaker face towards the grille, against the frame. Fit the small washers and nuts on the rear mounting flange. Tighten only enough to secure it. Check that the diaphragm remains clear of the grille and spacer. Assemble this on the bench before placing it in the body.
4. Lower the PCB into the body's short guides with its components facing the USB opening's side. Its USB socket must align with the opening. The PCB should rest in the guides without force.
5. Connect the speaker and test startup, USB insertion and sound. Leave enough cable slack to lift the lid for servicing. Route surplus cable away from the guide mouths and secure it through the floor eye with a small cable tie.
6. Lower the PCB retainer over the two body pegs. Its underside groove captures the board's top edge. Its end arms rise past the speaker position and meet the lid underside. It should sit on both shelves without force.
7. Lower the lid and speaker assembly into the body. Keep wires clear of the retainer arms and rim. Fit the two lid screws without using them to force the lid down. Check for movement when the unplugged enclosure is gently tilted.
8. Attach the bird through a rim window and check balance. Four 18 × 4 mm clip windows retain a 4 mm strip above them. Check the actual bird clip. Keep the bowl empty and dry, with the grille uncovered.

## Checks and rebuilding

`build.py` checks the board, speaker, 12 mm component-height allowance, 3 mm rear solder allowance, speaker plug space and USB socket and cable route. It checks PCB insertion with the lid and retainer removed, and checks lid-and-speaker insertion with the PCB and retainer installed. Both insertion checks use 0.5 mm increments.

The script reads all 177 plated and SMD pads from the native PCB and tests conservative pad bounds plus a 0.5 mm solder margin against the printed supports and speaker envelope. It also checks the solid base, speaker bolt paths and grille alignment with the spacer opening. These checks do not model detailed component bodies, actual flange geometry, cable bends or manufacturing tolerances.

Every exported component is a connected, watertight solid with consistent winding. The combined STL contains four separate solids. `checks.json` records dimensions, volumes, the native PCB hash and the checks. Physical fit, sound and retention remain explicitly unverified.

Install `requirements.txt` in a Python virtual environment, then run:

```sh
python build.py
python preview.py
```

`preview.png` shows the CAD geometry with illustrative component blocks and hardware. The speaker flange and rear housing in the preview explain assembly; they are not a detailed model of the actual part. Geometry checks use the full nominal speaker box.

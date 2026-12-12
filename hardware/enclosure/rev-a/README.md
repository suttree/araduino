# Ara REV A pot enclosure

Prototype enclosure for the manufactured 65 × 45 × 1.6 mm Ara REV A board and one CQRobot CQRLB4O3W-A speaker. Created on 12 December 2026. Mesh and nominal component-clearance checks pass. No physical print or component fit has been tested. The bird clip and speaker have not been measured by the owner for this enclosure.

## File to upload

Upload `ara-rev-a-print-plate.stl` to [Printhaus](https://printhaus.store/). It contains one body, one bowl lid and four separate feet. Its dimensions are **246 × 238 × 44 mm**, within the service's stated 256 mm limit on each axis. Keep the scale at **100%, in millimetres**. The parts are already flat on the print bed. The separate feet must be attached after printing.

Use the individual body, bowl lid and four-feet STLs if the service asks for separate files. Do not order both the combined file and the individual files. `ara-rev-a-screw-fit-sample.stl` is an optional small test of the screw pilots and lid clearance holes. It is not part of the enclosure assembly.

The assembled enclosure is 140 mm across the rim and 66 mm tall with feet. The body is 132 mm across its top and 120 mm across its bottom. It has 2.4 mm walls and a 3 mm floor. The bowl lid attaches with two screws through its floor. Four 18 × 4 mm rim windows leave 4 mm of material above them for the bird's clip.

For an indoor prototype, choose PLA in a terracotta or similar colour. Start with 0.20 mm layers, four perimeters and 15–20% infill. Ask the printer to review the 24 mm bridge over the USB opening and the 18 mm rim-window bridges. Local support may be needed for their printer settings. No slicer preview or Printhaus upload has been checked here.

## Component dimensions and access

The PCB mounting centres come directly from `hardware/manufacturing/rev-a/gerbers/ara-NPTH.drl`. They are 3.5 mm from each board edge, on a **58 × 38 mm** pattern. Four 6 mm tall standoffs have 2.5 mm pilot holes and 6 mm outside diameters. The board sits component side up, with USB-C facing the side opening.

[CQRobot's CQRLB4O3W-A specifications](https://cqrobot.com/product/CQRLB4O3W-A) give **70 × 31 × 16 mm** overall and **63 × 24 mm** mounting-hole centres. Four raised pads support the speaker's front mounting flange. Through-slots are 4 × 3 mm, with their long axes parallel to the speaker's length. They also allow a 63.6 mm long-axis pitch. The nominal speaker box has more than 3 mm of radial clearance to the shell at its furthest lower corners.

The speaker faces down through nine grille slots. The feet provide a 4 mm sound gap below the floor. A 2 mm gap separates the speaker face from the grille floor. The model reserves 12 mm of component height above the PCB and a clear 12 × 8 mm USB plug route. An oversized USB plug or right-angle cable needs a separate fit check. The speaker plug remains accessible with the bowl lid removed.

Before ordering, compare the actual speaker's size and holes with these dimensions. Check that the bird clip passes through an 18 × 4 mm window and can grip the 4 mm upper rim strip. These are nominal allowances, not measured fits.

## Assembly hardware

| Quantity | Item | Use |
| --- | --- | --- |
| 4 | M3 × 6 mm thread-forming screws for plastic, head diameter at most 6 mm | PCB standoffs |
| 2 | M3 × 8 mm thread-forming screws for plastic | Bowl lid |
| 4 | M2.5 × 10 mm pan-head bolts, nuts and small washers | Speaker flange |
| 1 | Small cable tie | Loose speaker cable |
| As needed | Adhesive suitable for PLA, or thin double-sided mounting tape | Four feet |

Screws are additional hardware and are not included in the STL. The speaker's flange thickness and hole diameter remain unmeasured. Verify the M2.5 hardware and bolt length against the actual part. The slotted enclosure holes allow M2.5 bolts to pass; they do not establish the speaker's hole diameter. The printed screw pilot sample checks thread formation before loading the PCB standoffs. Do not force a screw if the pilot is too tight.

1. Attach the four feet to the underside at radius 51 mm and angles 45°, 135°, 225° and 315°. Their centres lie about 36 mm along each axis from the centre. Leave the speaker grille and bolt holes clear. Let the adhesive cure before loading the enclosure. Four self-adhesive rubber feet at least 4 mm high can replace the printed feet.
2. Place the speaker face down on its four pads. Insert its bolts from underneath, then fit washers and nuts on the rear of its mounting flange. Keep washers on the flange. Tighten only enough to retain it.
3. Lower the board onto its standoffs, with USB-C facing the rectangular opening. Secure it with the four short screws. Leave the board's recovery header accessible from above until programming is complete.
4. Connect the speaker and secure surplus wire with the cable tie. Leave slack at the plug and keep wire clear of the board's screw heads and the lid ribs.
5. Test USB insertion, startup and sound before closing the pot. Check that neither speaker nor PCB moves when the cable is handled.
6. Align the two bowl-floor holes with the body pilots and fit the two longer screws. Attach the bird through a rim window and check balance. Keep the bowl empty and dry.

## Checks and rebuilding

`checks.json` records dimensions, solid counts, volume, the factory drill file hash and the nominal-clearance checks. Every exported solid is watertight and has consistent winding. The combined STL contains six separate solids. Mesh validity does not establish print quality, acoustic performance, clip strength or physical fit.

Install `requirements.txt` in a Python virtual environment, then run:

```sh
python build.py
python preview.py
```

`build.py` exports the STLs and runs the checks. `preview.py` renders the CAD geometry with illustrative component blocks. Those blocks are reserved spaces, not detailed models of the assembled PCB or speaker. The scripts use millimetres. Edit geometry and its recorded parameters together when revising the design.

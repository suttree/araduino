# Ara REV A enclosure with an upright PCB

This version puts the PCB upright above a flat, downward-facing speaker. The PCB slides into two short lower guides. A separate retainer fits over its top edge and drops onto two locating pegs. The closed bowl lid holds the retainer down. The PCB needs no screws.

The rim is **106 mm wide**, compared with 140 mm for the first version. Overall height with feet is **102 mm**, compared with 66 mm. The base is 88 mm wide. The body is 98 mm across its top and 80 mm tall. The lid adds an 18 mm shallow bowl. Four rim windows retain the earlier clip arrangement.

Created on 12 December 2026. This is a prototype. Nominal CAD clearance checks pass, but physical fit, retention, balance with the bird, sound and print quality remain untested.

## Files

Upload `ara-rev-a-upright-print-plate.stl` for the whole enclosure. It contains seven separate solids: body, lid, PCB retainer and four feet. Its dimensions are **207 × 153 × 80 mm**. Keep the scale at **100%, in millimetres**. Individual part STLs are also supplied. Order the combined file or the individual parts, not both.

Print `ara-rev-a-upright-pcb-slot-test.stl` first to check the actual board in a small sample. It has the same 2.2 mm channel gap, 65.6 mm distance between outer channel walls, 0.8 mm edge overlap and 6 mm engagement as the body guides. It uses about 2.8 cm³ of plastic. The PCB should enter without force and without contact with components or solder. Stop if the corners bind or if a component touches the sample.

The top retainer has the same 2.2 mm gap across the board's 1.6 mm thickness. Its locator holes are 3.6 mm for 3 mm pegs. Both fits need a physical check. The design uses clearance fits. It does not depend on bending the PCB or flexing printed clips.

For this indoor prototype, start with PLA, 0.20 mm layers, four perimeters and 15–20% infill. All parts are oriented for printing. The printer should inspect the 14 mm bridge over the USB opening, the 18 mm rim windows and the 2.2 mm underside channel in the retainer. The lower guide braces have slopes suitable for a nominal 45-degree overhang. Local support depends on the printer's settings. A slicer preview and Printhaus upload have not been checked here.

## Why the guides are short

The REV A board is 65 × 45 × 1.6 mm. Its 65 mm edge runs horizontally; its 45 mm edge runs vertically. USB-C faces sideways through the pot wall. The speaker connector points down towards the speaker.

Full-length guides would occupy the USB socket's insertion path. The lower guides engage only the bottom 6 mm of the board's side edges. The top retainer captures its top edge after insertion. Removing the lid and retainer lets the board lift out. No guides run across the USB socket.

The board bottom is 29 mm above the body floor's underside. The nominal speaker occupies heights 5–21 mm, which leaves 8 mm below the board for the speaker plug and wiring. The component side faces the USB opening's side of the enclosure. The retainer shelves stand behind the PCB, clear of the USB cable path. The nominal USB plug allowance is 8 mm across the board thickness and 12 mm tall. Oversized or right-angle USB plugs need their own fit check.

The nominal speaker is the same [CQRobot CQRLB4O3W-A](https://cqrobot.com/product/CQRLB4O3W-A), 70 × 31 × 16 mm with a 63 × 24 mm mounting pattern. Four elongated through-holes also allow a 63.6 mm long-axis pitch. The actual speaker dimensions, flange thickness and hole diameter remain unmeasured. The four bird-clip windows are 18 × 4 mm, with a 4 mm upper rim strip. Check the actual clip against them.

## Assembly hardware

| Quantity | Item | Use |
| --- | --- | --- |
| 2 | M3 × 8 mm thread-forming screws for plastic | Bowl lid |
| 4 | M2.5 × 10 mm pan-head bolts, nuts and small washers | Speaker flange |
| 1 | Small cable tie | Speaker cable |
| As needed | Adhesive suitable for PLA or thin mounting tape | Four feet |

The PCB uses no screws or adhesive. The speaker and lid still use screws. Verify the M2.5 bolt diameter and length against the actual speaker. Test the lid screw's fit before assembly; the 2.5 mm pilot geometry matches the first enclosure's screw-fit sample.

1. Attach the feet to the underside at radius 38 mm and angles 45°, 135°, 225° and 315°. Their centres lie about 27 mm along each axis from the centre. Leave the speaker grille and bolt holes clear. Let the adhesive cure. Self-adhesive rubber feet at least 4 mm high can replace the printed feet.
2. Install the speaker face down on its four pads. Fit bolts from underneath and washers and nuts on the rear flange. Keep hardware on the flange, clear of the speaker diaphragm.
3. Lower the PCB vertically into the two short guides, with components facing the USB opening's side. Its USB socket must align with the opening. The board should rest on the guide floors without force.
4. Connect the speaker. Route loose wire away from the guide mouths and USB socket. Secure surplus cable through the floor eye with the cable tie. Leave slack at the speaker plug.
5. Test startup, USB insertion and sound with the top open.
6. Lower the PCB retainer onto the two locating pegs. Its underside channel goes over the board's top edge. The retainer should sit on both shelves. Do not use the lid screws to force it into place.
7. Fit the bowl lid with its two screws. Check that the PCB remains captured when the unplugged enclosure is gently tilted. Check the cable and speaker for movement. Check stability with the bird attached. Keep the bowl empty and dry.

## Checks and rebuilding

`build.py` checks the board, speaker, 12 mm component-height allowance, 3 mm rear solder allowance, speaker plug space and USB socket and cable route. It checks vertical board insertion in 0.5 mm increments, with the retainer removed. It reads all 177 plated and SMD pads from the native PCB and tests conservative pad bounds plus a 0.5 mm solder margin against the guides and retainer. Those checks do not model detailed component bodies or manufacturing tolerances.

The exported meshes are watertight and have consistent winding. Each component is one connected solid. The combined STL contains seven solids. `checks.json` records dimensions, volumes, the native PCB hash and the checks. Physical fit and retention strength remain explicitly unverified.

Install `requirements.txt` in a Python virtual environment, then run:

```sh
python build.py
python preview.py
```

`preview.png` shows the CAD geometry with illustrative component blocks. The PCB and speaker drawings reserve space; they are not detailed assembly models. The first, wider design remains in `../rev-a/`.

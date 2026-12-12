"""Build the Ara REV A pot. Dimensions are millimetres. See README.md."""
import hashlib
import json
import os
from pathlib import Path

os.environ.setdefault('MPLCONFIGDIR', '/tmp/ara-enclosure-mpl')
import manifold3d as md
import numpy as np
import trimesh

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
N = 192
P = {
    'body_height': 44.0, 'body_bottom_diameter': 120.0,
    'body_top_diameter': 132.0, 'wall': 2.4,
    'floor_bottom': 0.0, 'floor_top': 3.0,
    'board_size': [65.0, 45.0, 1.6], 'board_origin': [-32.5, -4.5, 9.0],
    'board_holes': [[3.5, 3.5], [61.5, 3.5], [3.5, 41.5], [61.5, 41.5]],
    'board_pilot_diameter': 2.5, 'board_standoff_diameter': 6.0,
    'speaker_size': [70.0, 31.0, 16.0], 'speaker_centre': [0.0, -27.0],
    'speaker_face_z': 5.0, 'speaker_hole_pitch': [63.0, 24.0],
    'speaker_hole_diameter': 3.0, 'speaker_long_slot_extra': 1.0,
    'usb_opening_width': 24.0, 'usb_opening_height': 14.0,
    'usb_opening_centre_y': 20.5, 'usb_opening_bottom': 4.5,
    'closure_centres': [[-51.0, 0.0], [51.0, 0.0]],
    'lid_height': 18.0, 'lid_floor': 3.0, 'lid_bottom_diameter': 136.0,
    'lid_top_diameter': 140.0, 'rim_slot_width': 18.0,
    'rim_slot_height': 4.0, 'rim_slot_bottom': 10.0,
}


def box(size, at):
    return md.Manifold.cube(size).translate(at)


def cylinder(h, r, at=(0, 0, 0), rt=None):
    return md.Manifold.cylinder(h, r, r if rt is None else rt, N).translate(at)


def capsule(length, width, height, at):
    """An X-directed slot, with length including its round ends."""
    dx = (length - width) / 2
    a = cylinder(height, width / 2, (-dx, 0, 0))
    b = cylinder(height, width / 2, (dx, 0, 0))
    return (a + b).hull().translate(at)


def board_holes():
    ox, oy, _ = P['board_origin']
    return [(ox + x, oy + y) for x, y in P['board_holes']]


def speaker_holes():
    cx, cy = P['speaker_centre']
    px, py = P['speaker_hole_pitch']
    return [(cx + sx * px / 2, cy + sy * py / 2)
            for sx in (-1, 1) for sy in (-1, 1)]


def build():
    h, rb, rt, w = 44, 60, 66, P['wall']
    # The body prints flat. Separate adhesive feet avoid an unsupported floor.
    body = cylinder(h, rb, rt=rt)
    slope = (rt - rb) / h
    body -= cylinder(h, rb + slope * 3 - w, (0, 0, 3), rt - w + slope * 3)

    for x, y in board_holes():
        body += cylinder(6.3, 3.0, (x, y, 2.7))
        body -= cylinder(6.0, 1.25, (x, y, 3.5))

    # Four small pads support only the speaker's mounting flange.
    # Slots accept both 63.0 mm and 63.6 mm published long-axis pitches.
    for x, y in speaker_holes():
        body += capsule(7.5, 6.5, 2.3, (x, y, 2.7))
        body -= capsule(4.0, 3.0, 8, (x, y, -1))
    # Keep bars narrow and clear of all four mounting pads.
    for x in range(-24, 25, 6):
        body -= capsule(22, 3.2, 5, (0, 0, -1)).rotate((0, 0, 90)).translate((x, -27, 0))

    # Radial ribs join both closure pilots to the shell and floor.
    for side in (-1, 1):
        rib = box((19, 9, 41.3), (47, -4.5, 2.7))
        if side < 0:
            rib = rib.rotate((0, 0, 180))
        body += rib ^ cylinder(44, rb - 0.2, (0, 0, 0), rt - 0.2)
        body -= cylinder(9.5, 1.25, (side * 51, 0, 35))
    body -= box((52, 24, 14), (-82, 8.5, 4.5))

    # Cable-tie eye on the floor, away from the board, speaker and USB path.
    tie = box((12, 6, 5), (15, -9.5, 2.7))
    tie -= box((5, 8, 2.5), (18.5, -10.5, 4))
    body += tie

    # The lid is an open bowl printed flat on its underside.
    lid = cylinder(18, 68, rt=70)
    lid -= cylinder(20, 68 + 2 * 3 / 18 - w, (0, 0, 3), 70 - w + 2 * 5 / 18)
    for x, y in P['closure_centres']:
        lid -= cylinder(5, 1.7, (x, y, -1))
    for angle in (0, 90, 180, 270):
        lid -= box((18, 20, 4), (-9, 60, 10)).rotate((0, 0, angle))

    # Two screw pilots and their clearance plate reproduce the final print.
    sample = box((34, 18, 3), (0, 0, 0))
    for x in (8, 26):
        sample += cylinder(6.3, 3, (x, 9, 2.7))
        sample -= cylinder(6, 1.25, (x, 9, 3.5))
    plate = box((34, 18, 3), (0, 24, 0))
    for x in (8, 26):
        plate -= cylinder(5, 1.7, (x, 33, -1))
    feet = md.Manifold()
    for x in (0, 14, 28, 42):
        feet += cylinder(4, 5, (x, 0, 0))
    print_plate = (body + lid.translate((110, 102, 0))
                   + feet.translate((-40, 115, 0))).translate((66, 66, 0))
    return {'ara-rev-a-body': body, 'ara-rev-a-bowl-lid': lid,
            'ara-rev-a-four-feet': feet,
            'ara-rev-a-print-plate': print_plate,
            'ara-rev-a-screw-fit-sample': sample + plate}


def mesh(solid):
    raw = solid.to_mesh()
    return trimesh.Trimesh(vertices=np.array(raw.vert_properties)[:, :3],
                           faces=np.array(raw.tri_verts), process=True)


def check(parts):
    # Verify the hole centres against the actual non-plated factory drill file.
    drill = ROOT / 'hardware/manufacturing/rev-a/gerbers/ara-NPTH.drl'
    text = drill.read_text().split('T2\n')[-1]
    import re
    actual = sorted((float(x), float(y)) for x, y in re.findall(r'X([\d.]+)Y([\d.]+)', text))
    assert actual == sorted(tuple(p) for p in P['board_holes']), actual
    body, lid = parts['ara-rev-a-body'], parts['ara-rev-a-bowl-lid']
    board = box(P['board_size'], P['board_origin'])
    # A conservative component block extends 12 mm above the board's upper face.
    components = box((65, 45, 12), (-32.5, -4.5, 10.6))
    speaker = box((70, 31, 16), (-35, -42.5, 5.01))
    seated_lid = lid.translate((0, 0, 44))
    for name, envelope in [('PCB', board), ('components', components), ('speaker', speaker)]:
        assert (envelope ^ body).volume() < 0.001, name
        assert (envelope ^ seated_lid).volume() < 0.001, name + ' lid'
    assert (speaker ^ components).volume() < 0.001
    # Clear route for a 12 x 8 mm USB plug body along the connector's mating axis.
    usb = box((47.5, 12, 8), (-80, 14.5, 8.2))
    assert (usb ^ body).volume() < 0.001
    assert (body ^ seated_lid).volume() < 0.001
    for x, y in speaker_holes():
        assert (body ^ capsule(3.9, 2.9, 6, (x, y, -0.5))).volume() < 0.001
    for x, y in P['closure_centres']:
        assert (body ^ cylinder(8, 1.2, (x, y, 36))).volume() < 0.001
        assert (lid ^ cylinder(3, 1.65, (x, y, 0))).volume() < 0.001
    # The holes must remain open and every standoff must have a supporting ring.
    for x, y in board_holes():
        assert (body ^ cylinder(5, 1.2, (x, y, 4))).volume() < 0.001
        ring = cylinder(1, 2.9, (x, y, 8)) - cylinder(1, 1.3, (x, y, 8))
        assert (ring - body).volume() < 0.001
    report = {'units': 'mm', 'parameters': P,
              'factory_drill_sha256': hashlib.sha256(drill.read_bytes()).hexdigest(),
              'checks': {'board_holes_match_factory_drill': True,
                         'component_envelopes_clear': True, 'usb_plug_path_clear': True,
                         'speaker_slots_and_lid_screw_paths_clear': True,
                         'physical_fit_verified': False, 'slicer_verified': False,
                         'speaker_holes_physically_measured': False}, 'parts': {}}
    for name, solid in parts.items():
        m = mesh(solid)
        expected = 2 if name.endswith('sample') else 4 if name.endswith('feet') else 6 if name.endswith('plate') else 1
        assert m.is_watertight and m.is_winding_consistent and m.volume > 0, name
        assert len(solid.decompose()) == expected, (name, len(solid.decompose()))
        assert max(m.extents) <= 256, name
        m.export(HERE / (name + '.stl'))
        report['parts'][name] = {'bounds_mm': m.bounds.round(3).tolist(),
                                 'dimensions_mm': m.extents.round(3).tolist(),
                                 'solid_volume_cm3': round(m.volume / 1000, 2),
                                 'watertight': True, 'solid_count': expected}
    (HERE / 'checks.json').write_text(json.dumps(report, indent=2) + '\n')
    return report


if __name__ == '__main__':
    parts = build()
    print(json.dumps(check(parts), indent=2))

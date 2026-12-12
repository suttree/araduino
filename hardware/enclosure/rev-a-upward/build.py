"""Build the Ara REV A enclosure with an upward-facing speaker. All dimensions are millimetres."""
import hashlib
import json
import math
import os
import re
from pathlib import Path

os.environ.setdefault('MPLCONFIGDIR', '/tmp/ara-enclosure-mpl')
import manifold3d as md
import numpy as np
import trimesh

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
N = 192
P = {
    'body_bottom_diameter': 88.0, 'body_top_diameter': 98.0,
    'body_height': 80.0, 'wall': 2.4, 'floor': 3.0,
    'rim_diameter': 106.0, 'bowl_height': 18.0, 'feet_height': 0.0,
    'board_width': 65.0, 'board_height': 45.0, 'board_thickness': 1.6,
    'board_bottom_z': 7.0, 'board_back_y': 8.0,
    'guide_gap': 2.2, 'edge_overlap': 0.8, 'lower_guide_height': 6.0,
    'speaker_size': [70.0, 31.0, 16.0], 'speaker_face_z': 78.0,
    'speaker_hole_pitch': [63.0, 24.0],
    'closure_centres': [[0.0, -39.0], [0.0, 39.0]],
    'retainer_bottom_z': 51.0, 'retainer_top_z': 80.0,
    'retainer_peg_centres': [[-37.5, 16.5], [37.5, 16.5]],
    'retainer_peg_diameter': 3.0, 'retainer_hole_diameter': 3.6,
    'usb_axis_y': 4.8, 'usb_axis_z': 32.0,
    'usb_opening_width': 14.0, 'usb_opening_height': 18.0,
    'speaker_spacer_thickness': 2.0, 'lid_floor': 4.0,
    'speaker_bolt_length': 10.0, 'speaker_head_recess_depth': 1.5,
}


def box(size, at):
    return md.Manifold.cube(size).translate(at)


def cylinder(h, r, at=(0, 0, 0), rt=None):
    return md.Manifold.cylinder(h, r, r if rt is None else rt, N).translate(at)


def capsule(length, width, height, at):
    dx = (length - width) / 2
    return (cylinder(height, width / 2, (-dx, 0, 0))
            + cylinder(height, width / 2, (dx, 0, 0))).hull().translate(at)


def speaker_holes():
    return [(x, y) for x in (-31.5, 31.5) for y in (-12, 12)]


def pcb_box(x, y, w, h, normal_start, normal_depth):
    """Map a PCB rectangle into the upright enclosure.

    PCB coordinates use the factory's lower-left origin. Normal distance is
    positive towards components. The bare board occupies normal 0 to 1.6.
    """
    return box((w, normal_depth, h),
               (x - 32.5, P['board_back_y'] - normal_start - normal_depth,
                P['board_bottom_z'] + y))


def pcb():
    return pcb_box(0, 0, 65, 45, 0, 1.6)


def make_lower_guide(side):
    guide = box((4.3, 5.6, 10.3), (31.7, 4.4, 2.7))
    guide -= box((1.2, 2.2, 7), (31.6, 6.1, 7))
    return guide.mirror((1, 0, 0)) if side < 0 else guide


def make_retainer():
    # The low beam captures the board. Tall end arms meet the lid beside the speaker.
    bar = box((80, 5.6, 7), (-40, 4.4, 51))
    for side in (-1, 1):
        tab = box((5, 9.2, 7), (35, 9.8, 51))
        arm = box((4.2, 5, 22.3), (35.8, 14, 57.7))
        if side < 0:
            tab = tab.mirror((1, 0, 0))
            arm = arm.mirror((1, 0, 0))
        bar += tab + arm
    bar -= box((66, 2.2, 2.01), (-33, 6.1, 50.99))
    for x, y in P['retainer_peg_centres']:
        bar -= cylinder(6, 1.8, (x, y, 50))
    return bar


def make_spacer():
    # A separate flat frame keeps the lid itself flat on the print bed.
    spacer = box((70, 31, 2), (-35, -15.5, 0))
    spacer -= box((56, 23, 4), (-28, -11.5, -1))
    for x, y in speaker_holes():
        spacer -= capsule(4, 3, 4, (x, y, -1))
    return spacer


def speaker_envelope():
    return box((70, 31, 16), (-35, -15.5, 62))


def build():
    h, rb, rt, w = 80, 44, 49, P['wall']
    outer = cylinder(h, rb, rt=rt)
    body = outer - cylinder(h, rb + (rt-rb)*3/h - w,
                            (0, 0, 3), rt - w + (rt-rb)*3/h)
    body += make_lower_guide(-1) + make_lower_guide(1)
    for side in (-1, 1):
        shelf = box((14, 8, 48.3), (35.8, 14, 2.7))
        if side < 0:
            shelf = shelf.mirror((1, 0, 0))
        body += shelf ^ outer
    for x, y in P['retainer_peg_centres']:
        body += cylinder(3.3, 1.5, (x, y, 50.7))
    for side in (-1, 1):
        rib = box((9, 14, 77.3), (-4.5, 35, 2.7))
        if side < 0:
            rib = rib.mirror((0, 1, 0))
        body += rib ^ outer
        body -= cylinder(10, 1.25, (0, side*39, 70.5))
    # The base remains solid. The only wall opening is USB-C access.
    body -= box((49, 14, 18), (-80, -2.2, 23))
    tie = box((10, 6, 5), (12, 23, 2.7))
    tie -= box((4, 8, 2.5), (15, 22, 4))
    body += tie

    lid = cylinder(18, 51, rt=53)
    lid -= cylinder(20, 51 + 2*4/18 - w, (0, 0, 4), 53 - w + 2*6/18)
    for x, y in P['closure_centres']:
        lid -= cylinder(6, 1.7, (x, y, -1))
    for angle in (0, 90, 180, 270):
        lid -= box((18, 16, 4), (-9, 44, 10)).rotate((0, 0, angle))
    for x in range(-24, 25, 6):
        lid -= capsule(22, 3.2, 6, (0, 0, -1)).rotate((0, 0, 90)).translate((x, 0, 0))
    for x, y in speaker_holes():
        lid -= capsule(4, 3, 6, (x, y, -1))
        lid -= capsule(7, 6, 3, (x, y, 2.5))

    bar = make_retainer().translate((0, 0, -51))
    spacer = make_spacer()
    coupon = box((82, 10, 3), (-41, 2.2, 0))
    for side in (-1, 1):
        end = box((4.3, 5.6, 8.3), (31.7, 4.4, 2.7))
        end -= box((1.2, 2.2, 7), (31.6, 6.1, 5))
        coupon += end.mirror((1, 0, 0)) if side < 0 else end
    print_plate = (body + lid.translate((105, 0, 0))
                   + bar.translate((0, 80, 0)) + spacer.translate((105, 83, 0)))
    print_plate = print_plate.translate((49, 53, 0))
    return {'ara-rev-a-upward-body': body, 'ara-rev-a-upward-grille-lid': lid,
            'ara-rev-a-upward-pcb-retainer': bar,
            'ara-rev-a-upward-speaker-spacer': spacer,
            'ara-rev-a-upward-print-plate': print_plate,
            'ara-rev-a-upward-pcb-slot-test': coupon}


def mesh(solid):
    raw = solid.to_mesh()
    return trimesh.Trimesh(vertices=np.array(raw.vert_properties)[:, :3],
                           faces=np.array(raw.tri_verts), process=True)


def pad_geometry():
    """Conservative pad extents from the finished native board, including rotation."""
    source = ROOT / 'hardware/schematic/ara.kicad_pcb'
    tokens = re.findall(r'"(?:\\.|[^"\\])*"|[()]|[^\s()]+', source.read_text())
    stack = []
    for token in tokens:
        if token == '(':
            node = []
            if stack:
                stack[-1].append(node)
            stack.append(node)
        elif token == ')':
            root = stack.pop()
        else:
            stack[-1].append(token.strip('"'))
    def child(node, key):
        return next((a for a in node if isinstance(a, list) and a and a[0] == key), None)
    pads = []
    for fp in root:
        if not isinstance(fp, list) or not fp or fp[0] != 'footprint':
            continue
        at = child(fp, 'at')
        fx, fy = map(float, at[1:3])
        angle = math.radians(float(at[3]) if len(at) > 3 else 0)
        ref = next(a[2] for a in fp if isinstance(a, list) and a[:2] == ['property', 'Reference'])
        for pad in fp:
            if not isinstance(pad, list) or not pad or pad[0] != 'pad' or pad[2] == 'np_thru_hole':
                continue
            pos, size = child(pad, 'at'), child(pad, 'size')
            x, y = map(float, pos[1:3])
            gx = fx + x*math.cos(angle) + y*math.sin(angle) - 50
            gy = 95 - (fy - x*math.sin(angle) + y*math.cos(angle))
            # A square enclosing the pad's diagonal remains conservative at any angle.
            radius = math.hypot(*map(float, size[1:3])) / 2
            pads.append((ref, gx, gy, radius, pad[2]))
    return source, pads


def check(parts):
    body = parts['ara-rev-a-upward-body']
    lid = parts['ara-rev-a-upward-grille-lid'].translate((0, 0, 80))
    retainer = make_retainer()
    spacer = make_spacer().translate((0, 0, 78))
    board = pcb()
    speaker = speaker_envelope()
    components = pcb_box(1.3, 2.0, 62.4, 41.0, 1.6, 12)
    solder = pcb_box(1.3, 2, 62.4, 41, -3, 3)
    connector = pcb_box(57.5, 0, 6.5, 20, 1.6, 10)
    usb_socket = pcb_box(-2.5, 20, 9, 10, 1.6, 4)
    usb = box((47.5, 8, 12), (-80, 0.8, 26))
    for name, envelope in [('board', board), ('speaker', speaker),
                            ('components', components), ('rear solder', solder),
                            ('USB socket', usb_socket),
                            ('speaker plug access', connector), ('USB plug route', usb)]:
        for partname, solid in [('body', body), ('lid', lid), ('retainer', retainer), ('spacer', spacer)]:
            assert (envelope ^ solid).volume() < 0.001, (name, partname)
    for first, second in [(body, retainer), (body, lid), (retainer, lid),
                           (body, spacer), (retainer, spacer), (speaker, board)]:
        assert (first ^ second).volume() < 0.001
    # PCB insertion is performed with the lid/speaker assembly and retainer removed.
    for dz in np.arange(0, 82, 0.5):
        for envelope in (board, components, solder, connector, usb_socket):
            assert (body ^ envelope.translate((0, 0, float(dz)))).volume() < 0.001, ('PCB insertion', dz)
    # The lid-mounted speaker and frame can lower in past the retainer arms.
    for dz in np.arange(0, 32, 0.5):
        for envelope in (speaker, spacer, lid):
            for stationary in (body, board, components, retainer):
                assert (stationary ^ envelope.translate((0, 0, float(dz)))).volume() < 0.001, ('lid insertion', dz)
    coupon = parts['ara-rev-a-upward-pcb-slot-test']
    for dz in (0, 5, 15, 45):
        assert (coupon ^ board.translate((0, 0, -2 + dz))).volume() < 0.001
    source, pads = pad_geometry()
    for ref, x, y, r, kind in pads:
        physical_pad = pcb_box(x-r-0.5, y-r-0.5, 2*r+1, 2*r+1, -3, 6.6)
        for partname, solid in [('body', body), ('retainer', retainer), ('speaker', speaker)]:
            assert (physical_pad ^ solid).volume() < 0.001, ('pad', ref, partname)
    for x, y in speaker_holes():
        shank = capsule(3.9, 2.9, 5, (x, y, 79.5))
        assert (lid ^ shank).volume() < 0.001
        assert (spacer ^ capsule(3.9, 2.9, 2, (x, y, 78))).volume() < 0.001
        # M2.5 shanks below the flange cannot contact the PCB or retainer.
        bolt = cylinder(10, 1.25, (x, y, 72.5))
        for stationary in (body, board, components, retainer):
            assert (bolt ^ stationary).volume() < 0.001
    # Full base contact, with no grille holes, bolt holes or feet underneath.
    floor = cylinder(2.9, 43.8, (0, 0, 0.05))
    assert (floor - body).volume() < 0.001
    # Keep every sound opening within the spacer's central aperture.
    for x in range(-24, 25, 6):
        path = capsule(22, 3.2, 6, (0, 0, 78)).rotate((0, 0, 90)).translate((x, 0, 0))
        assert (path ^ spacer).volume() < 0.001
        assert (path ^ lid).volume() < 0.001
    report = {'units': 'mm', 'parameters': P,
              'pcb_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
              'checks': {'nominal_component_clearance': True, 'usb_route_clear': True,
                         'PCB_and_lid_insertion_checked_every_0_5_mm': True,
                         'native_pad_clearance_including_solder_margin': True,
                         'checked_pad_count': len(pads), 'slot_coupon_clear': True,
                         'solid_flat_base': True, 'lid_grille_and_spacer_aligned': True,
                         'speaker_bolt_paths_clear_of_PCB_and_retainer': True,
                         'physical_fit_verified': False, 'retention_strength_verified': False,
                         'speaker_flange_and_bolt_stack_measured': False,
                         'slicer_verified': False}, 'parts': {}}
    for name, solid in parts.items():
        m = mesh(solid)
        count = 4 if name.endswith('plate') else 1
        assert m.is_watertight and m.is_winding_consistent and m.volume > 0, name
        assert len(solid.decompose()) == count, (name, len(solid.decompose()))
        assert min(m.bounds[:, 2]) >= -0.001
        assert max(m.extents) <= 256
        m.export(HERE / (name + '.stl'))
        report['parts'][name] = {'dimensions_mm': m.extents.round(3).tolist(),
                                 'solid_volume_cm3': round(m.volume / 1000, 2),
                                 'watertight': True, 'solid_count': count}
    (HERE / 'checks.json').write_text(json.dumps(report, indent=2) + '\n')
    return report


if __name__ == '__main__':
    print(json.dumps(check(build()), indent=2))

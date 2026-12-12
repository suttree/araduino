"""Render the upright PCB enclosure from its CAD geometry."""
import os
os.environ.setdefault('MPLCONFIGDIR', '/tmp/ara-enclosure-mpl')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
from build import HERE, P, build, mesh, box, cylinder, pcb, pcb_box, make_retainer

def draw(ax, solid, color, alpha=1):
    m = mesh(solid)
    from matplotlib.colors import to_rgb
    ax._ara_triangles.append(m.triangles)
    ax._ara_colors.append(np.tile(to_rgb(color), (len(m.faces), 1)))


def raster(ax, elev, azim):
    # Orthographic depth buffer. Large planar STL triangles need pixel depth tests.
    e, a = np.radians([elev, azim])
    forward = np.array([np.cos(e)*np.cos(a), np.cos(e)*np.sin(a), np.sin(e)])
    right = np.array([-np.sin(a), np.cos(a), 0])
    up = np.cross(forward, right)
    tri = np.concatenate(ax._ara_triangles)
    color = np.concatenate(ax._ara_colors)
    projected = tri @ np.array([right, up, forward]).T
    lo = projected[:, :, :2].min(axis=(0, 1))
    hi = projected[:, :, :2].max(axis=(0, 1))
    scale = min(830/(hi[0]-lo[0]), 600/(hi[1]-lo[1]))
    projected[:, :, 0] = (projected[:, :, 0] - (lo[0]+hi[0])/2)*scale + 450
    projected[:, :, 1] = 330 - (projected[:, :, 1] - (lo[1]+hi[1])/2)*scale
    pic = np.full((660, 900, 3), [250, 247, 242], dtype=np.uint8)
    depth = np.full((660, 900), -np.inf)
    norms = np.cross(tri[:, 1]-tri[:, 0], tri[:, 2]-tri[:, 0])
    norms /= np.maximum(np.linalg.norm(norms, axis=1)[:, None], 1e-12)
    light = np.array([-0.4, -0.5, 0.8])
    light /= np.linalg.norm(light)
    shade = 0.65 + 0.30*np.maximum(0, norms @ light)
    for t, rgb, n in zip(projected, color*shade[:, None]*255, norms):
        if n @ forward < -0.0001:
            continue
        x0, y0 = np.maximum(0, np.floor(t[:, :2].min(axis=0)).astype(int))
        x1, y1 = np.minimum([899, 659], np.ceil(t[:, :2].max(axis=0)).astype(int))
        if x1 < x0 or y1 < y0:
            continue
        den = (t[1,1]-t[2,1])*(t[0,0]-t[2,0]) + (t[2,0]-t[1,0])*(t[0,1]-t[2,1])
        if abs(den) < 1e-10:
            continue
        yy, xx = np.mgrid[y0:y1+1, x0:x1+1]
        b0 = ((t[1,1]-t[2,1])*(xx-t[2,0])+(t[2,0]-t[1,0])*(yy-t[2,1]))/den
        b1 = ((t[2,1]-t[0,1])*(xx-t[2,0])+(t[0,0]-t[2,0])*(yy-t[2,1]))/den
        b2 = 1-b0-b1
        z = b0*t[0,2]+b1*t[1,2]+b2*t[2,2]
        region = depth[y0:y1+1, x0:x1+1]
        mask = (b0 >= -1e-6)&(b1 >= -1e-6)&(b2 >= -1e-6)&(z > region)
        region[mask] = z[mask]
        pic[y0:y1+1, x0:x1+1][mask] = rgb.astype(np.uint8)
    ax.imshow(pic)


parts = build()
body = parts['ara-rev-a-upright-body']
lid = parts['ara-rev-a-upright-bowl-lid']
board = pcb()
for x in (3.5, 61.5):
    for y in (3.5, 41.5):
        hole = cylinder(5, 1.6).rotate((90, 0, 0)).translate((x-32.5, 10, 29+y))
        board -= hole
fig = plt.figure(figsize=(14, 11), facecolor='#faf7f2')
views = [
    ('Narrow pot: 106 mm rim', 20, 220),
    ('Cutaway: upright PCB above the speaker', 22, 250),
    ('Lift-out retainer, held down by the lid', 28, 245),
    ('Underside: downward speaker grille', -45, 230),
]
for i, (title, elev, azim) in enumerate(views):
    ax = fig.add_subplot(2, 2, i+1)
    ax.set_facecolor('#faf7f2')
    ax._ara_triangles = []
    ax._ara_colors = []
    if i == 1:
        cut = box((160, 80, 120), (-80, -80, 4))
        draw(ax, body - cut, '#bf7650')
    else:
        draw(ax, body, '#bf7650')
    if i in (0, 2):
        draw(ax, lid.translate((0, 0, 80 if i == 0 else 110)), '#cc835d')
    if i in (1, 2):
        draw(ax, board, '#3a7d61')
        draw(ax, pcb_box(26, 20, 9, 9, 1.6, 2), '#33383c')
        draw(ax, pcb_box(-2.5, 20.5, 9, 9, 1.6, 3.2), '#bfc3c5')
        draw(ax, pcb_box(58, 9.5, 6, 10, 1.6, 6), '#deded0')
        draw(ax, box((70, 31, 16), (-35, -15.5, 5.01)), '#303438')
        draw(ax, make_retainer().translate((0, 0, 0 if i == 1 else 19)), '#ded4be')
    for angle in (45, 135, 225, 315):
        a = np.radians(angle)
        draw(ax, cylinder(4, 5, (38*np.cos(a), 38*np.sin(a), -4)), '#a66443')
    raster(ax, elev, azim)
    ax.set_axis_off()
    ax.set_title(title, fontsize=14, pad=2, color='#302b26')
fig.suptitle('Ara REV A | upright PCB | 106 mm wide, 102 mm tall', fontsize=20, y=0.98)
fig.text(0.5, 0.02, 'CAD preview. PCB screws removed. Speaker and lid still use screws. Physical fit remains untested.',
         ha='center', color='#5c544c', fontsize=10)
plt.subplots_adjust(left=0, right=1, top=0.94, bottom=0.05, wspace=0, hspace=0.03)
fig.savefig(HERE / 'preview.png', dpi=150)

"""Tiny UML renderer (class and sequence diagrams) that writes SVG.

The report's diagrams are described in diagrams.py with this module, so a
change to the code base is a one-line edit there and a rebuild, not a redraw.
Colours follow the ECU paper palette.
"""

from html import escape

from PIL import ImageFont

INK = "#222222"
RED = "#D2232A"
RED_DARK = "#A51A20"
RED_TINT = "#FBECEC"
GREY_DARK = "#5E5E5E"
GREY_LIGHT = "#F4F4F4"
GREY_RULE = "#B3B3B3"

FONT_FILES = {
    (False, False): "C:/Windows/Fonts/arial.ttf",
    (True, False): "C:/Windows/Fonts/arialbd.ttf",
    (False, True): "C:/Windows/Fonts/ariali.ttf",
    (True, True): "C:/Windows/Fonts/arialbi.ttf",
}
_fonts = {}


def text_width(text, size, bold=False, italic=False):
    key = (size, bold, italic)
    if key not in _fonts:
        _fonts[key] = ImageFont.truetype(FONT_FILES[(bold, italic)], size)
    return _fonts[key].getlength(text)


def svg_text(x, y, text, size=13, bold=False, italic=False, color=INK, anchor="start", underline=False, halo=False):
    style = ['stroke="#ffffff" stroke-width="4" stroke-linejoin="round" paint-order="stroke"'] if halo else []
    if bold:
        style.append('font-weight="bold"')
    if italic:
        style.append('font-style="italic"')
    if underline:
        style.append('text-decoration="underline"')
    return (f'<text x="{x:.1f}" y="{y:.1f}" font-family="Arial" font-size="{size}" fill="{color}" '
            f'text-anchor="{anchor}" {" ".join(style)}>{escape(text)}</text>')


def svg_document(width, height, body):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}">'
            f'<rect width="100%" height="100%" fill="#ffffff"/>{"".join(body)}</svg>')


# ---------------------------------------------------------------- class diagrams

LINE = 17
PAD = 9


class Box:
    """A UML classifier. Members starting with '_' are static (underlined);
    members starting with '~' are abstract (italic)."""

    def __init__(self, name, x, y, attrs=None, ops=None, stereo=None, abstract=False,
                 role=None, highlight=False, min_width=0):
        self.name, self.x, self.y = name, x, y
        self.attrs, self.ops = attrs, ops
        self.stereo, self.abstract, self.role = stereo, abstract, role
        self.highlight = highlight
        widths = [text_width(name, 14, bold=True, italic=abstract)]
        if stereo:
            widths.append(text_width(f"«{stereo}»", 12))
        if role:
            widths.append(text_width(role, 11.5, bold=True))
        for member in (attrs or []) + (ops or []):
            widths.append(text_width(member.lstrip("_~"), 12.5))
        self.w = max(max(widths) + 2 * PAD, min_width)
        self.head_h = PAD + (LINE if stereo else 0) + (LINE if role else 0) + LINE + 4
        self.attrs_h = (len(attrs) * LINE + PAD) if attrs is not None else 0
        self.ops_h = (len(ops) * LINE + PAD) if ops is not None else 0
        self.h = self.head_h + self.attrs_h + self.ops_h

    def anchor(self, side, frac=0.5):
        if side == "t":
            return (self.x + self.w * frac, self.y)
        if side == "b":
            return (self.x + self.w * frac, self.y + self.h)
        if side == "l":
            return (self.x, self.y + self.h * frac)
        return (self.x + self.w, self.y + self.h * frac)

    def svg(self):
        out = [f'<rect x="{self.x}" y="{self.y}" width="{self.w:.1f}" height="{self.h:.1f}" '
               f'fill="#ffffff" stroke="{INK}" stroke-width="1.3"/>',
               f'<rect x="{self.x}" y="{self.y}" width="{self.w:.1f}" height="{self.head_h:.1f}" '
               f'fill="{RED_TINT if self.highlight else GREY_LIGHT}" stroke="{INK}" stroke-width="1.3"/>']
        cx = self.x + self.w / 2
        y = self.y + PAD + 11
        if self.role:
            out.append(svg_text(cx, y, self.role, 11.5, bold=True, color=RED_DARK, anchor="middle"))
            y += LINE
        if self.stereo:
            out.append(svg_text(cx, y, f"«{self.stereo}»", 12, color=GREY_DARK, anchor="middle"))
            y += LINE
        out.append(svg_text(cx, y, self.name, 14, bold=True, italic=self.abstract, anchor="middle"))
        y = self.y + self.head_h
        for members, height in ((self.attrs, self.attrs_h), (self.ops, self.ops_h)):
            if members is None:
                continue
            for i, member in enumerate(members):
                out.append(svg_text(self.x + PAD, y + 4 + 12 + i * LINE, member.lstrip("_~"), 12.5,
                                    italic=member.startswith("~"), underline=member.startswith("_")))
            if members is self.attrs and self.ops is not None:
                out.append(f'<line x1="{self.x}" y1="{y + height:.1f}" x2="{self.x + self.w:.1f}" '
                           f'y2="{y + height:.1f}" stroke="{INK}" stroke-width="1.3"/>')
            y += height
        return "".join(out)


def _auto_path(p1, s1, p2, s2):
    vertical = ("t", "b")
    if s1 in vertical and s2 in vertical:
        ym = (p1[1] + p2[1]) / 2
        return [p1, (p1[0], ym), (p2[0], ym), p2]
    if s1 not in vertical and s2 not in vertical:
        xm = (p1[0] + p2[0]) / 2
        return [p1, (xm, p1[1]), (xm, p2[1]), p2]
    if s1 in vertical:
        return [p1, (p1[0], p2[1]), p2]
    return [p1, (p2[0], p1[1]), p2]


def _straighten(p1, s1, p2, s2, dst):
    """Moves the target point so facing sides join with one straight line
    whenever the source point lies within the target box's span."""
    vertical = ("t", "b")
    if s1 in vertical and s2 in vertical and dst.x + 12 <= p1[0] <= dst.x + dst.w - 12:
        return (p1[0], p2[1])
    if s1 not in vertical and s2 not in vertical and dst.y + 12 <= p1[1] <= dst.y + dst.h - 12:
        return (p2[0], p1[1])
    return p2


def _unit(a, b):
    dx, dy = b[0] - a[0], b[1] - a[1]
    length = (dx * dx + dy * dy) ** 0.5 or 1
    return dx / length, dy / length


def _filled_arrow(tip, before):
    ux, uy = _unit(before, tip)
    px, py = -uy, ux
    base = (tip[0] - ux * 11, tip[1] - uy * 11)
    left = (base[0] + px * 5, base[1] + py * 5)
    right = (base[0] - px * 5, base[1] - py * 5)
    return (f'<polygon points="{tip[0]:.1f},{tip[1]:.1f} {left[0]:.1f},{left[1]:.1f} '
            f'{right[0]:.1f},{right[1]:.1f}" fill="{INK}"/>')


def _head(tip, before, kind):
    """Draws an arrowhead or diamond at tip, pointing away from `before`."""
    if kind == "filled_arrow":
        return _filled_arrow(tip, before)
    ux, uy = _unit(before, tip)
    px, py = -uy, ux
    if kind in ("triangle", "open"):
        length, half = 14, 7
        base = (tip[0] - ux * length, tip[1] - uy * length)
        left = (base[0] + px * half, base[1] + py * half)
        right = (base[0] - px * half, base[1] - py * half)
        if kind == "triangle":
            return (f'<polygon points="{tip[0]:.1f},{tip[1]:.1f} {left[0]:.1f},{left[1]:.1f} '
                    f'{right[0]:.1f},{right[1]:.1f}" fill="#ffffff" stroke="{INK}" stroke-width="1.3"/>')
        return (f'<polyline points="{left[0]:.1f},{left[1]:.1f} {tip[0]:.1f},{tip[1]:.1f} '
                f'{right[0]:.1f},{right[1]:.1f}" fill="none" stroke="{INK}" stroke-width="1.3"/>')
    length, half = 18, 6
    mid = (tip[0] - ux * length / 2, tip[1] - uy * length / 2)
    back = (tip[0] - ux * length, tip[1] - uy * length)
    points = [tip, (mid[0] + px * half, mid[1] + py * half), back, (mid[0] - px * half, mid[1] - py * half)]
    fill = INK if kind == "filled_diamond" else "#ffffff"
    return (f'<polygon points="{" ".join(f"{x:.1f},{y:.1f}" for x, y in points)}" '
            f'fill="{fill}" stroke="{INK}" stroke-width="1.3"/>')


# kind -> (dashed, head at target, head at source)
EDGE_KINDS = {
    "inherit": (False, "triangle", None),
    "realize": (True, "triangle", None),
    "assoc": (False, "open", None),
    "depend": (True, "open", None),
    "compose": (False, "open", "filled_diamond"),
    "aggregate": (False, "open", "hollow_diamond"),
}


class Edge:
    def __init__(self, src, s_side, dst, d_side, kind, s_frac=0.5, d_frac=0.5, via=None, labels=()):
        self.src, self.s_side, self.s_frac = src, s_side, s_frac
        self.dst, self.d_side, self.d_frac = dst, d_side, d_frac
        self.kind, self.via, self.labels = kind, via, labels

    def svg(self):
        p1 = self.src.anchor(self.s_side, self.s_frac)
        p2 = self.dst.anchor(self.d_side, self.d_frac)
        if not self.via:
            p2 = _straighten(p1, self.s_side, p2, self.d_side, self.dst)
        points = [p1, *self.via, p2] if self.via else _auto_path(p1, self.s_side, p2, self.d_side)
        dashed, target_head, source_head = EDGE_KINDS[self.kind]
        dash = ' stroke-dasharray="7 5"' if dashed else ""
        out = [f'<polyline points="{" ".join(f"{x:.1f},{y:.1f}" for x, y in points)}" fill="none" '
               f'stroke="{INK}" stroke-width="1.3"{dash}/>']
        if target_head:
            out.append(_head(points[-1], points[-2], target_head))
        if source_head:
            out.append(_head(points[0], points[1], source_head))
        for text, x, y in self.labels:
            out.append(svg_text(x, y, text, 12, color=GREY_DARK))
        return "".join(out)


def tree_edges(children, parent, kind, d_frac=0.5, bus_gap=34):
    """Joins several children to one point on the parent's bottom through a
    shared horizontal bus just above the children, as UML tools draw it."""
    target_x = parent.x + parent.w * d_frac
    bus_y = min(child.y for child in children) - bus_gap
    return [Edge(child, "t", parent, "b", kind, d_frac=d_frac,
                 via=[(child.x + child.w / 2, bus_y), (target_x, bus_y)])
            for child in children]


def class_diagram(boxes, edges, notes=(), margin=24):
    xs = [b.x + b.w for b in boxes] + [x + text_width(t, 12) for t, x, _ in notes]
    ys = [b.y + b.h for b in boxes] + [y + 6 for _, _, y in notes]
    for edge in edges:
        for x, y in edge.via or []:
            xs.append(x)
            ys.append(y)
        for text, x, y in edge.labels:
            xs.append(x + text_width(text, 12))
    width, height = max(xs) + margin, max(ys) + margin
    body = [e.svg() for e in edges] + [b.svg() for b in boxes]
    for text, x, y in notes:
        body.append(svg_text(x, y, text, 12, italic=True, color=GREY_DARK))
    return svg_document(int(width), int(height), body)


# ---------------------------------------------------------------- sequence diagrams

class Sequence:
    """Builds a sequence diagram message by message, top to bottom."""

    ROW = 34
    BAR = 10

    def __init__(self, participants, gap=60, top=20):
        self.names = participants
        self.x = {}
        self.head_w = {}
        x = 24
        for name in participants:
            w = text_width(name, 13, bold=True) + 24
            self.head_w[name] = w
            self.x[name] = x + w / 2
            x += w + gap
        self.width = x - gap + 24
        self.top = top
        self.y = top + 40 + 26
        self.body = []
        self.active = {name: [] for name in participants}
        self.bars = []
        self.frames = []
        self.right = self.width

    def _bar_x(self, name, depth=None):
        depth = len(self.active[name]) if depth is None else depth
        return self.x[name] - self.BAR / 2 + max(depth - 1, 0) * 5

    def activate(self, name):
        self.active[name].append(self.y)

    def deactivate(self, name):
        start = self.active[name].pop()
        self.bars.append((self._bar_x(name, len(self.active[name]) + 1), start, self.y))

    def _arrow(self, x1, x2, y, text, dashed=False):
        dash = ' stroke-dasharray="6 4"' if dashed else ""
        self.body.append(f'<line x1="{x1:.1f}" y1="{y}" x2="{x2:.1f}" y2="{y}" stroke="{INK}" '
                         f'stroke-width="1.3"{dash}/>')
        self.body.append(_head((x2, y), (x1, y), "open" if dashed else "filled_arrow"))
        self.body.append(svg_text((x1 + x2) / 2, y - 6, text, 12.5, anchor="middle", halo=True))

    def call(self, a, b, text):
        self.y += self.ROW
        x1 = self._bar_x(a) + self.BAR if self.x[b] > self.x[a] else self._bar_x(a)
        x2 = self._bar_x(b, len(self.active[b]) + 1) + (0 if self.x[b] > self.x[a] else self.BAR)
        self._arrow(x1, x2, self.y, text)
        self.activate(b)

    def reply(self, b, a, text=""):
        self.y += self.ROW
        x1 = self._bar_x(b) + self.BAR if self.x[a] > self.x[b] else self._bar_x(b)
        self.deactivate(b)
        x2 = self._bar_x(a) + (self.BAR if self.x[a] < self.x[b] else 0)
        self._arrow(x1, x2, self.y, text, dashed=True)

    def end(self, b):
        self.y += 10
        self.deactivate(b)

    def self_call(self, a, text):
        self.y += self.ROW
        x = self._bar_x(a) + self.BAR
        y1, y2 = self.y - 8, self.y + 12
        self.body.append(f'<polyline points="{x:.1f},{y1} {x + 34:.1f},{y1} {x + 34:.1f},{y2} {x + 5:.1f},{y2}" '
                         f'fill="none" stroke="{INK}" stroke-width="1.3"/>')
        self.body.append(_head((x + 5, y2), (x + 34, y2), "filled_arrow"))
        self.body.append(svg_text(x + 40, self.y + 6, text, 12.5, halo=True))
        self.right = max(self.right, x + 40 + text_width(text, 12.5) + 16)
        self.bars.append((self._bar_x(a) + 5, y2 - 6, y2 + 12))
        self.y += 14

    def frame_start(self, kind, guard, left, right):
        self.y += 18
        self.frames.append([kind, guard, left, right, self.y, []])
        self.y += 6

    def frame_else(self, guard):
        self.y += 18
        self.frames[-1][5].append((self.y, guard))

    def frame_end(self):
        kind, guard, left, right, y1, elses = self.frames.pop()
        self.y += 16
        x1 = self.x[left] - self.head_w[left] / 2 - 4
        x2 = max(self.x[right] + self.head_w[right] / 2 + 4, self.right - 8)
        out = [f'<rect x="{x1:.1f}" y="{y1}" width="{x2 - x1:.1f}" height="{self.y - y1}" fill="none" '
               f'stroke="{GREY_DARK}" stroke-width="1.2"/>']
        tab_w = text_width(kind, 12, bold=True) + 16
        out.append(f'<polygon points="{x1:.1f},{y1} {x1 + tab_w:.1f},{y1} {x1 + tab_w:.1f},{y1 + 12} '
                   f'{x1 + tab_w - 8:.1f},{y1 + 20} {x1:.1f},{y1 + 20}" fill="{RED_TINT}" '
                   f'stroke="{GREY_DARK}" stroke-width="1.2"/>')
        out.append(svg_text(x1 + 6, y1 + 15, kind, 12, bold=True, color=RED_DARK))
        out.append(svg_text(x1 + tab_w + 8, y1 + 15, guard, 12, color=GREY_DARK))
        for ye, g in elses:
            out.append(f'<line x1="{x1:.1f}" y1="{ye}" x2="{x2:.1f}" y2="{ye}" stroke="{GREY_DARK}" '
                       f'stroke-width="1.2" stroke-dasharray="6 4"/>')
            out.append(svg_text(x1 + 8, ye + 15, g, 12, color=GREY_DARK))
        self.body = out + self.body
        self.y += 4

    def svg(self):
        bottom = self.y + 30
        out = []
        for name in self.names:
            cx, w = self.x[name], self.head_w[name]
            out.append(f'<line x1="{cx:.1f}" y1="{self.top + 40}" x2="{cx:.1f}" y2="{bottom}" '
                       f'stroke="{GREY_DARK}" stroke-width="1.1" stroke-dasharray="5 4"/>')
            out.append(f'<rect x="{cx - w / 2:.1f}" y="{self.top}" width="{w:.1f}" height="40" '
                       f'fill="{GREY_LIGHT}" stroke="{INK}" stroke-width="1.3"/>')
            out.append(svg_text(cx, self.top + 25, name, 13, bold=True, anchor="middle"))
        for x, y1, y2 in self.bars:
            out.append(f'<rect x="{x:.1f}" y="{y1}" width="{self.BAR}" height="{y2 - y1}" fill="#ffffff" '
                       f'stroke="{INK}" stroke-width="1.2"/>')
        return svg_document(int(max(self.width, self.right)), int(bottom + 12), out + self.body)

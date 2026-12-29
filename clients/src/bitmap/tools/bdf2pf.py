#!/usr/bin/env python3
"""Convert an X11 BDF bitmap font to a propfont .pf font (printable ASCII).

    python3 bdf2pf.py IN.bdf OUT.pf [SPACE]

Every character gets the same space around it, one blank column on its right, whatever the
BDF says: scaled-down side bearings are uneven. SPACE is the width of a space (default 4).
The .pf format is described in propfont's docs/font-format.md. Rows that are blank in
every character are trimmed from the top and bottom.
"""
import sys

FIRST, LAST = 32, 126


def read_bdf(path):
    """-> {code: (advance, {(x, y)})}, with y = 0 just below the baseline, up negative"""
    glyphs = {}
    code = advance = box = None
    with open(path, encoding="latin-1") as f:
        lines = iter(f.read().splitlines())
    for text in lines:
        key, _, rest = text.partition(" ")
        if key == "ENCODING":
            code = int(rest.split()[0])
        elif key == "DWIDTH":
            advance = int(rest.split()[0])
        elif key == "BBX":
            box = [int(n) for n in rest.split()]
        elif key == "BITMAP" and FIRST <= code <= LAST:
            w, h, left, bottom = box
            ink = set()
            for row in range(h):
                digits = next(lines).strip()
                bits, size = int(digits, 16), len(digits) * 4
                ink |= {(left + x, row - (h + bottom)) for x in range(w)
                        if bits >> (size - 1 - x) & 1}
            glyphs[code] = (advance, ink)
    return glyphs


def even(glyphs, space):
    out = {}
    for code, (_, ink) in glyphs.items():
        left = min((x for x, _ in ink), default=0)
        ink = {(x - left, y) for x, y in ink}
        out[code] = (max(x for x, _ in ink) + 2 if ink else space, ink)
    return out


def make_pf(glyphs):
    ys = [y for _, ink in glyphs.values() for _, y in ink]
    top, height = min(ys), max(ys) - min(ys) + 1
    if height > 16:
        sys.exit(f"too tall: {height} rows, the most is 16")
    count = LAST - FIRST + 1
    # A glyph wider than 8 pixels goes on in extra columns after the last glyph
    columns, extra = [(0, set())] * count, []
    for code, (advance, ink) in glyphs.items():
        ink, width = {(x, y - top) for x, y in ink}, advance
        pieces = [{(x - n, y) for x, y in ink if n <= x < n + 8} for n in range(0, width, 8)]
        slot = code - FIRST
        for n, piece in enumerate(pieces):
            last = n == len(pieces) - 1
            column = (width - 8 * n if last else 136 + len(extra), piece)
            if n == 0:
                columns[slot] = column
            else:
                extra[-1] = column
            if not last:
                extra.append(None)
    columns = columns + extra
    if len(extra) > 113 or len(columns) > 255:
        sys.exit("too many wide glyphs")
    out = bytearray([height | (128 if extra else 0), FIRST, count, -top])
    if extra:
        out.append(len(extra))
    out += bytes(width for width, _ in columns)
    for y in range(height):
        out += bytes(sum(128 >> x for x in range(8) if (x, y) in ink) for _, ink in columns)
    return bytes(out)


if __name__ == "__main__":
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    space = int(sys.argv[3]) if len(sys.argv) == 4 else 4
    data = make_pf(even(read_bdf(sys.argv[1]), space))
    with open(sys.argv[2], "wb") as f:
        f.write(data)
    print(f"{sys.argv[2]}: {data[0] & 127} rows, {len(data)} bytes")

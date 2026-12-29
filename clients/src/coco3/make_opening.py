#!/usr/bin/env python3
"""Make opening_data.asm for the CoCo 3, from the logo's font: the logo's colors, and where each
picture of the opening shows which part of it.

    python3 make_opening.py ../bitmap/fonts/logo.pf > opening_data.asm
"""
import math
import sys

LOGO_X = 16             # where the menu has it; the logo is LOGO_WIDTH x LOGO_ROWS from here
LOGO_Y = 25
LOGO_WIDTH = 108
LOGO_ROWS = 30
FLOWER = 38, 72         # the columns with the diamonds and their lines, but for
LETTER_N = 67, 22       # the N, right of this and above this
BIAS = 32               # for what is left of the logo or above it, so numbers are not negative
GROWING = 20            # pictures from the logo's size in the menu to the screen's
DIVING = 13             # and from there into a diamond


def read_logo(path):
    """-> {(x, y)}. The font has two characters, the upper half and the lower. The first column
    of each says which one follows, and so on."""
    data = open(path, "rb").read()
    height, first, count = data[0] & 127, data[1], data[2]
    columns = count + data[4]
    widths = data[5:5 + columns]
    rows = data[5 + columns:]
    ink = set()
    for half in (0, 1):
        slot, x = ord("!") + half - first, 0
        while True:
            for y in range(height):
                byte = rows[y * columns + slot]
                ink |= {(x + n, y + half * 16) for n in range(8) if byte >> (7 - n) & 1}
            if widths[slot] < 136:
                break
            slot, x = count + widths[slot] - 136, x + 8
    return ink


def in_flower(x, y):
    return FLOWER[0] <= x < FLOWER[1] and not (x >= LETTER_N[0] and y < LETTER_N[1])


def colors(ink):
    """-> rows of 0 (paper), 1 (diamonds), 2 (their lines) or 3 (letters)"""
    thick = set()
    for x, y in ink:                    # lines are thin: they have no squares of 2x2
        square = {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}
        if square <= ink:
            thick |= square
    return [[0 if (x, y) not in ink else 3 if not in_flower(x, y)
             else 1 if (x, y) in thick else 2 for x in range(LOGO_WIDTH)]
            for y in range(LOGO_ROWS)]


def frame(scale, center, at, box):
    """Where the logo's point center is at the screen's point at, in a box of pixels"""
    left, top, right, bottom = box
    column = int(left) // 4
    quads = min(math.ceil((right / 4 - column) / 4), 20)
    column = min(column, 80 - 4 * quads)
    top, bottom = int(top), math.ceil(bottom)
    step = round(256 / scale)           # and from the rounded step, so the center stays put
    x = round((center[0] + BIAS) * 256 + (column * 4 + .5 - at[0]) * step)
    y = round((center[1] + BIAS) * 256 + (top + .5 - at[1]) * step)
    assert 0 <= x < x + (16 * quads - 1) * step < 65536, (scale, x)
    assert 0 <= y < y + (bottom - top - 1) * step < 65536, (scale, y)
    return top, bottom - top, column, quads, step, x, y


def view(f, picture):
    """What the client shows for a frame"""
    top, rows, column, quads, step, x, y = f
    out = {}
    for row in range(rows):
        sy = ((y + row * step) >> 8) - BIAS
        for n in range(16 * quads):
            sx = ((x + n * step) >> 8) - BIAS
            inside = 0 <= sx < LOGO_WIDTH and 0 <= sy < LOGO_ROWS
            out[column * 4 + n, top + row] = picture[sy][sx] if inside else 0
    return out


def make_frames(picture):
    middle = 53, 15
    start = LOGO_X + middle[0], LOGO_Y + middle[1]
    largest = 2.95
    frames = []
    before = 320, 192, 0, 0
    for n in range(1, GROWING + 1):
        t = n / GROWING
        t = t * t * (3 - 2 * t)
        scale = largest ** t
        at = [a + (b - a) * t for a, b in zip(start, (160, 96))]
        grown = t * t * t
        half = 54 * scale * (1 - grown) + 160 * grown, 16 * scale * (1 - grown) + 96 * grown
        box = [max(0, at[0] - half[0]), max(0, at[1] - half[1]),
               min(320, at[0] + half[0]), min(192, at[1] + half[1])]
        # It must hide the one before
        box = [min(a, b) for a, b in zip(box[:2], before[:2])] + \
              [max(a, b) for a, b in zip(box[2:], before[2:])]
        before = box
        frames.append(frame(scale, middle, at, box))
    # The diamond on the right, up to where there is nothing else
    full = 0, 0, 320, 192
    end, diamond = min(
        (next((end for end in range(20, 125) if set(view(
            frame(end, (x / 2, y / 2), (160, 96), full), picture).values()) == {1}),
              999), (x / 2, y / 2))
        for x in range(114, 124) for y in range(26, 32))
    for n in range(1, DIVING + 1):
        t = n / DIVING
        scale = largest * (end / largest) ** t
        # Go to the diamond first, as a small step there is a large one later
        share = (1 / scale - 1 / largest) / (1 / end - 1 / largest)
        center = [a + (b - a) * share for a, b in zip(middle, diamond)]
        frames.append(frame(scale, center, (160, 96), full))
    return frames


def main():
    ink = read_logo(sys.argv[1])
    ink = {(x, y - 1) for x, y in ink}
    picture = colors(ink)
    assert not any(row[LOGO_WIDTH - 1] for row in picture)
    frames = make_frames(picture)
    out = ["* Made by make_opening.py from the logo's font", "",
           "        EXPORT  _logo_colors", "        EXPORT  _frames", "", "        SECTION rodata",
           "* The part with the diamonds, from pixel 48 to 87, 4 in a byte. What is 3 on the",
           "* screen becomes 1, a diamond, or 2, a line, or stays 3, a letter.",
           "_logo_colors EQU *"]
    for y, row in enumerate(picture):
        cells = []
        for n in range(48, 88):
            x = n - LOGO_X
            cells.append(3 if not in_flower(x, y) else row[x] or 3)
        out.append("        FCB     " + ",".join(
            "$%02X" % sum(c << (6 - 2 * i) for i, c in enumerate(cells[n:n + 4]))
            for n in range(0, 40, 4)))
    out += ["", "* Top and lines, left and width in 4 and 16 pixels; then in 1/256 of the logo's",
            "* pixels, the step from one pixel to the next, and the first column and row,",
            "* both with 32 more", "", "_frames EQU     *"]
    for f in frames:
        out.append("        FCB     %d,%d,%d,%d" % f[:4])
        out.append("        FDB     %d,%d,%d" % f[4:])
    out += ["        ENDSECTION"]
    print("\n".join(out))
    return picture, frames


if __name__ == "__main__":
    main()

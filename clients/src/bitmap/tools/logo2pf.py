#!/usr/bin/env python3
"""Make fonts/logo.pf from the FujiNet logo's Atari characters.

    python3 logo2pf.py logo.fnt OUT.pf

The logo is 104 by 32 pixels: a font with two wide characters of 16 rows, ! for the upper half
and " for the lower.
"""
import sys

CELLS = """
. . . . . Z [ \\ . . . . .
@ A B C D T U V J K L M N
E F G H I W X Y O P Q R S
. . . . . . ] ^ _ . . . .
""".split()
COLUMNS, ROWS, FIRST = 13, 16, 33

chars = open(sys.argv[1], "rb").read()


def pixels(cell):
    return bytes(8) if cell == "." else chars[(ord(cell) - 64) * 8:][:8]


halves = [[b"".join(pixels(CELLS[(half * 2 + row) * COLUMNS + col]) for row in (0, 1))
           for col in range(COLUMNS)] for half in (0, 1)]
# Each character starts in its own column, and goes on in the extra ones after both
more = COLUMNS - 1
columns = [halves[0][0], halves[1][0]] + halves[0][1:] + halves[1][1:]
widths = [136, 136 + more]
for half in (0, 1):
    widths += [136 + half * more + n for n in range(1, more)] + [8]
data = bytes([ROWS | 128, FIRST, 2, ROWS, 2 * more] + widths)
data += bytes(column[row] for row in range(ROWS) for column in columns)
open(sys.argv[2], "wb").write(data)

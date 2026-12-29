# FujiNews in proportional type

The news reader for the Atari 8-bit, the Apple II and the CoCo. They share the code in this
folder, and have their own screen and keyboard in `../atari`, `../apple2`, `../coco2` and
`../coco3`. After the Atari client that
bocianu wrote in Mad Pascal, which is in this repository's history.

In `clients/`:

    make atari      # r2r/atari/news.com, and news.atr to boot from
    make apple2     # r2r/apple2/news.a2s, and news.po to boot from
    make coco       # r2r/coco/news.dsk, for every CoCo

The first build also downloads [propfont](https://github.com/nwah/propfont), at the version set in
`clients/Makefile`.

| | Atari | Apple II | CoCo 1 and 2 | CoCo 3 |
|---|---|---|---|---|
| Needs | 48K | 64K, ProDOS | 32K, HDB-DOS | 128K, HDB-DOS |
| Compiler | cc65 | cc65 | cmoc | cmoc |
| Screen | GRAPHICS 8, 320x192 | hi-res, 280x192 | PMODE 4, 256x192 | GIME, 320x192 in four colors |
| Highlights | colors, five themes | black on white, or white on black | inverted, four themes | colors, five themes |
| Fonts | five, and the ROM's | five | five, or three with 32K | five |

## How it works

- `platform.h` in each machine's folder has its sizes, keys for the help page, and so on.
  `screen.h` here lists what a new machine has to have.
- Articles are asked for with `t=cr` and `ps=<size>x1`, which gives a part of the text as big as
  the buffer, with its paragraphs. Lines and pages are made here (`reader.c`).
- The FujiNet keeps the theme and the font in app key B0C1/02/C0. The old Atari client's key has
  only the theme, and either can read the other's.
- The Info page shows the commit that the program was built from, with a `*` if there were
  changes since. So commit first, then build a release.

Atari:

- Display list interrupts color nine zones of the screen: two bars, and seven headlines or a
  page (`screen.c`, `irq.s`).
- `loader/nobasic.s` goes in front of the program and turns off BASIC, whose memory it needs.

Apple II:

- The program is above the hi-res page, from $4000 to ProDOS at $BF00. The news is below it,
  from $0800.
- On a color screen, hi-res text has colored edges. It is best in monochrome.

All CoCos:

- `newsload` on the disk starts the right program: `news3.bin` on a CoCo 3, and on a CoCo 1 or 2
  `news2.bin` with 64K, or `news32.bin` with 32K. The text client in `../coco` is there too:
  `LOADM"NEWS":EXEC`.
- What the CoCo 2 and 3 share is in `cmoc`. Interrupts stay off, and `cmoc/input.c` reads the
  keyboard. Quitting restarts BASIC.

CoCo 1 and 2:

- With 64K (`ram64`), the screen is at $E000 and the news at $8000, in the RAM behind the ROMs. The
  ROMs only come back while HDB-DOS talks to the FujiNet. It can't write to that RAM, so what it
  reads goes through a buffer below $8000.
- With 32K (`ram32`), the screen is at $0600, where the disk buffers were, then come the program and
  4K for the news. To fit, it has only Helvetica, and propfont's version without shift tables.
- On a color TV, text in PMODE 4 has colored edges.
- The Info page can only guess between a CoCo 1 and 2, from the version of Color BASIC
  (`system.c`): both came with 1.2, which it calls a CoCo 2.

CoCo 3:

- The screen has four colors and lines of 80 bytes. Don't use the GIME's modes with lines of 40
  bytes: they look right in an emulator, but the 1986 GIME can't show them. It goes back 256 bytes
  after one line in 32. See
  [gime-measurements](https://github.com/Frozenbeefpie/gime-measurements), section 8.
- Everything is drawn in a shadow of the screen, with two colors and lines of 40 bytes, in a bank
  of 8K at $E000. `show_changes` copies the lines that are new to the screen's own two banks,
  before the client waits for a key or the network (`screen.c`, `spread.asm`). What writes to the
  shadow has to tell `changed`.
- On the way to the screen, the bars, what is selected and the logo get the other two colors
  (`tinted` and `logo_shown`).
- The news is in a bank at $8000. All these banks take the place of BASIC.
- propfont draws in the CoCo 2's 256x192. `propfont-320.patch` makes its lines 40 bytes long and
  lets x go past 255, and puts its tables where the disk's buffers were. The makefile applies it
  to a copy.
- The opening (`opening.c`) begins with the menu, and any key ends it. `zoom.asm` draws the logo at
  any size, 6 to 10 times a second, and `tune.asm` plays three voices with the GIME's timer. For
  that it takes all of the 64K that BASIC leaves free, and runs at 1.79 MHz.
- `opening_data.asm` has where the logo is in each picture, and its colors. To change that, edit
  `make_opening.py` and run

      python3 make_opening.py ../bitmap/fonts/logo.pf > opening_data.asm
- The colors are made for an RGB monitor.

## Fonts

`fonts/*.pf` are Adobe Helvetica, Times and New Century Schoolbook from X.Org's `font-adobe-75dpi`; `fonts/COPYING` is their license.
They were made from the BDF files like this, the number being the width of a space:

    python3 tools/bdf2pf.py helvR10.bdf fonts/helvR10.pf 3    # articles
    python3 tools/bdf2pf.py helvB10.bdf fonts/helvB10.pf 4    # titles
    python3 tools/bdf2pf.py helvR08.bdf fonts/helvR08.pf 3    # headlines and bars
    python3 tools/bdf2pf.py timR10.bdf fonts/timR10.pf 3
    python3 tools/bdf2pf.py ncenR10.bdf fonts/ncenR10.pf 3

To add one to the Settings page, put it in `cc65/data.s`,
`cmoc/fonts.asm`, `screen.h` and the tables in `fonts.c`. On the
Atari each takes about 1.2K from the memory for articles, which then come in more parts. The font
from the ROM takes some only while it is in use. For the Apple II and the CoCo the makefile
converts them all to propfont's formats for those.

`fonts/logo.pf` is the FujiNet logo: `python3 tools/logo2pf.py tools/logo.fnt fonts/logo.pf`.

propfont is by Noah Burney, and `LICENSE.propfont` is its license.

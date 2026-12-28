# FujiNews for the Atari 8-bit

Reads the news in proportional type, on any Atari with 48K and a FujiNet. After the Mad Pascal
client by bocianu, which is in `madpascal/`.

    make            # fujinews.xex

It needs cc65, curl and unzip. The first build downloads [fujinet-lib](https://github.com/FujiNetWIFI/fujinet-lib)
and [propfont](https://github.com/nwah/propfont) to `_libs/`, at the versions set in the `Makefile`.

## How it works

- The screen is GRAPHICS 8 with its own display list. Display list interrupts color its nine
  zones: two bars, and seven headlines or a page (`screen.c`, `irq.s`).
- Articles are asked for with `t=cr` and `ps=<size>x1`, which gives a part of the text as big as
  the buffer, with its paragraphs. Lines and pages are made here (`reader.c`).
- `loader/nobasic.s` goes in front of the program and turns off BASIC, whose memory it needs.
- The FujiNet keeps the color theme and the font in app key B0C1/02/C0. The old client's key has
  only the theme, and either client can read the other's.
- The Info page shows the commit that the program was built from, with a `+` if the sources had
  changes since. So commit first, then build a release.

## Fonts

`fonts/*.pf` are Adobe Helvetica, Times and New Century Schoolbook from X.Org's `font-adobe-75dpi`; `fonts/COPYING` is their license.
They were made from the BDF files like this, the number being the width of a space:

    python3 tools/bdf2pf.py helvR10.bdf fonts/helvR10.pf 3    # articles
    python3 tools/bdf2pf.py helvB10.bdf fonts/helvB10.pf 4    # titles
    python3 tools/bdf2pf.py helvR08.bdf fonts/helvR08.pf 3    # headlines and bars
    python3 tools/bdf2pf.py timR10.bdf fonts/timR10.pf 3
    python3 tools/bdf2pf.py ncenR10.bdf fonts/ncenR10.pf 3

To add one to the Settings page, put it in `data.s`, `screen.h` and the tables in `fonts.c`. Each
takes about 1.2K from the memory for articles, which then come in more parts. The Atari font
takes some only while it is in use, as it is made from the ROM's characters.

propfont is by Noah Burney, and `LICENSE.propfont` is its license.

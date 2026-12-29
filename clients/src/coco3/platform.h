/* The CoCo 3: see ../bitmap/screen.h */
#ifndef PLATFORM_H
#define PLATFORM_H

#define WIDTH           320
#define PIXELS          8
#define INK             0xFF
#define PAPER           0

/* The whole screen has two colors, so what stands out is inverted: the bars, the box and the
   highlighted headline */
#define PAGE_MODE       PF_COPY
#define BOX_MODE        PF_INVERT
#define BAR_MODE        PF_INVERT
#define BAR_PAPER       INK

#define NEWLINE         "\n"
#define NEWLINE_CHAR    '\n'
#define PAGE_GAP        2

#define THEMES          5
#define THEME_LABEL     "Colors"
#define ROM_FONT        0

#define busy(on)

#define ENTER_KEY       "ENTER"
#define BACK_KEY        "BREAK"

#define HELP_X          156
#define HELP_ROWS \
    { "Arrow keys",             "move, and turn pages" }, \
    { "ENTER",                  "open" }, \
    { "SPACE",                  "next headline or page" }, \
    { "BREAK or Q",             "go back" }, \
    { "C",                      "change the colors" }, \
    { "S",                      "settings, from the menu" }, \
    { "I",                      "about FujiNews, from the menu" }, \
    { "H",                      "this page, from the menu" }

#define ORIGINAL_NOTE   "CoCo client by Thomas Cherryhomes, Rich Stephens"

#endif

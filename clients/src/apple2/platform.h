/* The Apple II: see ../bitmap/screen.h */
#ifndef PLATFORM_H
#define PLATFORM_H

#define WIDTH           280
#define PIXELS          7
#define LINE_BYTES      40

/* Hi-res has no colors to use, so what stands out is inverted: the bars, the box and the
   highlighted headline. paper is $7F when the page is black on white, or 0. */
#define ALL_PIXELS      0x7F
extern unsigned char paper;
#define PAPER           paper
#define INK             (paper ^ ALL_PIXELS)

#define PAGE_MODE       (paper ? PF_INVERT : PF_COPY)
#define BOX_MODE        (paper ? PF_COPY : PF_INVERT)
#define BAR_MODE        BOX_MODE
#define BAR_PAPER       INK

/* cc65's '\n' is a line feed here */
#define NEWLINE         "\x0D"
#define NEWLINE_CHAR    0x0D
#define PAGE_GAP        2

#define THEMES          2
#define THEME_LABEL     "Screen"
#define ROM_FONT        0

#define busy(on)
#define READ_NEWS       network_read

#define ENTER_KEY       "RETURN"
#define BACK_KEY        "ESC"

/* The menu's cells, in bytes, and the text next to its logo */
#define CELL_WIDTH      12
#define CELLS_LEFT      2
#define TITLE_X         134

#define HELP_X          146
#define HELP_ROWS \
    { "Arrows, or A and Z",     "move, and turn pages" }, \
    { "RETURN",                 "open" }, \
    { "SPACE",                  "next headline or page" }, \
    { "ESC",                    "go back" }, \
    { "C",                      "swap black and white" }, \
    { "S",                      "settings, from the menu" }, \
    { "I",                      "about, from the menu" }, \
    { "H or ?",                 "this page, from the menu" }

#define ORIGINAL_NOTE   "First Apple II client by Thomas Cherryhomes"

#endif

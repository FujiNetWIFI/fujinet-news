/* The CoCo 3: see ../bitmap/screen.h */
#ifndef PLATFORM_H
#define PLATFORM_H

#define WIDTH           320
#define PIXELS          8
#define LINE_BYTES      40
#define INK             0xFF
#define PAPER           0

/* What stands out is inverted, and has a color of its own: the bars, the box and the highlighted
   headline */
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

/* propfont draws in a shadow of the screen: see screen.c */
#define SHADOWED
#define busy(on)        show_changes()
#define READ_NEWS       network_read

#define ENTER_KEY       "ENTER"
#define BACK_KEY        "BREAK"

/* The logo grows and there is a tune: see opening.c */
void show_opening(void);
void next_frame(void);
unsigned char key_is_down(void);
#define OPENING         show_opening()

/* The menu's cells, in bytes, and the text next to its logo */
#define CELL_WIDTH      12
#define CELLS_LEFT      2
#define TITLE_X         134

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

/* In system.c */
const char *system_name(void);
#define SYSTEM          system_name()

#define ORIGINAL_NOTE   "CoCo client by Thomas Cherryhomes, Rich Stephens"

#endif

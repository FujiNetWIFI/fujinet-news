/* The Atari 8-bit: see ../bitmap/screen.h */
#ifndef PLATFORM_H
#define PLATFORM_H

#define WIDTH           320
#define PIXELS          8
#define INK             0xFF
#define PAPER           0

/* Colors make the bars and the headlines stand out, so they are drawn like a page */
#define PAGE_MODE       PF_COPY
#define BOX_MODE        PF_INVERT
#define BAR_MODE        PF_COPY
#define BAR_PAPER       0

#define NEWLINE         "\n"
#define NEWLINE_CHAR    '\n'
#define PAGE_GAP        1

#define THEMES          5
#define THEME_LABEL     "Colors"
#define ROM_FONT        1

/* The spinner, in irq.s */
extern unsigned char spinning;
#define busy(on)        (spinning = (on))

#define ENTER_KEY       "RETURN"
#define BACK_KEY        "ESC"

#define HELP_X          156
#define HELP_ROWS \
    { "Arrow keys or joystick", "move, and turn pages" }, \
    { "RETURN or fire",         "open" }, \
    { "SPACE",                  "next headline or page" }, \
    { "ESC, or hold fire",      "go back" }, \
    { "SELECT",                 "change the colors" }, \
    { "S",                      "settings, from the menu" }, \
    { "I",                      "about FujiNews, from the menu" }, \
    { "H or HELP",              "this page, from the menu" }

#endif

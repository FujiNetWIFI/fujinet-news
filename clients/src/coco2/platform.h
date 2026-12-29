/* The CoCo 1 and 2 with 64K: see ../bitmap/screen.h */
#ifndef PLATFORM_H
#define PLATFORM_H

#define WIDTH           256
#define PIXELS          8
#define LINE_BYTES      32

/* What stands out is inverted: the bars, the box and the highlighted headline. paper is $FF
   when the page is black on a color, or 0. */
extern unsigned char paper;
#define PAPER           paper
#define INK             ((unsigned char)~paper)

#define PAGE_MODE       (paper ? PF_INVERT : PF_COPY)
#define BOX_MODE        (paper ? PF_COPY : PF_INVERT)
#define BAR_MODE        BOX_MODE
#define BAR_PAPER       INK

#define NEWLINE         "\n"
#define NEWLINE_CHAR    '\n'
#define PAGE_GAP        2

#define THEMES          4
#define THEME_LABEL     "Colors"
#define ROM_FONT        0

#define busy(on)

/* In memory.c, as the FujiNet can't write where the news goes */
int read_news(const char *url, unsigned char *to, unsigned size);
#define READ_NEWS       read_news

#define ENTER_KEY       "ENTER"
#define BACK_KEY        "BREAK"

/* The menu's cells, in bytes, and the text next to its logo */
#define CELL_WIDTH      10
#define CELLS_LEFT      1
#define TITLE_X         134

#define HELP_X          104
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

#define ORIGINAL_NOTE   "CoCo: Thomas Cherryhomes, Rich Stephens"

#endif

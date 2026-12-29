/* The screen: a bar on top, a content area that is seven headlines or a page, and a bar at the
   bottom. It has 192 lines on every machine; platform.h says how wide they are. */
#ifndef SCREEN_H
#define SCREEN_H

/* Each machine's own:
     WIDTH, PIXELS          of a line, and in a byte
     LINE_BYTES             in a line
     INK, PAPER             bytes with text's pixels, and the background's
     PAGE_MODE, BOX_MODE    pf_set_mode for the page, and for a box that stands out
     BAR_MODE, BAR_PAPER    the same for the bars
     THEMES, THEME_LABEL    how many, and what to call them
     FEW_FONTS              defined if there is only room for Helvetica
     ROM_FONT               1 if there is a font in ROM to use, or 0
     NEWLINE, NEWLINE_CHAR  what propfont starts a new line at, which isn't always '\n'
     PAGE_GAP               lines between the bar and a page's text
     busy(on)               shows that it is waiting for the network
     ENTER_KEY, BACK_KEY    what those keys are called
     CELL_WIDTH, CELLS_LEFT, TITLE_X    where things go in the menu
     READ_NEWS              network_read, or what to call in its place
     HELP_X, HELP_ROWS      the help page
     SHADOWED               defined if what is drawn only shows after show_changes()
     OPENING                what to do once, after the menu is first shown, if anything
     SYSTEM                 the machine it runs on and its memory, if the Info page shows it
     ORIGINAL_NOTE          more on where the program comes from, if there is any */
#include "platform.h"

#define MARGIN          6       /* left and right of all text */
#define TEXT_WIDTH      (WIDTH - 2 * MARGIN)

#define BAR_HEIGHT      12
#define ITEMS           7
#define ITEM_HEIGHT     24
#define CONTENT_TOP     BAR_HEIGHT
#define CONTENT_BOTTOM  (CONTENT_TOP + ITEMS * ITEM_HEIGHT)
#define STATUS_TOP      CONTENT_BOTTOM

#define NO_ITEM         0xFF

/* in cc65/data.s and cmoc/fonts.asm */
extern const unsigned char font_body[], font_bold[], font_small[], font_times[],
                           font_schoolbook[], font_logo[];

/* In each machine's screen.c */
extern const char *const theme_names[THEMES];
void screen_on(void);
void screen_off(void);
void set_theme(unsigned char number);
/* Show the content as items of a list, one of them highlighted, or as a page (NO_ITEM) */
void show_as_list(unsigned char selected);
void show_as_page(void);
/* Memory for the news, and its size. 0 if there isn't enough, after saying so. */
char *news_memory(unsigned *size);

/* Draw with propfont, and with SHADOWED, remember which lines are new. It is for whoever writes
   to the screen to say so with changed, and for whoever waits to call show_changes. */
#ifdef SHADOWED
#define TALLEST_TEXT    16
void changed(unsigned char top, unsigned char lines);
void show_changes(void);
void draw_text(int x, unsigned char y, const char *string);
/* It also adds colors: to what is ink in a part of the screen, and to the logo */
#define TINT_PICKED     1
#define TINT_BAR        2
void tinted(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
            unsigned char color);
void logo_shown(unsigned char top);                 /* 0: no more */
#else
#define changed(top, lines)
#define show_changes()
#define draw_text(x, y, string) pf_draw(x, y, string)
#define tinted(column, top, bytes, lines, color)
#define logo_shown(top)
#endif

/* In draw.c. Fill lines of the screen from byte column to column + bytes with ink or paper. */
void fill(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
          unsigned char ink);
void clear_content(void);
void text(int x, unsigned char y, const void *font, const char *string);
/* Text in the middle of a box, which stands out if it is selected */
void box(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
         const char *string, unsigned char selected);
/* The bars: a new text on the left, and one on the right (0: none) */
void header(const char *left, const char *right);
void status(const char *left, const char *right);
void draw_logo(int x, unsigned char top);

#endif

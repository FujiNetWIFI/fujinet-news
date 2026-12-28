#include <atari.h>
#include <peekpoke.h>
#include <string.h>
#include "propfont.h"
#include "screen.h"

#define SDMCTL          559
#define SDLSTL          560
#define SAVMSC          88

/* ANTIC instructions */
#define BLANK(lines)    (((lines) - 1) << 4)
#define MODE_F          0x0F
#define LMS             0x40
#define DLI             0x80
#define JVB             0x41

#define ZONES           (ITEMS + 2)
#define STATUS_ZONE     (ZONES - 1)

/* in irq.s */
extern unsigned char zone_bg[ZONES], zone_fg[ZONES], border;
extern unsigned char *spinner_at;
void irq_on(void);
void irq_off(void);

struct theme {
    unsigned char border;
    unsigned char bar_bg, bar_fg;
    unsigned char item_bg, item_bg2, item_fg;    /* every other item has the second */
    unsigned char selected_bg, selected_fg;
    unsigned char page_bg, page_fg;
};

/* A background's hue is also its text's: in this mode text has only a brightness */
static const struct theme themes[THEMES] = {
    { 0x00, 0x04, 0x0E, 0x02, 0x00, 0x0A, 0x92, 0x9F, 0x92, 0x9E },
    { 0x00, 0x02, 0x0A, 0x00, 0x02, 0x0A, 0x06, 0x0E, 0x00, 0x0C },
    { 0x0C, 0x0A, 0x02, 0x0A, 0x0C, 0x02, 0x0F, 0x00, 0x0C, 0x00 },
    { 0xC0, 0xC0, 0xCA, 0xC2, 0xC0, 0xCA, 0xCC, 0xC2, 0xC2, 0xCC },
    { 0xF0, 0xF0, 0xFA, 0xF2, 0xF0, 0xFA, 0xFC, 0xF2, 0xF2, 0xFC }
};

const char *const theme_names[THEMES] = { "Blue", "Night", "Paper", "Green", "Amber" };

static const struct theme *theme = themes;
static unsigned char *dl;

static const unsigned char logo_map[4][13] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x5A, 0x5B, 0x5C, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x40, 0x41, 0x42, 0x43, 0x44, 0x54, 0x55, 0x56, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E },
    { 0x45, 0x46, 0x47, 0x48, 0x49, 0x57, 0x58, 0x59, 0x4F, 0x50, 0x51, 0x52, 0x53 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5D, 0x5E, 0x5F, 0x00, 0x00, 0x00, 0x00 }
};

/* Lines first to last - 1. ANTIC can't count past a 4K boundary, so it gets the address again
   there. GRAPHICS 8 puts the boundary at the start of a line. */
static void dlist_lines(unsigned char first, unsigned char last, unsigned char zone_lines) {
    unsigned char y, in_zone = 0;
    unsigned address = (unsigned)pf_line(first);

    for (y = first; y != last; ++y) {
        unsigned char mode = MODE_F;
        if (++in_zone == zone_lines) {
            in_zone = 0;
            if (y != last - 1)
                mode |= DLI;
        }
        if (y == first || (address & 0x0FFF) == 0) {
            *dl++ = mode | LMS;
            *dl++ = (unsigned char)address;
            *dl++ = address >> 8;
        } else {
            *dl++ = mode;
        }
        address += LINE_BYTES;
    }
}

static void make_dlist(void) {
    /* In place of the one that GRAPHICS 8 made. There are 282 bytes from it to the bitmap,
       and no 1K boundary, which a display list can't cross. */
    unsigned char *start = (unsigned char *)PEEKW(SDLSTL);

    dl = start;
    *dl++ = BLANK(8);
    *dl++ = BLANK(8);
    *dl++ = BLANK(6);
    dlist_lines(0, CONTENT_TOP, 0);
    *dl++ = BLANK(2) | DLI;
    dlist_lines(CONTENT_TOP, CONTENT_BOTTOM, ITEM_HEIGHT);
    *dl++ = BLANK(2) | DLI;
    dlist_lines(STATUS_TOP, PF_SCREEN_HEIGHT, 0);
    *dl++ = JVB;
    *dl++ = (unsigned char)(unsigned)start;
    *dl = (unsigned)start >> 8;
}

void screen_on(void) {
    _graphics(8 + 16);
    POKE(SDMCTL, 0);
    waitvsync();
    pf_init((void *)PEEKW(SAVMSC));
    spinner_at = pf_line(STATUS_TOP + 2) + LINE_BYTES - 2;
    spinning = 0;
    make_dlist();
    show_as_page();
    irq_on();
    waitvsync();
    POKE(SDMCTL, 0x22);
}

void screen_off(void) {
    irq_off();
    _graphics(0);
}

void set_theme(unsigned char number) {
    theme = &themes[number];
}

static void color_zones(unsigned char bg, unsigned char fg) {
    border = theme->border;
    zone_bg[0] = zone_bg[STATUS_ZONE] = theme->bar_bg;
    zone_fg[0] = zone_fg[STATUS_ZONE] = theme->bar_fg;
    memset(zone_bg + 1, bg, ITEMS);
    memset(zone_fg + 1, fg, ITEMS);
}

void show_as_list(unsigned char selected) {
    unsigned char i;

    color_zones(theme->item_bg, theme->item_fg);
    for (i = 1; i < ITEMS; i += 2)
        zone_bg[i + 1] = theme->item_bg2;
    if (selected != NO_ITEM) {
        zone_bg[selected + 1] = theme->selected_bg;
        zone_fg[selected + 1] = theme->selected_fg;
    }
}

void show_as_page(void) {
    color_zones(theme->page_bg, theme->page_fg);
}

void clear_content(void) {
    memset(pf_line(CONTENT_TOP), 0, (CONTENT_BOTTOM - CONTENT_TOP) * LINE_BYTES);
}

void fill(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
          unsigned char value) {
    unsigned char *at = pf_line(top) + column;

    for (; lines; --lines) {
        memset(at, value, bytes);
        at += LINE_BYTES;
    }
}

void text(int x, unsigned char y, const void *font, const char *string) {
    pf_set_font(font);
    pf_draw(x, y, string);
}

static void bar(unsigned char top, const void *font, const char *left, const char *right) {
    memset(pf_line(top), 0, BAR_HEIGHT * LINE_BYTES);
    text(MARGIN, top + 1, font, left);
    if (right) {
        pf_set_font(font_small);
        pf_draw(WIDTH - MARGIN - pf_text_width(right), top + 1, right);
    }
}

void header(const char *left, const char *right) {
    bar(0, font_bold, left, right);
}

void status(const char *left, const char *right) {
    bar(STATUS_TOP, font_small, left, right);
}

void draw_logo(unsigned char column, unsigned char top) {
    unsigned char row, col, line;
    unsigned char *at = pf_line(top) + column;

    for (row = 0; row != 4; ++row) {
        for (col = 0; col != 13; ++col) {
            unsigned char c = logo_map[row][col];
            const unsigned char *from = logo_chars + (c - 0x40) * 8;
            unsigned char *to = at + col;
            if (c == 0)
                continue;
            for (line = 0; line != 8; ++line) {
                *to = *from++;
                to += LINE_BYTES;
            }
        }
        at += 8 * LINE_BYTES;
    }
}

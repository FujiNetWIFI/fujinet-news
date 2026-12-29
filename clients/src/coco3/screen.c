#include <coco.h>
#include "banks.h"
#include "propfont.h"
#include "invert.h"
#include "screen.h"

/* The GIME has a mode with 320x192 in two colors, in lines of 40 bytes, but the one of 1986 can't
   show it: after a line whose address ends in $D8 to $DF it goes back 256 bytes, and one in 32
   does. (See https://github.com/Frozenbeefpie/gime-measurements, section 8.) So the screen has
   lines of 80 bytes and four colors, of which it uses two, like BASIC's HSCREEN 1. propfont
   draws in lines of 40 bytes, in the shadow, and show_changes copies what is new from there. */

/* Banks of 8K take the place of BASIC's ROMs, or rather of their copies in RAM. Nobody needs
   them while interrupts are off. HDB-DOS, which talks to the FujiNet, is at $C000 and stays.
   The last 512 bytes of the bank at $E000 can't be used: the shadow just fits. */
#define NEWS            ((char *)0x8000)
#define NEWS_SIZE       0x2000
#define SHADOW          ((unsigned char *)0xE000)
#define SCREEN          ((unsigned char *)0x8000)   /* in place of the news, for a moment */
#define SCREEN_LINE     80

#define EXTENDED_BASIC  0x3C
#define COLOR_BASIC     0x3D
#define SUPER_BASIC     0x3F

/* The GIME */
#define REGISTER(at)    (*(unsigned char *)(at))
#define INIT0           REGISTER(0xFF90)
#define VIDEO_MODE      REGISTER(0xFF98)
#define VIDEO_SIZE      REGISTER(0xFF99)
#define BORDER          REGISTER(0xFF9A)
#define VERTICAL_SCROLL REGISTER(0xFF9C)
#define VIDEO_START     (*(unsigned *)0xFF9D)       /* in RAM, divided by 8 */
#define HORIZONTAL      REGISTER(0xFF9F)
#define BANK_8000       REGISTER(0xFFA4)
#define BANK_A000       REGISTER(0xFFA5)
#define BANK_E000       REGISTER(0xFFA7)
#define PAPER_COLOR     REGISTER(0xFFB0)
#define INK_COLOR       REGISTER(0xFFB3)

#define GIME_MODES      0x4C    /* not a CoCo 2's screen; banks on; $FE00 stays as it is */
#define COCO_2_MODES    0xCC
#define GRAPHICS        0x80
#define SIZE_320X192X4  0x15    /* 192 lines of 80 bytes, 4 pixels in a byte */

const char *const theme_names[THEMES] = { "Blue", "Night", "Paper", "Green", "Amber" };

/* For an RGB monitor, but they can be read on a TV too */
static const unsigned char papers[THEMES] = { 0x09, 0x00, 0x3F, 0x00, 0x00 };
static const unsigned char inks[THEMES]   = { 0x3F, 0x38, 0x00, 0x12, 0x34 };

static unsigned char number_now;
static unsigned char on;
static unsigned char highlighted;
static unsigned char is_new[PF_SCREEN_HEIGHT];      /* the lines to copy */

/* In spread.asm */
void spread(const unsigned char *from, unsigned char *to);

char *news_memory(unsigned *size) {
    asm { orcc #$50 }           /* interrupts off, for good */
    *(unsigned char *)0x71 = 0; /* the reset button starts BASIC afresh */
    BANK_8000 = NEWS_BANK;
    BANK_E000 = SHADOW_BANK;
    *size = NEWS_SIZE;
    return NEWS;
}

void changed(unsigned char top, unsigned char lines) {
    if (lines > PF_SCREEN_HEIGHT - top)
        lines = PF_SCREEN_HEIGHT - top;
    memset(is_new + top, 1, lines);
}

void show_changes(void) {
    const unsigned char *from = SHADOW;
    unsigned char *to = SCREEN;
    unsigned char y;

    BANK_8000 = SCREEN_BANK;
    BANK_A000 = SCREEN_BANK + 1;
    for (y = 0; y != PF_SCREEN_HEIGHT; ++y) {
        if (is_new[y]) {
            is_new[y] = 0;
            spread(from, to);
        }
        from += LINE_BYTES;
        to += SCREEN_LINE;
    }
    BANK_8000 = NEWS_BANK;
    BANK_A000 = COLOR_BASIC;
}

void draw_text(int x, unsigned char y, const char *string) {
    pf_draw(x, y, string);
    changed(y, TALLEST_TEXT);
}

static void set_colors(void) {
    BORDER = papers[number_now];
    PAPER_COLOR = papers[number_now];
    INK_COLOR = inks[number_now];
}

void screen_on(void) {
    pf_init(SHADOW);
    pf_set_mode(PAGE_MODE);
    show_as_page();
    header("", 0);
    clear_content();
    status("", 0);
    show_changes();

    INIT0 = GIME_MODES;
    VIDEO_MODE = GRAPHICS;
    VIDEO_SIZE = SIZE_320X192X4;
    VERTICAL_SCROLL = 0;
    HORIZONTAL = 0;
    VIDEO_START = SCREEN_BANK * (unsigned)0x400;
    set_colors();
    on = 1;
}

/* Does not return: BASIC starts again */
void screen_off(void) {
    BANK_8000 = EXTENDED_BASIC;
    BANK_E000 = SUPER_BASIC;
    INIT0 = COCO_2_MODES;
    coldStart();
}

void set_theme(unsigned char number) {
    number_now = number;
    if (on)
        set_colors();
}

/* All but its first and last line, to keep it apart from the bars */
static void swap_item(unsigned char number) {
    if (number != NO_ITEM)
        invert_lines(CONTENT_TOP + number * ITEM_HEIGHT + 1, ITEM_HEIGHT - 2);
}

void show_as_list(unsigned char selected) {
    if (selected == highlighted)
        return;
    swap_item(highlighted);
    swap_item(selected);
    highlighted = selected;
}

void show_as_page(void) {
    highlighted = NO_ITEM;
}

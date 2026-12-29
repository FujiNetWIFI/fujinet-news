#include <coco.h>
#include "gime.h"
#include "propfont.h"
#include "invert.h"
#include "screen.h"

/* The GIME has a mode with 320x192 in two colors, in lines of 40 bytes, but the one of 1986 can't
   show it: after a line whose address ends in $D8 to $DF it goes back 256 bytes, and one in 32
   does. (See https://github.com/Frozenbeefpie/gime-measurements, section 8.) So the screen has
   lines of 80 bytes and four colors, like BASIC's HSCREEN 1. propfont draws in lines of 40 bytes,
   in two colors, in the shadow. show_changes copies what is new from there, and adds the other
   two colors. */

/* Banks of 8K take the place of BASIC's ROMs, or rather of their copies in RAM. Nobody needs
   them while interrupts are off. HDB-DOS, which talks to the FujiNet, is at $C000 and stays.
   The last 512 bytes of the bank at $E000 can't be used: the shadow just fits. */
#define NEWS            ((char *)0x8000)
#define NEWS_SIZE       0x2000
#define SCREEN          ((unsigned char *)0x8000)   /* in place of the news, for a moment */
#define SCREEN_LINE     80

#define GIME_MODES      0x4C    /* not a CoCo 2's screen; banks on; $FE00 stays as it is */
#define COCO_2_MODES    0xCC
#define GRAPHICS        0x80
#define SIZE_320X192X4  0x15    /* 192 lines of 80 bytes, 4 pixels in a byte */

const char *const theme_names[THEMES] = { "Blue", "Night", "Paper", "Green", "Amber" };

/* For an RGB monitor, but they can be read on a TV too. The paper's color is also that of text
   on the two extra colors. */
static const unsigned char themes[THEMES][COLORS] = {
    { 0x09, 0x34, 0x3B, 0x3F },
    { 0x00, 0x34, 0x19, 0x38 },
    { 0x3F, 0x24, 0x09, 0x00 },
    { 0x00, 0x36, 0x10, 0x12 },
    { 0x00, 0x26, 0x22, 0x34 }
};

/* The logo's colors, in opening_data.asm */
#define LOGO_COLUMN     12      /* on the screen, and its bytes */
#define LOGO_BYTES      10
#define LOGO_ROWS       30
extern const unsigned char logo_colors[LOGO_ROWS][LOGO_BYTES];

static unsigned char number_now;
static unsigned char on;
static unsigned char highlighted;
static unsigned char is_new[PF_SCREEN_HEIGHT];      /* the lines to copy */

/* The color of a part of each line, in the shadow's bytes: where it starts and ends */
#define TINT_SHIFT      6
#define TINT_START      0x3F
static unsigned char tint_start[PF_SCREEN_HEIGHT];  /* and the color in the left two bits */
static unsigned char tint_end[PF_SCREEN_HEIGHT];
static unsigned char logo_top;                      /* or 0 */
static unsigned char was_fast;

/* In spread.asm */
void spread(const unsigned char *from, unsigned char *to);
void tint(unsigned char *at, unsigned char words, unsigned char mask);
void and_bytes(unsigned char *at, const unsigned char *mask, unsigned char count);

void next_frame(void) {
    asm {
        lda     $FF02           clears the flag
@wait   lda     $FF03
        bpl     @wait
    }
}

/* Count in the time of a frame: 1148 is 0.89 MHz and 2297 is 1.79 MHz, or a fifth more at 50 Hz */
static void find_speed(void) {
    unsigned count;

    next_frame();
    asm {
        ldx     #0
        lda     $FF02
@count  leax    1,x
        lda     $FF03
        bpl     @count
        stx     :count
    }
    was_fast = count > 1800;
}

void run_fast(void) {
    asm { sta $FFD9 }
}

void run_as_before(void) {
    if (!was_fast)
        asm { sta $FFD8 }
}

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

void tinted(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
            unsigned char color) {
    unsigned char *start = tint_start + top, *end = tint_end + top;
    unsigned char old;

    if (lines == 1)             /* a line between two parts of a page */
        color = SOFT;
    for (; lines; --lines) {
        old = *start & TINT_START;
        /* What has no color only takes away one that was there, as two boxes can be in a line */
        if (color != 0 || (old >= column && old < column + bytes)) {
            *start = column | (color << TINT_SHIFT);
            *end = column + bytes;
        }
        ++start;
        ++end;
    }
}

void logo_shown(unsigned char top) {
    logo_top = top;
}

/* The line is spread with only paper and ink: give it its colors */
static void color_line(unsigned char *line, unsigned char y) {
    unsigned char start = tint_start[y], color = start >> TINT_SHIFT, row;

    if (color) {
        start &= TINT_START;
        tint(line + start * 2, tint_end[y] - start, color == PICKED ? 0x55 : 0xAA);
    }
    if (logo_top) {
        row = y - logo_top - 1;
        if (row < LOGO_ROWS)
            and_bytes(line + LOGO_COLUMN, logo_colors[row], LOGO_BYTES);
    }
}

void show_changes(void) {
    const unsigned char *from = SHADOW;
    unsigned char *to = SCREEN;
    unsigned char y;

    run_fast();
    BANK_8000 = SCREEN_BANK;
    BANK_A000 = SCREEN_BANK + 1;
    for (y = 0; y != PF_SCREEN_HEIGHT; ++y) {
        if (is_new[y]) {
            is_new[y] = 0;
            spread(from, to);
            color_line(to, y);
        }
        from += LINE_BYTES;
        to += SCREEN_LINE;
    }
    BANK_8000 = NEWS_BANK;
    BANK_A000 = COLOR_BASIC;
    run_as_before();
}

void draw_text(int x, unsigned char y, const char *string) {
    pf_draw(x, y, string);
    changed(y, TALLEST_TEXT);
}

const unsigned char *theme_colors(void) {
    return themes[number_now];
}

void set_colors(const unsigned char *colors) {
    unsigned char i;

    BORDER = colors[0];
    for (i = 0; i != COLORS; ++i)
        PALETTE[i] = colors[i];
}

void screen_on(void) {
    find_speed();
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
    VIDEO_START = START_OF(SCREEN_BANK);
    set_colors(theme_colors());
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
        set_colors(theme_colors());
}

/* All but its first and last line, to keep it apart from the bars */
static void swap_item(unsigned char number, unsigned char color) {
    unsigned char top = CONTENT_TOP + number * ITEM_HEIGHT + 1;

    if (number == NO_ITEM)
        return;
    invert_lines(top, ITEM_HEIGHT - 2);
    tinted(0, top, LINE_BYTES, ITEM_HEIGHT - 2, color);
}

void show_as_list(unsigned char selected) {
    if (selected == highlighted)
        return;
    swap_item(highlighted, 0);
    swap_item(selected, PICKED);
    highlighted = selected;
}

void show_as_page(void) {
    highlighted = NO_ITEM;
}

#include <coco.h>
#include "propfont.h"
#include "invert.h"
#include "memory.h"
#include "screen.h"

/* The SAM has two addresses for each of its bits: writing to the first clears it, and to the
   second sets it */
#define SAM_MODE        ((unsigned char *)0xFFC0)
#define SAM_PAGE        ((unsigned char *)0xFFC6)
#define MODE_BITS       3
#define PAGE_BITS       7
#define MODE_6K         6

/* The VDG's bits in the PIA: graphics with 256x192 in two colors, and which two */
#define VDG             (*(unsigned char *)0xFF22)
#define VDG_BITS        0xF8
#define PMODE_4         0xF0
#define WHITE           0x08
#define GREEN           0

const char *const theme_names[THEMES] = {
    "Black on white", "White on black", "Black on green", "Green on black"
};
/* In system.c */
void find_system(void);

static const unsigned char papers[THEMES] = { 0xFF, 0, 0xFF, 0 };
static const unsigned char colors[THEMES] = { WHITE, WHITE, GREEN, GREEN };

unsigned char paper;
static unsigned char number_now;
static unsigned char on;
static unsigned char highlighted;

char *news_memory(unsigned *size) {
    find_system();
    roms_off();
    *(unsigned char *)0x71 = 0; /* the reset button starts BASIC afresh */
    *size = NEWS_SIZE;
    paper = papers[0];
    return NEWS;
}

static void set_bits(unsigned char *at, unsigned char bits, unsigned char value) {
    for (; bits; --bits) {
        at[value & 1] = 0;
        value >>= 1;
        at += 2;
    }
}

static void set_colors(void) {
    VDG = (VDG & ~VDG_BITS) | PMODE_4 | colors[number_now];
}

void screen_on(void) {
    pf_init((void *)SCREEN);
    pf_set_mode(PAGE_MODE);
    show_as_page();
    header("", 0);
    clear_content();
    status("", 0);

    set_bits(SAM_MODE, MODE_BITS, MODE_6K);
    set_bits(SAM_PAGE, PAGE_BITS, SCREEN / 512);
    set_colors();
    on = 1;
}

/* Does not return: BASIC starts again */
void screen_off(void) {
    roms_on();
    coldStart();
}

/* Everything is drawn in ink or paper, so to change it, swap them */
void set_theme(unsigned char number) {
    unsigned char before = paper;

    number_now = number;
    paper = papers[number];
    if (!on)
        return;
    if (paper != before) {
        invert_lines(0, PF_SCREEN_HEIGHT);
        pf_set_mode(PAGE_MODE);
    }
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

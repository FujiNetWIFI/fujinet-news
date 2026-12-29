#include <coco.h>
#include "propfont.h"
#include "screen.h"

/* Two banks of 8K take the place of BASIC's ROMs, or rather of their copies in RAM. Nobody
   needs them while interrupts are off. HDB-DOS, which talks to the FujiNet, is at $C000 and
   stays. The last 512 bytes of the bank at $E000 can't be used: the screen just fits. */
#define NEWS            ((char *)0x8000)
#define NEWS_SIZE       0x2000
#define SCREEN          ((void *)0xE000)

#define NEWS_BANK       0x31
#define SCREEN_BANK     0x30
#define EXTENDED_BASIC  0x3C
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
#define BANK_E000       REGISTER(0xFFA7)
#define PAPER_COLOR     REGISTER(0xFFB0)
#define INK_COLOR       REGISTER(0xFFB1)

#define GIME_MODES      0x4C    /* not a CoCo 2's screen; banks on; $FE00 stays as it is */
#define COCO_2_MODES    0xCC
#define GRAPHICS        0x80
#define SIZE_320X192X2  0x0C    /* 192 lines of 40 bytes, 8 pixels in a byte */

const char *const theme_names[THEMES] = { "Blue", "Night", "Paper", "Green", "Amber" };

/* For an RGB monitor, but they can be read on a TV too */
static const unsigned char papers[THEMES] = { 0x09, 0x00, 0x3F, 0x00, 0x00 };
static const unsigned char inks[THEMES]   = { 0x3F, 0x38, 0x00, 0x12, 0x34 };

static unsigned char number_now;
static unsigned char on;
static unsigned char highlighted;

char *news_memory(unsigned *size) {
    asm { orcc #$50 }           /* interrupts off, for good */
    BANK_8000 = NEWS_BANK;
    BANK_E000 = SCREEN_BANK;
    *size = NEWS_SIZE;
    return NEWS;
}

static void set_colors(void) {
    BORDER = papers[number_now];
    PAPER_COLOR = papers[number_now];
    INK_COLOR = inks[number_now];
}

void screen_on(void) {
    pf_init(SCREEN);
    pf_set_mode(PAGE_MODE);
    show_as_page();
    header("", 0);
    clear_content();
    status("", 0);

    INIT0 = GIME_MODES;
    VIDEO_MODE = GRAPHICS;
    VIDEO_SIZE = SIZE_320X192X2;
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

/* Invert an item, but not its first and last line, to keep it apart from the bars */
static void swap_item(unsigned char number) {
    unsigned char *line;
    unsigned words = (ITEM_HEIGHT - 2) * (LINE_BYTES / 2);

    if (number == NO_ITEM)
        return;
    line = pf_line(CONTENT_TOP + number * ITEM_HEIGHT + 1);
    asm {
        pshs    y
        ldx     :line
        ldy     :words
@next   ldd     ,x
        coma
        comb
        std     ,x++
        leay    -1,y
        bne     @next
        puls    y
    }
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

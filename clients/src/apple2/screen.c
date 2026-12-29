#include <string.h>
#include "propfont.h"
#include "screen.h"

#define HIRES           ((void *)0x2000)

/* What is free below the hi-res page, from $0800 on */
#define NEWS_SIZE       0x1700

/* in lines.s */
void hires_on(void);
void hires_off(void);
void __fastcall__ invert_lines(unsigned char top, unsigned char lines);

const char *const theme_names[THEMES] = { "White on black", "Black on white" };

unsigned char paper;
static unsigned char on;
static unsigned char highlighted = NO_ITEM;

#pragma bss-name (push, "LOWBSS")
static char news[NEWS_SIZE];
#pragma bss-name (pop)

char *news_memory(unsigned *size) {
    *size = sizeof news;
    return news;
}

void screen_on(void) {
    pf_init(HIRES);
    pf_set_mode(PAGE_MODE);
    show_as_page();
    header("", 0);
    clear_content();
    status("", 0);
    hires_on();
    on = 1;
}

void screen_off(void) {
    on = 0;
    hires_off();
}

/* Everything is drawn in ink or paper, so to change it, swap them */
void set_theme(unsigned char number) {
    unsigned char now = number ? ALL_PIXELS : 0;

    if (now == paper)
        return;
    paper = now;
    if (on) {
        invert_lines(0, PF_SCREEN_HEIGHT);
        pf_set_mode(PAGE_MODE);
    }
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

#include <string.h>
#include "propfont.h"
#include "screen.h"

#define BOLD_HEIGHT     10
#define LOGO_HALF       16

static void fill_with(unsigned char column, unsigned char top, unsigned char bytes,
                      unsigned char lines, unsigned char value) {
    changed(top, lines);
    for (; lines; --lines) {
        memset(pf_line(top) + column, value, bytes);
        ++top;
    }
}

void fill(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
          unsigned char ink) {
    fill_with(column, top, bytes, lines, ink ? INK : PAPER);
    tinted(column, top, bytes, lines, ink ? TINT_PICKED : 0);
}

void clear_content(void) {
    fill(0, CONTENT_TOP, LINE_BYTES, CONTENT_BOTTOM - CONTENT_TOP, 0);
    logo_shown(0);
}

void text(int x, unsigned char y, const void *font, const char *string) {
    pf_set_font(font);
    draw_text(x, y, string);
}

void box(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
         const char *string, unsigned char selected) {
    int width;

    fill(column, top, bytes, lines, selected);
    pf_set_font(font_bold);
    pf_set_mode(selected ? BOX_MODE : PAGE_MODE);
    width = pf_text_width(string);
    draw_text(column * PIXELS + (bytes * PIXELS - width) / 2, top + (lines - BOLD_HEIGHT) / 2,
              string);
    pf_set_mode(PAGE_MODE);
}

static void bar(unsigned char top, const void *font, const char *left, const char *right) {
    fill_with(0, top, LINE_BYTES, BAR_HEIGHT, BAR_PAPER);
    tinted(0, top, LINE_BYTES, BAR_HEIGHT, TINT_BAR);
    pf_set_mode(BAR_MODE);
    text(MARGIN, top + 1, font, left);
    if (right) {
        pf_set_font(font_small);
        draw_text(WIDTH - MARGIN - pf_text_width(right), top + 1, right);
    }
    pf_set_mode(PAGE_MODE);
}

void header(const char *left, const char *right) {
    bar(0, font_bold, left, right);
}

void status(const char *left, const char *right) {
    bar(STATUS_TOP, font_small, left, right);
}

/* A font with two characters: the upper half, and the lower */
void draw_logo(int x, unsigned char top) {
    text(x, top, font_logo, "!");
    text(x, top + LOGO_HALF, font_logo, "\"");
    logo_shown(top);
}

#include "propfont.h"
#include "fonts.h"
#include "news.h"
#include "screen.h"

#define ROM_CHARSET     ((void *)0xE000)
#define HEIGHT_BITS     0x7F

const char *const font_names[FONTS] = {
    "Helvetica", "Helvetica Small", "Helvetica Bold", "Times", "Schoolbook", "Atari"
};

/* 0: made from the characters in the Atari's ROM */
static const unsigned char *const fonts[FONTS] = {
    font_body, font_small, font_bold, font_times, font_schoolbook, 0
};
static const unsigned char spacings[FONTS] = { 12, 11, 12, 12, 12, 10 };

const unsigned char *body_font;
unsigned char body_height, body_spacing;

void set_body_font(unsigned char number) {
    void *room;

    body_font = fonts[number];
    if (body_font) {
        news_lend(0);
    } else {
        room = news_lend(PF_CHARSET_SIZE);
        pf_from_charset(room, ROM_CHARSET);
        body_font = room;
    }
    body_height = body_font[0] & HEIGHT_BITS;
    body_spacing = spacings[number];
}

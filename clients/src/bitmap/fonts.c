#include "propfont.h"
#include "fonts.h"
#include "news.h"
#include "screen.h"

#define ROM_CHARSET     ((void *)0xE000)
#define HEIGHT_BITS     0x7F

const char *const font_names[FONTS] = {
    "Helvetica", "Helvetica Small", "Helvetica Bold",
#if SERIF_FONTS
    "Times", "Schoolbook",
#endif
#if ROM_FONT
    "Atari"
#endif
};

/* 0: made from the characters in the Atari's ROM. The others have none we can read. */
static const unsigned char *const fonts[FONTS] = {
    font_body, font_small, font_bold,
#if SERIF_FONTS
    font_times, font_schoolbook,
#endif
#if ROM_FONT
    0
#endif
};
static const unsigned char spacings[FONTS] = {
    12, 11, 12,
#if SERIF_FONTS
    12, 12,
#endif
#if ROM_FONT
    10
#endif
};

const unsigned char *body_font;
unsigned char body_height, body_spacing;

void set_body_font(unsigned char number) {
    body_font = fonts[number];
#if ROM_FONT
    if (body_font) {
        news_lend(0);
    } else {
        void *room = news_lend(PF_CHARSET_SIZE);
        pf_from_charset(room, ROM_CHARSET);
        body_font = room;
    }
#endif
    body_height = body_font[0] & HEIGHT_BITS;
    body_spacing = spacings[number];
}

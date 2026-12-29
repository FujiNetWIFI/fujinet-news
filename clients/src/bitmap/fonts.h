/* The fonts that articles can have */
#ifndef FONTS_H
#define FONTS_H

#include "platform.h"

/* platform.h defines FEW_FONTS if there is no room for Times and Schoolbook */
#ifdef FEW_FONTS
#define SERIF_FONTS     0
#else
#define SERIF_FONTS     2
#endif
#define FONTS           (3 + SERIF_FONTS + ROM_FONT)

extern const char *const font_names[FONTS];

/* The one in use, and its height and distance between lines */
extern const unsigned char *body_font;
extern unsigned char body_height, body_spacing;

/* Not while there is news in memory: one of the fonts takes some of its place */
void set_body_font(unsigned char number);

#endif

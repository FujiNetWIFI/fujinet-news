/* The fonts that articles can have */
#ifndef FONTS_H
#define FONTS_H

#define FONTS           6

extern const char *const font_names[FONTS];

/* The one in use, and its height and distance between lines */
extern const unsigned char *body_font;
extern unsigned char body_height, body_spacing;

/* Not while there is news in memory: one of the fonts takes some of its place */
void set_body_font(unsigned char number);

#endif

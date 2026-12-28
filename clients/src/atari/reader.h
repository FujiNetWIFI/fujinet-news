/* The article reader: proportional text, broken into lines and pages here */
#ifndef READER_H
#define READER_H

/* Draw text in the articles' font from line y down, as much as fits */
void draw_body(const char *text, unsigned char y);

void read_article(const char *id);

#endif

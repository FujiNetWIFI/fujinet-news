/* What the news server sends */
#ifndef NEWS_H
#define NEWS_H

#include "screen.h"

#define CATEGORIES      9

struct headline {
    const char *id, *date, *title;
};

struct article {
    const char *title, *date, *source;
    const char *text;           /* one part of it: '\n' ends a paragraph */
    unsigned part, parts;       /* long articles come in parts, from 1 */
};

extern const char *const categories[CATEGORIES];

extern struct headline headlines[ITEMS];
extern unsigned char headline_count;
extern unsigned list_page, list_pages;

extern struct article article;

/* Take the memory for the news: all there is, up to what the server's texts need */
unsigned char news_init(void);

/* Give away the last bytes of that memory, until the next call: 0 takes them back */
void *news_lend(unsigned size);

/* These return 0, or what went wrong. Each overwrites what the other one got. */
const char *get_headlines(unsigned char category, unsigned page);
const char *get_article(const char *id, unsigned part);

#endif

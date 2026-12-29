#include <string.h>
#include "propfont.h"
#include "pf_wrap.h"
#include "config.h"
#include "fonts.h"
#include "input.h"
#include "news.h"
#include "reader.h"
#include "strings.h"

#define TITLE_SPACING   12
#define SMALL_SPACING   11
#define PARAGRAPH_GAP   5
#define TITLE_LINES     4
#define MAX_PAGES       128
#define LINE_SIZE       128

static char line[LINE_SIZE];
static char id[12];
static char pages_text[32];

static const char *pages[MAX_PAGES];    /* where each page's text starts */
static unsigned char page_count;
static unsigned char body_top;          /* on the first page, below the title */

/* Lay out a page of text from y down, and draw it or not. Returns where the next starts. */
static const char *body(const char *from, unsigned char y, unsigned char draw) {
    pf_set_font(body_font);
    while (*from && y <= CONTENT_BOTTOM - body_height) {
        from = pf_wrap(line, sizeof line, from, TEXT_WIDTH);
        if (draw)
            draw_text(MARGIN, y, line);
        y += body_spacing;
        if (from[-1] == NEWLINE_CHAR)
            y += PARAGRAPH_GAP;
    }
    return from;
}

void draw_body(const char *text, unsigned char y) {
    body(text, y, 1);
}

/* The article's title and source, on its first page. Returns where the text goes. */
static unsigned char title(unsigned char draw) {
    const char *rest = article.title;
    unsigned char y = CONTENT_TOP + 2, lines = 0;

    pf_set_font(font_bold);
    while (*rest && lines != TITLE_LINES) {
        rest = pf_wrap(line, sizeof line, rest, TEXT_WIDTH);
        if (draw)
            draw_text(MARGIN, y, line);
        y += TITLE_SPACING;
        ++lines;
    }
    if (draw) {
        put_part(put(put_part(line, article.source, 40), ",  "), article.date, 16);
        text(MARGIN, y, font_small, line);
        fill(0, y + SMALL_SPACING + 1, LINE_BYTES, 1, 1);
    }
    return y + SMALL_SPACING + 5;
}

static unsigned char top_of(unsigned char page) {
    return page == 0 && article.part == 1 ? body_top : CONTENT_TOP + PAGE_GAP;
}

static void find_pages(void) {
    const char *from = article.text;

    body_top = article.part == 1 ? title(0) : 0;
    page_count = 0;
    while (*from && page_count != MAX_PAGES) {
        pages[page_count] = from;
        from = body(from, top_of(page_count), 0);
        ++page_count;
    }
}

static void show_page(unsigned char page) {
    char *end = pages_text;

    clear_content();
    if (article.parts > 1) {
        end = put_number(put(end, "Part "), article.part);
        end = put(put_number(put(end, "/"), article.parts), "   ");
    }
    end = put_number(put(end, "Page "), page + 1);
    put_number(put(end, "/"), page_count);
    status("SPACE next   " BACK_KEY " back", pages_text);
    if (page == 0 && article.part == 1)
        title(1);
    body(pages[page], top_of(page), 1);
}

/* Returns 0 if it failed, after showing why */
static unsigned char load(unsigned part) {
    const char *error;

    header("FujiNews", 0);
    status("Fetching article...", 0);
    error = get_article(id, part);
    if (error) {
        clear_content();
        status(error, "Press a key");
        get_input();
        return 0;
    }
    header("FujiNews", article.source);
    find_pages();
    return 1;
}

void read_article(const char *article_id) {
    unsigned char page = 0, turned;
    unsigned part;

    strncpy(id, article_id, sizeof id - 1);
    show_as_page();
    clear_content();
    if (!load(1))
        return;
    show_page(0);
    /* No continue in the switch: see show_settings */
    for (;;) {
        turned = 0;
        switch (get_input()) {
            case I_QUIT:
                return;
            case I_THEME:
                change_theme(1);
                show_as_page();
                break;
            case I_RIGHT:
            case I_DOWN:
            case I_SPACE:
            case I_ENTER:
                turned = 1;
                if (++page == page_count) {
                    page = 0;
                    if (article.parts > 1) {
                        part = article.part == article.parts ? 1 : article.part + 1;
                        if (!load(part))
                            return;
                    }
                }
                break;
            case I_LEFT:
            case I_UP:
                turned = 1;
                if (page == 0) {
                    if (article.parts > 1) {
                        part = article.part == 1 ? article.parts : article.part - 1;
                        if (!load(part))
                            return;
                    }
                    page = page_count;
                }
                --page;
                break;
        }
        if (turned)
            show_page(page);
    }
}

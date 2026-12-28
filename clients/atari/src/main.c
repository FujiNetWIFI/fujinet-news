/* FujiNews for the Atari 8-bit, in proportional type.
   After the Mad Pascal client by bocianu, which is in ../madpascal. */
#include <string.h>
#include <unistd.h>
#include "propfont.h"
#include "pf_wrap.h"
#include "config.h"
#include "input.h"
#include "news.h"
#include "pages.h"
#include "reader.h"
#include "screen.h"
#include "strings.h"

static const char no_memory[] = "FujiNews needs more memory\n";

/* The categories' cells, in bytes and lines */
#define COLUMNS         3
#define CELL_WIDTH      12
#define CELL_HEIGHT     20
#define CELLS_LEFT      2
#define CELLS_TOP       104

static char line[128];

static void draw_category(unsigned char number, unsigned char selected) {
    unsigned char column = CELLS_LEFT + number % COLUMNS * CELL_WIDTH;
    unsigned char top = CELLS_TOP + number / COLUMNS * CELL_HEIGHT;

    strcpy(line, categories[number]);
    line[0] -= 'a' - 'A';
    fill(column, top, CELL_WIDTH, CELL_HEIGHT - 4, selected ? 0xFF : 0);
    pf_set_font(font_bold);
    pf_set_mode(selected ? PF_INVERT : PF_COPY);
    pf_draw(column * 8 + (CELL_WIDTH * 8 - pf_text_width(line)) / 2, top + 3, line);
    pf_set_mode(PF_COPY);
}

static void draw_menu(unsigned char category) {
    unsigned char i;

    show_as_page();
    clear_content();
    header("FujiNews " VERSION, 0);
    status("RETURN select    H help    S settings    I info", "ESC quit");
    draw_logo(2, 24);
    text(136, 28, font_bold, "News reader client");
    text(136, 41, font_body, "Original by bocianu");
    text(16, 64, font_small, "Server: fujinet.online/8bitnews");
    text(16, 86, font_body, "Choose a category:");
    for (i = 0; i != CATEGORIES; ++i)
        draw_category(i, i == category);
}

/* Returns 0 to quit */
static unsigned char choose_category(unsigned char *category) {
    unsigned char now = *category, before;

    draw_menu(now);
    for (;;) {
        before = now;
        switch (get_input()) {
            case I_QUIT:
                return 0;
            case I_ENTER:
                *category = now;
                return 1;
            case I_HELP:
                show_help();
                draw_menu(now);
                break;
            case I_SETTINGS:
                show_settings();
                draw_menu(now);
                break;
            case I_INFO:
                show_info();
                draw_menu(now);
                break;
            case I_THEME:
                change_theme(1);
                show_as_page();
                break;
            case I_RIGHT:
            case I_SPACE:
                now = now == CATEGORIES - 1 ? 0 : now + 1;
                break;
            case I_LEFT:
                now = now == 0 ? CATEGORIES - 1 : now - 1;
                break;
            case I_DOWN:
                now = now >= CATEGORIES - COLUMNS ? now - (CATEGORIES - COLUMNS) : now + COLUMNS;
                break;
            case I_UP:
                now = now < COLUMNS ? now + (CATEGORIES - COLUMNS) : now - COLUMNS;
                break;
        }
        if (now != before) {
            draw_category(before, 0);
            draw_category(now, 1);
        }
    }
}

/* A headline in one or two lines, the second cut short if there is more */
static void draw_headline(unsigned char number) {
    unsigned char y = CONTENT_TOP + number * ITEM_HEIGHT + 2;
    unsigned char length;
    const char *rest;

    pf_set_font(font_small);
    rest = pf_wrap(line, sizeof line, headlines[number].title, TEXT_WIDTH);
    if (rest == 0 || *rest == 0) {
        pf_draw(MARGIN, y + 5, line);
        return;
    }
    pf_draw(MARGIN, y, line);
    rest = pf_wrap(line, sizeof line - 3, rest, TEXT_WIDTH);
    if (rest && *rest) {
        length = strlen(line);
        do {
            strcpy(line + length, "...");
        } while (pf_text_width(line) > TEXT_WIDTH && --length);
    }
    pf_draw(MARGIN, y + 11, line);
}

static void select_headline(unsigned char number) {
    char pages[24];
    char *end;

    show_as_list(number);
    put_part(line, headlines[number].date, 16);
    end = put_number(put(pages, "Page "), list_page);
    put_number(put(end, "/"), list_pages);
    status(line, pages);
}

/* Show a category's headlines, and the articles chosen from them */
static void browse(unsigned char category) {
    unsigned char i, selected = 0, load;
    unsigned page = 1;
    const char *error;

    for (;;) {
        show_as_list(NO_ITEM);
        clear_content();
        header("FujiNews", categories[category]);
        status("Fetching headlines...", 0);
        error = get_headlines(category, page);
        if (error) {
            status(error, "Press a key");
            get_input();
            return;
        }
        for (i = 0; i != headline_count; ++i)
            draw_headline(i);
        if (selected >= headline_count)
            selected = headline_count - 1;
        select_headline(selected);

        for (load = 0; !load; ) {
            switch (get_input()) {
                case I_QUIT:
                    return;
                case I_ENTER:
                    read_article(headlines[selected].id);
                    load = 1;
                    break;
                case I_THEME:
                    change_theme(1);
                    show_as_list(selected);
                    break;
                case I_DOWN:
                case I_SPACE:
                    if (++selected != headline_count) {
                        select_headline(selected);
                        break;
                    }
                    selected = 0;
                    /* fall through */
                case I_RIGHT:
                    page = page >= list_pages ? 1 : page + 1;
                    load = 1;
                    break;
                case I_UP:
                    if (selected--) {
                        select_headline(selected);
                        break;
                    }
                    selected = ITEMS - 1;
                    /* fall through */
                case I_LEFT:
                    page = page <= 1 ? list_pages : page - 1;
                    load = 1;
                    break;
            }
        }
    }
}

int main(void) {
    unsigned char category = 0;

    if (!news_init()) {
        write(STDOUT_FILENO, no_memory, sizeof no_memory - 1);
        return 1;
    }
    load_config();
    screen_on();
    while (choose_category(&category)) {
        browse(category);
        save_config();
    }
    save_config();
    screen_off();
    return 0;
}

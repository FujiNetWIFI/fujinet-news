#include "propfont.h"
#include "config.h"
#include "fonts.h"
#include "input.h"
#include "pages.h"
#include "reader.h"
#include "screen.h"

#define LEFT            (MARGIN + 6)

/* The makefiles define GIT_VERSION: the commit, with a * if there were changes since */

struct row {
    const char *name, *text;
};

static void rows(const struct row *row, unsigned char count, unsigned char y, int x) {
    for (; count; --count) {
        text(LEFT, y, font_bold, row->name);
        text(x, y, font_body, row->text);
        y += 18;
        ++row;
    }
}

static void start(const char *name) {
    show_as_page();
    clear_content();
    header(name, 0);
}

static void finish(void) {
    status("Press a key to continue", 0);
    get_input();
}

void show_help(void) {
    static const struct row help[] = {
        { "Arrow keys or joystick", "move, and turn pages" },
        { "RETURN or fire",         "open" },
        { "SPACE",                  "next headline or page" },
        { "ESC, or hold fire",      "go back" },
        { "SELECT",                 "change the colors" },
        { "S",                      "settings, from the menu" },
        { "I",                      "about FujiNews, from the menu" },
        { "H or HELP",              "this page, from the menu" }
    };

    start("Help");
    rows(help, sizeof help / sizeof help[0], 24, 156);
    finish();
}

void show_info(void) {
    static const struct row info[] = {
        { "Version",  VERSION ",  commit " GIT_VERSION },
        { "Text",     "propfont " PF_VERSION " by Noah Burney" },
        { "Fonts",    "Adobe Helvetica, Times, Schoolbook" },
        { "Original", "Mad Pascal client by bocianu" }
    };

    start("Info");
    rows(info, 2, 18, 76);
    text(76, 48, font_small, "github.com/nwah/propfont,  MIT License");
    rows(info + 2, 1, 66, 76);
    text(76, 78, font_small, "from the X Window System");
    rows(info + 3, 1, 96, 76);

    fill(0, 118, LINE_BYTES, 1, 0xFF);
    draw_logo(2, 130);
    text(136, 133, font_body, "All made possible by");
    fill(16, 146, 12, 16, 0xFF);
    pf_set_mode(PF_INVERT);
    text(142, 149, font_bold, "FujiNet.online");
    pf_set_mode(PF_COPY);
    finish();
}

/* The settings: a box for each value, and below them an article to try it on */
#define BOX_COLUMN      9
#define BOX_BYTES       16
#define BOX_HEIGHT      14
#define FONT_ROW        16
#define COLORS_ROW      32
#define RULE            50
#define SAMPLE_TOP      54

static const char sample[] =
    "Your news will look like this. The quick brown fox jumps over the lazy dog, while 64K "
    "of memory was \"more than enough\" in 1983.\n"
    "Pack my box with five dozen liquor jugs! How quickly daft jumping zebras vex: 0123456789, "
    "(50%) & $2,000.\n"
    "Sphinx of black quartz, judge my vow. A good typeface is easy to read for a whole page, "
    "so pick the one that you like best, and it will be used for every article from now on.";

static void draw_setting(unsigned char y, const char *value, unsigned char selected) {
    fill(BOX_COLUMN, y, BOX_BYTES, BOX_HEIGHT, selected ? 0xFF : 0);
    pf_set_mode(selected ? PF_INVERT : PF_COPY);
    text(BOX_COLUMN * 8 + 8, y + 2, font_bold, value);
    pf_set_mode(PF_COPY);
}

static void draw_settings(unsigned char row) {
    draw_setting(FONT_ROW, font_names[font], row == 0);
    draw_setting(COLORS_ROW, theme_names[theme], row != 0);
}

static void draw_sample(void) {
    fill(0, SAMPLE_TOP, LINE_BYTES, CONTENT_BOTTOM - SAMPLE_TOP, 0);
    text(MARGIN, SAMPLE_TOP, font_bold, "Atari Readers Get a Choice of Fonts");
    draw_body(sample, SAMPLE_TOP + 16);
}

void show_settings(void) {
    unsigned char row = 0;
    signed char step;

    start("Settings");
    status("UP, DOWN: choose    LEFT, RIGHT: change", "ESC done");
    text(LEFT, FONT_ROW + 2, font_bold, "Font");
    text(LEFT, COLORS_ROW + 2, font_bold, "Colors");
    fill(0, RULE, LINE_BYTES, 1, 0xFF);
    draw_settings(row);
    draw_sample();
    for (;;) {
        step = 1;
        switch (get_input()) {
            case I_QUIT:
            case I_ENTER:
                status("Saving...", 0);
                save_config();
                return;
            case I_UP:
            case I_DOWN:
                row ^= 1;
                draw_settings(row);
                continue;
            case I_THEME:
                change_theme(1);
                show_as_page();
                draw_settings(row);
                continue;
            case I_LEFT:
                step = -1;
                break;
            case I_RIGHT:
            case I_SPACE:
                break;
            default:
                continue;
        }
        if (row == 0) {
            change_font(step);
            draw_settings(row);
            draw_sample();
        } else {
            change_theme(step);
            show_as_page();
            draw_settings(row);
        }
    }
}

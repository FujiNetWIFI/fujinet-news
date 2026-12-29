#include "propfont.h"
#include "config.h"
#include "fonts.h"
#include "input.h"
#include "pages.h"
#include "reader.h"
#include "screen.h"

#define LEFT            (MARGIN + 6)

/* The box that calls out FujiNet.online, in bytes */
#define CALL_COLUMN     (134 / PIXELS)
#define CALL_BYTES      (98 / PIXELS)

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
    static const struct row help[] = { HELP_ROWS };

    start("Help");
    rows(help, sizeof help / sizeof help[0], 24, HELP_X);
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

#ifdef ORIGINAL_NOTE
    text(76, 108, font_small, ORIGINAL_NOTE);
#endif

    fill(0, 122, LINE_BYTES, 1, 1);
    draw_logo(16, 134);
    text(CALL_COLUMN * PIXELS, 137, font_body, "All made possible by");
    box(CALL_COLUMN, 150, CALL_BYTES, 16, "FujiNet.online", 1);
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
    "of memory was \"more than enough\" in 1983." NEWLINE
    "Pack my box with five dozen liquor jugs! How quickly daft jumping zebras vex: 0123456789, "
    "(50%) & $2,000." NEWLINE
    "Sphinx of black quartz, judge my vow. A good typeface is easy to read for a whole page, "
    "so pick the one that you like best.";

static void draw_settings(unsigned char row) {
    box(BOX_COLUMN, FONT_ROW, BOX_BYTES, BOX_HEIGHT, font_names[font], row == 0);
    box(BOX_COLUMN, COLORS_ROW, BOX_BYTES, BOX_HEIGHT, theme_names[theme], row != 0);
}

static void draw_sample(void) {
    fill(0, SAMPLE_TOP, LINE_BYTES, CONTENT_BOTTOM - SAMPLE_TOP, 0);
    text(MARGIN, SAMPLE_TOP, font_bold, "News Readers Get a Choice of Fonts");
    draw_body(sample, SAMPLE_TOP + 16);
}

void show_settings(void) {
    unsigned char row = 0;
    signed char step;

    start("Settings");
    status("UP, DOWN: choose    LEFT, RIGHT: change", "ESC done");
    text(LEFT, FONT_ROW + 2, font_bold, "Font");
    text(LEFT, COLORS_ROW + 2, font_bold, THEME_LABEL);
    fill(0, RULE, LINE_BYTES, 1, 1);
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

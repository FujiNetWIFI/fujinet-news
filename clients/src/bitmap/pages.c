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

static const struct row help[] = { HELP_ROWS };

void show_help(void) {
    start("Help");
    rows(help, sizeof help / sizeof help[0], 24, HELP_X);
    finish();
}

#if SERIF_FONTS
#define FONT_FAMILIES   "Adobe Helvetica, Times, Schoolbook"
#else
#define FONT_FAMILIES   "Adobe Helvetica"
#endif

static const struct row info[] = {
    { "Version",  VERSION ",  commit " GIT_VERSION },
    { "Text",     "propfont " PF_VERSION " by Noah Burney" },
    { "Fonts",    FONT_FAMILIES },
    { "Original", "Mad Pascal client by bocianu" }
};

/* One more row makes them closer together */
#ifdef SYSTEM
#define INFO_TOP        14
#define INFO_GAP        14
#define TEXT_Y          (INFO_TOP + 2 * INFO_GAP)
#else
#define INFO_TOP        18
#define INFO_GAP        18
#define TEXT_Y          (INFO_TOP + INFO_GAP)
#endif
#define NOTE_GAP        12
#define FONTS_Y         (TEXT_Y + NOTE_GAP + INFO_GAP)
#define ORIGINAL_Y      (FONTS_Y + NOTE_GAP + INFO_GAP)
#define INFO_X          76

void show_info(void) {
    start("Info");
    rows(info, 1, INFO_TOP, INFO_X);
#ifdef SYSTEM
    text(LEFT, INFO_TOP + INFO_GAP, font_bold, "System");
    text(INFO_X, INFO_TOP + INFO_GAP, font_body, SYSTEM);
#endif
    rows(info + 1, 1, TEXT_Y, INFO_X);
    text(INFO_X, TEXT_Y + NOTE_GAP, font_small, "github.com/nwah/propfont,  MIT License");
    rows(info + 2, 1, FONTS_Y, INFO_X);
    text(INFO_X, FONTS_Y + NOTE_GAP, font_small, "from the X Window System");
    rows(info + 3, 1, ORIGINAL_Y, INFO_X);
#ifdef ORIGINAL_NOTE
    text(INFO_X, ORIGINAL_Y + NOTE_GAP, font_small, ORIGINAL_NOTE);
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
    status("UP, DOWN: choose    LEFT, RIGHT: change", BACK_KEY " done");
    text(LEFT, FONT_ROW + 2, font_bold, "Font");
    text(LEFT, COLORS_ROW + 2, font_bold, THEME_LABEL);
    fill(0, RULE, LINE_BYTES, 1, 1);
    draw_settings(row);
    draw_sample();
    /* No continue in the switch: cmoc 0.1.97 leaves it out, and goes on with the next case */
    for (;;) {
        step = 0;
        switch (get_input()) {
            case I_QUIT:
            case I_ENTER:
                status("Saving...", 0);
                show_changes();
                save_config();
                return;
            case I_UP:
            case I_DOWN:
                row ^= 1;
                draw_settings(row);
                break;
            case I_THEME:
                change_theme(1);
                show_as_page();
                draw_settings(row);
                break;
            case I_LEFT:
                step = -1;
                break;
            case I_RIGHT:
            case I_SPACE:
                step = 1;
                break;
        }
        if (step != 0) {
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
}

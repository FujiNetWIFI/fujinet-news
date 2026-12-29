/* The client's opening: the logo in the menu grows until it fills the screen, stays there for a
   while with changing colors, and then comes so close that there is only one of its diamonds.
   That fades to the menu. All of it to a tune, and any key ends it.

   It needs 128K: the menu's screen and another one take turns, and the logo's tables are in the
   last two banks that BASIC doesn't use. Nothing here is needed afterwards, and HDB-DOS is not
   there for a while. */
#include <coco.h>
#include "gime.h"
#include "propfont.h"
#include "screen.h"

#define BACK            ((unsigned char *)0xA000)
#define TABLES          ((unsigned char *)0x8000)

/* See opening_data.asm */
struct frame {
    unsigned char top, lines, column, quads;
    unsigned step, x, y;
};
#define GROWING         20
#define DIVING          13
extern const struct frame frames[GROWING + DIVING];

/* The logo on the menu's screen */
#define LOGO_LINE       25
#define LOGO_COLUMN     4
#define SCREEN_LINE     80

/* In 1/60 seconds. The tune has four bars of 78, and then its last chord. */
#define FRAME_TIME      6
#define COLOR_TIME      13
#define DIVE            300
#define END             500
#define FADE_TIME       6

/* In zoom.asm */
void zoom(const struct frame *frame);
void unpack_logo(const unsigned char *from);
void copy_8k(const void *from, void *to);

/* In tune.asm */
void tune_start(void);
void tune_stop(void);
unsigned tune_clock(void);

#define WAVES           ((unsigned char *)0x0700)   /* over propfont's tables */
#define LEVELS          6

static unsigned char back;      /* the bank of the screen that doesn't show */

/* One arch up and one down, which is close to a sine */
static void make_waves(void) {
    unsigned char i = 0, level;
    unsigned char *wave;
    unsigned value, step;

    do {
        step = (i & 127) * (unsigned)(128 - (i & 127)) / 2;
        value = 42 * 256 + 128;
        wave = WAVES + i;
        for (level = LEVELS; level; --level) {
            *wave = value >> 8;
            if (i < 128)
                value += step;
            else
                value -= step;
            wave += 256;
        }
    } while (++i);
}

static void use_back(void) {
    BANK_A000 = back;
    BANK_C000 = back + 1;
}

/* Draw the next picture, and show it when its time comes. Returns 0 if there is a key. */
static unsigned char show_frame(const struct frame *frame, unsigned when) {
    use_back();
    zoom(frame);
    while (tune_clock() < when)
        ;
    VIDEO_START = START_OF(back);
    next_frame();
    back ^= SCREEN_BANK ^ SCREEN_2_BANK;
    return !key_is_down();
}

static unsigned char show_pictures(void) {
    const struct frame *frame = frames;
    const unsigned char *theme = theme_colors();
    unsigned char colors[COLORS];
    unsigned char i, turn;
    unsigned when = 0;

    for (i = GROWING; i; --i) {
        if (!show_frame(frame, when))
            return 0;
        ++frame;
        when += FRAME_TIME;
    }

    /* The three colors go around. They all can be seen on the paper. */
    colors[0] = theme[0];
    turn = 0;
    when = tune_clock();
    do {
        when += COLOR_TIME;
        while (tune_clock() < when) {
            next_frame();
            if (key_is_down())
                return 0;
        }
        turn = turn == 2 ? 0 : turn + 1;
        for (i = 0; i != 3; ++i)
            colors[1 + i] = theme[1 + (i + turn) % 3];
        next_frame();
        set_colors(colors);
    } while (when < DIVE || turn != 0);

    for (i = DIVING; i; --i) {
        if (!show_frame(frame, 0))
            return 0;
        ++frame;
    }
    return 1;
}

/* A color is RGBRGB, first the high bits. Move each part one step nearer to the other color's. */
static unsigned char nearer(unsigned char color, unsigned char other) {
    unsigned char bit, is, wanted;

    for (bit = 4; bit; bit >>= 1) {
        is = (color & bit ? 1 : 0) + (color & bit << 3 ? 2 : 0);
        wanted = (other & bit ? 1 : 0) + (other & bit << 3 ? 2 : 0);
        if (is < wanted)
            ++is;
        else if (is > wanted)
            --is;
        color &= ~(bit | bit << 3);
        if (is & 1)
            color |= bit;
        if (is & 2)
            color |= bit << 3;
    }
    return color;
}

void show_opening(void) {
    const unsigned char *theme = theme_colors();
    unsigned char colors[COLORS];
    unsigned char i, step, time;

    show_changes();
    run_fast();

    /* The menu is on both screens */
    BANK_A000 = SCREEN_BANK;
    BANK_8000 = SCREEN_2_BANK;
    copy_8k(BACK, TABLES);
    BANK_A000 = SCREEN_BANK + 1;
    BANK_8000 = SCREEN_2_BANK + 1;
    copy_8k(BACK, TABLES);

    BANK_A000 = SCREEN_BANK;
    BANK_8000 = LOGO_BANK;
    BANK_E000 = LOGO_BANK + 1;
    unpack_logo(BACK + LOGO_LINE * SCREEN_LINE + LOGO_COLUMN);
    make_waves();
    back = SCREEN_2_BANK;

    tune_start();
    show_pictures();

    /* Everything has the diamond's color while the menu comes back */
    for (i = 0; i != COLORS; ++i)
        colors[i] = theme[PICKED];
    next_frame();
    set_colors(colors);
    BANK_C000 = DISK_BASIC;
    BANK_E000 = SHADOW_BANK;
    changed(0, PF_SCREEN_HEIGHT);
    show_changes();             /* and the other banks */
    run_fast();
    VIDEO_START = START_OF(SCREEN_BANK);
    next_frame();
    for (step = 3; step; --step) {
        for (time = FADE_TIME; time; --time)
            next_frame();
        for (i = 0; i != COLORS; ++i)
            colors[i] = nearer(colors[i], theme[i]);
        set_colors(colors);
    }
    while (tune_clock() < END && !key_is_down())
        next_frame();
    tune_stop();
    pf_init((void *)SHADOW);    /* its tables again */
    pf_set_mode(PAGE_MODE);
    run_as_before();
}

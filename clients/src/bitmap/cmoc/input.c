#include <coco.h>
#include "input.h"
#include "screen.h"

/* The keyboard is read here, as BASIC's own routines are gone. A 0 in a column's bit selects it,
   and then the rows of its keys that are down are 0. */
#define ROWS            (*(unsigned char *)0xFF00)
#define COLUMNS         (*(unsigned char *)0xFF02)
#define BUTTONS         0x0F    /* the joysticks' share these rows, in all columns */

#define REPEAT_DELAY    30      /* frames before a key repeats */
#define REPEAT_RATE     8

struct key {
    unsigned char columns, row, input;
};

static const struct key keys[] = {
    { KEY_PROBE_ENTER, KEY_BIT_ENTER, I_ENTER },
    { KEY_PROBE_BREAK, KEY_BIT_BREAK, I_QUIT },
    { KEY_PROBE_Q, KEY_BIT_Q, I_QUIT },
    { KEY_PROBE_SPACE, KEY_BIT_SPACE, I_SPACE },
    { KEY_PROBE_UP, KEY_BIT_UP, I_UP },
    { KEY_PROBE_DOWN, KEY_BIT_DOWN, I_DOWN },
    { KEY_PROBE_LEFT, KEY_BIT_LEFT, I_LEFT },
    { KEY_PROBE_RIGHT, KEY_BIT_RIGHT, I_RIGHT },
    { KEY_PROBE_H, KEY_BIT_H, I_HELP },
    { KEY_PROBE_C, KEY_BIT_C, I_THEME },
    { KEY_PROBE_S, KEY_BIT_S, I_SETTINGS },
    { KEY_PROBE_I, KEY_BIT_I, I_INFO }
};
#define KEYS            (sizeof keys / sizeof keys[0])

static unsigned char held;      /* the last key, while it is down */
static unsigned char delay;

#ifndef OPENING                 /* else the opening has it too */
static void next_frame(void) {
    asm {
        lda     $FF02           clears the flag
@wait   lda     $FF03
        bpl     @wait
    }
}
#endif

static unsigned char read_key(void) {
    const struct key *key = keys;
    unsigned char i;

    COLUMNS = 0xFF;
    if ((ROWS & BUTTONS) != BUTTONS)
        return I_NONE;
    for (i = KEYS; i; --i) {
        COLUMNS = key->columns;
        if (!(ROWS & key->row))
            return key->input;
        ++key;
    }
    return I_NONE;
}

#ifdef OPENING
/* Is there a key down? get_input won't return this one. */
unsigned char key_is_down(void) {
    held = read_key();
    delay = REPEAT_DELAY;
    return held != I_NONE;
}
#endif

unsigned char get_input(void) {
    unsigned char now;

    show_changes();
    for (;;) {
        next_frame();
        now = read_key();
        if (now != held) {
            held = now;
            delay = REPEAT_DELAY;
            if (now != I_NONE)
                return now;
        } else if (now >= I_SPACE && now <= I_DOWN && --delay == 0) {
            delay = REPEAT_RATE;
            return now;
        }
    }
}

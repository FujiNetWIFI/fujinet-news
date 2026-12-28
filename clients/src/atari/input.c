#include <atari.h>
#include <peekpoke.h>
#include "input.h"

#define STICK0          632
#define STRIG0          644
#define HELPFG          732
#define CH              764
#define NO_KEY          0xFF
#define HELP_KEY        17

#define CONSOL          0xD01F
#define SELECT_BIT      2

#define REPEAT_DELAY    16      /* frames before the joystick or SELECT repeats */
#define LONG_PRESS      50      /* frames of fire that mean back */

/* Keyboard codes, without the bits for SHIFT and CTRL */
#define KEY_BITS        0x3F
#define K_PLUS          0x06
#define K_ASTERISK      0x07
#define K_RETURN        0x0C
#define K_MINUS         0x0E
#define K_EQUALS        0x0F
#define K_ESC           0x1C
#define K_SPACE         0x21
#define K_BACKSPACE     0x34
#define K_Q             0x2F
#define K_H             0x39
#define K_S             0x3E
#define K_I             0x0D

static unsigned char delay;

static unsigned char read_key(void) {
    unsigned char key = PEEK(CH);

    if (PEEK(HELPFG) == HELP_KEY) {
        POKE(HELPFG, 0);
        return I_HELP;
    }
    if (key == NO_KEY)
        return I_NONE;
    POKE(CH, NO_KEY);
    switch (key & KEY_BITS) {
        case K_ESC:
        case K_BACKSPACE:
        case K_Q:        return I_QUIT;
        case K_RETURN:   return I_ENTER;
        case K_SPACE:    return I_SPACE;
        case K_MINUS:    return I_UP;
        case K_EQUALS:   return I_DOWN;
        case K_PLUS:     return I_LEFT;
        case K_ASTERISK: return I_RIGHT;
        case K_H:        return I_HELP;
        case K_S:        return I_SETTINGS;
        case K_I:        return I_INFO;
    }
    return I_NONE;
}

static unsigned char read_stick(void) {
    unsigned char stick = ~PEEK(STICK0);

    if (stick & 1) return I_UP;
    if (stick & 2) return I_DOWN;
    if (stick & 4) return I_LEFT;
    if (stick & 8) return I_RIGHT;
    if (!(PEEK(CONSOL) & SELECT_BIT)) return I_THEME;
    return I_NONE;
}

unsigned char get_input(void) {
    unsigned char fire = 0;     /* frames it has been down */
    unsigned char result;

    for (;;) {
        waitvsync();
        result = read_key();
        if (result != I_NONE)
            return result;

        if (PEEK(STRIG0) == 0) {
            if (fire != 255)
                ++fire;
        } else if (fire) {
            return fire > LONG_PRESS ? I_QUIT : I_ENTER;
        }

        result = read_stick();
        if (result == I_NONE) {
            delay = 0;
        } else if (delay) {
            --delay;
        } else {
            delay = REPEAT_DELAY;
            return result;
        }
    }
}

#include <peekpoke.h>
#include "input.h"

#define KBD             0xC000
#define KBDSTRB         0xC010
#define KEY_DOWN        0x80

/* The II and II Plus have no up and down arrows, and no lowercase */
#define K_LEFT          0x08
#define K_DOWN          0x0A
#define K_UP            0x0B
#define K_RETURN        0x0D
#define K_RIGHT         0x15
#define K_ESC           0x1B
#define K_DELETE        0x7F
#define LOWERCASE       0x20

unsigned char get_input(void) {
    unsigned char key;

    for (;;) {
        do
            key = PEEK(KBD);
        while (!(key & KEY_DOWN));
        POKE(KBDSTRB, 0);
        key &= ~KEY_DOWN;
        if (key >= 'a' && key <= 'z')
            key -= LOWERCASE;
        switch (key) {
            case K_ESC:
            case K_DELETE:
            case 'Q':      return I_QUIT;
            case K_RETURN: return I_ENTER;
            case ' ':      return I_SPACE;
            case K_UP:
            case 'A':      return I_UP;
            case K_DOWN:
            case 'Z':      return I_DOWN;
            case K_LEFT:   return I_LEFT;
            case K_RIGHT:  return I_RIGHT;
            case 'H':
            case '?':      return I_HELP;
            case 'C':      return I_THEME;
            case 'S':      return I_SETTINGS;
            case 'I':      return I_INFO;
        }
    }
}

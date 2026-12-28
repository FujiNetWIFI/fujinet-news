/* Keyboard, joystick 0 and the SELECT key */
#ifndef INPUT_H
#define INPUT_H

enum input {
    I_NONE, I_QUIT, I_ENTER, I_SPACE, I_LEFT, I_RIGHT, I_UP, I_DOWN, I_HELP, I_THEME,
    I_SETTINGS, I_INFO
};

/* Wait for something to happen */
unsigned char get_input(void);

#endif

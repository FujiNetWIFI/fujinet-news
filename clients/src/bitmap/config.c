#include "fujinet-fuji.h"
#include "config.h"
#include "fonts.h"
#include "screen.h"

/* The same key as the Mad Pascal client had. That one only has the theme in it. */
#define CREATOR_ID      0xB0C1
#define APP_ID          0x02
#define CONFIG_KEY      0xC0
#define KEY_SIZE        2

unsigned char theme, font;
static unsigned char saved_theme, saved_font;
static unsigned char key[MAX_APPKEY_LEN + 2];

void load_config(void) {
    uint16_t count = 0;

    fuji_set_appkey_details(CREATOR_ID, APP_ID, DEFAULT);
    if (fuji_read_appkey(CONFIG_KEY, &count, key)) {
        if (count >= 1 && key[0] < THEMES)
            theme = saved_theme = key[0];
        if (count >= KEY_SIZE && key[1] < FONTS)
            font = saved_font = key[1];
    }
    set_theme(theme);
    set_body_font(font);
}

static unsigned char change(unsigned char value, signed char step, unsigned char count) {
    value += step;
    if (value == count)
        return 0;
    return value > count ? count - 1 : value;
}

void change_theme(signed char step) {
    theme = change(theme, step, THEMES);
    set_theme(theme);
}

void change_font(signed char step) {
    font = change(font, step, FONTS);
    set_body_font(font);
}

void save_config(void) {
    if (theme == saved_theme && font == saved_font)
        return;
    /* If this fails, don't make the user wait for it again */
    saved_theme = theme;
    saved_font = font;
    key[0] = theme;
    key[1] = font;
    fuji_set_appkey_details(CREATOR_ID, APP_ID, DEFAULT);
    fuji_write_appkey(CONFIG_KEY, KEY_SIZE, key);
}

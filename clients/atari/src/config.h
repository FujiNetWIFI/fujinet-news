/* The color theme and the font, which the FujiNet remembers in an app key */
#ifndef CONFIG_H
#define CONFIG_H

/* These say what is in use, and change it by one, up or down */
extern unsigned char theme, font;
void change_theme(signed char step);
void change_font(signed char step);

void load_config(void);
/* Write them if they changed. This can take a while. */
void save_config(void);

#endif

/* The screen: GRAPHICS 8 with its own display list, in nine zones that have their own colors:
   a bar on top, seven of 24 lines, and a bar at the bottom. */
#ifndef SCREEN_H
#define SCREEN_H

#define WIDTH           320
#define LINE_BYTES      40
#define MARGIN          6       /* left and right of all text */
#define TEXT_WIDTH      (WIDTH - 2 * MARGIN)

#define BAR_HEIGHT      12
#define ITEMS           7
#define ITEM_HEIGHT     24
#define CONTENT_TOP     BAR_HEIGHT
#define CONTENT_BOTTOM  (CONTENT_TOP + ITEMS * ITEM_HEIGHT)
#define STATUS_TOP      CONTENT_BOTTOM

#define NO_ITEM         0xFF
#define THEMES          5

/* in data.s */
extern const unsigned char font_body[], font_bold[], font_small[], font_times[],
                           font_schoolbook[], logo_chars[];

/* in irq.s */
extern unsigned char spinning;

void screen_on(void);
void screen_off(void);

extern const char *const theme_names[THEMES];
void set_theme(unsigned char number);
/* Color the content as items of a list, one of them highlighted, or as a page (NO_ITEM) */
void show_as_list(unsigned char selected);
void show_as_page(void);

void clear_content(void);
/* Set lines of the screen, from byte column to column + bytes */
void fill(unsigned char column, unsigned char top, unsigned char bytes, unsigned char lines,
          unsigned char value);
/* The bars: a new text on the left, and one on the right (0: none) */
void header(const char *left, const char *right);
void status(const char *left, const char *right);
void text(int x, unsigned char y, const void *font, const char *string);
void draw_logo(unsigned char column, unsigned char top);

#endif

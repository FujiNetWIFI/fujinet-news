/* The GIME's registers, and what screen.c and opening.c share */
#ifndef GIME_H
#define GIME_H

#include "banks.h"

#define REGISTER(at)    (*(unsigned char *)(at))
#define INIT0           REGISTER(0xFF90)
#define VIDEO_MODE      REGISTER(0xFF98)
#define VIDEO_SIZE      REGISTER(0xFF99)
#define BORDER          REGISTER(0xFF9A)
#define VERTICAL_SCROLL REGISTER(0xFF9C)
#define VIDEO_START     (*(unsigned *)0xFF9D)       /* in RAM, divided by 8 */
#define HORIZONTAL      REGISTER(0xFF9F)
#define BANK_8000       REGISTER(0xFFA4)
#define BANK_A000       REGISTER(0xFFA5)
#define BANK_C000       REGISTER(0xFFA6)
#define BANK_E000       REGISTER(0xFFA7)
#define PALETTE         ((unsigned char *)0xFFB0)

/* The banks that BASIC has there */
#define EXTENDED_BASIC  0x3C
#define COLOR_BASIC     0x3D
#define DISK_BASIC      0x3E
#define SUPER_BASIC     0x3F

/* What propfont draws in */
#define SHADOW          ((unsigned char *)0xE000)

#define START_OF(bank)  ((bank) * (unsigned)0x400)

/* Paper, the two extra colors, and ink */
#define COLORS          4
#define PICKED          1       /* what is selected, and the logo's diamonds */
#define SOFT            2       /* the bars, lines, and the logo's lines */

const unsigned char *theme_colors(void);
void set_colors(const unsigned char *colors);
void next_frame(void);

/* At 1.79 MHz, and as it was before: HDB-DOS may count on that */
void run_fast(void);
void run_as_before(void);

#endif

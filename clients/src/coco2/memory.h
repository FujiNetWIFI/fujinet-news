/* The 32K of RAM behind the ROMs. The screen and the news are there, and the ROMs only come back
   while HDB-DOS talks to the FujiNet. */
#ifndef MEMORY_H
#define MEMORY_H

/* HDB-DOS can also be in this RAM, from $C000 to $DFFF, if it was loaded from a tape or disk */
#define NEWS            ((char *)0x8000)
#define NEWS_SIZE       0x2000
#define SCREEN          0xE000

/* The first also turns off interrupts, which need the ROMs. Call it once, before using the RAM. */
void roms_off(void);
void roms_on(void);

#endif

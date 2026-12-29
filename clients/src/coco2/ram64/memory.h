/* With 64K, there are 32K of RAM behind the ROMs. The screen and the news are there, and the ROMs only come back
   while HDB-DOS talks to the FujiNet. */
#ifndef MEMORY_H
#define MEMORY_H

/* HDB-DOS can also be in this RAM, from $C000 to $DFFF, if it was loaded from a tape or disk */
#define NEWS            ((char *)0x8000)
#define NEWS_SIZE       0x2000
#define SCREEN          0xE000
#define RAM             "64K"

/* The FujiNet can't write there directly */
int read_news(const char *url, unsigned char *to, unsigned size);
#define READ_NEWS       read_news

/* Turn the ROMs off, and interrupts, which need them; and the ROMs on again */
void take_memory(void);
void give_memory_back(void);

#endif

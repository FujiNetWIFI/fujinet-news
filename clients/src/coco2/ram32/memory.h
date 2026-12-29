/* With 32K, everything is below the ROMs: the screen where BASIC's disk buffers were, then the
   program, the news, and the stack. */
#ifndef MEMORY_H
#define MEMORY_H

#define SCREEN          0x0600
#define NEWS            ((char *)0x6C80)            /* the makefile has this too: NEWS32_END */
#define NEWS_SIZE       (0x7D80 - 0x6C80)           /* the stack takes 366 bytes of the rest */
#define RAM             "32K"
#define READ_NEWS       network_read

/* No Times and Schoolbook, which would take 2.4K from the news */
#define FEW_FONTS

/* Turn off interrupts. Nothing else is in the way. */
void take_memory(void);
#define give_memory_back()

#endif

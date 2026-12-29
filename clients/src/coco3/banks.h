/* The banks of 8K, of 512K, that the client takes. A CoCo 3 with 128K has $30 to $3F. */
#ifndef BANKS_H
#define BANKS_H

#define NEWS_BANK       0x31    /* at $8000 */
#define SHADOW_BANK     0x30    /* at $E000 */
#define SCREEN_BANK     0x32    /* and the next: at $8000 while it is written */

#endif

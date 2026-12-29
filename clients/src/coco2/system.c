#include "platform.h"

/* The version in Color BASIC's greeting, "COLOR BASIC 1.3". It is the only sign of which machine
   this is: 1.0 and 1.1 came in the CoCo 1, and 1.3 in the CoCo 2. Both had 1.2. */
#define MINOR_VERSION   (*(char *)0xA155)

static char name[] = "CoCo 1, " RAM " RAM, BASIC 1.0";
#define MODEL           5
#define VERSION_END     25

/* While the ROMs are on */
void find_system(void) {
    name[VERSION_END] = MINOR_VERSION;
    if (MINOR_VERSION >= '2')
        name[MODEL] = '2';
}

const char *system_name(void) {
    return name;
}

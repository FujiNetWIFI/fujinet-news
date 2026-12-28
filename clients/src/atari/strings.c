#include <stdlib.h>
#include <string.h>
#include "strings.h"

char *put_part(char *to, const char *from, unsigned char most) {
    for (; *from && most; --most)
        *to++ = *from++;
    *to = 0;
    return to;
}

char *put(char *to, const char *from) {
    return put_part(to, from, 255);
}

char *put_number(char *to, unsigned number) {
    utoa(number, to, 10);
    return to + strlen(to);
}

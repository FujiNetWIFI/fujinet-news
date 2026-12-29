/* Making strings without printf, which would take 2K. Each returns the new end. */
#ifndef STRINGS_H
#define STRINGS_H

char *put(char *to, const char *from);
char *put_part(char *to, const char *from, unsigned char most);
char *put_number(char *to, unsigned number);

#endif

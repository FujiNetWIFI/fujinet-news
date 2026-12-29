#include "memory.h"

void take_memory(void) {
    asm { orcc #$50 }
}

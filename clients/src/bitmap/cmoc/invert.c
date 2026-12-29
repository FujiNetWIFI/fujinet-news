#include "propfont.h"
#include "invert.h"
#include "screen.h"

void invert_lines(unsigned char top, unsigned char lines) {
    unsigned char *line = pf_line(top);
    unsigned words = lines * (unsigned)(LINE_BYTES / 2);

    changed(top, lines);
    asm {
        pshs    y
        ldx     :line
        ldy     :words
@next   ldd     ,x
        coma
        comb
        std     ,x++
        leay    -1,y
        bne     @next
        puls    y
    }
}

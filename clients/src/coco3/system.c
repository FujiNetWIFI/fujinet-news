#include "banks.h"
#include "platform.h"

/* A CoCo 3 with less memory than a bank's number asks for gives one that it has, leaving out the
   number's high bits. So is this bank the news's? It leaves both as they were.
   In assembly, as cmoc doesn't read back what it has just written. */
static unsigned char is_news(unsigned char bank) {
    unsigned char news = NEWS_BANK, same = 0;

    asm {
        ldb     $8000           first byte of the news
        pshs    b
        lda     :bank
        sta     $FFA4
        ldb     $8000           and of the other bank
        pshs    b
        ldb     1,s
        comb                    change that one
        stb     $8000
        lda     :news
        sta     $FFA4
        cmpb    $8000           did the news change?
        bne     @other
        inc     :same
@other  lda     :bank
        sta     $FFA4
        puls    b
        stb     $8000
        lda     :news
        sta     $FFA4
        puls    b
        stb     $8000
    }
    return same;
}

const char *system_name(void) {
    if (is_news(NEWS_BANK ^ 0x20))
        return "CoCo 3, 128K RAM";
    if (is_news(NEWS_BANK ^ 0x40))
        return "CoCo 3, 512K RAM";
    if (is_news(NEWS_BANK ^ 0x80))
        return "CoCo 3, 1M RAM";
    return "CoCo 3, 2M RAM";
}

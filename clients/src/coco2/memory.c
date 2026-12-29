#include <coco.h>
#include "fujinet-network.h"
#include "memory.h"
#include "platform.h"

/* Writing anything to $FFDE turns the ROMs on, and to $FFDF, off */

/* HDB-DOS has the addresses of its two routines here, and fujinet-lib calls them through these.
   With the ROMs off this is RAM. */
#define HDB_READ        (*(void **)0xD93F)
#define HDB_WRITE       (*(void **)0xD941)

/* The FujiNet's data goes through here, as HDB-DOS can't write to RAM from $8000 up */
#define TRANSFER_SIZE   2048
static unsigned char transfer[TRANSFER_SIZE];

/* Call HDB-DOS with the ROMs on, and return its flags */
static asm void rom_read(void) {
    asm {
        sta     $FFDE
        jsr     [$D93F]
        pshs    cc
        sta     $FFDF
        puls    cc,pc
    }
}

static asm void rom_write(void) {
    asm {
        sta     $FFDE
        jsr     [$D941]
        pshs    cc
        sta     $FFDF
        puls    cc,pc
    }
}

/* In assembly, as cmoc doesn't read back what it has just written */
void roms_off(void) {
    unsigned char had_roms = 0;

    asm {
        orcc    #$50
        ldb     $8000
        comb
        stb     $8000
        cmpb    $8000
        beq     @ram
        inc     :had_roms
@ram    sta     $FFDF
    }
    if (had_roms) {             /* else HDB-DOS is in this RAM too, and can be called there */
        HDB_READ = (void *)rom_read;
        HDB_WRITE = (void *)rom_write;
    }
}

void roms_on(void) {
    asm { sta $FFDE }
}

int read_news(const char *url, unsigned char *to, unsigned size) {
    unsigned total = 0, part;
    int got;

    while (total != size) {
        part = size - total;
        if (part > TRANSFER_SIZE)
            part = TRANSFER_SIZE;
        got = network_read(url, transfer, part);
        if (got < 0)
            return got;
        memcpy(to + total, transfer, got);
        total += got;
        if (got != part)
            break;
    }
    return total;
}

#include <cmoc.h>
#include <coco.h>

/// @brief Invokes the CoCo BASIC RUNM command from machine code.
/// Builds the "M\"FILE" command in the low-memory direct-mode buffer at
/// $02DD and points CHARAD there before jumping into BASIC's RUNM routine.
/// Because the command state lives in low memory, the loaded binary may
/// overlap the old BASIC program area without corrupting the running load.
void runm(const char *filename)
{
    *((uint16_t *)0x2dd) = 0x4D22;   // 'M' '"'
    strcpy(0x2df, filename);
    *((uint16_t *)0xa6) = 0x2dd;     // CHARAD

    asm
    {
        ldd     #$4D1C
        jmp     $AE75
    }
}

/// @brief Says if there is RAM behind the ROMs, from $8000 on, as there is in a CoCo 1 or 2 with 64K.
/// A machine with less can have nothing there, or see its lower RAM again.
/// In assembly, as cmoc doesn't read back what it has just written.
BOOL has64K(void)
{
    byte good = 0;

    asm
    {
        orcc    #$50
        ldb     $8000           are the ROMs on?
        comb
        stb     $8000
        cmpb    $8000
        pshs    cc              Z: no, that is RAM
        comb
        stb     $8000
        sta     $FFDF           all RAM

        lda     $7000
        ldb     $F000
        pshs    b
        tfr     a,b
        comb
        stb     $F000
        cmpb    $F000
        bne     @no
        cmpa    $7000
        bne     @no
        inc     :good
@no     puls    b
        stb     $F000

        puls    cc
        beq     @ram
        sta     $FFDE           the ROMs again
@ram    andcc   #$AF
    }
    return good;
}

int main(void)
{
    initCoCoSupport();
    width(32);
    cls(1);
    printf("LOADING FUJINET NEWS...");

    // Proportional fonts for the CoCo 3, and for the others if they have 64K. Else the text client.
    if (isCoCo3)
        runm("NEWS3");
    else if (has64K())
        runm("NEWS2");
    else
        runm("NEWS");

    return 0;
}

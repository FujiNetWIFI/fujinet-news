; The hi-res screen: turning it on and off, and swapping black and white

        .export _hires_on, _hires_off, _invert_lines
        .import popa, _pf_line, HOME
        .importzp ptr1

STORE80_OFF     = $C000         ; written: these three are for the IIe and later. The older
COL80_OFF       = $C00C         ; ones have only the keyboard here, which doesn't mind.
TEXT_OFF        = $C050
TEXT_ON         = $C051
MIXED_OFF       = $C052
PAGE2_OFF       = $C054
HIRES_OFF       = $C056
HIRES_ON        = $C057
DHIRES_OFF      = $C05F

LINE            = 40
ALL_PIXELS      = $7F

        .bss
top:    .res 1
count:  .res 1

        .code
_hires_on:
        sta     STORE80_OFF
        sta     COL80_OFF
        bit     DHIRES_OFF
        bit     PAGE2_OFF
        bit     MIXED_OFF
        bit     HIRES_ON
        bit     TEXT_OFF
        rts

_hires_off:
        bit     TEXT_ON
        bit     HIRES_OFF
        jmp     HOME

; void __fastcall__ invert_lines(unsigned char top, unsigned char lines)
_invert_lines:
        sta     count
        jsr     popa
        sta     top
@line:  lda     top
        jsr     _pf_line
        sta     ptr1
        stx     ptr1+1
        ldy     #LINE-1
@byte:  lda     (ptr1),y
        eor     #ALL_PIXELS
        sta     (ptr1),y
        dey
        bpl     @byte
        inc     top
        dec     count
        bne     @line
        rts

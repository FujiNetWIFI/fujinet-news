; Goes in front of the program, and runs before the rest loads: turns off BASIC on an XL or
; XE that was started without OPTION. The program and its bitmap need the memory under it.
; This is a whole load file by itself, with its own headers.

        .include "atari.inc"

ORIGIN          = $2E00
BASIC_OFF       = $02           ; in PORTB
XL_OS           = $FCD8         ; $A2 on the 400 and 800, whose PORTB is joysticks 2 and 3
OLD_OS          = $A2
RAM_END         = $C0

        .word   $FFFF, ORIGIN, end - 1
        .org    ORIGIN
start:  lda     XL_OS
        cmp     #OLD_OS
        beq     done
        lda     PORTB
        and     #BASIC_OFF
        bne     done            ; it is off
        lda     PORTB
        ora     #BASIC_OFF
        sta     PORTB
        lda     #1
        sta     BASICF          ; stay off after RESET
        lda     $A000           ; RAM there now? A cartridge would still be in the way
        eor     #$FF
        sta     $A000
        cmp     $A000
        bne     done
        lda     #RAM_END
        sta     RAMTOP
        sta     RAMSIZ
        ldx     #0              ; open the screen again, at the top
        lda     #CLOSE
        sta     ICCOM
        jsr     CIOV
        ldx     #0
        lda     #OPEN
        sta     ICCOM
        lda     #OPNIN | OPNOT
        sta     ICAX1
        stx     ICAX2
        lda     #<device
        sta     ICBAL
        lda     #>device
        sta     ICBAH
        jmp     CIOV
done:   rts
device: .byte   "E:", $9B
end:
        .reloc
        .word   INITAD, INITAD + 1, ORIGIN

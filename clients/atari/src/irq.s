; Colors for each zone of the screen, and the spinner.
;
; The display list asks for an interrupt at the end of every zone but the last. The colors
; go straight to the hardware, because the OS doesn't copy its shadow registers while SIO
; is busy, and that is when the spinner is on.

        .include "atari.inc"

        .export _irq_on, _irq_off
        .export _zone_bg, _zone_fg, _border, _spinning, _spinner_at

ZONES           = 9
SPIN_ROWS       = 7
SPIN_FRAMES     = 8
LINE            = 40

        .bss
_zone_bg:       .res ZONES
_zone_fg:       .res ZONES
_border:        .res 1
_spinning:      .res 1          ; not 0: draw the spinner
_spinner_at:    .res 2          ; its address on the screen
zone:           .res 1
ticks:          .res 1
old_dli:        .res 2

        .rodata
spinner:                        ; a dot with a tail, going around
        .byte $18,$18,$00,$00,$00,$00,$00
        .byte $0C,$1E,$06,$00,$00,$00,$00
        .byte $00,$06,$07,$03,$00,$00,$00
        .byte $00,$00,$03,$07,$06,$00,$00
        .byte $00,$00,$00,$00,$1C,$18,$00
        .byte $00,$00,$00,$60,$78,$30,$00
        .byte $00,$00,$C0,$E0,$60,$00,$00
        .byte $00,$60,$E0,$C0,$00,$00,$00
frames: .repeat SPIN_FRAMES, i
        .byte i * SPIN_ROWS
        .endrepeat

        .code
; void irq_on(void): start, once the display list is on
_irq_on:
        lda     VVBLKI
        sta     old_vbi
        lda     VVBLKI+1
        sta     old_vbi+1
        lda     VDSLST
        sta     old_dli
        lda     VDSLST+1
        sta     old_dli+1
        lda     #<dli
        sta     VDSLST
        lda     #>dli
        sta     VDSLST+1
        ldy     #<vbi
        ldx     #>vbi
        lda     #6              ; SETVBV: the immediate vector
        jsr     SETVBV
        lda     #$C0
        sta     NMIEN
        rts

; void irq_off(void)
_irq_off:
        lda     #$40
        sta     NMIEN
        ldy     old_vbi
        ldx     old_vbi+1
        lda     #6
        jsr     SETVBV
        lda     old_dli
        sta     VDSLST
        lda     old_dli+1
        sta     VDSLST+1
        rts

dli:    pha
        txa
        pha
        tya
        pha
        inc     zone
        ldx     zone
        lda     _zone_fg,x
        ldy     _zone_bg,x
        sta     WSYNC
        sty     COLPF2
        sta     COLPF1
        pla
        tay
        pla
        tax
        pla
        rti

vbi:    lda     #0
        sta     zone
        sta     ATRACT          ; it would only change the first zone
        lda     _zone_bg
        sta     COLOR2
        sta     COLPF2
        lda     _zone_fg
        sta     COLOR1
        sta     COLPF1
        lda     _border
        sta     COLOR4
        sta     COLBK

        lda     _spinning
        beq     @done
        lda     _spinner_at
        sta     @to
        lda     _spinner_at+1
        sta     @to+1
        inc     ticks
        lda     ticks
        lsr     a
        lsr     a
        and     #SPIN_FRAMES-1
        tax
        lda     frames,x
        tax
        ldy     #0
@row:   lda     spinner,x
@to     = *+1
        sta     $FFFF,y
        inx
        tya
        clc
        adc     #LINE
        tay
        cpy     #LINE*SPIN_ROWS & $FF
        bne     @row
@done:
old_vbi = *+1
        jmp     $FFFF           ; irq_on sets this

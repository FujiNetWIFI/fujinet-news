* The opening's tune: three voices with soft waves that fade out, played by an interrupt, so it
* goes on while the pictures are drawn. The GIME's timer gives 4474 interrupts a second (4469
* with the GIME of 1987, which counts one less), and each takes a third of the time at 1.79 MHz.

* The waves, a page each: silence and then louder. opening.c makes them.
SILENT  EQU     $07
LOUD    EQU     $0C

TIMER   EQU     798
TICK    EQU     75              samples in 1/60 second

* How long a note stays as loud as it is, in ticks
BASS    EQU     20
HIGH    EQU     9

        EXPORT  _tune_start
        EXPORT  _tune_stop
        EXPORT  _tune_clock

* The numbers in the instructions are the voices' variables: that is quicker
VOICE   MACRO
phase\1 ldd     #0
pitch\1 addd    #0
        std     >phase\1+1
        sta     >wave\1+2
        ENDM

FADE    MACRO
        dec     >hold\1
        bne     faded\1
        lda     #\2
        sta     >hold\1
        lda     >wave\1+1
        cmpa    #SILENT
        beq     faded\1
        dec     >wave\1+1
faded\1 EQU     *
        ENDM

START   MACRO
        ldd     ,x++
        std     >pitch\1+1
        lda     #\2
        sta     >hold\1
        lda     #LOUD
        sta     >wave\1+1
        ENDM

        SECTION code
sample  std     >oldd+1
        lda     >$FF93          I have seen the interrupt
        VOICE   1
        VOICE   2
        VOICE   3
wave1   lda     >SILENT*256
wave2   adda    >SILENT*256
wave3   adda    >SILENT*256
        anda    #$FC
        ora     #2              the serial port's output, which must not change
        sta     >$FF20
        dec     >samples
        beq     tick
oldd    ldd     #0
        rti

tick    lda     #TICK
        sta     >samples
        stx     >oldx+1
        ldx     >clock
        leax    1,x
        stx     >clock
        FADE    1,BASS
        FADE    2,HIGH
        FADE    3,HIGH
        dec     >wait
        bne     oldx
        ldx     >next
notes   lda     ,x+
        bmi     rest
        cmpa    #2
        blo     first
        beq     second
        START   3,HIGH
        bra     notes
first   START   1,BASS
        bra     notes
second  START   2,HIGH
        bra     notes
rest    anda    #$7F
        bne     more
        inca                    the end: come back to it
        leax    -1,x
more    sta     >wait
        stx     >next
oldx    ldx     #0
        jmp     >oldd

* void tune_start(void)
_tune_start EQU *
        ldd     #0
        std     >clock
        std     >pitch1+1
        std     >pitch2+1
        std     >pitch3+1
        lda     #SILENT
        sta     >wave1+1
        sta     >wave2+1
        sta     >wave3+1
        lda     #1
        sta     >wait
        sta     >hold1
        sta     >hold2
        sta     >hold3
        lda     #TICK
        sta     >samples
        ldx     #tune
        stx     >next

        lda     $FF01           the sound comes from the DAC
        sta     >pia1
        anda    #$F7
        sta     $FF01
        lda     $FF03
        sta     >pia3
        anda    #$F7
        sta     $FF03
        lda     $FF23           and is on, and the cartridge can't interrupt
        sta     >pia23
        anda    #$FE
        ora     #$08
        sta     $FF23
        lda     #2              no click: go slowly to the middle
@up     sta     $FF20
        bsr     pause
        adda    #4
        cmpa    #$7E
        bls     @up

        ldx     $010F           BASIC's jump for this interrupt
        stx     >jump
        lda     $0111
        sta     >jump+2
        lda     #$7E
        sta     $010F
        ldx     #sample
        stx     $0110
        lda     #$20            the timer counts at 3.58 MHz
        sta     $FF91
        sta     $FF93           and interrupts
        ldd     #TIMER
        stb     $FF95
        sta     $FF94           this starts it
        lda     $FF93
        lda     #$5C            as in screen.c, and FIRQ on
        sta     $FF90
        andcc   #$BF
        rts

* void tune_stop(void)
_tune_stop EQU  *
        orcc    #$50
        lda     #$4C
        sta     $FF90
        clr     $FF93
        lda     $FF93
        clr     $FF91
        ldx     >jump
        stx     $010F
        lda     >jump+2
        sta     $0111
        lda     #$7E
@down   sta     $FF20
        bsr     pause
        suba    #4
        cmpa    #2
        bhi     @down
        sta     $FF20
        lda     >pia1
        sta     $FF01
        lda     >pia3
        sta     $FF03
        lda     >pia23
        sta     $FF23
        rts

pause   ldb     #60
@wait   decb
        bne     @wait
        rts

* unsigned tune_clock(void): in 1/60 seconds
_tune_clock EQU *
        ldd     >clock
        rts
        ENDSECTION

* A wave goes around in 65536. This is how far it gets in a sample: Hz * 65536 / 4474.
D2      EQU     1075
E2      EQU     1207
F2      EQU     1279
G2      EQU     1435
C3      EQU     1916
F3      EQU     2558
G3      EQU     2871
A3      EQU     3222
B3      EQU     3617
C4      EQU     3832
D4      EQU     4301
E4      EQU     4828
G4      EQU     5741
A4      EQU     6445
B4      EQU     7234
C5      EQU     7664
D5      EQU     8602
E5      EQU     9656

NOTE    MACRO
        FCB     \1
        FDB     \2
        ENDM
REST    MACRO
        FCB     $80+\1
        ENDM
* A bass note, and six more on top that go up and down
BAR     MACRO
        NOTE    1,\1
        NOTE    2,\2
        REST    13
        NOTE    3,\3
        REST    13
        NOTE    2,\4
        REST    13
        NOTE    3,\5
        REST    13
        NOTE    2,\6
        REST    13
        NOTE    3,\7
        REST    13
        ENDM

        SECTION rodata
tune    EQU     *
        BAR     F2,A3,C4,E4,A4,E4,C4
        BAR     E2,G3,B3,D4,G4,D4,B3
        BAR     D2,F3,A3,C4,E4,C4,A3
        BAR     G2,F3,B3,D4,A4,D5,B4
        NOTE    1,C3
        NOTE    2,E4
        REST    10
        NOTE    3,G4
        REST    10
        NOTE    2,B4
        REST    10
        NOTE    3,E5
        REST    30
        NOTE    2,C5
        REST    0
        ENDSECTION

        SECTION bss
clock   RMB     2
next    RMB     2
samples RMB     1
wait    RMB     1
hold1   RMB     1
hold2   RMB     1
hold3   RMB     1
pia1    RMB     1
pia3    RMB     1
pia23   RMB     1
jump    RMB     3
        ENDSECTION

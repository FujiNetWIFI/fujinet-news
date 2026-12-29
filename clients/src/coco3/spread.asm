* From the shadow, with 8 pixels in a byte, to the screen, with 4

        EXPORT  _spread
        EXPORT  _tint
        EXPORT  _and_bytes

HALF    MACRO
        lda     ,u+
        ldb     a,x
        stb     ,y++
        ENDM

HALVES  MACRO
        HALF
        HALF
        HALF
        HALF
        HALF
        HALF
        HALF
        HALF
        HALF
        HALF
        ENDM

* What the 16 values of four bits become
SIXTEEN MACRO
        FCB     $00,$03,$0C,$0F,$30,$33,$3C,$3F,$C0,$C3,$CC,$CF,$F0,$F3,$FC,$FF
        ENDM

        SECTION code
* void spread(const unsigned char *from, unsigned char *to)
* Copy a line of 40 bytes to one of 80: every bit becomes two. First what the left four bits of
* each byte become, and then the right four. 36 cycles for a byte.
_spread EQU     *
        ldd     2,s
        ldx     4,s
        pshs    y,u
        tfr     x,y
        tfr     d,u
        ldx     #left+128       offsets are signed: from the middle they reach all of a table
        HALVES
        HALVES
        HALVES
        HALVES
        leau    -40,u
        leay    -79,y
        ldx     #right+128
        HALVES
        HALVES
        HALVES
        HALVES
        puls    y,u,pc

* void tint(unsigned char *at, unsigned char words, unsigned char mask)
* Take a bit from the pixels that are 3, with $55 in the mask to make them 1, or $AA for 2
_tint   EQU     *
        ldx     2,s
        ldb     5,s
        lda     7,s
        pshs    d
        ldd     ,x
@next   anda    ,s
        andb    ,s
        std     ,x++
        ldd     ,x
        dec     1,s
        bne     @next
        puls    d,pc

* void and_bytes(unsigned char *at, const unsigned char *mask, unsigned char count)
_and_bytes EQU  *
        ldx     2,s
        ldb     7,s
        pshs    u
        ldu     6,s
@next   lda     ,u+
        anda    ,x
        sta     ,x+
        decb
        bne     @next
        puls    u,pc
        ENDSECTION

* For each byte from $80 to $FF, and then from 0 to $7F
        SECTION rodata
left    FILL    $C0,16
        FILL    $C3,16
        FILL    $CC,16
        FILL    $CF,16
        FILL    $F0,16
        FILL    $F3,16
        FILL    $FC,16
        FILL    $FF,16
        FILL    $00,16
        FILL    $03,16
        FILL    $0C,16
        FILL    $0F,16
        FILL    $30,16
        FILL    $33,16
        FILL    $3C,16
        FILL    $3F,16
right   SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        SIXTEEN
        ENDSECTION

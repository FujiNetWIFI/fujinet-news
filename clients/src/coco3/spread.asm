* void spread(const unsigned char *from, unsigned char *to)
* Copy a line of 40 bytes with 8 pixels each to one of 80 bytes with 4 pixels each: every bit
* becomes two. Interrupts must be off, as S points to a table. 24 cycles for a byte.

ONE     MACRO
        lda     ,x+
        ldb     a,s
        lda     a,u
        std     ,y++
        ENDM

EIGHT   MACRO
        ONE
        ONE
        ONE
        ONE
        ONE
        ONE
        ONE
        ONE
        ENDM

* What the 16 values of four bits become
SIXTEEN MACRO
        FCB     $00,$03,$0C,$0F,$30,$33,$3C,$3F,$C0,$C3,$CC,$CF,$F0,$F3,$FC,$FF
        ENDM

        SECTION code
        EXPORT  _spread
_spread EQU     *
        ldx     2,s
        ldd     4,s
        pshs    y,u
        tfr     d,y
        sts     >stack
        ldu     #left+128       offsets are signed: from the middle they reach all of a table
        lds     #right+128
        EIGHT
        EIGHT
        EIGHT
        EIGHT
        EIGHT
        lds     >stack
        puls    y,u,pc
        ENDSECTION

* For each byte from $80 to $FF, and then from 0 to $7F, what its left four bits become, and
* its right four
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

        SECTION bss
stack   RMB     2
        ENDSECTION

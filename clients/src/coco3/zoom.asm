* The opening's pictures: a part of the logo, larger, in a box on the screen.
*
* For each picture this writes a program that draws one line of it. In that every pixel is an
* LDA or ORA from a table that has the logo's pixels four times, once for each place in a byte,
* so there is nothing left to calculate. Lines that show the same row again are copied.

BACK    EQU     $A000           the screen that is drawn on
LINE    EQU     80
LOGO    EQU     $8000           rows 0 to 15 of the tables, and $E000 rows 16 to 31
LOGO2   EQU     $E000
WIDTH   EQU     108             the logo's
ROWS    EQU     30              row 30 of the tables is empty, and so is the last column
PROGRAM EQU     LOGO+16*4*WIDTH
BIAS    EQU     32

        EXPORT  _zoom
        EXPORT  _unpack_logo
        EXPORT  _copy_8k

* One of these has 4 bytes, and shows 4
PUSH    MACRO
        PULU    D,X
        PSHS    D,X
        ENDM

* What pixel comes next. In: D. X has the table's middle, as offsets are signed.
PIXEL   MACRO
        pshs    d
        suba    #BIAS
        cmpa    #WIDTH
        blo     *+4
        lda     #WIDTH-1        nothing there
        suba    #\1
        sta     \2,u
        puls    d
        addd    >step
        ENDM

        SECTION code

* void zoom(const struct frame *frame)
_zoom   EQU     *
        ldx     2,s
        pshs    y,u
        sts     >stack
        ldd     ,x              top and lines
        stb     >lines
        ldb     #LINE
        mul
        addd    #BACK
        std     >to
        ldd     2,x             left and width
        stb     >quads
        pshs    b
        tfr     a,b
        clra
        addd    >to
        std     >to
        puls    b
        clra
        lslb
        lslb
        addd    >to
        std     >to             the end of the first line
        ldd     8,x
        std     >row
        ldd     4,x
        std     >step
        lslb
        rola
        lslb
        rola
        lslb
        rola
        lslb
        rola
        std     >step16
        lda     >quads
        sta     >count
        ldd     6,x             first the 16 pixels on the right, as the stack goes down
        bra     @more
@right  addd    >step16
@more   dec     >count
        bne     @right
        std     >quad

* Write the program
        ldu     #PROGRAM
        lda     >quads
        sta     >count
@quad   ldd     >quad
        ldy     #4
@byte   ldx     #$A688          LDA n,X
        stx     ,u
        PIXEL   128,2
        ldx     #$AA88          ORA n,X
        stx     3,u
        PIXEL   20,5
        ldx     #$AAA8          ORA n,Y
        stx     6,u
        PIXEL   128,8
        ldx     #$AAA8
        stx     9,u
        PIXEL   20,11
        ldx     #$A7C0          STA ,U+
        stx     12,u
        leau    14,u
        leay    -1,y
        bne     @byte
        ldd     >quad
        subd    >step16
        std     >quad
        dec     >count
        bne     @quad
        lda     #$39            RTS
        sta     ,u

* Where in the copying below to begin
        lda     #20
        suba    >quads
        ldb     #4
        mul
        addd    #pushes
        std     >begin

        lda     #$FF
        sta     >shown
line    lda     >row
        suba    #BIAS
        cmpa    #ROWS
        blo     @inside
        lda     #ROWS
@inside cmpa    >shown
        beq     @copy
        sta     >shown
        ldx     #LOGO+128
        cmpa    #16
        blo     @bank
        ldx     #LOGO2+128
        suba    #16
@bank   ldb     #WIDTH          4 times this is over 255
        mul
        lslb
        rola
        lslb
        rola
        leax    d,x
        leay    2*WIDTH,x
        ldu     #buffer
        jsr     PROGRAM
@copy   ldu     #buffer
        lds     >to
        jmp     [begin]

* The tune's interrupt can come at any time and puts 3 bytes on the stack, which is the screen
* here. They go where something will still be drawn, but not at the end.
pushes  EQU     *
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        PUSH
        pulu    d,x
        orcc    #$50
        pshs    d,x
        lds     >stack
        andcc   #$BF
        ldd     >to
        addd    #LINE
        std     >to
        ldd     >row
        addd    >step
        std     >row
        dec     >lines
        lbne    line
        puls    y,u,pc

* void unpack_logo(const unsigned char *from): the tables, from where it is on the screen
_unpack_logo EQU *
        ldx     2,s
        pshs    y,u
        tfr     x,u
        ldx     #LOGO
        clra
@row    pshs    a
        cmpa    #16
        bne     @same
        ldx     #LOGO2
@same   ldy     #WIDTH/4
@four   lda     ,u+
        bsr     pixel
        bsr     pixel
        bsr     pixel
        bsr     pixel
        leay    -1,y
        bne     @four
        leax    3*WIDTH,x
        leau    LINE-WIDTH/4,u
        puls    a
        inca
        cmpa    #ROWS
        bne     @row
        ldd     #4*WIDTH        and an empty one
@clear  clr     ,x+
        subd    #1
        bne     @clear
        puls    y,u,pc

* The left two bits of A
pixel   tfr     a,b
        andb    #$C0
        stb     ,x
        lsrb
        lsrb
        stb     WIDTH,x
        lsrb
        lsrb
        stb     2*WIDTH,x
        lsrb
        lsrb
        stb     3*WIDTH,x
        leax    1,x
        lsla
        lsla
        rts

* void copy_8k(const void *from, void *to)
_copy_8k EQU    *
        ldx     2,s
        ldd     4,s
        pshs    y,u
        tfr     d,u
        ldy     #8192/8
@next   ldd     ,x
        std     ,u
        ldd     2,x
        std     2,u
        ldd     4,x
        std     4,u
        ldd     6,x
        std     6,u
        leax    8,x
        leau    8,u
        leay    -1,y
        bne     @next
        puls    y,u,pc
        ENDSECTION

        SECTION bss
stack   RMB     2
to      RMB     2
row     RMB     2
step    RMB     2
step16  RMB     2
quad    RMB     2
begin   RMB     2
lines   RMB     1
quads   RMB     1
count   RMB     1
shown   RMB     1
buffer  RMB     LINE
        ENDSECTION

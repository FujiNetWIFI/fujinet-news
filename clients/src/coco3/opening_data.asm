* Made by make_opening.py from the logo's font

        EXPORT  _logo_colors
        EXPORT  _frames

        SECTION rodata
* The part with the diamonds, from pixel 48 to 87, 4 in a byte. What is 3 on the
* screen becomes 1, a diamond, or 2, a line, or stays 3, a letter.
_logo_colors EQU *
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FF,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FF,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FF,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$FF,$FD,$5F,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$F5,$57,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$D5,$55,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FE,$AA,$95,$55,$AA,$AB,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$D5,$55,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$F5,$57,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$FD,$5F,$FE,$FF,$FF,$FF
        FCB     $FF,$FF,$FF,$57,$FD,$5F,$F5,$7F,$FF,$FF
        FCB     $FF,$FF,$FD,$55,$FB,$FB,$D5,$5F,$FF,$FF
        FCB     $FF,$FE,$F5,$55,$5F,$FD,$55,$57,$FF,$FF
        FCB     $FF,$FA,$A5,$55,$5F,$FD,$55,$56,$BF,$FF
        FCB     $FF,$FE,$F5,$55,$5F,$FD,$55,$57,$FF,$FF
        FCB     $FF,$FE,$FD,$55,$FB,$FB,$D5,$5F,$FF,$FF
        FCB     $FF,$FF,$FF,$57,$FE,$AF,$F5,$7F,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$FF,$BF,$F5,$7F,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$FF,$BF,$D5,$5F,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$FF,$BF,$55,$57,$FF,$FF
        FCB     $FF,$FF,$FE,$AA,$AA,$AA,$55,$56,$AF,$FF
        FCB     $FF,$FF,$FF,$EF,$FF,$BF,$55,$57,$FF,$FF
        FCB     $FF,$FF,$FF,$EF,$FF,$BF,$D5,$5F,$FF,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$F5,$7F,$FE,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FE,$FF,$FE,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FE,$FF,$FE,$FF
        FCB     $FF,$FF,$FF,$FF,$FE,$AA,$AA,$AA,$AA,$AF
        FCB     $FF,$FF,$FF,$FF,$FF,$BF,$FE,$FF,$FE,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$FF,$FE,$FF,$FE,$FF
        FCB     $FF,$FF,$FF,$FF,$FF,$FF,$FE,$FF,$FF,$FF

* Top and lines, left and width in 4 and 16 pixels; then in 1/256 of the logo's
* pixels, the step from one pixel to the next, and the first column and row,
* both with 32 more

_frames EQU     *
        FCB     24,33,3,8
        FDB     254,7241,7992
        FCB     24,35,3,8
        FDB     248,7116,7799
        FCB     24,37,3,8
        FDB     240,6873,7496
        FCB     24,40,3,8
        FDB     229,6654,7149
        FCB     24,44,3,9
        FDB     216,6485,6794
        FCB     24,50,3,10
        FDB     203,6300,6430
        FCB     24,56,3,10
        FDB     189,6236,6120
        FCB     24,63,3,11
        FDB     175,6267,5870
        FCB     24,71,3,12
        FDB     162,6338,5663
        FCB     24,81,3,13
        FDB     149,6562,5550
        FCB     24,91,2,15
        FDB     137,6306,5499
        FCB     24,102,1,16
        FDB     127,6080,5455
        FCB     22,116,0,17
        FDB     118,5964,5221
        FCB     18,132,0,18
        FDB     110,6377,4838
        FCB     13,148,0,19
        FDB     103,6796,4436
        FCB     9,163,0,20
        FDB     97,7207,4206
        FCB     5,175,0,20
        FDB     93,7441,3932
        FCB     2,185,0,20
        FDB     89,7791,3850
        FCB     0,191,0,20
        FDB     87,7941,3759
        FCB     0,192,0,20
        FDB     87,7884,3724
        FCB     0,192,0,20
        FDB     69,11002,5360
        FCB     0,192,0,20
        FDB     55,13432,6631
        FCB     0,192,0,20
        FDB     44,15343,7630
        FCB     0,192,0,20
        FDB     35,16904,8447
        FCB     0,192,0,20
        FDB     28,18120,9083
        FCB     0,192,0,20
        FDB     22,19156,9629
        FCB     0,192,0,20
        FDB     18,19857,9990
        FCB     0,192,0,20
        FDB     14,20545,10356
        FCB     0,192,0,20
        FDB     11,21064,10629
        FCB     0,192,0,20
        FDB     9,21415,10809
        FCB     0,192,0,20
        FDB     7,21759,10992
        FCB     0,192,0,20
        FDB     6,21939,11080
        FCB     0,192,0,20
        FDB     4,22274,11266
        ENDSECTION

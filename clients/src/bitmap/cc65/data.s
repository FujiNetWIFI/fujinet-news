; The fonts. On the Apple II the makefile converts them to its own format first.

        .export _font_body, _font_bold, _font_small, _font_times, _font_schoolbook, _font_logo

        .rodata
_font_body:     .incbin "helvR10.pf"
_font_bold:     .incbin "helvB10.pf"
_font_small:    .incbin "helvR08.pf"
_font_times:    .incbin "timR10.pf"
_font_schoolbook: .incbin "ncenR10.pf"
_font_logo:     .incbin "logo.pf"

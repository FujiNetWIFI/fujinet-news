; The fonts, and the FujiNet logo's characters

        .export _font_body, _font_bold, _font_small, _logo_chars
        .export _font_times, _font_schoolbook

        .rodata
_font_body:     .incbin "helvR10.pf"
_font_bold:     .incbin "helvB10.pf"
_font_small:    .incbin "helvR08.pf"
_font_times:    .incbin "timR10.pf"
_font_schoolbook: .incbin "ncenR10.pf"
_logo_chars:    .incbin "logo.fnt"

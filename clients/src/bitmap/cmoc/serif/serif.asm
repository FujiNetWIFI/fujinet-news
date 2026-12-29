* More fonts: see ../fonts.asm

_font_times     EXPORT
_font_schoolbook EXPORT

        SECTION rodata
_font_times     INCLUDEBIN "../../../../_cache/coco-fonts/timR10.pf"
_font_schoolbook INCLUDEBIN "../../../../_cache/coco-fonts/ncenR10.pf"
        ENDSECTION

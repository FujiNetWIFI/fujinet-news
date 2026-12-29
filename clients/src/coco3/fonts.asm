* The fonts. The makefile converts them to propfont's format for the CoCo first.
* lwasm looks for them from this file's folder.

_font_body      EXPORT
_font_bold      EXPORT
_font_small     EXPORT
_font_times     EXPORT
_font_schoolbook EXPORT
_font_logo      EXPORT

        SECTION rodata
_font_body      INCLUDEBIN "../../_cache/coco3-fonts/helvR10.pf"
_font_bold      INCLUDEBIN "../../_cache/coco3-fonts/helvB10.pf"
_font_small     INCLUDEBIN "../../_cache/coco3-fonts/helvR08.pf"
_font_times     INCLUDEBIN "../../_cache/coco3-fonts/timR10.pf"
_font_schoolbook INCLUDEBIN "../../_cache/coco3-fonts/ncenR10.pf"
_font_logo      INCLUDEBIN "../../_cache/coco3-fonts/logo.pf"
        ENDSECTION

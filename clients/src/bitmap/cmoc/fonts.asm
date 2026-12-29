* The fonts. The makefile converts them to propfont's format for the CoCo first.
* lwasm looks for them from this file's folder. Times and Schoolbook are in serif, as the
* CoCo 2 with 32K has no room for them.

_font_body      EXPORT
_font_bold      EXPORT
_font_small     EXPORT
_font_logo      EXPORT

        SECTION rodata
_font_body      INCLUDEBIN "../../../_cache/coco-fonts/helvR10.pf"
_font_bold      INCLUDEBIN "../../../_cache/coco-fonts/helvB10.pf"
_font_small     INCLUDEBIN "../../../_cache/coco-fonts/helvR08.pf"
_font_logo      INCLUDEBIN "../../../_cache/coco-fonts/logo.pf"
        ENDSECTION

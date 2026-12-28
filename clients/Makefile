PRODUCT = news
PLATFORMS += adam
PLATFORMS += apple2
PLATFORMS += atari
PLATFORMS += c16
PLATFORMS += c64
PLATFORMS += coco
# msdos must be built with the make-exp script (FujiNet-RS232 / fujinet-lib-experimental):
#   ./make-exp msdos
#PLATFORMS += msdos
PLATFORMS += vic20

# You can run 'make <platform>' to build for a specific platform,
# or 'make <platform>/<target>' for a platform-specific target.
# Example shortcuts:
#   make coco        → build for coco
#   make apple2/disk → build the 'disk' target for apple2

# SRC_DIRS may use the literal %PLATFORM% token.
# It expands to the chosen PLATFORM plus any of its combos.
SRC_DIRS = src src/%PLATFORM%

# FUJINET_LIB can be
# - a version number such as 4.7.6
# - a directory which contains the libs for each platform
# - a zip file with an archived fujinet-lib
# - a URL to a git repo
# - empty which will use whatever is the latest
# - undefined, no fujinet-lib will be used
FUJINET_LIB = 4.10.0

# Some platforms don’t use FUJINET_LIB; set this to allow builds to continue
# even if the library isn’t present.
FUJINET_LIB_OPTIONAL = 1

# HIRESTXT_LIB can be
# - a version number such as 0.5.0.3
#   (0.5.1.7+ defaults to the no-VT52 build; append +vt52 for the full one)
# - a directory which contains the built library
# - a URL to a git repo
# - empty which will use whatever is the latest
# - undefined, no hirestxt-mod will be used
# Only used for coco/dragon builds.
HIRESTXT_LIB =

# Define extra dirs ("combos") that expand with a platform.
# Format: platform+=combo1,combo2
PLATFORM_COMBOS = \
  c64+=commodore \
  atari-pas+=atari \
  atarixe+=atari \
  msxrom+=msx \
  msxdos+=msx

include makefiles/toplevel-rules.mk

########################################
# Common things

CFLAGS = -DBUILD_$(PLATFORM_UC)
CFLAGS_EXTRA_CC65 = -Os
CFLAGS_EXTRA_Z88DK = -Os

########################################
# VIC-20 customization

LDFLAGS_EXTRA_VIC20 = -C src/vic20/cart.cfg

########################################
# CoCo customization

LDFLAGS_EXTRA_COCO = --org=2200 --limit=7E00

NEWSLOAD_COCO = src/coco/newsload/newsload.c
NEWSLOAD_BIN = r2r/coco/newsload.bin
DISK_EXTRA_DEPS_COCO := src/coco/basic/autoexec.bas $(NEWSLOAD_BIN)

$(NEWSLOAD_BIN):: $(NEWSLOAD_COCO) | $(R2R_PD)
	cmoc -o $@ $<

coco/disk-post::
	decb copy -t -0 src/coco/basic/autoexec.bas "$(DISK),AUTOEXEC.BAS"
	decb copy -b -2 $(NEWSLOAD_BIN) "$(DISK),NEWSLOAD.BIN"

########################################
# C16 customization

LDFLAGS_EXTRA_C16 = -C src/c16/c16.cfg

########################################
# C64 customization

LDFLAGS_EXTRA_C16 = -C src/c64/c64.cfg

########################################
# atari customization

# propfont draws the proportional text: https://github.com/nwah/propfont
PROPFONT_COMMIT = a98428b14e3a2ebaaefad69d98129f9a47b8aee8
PROPFONT_DIR = $(CACHE_DIR)/propfont-$(PROPFONT_COMMIT)
PROPFONT_LIB = $(PROPFONT_DIR)/build/propfont-atari.lib
PROPFONT_URL = https://github.com/nwah/propfont/archive/$(PROPFONT_COMMIT).tar.gz

CFLAGS_EXTRA_ATARI = -Cl
EXTRA_INCLUDE_ATARI = $(PROPFONT_DIR)/src/cc65
ASFLAGS_EXTRA_ATARI = --bin-include-dir src/atari/fonts
EXTRA_C_DEPS_ATARI = $(PROPFONT_LIB)
LIBS_EXTRA_ATARI = $(PROPFONT_LIB)

# The OS puts the 8K bitmap at the top of memory, where cc65 would have its stack: go below
# it and its display list, which start at $A036
LDFLAGS_EXTRA_ATARI = -Wl -D,__RESERVED_MEMORY__=0x1BF0,-D,__STACKSIZE__=0x200 \
  -m $(OBJ_DIR)/news.map

$(PROPFONT_LIB):
	mkdir -p $(CACHE_DIR)
	curl -sSfL $(PROPFONT_URL) | tar -xz -C $(CACHE_DIR)
	$(MAKE) -C $(PROPFONT_DIR) TARGET=atari

# In front of the program goes a part that turns off BASIC before the rest loads
atari/executable-post::
	cl65 -t none -o $(OBJ_DIR)/nobasic.xex src/atari/loader/nobasic.s
	cat $(OBJ_DIR)/nobasic.xex $(EXECUTABLE) > $(OBJ_DIR)/whole.xex
	mv $(OBJ_DIR)/whole.xex $(EXECUTABLE)

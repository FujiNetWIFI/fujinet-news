# FujiNews for the Atari 8-bit: make builds fujinews.xex. Needs cc65, curl and unzip.
# The two libraries are downloaded the first time, at the versions given here.

PROGRAM  = fujinews.xex
BUILD    = build
LIBS     = _libs

FUJINET_VERSION  = 5.1.1
FUJINET_DIR      = $(LIBS)/fujinet-lib-$(FUJINET_VERSION)
FUJINET_LIB      = $(FUJINET_DIR)/fujinet-atari-$(FUJINET_VERSION).lib
FUJINET_URL      = https://github.com/FujiNetWIFI/fujinet-lib/releases/download/v$(FUJINET_VERSION)/fujinet-lib-atari-$(FUJINET_VERSION).zip

PROPFONT_COMMIT  = a98428b14e3a2ebaaefad69d98129f9a47b8aee8
PROPFONT_DIR     = $(LIBS)/propfont-$(PROPFONT_COMMIT)
PROPFONT_LIB     = $(PROPFONT_DIR)/build/propfont-atari.lib
PROPFONT_URL     = https://github.com/nwah/propfont/archive/$(PROPFONT_COMMIT).tar.gz

CFLAGS   = -t atari -Or -Cl -I $(BUILD) -I $(FUJINET_DIR) -I $(PROPFONT_DIR)/src/cc65
# The OS puts the 8K bitmap at the top of memory, where cc65 would have its stack: go below
# it and its display list, which start at $A036
LDFLAGS  = -t atari -Wl -D,__RESERVED_MEMORY__=0x1BF0,-D,__STACKSIZE__=0x200 -m $(BUILD)/fujinews.map

OBJS     = $(patsubst src/%,$(BUILD)/%.o,$(wildcard src/*.c src/*.s))

# The Info page shows the commit, with a + if there are changes since
COMMIT  := $(shell git rev-parse --short HEAD 2>/dev/null || echo unknown)
COMMIT  := $(COMMIT)$(if $(shell git status --porcelain -- src fonts loader Makefile 2>/dev/null),+)

all: $(PROGRAM)

$(BUILD)/version.h: FORCE
	@mkdir -p $(BUILD)
	@echo '#define BUILD_COMMIT "$(COMMIT)"' | cmp -s - $@ || echo '#define BUILD_COMMIT "$(COMMIT)"' > $@

$(BUILD)/pages.c.o: $(BUILD)/version.h

$(PROGRAM): $(BUILD)/nobasic.xex $(BUILD)/main.xex
	cat $^ > $@

$(BUILD)/main.xex: $(OBJS) $(FUJINET_LIB) $(PROPFONT_LIB)
	cl65 $(LDFLAGS) -o $@ $(OBJS) $(PROPFONT_LIB) $(FUJINET_LIB)

$(BUILD)/nobasic.xex: loader/nobasic.s
	@mkdir -p $(BUILD)
	cl65 -t none -o $@ $<

$(BUILD)/%.c.o: src/%.c $(wildcard src/*.h) Makefile | $(FUJINET_LIB) $(PROPFONT_LIB)
	@mkdir -p $(BUILD)
	cl65 -c $(CFLAGS) -o $@ $<

$(BUILD)/%.s.o: src/%.s $(wildcard fonts/*)
	@mkdir -p $(BUILD)
	ca65 -t atari --bin-include-dir fonts -o $@ $<

$(FUJINET_LIB):
	@mkdir -p $(FUJINET_DIR)
	curl -sSfL -o $(FUJINET_DIR).zip $(FUJINET_URL)
	unzip -qo $(FUJINET_DIR).zip -d $(FUJINET_DIR)
	@touch $@

$(PROPFONT_LIB):
	@mkdir -p $(LIBS)
	curl -sSfL $(PROPFONT_URL) | tar -xz -C $(LIBS)
	$(MAKE) -C $(PROPFONT_DIR) TARGET=atari

clean:
	rm -rf $(BUILD) $(PROGRAM)

distclean: clean
	rm -rf $(LIBS)

FORCE:

.PHONY: all clean distclean FORCE

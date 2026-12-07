CC1VER     ?= 2.7.2-psx
CC1        ?= tools/old-gcc/$(CC1VER)/cc1
ASPSX_DIR  ?= tools/aspsx-c
ASPSX      ?= $(ASPSX_DIR)/build/aspsx
TEXTXFORM  ?= $(VPYTHON) -m tools.etc.textTransformer
PSYQ_PATCH ?= $(VPYTHON) -m tools.etc.psyqPatch

CPPFLAGS ?= -nostdinc -I include/psx -I src/include -I ./ --embed-dir=./ -D LEGACY_GCC -D_LANGUAGE_C \
            -MF $(BUILD)/$*.c.d -MT $(BUILD)/$*.c.o
CC1FLAGS ?= -G0 -O2 -Wall -quiet -Wno-unused
# -0 leaves div and rem unexpanded; a file built without it gets them expanded.
ASPSXDIV ?= -0
ASPSXFLAGS = --gas-bss-commons -q -G0 --as=2.77 $(ASPSXDIV)

PREPROCESS.c = $(CPP) $(CPPFLAGS) $<
PREPROCESS.s = { $(CAT) > $(@:.o=.cc1.s) && \
               { $(ASPSX) $(ASPSXFLAGS) $(@:.o=.cc1.s) -o$(@:.o=.gas.s) >&2 || test $$? -eq 2; } && \
               $(ECHO) '.include "macro.inc"' && $(CAT) $(@:.o=.gas.s); }
BUILDDEPS   += $(ASPSX)
COMPILE.c    = $(PREPROCESS.c) | $(TEXTXFORM) | $(CC1) $(CC1FLAGS) | $(PREPROCESS.s) | $(COMPILE.s)

$(BUILD)/%.c.o: CPPFLAGS += -MD
$(BUILD)/%.c.o: ASFLAGS += --MD $(@:.o=.asm.d)
$(BUILD)/%.c.o: %.c
	$(ECHO) Compiling $<
	$(COMPILE.c) $(OUTPUT_OPTION)
	$(CAT) $(@:.o=.asm.d) >> $(@:.o=.d)
	$(RM) $(RMFLAGS) $(@:.o=.asm.d)

$(BUILD)/%.c.d: CPPFLAGS += -M -MG
$(BUILD)/%.c.d: %.c | $$(@D)/
	$(PREPROCESS.c) $(OUTPUT_OPTION)

$(ASPSX): $(wildcard $(ASPSX_DIR)/src/*.c $(ASPSX_DIR)/src/*.h)
	$(ECHO) Building aspsx-c
	$(MAKE) -C $(ASPSX_DIR) -s

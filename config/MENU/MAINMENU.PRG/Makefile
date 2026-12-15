mainmenu_LDLIBS := $(patsubst %,$(BUILD)/data/MENU/MENU%.PRG.sym.elf,0 1 2 3 4 5 7 8 9 B C D E F)

# Patch junk in .bss section
ifeq (,$(findstring NON_MATCHING,$(CPPFLAGS)))
$(BUILD)/data/MENU/MAINMENU.PRG: FIXUP = $(XDELTA) -dfans $@ tools/data/MENU/MAINMENU.PRG.xdelta $@
$(BUILD)/data/MENU/MAINMENU.PRG: tools/data/MENU/MAINMENU.PRG.xdelta
endif

$(BUILD)/data/MENU/MAINMENU.PRG.elf: $(mainmenu_LDLIBS)
$(BUILD)/data/MENU/MAINMENU.PRG.elf: private LDLIBS += $(mainmenu_LDLIBS)

$(patsubst %,$(BUILD)/src/MENU/MAINMENU.PRG/%.c.o,224 278): CC1VER := 2.7.2-cdk
$(patsubst %,$(BUILD)/src/MENU/MAINMENU.PRG/%.c.o,2D10 C48): CC1FLAGS += -Wno-uninitialized

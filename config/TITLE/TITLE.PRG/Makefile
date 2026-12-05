$(BUILD)/data/TITLE/TITLE.PRG.elf: $(BUILD)/data/SLUS_010.40.sym.elf
$(BUILD)/data/TITLE/TITLE.PRG.elf: private LDLIBS += $(BUILD)/data/SLUS_010.40.sym.elf
$(BUILD)/data/TITLE/TITLE.PRG.elf $(BUILD)/data/TITLE/TITLE.PRG.sym.elf: private LDSCRIPT := link.ld

$(BUILD)/src/TITLE/TITLE.PRG/22C.c.o: CPPFLAGS += -D MENUBGSZ=$(strip \
	$(shell $(SIZE) $(BUILD)/assets/TITLE/TITLE.PRG/titleScreenBg.rleRgb555.img.png.o | cut -f2 | tail -n 1)\
)
$(BUILD)/src/TITLE/TITLE.PRG/22C.c.o: CC1FLAGS += -Wno-uninitialized
$(BUILD)/src/TITLE/TITLE.PRG/22C.c.o $(BUILD)/src/TITLE/TITLE.PRG/titleData.c.o: ASFLAGS += -no-pad-sections
$(BUILD)/src/TITLE/TITLE.PRG/22C.c.o: CC1VER := 2.8.1-psx

$(BUILD)/config/TITLE/TITLE.PRG/link.d: \
	config/SLUS_010.40/symbol_addrs.txt

$(BUILD)/src/TITLE/TITLE.PRG/22C.c.o: $(BUILD)/assets/TITLE/TITLE.PRG/titleScreenBg.rleRgb555.img.png.o

$(BUILD)/src/TITLE/TITLE.PRG/libpress/%.c.o: PREPROCESS.s = $(PSYQ_PATCH)
$(BUILD)/src/TITLE/TITLE.PRG/libpress/%.c.o: CC1VER := 2.7.2-cdk-internal

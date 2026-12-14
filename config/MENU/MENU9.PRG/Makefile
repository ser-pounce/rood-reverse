$(BUILD)/data/MENU/MENU9.PRG.elf $(BUILD)/data/MENU/MENU9.PRG.sym.elf: LDFLAGS += \
	--defsym=toVsStringPercentAlias=0x80106D5C

$(patsubst %,$(BUILD)/src/MENU/MENU9.PRG/%.c.o,238 9BC): CC1FLAGS += -Wno-uninitialized
$(BUILD)/src/MENU/MENU9.PRG/57BC.c.o: CC1VER := 2.7.2-cdk

SLUS_010_LDLIBS := $(patsubst %,$(BUILD)/data/%.PRG.sym.elf,BATTLE/BATTLE BATTLE/INITBTL ENDING/ENDING TITLE/TITLE)
$(BUILD)/data/SLUS_010.40.elf: $(SLUS_010_LDLIBS)
$(BUILD)/data/SLUS_010.40.elf: private LDLIBS += $(SLUS_010_LDLIBS)
$(BUILD)/data/SLUS_010.40.elf $(BUILD)/data/SLUS_010.40.sym.elf: private LDSCRIPT := link.ld
$(BUILD)/data/SLUS_010.40.elf: private LDFLAGS += \
	'--defsym=SLUS_TEXT_SIZE=ALIGN(_32568_ROM_END,0x800)-_800_ROM_START' \
	--defsym=.ctors=_800_VRAM \
	--defsym=__nCtors=0x00000000 \
	--defsym=.dtors=_800_VRAM \
	--defsym=__nDtors=0x00000000 \
	--defsym=vs_scratch=0x1F800000

# The executable image is a whole number of 2048-byte CD sectors
$(BUILD)/data/SLUS_010.40: FIXUP = $(TRUNCATE) -s %2048 $@

$(BUILD)/src/SLUS_010.40/main.c.o: CC1FLAGS += -Wno-return-type
$(BUILD)/src/SLUS_010.40/25AC.c.o: MASFLAGS += --expand-div
SLUS_010_SDK_OBJS := $(patsubst %,$(BUILD)/src/SLUS_010.40/%/%.c.o,libc libcd libapi libgpu libds libcard libetc libpad libspu)
$(SLUS_010_SDK_OBJS): CC1VER := 2.7.2-cdk-internal
$(BUILD)/src/SLUS_010.40/libc/MEMCMP.c.o: CC1FLAGS += -fno-builtin
$(BUILD)/src/SLUS_010.40/libgpu/SYS.c.o: CC1FLAGS += -Wno-return-type -fno-builtin
$(BUILD)/src/SLUS_010.40/libgpu/FONT.c.o: CC1FLAGS += -Wno-uninitialized

BACKPORT_OBJS += $(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o,31724 32154 3988C)

SLUS_010_GAME_OBJS := $(patsubst %,$(BUILD)/%.o,$(wildcard src/SLUS_010.40/*.c src/SLUS_010.40/*.s))
$(SLUS_010_GAME_OBJS): ASFLAGS += -no-pad-sections
$(filter %.c.o,$(SLUS_010_GAME_OBJS)): CC1VER := 2.8.1-psx

$(patsubst %,$(BUILD)/src/SLUS_010.40/%.o, \
	libsn/SNMAIN.s libpad/WAITRC2.c \
	$(addprefix libgte/, \
		MTX_005.s REG13.s REG12.s REG11.s MTX_12.s MTX_09.s MTX_004.s MTX_06.s MTX_05.s \
		SMP_05.s SMP_04.s SMP_02.s CMB_02.s MTX_07.s CMB_00.s) \
): ASFLAGS += -no-pad-sections

$(BUILD)/src/SLUS_010.40/lib%.c.o: PREPROCESS.s = $(PSYQ_PATCH)

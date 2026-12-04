SLUS_010_LDLIBS := $(patsubst %,$(BUILD)/data/%.PRG.sym.elf,BATTLE/BATTLE BATTLE/INITBTL ENDING/ENDING TITLE/TITLE)
$(BUILD)/data/SLUS_010.40.elf: $(SLUS_010_LDLIBS)
$(BUILD)/data/SLUS_010.40.elf: private LDLIBS += $(SLUS_010_LDLIBS)
$(BUILD)/data/SLUS_010.40.elf: private LDFLAGS += \
	--defsym=.ctors=0x80010000 \
	--defsym=__nCtors=0x00000000 \
	--defsym=g_pActiveMusicConfig2=0x80037820\
	--defsym=vs_scratch=0x1F800000

$(BUILD)/src/SLUS_010.40/main.c.o: CC1FLAGS += -Wno-return-type
$(BUILD)/src/SLUS_010.40/25AC.c.o: MASFLAGS += --expand-div
# libgpu keeps this branch's per-unit settings (below) until its remaining C is checked against
# 2.7.2-cdk-961023.
SLUS_010_SDK_OBJS := $(patsubst %,$(BUILD)/src/SLUS_010.40/%/%.c.o,libc libcd libapi libds libcard libetc)
$(SLUS_010_SDK_OBJS): CC1VER := 2.7.2-cdk-961023
$(SLUS_010_SDK_OBJS): CC1FLAGS += -fsigned-char
$(BUILD)/src/SLUS_010.40/libc/MEMCMP.c.o: CC1FLAGS += -fno-builtin

$(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o, \
	libsn/SNMAIN 2MBYTE.OBJ 25AC 31B7C main \
	$(addprefix libgte/, REG13 REG11) \
): ASFLAGS += -no-pad-sections

$(patsubst %,$(BUILD)/src/SLUS_010.40/%.s.o, \
	libsn/SNENTRY libsn/SNDTORS 31724 31C0C 32154 \
	$(addprefix libgte/, \
		MTX_005 REG12 MTX_12 MTX_09 MTX_004 MTX_06 MTX_05 SMP_05 SMP_04 SMP_02 CMB_02 \
		MTX_07 CMB_00 \
	) \
): ASFLAGS += -no-pad-sections

$(patsubst %,$(BUILD)/src/SLUS_010.40/%.s.o,overlay 3988C): ASFLAGS += -no-pad-sections

$(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o,2MBYTE.OBJ 25AC main 31B7C): CC1VER := 2.8.1-psx

# libpad PADIF/PADSEQD were built with the CDK 2.7.2 cc1 (MIPS-as syntax): its reorg fills delay
# slots from branch-target threads (return moves, redundant arg moves), which 2.7.2-psx never does.
$(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o,libpad/PADIF libpad/PADSEQD): CC1VER := 2.7.2-cdk
$(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o,libpad/PADIF libpad/PADSEQD): CC1FLAGS += -mmips-as

# libspu SPU was built with the CDK 2.7.2 cc1 (MIPS-as syntax): its newer reorg drops the spurious
# `addiu v1,v1,-1` after the DMA timeout loops that 2.7.2-psx's mark_target_live_regs emits. All
# previously matched SPU functions are byte-identical under either compiler.
$(BUILD)/src/SLUS_010.40/libspu/SPU.c.o: CC1VER := 2.7.2-cdk
$(BUILD)/src/SLUS_010.40/libspu/SPU.c.o: CC1FLAGS += -mmips-as

# libspu S_SNC was built with the CDK 2.7.2 cc1 (MIPS-as syntax): SpuSetNoiseClock copies n_clock
# to v0 and tests the copy, a register preference 2.7.2-psx does not reproduce.
$(BUILD)/src/SLUS_010.40/libspu/S_SNC.c.o: CC1VER := 2.7.2-cdk
$(BUILD)/src/SLUS_010.40/libspu/S_SNC.c.o: CC1FLAGS += -mmips-as

$(BUILD)/src/SLUS_010.40/lib%.c.o: PREPROCESS.s = $(PSYQ_PATCH)
$(BUILD)/src/SLUS_010.40/libsn/SNMAIN.c.o: PREPROCESS.s = $(MAS) $(MASFLAGS)

# A few libspu units were built without the post-loop CSE pass (stores to one global struct share a
# single `la base` register instead of per-store lui/sw macros).
$(patsubst %,$(BUILD)/src/SLUS_010.40/%.c.o,libspu/S_INI libspu/S_SRMD libspu/S_SRMT): \
	CC1FLAGS += -fno-rerun-cse-after-loop

# libgpu/SYS was built without the post-loop CSE pass and without -fforce-mem: SetGraphDebug tests
# the value it just stored (andi a0,0xff) but reloads the field for its printf, and the
# SetGraphQueue/DrawSyncCallback/MoveImage/MoveImage2 bodies only match with both. Every other
# matched SYS function is byte-identical either way (func_8002A30C's copy loop is spelled to be).
# GetDrawEnv/GetDispEnv/PutDrawEnv/DrawOTagEnv call the libc memcpy, so SYS also keeps -fno-builtin.
$(BUILD)/src/SLUS_010.40/libgpu/SYS.c.o: CC1FLAGS += -fno-rerun-cse-after-loop -fno-force-mem -fno-builtin

$(BUILD)/config/SLUS_010.40/link.d: \
	config/BATTLE/BATTLE.PRG/symbol_addrs.txt

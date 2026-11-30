#include "common.h"
#include "libcdInternal.h"
#include <libetc.h>
#include <stdio.h>

typedef struct {
    u_char pad0[0x180];
    u_short main_volume_left;
    u_short main_volume_right;
    u_char pad1[0x26];
    u_short control;
    u_char pad2[4];
    u_short cd_volume_left;
    u_short cd_volume_right;
    u_char pad3[4];
    u_short current_main_volume_left;
    u_short current_main_volume_right;
} CD_SpuRegs;

typedef struct {
    u_char sync;
    u_char ready;
    u_char second_ready;
} CD_IrqState;

typedef struct {
    int deadline;
    int counter;
    char* name;
} CD_Timeout;

int ResetCallback(void);
void* InterruptCallback(int irq, void (*func)());
void std_out_puts(char* str);
void CD_flush(void);
void CD_callback(void);
int func_800209C4(void);
int CD_cw(u_char command, u_char* param, u_char* result, int async);
int CD_sync(int mode, u_char* result);

extern char D_800103D0[];
extern char D_800103E0[];

extern int CD_status;
extern int CD_status1;
extern int CD_param_counts[32];
extern volatile u_char* CD_regIndex;
extern volatile u_char* CD_regCommand;
extern volatile u_char* CD_regParameter;
extern volatile u_char* CD_regRequest;
extern volatile u_long* CD_regCommonDelay;
extern volatile CD_SpuRegs* CD_spuRegs;
extern volatile CD_IrqState CD_irq_state;
extern int D_800324DC;
extern volatile u_long* CD_regAccessDelay;
extern volatile u_long* CD_dmaPriority;
extern volatile u_long* CD_dmaAddress;
extern volatile u_long* CD_dmaBlock;
extern volatile u_long* CD_dmaControl;
extern u_char D_80039C50[8];
extern u_char D_80039C58[8];
extern CD_Timeout CD_timeout;

static inline void CD_setTimeout(char* name)
{
    CD_timeout.deadline = VSync(-1) + 960;
    CD_timeout.counter = 0;
    CD_timeout.name = name;
}

static inline int CD_checkTimeout(int limit)
{
    if (CD_timeout.deadline < VSync(-1) || CD_timeout.counter++ > limit) {

        std_out_puts(D_800103D0);
        printf(D_800103E0, CD_timeout.name, CD_comstr[CD_com],
            CD_intstr[CD_irq_state.sync], CD_intstr[CD_irq_state.ready]);
        CD_flush();

        return -1;
    }

    return 0;
}

INCLUDE_RODATA("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", D_80010290);

INCLUDE_RODATA("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", D_800103D0);

INCLUDE_RODATA("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", D_800103E0);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", func_800209C4);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", CD_sync);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", CD_ready);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", CD_cw);

static inline void CD_applyVolume(CdlATV* volume)
{
    *CD_regIndex = 2;
    *CD_regParameter = volume->val0;
    *CD_regRequest = volume->val1;
    *CD_regIndex = 3;
    *CD_regCommand = volume->val2;
    *CD_regParameter = volume->val3;
    *CD_regRequest = 0x20;
}

int CD_vol(CdlATV* volume)
{
    CD_applyVolume(volume);

    return 0;
}

void CD_flush(void)
{
    *CD_regIndex = 1;

    while (*CD_regRequest & 7) {
        *CD_regIndex = 1;
        *CD_regRequest = 7;
        *CD_regParameter = 7;
    }

    CD_irq_state.ready = CD_irq_state.second_ready = 0;
    CD_irq_state.sync = 2;
    *CD_regIndex = 0;
    *CD_regRequest = 0;
    *CD_regCommonDelay = 0x1325;
}

int CD_initvol(void)
{
    CdlATV volume;

    if (CD_spuRegs->current_main_volume_left == 0
        && CD_spuRegs->current_main_volume_right == 0) {
        CD_spuRegs->main_volume_left = 0x3FFF;
        CD_spuRegs->main_volume_right = 0x3FFF;
    }

    CD_spuRegs->cd_volume_left = 0x3FFF;
    CD_spuRegs->cd_volume_right = 0x3FFF;
    CD_spuRegs->control = 0xC001;
    volume.val0 = volume.val2 = 0x80;
    volume.val1 = volume.val3 = 0;

    CD_applyVolume(&volume);

    return 0;
}

void CD_initintr(void)
{
    CD_cbready = NULL;
    CD_cbsync = NULL;
    CD_status1 = 0;
    CD_status = 0;

    ResetCallback();
    InterruptCallback(2, CD_callback);
}

int CD_init(void)
{
    std_out_puts("CD_init:");
    printf("addr=%08x\n", &D_800324DC);

    CD_com = 0;
    CD_mode = 0;
    CD_cbready = NULL;
    CD_cbsync = NULL;
    CD_status1 = 0;
    CD_status = 0;

    ResetCallback();
    InterruptCallback(2, CD_callback);

    *CD_regIndex = 1;

    while (*CD_regRequest & 7) {
        *CD_regIndex = 1;
        *CD_regRequest = 7;
        *CD_regParameter = 7;
    }

    CD_irq_state.ready = CD_irq_state.second_ready = 0;
    CD_irq_state.sync = 2;

    *CD_regIndex = 0;
    *CD_regRequest = 0;
    *CD_regCommonDelay = 0x1325;

    CD_cw(1, NULL, NULL, 0);

    if (CD_status & 0x10) {
        CD_cw(1, NULL, NULL, 0);
    }

    if (CD_cw(0xA, NULL, NULL, 0)) {
        return -1;
    }

    if (CD_cw(0xC, NULL, NULL, 0)) {
        return -1;
    }

    if (CD_sync(0, NULL) != 2) {
        return -1;
    }

    return 0;
}

int CD_datasync(int mode)
{
    int wait = mode;

    CD_setTimeout("CD_datasync");

    while (1) {

        if (CD_checkTimeout(0x3C0000)) {
            mode = -1;
            break;
        }

        if (!(*CD_dmaControl & 0x01000000)) {
            mode = 0;
            break;
        }

        if (wait) {
            mode = 1;
            break;
        }
    }

    return mode;
}

int CD_getsector(void* dst, int words)
{
    *CD_regIndex = 0;
    *CD_regRequest = 0x80;
    *CD_regAccessDelay = 0x20943;
    *CD_regCommonDelay = 0x1323;
    *CD_dmaPriority |= 0x8000;
    *CD_dmaAddress = (u_long)dst;
    *CD_dmaBlock = words | 0x10000;

    while (!(*CD_regIndex & 0x40)) { }

    *CD_dmaControl = 0x11000000;

    while (*CD_dmaControl & 0x01000000) { }

    *CD_regCommonDelay = 0x1325;

    return 0;
}

int CD_getsector2(void* dst, int words)
{
    volatile u_long observed;

    *CD_regIndex = 0;
    *CD_regRequest = 0x80;
    *CD_regAccessDelay = 0x21020843;
    *CD_regCommonDelay = 0x1325;
    *CD_dmaPriority |= 0x8000;
    *CD_dmaAddress = (u_long)dst;
    *CD_dmaBlock = words | 0x10000;

    while (!(*CD_regIndex & 0x40)) { }

    *CD_dmaControl = 0x11400100;
    observed = *CD_dmaControl;

    return 0;
}

void CD_set_test_parmnum(int count) { CD_param_counts[0x19] = count; }

void CD_callback(void)
{
    int events;
    u_char bank = *CD_regIndex & 3;

    while ((events = func_800209C4()) != 0) {

        if ((events & 4) && CD_cbready) {
            CD_cbready(CD_irq_state.ready, D_80039C58);
        }

        if ((events & 2) && CD_cbsync) {
            CD_cbsync(CD_irq_state.sync, D_80039C50);
        }
    }

    *CD_regIndex = bank;
}

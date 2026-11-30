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
int CD_getintr(void);
int CD_cw(u_char command, u_char* param, u_char* result, int async);
int CD_sync(int mode, u_char* result);

extern int CD_debug;
extern int CD_status;
extern int CD_status1;
extern int CD_comAttr[4][32];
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
extern u_char D_80039C60[8];
extern int CD_nopen;
extern CD_Timeout CD_timeout;

INCLUDE_RODATA("build/src/SLUS_010.40/nonmatchings/libcd/BIOS", D_80010294);

static inline void CD_setTimeout(char* name)
{
    CD_timeout.deadline = VSync(-1) + 960;
    CD_timeout.counter = 0;
    CD_timeout.name = name;
}

static inline int CD_checkTimeout(void)
{
    if (CD_timeout.deadline < VSync(-1) || CD_timeout.counter++ > 0x3C0000) {

        std_out_puts("CD timeout: ");
        printf("%s:(%s) Sync=%s, Ready=%s\n", CD_timeout.name, CD_comstr[CD_com],
            CD_intstr[CD_irq_state.sync], CD_intstr[CD_irq_state.ready]);
        CD_flush();

        return -1;
    }

    return 0;
}

static inline void CD_callback(void)
{
    int events;
    u_char bank = *CD_regIndex & 3;

    while (1) {
        events = CD_getintr();

        if (events == 0) {
            break;
        }

        if ((events & 4) && CD_cbready != NULL) {
            CD_cbready(CD_irq_state.ready, D_80039C58);
        }

        if ((events & 2) && CD_cbsync != NULL) {
            CD_cbsync(CD_irq_state.sync, D_80039C50);
        }
    }

    *CD_regIndex = bank;
}

static inline void CD_copyResult(u_char* dst, u_char* src)
{
    int i;

    if (dst) {
        for (i = 7; i != -1; i--) {
            *dst++ = *src++;
        }
    }
}

int CD_getintr(void)
{
    volatile u_char interrupt;
    volatile u_char buf[8];
    int i;
    int j;
    int error;

    *CD_regIndex = 1;

    interrupt = *CD_regRequest & 7;

    if (interrupt == 0) {
        return 0;
    }

    error = 0;

    while (interrupt != (*CD_regRequest & 7)) {
        interrupt = *CD_regRequest & 7;
    }

    for (i = 0; i < 8; i++) {
        if ((*CD_regIndex & 0x20) == 0) {
            break;
        }

        buf[i] = *CD_regCommand;
    }

    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }

    *CD_regIndex = 1;
    *CD_regRequest = 7;
    *CD_regParameter = 7;

    if (interrupt != 3 || CD_comAttr[2][CD_com]) {
        if (!(CD_status & 0x10) && (buf[0] & 0x10)) {
            CD_nopen++;
        }

        CD_status = buf[0];
        CD_status1 = buf[1];
        error = CD_status;
        error &= 0x1D;
    }

    if (interrupt == 5) {
        if (CD_debug > 2) {
            printf("DiskError: ");
        }

        if (CD_debug > 2) {
            printf("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com], CD_status, CD_status1);
        }
    }

    switch (interrupt) {
    case 3:
        if (error) {
            CD_irq_state.sync = 5;
            CD_copyResult(D_80039C50, (u_char*)buf);

            return 2;
        }

        if (CD_comAttr[0][CD_com]) {
            CD_irq_state.sync = 3;
            CD_copyResult(D_80039C50, (u_char*)buf);

            return 1;
        }

        CD_irq_state.sync = 2;

        CD_copyResult(D_80039C50, (u_char*)buf);

        return 2;

    case 2:
        CD_irq_state.sync = error ? 5 : 2;
        CD_copyResult(D_80039C50, (u_char*)buf);
        return 2;

    case 1:
        if (error && i == 1) {
            error = 0;
        }

        CD_irq_state.ready = error ? 5 : 1;

        CD_copyResult(D_80039C58, (u_char*)buf);

        *CD_regIndex = 0;
        *CD_regRequest = 0;

        return 4;

    case 4:
        CD_irq_state.ready = CD_irq_state.second_ready = 4;

        CD_copyResult(D_80039C60, (u_char*)buf);
        CD_copyResult(D_80039C58, (u_char*)buf);

        return 4;

    case 5:
        CD_irq_state.sync = CD_irq_state.ready = 5;

        CD_copyResult(D_80039C50, (u_char*)buf);
        CD_copyResult(D_80039C58, (u_char*)buf);

        return 6;

    default:
        std_out_puts("CDROM: unknown intr");
        printf("(%d)\n", interrupt);

        return 0;
    }
}

int CD_sync(int mode, u_char* result)
{
    int sync;

    CD_setTimeout("CD_sync");

    while (1) {
        if (CD_checkTimeout()) {
            return -1;
        }

        if (CheckCallback()) {
            CD_callback();
        }

        sync = CD_irq_state.sync;

        if (sync == 2 || sync == 5) {
            CD_irq_state.sync = 2;

            CD_copyResult(result, D_80039C50);

            return sync;
        }

        if (mode != 0) {
            return 0;
        }
    }
}

int CD_ready(int mode, u_char* result)
{
    int ready;
    int c;

    CD_setTimeout("CD_ready");

    while (1) {
        if (CD_checkTimeout()) {
            return -1;
        }

        if (CheckCallback()) {
            CD_callback();
        }

        c = CD_irq_state.second_ready;

        if (c != 0) {
            CD_irq_state.second_ready = 0;

            CD_copyResult(result, D_80039C58 + 8);

            return c;
        }

        ready = CD_irq_state.ready;

        if (ready != 0) {
            CD_irq_state.ready = 0;

            CD_copyResult(result, D_80039C58);

            return ready;
        }

        if (mode != 0) {
            return 0;
        }
    }
}

int CD_cw(u_char com, u_char* param, u_char* result, int async)
{
    int i;

    if (CD_debug > 1) {
        printf("%s...\n", CD_comstr[com]);
    }

    if (CD_comAttr[3][com] != 0 && param == NULL) {
        if (CD_debug > 0) {
            printf("%s: no param\n", CD_comstr[com]);
        }

        return -2;
    }

    CD_sync(0, NULL);

    if (com == 2) {
        for (i = 0; i < 4; i++) {
            CD_pos[i] = param[i];
        }
    }

    if (com == 14) {
        CD_mode = param[0];
    }

    CD_irq_state.sync = 0;

    if (CD_comAttr[1][com]) {
        CD_irq_state.ready = 0;
    }

    *CD_regIndex = 0;

    for (i = 0; i < CD_comAttr[3][com]; i++) {
        *CD_regParameter = param[i];
    }

    CD_com = com;
    *CD_regCommand = com;

    if (async != 0) {
        return 0;
    }

    CD_setTimeout("CD_cw");

    while (CD_irq_state.sync == 0) {
        if (CD_checkTimeout()) {
            return -1;
        }

        if (CheckCallback()) {
            CD_callback();
        }
    }

    CD_copyResult(result, D_80039C50);

    return -(CD_irq_state.sync == 5);
}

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
    static const char rcsid[] = "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $";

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
    int result;

    CD_setTimeout("CD_datasync");

    while (1) {
        if (CD_checkTimeout()) {
            result = -1;
            break;
        }

        if (!(*CD_dmaControl & 0x01000000)) {
            result = 0;
            break;
        }

        if (mode) {
            result = 1;
            break;
        }
    }

    return result;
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

void CD_set_test_parmnum(int count) { CD_comAttr[3][0x19] = count; }

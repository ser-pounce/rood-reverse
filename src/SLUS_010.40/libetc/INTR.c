#include "libetcInternal.h"
#include "src/SLUS_010.40/libapi/libapiInternal.h"
#include <setjmp.h>
#include <stdio.h>

typedef struct {
    u_short initialized;
    u_short inInterrupt;
    void (*handlers[11])(void);
    u_short enabledMask;
    u_short savedMask;
    int savedPcr;
    jmp_buf buf;
    int stack[1024];
} IntrEnv;

typedef struct {
    char* rcsid;
    void* (*DMACallback)(int dma, void (*func)(void));
    void* (*InterruptCallback)(int irq, void (*func)(void));
    IntrEnv* (*ResetCallback)(void);
    IntrEnv* (*StopCallback)(void);
    int (*VSyncCallbacks)(int ch, void (*func)(void));
    IntrEnv* (*RestartCallback)(void);
    IntrEnv* env;
} IntrCallbacks;

// Defined in INTR_DMA.c, weird return type is the only way to match
long long startIntrDMA(void);

static IntrEnv* startIntr(void);
static void trapIntr(void);
static void* setIntr(int irq, void (*func)(void));
static IntrEnv* stopIntr(void);
static IntrEnv* restartIntr(void);
static void memzero(int* ptr, int count);

static char copyright[] =
    "Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved.";

static IntrEnv intrEnv = { 0 };

static IntrCallbacks intrCallbacks = {
    "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $",
    NULL,
    setIntr,
    startIntr,
    stopIntr,
    NULL,
    restartIntr,
    &intrEnv,
};

static IntrCallbacks* pIntrCallbacks = &intrCallbacks;
static volatile u_short* intrStat = (u_short*)0x1F801070;
static volatile u_short* intrMask = (u_short*)0x1F801074;
static volatile int* dmaPcr = (int*)0x1F8010F0;
static int intrTimeout = 0;

int ResetCallback(void) { return (int)pIntrCallbacks->ResetCallback(); }

void* InterruptCallback(int irq, void (*func)(void))
{
    return pIntrCallbacks->InterruptCallback(irq, func);
}

void* DMACallback(int dma, void (*func)())
{
    return pIntrCallbacks->DMACallback(dma, func);
}

int VSyncCallback(void (*f)(void)) { return pIntrCallbacks->VSyncCallbacks(4, f); }

int VSyncCallbacks(int ch, void (*f)(void))
{
    return pIntrCallbacks->VSyncCallbacks(ch, f);
}

int StopCallback(void) { return (int)pIntrCallbacks->StopCallback(); }

int RestartCallback(void) { return (int)pIntrCallbacks->RestartCallback(); }

int CheckCallback(void) { return intrEnv.inInterrupt; }

u_short GetIntrMask(void) { return *intrMask; }

int SetIntrMask(int mask)
{
    u_short prev = *intrMask;

    *intrMask = mask;
    return prev;
}

static IntrEnv* startIntr(void)
{
    if (intrEnv.initialized != 0) {
        return NULL;
    }

    *intrStat = *intrMask = 0;
    *dmaPcr = 0x33333333;

    memzero((int*)&intrEnv, sizeof(intrEnv) / sizeof(int));

    if (setjmp(intrEnv.buf)) {
        trapIntr();
    }

    intrEnv.buf[JB_SP] = (int)&intrEnv.stack[1004];

    HookEntryInt(intrEnv.buf);

    intrEnv.initialized = 1;
    pIntrCallbacks->VSyncCallbacks = startIntrVSync();
    pIntrCallbacks->DMACallback = (void*)(int)startIntrDMA();

    _96_remove();
    ExitCriticalSection();

    return &intrEnv;
}

static void trapIntr(void)
{
    int i;
    u_short mask;

    if (intrEnv.initialized == 0) {
        printf("unexpected interrupt(%04x)\n", *intrStat);
        ReturnFromException();
    }

    intrEnv.inInterrupt = 1;

    while ((mask = intrEnv.enabledMask & *intrStat & *intrMask) != 0) {
        for (i = 0; mask != 0 && i < 11; ++i, mask >>= 1) {
            if (mask & 1) {
                *intrStat = ~(1 << i);
                if (intrEnv.handlers[i] != NULL) {
                    intrEnv.handlers[i]();
                }
            }
        }
    }

    if (*intrStat & *intrMask) {
        if (intrTimeout++ > 0x800) {
            printf("intr timeout(%04x:%04x)\n", *intrStat, *intrMask);

            intrTimeout = 0;
            *intrStat = 0;
        }
    } else {
        intrTimeout = 0;
    }

    intrEnv.inInterrupt = 0;

    ReturnFromException();
}

static void* setIntr(int irq, void (*func)(void))
{
    void (*prev)(void) = intrEnv.handlers[irq];
    int mask;

    if (func == prev) {
        return prev;
    }
    if (intrEnv.initialized != 0) {

        mask = *intrMask;
        *intrMask = 0;

        if (func != NULL) {
            intrEnv.handlers[irq] = func;
            mask |= 1 << irq;
            intrEnv.enabledMask |= 1 << irq;
        } else {
            intrEnv.handlers[irq] = NULL;
            mask &= ~(1 << irq);
            intrEnv.enabledMask &= ~(1 << irq);
        }

        if (irq == 0) {
            ChangeClearPAD(func == NULL);
            ChangeClearRCnt(3, func == NULL);
        }

        if (irq == 4) {
            ChangeClearRCnt(0, func == NULL);
        }

        if (irq == 5) {
            ChangeClearRCnt(1, func == NULL);
        }

        if (irq == 6) {
            ChangeClearRCnt(2, func == NULL);
        }

        *intrMask = mask;
    }

    return prev;
}

static IntrEnv* stopIntr(void)
{
    if (intrEnv.initialized == 0) {
        return NULL;
    }

    EnterCriticalSection();

    intrEnv.savedMask = *intrMask;
    intrEnv.savedPcr = *dmaPcr;
    *intrStat = *intrMask = 0;
    *dmaPcr &= 0x77777777;

    ResetEntryInt();

    intrEnv.initialized = 0;

    return &intrEnv;
}

static IntrEnv* restartIntr(void)
{
    if (intrEnv.initialized != 0) {
        return NULL;
    }

    HookEntryInt(intrEnv.buf);

    intrEnv.initialized = 1;
    *intrMask = intrEnv.savedMask;
    *dmaPcr = intrEnv.savedPcr;

    ExitCriticalSection();

    return &intrEnv;
}

static void memzero(int* ptr, int count)
{
    while (count-- != 0) {
        *ptr++ = 0;
    }
}

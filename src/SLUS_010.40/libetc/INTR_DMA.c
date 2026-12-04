#include "libetcInternal.h"
#include <stdio.h>

static void trapIntrDMA(void);
static void* setIntrDMA(int ch, void (*func)(void));
static void memclr(void (**ptr)(void), int count);

static volatile u_int* dmaIcr = (u_int*)0x1F8010F4;
static void (*dmaCallbacks[8])(void) = { 0 };
static volatile u_int* dmaMadr = (u_int*)0x1F801080;

void* startIntrDMA(void)
{
    memclr(dmaCallbacks, 8);

    *dmaIcr = 0;

    InterruptCallback(3, trapIntrDMA);

    return setIntrDMA;
}

static void trapIntrDMA(void)
{
    int i;
    u_int mask;

    while ((mask = (*dmaIcr >> 24) & 0x7F) != 0) {
        for (i = 0; mask != 0 && i < 7; ++i, mask >>= 1) {
            if (mask & 1) {
                *dmaIcr &= (1 << (i + 24)) | 0xFFFFFF;
                if (dmaCallbacks[i] != NULL) {
                    dmaCallbacks[i]();
                }
            }
        }
    }

    if ((*dmaIcr & 0xFF000000) == 0x80000000 || (*dmaIcr & 0x8000)) {

        printf("DMA bus error: code=%08x\n", *dmaIcr);

        for (i = 0; i < 7; ++i) {
            printf("MADR[%d]=%08x\n", i, dmaMadr[i * 4]);
        }
    }
}

static void* setIntrDMA(int ch, void (*func)(void))
{
    void (*prev)(void) = dmaCallbacks[ch];

    if (func == prev) {
        return prev;
    }

    if (func != NULL) {
        dmaCallbacks[ch] = func;
        *dmaIcr = (*dmaIcr & 0xFFFFFF) | 0x800000 | (1 << (ch + 16));
    } else {
        dmaCallbacks[ch] = NULL;
        *dmaIcr = ((*dmaIcr & 0xFFFFFF) | 0x800000) & ~(1 << (ch + 16));
    }

    return prev;
}

static void memclr(void (**ptr)(void), int count)
{
    while (count-- != 0) {
        *ptr++ = NULL;
    }
}

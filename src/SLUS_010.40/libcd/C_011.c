#include "common.h"
#include <libcd.h>
#include <stdio.h>

typedef union {
    u_long word;
    u_char bytes[4];
} DmaInterruptReg;

extern volatile u_char* D_80032594;
extern volatile u_long* D_800325AC;
extern volatile DmaInterruptReg* D_800325B0;

typedef struct {
    u_long address;
    u_long block;
    u_long control;
    u_long pad;
} DmaChannel;

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/C_011", StCdInterrupt);

static void CD_memcpy_words(u_long* dst, u_long* src, u_long words)
{
    u_long i;

    for (i = 0; i < words; i++) {
        dst[i] = src[i];
    }
}

void CD_dma_start(int channel, u_long* dst, u_long blocks, u_long words,
    volatile u_long control, u_char enable_irq)
{
    u_char enabled;
    int polls = 0;
    volatile u_long observed;
    volatile u_long* dma;
    u_long value;
    u_long mask;

    while ((*(volatile u_long*)((u_char*)0x1F801088 + (channel << 4))) & 0x01000000) {
        if (polls == 0x10000) {
            printf("DMA STATUS ERROR %x\n",
                (*(volatile u_long*)((u_char*)0x1F801088 + (channel << 4))));
            break;
        }

        polls++;
    }

    if (enable_irq == 1) {
        enabled = D_800325B0->bytes[2];
        enabled |= 1 << channel;
        D_800325B0->bytes[2] = enabled;
        observed = D_800325B0->word;
    } else {
        enabled = D_800325B0->bytes[2];
        enabled &= ~(1 << channel);
        D_800325B0->bytes[2] = enabled;
        observed = D_800325B0->word;
    }

    value = channel << 2;
    value += 3;
    mask = 1;
    mask <<= value;
    dma = &((volatile DmaChannel*)0x1F801080)[channel].address;
    value = *D_800325AC;
    value |= mask;
    *D_800325AC = value;
    *dma++ = (u_long)dst;
    *dma++ = (blocks << 16) | words;

    while (!(*D_80032594 & 0x40)) { }

    *dma = control;
    observed = *dma;
}

static inline int ENCODE_BCD(int n) { return ((n / 10) << 4) + (n % 10); }

CdlLOC* CdIntToPos(int i, CdlLOC* p)
{

    i += 150;
    p->sector = ENCODE_BCD(i % 75);
    p->second = ENCODE_BCD(i / 75 % 60);
    p->minute = ENCODE_BCD(i / 75 / 60);
    return p;
}

int CdPosToInt(CdlLOC* p)
{
    char temp_v1 = p->minute;
    char temp_a2 = p->second;
    char temp_a1 = p->sector;
    return (((((((temp_v1 >> 4) * 0xA) + (temp_v1 & 0xF)) * 0x3C)
                 + (((temp_a2 >> 4) * 0xA) + (temp_a2 & 0xF)))
                * 0x4B)
               + (((temp_a1 >> 4) * 0xA) + (temp_a1 & 0xF)))
         - 0x96;
}

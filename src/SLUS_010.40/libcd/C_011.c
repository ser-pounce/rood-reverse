#include "common.h"
#include "libcdInternal.h"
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

extern u_long* StRingBase;
extern int D_800325DC;
extern StHEADER* D_80039CA0;
extern volatile u_long* D_800325B4;
extern volatile u_long* D_800325C4;
extern volatile u_long* D_800325A4;
extern volatile u_long* D_800325A8;
extern volatile u_char* D_8003259C;
extern volatile u_char* D_800325A0;
extern int CdReady(int intr, u_char* result);
static void CD_memcpy_words(u_long* dst, u_long* src, u_long words, int unused);
void CD_dma_start(int channel, u_long* dst, u_long blocks, u_long words,
    volatile u_long control, u_char enable_irq, int unused);
void data_ready_callback(void);

INCLUDE_RODATA("build/src/SLUS_010.40/nonmatchings/libcd/C_011", D_800104F0);

// Matches except one instruction (index 492): the final-sector CD_memcpy_words call loads
// its last argument with `move a3, v1` (reusing the constant from `StFinalSector = 1`);
// the original has `li a3, 1`.
#ifdef NON_MATCHING
void StCdInterrupt(void)
{
    volatile u_short response_status[3];
    CdlLOC sector_position;
    u_char response[8];
    u_long index;
    u_short frame_count;
    short ring_status;
    u_long dma_control;
    int emulation_base;

    if (StFinalSector == 1) {
        return;
    }
    if (StRgb24 && (*D_800325B4 & 0x01000000)) {
        StCdIntrFlag = 1;
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        D_800325DC = 1;
        return;
    }
    if (CdReady(1, response) == 5) {
        return;
    }
    response_status[1] = response[0];
    response_status[2] = response[1];
    if (response_status[1] & 4) {
        D_800325DC = 3;
        return;
    }
    D_80039CA0 = &StRingAddr[StRingIdx1];
    if (*&D_80039CA0->id) {
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        D_800325DC = 4;
        return;
    }
    *D_80032594 = 0;
    *D_800325A0 = 0;
    *D_80032594 = 0;
    *D_800325A0 = 0x80;
    *D_800325A4 = 0x20943;
    *D_800325A8 = 0x1323;
    if (!StSkipLoc) {
        for (index = 0; index < 4; index++) {
            ((u_char*)&sector_position)[index] = *D_8003259C;
        }
        for (index = 0; index < HEADER_SIZE; index++) {
            *D_8003259C;
        }
    }
    dma_control = 0x11000000;
    if ((emulation_base = StEmu_Addr) != 0) {
        CD_memcpy_words((u_long*)D_80039CA0,
            (u_long*)(emulation_base + (StEmu_Idx << 11)), HEADER_SIZE, 0);
    } else {
        CD_dma_start(3, (u_long*)D_80039CA0, 0, HEADER_SIZE, dma_control, 0, 0);
    }
    while (*D_800325C4 & 0x01000000) { }
    D_80039CA0->loc = sector_position;
    *D_800325A4 = 0x20843;
    *D_800325A8 = 0x1325;
    if (StSTART_FLAG == 1) {
        u_long required_frame = StStartFrame;

        if (required_frame) {
            frame_count = D_80039CA0->frameCount;
            if (required_frame != frame_count) {
                *(short*)&D_80039CA0->id = StFREE;
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                return;
            }
            StSTART_FLAG = 0;
        }
    }
    if (*(volatile u_short*)&D_80039CA0->id != 0x160
        || ((D_80039CA0->type >> 10) & 0x1f) != CChannel) {
        if (StEmu_Addr) {
            StEmu_Idx = 0;
        } else {
            *(volatile u_short*)&D_80039CA0->id;
        }
        D_800325DC = 5;
        *(volatile short*)&D_80039CA0->id = StFREE;
        return;
    }
    if (Stsector_offset != D_80039CA0->secCount
        || (Stframe_no && Stframe_no != (frame_count = D_80039CA0->frameCount))) {
        Stframe_no = 0;
        Stsector_offset = 0;
        init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
        StRingIdx1 = StRingIdx2;
        *(short*)&D_80039CA0->id = StFREE;
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        D_800325DC = 6;
        return;
    }
    if (D_80039CA0->secCount == 0) {
        frame_count = D_80039CA0->frameCount;
        Stsector_offset = 0;
        Stframe_no = frame_count;
        if (StEndFrame && (u_long)Stframe_no >= StEndFrame) {
            Stframe_no = 0;
            Stsector_offset = 0;
            init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
            StRingIdx1 = StRingIdx2;
            *(short*)&D_80039CA0->id = StFREE;
            StSTART_FLAG = 1;
            if (StFunc2) {
                StFunc2();
            }
            if (StEmu_Addr) {
                StEmu_Idx++;
            }
            D_800325DC = 7;
            return;
        }
        if ((StRingSize - StRingIdx1 - 1) < D_80039CA0->nSectors) {
            if (!StEndFrame) {
                *(short*)&D_80039CA0->id = StREWIND;
                StSTART_FLAG = 1;
                if (StFunc2) {
                    StFunc2();
                }
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                D_800325DC = 8;
                return;
            }
            ring_status = StRingAddr[0].id;
            if (ring_status) {
                *(short*)&D_80039CA0->id = StFREE;
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                D_800325DC = 9;
                return;
            }
            *(short*)&D_80039CA0->id = StREWIND;
            {
                u_long* destination = (u_long*)StRingAddr;
                u_long* source = (u_long*)D_80039CA0;

                StRingIdx1 = 0;
                for (index = 0; index < HEADER_SIZE; index++) {
                    *destination++ = *source++;
                }
            }
            D_80039CA0 = StRingAddr;
        }
        StRingIdx2 = StRingIdx1;
    }
    D_800325DC = 10;
    Stsector_offset++;
    StRingBase = (u_long*)((u_char*)(StRingAddr + StRingSize)
                           + StRingIdx1 * ((SECTOR_SIZE - HEADER_SIZE) * 4));
    dma_control = 0x11000000;
    if (StRgb24) {
        *D_800325A4 = 0x20943;
        *D_800325A8 = 0x1323;
    } else {
        *D_800325A4 = 0x21020843;
        dma_control = 0x11400100;
    }
    if (D_80039CA0->nSectors - 1 == D_80039CA0->secCount) {
        StFinalSector = 1;
        if ((emulation_base = StEmu_Addr) != 0) {
            CD_memcpy_words(StRingBase,
                (u_long*)(emulation_base + (StEmu_Idx << 11) + 32),
                SECTOR_SIZE - HEADER_SIZE, 1);
            StEmu_Idx++;
        } else {
            CD_dma_start(3, StRingBase, 0, SECTOR_SIZE - HEADER_SIZE, dma_control, 1, 0);
        }
        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;
    } else {
        if ((emulation_base = StEmu_Addr) != 0) {
            CD_memcpy_words(StRingBase,
                (u_long*)(emulation_base + (StEmu_Idx << 11) + 32),
                SECTOR_SIZE - HEADER_SIZE, 0);
            StEmu_Idx++;
        } else {
            CD_dma_start(3, StRingBase, 0, SECTOR_SIZE - HEADER_SIZE, dma_control, 0, 0);
        }
    }
    *D_800325A8 = 0x1325;
    D_80039CA0->id = StBUSY;
    StRingIdx1++;
    if (StEmu_Addr && StFinalSector) {
        data_ready_callback();
    }
}
#else
INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/C_011", StCdInterrupt);
#endif

static void CD_memcpy_words(u_long* dst, u_long* src, u_long words, int unused)
{
    u_long i;

    for (i = 0; i < words; i++) {
        dst[i] = src[i];
    }
}

void CD_dma_start(int channel, u_long* dst, u_long blocks, u_long words,
    volatile u_long control, u_char enable_irq, int unused)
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

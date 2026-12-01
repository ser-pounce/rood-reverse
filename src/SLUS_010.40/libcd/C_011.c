#include "libcdInternal.h"
#include <stdio.h>

typedef union {
    u_long word;
    u_char bytes[4];
} DmaInterruptReg;

#include "libcdRegs.h"
static volatile u_long* DEV5_DELAY = (u_long*)0x1F801018;
static volatile u_long* COMMON_DELAY = (u_long*)0x1F801020;
static volatile u_long* Dma_PCR = (u_long*)0x1F8010F0;
static volatile DmaInterruptReg* Dma_ICR = (DmaInterruptReg*)0x1F8010F4;
static volatile u_long* Dma_CHCR1 = (u_long*)0x1F801098;
static volatile u_long* Dma_MADR1 = (u_long*)0x1F801090;
static volatile u_long* Dma_CHCR2 = (u_long*)0x1F8010A8;
static volatile u_long* Dma_MADR2 = (u_long*)0x1F8010A0;
static volatile u_long* Dma_CHCR3 = (u_long*)0x1F8010B8;
static volatile u_long* Dma_MADR3 = (u_long*)0x1F8010B0;
static volatile u_long* Dma_CHCR5 = (u_long*)0x1F8010D8;
static volatile u_long* Dma_MADR5 = (u_long*)0x1F8010D0;
static volatile u_long* i_reg = (u_long*)0x1F801070;
static volatile u_long* i_mask = (u_long*)0x1F801074;

typedef struct {
    u_long address;
    u_long block;
    u_long control;
    u_long pad;
} DmaChannel;

extern int CdReady(int intr, u_char* result);
static void CD_memcpy_words(u_long* dst, u_long* src, u_long words, int unused);
static void CD_dma_start(int channel, u_long* dst, u_long blocks, u_long words,
    volatile u_long control, u_char enable_irq, int unused);
void data_ready_callback(void);

void StCdInterrupt(void)
{
    static int debug_cause[1] = { 0 };
    static volatile u_short* HeaderArea;
    static int count = 0;
    volatile u_short response_status[3];
    CdlLOC sector_position;
    u_char response[8];
    u_long index;
    short ring_status;
    u_long dma_control;
    u_long* destination;
    u_long* source;

    if (StFinalSector == 1) {
        return;
    }

    if (StRgb24 && (*Dma_CHCR1 & 0x01000000)) {
        StCdIntrFlag = 1;

        if (StEmu_Addr) {
            StEmu_Idx++;
        }

        debug_cause[0] = 1;

        return;
    }

    if (CdReady(1, response) == 5) {
        return;
    }

    response_status[1] = response[0];
    response_status[2] = response[1];

    if (response_status[1] & 4) {
        debug_cause[0] = 3;
        return;
    }

    HeaderArea = (u_short*)&StRingAddr[StRingIdx1];

    if (HeaderArea[0]) {

        if (StEmu_Addr) {
            StEmu_Idx++;
        }

        debug_cause[0] = 4;

        return;
    }

    *HADR0 = 0;
    *HADR3 = 0;
    *HADR0 = 0;
    *HADR3 = 0x80;
    *DEV5_DELAY = 0x20943;
    *COMMON_DELAY = 0x1323;

    if (!StSkipLoc) {
        for (index = 0; index < 4; index++) {
            ((u_char*)&sector_position)[index] = *HADR2;
        }

        for (index = 0; index < HEADER_SIZE; index++) {
            *HADR2;
        }
    }

    dma_control = 0x11000000;

    if (StEmu_Addr != 0) {
        CD_memcpy_words((u_long*)HeaderArea, (u_long*)(StEmu_Addr + (StEmu_Idx << 11)),
            HEADER_SIZE, 0);
    } else {
        CD_dma_start(3, (u_long*)HeaderArea, 0, HEADER_SIZE, dma_control, 0, 0);
    }

    while (*Dma_CHCR3 & 0x01000000) { }

    ((StHEADER*)HeaderArea)->loc = sector_position;
    *DEV5_DELAY = 0x20843;
    *COMMON_DELAY = 0x1325;

    if (StSTART_FLAG == 1 && StStartFrame) {
        if (StStartFrame != HeaderArea[4]) {
            HeaderArea[0] = StFREE;

            if (StEmu_Addr) {
                StEmu_Idx++;
            }

            return;
        }

        StSTART_FLAG = 0;
    }

    if (HeaderArea[0] != 0x160u || ((HeaderArea[1] >> 10) & 0x1f) != CChannel) {

        if (StEmu_Addr) {
            StEmu_Idx = 0;
        } else {
            HeaderArea[0];
        }

        debug_cause[0] = 5;
        HeaderArea[0] = StFREE;

        return;
    }

    if (Stsector_offset != HeaderArea[2] || (Stframe_no && Stframe_no != HeaderArea[4])) {

        Stframe_no = 0;
        Stsector_offset = 0;

        init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);

        StRingIdx1 = StRingIdx2;
        HeaderArea[0] = StFREE;

        if (StEmu_Addr) {
            StEmu_Idx++;
        }

        debug_cause[0] = 6;

        return;
    }

    if (HeaderArea[2] == 0) {

        Stsector_offset = 0;
        Stframe_no = HeaderArea[4];

        if (StEndFrame && (u_long)Stframe_no >= (u_long)StEndFrame) {
            Stframe_no = 0;
            Stsector_offset = 0;

            init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);

            StRingIdx1 = StRingIdx2;
            HeaderArea[0] = StFREE;
            StSTART_FLAG = 1;

            if (StFunc2) {
                StFunc2();
            }

            if (StEmu_Addr) {
                StEmu_Idx++;
            }

            debug_cause[0] = 7;

            return;
        }

        if ((StRingSize - StRingIdx1 - 1) < HeaderArea[3]) {

            if (!StEndFrame) {
                HeaderArea[0] = StREWIND;
                StSTART_FLAG = 1;
                if (StFunc2) {
                    StFunc2();
                }
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                debug_cause[0] = 8;
                return;
            }

            ring_status = StRingAddr[0].id;

            if (ring_status) {
                HeaderArea[0] = StFREE;
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                debug_cause[0] = 9;
                return;
            }

            HeaderArea[0] = StREWIND;
            destination = (u_long*)StRingAddr;
            source = (u_long*)HeaderArea;
            StRingIdx1 = 0;

            for (index = 0; index < HEADER_SIZE; index++) {
                *destination++ = *source++;
            }

            HeaderArea = (u_short*)StRingAddr;
        }

        StRingIdx2 = StRingIdx1;
    }

    debug_cause[0] = 10;
    Stsector_offset++;
    StRingBase = (u_long*)((u_char*)(StRingAddr + StRingSize)
                           + StRingIdx1 * ((SECTOR_SIZE - HEADER_SIZE) * 4));
    dma_control = 0x11000000;

    if (StRgb24) {
        *DEV5_DELAY = 0x20943;
        *COMMON_DELAY = 0x1323;
    } else {
        *DEV5_DELAY = 0x21020843;
        dma_control = 0x11400100;
    }

    if (HeaderArea[3] - 1 == HeaderArea[2]) {

        StFinalSector = 1;

        if (StEmu_Addr != 0) {
            CD_memcpy_words(StRingBase, (u_long*)(StEmu_Addr + (StEmu_Idx << 11) + 32),
                SECTOR_SIZE - HEADER_SIZE, 1);
            StEmu_Idx++;
        } else {
            CD_dma_start(3, StRingBase, 0, SECTOR_SIZE - HEADER_SIZE, dma_control, 1, 0);
        }

        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;

    } else if (StEmu_Addr != 0) {
        CD_memcpy_words(StRingBase, (u_long*)(StEmu_Addr + (StEmu_Idx << 11) + 32),
            SECTOR_SIZE - HEADER_SIZE, 0);
        StEmu_Idx++;
    } else {
        CD_dma_start(3, StRingBase, 0, SECTOR_SIZE - HEADER_SIZE, dma_control, 0, 0);
    }

    *COMMON_DELAY = 0x1325;
    HeaderArea[0] = StBUSY;
    StRingIdx1++;

    if (StEmu_Addr && StFinalSector) {
        data_ready_callback();
    }
}

static void CD_memcpy_words(u_long* dst, u_long* src, u_long words, int unused)
{
    u_long i;

    for (i = 0; i < words; i++) {
        dst[i] = src[i];
    }
}

static void CD_dma_start(int channel, u_long* dst, u_long blocks, u_long words,
    volatile u_long control, u_char enable_irq, int unused)
{
    u_char enabled;
    int polls;
    volatile u_long observed;
    volatile u_long* dma;
    u_long value;
    u_long mask;

    for (polls = 0;
        (*(volatile u_long*)((u_char*)0x1F801088 + (channel << 4))) & 0x01000000;
        polls++) {
        if (polls == 0x10000) {
            printf("DMA STATUS ERROR %x\n",
                (u_int)(*(volatile u_long*)((u_char*)0x1F801088 + (channel << 4))));
            break;
        }
    }

    if (enable_irq == 1) {
        enabled = Dma_ICR->bytes[2];
        enabled |= 1 << channel;
        Dma_ICR->bytes[2] = enabled;
        observed = Dma_ICR->word;
    } else {
        enabled = Dma_ICR->bytes[2];
        enabled &= ~(1 << channel);
        Dma_ICR->bytes[2] = enabled;
        observed = Dma_ICR->word;
    }

    value = channel << 2;
    value += 3;
    mask = 1;
    mask <<= value;
    dma = &((volatile DmaChannel*)0x1F801080)[channel].address;
    value = *Dma_PCR;
    value |= mask;
    *Dma_PCR = value;
    *dma++ = (u_long)dst;
    *dma++ = (blocks << 16) | words;

    while (!(*HADR0 & 0x40)) { }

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

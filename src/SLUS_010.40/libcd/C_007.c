#include "libcdInternal.h"
#include "libcdRegs.h"

u_long StFreeRing(u_long* base)
{
    StHEADER* ring = StRingAddr;
    int first_sector =
        (base - (u_long*)(ring + StRingSize)) / (SECTOR_SIZE - HEADER_SIZE);
    StHEADER* record = ring + first_sector;
    short sectors = record->nSectors;
    short status = record->id;
    int i;

    if (status == StLOCK) {
        for (i = 0; i < sectors; i++) {
            short* header = (void*)(StRingAddr + (i + first_sector));
            *header = StFREE;
        }

        StRingIdx3 = i + first_sector;

        return 0;
    }

    return 1;
}

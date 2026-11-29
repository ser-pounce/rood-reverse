#include "libcdInternal.h"

u_long StFreeRing(u_long* base)
{
    StHEADER* ring = StRingAddr;
    int first_sector =
        (base - (u_long*)(ring + StRingSize)) / (SECTOR_SIZE - (int)sizeof(StHEADER) / 4);
    StHEADER* record = ring + first_sector;
    short sectors = record->nSectors;
    short status = record->id;
    int i;

    if (status == StLOCK) {

        i = 0;

        if (sectors > 0) {
            do {
                short* header = (void*)(StRingAddr + (i + first_sector));
                *header = StFREE;
                i++;
            } while (i < sectors);
        }

        StRingIdx3 = i + first_sector;

        return 0;
    }

    return 1;
}

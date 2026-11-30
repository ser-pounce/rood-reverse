#include "libcdInternal.h"

u_long StGetNext(u_long** addr, u_long** header)
{
    StHEADER* record = &StRingAddr[StRingIdx3];

    if (*(volatile u_short*)&record->id == StREWIND) {
        StRingIdx3 = 0;
        if (StEndFrame) {
            *(volatile short*)&record->id = StFREE;
        }
        record = &StRingAddr[StRingIdx3];
    }

    if (*(volatile u_short*)&record->id != StCOMPLETE) {
        return 1;
    }

    *(volatile short*)&record->id = StLOCK;
    *addr = (u_long*)(StRingAddr + StRingSize) + StRingIdx3 * (SECTOR_SIZE - HEADER_SIZE);
    *header = (u_long*)record;

    return 0;
}

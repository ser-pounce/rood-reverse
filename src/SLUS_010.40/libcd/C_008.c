#include "libcdInternal.h"

void init_ring_status(u_long first_sector, u_long sector_count)
{
    int i = 0;

    if (sector_count) {
        do {
            u_long* header = (void*)(StRingAddr + (i + first_sector));
            *header = 0;
        } while (++i < sector_count);
    }
}

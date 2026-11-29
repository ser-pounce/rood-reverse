#include "libcdInternal.h"

void init_ring_status(u_long first_sector, u_long sector_count)
{
    int i;

    for (i = 0; i < sector_count; ++i) {
        u_long* header = (void*)(StRingAddr + (i + first_sector));
        *header = 0;
    }
}

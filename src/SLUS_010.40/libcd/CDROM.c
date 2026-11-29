#include "common.h"
#include <libcd.h>

extern u_long* StRingAddr;
extern u_long StRingSize;

void StSetRing(u_long* ring_addr, u_long ring_size)
{
    StRingAddr = ring_addr;
    StRingSize = ring_size;
    StClearRing();
}

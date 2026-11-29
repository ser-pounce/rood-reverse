#include "libcdInternal.h"

void StClearRing(void)
{
    StReadIndex = 0;
    StFrameStartIndex = 0;
    StWriteIndex = 0;
    StFrameDmaPending = 0;

    init_ring_status(0, StRingSize);

    StCdIntrFlag = 0;
    StExpectedSector = 0;
    StFrameCount = 0;
}

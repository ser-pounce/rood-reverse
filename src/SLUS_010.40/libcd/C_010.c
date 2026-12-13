#include "libcdInternal.h"
#include "libcdRegs.h"

void StSetMask(u_long mask, u_long start, u_long end)
{
    StSTART_FLAG = mask;
    StStartFrame = start;
    StEndFrame = end;
}

VS_HIDDEN(StSetMask);

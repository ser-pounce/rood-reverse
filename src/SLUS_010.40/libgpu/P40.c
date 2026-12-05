#include "libgpuInternal.h"

void SetDrawStp(DR_STP* stp, int enable)
{
    ((char*)stp)[3] = 2;

    if (enable) {
        stp->code[0] = 0xE6000001;
    } else {
        stp->code[0] = 0xE6000000;
    }

    stp->code[1] = 0;
}

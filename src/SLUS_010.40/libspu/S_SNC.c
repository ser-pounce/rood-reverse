#include "libspuInternal.h"

long SpuSetNoiseClock(long clock)
{
    long value;
    u_short cnt;

    if (clock < 0) {
        value = 0;
    } else if (clock > 0x3F) {
        value = 0x3F;
    } else {
        value = clock;
    }

    cnt = _spu_RXX->rxx.spucnt;
    cnt = (cnt & 0xC0FF) | ((value & 0x3F) << 8);
    _spu_RXX->rxx.spucnt = cnt;

    return value;
}

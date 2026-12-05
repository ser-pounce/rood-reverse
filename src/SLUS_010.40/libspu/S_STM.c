#include "libspuInternal.h"

long SpuSetTransferMode(long mode)
{
    long value;

    switch (mode) {
    case SpuTransferByDMA:
        value = 0;
        break;
    case SpuTransferByIO:
        value = 1;
        break;
    default:
        value = 0;
    }

    _spu_trans_mode = mode;
    _spu_transMode = value;

    return value;
}

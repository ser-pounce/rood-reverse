#include "libspuInternal.h"

void SpuSetCommonMasterVolume(short mvol_left, short mvol_right)
{
    _spu_RXX->rxx.mainVol.left = mvol_left & 0x7FFF;
    _spu_RXX->rxx.mainVol.right = mvol_right & 0x7FFF;
}

#include "libspuInternal.h"

void SpuSetReverbModeDepth(short left, short right)
{
    _spu_RXX->rxx.revVol.left = left;
    _spu_RXX->rxx.revVol.right = right;
    _spu_rev_attr.depth.left = left;
    _spu_rev_attr.depth.right = right;
}

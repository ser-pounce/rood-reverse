#include "libspuInternal.h"

long SpuSetReverb(long onOff)
{
    u_short cnt;

    switch (onOff) {
    case SPU_OFF:
        _spu_rev_flag = SPU_OFF;
        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x80;
        _spu_RXX->rxx.spucnt = cnt;
        break;

    case SPU_ON:
        if (_spu_rev_reserve_wa != onOff && _SpuIsInAllocateArea_(_spu_rev_offsetaddr)) {
            _spu_rev_flag = SPU_OFF;
            cnt = _spu_RXX->rxx.spucnt;
            cnt &= ~0x80;
            _spu_RXX->rxx.spucnt = cnt;
        } else {
            _spu_rev_flag = onOff;
            cnt = _spu_RXX->rxx.spucnt;
            cnt |= 0x80;
            _spu_RXX->rxx.spucnt = cnt;
        }

        break;
    }

    return _spu_rev_flag;
}

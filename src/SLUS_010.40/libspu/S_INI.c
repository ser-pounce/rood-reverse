#include "libspuInternal.h"
#include <libapi.h>
#include <libetc.h>

static char __ps_libinfo__[] = "Ps\x11\0\0\0\x45";

long _spu_EVdma = 0;
long _spu_keystat = 0;
long _spu_trans_mode = 0;
long _spu_rev_flag = 0;
long _spu_rev_reserve_wa = 0;
long _spu_rev_offsetaddr = 0;
SpuReverbAttr _spu_rev_attr = { 0 };
long _spu_RQvoice = 0;
long _spu_RQmask = 0;
u_short _spu_voice_centerNote[24] = {
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
    0xC000,
};
long _spu_env = 0;
long _spu_isCalled = 0;

void _SpuInit(long hot)
{
    int i;

    ResetCallback();
    _spu_init(hot);

    if (hot == 0) {
        for (i = 0; i < 24; ++i) {
            _spu_voice_centerNote[i] = 0xC000;
        }
    }

    SpuStart();

    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr.mode = 0;
    _spu_rev_attr.depth.left = 0;
    _spu_rev_attr.depth.right = 0;
    _spu_rev_attr.delay = 0;
    _spu_rev_attr.feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr[0];

    _spu_FsetRXX(SPU_RXX_REV_WORK_ADDR, _spu_rev_offsetaddr, 0);

    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = NULL;
    _spu_trans_mode = 0;
    _spu_transMode = 0;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

void SpuStart(void)
{
    long event;

    if (_spu_isCalled == 0) {
        _spu_isCalled = 1;

        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        event = OpenEvent(0xF0000009, 0x20, 0x2000, NULL);

        _spu_EVdma = event;

        EnableEvent(event);
        ExitCriticalSection();
    }
}

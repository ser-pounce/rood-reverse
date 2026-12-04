#include "libspuInternal.h"

static inline void _memcpy(void* dst, void* src, u_int size)
{
    char* d = dst;
    char* s = src;

    while (size--) {
        *d++ = *s++;
    }
}

long SpuSetReverbModeType(long mode)
{
    SpuReverbPreset preset;
    int clear;
    u_int enabled;
    u_short cnt;

    clear = 0;

    if (mode & SPU_REV_MODE_CLEAR_WA) {
        mode &= ~SPU_REV_MODE_CLEAR_WA;
        clear = 1;
    }

    if ((u_long)mode >= SPU_REV_MODE_MAX
        || _SpuIsInAllocateArea_(_spu_rev_startaddr[mode])) {
        return SPU_ERROR;
    }

    _spu_rev_attr.mode = mode;
    _spu_rev_offsetaddr = _spu_rev_startaddr[mode];

    _memcpy(&preset, &_spu_rev_param[mode], sizeof(SpuReverbPreset));

    preset.mask = 0;

    switch (mode) {
    case SPU_REV_MODE_ECHO:
        _spu_rev_attr.feedback = 0x7F;
        _spu_rev_attr.delay = 0x7F;
        break;
    case SPU_REV_MODE_DELAY:
        _spu_rev_attr.feedback = 0;
        _spu_rev_attr.delay = 0x7F;
        break;
    default:
        _spu_rev_attr.feedback = 0;
        _spu_rev_attr.delay = 0;
        break;
    }

    enabled = (_spu_RXX->rxx.spucnt & 0x80) != 0;

    if (enabled) {
        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x80;
        _spu_RXX->rxx.spucnt = cnt;
    }

    _spu_RXX->rxx.revVol.left = 0;
    _spu_RXX->rxx.revVol.right = 0;
    _spu_rev_attr.depth.left = 0;
    _spu_rev_attr.depth.right = 0;

    _spu_setReverbAttr(&preset);

    if (clear) {
        SpuClearReverbWorkArea(mode);
    }

    _spu_FsetRXX(SPU_RXX_REV_WORK_ADDR, _spu_rev_offsetaddr, 0);

    if (enabled) {
        cnt = _spu_RXX->rxx.spucnt;
        cnt |= 0x80;
        _spu_RXX->rxx.spucnt = cnt;
    }

    return SPU_SUCCESS;
}

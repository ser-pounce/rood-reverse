#include "libspuInternal.h"
#include <libapi.h>

long SpuClearReverbWorkArea(long mode)
{
    volatile SpuTransferCallbackProc callback;
    long transMode;
    long addr;
    long more;
    long restore;
    u_long size;
    u_long left;

    callback = NULL;
    restore = 0;

    if ((u_long)mode >= SPU_REV_MODE_MAX
        || _SpuIsInAllocateArea_(_spu_rev_startaddr[mode])) {
        return SPU_ERROR;
    }

    if (mode == SPU_REV_MODE_OFF) {
        left = 0x10 << _spu_mem_mode_plus;
        addr = 0xFFF0 << _spu_mem_mode_plus;
    } else {
        left = (0x10000 - _spu_rev_startaddr[mode]) << _spu_mem_mode_plus;
        addr = _spu_rev_startaddr[mode] << _spu_mem_mode_plus;
    }

    transMode = _spu_transMode;
    if (_spu_transMode == 1) {
        _spu_transMode = 0;
        restore = 1;
    }

    more = 1;
    if (_spu_transferCallback != NULL) {
        callback = _spu_transferCallback;
        _spu_transferCallback = NULL;
    }

    while (more) {
        if (left > 0x400) {
            size = 0x400;
        } else {
            size = left;
            more = 0;
        }

        _spu_t(SPU_DMA_CMD_SETADDR, addr);
        _spu_t(SPU_DMA_CMD_WRITE);
        _spu_t(SPU_DMA_CMD_EXEC, _spu_zerobuf, size);
        WaitEvent(_spu_EVdma);

        left -= 0x400;
        addr += 0x400;
    }

    if (restore) {
        _spu_transMode = transMode;
    }

    if (callback != NULL) {
        _spu_transferCallback = callback;
    }

    return SPU_SUCCESS;
}

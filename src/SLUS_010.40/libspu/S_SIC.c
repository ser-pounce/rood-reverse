#include "libspuInternal.h"

extern void _SpuCallback(void (*func)(void));

SpuIRQCallbackProc SpuSetIRQCallback(SpuIRQCallbackProc func)
{
    SpuIRQCallbackProc old = _spu_IRQCallback;

    if (func != old) {
        _spu_IRQCallback = func;
        _SpuCallback(func);
    }

    return old;
}

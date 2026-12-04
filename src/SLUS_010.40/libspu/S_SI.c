#include "libspuInternal.h"
#include <stdio.h>

long SpuSetIRQ(long onOff)
{
    u_int timeout;

    if (onOff == SPU_OFF || onOff == SPU_RESET) {

        _spu_RXX->rxx.spucnt &= ~0x40;
        timeout = 0;

        while (_spu_RXX->rxx.spucnt & 0x40) {
            if (++timeout > SPU_TIMEOUT) {
                printf("SPU:T/O [%s]\n", "wait (IRQ/ON)");
                return SPU_ERROR;
            }
        }
    }

    if (onOff == SPU_ON || onOff == SPU_RESET) {

        _spu_RXX->rxx.spucnt |= 0x40;
        timeout = 0;

        while (!(_spu_RXX->rxx.spucnt & 0x40)) {
            if (++timeout > SPU_TIMEOUT) {
                printf("SPU:T/O [%s]\n", "wait (IRQ/OFF)");
                return SPU_ERROR;
            }
        }
    }

    return onOff;
}

#include "spu.h"

u_long SpuWrite(u_char* addr, u_long size)
{
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw(addr, size);
    if (_spu_transferCallback == NULL) {
        D_80030894 = 0;
    }
    return size;
}

#include "libpadInternal.h"
#include "src/SLUS_010.40/libapi/libapiInternal.h"

extern int _padSioState;
extern volatile padIntr* _padVsyncParam;
extern volatile padSio* D_80033600;
extern int (*D_80033624[])(padPort*);
extern int D_8003FC00[];

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", PadEnableCom);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padSetVsyncParam);

int func_8002BDE8(void)
{
    if (!(_padVsyncParam->mask & 1) || !(_padVsyncParam->stat & 1)) {
        return 0;
    }

    if (_padFuncIntGun != NULL) {
        _padFuncIntGun();
    }

    return 1;
}

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", func_8002BE50);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padChkVsync);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padStartCom);

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, D_8003FC00);
    ExitCriticalSection();
}

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padInitSioMode);

void func_8002C438(padPort* port)
{
    int ret;
    int* index;
    int (*func)(padPort*);

    index = &_padSioState;

    do {
        func = D_80033624[*index];
    } while (0);

    *index += 1;
    ret = func(port);

    if (ret >= 0) {
        if ((_padSioState != 0) && ((_padSioState != 3) || (*port->unk3C != 128))) {
            setRC2wait(60);

            if (_padClrIntSio0() == 0) {
                _padFuncNextPort(-3);
            }
        }
        if (_padSioState >= 5) {
            --_padSioState;
        }
    } else {
        _padFuncNextPort(ret);
    }
}

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padSioRW);

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padSioRW2);

int _padClrIntSio0(void)
{
    _padVsyncParam->stat = ~0x80;

    while (D_80033600->stat & 0x80) {
        if (chkRC2wait()) {
            return 0;
        }
    }

    D_80033600->ctrl |= 0x10;
    return 1;
}

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libpad/PADMAIN", _padWaitRXready);

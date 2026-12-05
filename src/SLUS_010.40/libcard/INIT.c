#include "libcardInternal.h"
#include <libetc.h>

static char __ps_libinfo__[] = "Ps\x03\0\0\0\x46";

void InitCARD(long val)
{
    int prev;

    ChangeClearPAD(0);
    VSync(0);

    prev = EnterCriticalSection();

    if (ReadInitPadFlag() == 0) {
        val = 0;
    }

    InitCARD2(val);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    _patch_card_info();

    if (prev == 1) {
        ExitCriticalSection();
    }
}

long StartCARD(void)
{
    int prev = EnterCriticalSection();

    StartCARD2();
    ChangeClearPAD(0);

    if (prev == 1) {
        ExitCriticalSection();
    }

    return 0;
}

long StopCARD(void)
{
    StopCARD2();
    _ExitCard();

    return 0;
}

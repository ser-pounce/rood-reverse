#include "libetcInternal.h"
#include "src/SLUS_010.40/libapi/libapiInternal.h"

static char __ps_libinfo__[] = "Ps\x06\0\0\0\x45";

static volatile long* gpuStatus = (long*)0x1F801814;
static volatile long* hcount = (long*)0x1F801110;
volatile long Hcount = 0;
static long vcountBase = 0;

static void v_wait(long count, long timeout);
void std_out_puts(char* s);

int VSync(int mode)
{
    volatile long count;
    long elapsed;
    long status = *gpuStatus;

    do {
        count = *hcount;
    } while (count != *hcount);

    elapsed = (count - Hcount) & 0xFFFF;

    if (mode < 0) {
        return Vcount;
    }

    if (mode == 1) {
        return elapsed;
    }

    v_wait(mode > 0 ? vcountBase + (mode - 1) : vcountBase, mode > 0 ? mode - 1 : 0);

    status = *gpuStatus;

    v_wait(Vcount + 1, 1);

    if (status & 0x400000) {
        while (!((status ^ *gpuStatus) & 0x80000000)) { }
    }

    vcountBase = Vcount;

    do {
        Hcount = *hcount;
    } while (Hcount != *hcount);

    return elapsed;
}

static void v_wait(long count, long timeout)
{
    volatile long t = timeout << 15;

    while (Vcount < count) {
        if (--t == -1) {
            std_out_puts("VSync: timeout\n");
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

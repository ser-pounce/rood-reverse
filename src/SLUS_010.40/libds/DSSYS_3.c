#include "src/SLUS_010.40/libcd/libcdInternal.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"

#define ITOB(n) ((((n) / 10) << 4) + ((n) % 10))
#define BTOI(b) ((((b) >> 4) * 10) + ((b) & 0xF))

int DsMix(DslATV* vol)
{
    CD_vol((CdlATV*)vol);

    return 1;
}

int DsGetSector(void* madr, int size) { return CD_getsector(madr, size) == 0; }

int DsGetSector2(void* madr, int size) { return CD_getsector2(madr, size) == 0; }

int DsDataSync(int mode) { return CD_datasync(mode); }

DslLOC* DsIntToPos(int i, DslLOC* p)
{
    int sec;
    int min;

    i += 150;
    sec = i / 75;
    min = sec / 60;

    p->sector = ITOB(i - sec * 75);
    p->second = ITOB(sec - min * 60);
    p->minute = ITOB(min);

    return p;
}

int DsPosToInt(DslLOC* p)
{
    return ((BTOI(p->minute) * 60 + BTOI(p->second)) * 75 + BTOI(p->sector)) - 150;
}

int DsSetDebug(int level)
{
    int old = CD_debug;

    CD_debug = level;

    return old;
}

DslLOC* DsLastPos(DslLOC* p)
{
    if (p != NULL) {
        *p = *DS_lastpos();

        return p;
    }

    return DS_lastpos();
}

#include "libcdInternal.h"

CdlLOC* CdIntToPos(int i, CdlLOC* p)
{
    int sec;
    int min;

    i += 150;
    sec = i / 75;
    min = sec / 60;

    p->sector = itob(i - sec * 75);
    p->second = itob(sec - min * 60);
    p->minute = itob(min);

    return p;
}

int CdPosToInt(CdlLOC* p)
{
    return (btoi(p->minute) * 60 + btoi(p->second)) * 75 + btoi(p->sector) - 150;
}

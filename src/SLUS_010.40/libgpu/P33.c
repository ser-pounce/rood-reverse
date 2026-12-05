#include "libgpuInternal.h"

void SetDrawTPage(DR_TPAGE* p, int dfe, int dtd, int tpage)
{
    setlen(p, 1);
    p->code[0] = get_mode(dfe, dtd, tpage);
}

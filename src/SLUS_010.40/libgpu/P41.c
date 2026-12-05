#include "libgpuInternal.h"

void SetDrawMode(DR_MODE* p, int dfe, int dtd, int tpage, RECT* tw)
{
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage);

    if (tw != NULL) {
        p->code[1] = 0xE2000000 | (((tw->y & 0xFF) >> 3) << 15)
                   | (((tw->x & 0xFF) >> 3) << 10) | (((-tw->h & 0xFF) >> 3) << 5)
                   | ((-tw->w & 0xFF) >> 3);
    } else {
        p->code[1] = 0;
    }
}

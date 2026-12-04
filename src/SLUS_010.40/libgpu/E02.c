#include "libgpuInternal.h"

u_short LoadClut2(u_long* clut, int x, int y)
{
    RECT rect;

    setRECT(&rect, x, y, 16, 1);
    LoadImage(&rect, clut);

    return GetClut(x, y);
}

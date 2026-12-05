#include "libetcInternal.h"

static long videoMode = 0;

long SetVideoMode(long mode)
{
    long previousMode = videoMode;

    videoMode = mode;

    return previousMode;
}

long GetVideoMode(void) { return videoMode; }

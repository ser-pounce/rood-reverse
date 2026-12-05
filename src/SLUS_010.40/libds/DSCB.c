#include "common.h"
#include "src/SLUS_010.40/libetc/libetcInternal.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"

DsCallbacks dsCallbacks;
static UNUSED int _0;

DslCB DsSyncCallback(DslCB func)
{
    DslCB old = dsCallbacks.sync;
    dsCallbacks.sync = func;

    return old;
}

DslCB DsReadyCallback(DslCB func)
{
    DslCB old = dsCallbacks.ready;
    dsCallbacks.ready = func;

    return old;
}

DslCB DsStartCallback(DslCB func)
{
    DslCB old = dsCallbacks.start;
    dsCallbacks.start = func;

    return old;
}

void* DsDataCallback(void (*func)()) { return DMACallback(3, func); }

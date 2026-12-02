#include "src/SLUS_010.40/libetc/INTR.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"

extern DslCB DS_cbsync;
extern DslCB DS_cbready;
extern DslCB DS_cbstart;

DslCB DsSyncCallback(DslCB func)
{
    DslCB* cb = &DS_cbsync;
    DslCB old = *cb;
    *cb = func;

    return old;
}

DslCB DsReadyCallback(DslCB func)
{
    DslCB* cb = &DS_cbready;
    DslCB old = *cb;
    *cb = func;

    return old;
}

DslCB DsStartCallback(DslCB func)
{
    DslCB* cb = &DS_cbstart;
    DslCB old = *cb;
    *cb = func;

    return old;
}

void* DsDataCallback(void (*func)()) { return DMACallback(3, func); }

#include "libcdInternal.h"
#include "libcdRegs.h"
#include <libapi.h>
#include <libds.h>

void StUnSetRing(void)
{
    EnterCriticalSection();

    if (DsInitialized == 1) {
        DsDataCallback(NULL);
        DsReadyCallback(NULL);
    } else {
        CdDataCallback(NULL);
        CdReadyCallback(NULL);
    }

    *HADR0 = 0;
    *HADR3 = 0;

    ExitCriticalSection();
}

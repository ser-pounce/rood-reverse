#include "libcdInternal.h"
#include <libapi.h>
#include <libds.h>

extern int DsInitialized;
extern volatile u_char* CdRegIndex;
extern volatile u_char* CdRegRequest;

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

    *CdRegIndex = 0;
    *CdRegRequest = 0;

    ExitCriticalSection();
}

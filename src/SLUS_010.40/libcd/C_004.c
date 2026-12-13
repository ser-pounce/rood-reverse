#include "common.h"
#include <stddef.h>
#include <libcd.h>

int StSkipLoc;
UNUSED int D_80039C84;
CdlLOC StBackLoc;
int StBackFrame;
UNUSED int D_80039C90;
UNUSED int D_80039C94;
void (*StFunc1)();
void (*StFunc2)();

#include "libcdInternal.h"
#include "libcdRegs.h"

void data_ready_callback(void)
{
    StHEADER* record = &StRingAddr[StRingIdx2];
    *(u_short*)&record->id = StCOMPLETE;
    StBackLoc = record->loc;
    StBackFrame = record->frameCount;
    StRingIdx2 = StRingIdx1;

    if (StFunc1) {
        StFunc1();
    }

    StFinalSector = 0;
}

int StGetBackloc(CdlLOC* loc)
{
    int frame;

    if (StSkipLoc == 0) {
        CdIntToPos(CdPosToInt(&StBackLoc) + 1, loc);
        frame = StBackFrame;
    } else {
        frame = -1;
    }

    return frame;
}

VS_HIDDEN(StFunc1);
VS_HIDDEN(StFunc2);

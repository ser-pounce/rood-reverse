#include "common.h"
#include "libcdInternal.h"

extern int StSkipLoc;
extern CdlLOC StBackLoc;
extern int StBackFrame;

void data_ready_callback(void)
{
    StHEADER* record = &StRingAddr[StRingIdx2];
    u_short* id = &record->id;

    *id = StCOMPLETE;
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

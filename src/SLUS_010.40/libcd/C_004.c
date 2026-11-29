#include "common.h"
#include "libcdInternal.h"

extern int StSkipLoc;
extern CdlLOC StBackLoc;
extern int StBackFrame;

INCLUDE_ASM("build/src/SLUS_010.40/nonmatchings/libcd/C_004", data_ready_callback);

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

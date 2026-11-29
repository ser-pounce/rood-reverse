#include "common.h"
#include "libcdInternal.h"

int CD_init(void);
void CD_initintr(void);
int CD_initvol(void);

extern u_char CD_status;
extern CdlLOC D_80032214;

int CdStatus(void) { return CD_status; }

int CdMode(void) { return CD_mode; }

int CdLastCom(void) { return CD_com; }

CdlLOC* CdLastPos(void) { return &D_80032214; }

int CdReset(int mode)
{
    if (mode == 2) {
        CD_initintr();
        return 1;
    }

    if (CD_init() != 0) {
        return 0;
    }

    if (mode == 1) {
        if (CD_initvol() != 0) {
            return 0;
        }
    }
    return 1;
}

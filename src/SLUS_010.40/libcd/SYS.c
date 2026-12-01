#include "libcdInternal.h"

int CD_init(void);
int CD_initvol(void);
void CD_flush(void);
int CD_sync(int mode, u_char* result);
int CD_ready(int mode, u_char* result);
int CD_cw(u_char com, u_char* param, u_char* result, int async);
int CD_vol(CdlATV* volume);
int CD_getsector(void* madr, int size);
int CD_getsector2(void* madr, int size);
int CD_datasync(int mode);
void* DMACallback(int dma, void (*func)());

extern u_char CD_status;
extern int CD_debug;

inline int CdStatus(void) { return CD_status; }

int CdMode(void) { return CD_mode; }

int CdLastCom(void) { return CD_com; }

CdlLOC* CdLastPos(void) { return (CdlLOC*)CD_pos; }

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

void CdFlush(void) { CD_flush(); }

int CdSetDebug(int level)
{
    int old = CD_debug;
    CD_debug = level;

    return old;
}

char* CdComstr(u_char com)
{
    if (com > 0x1B) {
        return "none";
    }

    return (char*)CD_comstr[com];
}

char* CdIntstr(u_char intr)
{
    if (intr > 6) {
        return "none";
    }

    return (char*)CD_intstr[intr];
}

int CdSync(int mode, u_char* result) { return CD_sync(mode, result); }

int CdReady(int mode, u_char* result) { return CD_ready(mode, result); }

CdlCB CdSyncCallback(CdlCB func)
{
    CdlCB old = CD_cbsync;
    CD_cbsync = func;

    return old;
}

CdlCB CdReadyCallback(CdlCB func)
{
    CdlCB old = CD_cbready;
    CD_cbready = func;

    return old;
}

static inline int CD_command(u_char com, u_char* param, u_char* result, int async)
{
    static int setloc[] = { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0 };
    CdlCB old = CD_cbsync;
    int count = 4;

    while (count--) {
        CD_cbsync = NULL;

        if (com != CdlNop && (CdStatus() & CdlStatShellOpen)) {
            CD_cw(CdlNop, NULL, NULL, 0);
        }

        if (param == NULL || setloc[com] == 0 || !CD_cw(CdlSetloc, param, result, 0)) {
            CD_cbsync = old;

            if (!CD_cw(com, param, result, async)) {
                return 0;
            }
        }
    }

    CD_cbsync = old;

    return -1;
}

int CdControl(u_char com, u_char* param, u_char* result)
{
    return CD_command(com, param, result, 0) == 0;
}

int CdControlF(u_char com, u_char* param) { return CD_command(com, param, NULL, 1) == 0; }

int CdControlB(u_char com, u_char* param, u_char* result)
{
    if (CD_command(com, param, result, 0)) {
        return 0;
    }

    return CD_sync(0, result) == CdlComplete;
}

int CdMix(CdlATV* vol)
{
    CD_vol(vol);

    return 1;
}

int CdGetSector(void* madr, int size) { return CD_getsector(madr, size) == 0; }

int CdGetSector2(void* madr, int size) { return CD_getsector2(madr, size) == 0; }

void* CdDataCallback(void (*func)()) { return DMACallback(3, func); }

int CdDataSync(int mode) { return CD_datasync(mode); }

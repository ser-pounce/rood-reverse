#include "common.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"

typedef struct {
    int lastPos;
    int nextPos;
    DslRCB callback;
    int pending;
    int count;
    DslCB oldReadyCallback;
    DslCB oldStartCallback;
    int mode;
    int active;
} DsReadyState;

static DsReadyState dsReady = { 0 };
static UNUSED int _0[3] = { 0, 0, 0 };

static void startCallback(u_char status, u_char* result);
static void readyCallback(u_char status, u_char* result, u_long* unused);
static void restartCallback(u_char status, u_char* result);
static void restart(void);

int DsStartReadySystem(DslRCB func, int count)
{
    if (dsReady.active == 1) {
        return 0;
    }

    dsReady.lastPos = -1;
    dsReady.nextPos = 0;
    dsReady.pending = 0;
    dsReady.callback = func;
    dsReady.count = count;
    dsReady.oldReadyCallback = DsReadyCallback((DslCB)readyCallback);
    dsReady.oldStartCallback = DsStartCallback(startCallback);
    dsReady.active = 1;

    return 1;
}

inline void DsEndReadySystem(void)
{
    if (dsReady.active == 1) {
        DsReadyCallback(dsReady.oldReadyCallback);
        DsStartCallback(dsReady.oldStartCallback);
        DsCommand(DslPause, NULL, NULL, -1);
    }

    dsReady.active = 0;
}

int DsReadySystemMode(int mode)
{
    int old = dsReady.mode;
    dsReady.mode = mode;

    return old;
}

static void readyCallback(u_char status, u_char* result, u_long* unused)
{
    u_long data[3];

    if (dsReady.lastPos == -1) {
        dsReady.lastPos = DsPosToInt(DS_lastpos());
    }

    if (status == DslDataReady) {
        if (DS_lastmode() & DslModeSize1) {
            void* old = DsDataCallback(NULL);
            int pos;

            DsGetSector(data, 3);
            DsDataCallback(old);

            pos = DsPosToInt((DslLOC*)data);

            if (pos != dsReady.lastPos) {
                dsReady.pending = 1;
            } else {
                if (dsReady.callback != NULL && dsReady.nextPos < pos) {
                    dsReady.callback(DslDataReady, result, data);
                    dsReady.nextPos = pos;
                }

                dsReady.lastPos++;
            }
        } else {
            if (dsReady.callback != NULL && dsReady.lastPos > dsReady.nextPos) {
                dsReady.callback(DslDataReady, result, data);
                dsReady.nextPos = dsReady.lastPos;
            }

            dsReady.lastPos++;
        }
    } else if (status == DslDataEnd) {
        if (dsReady.callback != NULL) {
            dsReady.callback(DslDataEnd, result, data);
        }
    } else if (result[0] & 0x10) {

        if (dsReady.mode == 1) {
            DsReadyCallback(NULL);
            return;
        }

        DsReadyCallback(dsReady.oldReadyCallback);
        DsStartCallback(dsReady.oldStartCallback);
        dsReady.active = 0;

        if (dsReady.callback != NULL) {
            dsReady.callback(status, result, data);
        }

        return;

    } else if (DsQueueLen() == 0 && !(result[0] & 0xA0)) {
        dsReady.pending = 1;
    }

    if (dsReady.pending != 1) {
        return;
    }

    if (dsReady.count > 0 || dsReady.count == -1) {
        restart();

        if (dsReady.count > 0) {
            dsReady.count--;
        }
    } else {
        DsEndReadySystem();

        if (dsReady.callback != NULL) {
            dsReady.callback(DslDiskError, result, data);
        }
    }

    dsReady.pending = 0;
}

static void startCallback(u_char status, u_char* result)
{
    if (dsReady.mode == 0 || dsReady.active == 0) {
        return;
    }

    if (status == DslComplete) {
        if (DsQueueLen() == 0) {
            restart();
        }

        return;
    }

    DsReadyCallback(dsReady.oldReadyCallback);
    DsStartCallback(dsReady.oldStartCallback);

    dsReady.active = 0;

    if (dsReady.callback != NULL) {
        dsReady.callback(status, result, NULL);
    }
}

static void restart(void)
{
    DsReadyCallback(NULL);

    dsReady.lastPos = DsPosToInt(DS_lastpos());

    DsPacket(DS_lastmode(), DS_lastpos(), DS_lastread(), restartCallback, -1);
}

static void restartCallback(u_char status, u_char* result)
{
    if (status != DslComplete) {
        return;
    }

    DsReadyCallback((DslCB)readyCallback);
}

int ER_active(void) { return dsReady.active; }

void ER_clear(void)
{
    if (dsReady.active == 1) {
        DsReadyCallback(dsReady.oldReadyCallback);
        DsStartCallback(dsReady.oldStartCallback);
    }

    dsReady.active = 0;
}

#include "common.h"
#include <libds.h>
#include <libetc.h>
#include <stddef.h>

#define VSYNC_TIMEOUT 0x4B0

typedef struct {
    int sectorWords;
    u_long* buf;
    int remaining;
    int mode;
    u_char* result;
    void* oldDataCallback;
    int startTime;
    int lastTime;
    int reading;
} DsReadState;

extern DsReadState dsRead;
extern DslCB dsReadCallback;

int ER_active(void);
void ER_clear(void);
void DS_stop(void);
void DS_restart(void);
int DS_cw_system(u_char com, u_char* param);
void DS_CQ_flush(void);
static void readStartCallback(u_char status, u_char* result);
static void readReadyCallback(u_char status, u_char* result, u_long* unused);
static void readDataCallback(void);
static void readEnd(int abort);

int DsRead(DslLOC* pos, int sectors, u_long* buf, int mode)
{
    DslLOC loc;
    int id;

    if (dsRead.reading == 1) {
        return 0;
    }

    if (ER_active() != 0) {
        return 0;
    }

    dsRead.sectorWords = 0x200;
    dsRead.buf = buf;
    dsRead.remaining = sectors;

    if (pos == NULL) {
        loc = *DsLastPos(NULL);
    } else {
        loc = *pos;
    }

    mode |= DslModeSize1;

    id = DsPacket(mode, &loc, DslReadN, readStartCallback, -1);

    if (id == 0) {
        return 0;
    }

    dsRead.startTime = VSync(-1);

    if (dsRead.mode & 1) {
        dsRead.oldDataCallback = DsDataCallback(readDataCallback);
    }

    dsRead.reading = 1;

    return id;
}

static void readStartCallback(u_char status, u_char* result)
{
    if (status == DslComplete) {
        DsStartReadySystem(readReadyCallback, -1);
    }
}

static void readReadyCallback(u_char status, u_char* result, u_long* unused)
{
    DslCB cb;

    dsRead.lastTime = VSync(-1);

    if (dsRead.mode & 1) {
        if (dsRead.remaining > 0) {
            DsGetSector2(dsRead.buf, dsRead.sectorWords);
            dsRead.result = result;
            return;
        }

        readEnd(1);

        cb = dsReadCallback;

        if (cb == NULL) {
            return;
        }

        if (dsRead.remaining < 0) {
            status = DslDiskError;
        }

        cb(status, result);
    } else {
        if (dsRead.remaining > 0) {
            DsGetSector(dsRead.buf, dsRead.sectorWords);
            dsRead.buf += dsRead.sectorWords;
            dsRead.remaining--;
        }

        if (VSync(-1) > dsRead.startTime + VSYNC_TIMEOUT) {
            dsRead.remaining = -1;
        }

        if (dsRead.remaining != 0) {
            if (VSync(-1) <= dsRead.startTime + VSYNC_TIMEOUT) {
                return;
            }
        }

        readEnd(1);

        cb = dsReadCallback;

        if (cb == NULL) {
            return;
        }

        status = DslComplete;

        if (dsRead.remaining < 0) {
            status = DslDiskError;
        }

        cb(status, result);
    }
}

static void readDataCallback(void)
{
    dsRead.buf += dsRead.sectorWords;
    dsRead.remaining--;

    if (VSync(-1) > dsRead.startTime + VSYNC_TIMEOUT) {
        dsRead.remaining = -1;
    }

    if (dsRead.remaining != 0) {
        if (VSync(-1) <= dsRead.startTime + VSYNC_TIMEOUT) {
            return;
        }
    }

    readEnd(1);

    if (dsReadCallback != NULL) {
        dsReadCallback(dsRead.remaining < 0 ? DslDiskError : DslComplete, dsRead.result);
    }
}

int DsReadSync(u_char* result)
{
    int ret = -1;

    if (VSync(-1) > dsRead.startTime + VSYNC_TIMEOUT) {
        readEnd(1);
    } else {
        ret = dsRead.remaining;
    }

    DsReady(result);

    return ret;
}

DslCB DsReadCallback(DslCB func)
{
    DslCB old = dsReadCallback;
    dsReadCallback = func;

    return old;
}

void DsReadBreak(void) { readEnd(0); }

static void readEnd(int abort)
{
    if (dsRead.reading == 1) {
        if (abort) {
            DS_stop();
            DS_CQ_flush();
            ER_clear();
            DS_restart();
            DS_cw_system(DslPause, NULL);
        } else {
            DsFlush();
        }

        if (dsRead.mode & 1) {
            DsDataCallback(dsRead.oldDataCallback);
        }
    }

    dsRead.reading = 0;
}

void DsReadMode(int mode)
{
    if ((u_int)mode < 2) {
        dsRead.mode = mode;
    }
}

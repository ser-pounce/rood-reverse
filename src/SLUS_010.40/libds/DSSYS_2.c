#include "common.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"

typedef struct {
    int id;
    u_char cmd;
    u_char param[4];
    u_char* paramPtr;
    DslCB callback;
    int count;
} DsCommandEntry;

typedef struct {
    DsCommandEntry entries[8];
    int head;
    int cur;
    int len;
} DsQueue;

typedef struct {
    int id;
    u_char status;
    u_char result[8];
} DsResult;

typedef struct {
    DsResult entries[8];
    int head;
} DsRing;

typedef struct {
    u_char cmd;
    u_char param[4];
    u_char* paramPtr;
    DslCB callback;
} DsStep;

static int dsNeedsPos[32] = { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0,
    0, 0, 0, 1, 0, 0, 0, 0 };
static int dsCommandId = 0;
static UNUSED int _0[3] = { 0, 0, 0 };

static DsResult dsResultTmp;
static DsResult dsResults[3];
static DsQueue dsQueue;
static DsRing dsRing;
static UNUSED int _1;
static UNUSED int _2;
static UNUSED int _3;

void DS_CQ_next(void);
void DS_CQ_complete(u_char status, u_char* result);
int DS_CQ_start(void);
void DS_queue_sync_cb(u_char status, u_char* result);
void DS_ring_push(int id, u_char status, u_char* result);
void DS_queue_vsync_cb(void);
void DS_queue_ready_cb(u_char status, u_char* result);
void DS_queue_start_cb(u_char status, u_char* result);
int DS_status(void);
int DS_system_active(void);
int _DsPacket2(u_char mode, DslLOC* pos, u_char com, DslCB func, int count, int pause);
int DS_lastcom(void);
int DS_shell_open(void);

void DS_CQ_clear(DsCommandEntry* e)
{
    int i;

    e->id = 0;
    e->cmd = 0;

    for (i = 0; i < 4; ++i) {
        e->param[i] = 0;
    }

    e->paramPtr = NULL;
    e->callback = NULL;
    e->count = 0;
}

static inline int ringHead(void) { return dsRing.head; }

static inline int queueLen(void) { return dsQueue.len; }

static inline void queuePush(void) { ++dsQueue.len; }

static inline void resetQueueIndices(void)
{
    dsQueue.cur = 0;
    dsQueue.head = 0;
    dsQueue.len = 0;
}

static inline DsCommandEntry* headEntry(void) { return &dsQueue.entries[dsQueue.head]; }

void DS_CQ_next(void)
{
    int id = dsQueue.entries[dsQueue.head].id;

    do {
        DsCommandEntry* e;
        int i;

        if (dsQueue.len <= 0) {
            break;
        }

        e = headEntry();
        e->id = 0;
        e->cmd = 0;

        for (i = 0; i < 4; ++i) {
            e->param[i] = 0;
        }

        e->paramPtr = NULL;
        e->callback = NULL;
        e->count = 0;

        if (++dsQueue.head >= 8) {
            dsQueue.head = 0;
        }

        --dsQueue.len;
    } while (dsQueue.entries[dsQueue.head].id == id);

    dsQueue.cur = dsQueue.head;
}

inline void DS_CQ_flush(void)
{
    int i;

    dsQueue.len = 0;
    dsQueue.cur = 0;
    dsQueue.head = 0;

    for (i = 0; i < 8; ++i) {
        DsCommandEntry* p = &dsQueue.entries[i];
        int j;

        p->id = 0;
        p->cmd = 0;
        for (j = 0; j < 4; ++j) {
            p->param[j] = 0;
        }
        p->paramPtr = NULL;
        p->callback = NULL;
        p->count = 0;
    }
}

DsCommandEntry* DS_CQ_alloc(void)
{
    int i;

    if (dsQueue.len >= 8) {
        return NULL;
    }

    i = dsQueue.head + dsQueue.len;

    if (i >= 8) {
        i -= 8;
    }

    return &dsQueue.entries[i];
}

void DS_CQ_complete(u_char status, u_char* result)
{
    struct {
        int id;
        DslCB callback;
    } done[8];
    int n;
    int prevId;
    int idx;
    int i;

    for (i = 0; i < 8; ++i) {
        done[i].id = 0;
        done[i].callback = NULL;
    }

    idx = dsQueue.head;
    prevId = 0;
    n = -1;

    for (i = 0; i < dsQueue.len; ++i) {
        int id = dsQueue.entries[idx].id;
        DslCB callback;

        if (id != prevId) {
            DS_ring_push(id, status, result);
            prevId = id;
        }

        callback = dsQueue.entries[idx].callback;

        if (callback != NULL) {
            if (n == -1) {
                n = 0;
                done[n].id = id;
                done[n].callback = callback;
            } else if (done[n].id != id) {
                ++n;
                done[n].id = id;
                done[n].callback = callback;
            }
        }

        if (++idx >= 8) {
            idx = 0;
        }
    }

    DS_CQ_flush();

    for (i = 0; i <= n; ++i) {
        done[i].callback(status, result);
    }
}

static inline DsCommandEntry* currentCommand(void)
{
    return &dsQueue.entries[dsQueue.cur];
}

int DS_CQ_start(void)
{
    DsCommandEntry* e;

    if (DS_system_status(0) != 1) {
        return 0;
    }

    e = &dsQueue.entries[dsQueue.cur];

    if (e->id != 0) {
        return DS_cw(e->cmd, e->paramPtr) != 0;
    }

    return 0;
}

void DS_queue_sync_cb(u_char status, u_char* result)
{
    DsCommandEntry* e = &dsQueue.entries[dsQueue.cur];
    DsCommandEntry* q = dsQueue.entries;
    int sys;

    if (e->id != 0) {
        dsResults[0].id = e->id;
        dsResults[0].status = status;
        rescpy(dsResults[0].result, result);

        switch (status) {
        case 2: {
            int next = dsQueue.cur + 1;
            int idx = next;

            if (next >= 8) {
                idx = 0;
            }

            if (q[idx].id != e->id) {
                DS_ring_push(e->id, 2, result);

                if (e->callback != NULL) {
                    e->callback(2, result);
                }

                DS_CQ_next();
            } else {
                dsQueue.cur = next;

                if (next >= 8) {
                    dsQueue.cur = 0;
                }
            }

            break;
        }

        case 5:
            if (e->count > 0 || e->count == -1) {
                dsQueue.cur = dsQueue.head;

                if (e->count != -1) {
                    --e->count;
                }
            } else {
                DS_ring_push(e->id, 5, result);

                if (e->callback != NULL) {
                    e->callback(5, result);
                }

                DS_CQ_next();
            }

            break;
        }
    }

    if (dsCallbacks.sync != NULL) {
        dsCallbacks.sync(status, result);
    }

    sys = DS_system_status(0);

    if (sys == 1 && dsQueue.len > 0 && DS_system_status(0) == sys) {
        DsCommandEntry* p = currentCommand();

        if (p->id != 0) {
            DS_cw(p->cmd, p->paramPtr);
        }
    }
}

void DS_ring_push(int id, u_char status, u_char* result)
{
    dsRing.entries[dsRing.head].id = id;
    dsRing.entries[dsRing.head].status = status;
    rescpy(dsRing.entries[dsRing.head].result, result);

    if (++dsRing.head >= 8) {
        dsRing.head = 0;
    }
}

int DsInit(void)
{
    int i;
    int j;

    if (DS_system_active()) {
        return 0;
    }

    dsCallbacks.sync = NULL;
    dsCallbacks.ready = NULL;
    dsCallbacks.start = NULL;

    dsResults[0].id = dsResults[1].id = dsResults[2].id = 0;
    dsResults[0].status = dsResults[1].status = dsResults[2].status = 0;

    for (i = 0; i < 8; ++i) {
        dsResults[0].result[i] = 0;
        dsResults[1].result[i] = 0;
        dsResults[2].result[i] = 0;
    }

    for (j = 0; j < 8; ++j) {
        DS_CQ_clear(&dsQueue.entries[j]);
    }

    resetQueueIndices();

    for (i = 0; i < 8; ++i) {
        dsRing.entries[i].id = 0;
    }

    dsRing.head = 0;

    DS_init();
    DS_sync_callback(DS_queue_sync_cb);
    DS_ready_callback(DS_queue_ready_cb);
    DS_start_callback(DS_queue_start_cb);
    DS_vsync_callback(DS_queue_vsync_cb);
    ER_clear();
    DsReadySystemMode(0);

    return 1;
}

int DsReset(void)
{
    int i;
    int j;

    DS_stop();

    dsCallbacks.sync = NULL;
    dsCallbacks.ready = NULL;
    dsCallbacks.start = NULL;

    dsResults[0].id = dsResults[1].id = dsResults[2].id = 0;
    dsResults[0].status = dsResults[1].status = dsResults[2].status = 0;

    for (i = 0; i < 8; ++i) {
        dsResults[0].result[i] = 0;
        dsResults[1].result[i] = 0;
        dsResults[2].result[i] = 0;
    }

    for (j = 0; j < 8; ++j) {
        DS_CQ_clear(&dsQueue.entries[j]);
    }

    resetQueueIndices();

    for (i = 0; i < 8; ++i) {
        dsRing.entries[i].id = 0;
    }

    dsRing.head = 0;

    ER_clear();
    DsReadySystemMode(0);
    DS_restart();

    return 1;
}

void DsClose(void) { DS_close(); }

static inline int newId(void)
{
    int id = ++dsCommandId;

    if (id == 0) {
        return ++dsCommandId;
    }

    return id;
}

static inline int enqueue(u_char cmd, u_char* param, DslCB callback, int count)
{
    DsCommandEntry* e;
    int id;

    if (queueLen() >= 8) {
        return 0;
    }

    id = newId();
    e = DS_CQ_alloc();
    e->id = id;
    e->cmd = cmd;

    if (param != NULL) {
        parcpy(e->param, param);
        e->paramPtr = param;
    } else {
        e->paramPtr = NULL;
    }

    e->callback = callback;
    e->count = count;
    queuePush();

    if (DS_system_status(0) == 1 && dsQueue.entries[dsQueue.cur].id == id) {
        DS_CQ_start();
    }

    return id;
}

int DsCommand(u_char com, u_char* param, DslCB callback, int count)
{
    if (dsNeedsPos[com] != 0) {
        char tmp = param != NULL;

        if (tmp && enqueue(2, param, NULL, 0) == 0) {
            return 0;
        }
    }

    return enqueue(com, param, callback, count);
}

int DsPacket(u_char mode, DslLOC* pos, u_char com, DslCB func, int count)
{
    return _DsPacket2(mode, pos, com, func, count, 1);
}

int _DsPacket2(u_char mode, DslLOC* pos, u_char com, DslCB func, int count, int pause)
{
    DsStep steps[5];
    int n;
    int id;

    for (n = 0; n < 5; ++n) {
        steps[n].cmd = 0;
        steps[n].paramPtr = NULL;
        steps[n].callback = NULL;
    }

    n = 0;

    if (pause) {
        steps[0].cmd = 9;
        n = 1;
    }

    steps[n].cmd = 0xE;
    steps[n].param[0] = mode;
    steps[n].paramPtr = steps[n].param;
    ++n;

    if (DsPosToInt(pos) < 0) {
        return 0;
    }

    steps[n].cmd = 2;
    *(DslLOC*)steps[n].param = *pos;
    steps[n].paramPtr = steps[n].param;
    ++n;

    switch (com) {
    case 0x15:
    case 0x16: {
        DsStep* step;
        DsCommandEntry* e;
        int total;
        int i;

        steps[n].cmd = com;
        steps[n].callback = func;
        step = steps;
        total = n + 1;

        if (queueLen() + total > 8) {
            return 0;
        }

        id = newId();

        for (i = 0; i < total; ++step, ++i) {
            e = DS_CQ_alloc();

            if (e == NULL) {
                return 0;
            }

            e->id = id;
            e->cmd = step->cmd;

            if (step->paramPtr != NULL) {
                parcpy(e->param, step->param);
                e->paramPtr = e->param;
            } else {
                e->paramPtr = NULL;
            }

            e->callback = step->callback;
            e->count = count;
            queuePush();
        }

        if (DS_system_status(0) == 1 && dsQueue.entries[dsQueue.cur].id == id) {
            DS_CQ_start();
        }

        return id;
    }

    case 3:
    case 6:
    case 0x1B: {
        DsStep* step;
        DsCommandEntry* e;
        int total;
        int i;

        steps[n].cmd = com;
        steps[n].callback = func;
        step = steps;
        total = n + 1;

        if (queueLen() + total > 8) {
            return 0;
        }

        id = newId();

        for (i = 0; i < total; ++step, ++i) {
            e = DS_CQ_alloc();

            if (e == NULL) {
                return 0;
            }

            e->id = id;
            e->cmd = step->cmd;

            if (step->paramPtr != NULL) {
                parcpy(e->param, step->param);
                e->paramPtr = e->param;
            } else {
                e->paramPtr = NULL;
            }

            e->callback = step->callback;
            e->count = count;
            queuePush();
        }

        if (DS_system_status(0) == 1 && dsQueue.entries[dsQueue.cur].id == id) {
            DS_CQ_start();
        }

        return id;
    }
    }

    return 0;
}

static inline int ringState(int id)
{
    int idx = ringHead();
    int i;

    for (i = 0; i < 8; ++i) {
        if (dsRing.entries[idx].id == id) {
            return 7;
        }

        if (++idx >= 8) {
            idx = 0;
        }
    }

    if (id < dsRing.entries[ringHead()].id) {
        return 7;
    }

    return 0;
}

static inline DsResult* lastEntry(void)
{
    int idx = ringHead() - 1;

    if (idx < 0) {
        idx = 7;
    }

    if (dsRing.entries[idx].id != 0) {
        dsResultTmp = dsRing.entries[idx];

        return &dsResultTmp;
    }

    return NULL;
}

static inline DsResult* findResult(int id)
{
    int idx = ringHead() - 1;
    int i;

    if (idx < 0) {
        idx = 7;
    }

    if (id != 0) {
        for (i = 0; i < 8; ++i) {
            if (dsRing.entries[idx].id == id) {
                dsResultTmp = dsRing.entries[idx];

                return &dsResultTmp;
            }

            if (--idx < 0) {
                idx = 7;
            }
        }

        return NULL;
    }

    if (dsRing.entries[idx].id != 0) {
        dsResultTmp = dsRing.entries[idx];

        return &dsResultTmp;
    }

    return NULL;
}

int DsSync(int id, u_char* result)
{
    DsResult* r;

    if (id != 0) {
        DS_sync(0);

        if (ringState(id) != 7) {
            return 0;
        }

        r = findResult(id);
    } else {
        r = lastEntry();
    }

    if (r == NULL) {
        return 6;
    }

    rescpy(result, r->result);

    return r->status;
}

static inline int pendingResult(void)
{
    if (dsResults[2].id == 1) {
        return 4;
    }

    return dsResults[1].id == 1;
}

int DsReady(u_char* result)
{
    int which;

    DS_ready(0);

    which = pendingResult();

    if (which == 4) {
        dsResults[2].id = 0;
        rescpy(result, dsResults[2].result);

        return dsResults[2].status;
    }

    if (which == 1) {
        dsResults[1].id = 0;
        rescpy(result, dsResults[1].result);

        return dsResults[1].status;
    }

    return 0;
}

void DsFlush(void)
{
    DS_stop();
    DS_CQ_flush();
    DsEndReadySystem();
    DS_restart();
}

int DsSystemStatus(void)
{
    int status = DS_system_status(0);

    if (status == 1 && DsQueueLen() > 0) {
        status = 2;
    }

    return status;
}

int DsQueueLen(void) { return dsQueue.len; }

u_char DsStatus(void) { return DS_status(); }

int DsShellOpen(void) { return DS_shell_open(); }

u_char DsLastCom(void) { return DS_lastcom(); }

void DS_queue_vsync_cb(void)
{
    int status = DS_system_status(0);

    if (status == 1 && dsQueue.len > 0 && DS_system_status(0) == status) {
        DsCommandEntry* p = currentCommand();

        if (p->id != 0) {
            DS_cw(p->cmd, p->paramPtr);
        }
    }
}

void DS_queue_ready_cb(u_char status, u_char* result)
{
    DsResult* r;

    if (status == 5 && (result[0] & 0x10)) {
        DS_CQ_complete(5, result);
    }

    switch (status) {
    case 1:
    case 5:
        r = &dsResults[1];
        r->id = 1;
        r->status = status;
        rescpy(r->result, result);
        break;

    case 4:
        r = &dsResults[2];
        r->id = 1;
        r->status = status;
        rescpy(r->result, result);
        break;
    }

    if (dsCallbacks.ready != NULL) {
        dsCallbacks.ready(status, result);
    }
}

void DS_queue_start_cb(u_char status, u_char* result)
{
    if (dsCallbacks.start != NULL) {
        dsCallbacks.start(status, result);
    }
}

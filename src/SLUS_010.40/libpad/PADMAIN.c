#include "libpadInternal.h"
#include "src/SLUS_010.40/libapi/libapiInternal.h"

#define MAX_DISABLED_VSYNCS 150

typedef struct {
    void* next;
    long (*handler)(void);
    long (*check)(void);
    int unused;
} padIntrChain;

static long testVsync(void);
static long pollPadsOnVsync(void);
static void advanceSioTransfer(padPort* port);

static char __ps_libinfo__[] = "Ps\x0C\0\0\0\x45";

void (*_padFuncNextPort)(int) = NULL;
void (*_padFuncClrInfo)(padPort*) = NULL;
u_char (*_padFuncGetTxd)(padPort*, int) = NULL;
void (*_padFuncCurrLimit)(padPort*) = NULL;
int (*_padFuncPtr2Port)(padPort*) = NULL;
padPort* (*_padFuncPort2Info)(int) = NULL;
int (*_padFuncSendAuto)(padPort*) = NULL;
int (*_padFuncChkEng)(padPort*) = NULL;
void (*_padFuncRecvAuto)(padPort*) = NULL;
void (*_padFuncClrCmdNo)(padPort*) = NULL;
void (*_padFuncIntGun)(void) = NULL;
void (*_padFuncSetGunPort)(void) = NULL;
void (*_padFuncGetGunPos)(void) = NULL;
padPort* _padInfoDir = NULL;
int _padIntExec = 0;
int _padGunExec = 0;
int _padSioChan = 0;
int _padSioState = 0;
int _padTotalCurr = 0;
int _padModeMtap = 0;
int _padChanStart = 0;
int _padChanStop = 1;
int _padFixResult[2] = { -1, -1 };

static volatile padIntr* intr = (padIntr*)0x1F801070;
static volatile padSio* sio = (padSio*)0x1F801040;
static int vsyncSeen = 0;

static padIntrChain vsyncChain;
static int disabledVsyncs[2];

u_int PadEnableCom(u_int mask)
{
    u_int prev = (_padChanStop << 1) | (_padChanStart == 0);

    if (prev == mask) {
        return prev;
    }

    _padIntExec = 0;

    if (mask & 1) {
        _padChanStart = 0;

        if (disabledVsyncs[0] >= MAX_DISABLED_VSYNCS) {
            _padFuncClrInfo(&_padInfoDir[0]);
        }

        disabledVsyncs[0] = 0;
    } else {
        _padChanStart = 1;
    }

    if (mask & 2) {
        _padChanStop = 1;

        if (disabledVsyncs[1] >= MAX_DISABLED_VSYNCS) {
            _padFuncClrInfo(&_padInfoDir[1]);
        }

        disabledVsyncs[1] = 0;
    } else {
        _padChanStop = 0;
    }

    _padIntExec = 1;

    return prev;
}

void _padSetVsyncParam(void)
{
    vsyncChain.handler = pollPadsOnVsync;
    vsyncChain.check = testVsync;
    vsyncChain.next = NULL;
    vsyncChain.unused = 0;
}

static long testVsync(void)
{
    if (!(intr->mask & 1) || !(intr->stat & 1)) {
        return 0;
    }

    if (_padFuncIntGun != NULL) {
        _padFuncIntGun();
    }

    return 1;
}

static long pollPadsOnVsync(void)
{
    int chan;

    if (sio->ctrl & 2) {
        sio->ctrl = 0;
        return 0;
    }

    vsyncSeen = 1;

    if (_padChanStart && disabledVsyncs[0] < MAX_DISABLED_VSYNCS) {
        disabledVsyncs[0]++;
    }

    if (!_padChanStop && disabledVsyncs[1] < MAX_DISABLED_VSYNCS) {
        disabledVsyncs[1]++;
    }

    if (_padIntExec) {
        chan = _padChanStart;

        if (chan <= _padChanStop) {
            _padSioState = 0;
            _padSioChan = chan;

            if (!_padInitSioMode(&_padInfoDir[chan])) {
                _padFuncNextPort(0xFFFF);
            }

            _padTotalCurr = 0;

            while (_padSioChan <= _padChanStop) {
                advanceSioTransfer(&_padInfoDir[_padSioChan]);
            }

            sio->baud = 0x88;
        }
    }

    return 0;
}

int _padChkVsync(void)
{
    int seen = vsyncSeen;

    vsyncSeen = 0;

    return seen;
}

void _padStartCom(void)
{
    _padIntExec = 0;

    EnterCriticalSection();
    SysDeqIntRP(2, &vsyncChain);
    SysEnqIntRP(2, &vsyncChain);

    intr->stat = ~1;
    intr->mask |= 1;

    ChangeClearRCnt(3, 0);
    ExitCriticalSection();

    _padFuncClrInfo(&_padInfoDir[0]);
    _padFuncClrInfo(&_padInfoDir[1]);

    disabledVsyncs[0] = disabledVsyncs[1] = 0;

    _padIntExec = 1;
}

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &vsyncChain);
    ExitCriticalSection();
}

int _padInitSioMode(padPort* port)
{
    sio->ctrl = 0x40;
    sio->ctrl = 0;
    sio->mode = 0xD;
    sio->baud = 0x88;

    if (port->curId == 8) {
        setRC2wait(80);
    } else {
        setRC2wait(145);
    }

    sio->ctrl = _padSioChan ? 0x3003 : 0x1003;

    if (_padFixResult[_padSioChan] >= 0) {

        while (_padFixResult[_padSioChan] > 0) {
            --_padFixResult[_padSioChan];
            _padFuncRecvAuto(&port->unkC[_padFixResult[_padSioChan]]);
        }

        if (_padFixResult[_padSioChan] == 0) {

            _padFixResult[_padSioChan] = -1;

            _padFuncRecvAuto(port);
            _padFuncClrCmdNo(port);
        }
    }

    if (sio->stat & 0x200) {
        sio->ctrl |= 0x10;

        if (sio->stat & 0x200) {

            while (!chkRC2wait()) { }

            sio->data = 1;

            setRC2wait(2000);

            if (!_padClrIntSio0()) {
                return 0;
            }

            _padWaitRXready();

            sio->data;

            setRC2wait(430);

            while (!(intr->stat & 0x80)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }

            sio->data = 0x42;

            setRC2wait(60);

            if (!_padClrIntSio0()) {
                return 0;
            }

            _padWaitRXready();

            sio->data;

            setRC2wait(430);

            while (!(intr->stat & 0x80)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }

            sio->data = 1;

            setRC2wait(60);

            if (!_padClrIntSio0()) {
                return 0;
            }

            _padWaitRXready();

            sio->data;

            return 0;
        }

        intr->stat = ~0x80;
    }

    if (port->unk50 && port->unk37) {
        return 0;
    }

    return 1;
}

static void advanceSioTransfer(padPort* port)
{
    int ret = _padSioSteps[_padSioState++](port);

    if (ret >= 0) {
        if (_padSioState != 0 && (_padSioState != 3 || port->unk3C[0] != 0x80)) {
            setRC2wait(60);

            if (!_padClrIntSio0()) {
                _padFuncNextPort(-3);
            }
        }

        if (_padSioState >= 5) {
            _padSioState--;
        }
    } else {
        _padFuncNextPort(ret);
    }
}

int _padSioRW(padPort* port, int txd)
{
    int rxd;
    int id;
    u_short baud;
    u_short start;

    if (txd < 0) {
        rxd = sio->data;
        port->unk44 = 0xFF;
        port->unk45 = 1;
        port->unk40[0] = ~txd;

        while (!(sio->stat & 1)) { }

        while (!chkRC2wait()) { }

        sio->data = ~txd;
    } else {
        baud = 0x88;
        id = port->unk3C[0];

        if ((id >> 4) == 8 && port->unk44 >= 9) {
            baud = 0x22;
        }

        start = *RCNT2_COUNT;
        rc2Wait = 430;
        rc2Start = start;

        while (!(sio->stat & 2)) { }

        rxd = sio->data;
        sio->baud = baud;

        while (!(intr->stat & 0x80)) {
            if (chkRC2wait()) {
                return -20;
            }
        }

        sio->data = txd;

        if (baud == 0x22) {
            intr->stat = ~0x80;
            sio->ctrl |= 0x10;
        }

        port->unk45++;
        port->unk3C[port->unk44] = rxd;
        port->unk44++;
    }

    return rxd;
}

int _padSioRW2(padPort* port, int txd)
{
    int rxd;
    int id;
    u_short baud = 0x88;

    id = port->unk3C[0];

    if ((id >> 4) == 8 && port->unk44 >= 9) {
        baud = 0x22;
    }

    do {
    } while (!(sio->stat & 2));

    setRC2wait(400);

    rxd = sio->data;

    if (port->unk44 != 0 || (rxd >> 4) != 8) {
        sio->baud = baud;
    } else {
        sio->baud = 0x22;
    }

    while (!(intr->stat & 0x80)) {
        u_int now = *RCNT2_COUNT;

        if (now < rc2Start) {
            if (*RCNT2_TARGET != 0) {
                now += *RCNT2_TARGET;
            } else {
                now += 0x10000;
            }
        }

        if (*RCNT2_MODE & 0x200) {
            if (now - rc2Start >= rc2Wait) {
                return -2;
            }
        } else {
            if ((now - rc2Start) >> 3 >= rc2Wait) {
                return -2;
            }
        }
    }

    if (port->curId != 8 && _padSioState == 2) {
        setRC2wait(60);

        while (!chkRC2wait()) { }
    }

    sio->data = txd;

    if (_padSioState == 3 && rxd == 0x80) {
        intr->stat = ~0x80;
        sio->ctrl |= 0x10;
    }

    port->unk45++;

    if (port->unk44 != 0xFF) {
        port->unk3C[port->unk44] = rxd;
    }

    port->unk44++;

    return rxd;
}

int _padClrIntSio0(void)
{
    intr->stat = ~0x80;

    while (sio->stat & 0x80) {
        if (chkRC2wait()) {
            return 0;
        }
    }

    sio->ctrl |= 0x10;

    return 1;
}

void _padWaitRXready(void)
{
    do {
    } while (!(sio->stat & 2));
}

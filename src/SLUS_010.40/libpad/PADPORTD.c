#include "libpadInternal.h"
#include <memory.h>

static void dirNextPort(int result);
static void dirClrInfo(padPort* port);
static void dirClrCmdNo(padPort* port);
static u_char dirGetTxd(padPort* port, int tap);
static void dirCurrLimit(padPort* port);
static int dirPtr2Port(padPort* port);
static padPort* dirPort2Info(int port);

static volatile padSio* sio = (padSio*)0x1F801040;

static u_char recvBufs[2][0x23];
static u_char unk40Bufs[2][0x23];
static padPort dirPorts[2];

void PadInitDirect(u_char* pad1, u_char* pad2)
{
    int i;
    padPort* port;

    _padIntExec = 0;
    _padModeMtap = 0;

    _padInitDirSeq();

    _padInfoDir = dirPorts;
    _padFuncNextPort = dirNextPort;
    _padFuncClrInfo = dirClrInfo;
    _padFuncGetTxd = dirGetTxd;
    _padFuncCurrLimit = dirCurrLimit;
    _padFuncPtr2Port = dirPtr2Port;
    _padFuncPort2Info = dirPort2Info;
    _padFuncClrCmdNo = dirClrCmdNo;

    bzero((u_char*)dirPorts, sizeof(dirPorts));

    dirPorts[0].unk30 = pad1;
    dirPorts[1].unk30 = pad2;

    for (i = 0, port = dirPorts; i < 2; ++i, ++port) {
        int j;
        u_char* slot;

        port->unkC = NULL;
        port->unk10 = port;
        port->unk30[0] = 0xFF;
        port->unk30[1] = 0;
        port->unk3C = recvBufs[i];
        port->unk40 = unk40Bufs[i];
        slot = port->unk5D;

        for (j = 0; j < 6; ++j) {
            *slot++ = 0xFF;
        }
    }

    _padSetVsyncParam();

    _padIntExec = 1;
}

static void dirClrInfo(padPort* port)
{
    int i;
    u_char* slot;

    if (!port->unk49) {
        return;
    }

    slot = port->unk5D;
    port->unk49 = 0;
    port->unk46 = 0;
    port->curExId = 0;
    port->unk14 = 0;
    port->unk18 = 0;
    port->idCount = 0;
    port->curExOffs = 0;
    port->curExId = 0;
    port->actCount = 0;
    port->combCount = 0;
    port->idTable = 0;
    port->actTable = NULL;
    port->combTable = 0;

    for (i = 0; i < 6; ++i) {
        *slot++ = 0xFF;
    }
}

static void dirNextPort(int result)
{
    int done;

    do {
        padPort* port = &dirPorts[_padSioChan];

        if (result != -9) {

            if (result == 0) {
                _padFixResult[_padSioChan] = 0;
            } else {
                _dirFailAuto(port, result);
                dirClrCmdNo(port);
            }
        }

        _padSioState = 0;
        sio->ctrl = 0;

        if (++_padSioChan <= _padChanStop) {
            done = _padInitSioMode(&dirPorts[_padSioChan]);
        } else {
            done = 1;
        }

        result = 0xFFFF;

    } while (!done);
}

static void dirClrCmdNo(padPort* port)
{
    port->unk38 = port->unk37;
    port->unk37 = 0;
}

static u_char dirGetTxd(padPort* port, int tap)
{
    int i = port->unk45 - 3;

    switch (port->unk37) {
    case 0:
        if ((i < 6) && (port->unk57[i] == 0)) {
            return 0;
        }

        return i < port->unk34 ? port->unk28[i] : 0;

    case 0x4D:
        return i < port->unk36 ? port->unk2C[i] : 0xFF;

    default:
        return i < port->unk36 ? port->unk2C[i] : 0;
    }
}

static void dirCurrLimit(padPort* port)
{
    int j;

    bzero(port->unk57, 6);

    if (port->curExId != 0 && port->unk28 != NULL) {
        int i;
        int n = port->unk34 < 7 ? port->unk34 : 6;

        for (i = 0; i < port->actCount; ++i) {
            int found = 0;
            int mask = port->actTable[i].size != 0 ? 0xFF : 1;
            u_char* slot = port->unk5D;
            u_char* data = port->unk28;

            for (j = 0; j < n; ++slot, ++j, ++data) {
                if (*slot == i && (*data & mask)) {
                    found = 1;
                    break;
                }
            }

            if (found) {
                int curr = _padTotalCurr + port->actTable[i].curr;

                if (curr <= PadMaxCurr) {
                    _padTotalCurr = curr;
                } else {
                    found = 0;
                }
            }

            if (found) {

                slot = port->unk5D;
                data = port->unk57;

                for (j = 0; j < n; ++j) {
                    if (*slot++ == i) {
                        *data = 1;
                    }
                    ++data;
                }
            }
        }
        return;
    }

    if ((port->curId == 4 || port->curId == 5 || port->curId == 7) && port->curExId == 0
        && port->unk34 >= 2) {
        if ((port->unk28[0] & 0xC0) == 0x40 && (port->unk28[1] & 1)
            && _padTotalCurr + PadCurrCTP1 <= PadMaxCurr) {
            port->unk57[1] = 1;
            port->unk57[0] = 1;
            _padTotalCurr += PadCurrCTP1;
        }
        return;
    }

    if (port->curId == 3) {
        port->unk57[0] = 1;
        return;
    }

    if (port->curExId != 0) {
        return;
    }

    for (j = 0; j < 6; ++j) {
        port->unk57[j] = 1;
    }
}

static int dirPtr2Port(padPort* port)
{
    int i;

    for (i = 0; i < 2; ++i) {
        if (port == &dirPorts[i]) {
            return (i + 1) * 16;
        }
    }

    return 0xFF;
}

static padPort* dirPort2Info(int port) { return port & 0xF0 ? &dirPorts[1] : dirPorts; }

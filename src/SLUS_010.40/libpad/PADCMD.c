#include "libpadInternal.h"

static void loadSendAuto(padPort* port);
static int loadRecvAuto(padPort* port);
static void alignSendAuto(padPort* port);
static int alignRecvAuto(padPort* port);
static void modeSendAuto(padPort* port);
static int modeRecvAuto(padPort* port);
static void func_8002D608(padPort* port);
static void func_8002D61C(padPort* port, int param);
static void func_8002D63C(padPort* port, int param);
static void func_8002D65C(padPort* port, int param);
static void func_8002D67C(padPort* port);

static u_char* combWrite;

void _padSetAct(padPort* port, u_char* data, int len)
{
    port->unk28 = data;
    port->unk34 = len;
}

void _padSetCmd(padPort* port, int cmd, u_char* data, int size)
{
    port->unk37 = cmd;
    port->unk2C = data;
    port->unk36 = size;
}

void _padSendAtLoadInfo(padPort* port)
{
    switch (port->unk46) {
    case 2:
        func_8002D608(port);
        break;

    case 3:
        func_8002D61C(port, port->curExOffs);
        break;

    case 4:
        func_8002D65C(port, port->unk47);
        break;
    }
}

int _padRecvAtLoadInfo(padPort* port)
{
    switch (port->unk46) {
    case 2:
        if (port->unk3C[7] != 0) {
            return 0;
        }

        if (port->idCount == port->unk3C[3] && port->curExOffs == port->unk3C[4]
            && port->actCount == port->unk3C[5] && port->combCount == port->unk3C[6]) {
            port->unkEE = 0;
        } else {
            port->unkEE = 0xFFFF;
        }

        port->idCount = port->unk3C[3];
        port->curExOffs = port->unk3C[4];
        port->curExId = 0;
        port->actCount = port->unk3C[5];
        port->combCount = port->unk3C[6];
        port->unkEC = 0;

        if (port->unkEE != 0) {
            return 0;
        }

        port->unkEB = 0;

        break;

    case 3:
        if (port->unk3C[2] != 0 || port->unk3C[3] != 0) {
            return 0;
        }

        port->curExId = (port->unk3C[4] << 8) + port->unk3C[5];

        if (port->unkEE != port->curExId) {
            port->unkEE = port->curExId;

            return 0;
        }

        port->unkEE = 0xFFFF;
        port->unkEB = 0;
        port->unk47 = 0;

        break;

    case 4:
        if (port->unk3C[2] != 0) {
            return 0;
        }

        if (port->unk3C[3] != 0) {
            return 0;
        }

        port->unkEC += sizeof(padPort_comb) + ((port->unk3C[4] + 3) & ~3);

        if (++port->unk47 >= port->combCount) {
            if (_padGetActSize(port) > 0x80) {

                _padFuncClrInfo(port);

                port->unk46 = 0xFE;
                port->unk49 = 2;

            } else if (port->unkEE != port->unkEC) {

                port->unkEE = port->unkEC;
                port->unk47 = 0;
                port->unkEC = 0;

                return 0;

            } else {

                port->unkEE = 0;
                port->unkEB = 0;
                port->unk46 = 0xFF;

                _padLoadActInfo(port, port->unk63);

                port->unk46 = 2;
            }
        }

        return 0;
    }

    return 1;
}

int _padGetActSize(padPort* port)
{
    return 4 + (port->idCount + 1) / 2 * 4
         + ((port->actCount * sizeof(padPort_act) + 3) & ~3) + port->unkEC;
}

int _padLoadActInfo(padPort* port, u_char* buf)
{
    int ids;
    int acts;

    if (buf == NULL || port->actTable != NULL || _padFuncChkEng(port)) {
        return 0;
    }

    port->unk49 = 4;
    ids = (((int)buf + 3) >> 2) << 2;
    port->idTable = (u_short*)ids;
    port->unk46 = 1;
    port->unk14 = loadSendAuto;
    port->unk18 = loadRecvAuto;
    port->unk47 = 0;
    acts = ids + (port->idCount + 1) / 2 * 4;
    port->actTable = (padPort_act*)acts;
    port->combTable =
        (padPort_comb*)(acts + ((port->actCount * sizeof(padPort_act) + 3) & ~3));

    return 1;
}

static void loadSendAuto(padPort* port)
{
    switch (port->unk46) {
    case 2:
        func_8002D61C(port, port->unk47);
        break;

    case 3:
        func_8002D63C(port, port->unk47);
        break;

    case 4:
        if (port->unk48 == 0) {
            func_8002D65C(port, port->unk47);
        } else {
            func_8002D67C(port);
        }

        break;
    }
}

static int loadRecvAuto(padPort* port)
{
    padPort_act* act;
    padPort_comb* comb;
    u_char* src;
    int n;
    int byte;

    switch (port->unk46) {
    case 2:
        if (port->unk3C[2] != 0 || port->unk3C[3] != 0) {
            return 0;
        }

        port->idTable[port->unk47] = (port->unk3C[4] << 8) + port->unk3C[5];

        if (port->unkEE != port->idTable[port->unk47]) {
            port->unkEE = port->idTable[port->unk47];
            return 0;
        }

        port->unkEE = 0;
        port->unkEB = 0;

        if (++port->unk47 < port->idCount) {
            return 0;
        }

        port->unk47 = 0;
        break;

    case 3:
        if (port->unk3C[2] != 0 || port->unk3C[3] != 0) {
            return 0;
        }

        act = &port->actTable[port->unk47];

        if (act->func == port->unk3C[4] && act->sub == (port->unk3C[5] & 0x7F)
            && act->size == port->unk3C[6] && act->curr == port->unk3C[7]
            && act->sign == (byte = port->unk3C[5]) >> 7) {
            port->unkEE = 0;
        } else {
            port->unkEE = 0xFFFF;
        }

        act->func = port->unk3C[4];
        act->sub = port->unk3C[5] & 0x7F;
        act->size = port->unk3C[6];
        act->curr = port->unk3C[7];
        byte = port->unk3C[5];
        act->sign = byte >> 7;

        if (port->unkEE != 0) {
            return 0;
        }

        port->unkEB = 0;

        if (++port->unk47 < port->actCount) {
            return 0;
        }

        port->unk47 = 0;
        port->unk48 = 0;
        break;

    case 4:
        if (port->unk3C[2] != 0) {
            port->unk48 = 0;
            return 0;
        }

        comb = &port->combTable[port->unk47];

        if (port->unk48 == 0) {
            comb->count = port->unk48 = port->unk3C[4];
            n = 3;
            src = &port->unk3C[5];

            if (port->unk47 == 0) {
                combWrite = comb->list = (u_char*)&port->combTable[port->combCount];
            } else {
                combWrite = comb->list = comb[-1].list + ((comb[-1].count + 3) & ~3);
            }
        } else {
            n = 5;
            src = &port->unk3C[3];
        }

        while (n--) {
            if (port->unk48 == 0) {
                break;
            }

            if (combWrite >= &port->unk63[sizeof(port->unk63)]) {
                port->unk47 = 0;
                port->unk48 = 0;
                return 0;
            }

            if (*combWrite != *src) {
                port->unkEE = 0xFFFF;
            }

            *combWrite++ = *src++;
            port->unk48--;
        }

        if (port->unk48 != 0) {
            return 0;
        }

        if (port->unkEE != 0) {
            port->unkEE = 0;
            port->unk48 = 0;
            return 0;
        }

        if (++port->unk47 >= port->combCount) {
            port->unk49 = 6;
            port->unk46 = 0xFE;
            port->unkEB = 0;
            return 0;
        }

        port->unk48 = 0;
        port->unkEB = 0;
        return 0;
    }

    return 1;
}

int _padSetActAlign(padPort* port, u_char* data)
{
    if (_padFuncChkEng(port)) {
        return 0;
    }

    port->unk46 = 1;
    port->unk14 = alignSendAuto;
    port->unk20 = data;
    port->unk18 = alignRecvAuto;

    return 1;
}

static void alignSendAuto(padPort* port)
{
    port->unk2C = port->unk20;
    port->unk37 = 0x4D;
    port->unk36 = 6;
}

static int alignRecvAuto(padPort* port)
{
    int i;

    for (i = 0; i < port->actCount; ++i) {
        int j;
        int count;
        int size;
        u_char* align;

        align = port->unk20;
        count = 0;

        for (j = 0; j < 6; ++j) {
            if (*align++ == i) {
                ++count;
            }
        }

        align = port->unk20;
        size = port->actTable[i].size;

        if (size == 0) {
            size = 1;
        }

        for (j = 0; j < 6; ++j) {
            if (*align++ == i) {
                if (count < size) {
                    port->unk5D[j] = 0xFF;
                    --count;
                } else {
                    port->unk5D[j] = i;
                }
            }
        }
    }

    port->unk46 = 0xFE;

    return 0;
}

int _padSetMainMode(padPort* port, u_char offs, u_char lock)
{
    if (_padFuncChkEng(port)) {
        return 0;
    }

    port->unk46 = 1;
    port->unk14 = modeSendAuto;
    port->unk18 = modeRecvAuto;
    port->unk51[0] = offs;
    port->unk51[1] = lock;
    port->unk53 = offs == port->curExOffs;

    return 1;
}

static void modeSendAuto(padPort* port)
{
    int mode = port->unk46;

    switch (mode) {
    case 2:
        port->unk37 = 0x44;
        port->unk2C = port->unk51;
        port->unk36 = mode;
        break;

    case 3:
        port->unk37 = 0x4D;
        port->unk2C = port->unk5D;
        port->unk36 = 6;
        break;
    }
}

static int modeRecvAuto(padPort* port)
{
    if (port->unk53) {
        if (port->unk46 == 2) {
            return 1;
        }

        port->unk46 = 0xFE;
    } else {
        _padFuncClrInfo(port);
    }

    return 0;
}

void _padCmdParaMode(padPort* port, int mode)
{
    port->unk37 = 0x43;
    port->unk2C = port->unk24;
    port->unk24[0] = mode;
    port->unk36 = 1;
}

static void func_8002D608(padPort* port)
{
    port->unk37 = 0x45;
    port->unk2C = NULL;
    port->unk36 = 0;
}

static void func_8002D61C(padPort* port, int param)
{
    port->unk37 = 0x4C;
    port->unk2C = port->unk24;
    port->unk24[0] = param;
    port->unk36 = 1;
}

static void func_8002D63C(padPort* port, int param)
{
    port->unk37 = 0x46;
    port->unk2C = port->unk24;
    port->unk24[0] = param;
    port->unk36 = 1;
}

static void func_8002D65C(padPort* port, int param)
{
    port->unk37 = 0x47;
    port->unk2C = port->unk24;
    port->unk24[0] = param;
    port->unk36 = 1;
}

static void func_8002D67C(padPort* port)
{
    port->unk37 = 0x4B;
    port->unk2C = NULL;
    port->unk36 = 0;
}

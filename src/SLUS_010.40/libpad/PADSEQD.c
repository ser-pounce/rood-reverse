#include "libpadInternal.h"

static int dirSendAuto(padPort* port);
static void dirRecvAuto(padPort* port);
static int dirChkEng(padPort* port);

void _padInitDirSeq(void)
{
    _padFuncSendAuto = dirSendAuto;
    _padFuncChkEng = dirChkEng;
    _padFuncRecvAuto = dirRecvAuto;
}

static int dirSendAuto(padPort* port)
{
    if (port->unk3C[0] == 0xF3) {
        if (port->curId == 0) {
            _padCmdParaMode(port, 0);
            return 0;
        }

        if (port->unk46 == 0xFF) {
            _padCmdParaMode(port, 0);
            return 0;
        }

        if (port->unk49 == 2) {
            _padFuncClrInfo(port);
        }
    }

    switch (port->unk46) {
    case 0:
        break;

    case 1:
        _padCmdParaMode(port, 1);
        break;

    case 0xFE:
        _padCmdParaMode(port, 0);
        break;

    case 0xFF:
        break;

    default:
        if (port->unk14 != NULL) {
            port->unk14(port);
        } else {
            _padSendAtLoadInfo(port);
        }

        break;
    }

    return 0;
}

static void dirRecvAuto(padPort* port)
{
    int i;
    u_char prev;

    if (!(port->unk3C[0] & 0xF0)) {

        port->unk30[0] = 0xFF;
        port->unk30[1] = 0;
        port->curId = 0;
        port->unk35 = 0;

        _padFuncClrInfo(port);

        return;
    }

    prev = port->curId;
    port->curId = port->unk3C[0] >> 4;

    if (port->curId == 0xF) {
        port->curId = prev;
    } else {
        port->unk30[0] = 0;
        port->unk30[1] = port->unk3C[0];
        port->unk35 = port->unk44;

        for (i = 2; i < port->unk44; ++i) {
            port->unk30[i] = port->unk3C[i];
        }
    }

    if ((port->unk3C[1] == 0 && (port->unk46 != 1 || port->unk14 != NULL)
            && port->unk50 == 0)
        || port->curId != prev) {
        _padFuncClrInfo(port);
    }

    port->unk4A = 0;

    if (port->unk46 == 0xFF) {
        return;
    }

    if (port->unk46 != 0 && port->unk37 == 0) {
        return;
    }

    if ((u_char)(port->unk46 - 2) < 0xFC && port->unk3C[0] != 0xF3) {
        _padFuncClrInfo(port);

        return;
    }

    switch (port->unk46) {
    case 0:
        port->unk49 = 1;
        port->unk46++;
        return;

    case 1:
        port->unk47 = 0;
        port->unk46++;
        return;

    case 0xFE:
        port->unk46 = 0xFF;
        return;
    }

    if (port->unk18 != NULL) {
        port->unk46 += port->unk18(port);
    } else {
        port->unk46 += _padRecvAtLoadInfo(port);
    }
}

void _dirFailAuto(padPort* port, int result)
{
    port->unk4C++;

    if (port->unk46 != 0) {
        if (port->unk46 == 1) {
            if (port->unk4A < 11) {
                port->unk4A++;

                return;
            }
            port->unk49 = 2;
            port->unk46 = 0xFF;

            return;
        }
        if (port->unk4A < 11) {
            port->unk4A++;

            return;
        }
        if (port->unk49 != 0) {
            _padFuncClrInfo(port);
        }
    }

    if (port->unk3C[0] != 0xF3) {
        port->unk30[0] = 0xFF;
        port->unk30[1] = 0;
        port->curId = 0;
        port->unk35 = 0;
    }
}

static int dirChkEng(padPort* port)
{
    int ret;

    if ((port->curExId == 0) || (port->unk46 != 0xFF)) {
        ret = 1;
    } else {
        ret = 0;
    }

    return ret;
}

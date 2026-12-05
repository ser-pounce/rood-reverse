#include "libpadInternal.h"

static int stepAddress(padPort* port);
static int stepCommand(padPort* port);
static int stepIdLength(padPort* port);
static int stepFirstData(padPort* port);
static int stepData(padPort* port);

static int remaining = 0;
static volatile padSio* sio = (padSio*)0x1F801040;
static int tapSend = 0;
static int tapRecv = 0;

int (*_padSioSteps[])(padPort*) = {
    stepAddress,
    stepCommand,
    stepIdLength,
    stepFirstData,
    stepData,
};

static int stepAddress(padPort* port)
{
    tapSend = _padFuncSendAuto(port);
    port->unk3C[0] = 0;

    return _padSioRW(port, -2);
}

static int stepCommand(padPort* port)
{
    if (_padSioChan == _padChanStart && _padGunExec != 0) {
        _padFuncGetGunPos();
        _padFuncSetGunPort();
    }

    if (tapSend != 0) {
        _padFuncSendAuto(&port->unkC[0]);
        _padFuncSendAuto(&port->unkC[1]);
    }

    if (port->unk37 != 0) {
        return _padSioRW2(port, port->unk37);
    }

    return _padSioRW2(port, 0x42);
}

static int stepIdLength(padPort* port)
{
    int ret;

    if (tapSend != 0) {
        _padFuncSendAuto(&port->unkC[2]);
        _padFuncSendAuto(&port->unkC[3]);
    }

    ret = _padSioRW2(port, port->unk37 != 0 ? 0 : _padModeMtap);

    if (ret < 0) {
        return ret;
    }

    remaining = (ret & 0xF) * 2;

    if (remaining == 0) {
        remaining = 0x20;
    }

    return 0;
}

static int stepFirstData(padPort* port)
{
    int ret;

    tapRecv = _padModeMtap != 0 && (port->unk3C[0] >> 4) == 8 && port->unk37 == 0;

    if (!tapRecv) {
        _padFuncCurrLimit(port);
    }

    ret = _padSioRW2(port, _padFuncGetTxd(port, tapRecv));

    if (ret == 0x5A || ret == 0 || ret < 0) {
        return ret;
    }

    return -4;
}

static int stepData(padPort* port)
{
    int i;
    int ch;
    int tap;
    padPort* sub;
    int ret;

    if (tapRecv != 0) {
        _padFuncCurrLimit(port);
    }

    tap = tapRecv;

    if (tap != 0) {
        for (i = -1; i < 4; ++i) {
            if (--remaining <= 0) {
                break;
            }

            if (i >= 0) {
                _padFuncCurrLimit(&port->unkC[i]);
            }

            ret = _padSioRW2(port, _padFuncGetTxd(port, 1));

            if (ret < 0) {
                return ret;
            }

            setRC2wait(60);

            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }

    sub = NULL;
    ch = _padSioChan == 0;

    for (; remaining >= 2; --remaining) {
        if (_padFixResult[ch] < 0) {
            break;
        }

        if (_padFixResult[ch] > 0) {
            sub = &_padInfoDir[ch].unkC[_padFixResult[ch]] - 1;
            _padFuncRecvAuto(sub);
        }

        switch (_padFixResult[ch]) {
        case 4:
            _padFixResult[ch] = 3;
            break;

        case 3:
            _padFuncRecvAuto(sub - 1);
            _padFixResult[ch] = 1;
            break;

        case 0:
        case 1:
            sub = &_padInfoDir[ch];

            _padFuncRecvAuto(sub);
            _padFuncClrCmdNo(sub);

            _padFixResult[ch] = -1;
            break;
        }
        ret = _padSioRW(port, _padFuncGetTxd(port, tap));

        if (ret < 0) {
            return ret;
        }

        setRC2wait(60);

        if (!_padClrIntSio0()) {
            return -3;
        }
    }

    while (--remaining > 0) {

        ret = _padSioRW(port, _padFuncGetTxd(port, tap));

        if (ret < 0) {
            return ret;
        }

        if (sio->baud != 0x22) {

            setRC2wait(60);

            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }

    _padWaitRXready();

    port->unk3C[port->unk44++] = sio->data;

    _padFuncNextPort(0);

    return 0;
}

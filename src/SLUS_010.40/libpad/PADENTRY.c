#include "libpadInternal.h"

int PadChkVsync(void) { return _padChkVsync(); }

void PadStartCom(void) { _padStartCom(); }

void PadStopCom(void) { _padStopCom(); }

int PadChkMtap(int port)
{
    int ret;

    if (_padModeMtap == 0) {
        ret = 0;
    } else {
        ret = _padInfoDir[port >> 4].curId == 8;
    }

    return ret;
}

int PadGetState(int port)
{
    padPort* pad = _padFuncPort2Info(port);

    if ((pad->unk37 == 0) && (pad->unk38 == 0)
        && ((pad == pad->unk10) || (pad->unk39 == 0)) && (pad->unk30[0] == 0)) {
        return pad->unk49;
    }

    switch (pad->unk49) {
    case 2:
        return 1;

    case 3:
        return 1;

    case 6:
        return 4;
    }

    return pad->unk49;
}

int PadInfoMode(int port, int term, int offs)
{
    padPort* pad = _padFuncPort2Info(port);

    switch (term) {
    case InfoModeCurID:
        return pad->curId;

    case InfoModeCurExID:
        return pad->curExId;

    case InfoModeCurExOffs:
        return pad->curExOffs;

    case InfoModeIdTable:
        if (offs < 0) {
            return pad->idCount;
        }

        if (offs < pad->idCount) {
            return pad->idTable[offs];
        }

        return 0;

    case 100:
        return pad->unk4C;
    }

    return 0;
}

int PadInfoAct(int port, int acno, int term)
{
    padPort* pad = _padFuncPort2Info(port);

    if (acno < 0) {
        return pad->actCount;
    }

    if (acno < pad->actCount) {
        padPort_act* act = &pad->actTable[acno];
        switch (term) {
        case InfoActFunc:
            return act->func;

        case InfoActSub:
            return act->sub;

        case InfoActSize:
            return act->size;

        case InfoActCurr:
            return act->curr;

        case InfoActSign:
            return act->sign;
        }
    }

    return 0;
}

int PadInfoComb(int port, int listno, int offs)
{
    padPort* pad = _padFuncPort2Info(port);

    if (listno < 0) {
        return pad->combCount;
    }

    if (listno < pad->combCount) {

        padPort_comb* comb = &pad->combTable[listno];

        if (offs < 0) {
            return comb->count;
        }

        if (offs < comb->count) {
            return comb->list[offs];
        }
    }

    return 0;
}

int PadSetActAlign(int port, u_char* data)
{
    return _padSetActAlign(_padFuncPort2Info(port), data);
}

int PadSetMainMode(int port, int offs, int lock)
{
    return _padSetMainMode(_padFuncPort2Info(port), offs, lock);
}

void PadSetAct(int port, u_char* data, int len)
{
    _padSetAct(_padFuncPort2Info(port), data, len);
}

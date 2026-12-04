#include "libspuInternal.h"

void _spu_setReverbAttr(SpuReverbPreset* preset)
{
    long mask = preset->mask;
    int all = mask == 0;

    if (all || (mask & 0x1)) {
        _spu_RXX->rxx.rev.dAPF1 = preset->regs.dAPF1;
    }

    if (all || (mask & 0x2)) {
        _spu_RXX->rxx.rev.dAPF2 = preset->regs.dAPF2;
    }

    if (all || (mask & 0x4)) {
        _spu_RXX->rxx.rev.vIIR = preset->regs.vIIR;
    }

    if (all || (mask & 0x8)) {
        _spu_RXX->rxx.rev.vCOMB1 = preset->regs.vCOMB1;
    }

    if (all || (mask & 0x10)) {
        _spu_RXX->rxx.rev.vCOMB2 = preset->regs.vCOMB2;
    }

    if (all || (mask & 0x20)) {
        _spu_RXX->rxx.rev.vCOMB3 = preset->regs.vCOMB3;
    }

    if (all || (mask & 0x40)) {
        _spu_RXX->rxx.rev.vCOMB4 = preset->regs.vCOMB4;
    }

    if (all || (mask & 0x80)) {
        _spu_RXX->rxx.rev.vWALL = preset->regs.vWALL;
    }

    if (all || (mask & 0x100)) {
        _spu_RXX->rxx.rev.vAPF1 = preset->regs.vAPF1;
    }

    if (all || (mask & 0x200)) {
        _spu_RXX->rxx.rev.vAPF2 = preset->regs.vAPF2;
    }

    if (all || (mask & 0x400)) {
        _spu_RXX->rxx.rev.mLSAME = preset->regs.mLSAME;
    }

    if (all || (mask & 0x800)) {
        _spu_RXX->rxx.rev.mRSAME = preset->regs.mRSAME;
    }

    if (all || (mask & 0x1000)) {
        _spu_RXX->rxx.rev.mLCOMB1 = preset->regs.mLCOMB1;
    }

    if (all || (mask & 0x2000)) {
        _spu_RXX->rxx.rev.mRCOMB1 = preset->regs.mRCOMB1;
    }

    if (all || (mask & 0x4000)) {
        _spu_RXX->rxx.rev.mLCOMB2 = preset->regs.mLCOMB2;
    }

    if (all || (mask & 0x8000)) {
        _spu_RXX->rxx.rev.mRCOMB2 = preset->regs.mRCOMB2;
    }

    if (all || (mask & 0x10000)) {
        _spu_RXX->rxx.rev.dLSAME = preset->regs.dLSAME;
    }

    if (all || (mask & 0x20000)) {
        _spu_RXX->rxx.rev.dRSAME = preset->regs.dRSAME;
    }

    if (all || (mask & 0x40000)) {
        _spu_RXX->rxx.rev.mLDIFF = preset->regs.mLDIFF;
    }

    if (all || (mask & 0x80000)) {
        _spu_RXX->rxx.rev.mRDIFF = preset->regs.mRDIFF;
    }

    if (all || (mask & 0x100000)) {
        _spu_RXX->rxx.rev.mLCOMB3 = preset->regs.mLCOMB3;
    }

    if (all || (mask & 0x200000)) {
        _spu_RXX->rxx.rev.mRCOMB3 = preset->regs.mRCOMB3;
    }

    if (all || (mask & 0x400000)) {
        _spu_RXX->rxx.rev.mLCOMB4 = preset->regs.mLCOMB4;
    }

    if (all || (mask & 0x800000)) {
        _spu_RXX->rxx.rev.mRCOMB4 = preset->regs.mRCOMB4;
    }

    if (all || (mask & 0x1000000)) {
        _spu_RXX->rxx.rev.dLDIFF = preset->regs.dLDIFF;
    }

    if (all || (mask & 0x2000000)) {
        _spu_RXX->rxx.rev.dRDIFF = preset->regs.dRDIFF;
    }

    if (all || (mask & 0x4000000)) {
        _spu_RXX->rxx.rev.mLAPF1 = preset->regs.mLAPF1;
    }

    if (all || (mask & 0x8000000)) {
        _spu_RXX->rxx.rev.mRAPF1 = preset->regs.mRAPF1;
    }

    if (all || (mask & 0x10000000)) {
        _spu_RXX->rxx.rev.mLAPF2 = preset->regs.mLAPF2;
    }

    if (all || (mask & 0x20000000)) {
        _spu_RXX->rxx.rev.mRAPF2 = preset->regs.mRAPF2;
    }

    if (all || (mask & 0x40000000)) {
        _spu_RXX->rxx.rev.vLIN = preset->regs.vLIN;
    }

    if (all || (mask & 0x80000000)) {
        _spu_RXX->rxx.rev.vRIN = preset->regs.vRIN;
    }
}

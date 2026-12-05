#include "libspuInternal.h"
#include <stdarg.h>
#include <stdio.h>
#include <libapi.h>

static void _spu_FwriteByIO(void* addr, u_int size);
static void _spu_FsetDelayW(void);
static void _spu_FsetDelayR(void);

SpuUnion* _spu_RXX = (SpuUnion*)0x1F801C00;
static volatile long* _spu_madr = (long*)0x1F8010C0;
static volatile long* _spu_bcr = (long*)0x1F8010C4;
static volatile long* _spu_chcr = (long*)0x1F8010C8;
static volatile long* _spu_sys_pcr = (long*)0x1F8010F0;
static volatile long* _spu_delay = (long*)0x1F801014;
u_short _spu_tsa = 0;
int _spu_transMode = 0;
int _spu_addrMode = 0;
int _spu_mem_mode = 2;
int _spu_mem_mode_plus = 3;
int _spu_mem_mode_unit = 8;
int _spu_mem_mode_unitM = 7;
int _spu_inTransfer = 1;
volatile SpuTransferCallbackProc _spu_transferCallback = NULL;
volatile SpuIRQCallbackProc _spu_IRQCallback = NULL;
static u_char _spu_dummy[16] = { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
static int _spu_dma_mode = 0;
static int _spu_transfer_startaddr = 0;
static int _spu_transfer_time = 0;

long _spu_init(long hot)
{
    u_int timeout;
    int i;

    *_spu_sys_pcr |= 0xB0000;

    _spu_RXX->rxx.mainVol.left = 0;
    _spu_RXX->rxx.mainVol.right = 0;
    _spu_RXX->rxx.spucnt = 0;
    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;

    _spu_Fw1ts();

    _spu_RXX->rxx.mainVol.left = 0;
    _spu_RXX->rxx.mainVol.right = 0;
    timeout = 0;

    while (_spu_RXX->rxx.spustat & 0x7FF) {
        if (++timeout > SPU_TIMEOUT) {
            printf("SPU:T/O [%s]\n", "wait (reset)");
            break;
        }
    }

    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX->rxx.dataTrans = 4;
    _spu_RXX->rxx.revVol.left = 0;
    _spu_RXX->rxx.revVol.right = 0;
    _spu_RXX->rxx.keyOff[0] = 0xFFFF;
    _spu_RXX->rxx.keyOff[1] = 0xFFFF;
    _spu_RXX->rxx.revMode[0] = 0;
    _spu_RXX->rxx.revMode[1] = 0;

    for (i = 0; i < 10; ++i) {
        _spu_RQ[i] = 0;
    }

    if (!hot) {
        _spu_RXX->rxx.chanFm[0] = 0;
        _spu_RXX->rxx.chanFm[1] = 0;
        _spu_RXX->rxx.noiseMode[0] = 0;
        _spu_RXX->rxx.noiseMode[1] = 0;
        _spu_RXX->rxx.cdVol.left = 0;
        _spu_RXX->rxx.cdVol.right = 0;
        _spu_RXX->rxx.exVol.left = 0;
        _spu_RXX->rxx.exVol.right = 0;
        _spu_tsa = 0x200;

        _spu_FwriteByIO(_spu_dummy, sizeof(_spu_dummy));

        for (i = 0; i < 24; ++i) {
            _spu_RXX->rxx.voice[i].volume.left = 0;
            _spu_RXX->rxx.voice[i].volume.right = 0;
            _spu_RXX->rxx.voice[i].pitch = 0x3FFF;
            _spu_RXX->rxx.voice[i].addr = 0x200;
            _spu_RXX->rxx.voice[i].adsr[0] = 0;
            _spu_RXX->rxx.voice[i].adsr[1] = 0;
        }

        _spu_RXX->rxx.keyOn[0] = 0xFFFF;
        _spu_RXX->rxx.keyOn[1] = 0xFF;

        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();

        _spu_RXX->rxx.keyOff[0] = 0xFFFF;
        _spu_RXX->rxx.keyOff[1] = 0xFF;

        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }

    _spu_inTransfer = 1;
    _spu_RXX->rxx.spucnt = 0xC000;
    _spu_transferCallback = NULL;
    _spu_IRQCallback = NULL;

    return 0;
}

static void _spu_FwriteByIO(void* addr, u_int size)
{
    u_short status;
    u_int timeout;
    int i;
    int block;
    u_short cnt;
    u_short* p = addr;

    status = _spu_RXX->rxx.spustat & 0x7FF;
    _spu_RXX->rxx.transAddr = _spu_tsa;

    _spu_Fw1ts();

    while (size != 0) {
        if (size <= 0x40) {
            block = size;
        } else {
            block = 0x40;
        }

        for (i = 0; i < block; i += 2) {
            _spu_RXX->rxx.transFifo = *p++;
        }

        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~SPU_TRANS_DMA_READ;
        cnt |= SPU_TRANS_MANUAL_WRITE;
        _spu_RXX->rxx.spucnt = cnt;

        _spu_Fw1ts();

        timeout = 0;

        while (_spu_RXX->rxx.spustat & 0x400) {
            if (++timeout > SPU_TIMEOUT) {
                printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                break;
            }
        }

        _spu_Fw1ts();
        _spu_Fw1ts();

        size -= block;
    }

    cnt = _spu_RXX->rxx.spucnt;
    cnt &= ~SPU_TRANS_DMA_READ;
    _spu_RXX->rxx.spucnt = cnt;
    timeout = 0;

    while ((_spu_RXX->rxx.spustat & 0x7FF) != status) {
        if (++timeout > SPU_TIMEOUT) {
            printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
            break;
        }
    }
}

void _spu_FiDMA(void)
{
    u_int timeout;

    if (_spu_dma_mode == SPU_DMA_MODE_WRITE) {
        _spu_Fw1ts();
    }

    _spu_RXX->rxx.spucnt &= ~SPU_TRANS_DMA_READ;
    timeout = 0;

    while (_spu_RXX->rxx.spucnt & SPU_TRANS_DMA_READ) {
        if (++timeout > SPU_TIMEOUT) {
            break;
        }
    }

    if (_spu_transferCallback) {
        _spu_transferCallback();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

void _spu_Fr_(u_long madr, u_short addr, int blocks)
{
    _spu_RXX->rxx.transAddr = addr;

    _spu_Fw1ts();

    _spu_RXX->rxx.spucnt |= SPU_TRANS_DMA_READ;

    _spu_Fw1ts();
    _spu_FsetDelayR();

    *_spu_madr = madr;
    *_spu_bcr = (blocks << 16) | 0x10;
    _spu_dma_mode = SPU_DMA_MODE_READ;
    *_spu_chcr = 0x01000200;
}

int _spu_t(int cmd, ...)
{
    u_short mode;
    u_int timeout;
    u_int arg;
    u_short cnt;
    long chcr;
    va_list args;

    va_start(args, cmd);

    switch (cmd) {
    case SPU_DMA_CMD_SETADDR:
        arg = va_arg(args, u_int);
        _spu_RXX->rxx.transAddr = _spu_tsa = arg >> _spu_mem_mode_plus;
        break;

    case SPU_DMA_CMD_WRITE:
        _spu_dma_mode = SPU_DMA_MODE_WRITE;
        timeout = 0;

        while (_spu_RXX->rxx.transAddr != _spu_tsa) {
            if (++timeout > SPU_TIMEOUT) {
                return -2;
            }
        }

        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~SPU_TRANS_DMA_READ;
        cnt |= SPU_TRANS_DMA_WRITE;
        _spu_RXX->rxx.spucnt = cnt;

        break;

    case SPU_DMA_CMD_READ:
        _spu_dma_mode = SPU_DMA_MODE_READ;
        timeout = 0;

        while (_spu_RXX->rxx.transAddr != _spu_tsa) {
            if (++timeout > SPU_TIMEOUT) {
                return -2;
            }
        }

        cnt = _spu_RXX->rxx.spucnt;
        cnt |= SPU_TRANS_DMA_READ;
        _spu_RXX->rxx.spucnt = cnt;

        break;

    case SPU_DMA_CMD_EXEC:
        if (_spu_dma_mode == SPU_DMA_MODE_READ) {
            mode = SPU_TRANS_DMA_READ;
        } else {
            mode = SPU_TRANS_DMA_WRITE;
        }

        timeout = 0;

        while ((_spu_RXX->rxx.spucnt & SPU_TRANS_DMA_READ) != mode) {
            if (++timeout > SPU_TIMEOUT) {
                return -2;
            }
        }

        if (_spu_dma_mode == SPU_DMA_MODE_READ) {
            _spu_FsetDelayR();
        } else {
            _spu_FsetDelayW();
        }

        arg = va_arg(args, u_int);

        _spu_transfer_startaddr = arg;
        arg = va_arg(args, u_int);
        _spu_transfer_time = arg / 64;
        _spu_transfer_time += (arg % 64) ? 1 : 0;
        *_spu_madr = _spu_transfer_startaddr;
        *_spu_bcr = (_spu_transfer_time << 16) | 0x10;

        if (_spu_dma_mode == SPU_DMA_MODE_READ) {
            chcr = 0x01000200;
        } else {
            chcr = 0x01000201;
        }

        *_spu_chcr = chcr;

        break;
    }

    return 0;
}

u_int _spu_Fw(u_char* addr, u_int size)
{
    if (_spu_transMode == SpuTransferByDMA) {
        _spu_t(SPU_DMA_CMD_SETADDR, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(SPU_DMA_CMD_WRITE);
        _spu_t(SPU_DMA_CMD_EXEC, addr, size);
    } else {
        _spu_FwriteByIO(addr, size);
    }

    return size;
}

u_int _spu_Fr(u_char* addr, u_int size)
{
    _spu_t(SPU_DMA_CMD_SETADDR, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(SPU_DMA_CMD_READ);
    _spu_t(SPU_DMA_CMD_EXEC, addr, size);

    return size;
}

void _spu_FsetRXX(int reg, u_int value, int isAddr)
{
    if (isAddr == 0) {
        _spu_RXX->raw[reg] = value;
    } else {
        _spu_RXX->raw[reg] = value >> _spu_mem_mode_plus;
    }
}

u_int _spu_FsetRXXa(int reg, u_int addr)
{
    u_short value;

    if (_spu_mem_mode != 0 && addr % _spu_mem_mode_unit != 0) {
        addr += _spu_mem_mode_unit;
        addr &= ~_spu_mem_mode_unitM;
    }

    value = addr >> _spu_mem_mode_plus;

    switch (reg) {
    case -1:
        return value & 0xFFFF;
    case -2:
        return addr;
    default:
        _spu_RXX->raw[reg] = value;
    }

    return addr;
}

u_int _spu_FgetRXXa(int reg, int mode)
{
    u_short value = _spu_RXX->raw[reg];

    switch (mode) {
    case -1:
        return value;
    default:
        return value << _spu_mem_mode_plus;
    }
}

void _spu_FsetPCR(int high)
{
    *_spu_sys_pcr &= ~0x70000;

    if (high) {
        *_spu_sys_pcr |= 0x30000;
    } else {
        *_spu_sys_pcr |= 0x50000;
    }
}

static void _spu_FsetDelayW(void)
{
    *_spu_delay = (*_spu_delay & ~0x0F000000) | 0x20000000;
}

static void _spu_FsetDelayR(void)
{
    *_spu_delay = (*_spu_delay & ~0x0F000000) | 0x22000000;
}

void _spu_Fw1ts(void)
{
    volatile int i;
    volatile int x;

    x = 13;

    for (i = 0; i < 60; ++i) {
        x *= 13;
    }
}

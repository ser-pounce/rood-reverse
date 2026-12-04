#pragma once
#include <stddef.h>
#include <sys/types.h>
#include <libspu.h>

#define SPU_DMA_CMD_READ 0
#define SPU_DMA_CMD_WRITE 1
#define SPU_DMA_CMD_SETADDR 2
#define SPU_DMA_CMD_EXEC 3

#define SPU_DMA_MODE_WRITE 0
#define SPU_DMA_MODE_READ 1

#define SPU_TRANS_STOP 0x00
#define SPU_TRANS_MANUAL_WRITE 0x10
#define SPU_TRANS_DMA_WRITE 0x20
#define SPU_TRANS_DMA_READ 0x30

#define SPU_TIMEOUT 0xF00

#define SPU_RXX_REV_WORK_ADDR 0xD1

typedef struct {
    SpuVolume volume;
    u_short pitch;
    u_short addr;
    u_short adsr[2];
    u_short volumex;
    u_short loopAddr;
} SpuVoiceRegs;

typedef struct {
    u_short dAPF1;
    u_short dAPF2;
    u_short vIIR;
    u_short vCOMB1;
    u_short vCOMB2;
    u_short vCOMB3;
    u_short vCOMB4;
    u_short vWALL;
    u_short vAPF1;
    u_short vAPF2;
    u_short mLSAME;
    u_short mRSAME;
    u_short mLCOMB1;
    u_short mRCOMB1;
    u_short mLCOMB2;
    u_short mRCOMB2;
    u_short dLSAME;
    u_short dRSAME;
    u_short mLDIFF;
    u_short mRDIFF;
    u_short mLCOMB3;
    u_short mRCOMB3;
    u_short mLCOMB4;
    u_short mRCOMB4;
    u_short dLDIFF;
    u_short dRDIFF;
    u_short mLAPF1;
    u_short mRAPF1;
    u_short mLAPF2;
    u_short mRAPF2;
    u_short vLIN;
    u_short vRIN;
} SpuReverbRegs;

typedef struct {
    SpuVoiceRegs voice[24];
    SpuVolume mainVol;
    SpuVolume revVol;
    u_short keyOn[2];
    u_short keyOff[2];
    u_short chanFm[2];
    u_short noiseMode[2];
    u_short revMode[2];
    u_short endx[2];
    u_short unk;
    u_short revWorkAddr;
    u_short irqAddr;
    u_short transAddr;
    u_short transFifo;
    u_short spucnt;
    u_short dataTrans;
    u_short spustat;
    SpuVolume cdVol;
    SpuVolume exVol;
    SpuVolume mainVolx;
    u_short unk2[2];
    SpuReverbRegs rev;
} SpuRegs;

typedef union {
    volatile SpuRegs rxx;
    volatile u_short raw[0x100];
} SpuUnion;

typedef struct {
    u_long addr;
    u_long size;
} SpuMallocRec;

typedef struct {
    long mask;
    SpuReverbRegs regs;
} SpuReverbPreset;

void _SpuInit(long hot);
void _SpuDataCallback(void (*func)(void));
long _spu_init(long hot);
void _spu_FiDMA(void);
void _spu_Fr_(u_long madr, u_short addr, int blocks);
int _spu_t(int cmd, ...);
u_int _spu_Fw(u_char* addr, u_int size);
u_int _spu_Fr(u_char* addr, u_int size);
void _spu_FsetRXX(int reg, u_int value, int isAddr);
u_int _spu_FsetRXXa(int reg, u_int addr);
int _SpuIsInAllocateArea_(u_long addr);
u_int _spu_FgetRXXa(int reg, int mode);
void _spu_FsetPCR(int high);
void _spu_Fw1ts(void);
void _spu_setReverbAttr(SpuReverbPreset* preset);

extern long _spu_EVdma;
extern long _spu_keystat;
extern long _spu_trans_mode;
extern long _spu_rev_flag;
extern long _spu_rev_reserve_wa;
extern long _spu_rev_offsetaddr;
extern SpuReverbAttr _spu_rev_attr;
extern long _spu_RQvoice;
extern long _spu_RQmask;
extern u_short _spu_voice_centerNote[24];
extern long _spu_env;
extern long _spu_isCalled;
extern long _spu_rev_startaddr[];
extern SpuReverbPreset _spu_rev_param[];
extern char _spu_zerobuf[1024];
extern SpuUnion* _spu_RXX;
extern u_short _spu_tsa;
extern int _spu_transMode;
extern int _spu_addrMode;
extern int _spu_mem_mode;
extern int _spu_mem_mode_plus;
extern int _spu_mem_mode_unit;
extern int _spu_mem_mode_unitM;
extern volatile SpuTransferCallbackProc _spu_transferCallback;
extern volatile SpuIRQCallbackProc _spu_IRQCallback;
extern volatile u_short _spu_RQ[10];
extern int _spu_AllocBlockNum;
extern int _spu_AllocLastNum;
extern SpuMallocRec* _spu_memList;
extern int _spu_inTransfer;

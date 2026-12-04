#pragma once
#include "common.h"
#include <stddef.h>
#include <libpad.h>

#define RCNT2_COUNT ((volatile u_short*)0x1F801120)
#define RCNT2_MODE ((volatile u_short*)0x1F801124)
#define RCNT2_TARGET ((volatile u_short*)0x1F801128)

typedef struct {
    u_char func;
    u_char sub;
    u_char size;
    u_char curr;
    u_char sign;
} padPort_act;

typedef struct {
    u_char count;
    u_char* list;
} padPort_comb;

typedef struct padPort {
    u_short* idTable;
    padPort_act* actTable;
    padPort_comb* combTable;
    struct padPort* unkC;
    struct padPort* unk10;
    void (*unk14)(struct padPort*);
    int (*unk18)(struct padPort*);
    char unk1C[0x4];
    u_char* unk20;
    u_char unk24[4];
    u_char* unk28;
    u_char* unk2C;
    u_char* unk30;
    u_char unk34;
    u_char unk35;
    u_char unk36;
    u_char unk37;
    u_char unk38;
    u_char unk39;
    char unk3A[2];
    u_char* unk3C;
    u_char* unk40;
    u_char unk44;
    u_char unk45;
    u_char unk46;
    u_char unk47;
    u_char unk48;
    u_char unk49;
    u_char unk4A;
    char unk4B;
    int unk4C;
    u_char unk50;
    u_char unk51[2];
    u_char unk53;
    char unk54[3];
    u_char unk57[6];
    u_char unk5D[6];
    u_char unk63[0x80];
    u_char idCount;
    u_char curExOffs;
    char unkE5;
    u_short curExId;
    u_char curId;
    u_char actCount;
    u_char combCount;
    u_char unkEB;
    u_short unkEC;
    u_short unkEE;
} padPort;

typedef struct {
    u_char data;
    char unk1[3];
    u_short stat;
    u_short unk6;
    u_short mode;
    u_short ctrl;
    u_short unkC;
    u_short baud;
} padSio;

typedef struct {
    u_long stat;
    u_long mask;
} padIntr;

extern void (*_padFuncNextPort)(int);
extern void (*_padFuncClrInfo)(padPort*);
extern u_char (*_padFuncGetTxd)(padPort*, int);
extern void (*_padFuncCurrLimit)(padPort*);
extern int (*_padFuncPtr2Port)(padPort*);
extern padPort* (*_padFuncPort2Info)(int);
extern int (*_padFuncSendAuto)(padPort*);
extern int (*_padFuncChkEng)(padPort*);
extern void (*_padFuncRecvAuto)(padPort*);
extern void (*_padFuncClrCmdNo)(padPort*);
extern void (*_padFuncIntGun)(void);
extern void (*_padFuncSetGunPort)(void);
extern void (*_padFuncGetGunPos)(void);
extern padPort* _padInfoDir;
extern int _padGunExec;
extern int _padIntExec;
extern int _padSioChan;
extern int _padSioState;
extern int _padTotalCurr;
extern int _padModeMtap;
extern int _padChanStart;
extern int _padChanStop;
extern int _padFixResult[2];
extern int (*_padSioSteps[])(padPort*);

void _padSendAtLoadInfo(padPort* port);
int _padRecvAtLoadInfo(padPort* port);
void _padCmdParaMode(padPort* port, int mode);
void _padSetAct(padPort* port, u_char* data, int len);
void _padSetCmd(padPort* port, int cmd, u_char* data, int size);
int _padGetActSize(padPort* port);
int _padLoadActInfo(padPort* port, u_char* buf);
int _padSetActAlign(padPort* port, u_char* data);
int _padSetMainMode(padPort* port, u_char offs, u_char lock);

int _padChkVsync(void);
void _padStartCom(void);
void _padStopCom(void);
int _padClrIntSio0(void);
int _padSioRW(padPort* port, int txd);
int _padSioRW2(padPort* port, int txd);
void _padWaitRXready(void);
void _padSetVsyncParam(void);
int _padInitSioMode(padPort* port);
void _padInitDirSeq(void);
void _dirFailAuto(padPort* port, int result);

extern u_int rc2Start;
extern u_int rc2Wait;

void setRC2wait(int);
int chkRC2wait(void);

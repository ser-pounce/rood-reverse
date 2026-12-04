#pragma once
#include "common.h"
#include <stddef.h>
#include <libcd.h>

extern CdlCB CD_cbsync;
extern CdlCB CD_cbready;

extern int CD_debug;
VS_HIDDEN(CD_debug);

int CD_vol(CdlATV* volume);
VS_HIDDEN(CD_vol);

int CD_getsector(void* madr, int size);
VS_HIDDEN(CD_getsector);

int CD_getsector2(void* madr, int size);
VS_HIDDEN(CD_getsector2);

int CD_datasync(int mode);
VS_HIDDEN(CD_datasync);

extern u_char CD_pos[4];
VS_HIDDEN(CD_pos);

extern u_char CD_mode;
VS_HIDDEN(CD_mode);

extern u_char CD_com;
VS_HIDDEN(CD_com);

extern int DsInitialized;

extern char const* CD_comstr[];
VS_HIDDEN(CD_comstr);

extern char const* CD_intstr[];
VS_HIDDEN(CD_intstr);

extern StHEADER* StRingAddr;
VS_HIDDEN(StRingAddr);

extern u_long StRingSize;
VS_HIDDEN(StRingSize);

extern u_long* StRingBase;
VS_HIDDEN(StRingBase);

extern int StRgb24;
VS_HIDDEN(StRgb24);

extern int StCdIntrFlag;

extern int StSTART_FLAG;
VS_HIDDEN(StSTART_FLAG);

extern int StStartFrame;
VS_HIDDEN(StStartFrame);

extern int StEndFrame;
VS_HIDDEN(StEndFrame);

extern int StCHANNEL;
VS_HIDDEN(StCHANNEL);

extern int CChannel;
VS_HIDDEN(CChannel);

extern int StEmu_Addr;
VS_HIDDEN(StEmu_Addr);

extern int StEmu_Idx;
VS_HIDDEN(StEmu_Idx);

extern int StSkipLoc;
void data_ready_callback(void);

extern void (*StFunc1)();
VS_HIDDEN(StFunc1);

extern void (*StFunc2)();
VS_HIDDEN(StFunc2);

extern int Stframe_no;
VS_HIDDEN(Stframe_no);

extern short Stsector_offset;
VS_HIDDEN(Stsector_offset);

extern int StFinalSector;
VS_HIDDEN(StFinalSector);

extern int StRingIdx1;
VS_HIDDEN(StRingIdx1);

extern int StRingIdx2;
VS_HIDDEN(StRingIdx2);

extern int StRingIdx3;
VS_HIDDEN(StRingIdx3);

void init_ring_status(u_long first_sector, u_long sector_count);
VS_HIDDEN(init_ring_status);

void StClearRing(void);
VS_HIDDEN(StClearRing);

void StSetMask(u_long mask, u_long start, u_long end);
VS_HIDDEN(StSetMask);

void CD_initintr(void);
VS_HIDDEN(CD_initintr);

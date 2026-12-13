#pragma once
#include "common.h"
#include <stddef.h>
#include <libcd.h>

extern CdlCB CD_cbsync;
extern CdlCB CD_cbready;

extern int CD_debug;
int CD_vol(CdlATV* volume);
int CD_getsector(void* madr, int size);
int CD_getsector2(void* madr, int size);
int CD_datasync(int mode);
extern u_char CD_pos[4];
extern u_char CD_mode;
extern u_char CD_com;
extern int DsInitialized;

extern char const* CD_comstr[];
extern char const* CD_intstr[];
extern StHEADER* StRingAddr;
extern u_long StRingSize;
extern u_long* StRingBase;
extern int StRgb24;
extern int StCdIntrFlag;

extern int StSTART_FLAG;
extern int StStartFrame;
extern int StEndFrame;
extern int StCHANNEL;
extern int CChannel;
extern int StEmu_Addr;
extern int StEmu_Idx;
extern int StSkipLoc;
void data_ready_callback(void);

extern void (*StFunc1)();
extern void (*StFunc2)();
extern int Stframe_no;
extern short Stsector_offset;
extern int StFinalSector;
extern int StRingIdx1;
extern int StRingIdx2;
extern int StRingIdx3;
void init_ring_status(u_long first_sector, u_long sector_count);
void StClearRing(void);
void StSetMask(u_long mask, u_long start, u_long end);
void CD_initintr(void);

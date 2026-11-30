#pragma once
#include <stddef.h>
#include <libcd.h>

extern void (*CD_cbsync)();
extern void (*CD_cbready)();
extern u_char CD_pos[4];
extern u_char CD_mode;
extern u_char CD_com;
extern char const* CD_comstr[];
extern char const* CD_intstr[];
extern StHEADER* StRingAddr;
extern u_long StRingSize;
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
extern void (*StFunc1)();
extern void (*StFunc2)();
extern int Stframe_no;
extern short Stsector_offset;
extern int StFinalSector;
extern int StRingIdx1;
extern int StRingIdx2;
extern int StRingIdx3;

void init_ring_status(u_long first_sector, u_long sector_count);

#pragma once
#include <stddef.h>
#include <libcd.h>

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
extern void (*StFunc1)();
extern void (*StFunc2)();
extern int Stframe_no;
extern short Stsector_offset;
extern int StFinalSector;
extern int StRingIdx1;
extern int StRingIdx2;
extern int StRingIdx3;

void init_ring_status(u_long first_sector, u_long sector_count);

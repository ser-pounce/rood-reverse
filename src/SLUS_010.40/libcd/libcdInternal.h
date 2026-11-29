#pragma once
#include <stddef.h>
#include <libcd.h>

extern StHEADER* StRingAddr;
extern u_long StRingSize;
extern int StCdIntrFlag;
extern int StFrameCount;
extern short StExpectedSector;
extern int StFrameDmaPending;
extern int StWriteIndex;
extern int StFrameStartIndex;
extern int StReadIndex;

void init_ring_status(u_long first_sector, u_long sector_count);

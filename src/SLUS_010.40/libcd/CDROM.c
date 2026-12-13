#include "common.h"
#include <stddef.h>
#include <libcd.h>

UNUSED int D_80039C00;
UNUSED int D_80039C04;
int Stframe_no;
short Stsector_offset;
int StRgb24;
int StCdIntrFlag;
int StCHANNEL;
int StStartFrame;
int CChannel;
int StFinalSector;
int StEmu_Idx;
int StRingIdx1;
int StRingIdx2;
int StRingIdx3;
int StEmu_Addr;
int StEndFrame;
int StSTART_FLAG;
u_long* StRingBase;
StHEADER* StRingAddr;
u_long StRingSize;

#include "libcdInternal.h"
#include "libcdRegs.h"

void StSetRing(u_long* ring_addr, u_long ring_size)
{
    StRingAddr = (StHEADER*)ring_addr;
    StRingSize = ring_size;
    StClearRing();
}

VS_HIDDEN(StRingAddr);
VS_HIDDEN(StRingSize);
VS_HIDDEN(StRingBase);
VS_HIDDEN(StRgb24);
VS_HIDDEN(StSTART_FLAG);
VS_HIDDEN(StStartFrame);
VS_HIDDEN(StEndFrame);
VS_HIDDEN(StCHANNEL);
VS_HIDDEN(CChannel);
VS_HIDDEN(StEmu_Addr);
VS_HIDDEN(StEmu_Idx);
VS_HIDDEN(Stframe_no);
VS_HIDDEN(Stsector_offset);
VS_HIDDEN(StFinalSector);
VS_HIDDEN(StRingIdx1);
VS_HIDDEN(StRingIdx2);
VS_HIDDEN(StRingIdx3);

#pragma once
#include "common.h"
#include "2842C.h"

short clamp(short arg0, int arg1, int arg2);
void setParticleEffect(int arg0);
void func_80090EEC(void);
void setParticleEffectDrift(int);
void setParticleEffectIntensity(int);
void setParticleEffectDirection(int, int);
void func_80091378(void);
int setParticleEffectSound(int);
void setBackgroundOffset(int, int);
void renderBackground(BackgroundLayout*, int, int, int);
void func_800918E8(int);
void* func_8009195C(int arg0);
int showGeometryObject(int);
int hideGeometryObject(int);
int swapGeometryFlags(int, int);
int adjustGeometryObjectDepth(int, int);
int cullGeometryObject(int arg0);
void func_80091B04(void);
void func_80092548(void);
int startRoomTask(int);
int func_80092A18(void);
int toggleRoomTaskPaused(int);
int isRoomTaskRunning(int);
void finishRoomTask(int);
void func_80093824(int arg0);
void func_800938AC(int);
void func_80093914(int arg0);
void func_80093A14(void);
void func_80093A70(void);
void func_80093AB4(void);
int func_80093B04(SVECTOR* arg0);
int func_80093B68(int arg0, int arg1, u_int arg2, int arg3);
int func_80093F24(int arg0);
int func_80093FEC(int arg0, int arg1, int arg2, int arg3);
void func_80095B70(int);
void func_80095B7C(int arg0, int arg1);
void func_8009627C(void);
int func_80096768(int arg0, int arg1, int arg2);
void func_80096FF0(int arg0);
void func_800971D4(void);
void func_8009722C(void);
void func_800941FC(void);
int renderBattleAbilityTimingResult(int arg0);

#pragma once
#include "common.h"
#include "30DB0.h"

extern u_char D_800E8F90[];

// Avoids breaking .bss order
#ifndef VS_30DB0_INCLUDE
extern D_800F2458_t D_800F2458;
extern char D_800F49E4;
#endif

void func_80099960(void* arg0);
int func_80099D6C(int);
int func_8009CE9C(u_int arg0);
int func_8009CFA0(void);
int func_8009D208(int);
void func_8009D458(void);
void func_8009D6F4(void);
void setActorSway(int actorSlot, int amplitude);
void func_8009D854(int);
void func_8009D88C(int);
void playWeaponSfx(int, int);
void cancelActorMotion(int actorSlot);
void resetActorMotionState(int actorSlot);
void func_8009DD00(int, SVECTOR*, int);
void func_8009DDF4(int arg0, SVECTOR* arg1);
void func_8009DF3C(int arg0, int arg1);
void func_8009E070(int arg0, SVECTOR* arg1, int arg2);
int getRelativeYawToTarget(D_800F4538_t*, SVECTOR*);
void func_8009E2E0(int, SVECTOR*, int);
int func_8009E480(void);
int func_8009E4B0(int arg0);
void func_8009E5C4(int);
void func_8009EA14(int arg0, SVECTOR* arg1);
void func_8009EC9C(int, SVECTOR*, int, int);
void func_8009EE9C(int, SVECTOR*, int);
void func_8009EFEC(int, SVECTOR*, int);
void func_8009F298(int, SVECTOR*, int);
void startActorDeath(int, void*, int);
void func_8009F530(int);
int func_8009F858(int);
void func_8009F898(int arg0, int arg1, int arg2);
int func_8009F8DC(int);
void setActorsSfxOverride(int, SfxOverride*);
int setActorMoveAnimation(int, int);
int setActorLook(int, int, SVECTOR*, int);
int func_8009FD5C(int, int, int);
int func_8009FE74(int arg0, int arg1);
void attachActor(int, int, int, int);
int detachActor(int arg0, int arg1);
int func_800A0024(int arg0, vs_ActorPosition* arg1);
int func_800A0104(int index, int orientation);
int queueActorAnimation(int, int, int, int);
int setActorAnimationFromFrame(int, int, int, int);
void func_800A0870(int);
void setActorInactiveFlag(int actorSlot, int inactive);
void func_800A0A1C(int, int);
int func_800A0A74(int);
void func_800A0ABC(int);
void func_800A0AFC(int, int, int);
int getBoneMatrixById(int actorSlot, int id, MATRIX* matrix, u_long* length);
int getActorScreenPoint(int actorSlot, int id, SVECTOR* screenXyz, int point);
void func_8009E614(int arg0);
extern u_char D_800E8FD0[];

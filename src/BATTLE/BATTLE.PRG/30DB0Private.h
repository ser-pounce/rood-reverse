#pragma once
#include "common.h"
#include "30DB0.h"

extern D_800F2458_t D_800F2458;
VS_HIDDEN(D_800F2458);

extern u_char D_800E8F90[];
VS_HIDDEN(D_800E8F90);

extern char D_800F49E4;
VS_HIDDEN(D_800F49E4);

void func_80099960(void* arg0);
VS_HIDDEN(func_80099960);

int func_80099D6C(int);
VS_HIDDEN(func_80099D6C);

int func_8009CE9C(u_int arg0);
VS_HIDDEN(func_8009CE9C);

int func_8009CFA0(void);
VS_HIDDEN(func_8009CFA0);

int func_8009D208(int);
VS_HIDDEN(func_8009D208);

void func_8009D458(void);
VS_HIDDEN(func_8009D458);

void func_8009D6F4(void);
VS_HIDDEN(func_8009D6F4);

void setActorSway(int actorId, int amplitude);
VS_HIDDEN(setActorSway);

void func_8009D854(int);
VS_HIDDEN(func_8009D854);

void func_8009D88C(int);
VS_HIDDEN(func_8009D88C);

void playWeaponSfx(int, int);
VS_HIDDEN(playWeaponSfx);

void cancelActorMotion(int actorId);
VS_HIDDEN(cancelActorMotion);

void resetActorMotionState(int actorId);
VS_HIDDEN(resetActorMotionState);

void func_8009DD00(int, SVECTOR*, int);
VS_HIDDEN(func_8009DD00);

void func_8009DDF4(int arg0, SVECTOR* arg1);
VS_HIDDEN(func_8009DDF4);

void func_8009DF3C(int arg0, int arg1);
VS_HIDDEN(func_8009DF3C);

void func_8009E070(int arg0, SVECTOR* arg1, int arg2);
VS_HIDDEN(func_8009E070);

int func_8009E180(D_800F4538_t* arg0, SVECTOR* arg1);
VS_HIDDEN(func_8009E180);

void func_8009E2E0(int, SVECTOR*, int);
VS_HIDDEN(func_8009E2E0);

int func_8009E480(void);
VS_HIDDEN(func_8009E480);

int func_8009E4B0(int arg0);
VS_HIDDEN(func_8009E4B0);

void func_8009E5C4(int);
VS_HIDDEN(func_8009E5C4);

void func_8009EA14(int arg0, SVECTOR* arg1);
VS_HIDDEN(func_8009EA14);

void func_8009EC9C(int, SVECTOR*, int, int);
VS_HIDDEN(func_8009EC9C);

void func_8009EE9C(int, SVECTOR*, int);
VS_HIDDEN(func_8009EE9C);

void func_8009EFEC(int, SVECTOR*, int);
VS_HIDDEN(func_8009EFEC);

void func_8009F298(int, SVECTOR*, int);
VS_HIDDEN(func_8009F298);

void startActorDeath(int, void*, int);
VS_HIDDEN(startActorDeath);

void func_8009F530(int);
VS_HIDDEN(func_8009F530);

int func_8009F858(int);
VS_HIDDEN(func_8009F858);

void func_8009F898(int arg0, int arg1, int arg2);
VS_HIDDEN(func_8009F898);

int func_8009F8DC(int);
VS_HIDDEN(func_8009F8DC);

void setActorsSfxOverride(int, SfxOverride*);
VS_HIDDEN(setActorsSfxOverride);

int setActorMoveAnimation(int, int);
VS_HIDDEN(setActorMoveAnimation);

int setActorLook(int, int, SVECTOR*, int);
VS_HIDDEN(setActorLook);

int func_8009FD5C(int, int, int);
VS_HIDDEN(func_8009FD5C);

int func_8009FE74(int arg0, int arg1);
VS_HIDDEN(func_8009FE74);

void attachActor(int, int, int, int);
VS_HIDDEN(attachActor);

int detachActor(int arg0, int arg1);
VS_HIDDEN(detachActor);

int func_800A0024(int arg0, ActorLocation* arg1);
VS_HIDDEN(func_800A0024);

int func_800A0104(int index, int material);
VS_HIDDEN(func_800A0104);

int queueActorAnimation(int, int, int, int);
VS_HIDDEN(queueActorAnimation);

int setActorAnimationFromFrame(int, int, int, int);
VS_HIDDEN(setActorAnimationFromFrame);

void func_800A0870(int);
VS_HIDDEN(func_800A0870);

void setActorInactiveFlag(int actorId, int inactive);
VS_HIDDEN(setActorInactiveFlag);

void func_800A0A1C(int, int);
VS_HIDDEN(func_800A0A1C);

int func_800A0A74(int);
VS_HIDDEN(func_800A0A74);

void func_800A0ABC(int);
VS_HIDDEN(func_800A0ABC);

void func_800A0AFC(int, int, int);
VS_HIDDEN(func_800A0AFC);

int getBoneMatrixById(int actorId, int id, MATRIX* matrix, u_long* length);
VS_HIDDEN(getBoneMatrixById);

int getActorScreenPoint(int actorId, int id, SVECTOR* screenXyz, int point);
VS_HIDDEN(getActorScreenPoint);

void func_8009E614(int arg0);
VS_HIDDEN(func_8009E614);

extern u_char D_800E8FD0[];
VS_HIDDEN(D_800E8FD0);

typedef struct func_800AAE9C {
    u_char unk0;
    u_char unk1;
} func_800AAE9C_t;

extern func_800AAE9C_t D_800E90D4[][28];
VS_HIDDEN(D_800E90D4);

extern int D_800E90A8;
VS_HIDDEN(D_800E90A8);

extern u_char D_800E90AC[];
VS_HIDDEN(D_800E90AC);

extern u_char D_800E90B4[];
VS_HIDDEN(D_800E90B4);

extern int D_800E90BC;
VS_HIDDEN(D_800E90BC);

extern u_char D_800E90C4[];
VS_HIDDEN(D_800E90C4);

extern u_char D_800E90CC[];
VS_HIDDEN(D_800E90CC);

extern u_char D_800E90D0[];
VS_HIDDEN(D_800E90D0);

extern func_800AAE9C_t D_800E917C[][8];
VS_HIDDEN(D_800E917C);

extern u_char D_800E91A4[];
VS_HIDDEN(D_800E91A4);

extern signed char D_800E91AC[];
VS_HIDDEN(D_800E91AC);

extern signed char D_800E91BC[];
VS_HIDDEN(D_800E91BC);

extern signed char D_800E91CC[];
VS_HIDDEN(D_800E91CC);

extern signed char D_800E91DC[];
VS_HIDDEN(D_800E91DC);

extern signed char D_800E91EC[];
VS_HIDDEN(D_800E91EC);

extern signed char D_800E91F0[];
VS_HIDDEN(D_800E91F0);

extern signed char D_800E91FC[];
VS_HIDDEN(D_800E91FC);

extern signed char D_800E9208[];
VS_HIDDEN(D_800E9208);

extern signed char D_800E9218[];
VS_HIDDEN(D_800E9218);

extern u_char D_800E9228[];
VS_HIDDEN(D_800E9228);

extern signed char D_800E9238[];
VS_HIDDEN(D_800E9238);

extern signed char D_800E9248[];
VS_HIDDEN(D_800E9248);

extern signed char D_800E9258[];
VS_HIDDEN(D_800E9258);

extern signed char D_800E9268[];
VS_HIDDEN(D_800E9268);

extern u_char D_800E9278[];
VS_HIDDEN(D_800E9278);

extern u_char D_800E9298[];
VS_HIDDEN(D_800E9298);

extern u_char D_800E92DC[];
VS_HIDDEN(D_800E92DC);

extern u_char D_800E92E8[];
VS_HIDDEN(D_800E92E8);

extern u_char D_800E92F0[];
VS_HIDDEN(D_800E92F0);

extern u_char D_800E92F8[];
VS_HIDDEN(D_800E92F8);

extern u_char D_800E9300[];
VS_HIDDEN(D_800E9300);

extern int D_800E9308;
VS_HIDDEN(D_800E9308);

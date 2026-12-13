#pragma once
#include "common.h"
#include "38C1C.h"
#include "entity.h"
#include "mpd.h"
#include "actorPosition.h"
#include <sys/types.h>
#include <libgte.h>

enum ActorPoint {
    actorPointRaised = 0xFA, // position raised by scaled unk65A, near the root bone
    actorPointAboveHead = 0xFB, // position raised by the actor's height
    actorPointPosition = 0xFD, // the actor's position
};

int getBoneScreenPosition(int actorId, int bone, int* screenXyz, int mode);
VS_HIDDEN(getBoneScreenPosition);

int findBoneIndex(int actorId, int id, int lookup);
VS_HIDDEN(findBoneIndex);

int func_800A1648(int, int, int);
VS_HIDDEN(func_800A1648);

int func_800A1720(int, int, MATRIX*, int*);
VS_HIDDEN(func_800A1720);

int func_800A1AF8(int, int, SVECTOR*, int);
VS_HIDDEN(func_800A1AF8);

int getActorPoint(int actorId, int point, SVECTOR* position, int mode);
VS_HIDDEN(getActorPoint);

int func_800A1B9C(int arg0, int arg1, SVECTOR* arg2, int arg3);
VS_HIDDEN(func_800A1B9C);

void func_800A2574(int arg0, short arg1);
VS_HIDDEN(func_800A2574);

typedef struct {
    char unk0_0;
    char unk0_8;
    char unk0_16;
    u_int unk0_24 : 8;
} func_80089888_t;

// The 0xE8-byte SHP header that parseShp copies to an actor's texMapOverlays
typedef struct {
    TexMapOverlay texMapOverlays[8];
    D_800F4538_unk614 unk20[2];
    D_800F4538_unk61C unk28[4];
    u_char unk48[0x28];
    u_int btSeqLbas[12];
    u_short btSeqSizes[12];
    u_int spSeqLbas[4];
    int unkC8[4];
    u_short spSeqSizes[4];
    int unkE0[2];
} ShpHeader;

typedef struct {
    int unk0;
    u_char excluded[17];
    u_char pad15[3];
    D_800F4538_t* unk18;
    short unk1C[8];
    u_char blocked[8];
    u_char attributes[8];
    u_char centerAttribute;
    u_char pad3D[3];
    int unk40;
} D_1F8003BC_t;

void func_800A2C48(D_800F4538_t* arg0);
VS_HIDDEN(func_800A2C48);

void func_800A36E0(int, int, vs_ActorPosition*);
VS_HIDDEN(func_800A36E0);

int func_800A3DB4(int x, int z, int minimumHeight);
VS_HIDDEN(func_800A3DB4);

void func_800A41D0(D_800F4538_t* actor, int mode);
VS_HIDDEN(func_800A41D0);

int func_800A4494(int, SVECTOR*);
VS_HIDDEN(func_800A4494);

void func_800A48CC(int, int, int);
VS_HIDDEN(func_800A48CC);

void func_800A4D8C(void);
VS_HIDDEN(func_800A4D8C);

void func_800A30A0(int, func_80089888_t*, int, int);
VS_HIDDEN(func_800A30A0);

void func_800A35A8(void);
VS_HIDDEN(func_800A35A8);

D_800F4538_t* func_800A3C00(D_800F45E0_t* arg0, u_int arg1);
VS_HIDDEN(func_800A3C00);

void func_800A4828(int, MATRIX*);
VS_HIDDEN(func_800A4828);

void func_800A525C(D_800F4538_t* arg0);
VS_HIDDEN(func_800A525C);

int func_800A6EE8(SVECTOR* position, int dx, int dz, int mode);
VS_HIDDEN(func_800A6EE8);

void func_800A70DC(D_800F4538_t* actor, int diagonal);
VS_HIDDEN(func_800A70DC);

void func_800A7524(D_800F4538_t* actor, SVECTOR* motion);
VS_HIDDEN(func_800A7524);

int func_800A3760(int, int, int);
VS_HIDDEN(func_800A3760);

int func_800A38E0(int);
VS_HIDDEN(func_800A38E0);

int func_800A3E6C(int);
VS_HIDDEN(func_800A3E6C);

int func_800A47C4(void);
VS_HIDDEN(func_800A47C4);

void func_800A4E68(int);
VS_HIDDEN(func_800A4E68);

// Avoids breaking .bss order
#ifndef VS_38C1C_INCLUDE
extern MpdTile* D_800F49F0;
extern int D_800F49F4;
extern u_char D_800F49F8;
extern u_char D_800F49F9;
extern short D_800F4B00;
#endif
VS_HIDDEN(D_800F49F0);
VS_HIDDEN(D_800F49F4);
VS_HIDDEN(D_800F49F8);
VS_HIDDEN(D_800F49F9);
VS_HIDDEN(D_800F4B00);

void func_800A208C(D_800F4538_t*, vs_TilePosition*, int, short);
VS_HIDDEN(func_800A208C);

void func_800A249C(int, int);
VS_HIDDEN(func_800A249C);

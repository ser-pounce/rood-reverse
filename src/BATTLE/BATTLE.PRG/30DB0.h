#pragma once
#include "entity.h"
#include "actorPosition.h"
#include "objectData.h"
#include <libgte.h>

typedef struct {
    u_long vertexSxy[0x300];
    u_long vertexSz[0x300];
    MATRIX bones[42];
    VECTOR boneScale[42];
    VECTOR scale;
} D_800F2458_t;

typedef struct {
    u_char unk0[0x34];
    u_short tpage;
    u_short clut;
    u_short unk38;
    u_short unk3A;
    u_short unk3C;
    u_char unk3E[0xE];
    SVECTOR position;
    SVECTOR offset;
    MATRIX* parent;
    int unk60;
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR scale;
    D_800F4538_unk68* model;
} D_1F80035C_t;

typedef struct {
    short tpage;
    short clut0;
    short clut1;
    u_char refCount;
} TexInfo;

extern u_char vs_battle_loadObjectDataState;
extern u_char D_800E8F29;
extern u_char loadShpState;
extern u_char D_800E8F2B;
extern u_char D_800E8F2C;
extern u_char loadEtmState;
extern short D_800E8F30[];
extern u_char D_800E8FC0;
// Avoids breaking .bss order
#ifndef VS_30DB0_INCLUDE
extern vs_ObjectData vs_battle_objectDataSlots[16];
extern MATRIX D_800F49B8;
extern vs_ShpModel* vs_battle_shpModels[17];
extern vs_WepModels* vs_battle_wepModels[20];
extern Cube* vs_battle_cubes[16];
extern char D_800F49DC;
extern WepModelOffsets* vs_battle_commonWepBuffs[];
extern TexInfo D_800F46A8[];
extern TexInfo vs_battle_wepTextures[20];
extern void* D_800F4768;
extern void* D_800F4930;
#endif

void func_8009FB64(VECTOR*);

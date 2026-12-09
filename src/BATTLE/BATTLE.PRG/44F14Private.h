#pragma once
#include "common.h"
#include "44F14.h"

int func_800AD714(D_800F4538_t* actor, D_800F4538_unkC54* state, int mode);
VS_HIDDEN(func_800AD714);

void func_800AE47C(D_800F4538_t*);
VS_HIDDEN(func_800AE47C);

void func_800AE828(int, D_800F4538_t*, int);
VS_HIDDEN(func_800AE828);

void func_800AE4FC(D_800F4538_t*, int);
VS_HIDDEN(func_800AE4FC);

void func_800AE68C(int arg0, int arg1);
VS_HIDDEN(func_800AE68C);

void func_800AE6C0(D_800F4538_t*, int, int);
VS_HIDDEN(func_800AE6C0);

void func_800AE7D8(void* arg0, int arg1, int arg2);
VS_HIDDEN(func_800AE7D8);

void func_800B07DC(D_800F4538_t*);
VS_HIDDEN(func_800B07DC);

void func_800B0908(D_800F45E0_t* object, UNUSED int arg1);
VS_HIDDEN(func_800B0908);

int func_800B13CC(u_int arg0, u_int arg1, int arg2);
VS_HIDDEN(func_800B13CC);

void func_800AEF94(MATRIX*);
VS_HIDDEN(func_800AEF94);

typedef struct {
    ModelCounts counts;
    int polyCount;
    int size;
} ModelBlobHeader;

typedef struct {
    ModelBlobHeader header;
    D_800F4538_unk68 model;
    Bone skeleton[2];
    VertexGroup groups[1];
    SVECTOR vertices[24];
    GouraudTri triangles[8];
    GouraudQuad quads[18];
} D_800E930C_t;

typedef struct {
    ModelBlobHeader header;
    D_800F4538_unk68 model;
    Bone skeleton[2];
    VertexGroup groups[1];
    SVECTOR vertices[8];
    GouraudQuad quads[6];
} D_800E9740_t;

extern D_800E930C_t D_800E930C;
VS_HIDDEN(D_800E930C);

extern D_800E9740_t D_800E9740;
VS_HIDDEN(D_800E9740);

extern D_800E9740_t D_800E98B4;
VS_HIDDEN(D_800E98B4);

extern u_char D_800E919C[];
VS_HIDDEN(D_800E919C);

extern signed char D_800E91AC[];
VS_HIDDEN(D_800E91AC);

extern u_char D_800E9278[];
VS_HIDDEN(D_800E9278);

extern u_char D_800E92E8[];
VS_HIDDEN(D_800E92E8);

extern u_char D_800E92F0[];
VS_HIDDEN(D_800E92F0);

extern u_char D_800E92F8[];
VS_HIDDEN(D_800E92F8);

extern u_char D_800E9300[];
VS_HIDDEN(D_800E9300);

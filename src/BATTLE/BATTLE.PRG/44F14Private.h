#pragma once
#include "common.h"
#include "44F14.h"

int func_800AD714(D_800F4538_t* actor, D_800F4538_unkC54* state, int mode);
void func_800AE47C(D_800F4538_t*);
void func_800AE828(int, D_800F4538_t*, int);
void func_800AE4FC(D_800F4538_t*, int);
void func_800AE68C(int arg0, int arg1);
void func_800AE6C0(D_800F4538_t*, int, int);
void func_800AE7D8(void* arg0, int arg1, int arg2);
void func_800B07DC(D_800F4538_t*);
void func_800B0908(D_800F45E0_t* object, UNUSED int arg1);
int func_800B13CC(u_int arg0, u_int arg1, int arg2);
void func_800AEF94(MATRIX*);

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
extern D_800E9740_t D_800E9740;
extern D_800E9740_t D_800E98B4;
extern u_char D_800E919C[];
extern signed char D_800E91AC[];
extern u_char D_800E9278[];
extern u_char D_800E92E8[];
extern u_char D_800E92F0[];
extern u_char D_800E92F8[];
extern u_char D_800E9300[];

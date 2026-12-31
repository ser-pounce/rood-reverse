#pragma once
#include "30DB0.h"
#include "tilePosition.h"
#include <libgte.h>

MATRIX* func_800B396C(MATRIX*, VECTOR*);
int func_800B3A68(void*, MATRIX*, int, void*);
void func_800B3CF0(D_800F2458_t*, void*, CVECTOR*, D_800F4538_unk68*);
void func_800B4594(D_800F2458_t*, void*, CVECTOR*, D_800F4538_unk68*);
void func_800B4B14(D_800F4538_t*);
void func_800B516C(D_800F2458_t*, void*, CVECTOR*, D_800F4538_unk68*);
void func_800B5C30(D_800F2458_t*, void*, CVECTOR*, D_800F4538_unk68*);
void func_800B63AC(int, vs_TilePosition*, int, int);
void func_800B6404(int, vs_TilePosition*, int, int);
void func_800B6438(int, vs_TilePosition*, int, int);
void func_800B64A8(int, int, int);
void func_800B64CC(int, int, int, int);
void func_800B6500(int, SVECTOR*);
void func_800B6530(int, SVECTOR*, int);
void func_800B653C(int, SVECTOR*, int, int);
void func_800B6580(int, vs_TilePosition*, int);
void func_800B65E8(int, void*, int);
void func_800B65F4(int, void*, int);
void func_800B6634(int, int);
void func_800B668C(int arg0, short arg1, int arg2);

typedef struct {
    short x;
    short z;
} ShadowVertex;

typedef struct {
    u_char v0;
    u_char v1;
    u_char v2;
    u_char pad;
} ShadowTri;

extern ShadowVertex D_800E9A68[];
extern ShadowTri D_800E9AD4[];

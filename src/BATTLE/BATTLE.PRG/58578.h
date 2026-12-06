#pragma once
#include "57B1C.h"
#include <stddef.h>
#include <libgte.h>

typedef struct {
    char unk0;
    char unk1;
    char unk2;
    char unk3;
    short unk4;
    char unk6;
    char unk7;
    int unk8;
    int unkC;
    char* limbName;
} D_800EB9B8_unk990;

typedef struct {
    func_800C1564_t unk0[2];
    short unk20;
    short unk22;
    SVECTOR unk24;
    char unk2C;
    u_char unk2D;
    char unk2E;
    char unk2F;
    signed char unk30;
    char unk31;
    short unk32;
    int unk34;
    SVECTOR unk38;
    D_800F19CC_t5* unk40;
    D_800F19CC_t5* unk44;
    MenuShapeVertex unk48[297];
    D_800EB9B8_unk990 unk990[24];
    short unkB70[7168];
    int unk4370[81];
    u_short unk44B4[720];
    char text[100];
    u_char unk4AB8[0x64];
} D_800EB9B8_t;

extern D_800EB9B8_t* D_800EB9B8;

int func_800C1564(func_800C1564_t* arg0, SVECTOR* arg1);
void func_800C4650(D_800F19CC_t5* arg0, int arg1);
void func_800C1664(int arg0, D_800F19CC_t5* arg1, int arg2);
void func_800C16DC();
void* func_800C282C(void);
void func_800C28AC(SVECTOR* position, int arg1);
void func_800C2B0C(SVECTOR* position, u_int row);
int func_800C4734(void);
void func_800C0D78(void);
void func_800C2E24(SVECTOR*, MATRIX*, int);
int func_800C1D84(void);

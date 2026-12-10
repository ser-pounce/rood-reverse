#pragma once
#include "common.h"
#include "6E4CC.h"

void func_800D7890(int arg0);
VS_HIDDEN(func_800D7890);

void func_800D78B8(void);
VS_HIDDEN(func_800D78B8);

void func_800D78CC(void);
VS_HIDDEN(func_800D78CC);

int func_800D7BF8(void);
VS_HIDDEN(func_800D7BF8);

void func_800D7C5C(void);
VS_HIDDEN(func_800D7C5C);

int func_800D7CFC(void);
VS_HIDDEN(func_800D7CFC);

int func_800D7EF4(void);
VS_HIDDEN(func_800D7EF4);

void func_800D8060(PFile* arg0);
VS_HIDDEN(func_800D8060);

void func_800DEEA4(D_800F19CC_t2* arg0);
VS_HIDDEN(func_800DEEA4);

void func_800D7814(void);
VS_HIDDEN(func_800D7814);

void func_800D78F0(void);
VS_HIDDEN(func_800D78F0);

void func_800DC638(void);
VS_HIDDEN(func_800DC638);

int func_800DEC88(void*);
VS_HIDDEN(func_800DEC88);

void func_800E527C(int, int, int);
VS_HIDDEN(func_800E527C);

void func_800E4C1C(int, int);
VS_HIDDEN(func_800E4C1C);

void func_800E4C28(int, int);
VS_HIDDEN(func_800E4C28);

int func_800E5154(int);
VS_HIDDEN(func_800E5154);

void func_800E5998(void);
VS_HIDDEN(func_800E5998);

void func_800E6158(void);
VS_HIDDEN(func_800E6158);

int func_800E6178(Actor*, short);
VS_HIDDEN(func_800E6178);

short func_800E6694(int actorId);
VS_HIDDEN(func_800E6694);

void func_800E6700(int);
VS_HIDDEN(func_800E6700);

void func_800E68EC(int, int);
VS_HIDDEN(func_800E68EC);

void func_800E6B24(int);
VS_HIDDEN(func_800E6B24);

int func_800E6C34(SVECTOR*, SVECTOR*, SVECTOR*, int);
VS_HIDDEN(func_800E6C34);

void func_800E6F1C(void);
VS_HIDDEN(func_800E6F1C);

void func_800E7454(Actor*);
VS_HIDDEN(func_800E7454);

void func_800E7608(int);
VS_HIDDEN(func_800E7608);

int func_800E45B4(void);
VS_HIDDEN(func_800E45B4);

void func_800E511C(void);
VS_HIDDEN(func_800E511C);

void func_800E5308(void);
VS_HIDDEN(func_800E5308);

int getMainMenuLba(void);
VS_HIDDEN(getMainMenuLba);

int loadEffPurge(void);
VS_HIDDEN(loadEffPurge);

void func_800E685C(int, int, int);
VS_HIDDEN(func_800E685C);

void func_800E6898(D_800F45E0_t*);
VS_HIDDEN(func_800E6898);

void func_800E68A0(D_800F45E0_t*);
VS_HIDDEN(func_800E68A0);

void func_800E4BD8(int);
VS_HIDDEN(func_800E4BD8);

// Avoids breaking .bss order
#ifndef VS_6E4CC_INCLUDE
extern void* pfileBuf;
VS_HIDDEN(pfileBuf);

extern int D_800F5684;
VS_HIDDEN(D_800F5684);

extern effectExec effectRenderers[8];
VS_HIDDEN(effectRenderers);
#endif

#pragma once
#include "common.h"
#include "6E4CCPrivate.h"

void func_800DD000(func_800E78F4_t*, D_800F19CC_t2*);
VS_HIDDEN(func_800DD000);

void func_800DD344(func_800E78F4_t*);
VS_HIDDEN(func_800DD344);

void func_800DD7CC(func_800E78F4_t*, vs_TilePosition*);
VS_HIDDEN(func_800DD7CC);

int func_800DEC88(void*);
VS_HIDDEN(func_800DEC88);

void func_800DEEA4(D_800F19CC_t2*);
VS_HIDDEN(func_800DEEA4);

// Avoids breaking .bss order
#ifndef VS_74088_INCLUDE
extern int D_800F58F0;
VS_HIDDEN(D_800F58F0);

extern int D_800F58F4;
VS_HIDDEN(D_800F58F4);

extern func_800DCAA0_t* D_800F58F8;
VS_HIDDEN(D_800F58F8);

extern u_char (*D_800F5904)[256];
VS_HIDDEN(D_800F5904);
#endif

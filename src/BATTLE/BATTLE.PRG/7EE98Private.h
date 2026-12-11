#pragma once
#include "common.h"
#include "6E4CCPrivate.h"

int func_800E7F8C(func_800E78F4_t*);
VS_HIDDEN(func_800E7F8C);

extern const u_char D_80069C18[];
VS_HIDDEN(D_80069C18);

extern const u_int D_80069C1C[];
VS_HIDDEN(D_80069C1C);

extern const D_80069C3C_t D_80069C3C[];
VS_HIDDEN(D_80069C3C);

// Avoids breaking .bss order
#ifndef VS_7EE98_INCLUDE
extern D_800F5920_t* D_800F5920;
VS_HIDDEN(D_800F5920);
#endif

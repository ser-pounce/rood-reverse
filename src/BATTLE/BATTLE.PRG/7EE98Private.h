#pragma once
#include "common.h"
#include "6E4CCPrivate.h"

int func_800E7F8C(func_800E78F4_t*);
extern const u_char trapAvoidanceMasks[];
extern const u_int detectionRanges[];
extern const WanderTiming wanderTimings[];

// Avoids breaking .bss order
#ifndef VS_7EE98_INCLUDE
extern D_800F5920_t* D_800F5920;
#endif

#pragma once

#include "src/SLUS_010.40/libapi/libapiInternal.h"

void InitCARD2(long val);
void StartCARD2(void);
void StopCARD2(void);
void _copy_memcard_patch(void);
void _patch_card(void);
void _patch_card2(void);
void _patch_card_info(void);
void _ExitCard(void);

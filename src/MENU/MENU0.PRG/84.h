#pragma once
#include <stddef.h>

enum { teleportBaseCost = 15 };

enum spellMenuMode { spellMenuRun, spellMenuInit, spellMenuResume };

void setMPCostDirect(int costDecimal, int disabled);
int getTeleportCost(int targetSavePointId);
int warlockMagicMenu(enum spellMenuMode mode);
int shamanMagicMenu(enum spellMenuMode mode);
int sorcererMagicMenu(enum spellMenuMode mode);
int enchanterMagicMenu(enum spellMenuMode mode);

extern u_short magicStrings[];
extern u_short teleportationStrings[];
extern int savePointData[];

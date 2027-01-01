#pragma once
#include "src/SLUS_010.40/inventory.h"
#include "src/BATTLE/BATTLE.PRG/equipment.h"

int vs_menuD_exec(u_char*);
void vs_menuD_initWeapon(vs_Weapon*, vs_InventoryWeapon*, vs_ContainerData*);
void vs_menuD_initShield(vs_Shield*, vs_InventoryShield*, vs_ContainerData*);

extern vs_Container* vs_menuD_containerData;

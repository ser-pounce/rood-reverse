#pragma once
#include "src/SLUS_010.40/inventory.h"

typedef struct {
    short buffed[8];
    short unbuffed[8];
} vs_BuffableValues;

typedef struct {
    vs_BuffableValues class;
    vs_BuffableValues affinity;
} vs_ClassAffinity;

typedef struct {
    short class[8];
    short affinity[8];
} vs_ClassAffinityBaseline;

typedef struct {
    u_short id;
    signed char subId;
    signed char wepId;
    char category;
    signed char strength;
    signed char intelligence;
    signed char agility;
    u_short currentDp;
    u_short maxDp;
    u_short currentPp;
    u_short maxPp;
    char damageType;
    char costType;
    char cost;
    char material;
    char cooldown;
    char gemSlots;
    char gemEffect;
    char index;
    vs_Range range;
    signed char damageTypeValues[4];
    signed char classes[8];
    signed char affinities[8];
} vs_Equipment;

typedef struct {
    char name[24];
    vs_Equipment blade;
    vs_Equipment grip;
    vs_Equipment gems[3];
    char wepId;
    char damageTypeValue;
    char cost;
    char cooldown;
    char dropRate;
    u_char index;
    u_char damageType;
    u_char costType;
    u_short currentPp;
    u_short maxPp;
    u_short currentDp;
    u_short maxDp;
    short currentStr;
    u_short baseStr;
    short currentInt;
    u_short baseInt;
    short currentAgility;
    u_short baseAgility;
    vs_Range range;
    vs_ClassAffinity classAffinity;
    short affinityBuff[8];
    vs_ClassAffinityBaseline classAffinityBaseline;
} vs_Weapon;

typedef struct {
    UNUSED char name[24];
    vs_Equipment base;
    vs_Equipment gems[3];
    char wepId;
    char dropRate;
    u_char index;
    u_short currentPp;
    u_short maxPp;
    u_short currentDp;
    u_short maxDp;
    short currentStr;
    u_short baseStr;
    short currentInt;
    u_short baseInt;
    short currentAgility;
    u_short baseAgility;
    char damageTypeValues[4];
    vs_ClassAffinity classAffinity;
    short affinityBuff[8];
    vs_ClassAffinityBaseline classAffinityBaseline;
} vs_Shield;

typedef struct {
    vs_Equipment base;
    u_short currentDp;
    u_short maxDp;
    short currentStr;
    u_short baseStr;
    short currentInt;
    u_short baseInt;
    short currentAgility;
    u_short baseAgility;
    u_short damageTypeValues[4];
    vs_ClassAffinity classAffinity;
    short affinityBuff[8];
    char dropRate;
    char unk99;
    u_char index;
    vs_ClassAffinityBaseline classAffinityBaseline;
} vs_Armor;

typedef struct {
    vs_Equipment base;
    short currentStr;
    short currentInt;
    short currentAgility;
    char dropRate;
    u_char index;
    u_short damageTypeValues[4];
    u_short classes[8];
    u_short affinities[8];
} vs_Accessory;

typedef struct {
    u_short id;
    char count;
} vs_MiscDrop;

typedef struct {
    u_short id;
    char dropRate;
} vs_MiscDropRand;

typedef struct {
    vs_Equipment blade;
    vs_Equipment grip;
    vs_Equipment gems[3];
    char material;
    char dropRate;
    short index;
    char name[24];
} vs_WeaponData;

typedef struct {
    vs_Equipment base;
    vs_Equipment gems[3];
    char material;
    char dropRate;
    short index;
} vs_ShieldData;

typedef struct {
    vs_Equipment base;
    char material;
    char dropRate;
    char unk32;
    char index;
} vs_ArmorData;

typedef struct {
    vs_Equipment base;
    char dropRate;
    char index;
    char unk32;
} vs_AccessoryData;

void vs_battle_copyInventoryBladeStats(
    vs_Equipment* target, vs_InventoryBlade const* source);
void vs_battle_copyInventoryGripStats(
    vs_Equipment* target, vs_InventoryGrip const* source);
void vs_battle_copyInventoryArmorStats(
    vs_Equipment* target, vs_InventoryArmor const* source);
void vs_battle_copyInventoryGemStats(vs_Equipment* target, vs_InventoryGem const* source);
void vs_battle_applyWeapon(vs_Weapon* target, vs_InventoryWeapon const* source);
void vs_battle_applyShield(vs_Shield* target, vs_InventoryShield const* source);
void vs_battle_applyArmor(vs_Armor* target, vs_InventoryArmor const* source);
void vs_battle_applyAccessory(vs_Accessory* target, vs_InventoryArmor const* source);
void vs_battle_equipWeapon(vs_InventoryWeapon const* weapon);
void vs_battle_equipShield(vs_InventoryShield const* shield);
void vs_battle_equipArmor(int bodyPart, vs_InventoryArmor const* armor);
void vs_battle_equipAccessory(vs_InventoryArmor const* accessory);
void vs_battle_applyShieldStats(vs_Shield* target, vs_ShieldData const* source);
void vs_battle_applyWeaponStats(vs_Weapon* target, vs_WeaponData const* source);
void vs_battle_saveBladeStats(vs_InventoryBlade* target, vs_Equipment const* source);
void vs_battle_saveGripStats(vs_InventoryGrip* target, vs_Equipment const* source);
void vs_battle_saveGemStats(vs_InventoryGem* target, vs_Equipment const* source);
void vs_battle_copyWeaponStats(vs_InventoryWeapon* target, vs_Weapon* source);
void vs_battle_copyShieldStats(vs_InventoryShield* target, vs_Shield* source);
void vs_battle_copyArmorStats(vs_InventoryArmor* target, vs_Armor* source);
void vs_battle_copyAccessoryStats(vs_InventoryArmor* target, vs_Accessory const* source);

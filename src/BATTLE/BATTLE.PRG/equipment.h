#pragma once
#include "src/SLUS_010.40/inventory.h"
#include <sys/types.h>
#include <libgte.h>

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
    char risk;
    char cooldown;
    char dropRate;
    u_char index;
    u_char damageType;
    u_char actionType;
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
    int unk0[6];
    vs_Equipment base;
    vs_Equipment gems[3];
    char wepId;
    char dropRate;
    u_char index;
    char unkDB;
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
    vs_Equipment armor;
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
    u_char unk9B;
    vs_ClassAffinityBaseline classAffinityBaseline;
} vs_Armor;

typedef struct {
    short hp;
    short maxHp;
    signed char evasionBonus;
    char unk5;
    u_char nameIndex;
    char chainEvasion;
    short damageTypeValues[4];
    short affinities[8];
    vs_Armor armor;
} vs_Equipment_limb;

typedef struct {
    vs_Equipment accessory;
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
    char unk3;
} vs_Misc;

typedef struct {
    u_short id;
    char dropRate;
    char unk3;
} vs_MiscDrop;

typedef struct {
    vs_Equipment blade;
    vs_Equipment grip;
    vs_Equipment gems[3];
    char material;
    char dropRate;
    short index;
    char name[24]; /* vs_string */
} vs_WeaponData;

typedef struct {
    vs_Equipment base;
    vs_Equipment gems[3];
    char material;
    char dropRate;
    short index;
} vs_ShieldData;

typedef struct {
    vs_Equipment equip;
    char material;
    char dropRate;
    char unk32;
    char index;
} vs_ArmorData;

typedef struct {
    vs_Equipment equip;
    char dropRate;
    char index;
    char unk32;
    char unk33;
} vs_AccessoryData;

void vs_battle_copyInventoryBladeStats(vs_Equipment*, vs_InventoryBlade*);
void vs_battle_copyInventoryGripStats(vs_Equipment*, vs_InventoryGrip*);
void vs_battle_copyInventoryArmorStats(vs_Equipment*, vs_InventoryArmor*);
void vs_battle_copyInventoryGemStats(vs_Equipment*, vs_InventoryGem*);
void vs_battle_applyWeapon(vs_Weapon*, vs_InventoryWeapon*);
void vs_battle_applyShield(vs_Shield*, vs_InventoryShield*);
void vs_battle_applyArmor(vs_Armor*, vs_InventoryArmor*);
void vs_battle_applyAccessory(vs_Accessory* arg0, vs_InventoryArmor* arg1);
void vs_battle_equipWeapon(vs_InventoryWeapon*);
void vs_battle_equipShield(vs_InventoryShield* shield);
void vs_battle_equipArmor(int part, vs_InventoryArmor* armor);
void vs_battle_equipAccessory(vs_InventoryArmor* accessory);
void vs_battle_applyShieldStats(vs_Shield*, vs_ShieldData*);
void vs_battle_applyWeaponStats(vs_Weapon*, vs_WeaponData const*);
void vs_battle_copyUiBladeStats(vs_InventoryBlade* dropBlade, vs_Equipment* targetBlade);
void vs_battle_copyUiGripStats(vs_InventoryGrip*, vs_Equipment*);
void vs_battle_copyUiGemStats(vs_InventoryGem*, vs_Equipment*);
void vs_battle_copyWeaponStats(vs_InventoryWeapon* arg0, vs_Weapon* arg1);
void vs_battle_copyShieldStats(vs_InventoryShield*, vs_Shield*);
void vs_battle_copyArmorStats(vs_InventoryArmor*, vs_Armor*);
void vs_battle_copyAccessoryStats(vs_InventoryArmor*, vs_Accessory*);

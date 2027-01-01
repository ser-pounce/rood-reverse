#pragma once
#include "actor.h"
#include "equipment.h"
#include <sys/types.h>
#include <libgte.h>

typedef struct {
    u_short actionId;
    char spSeqId;
    char index;
} LimbActionInit;

typedef struct {
    u_short hp;
    char evasionBonus;
    char chainEvasion;
    signed char damageTypeValues[4];
    signed char affinities[8];
    LimbActionInit actions[4];
    vs_ArmorData armor;
    char dpSplash[6];
    UNUSED char _[2];
} LimbInit;

typedef struct {
    u_short actorTypeId;
    u_char shpId;
    u_int reach : 5;
    u_int enemyClass : 3;
    char name[24];
    short hp;
    short mp;
    char strength;
    char intelligence;
    char agility;
    char baseCooldown;
    char walkType;
    char walkSpeed;
    char runType;
    char runSpeed;
    int immunities;
    ActorAiTraits aiTraits;
    char movementLimbs[2];
    char defaultTargetLimb;
    vs_WeaponData weapon;
    vs_ShieldData shield;
    vs_AccessoryData accessory;
    LimbInit limbs[6];
    int zudIndex;
} vs_CharInitData;

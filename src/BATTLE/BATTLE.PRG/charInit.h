#pragma once
#include "actor.h"
#include "uiEquipment.h"
#include <sys/types.h>
#include <libgte.h>

typedef struct {
    u_short actionId;
    char spSeqId;
    char index;
} LimbActionInit;

typedef struct {
    u_short hp;
    char agilityDefenseBonus;
    char chainEvasion;
    signed char types[4];
    signed char affinities[8];
    LimbActionInit actions[4];
    ArmorIntermediate armor;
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
    vs_WeaponIntermediate weapon;
    vs_ShieldIntermediate shield;
    AccessoryIntermediate accessory;
    LimbInit limbs[6];
    int zudIndex;
} vs_CharInitData;

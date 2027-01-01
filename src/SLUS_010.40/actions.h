#pragma once
#include "range.h"
#include <sys/types.h>

enum actions_e { actions_daggerArt1 = 184 };

enum actionTypes {
    actionTypeSpell = 1,
    actionTypeAbility,
    actionTypeBreakArt,
    actionTypeItem = 5,
    actionTypeBaseAttack,
    actionTypeTrap
};

enum enemyClasses { enemyClassUndead = 2 };

typedef struct {
    u_short unk0 : 4;
    u_short unk4 : 1;
    u_short unk5 : 1;
    u_short unk6 : 1;
    u_short unk7 : 1;
    u_short unk8 : 4;
    u_short unk12 : 1;
    u_short unk13 : 1;
    u_short unk14 : 2;
} vs_ActionFlags;

typedef struct {
    u_char id;
    u_char unk1;
    u_char unk2_0 : 1;
    u_char type : 3;
    u_char unk2_4 : 4;
    u_char cost;
    vs_Range range;
    vs_Range aoe;
    u_char cooldown;
    u_int flagsD_0 : 4;
    u_int flagsD_4 : 2;
    int checksLineOfSight : 1;
    u_int unlocked : 1;
    vs_ActionFlags flagsE;
    int unk10;
    struct {
        u_int effect : 7;
        u_int prerequisiteFunction : 6;
        u_int hitFunction : 3;
        u_int statCalculator : 6;
        u_int statFactor : 5;
        u_int type : 2;
        u_int affinity : 3;
    } hitParams[2];
    char name[24];
} vs_Action;

enum { weaponCategories = 10, artsCount = 4 };

extern vs_Action vs_main_actions[256];
extern u_short vs_main_artsPointsRequirements[][artsCount];
extern u_short vs_main_battleAbilitiesPointsRequirements[];

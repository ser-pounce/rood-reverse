#pragma once
#include "common.h"
#include "tilePosition.h"
#include <sys/types.h>

typedef struct {
    u_char spawnIndex;
    u_char hidden;
    short aiState;
    short currentHp;
    short maxHp;
    short currentMp;
    short maxMp;
    short strength;
    short intelligence;
    short agility;
    short limbHp[6];
    UNUSED short _;
    int statuses;
    vs_TilePosition tile;
} vs_SavedEnemyState;

typedef struct {
    char lru;
    char zndId;
    u_short mapId;
    u_int nextSlot;
    vs_SavedEnemyState enemies[8];
} vs_ZoneEnemyCache;

typedef struct {
    u_short x : 5;
    u_short z : 5;
    u_short surface : 3;
    u_short arrivalSurface : 3;
} vs_TargetTile;

typedef struct {
    u_char zndId;
    u_char mpdId;
    vs_TargetTile triggerTile;
    u_short unlockValue : 8;
    u_short x : 5;
    u_short facing : 2;
    u_short walkForward : 1;
    u_short unlockFlag : 10;
    u_short z : 5;
    u_short faceCamera : 1;
    u_char doorId;
    UNUSED u_char _[3];
} vs_Warp;

// Avoids breaking .bss order
#ifndef VS_MAIN_INCLUDE
extern int vs_main_savedZoneEnemiesIndex;
extern vs_Warp vs_main_spawnPoint;
extern vs_ZoneEnemyCache vs_main_savedZoneEnemies[4];
#endif

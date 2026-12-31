#pragma once
#include "loot.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    u_short currentManual;
    u_short unk2;
    u_short scrollPositions[14];
    u_short unk20;
    char unk22;
    char unk23;
} ManualDisplayState;

typedef struct {
    u_char titlePage;
    u_char titleRow;
    u_char encyclopaediaPage;
    u_char encyclopaediaRow;
    u_char recordTimePage;
    u_char recordTimeRow;
    u_char gazettePage;
    u_char gazetteRow;
} vs_Menu9CursorMemory;

typedef struct vs_LootListNode {
    struct vs_LootListNode* next;
    int actorSlot;
    vs_Loot loot;
} vs_LootListNode;

void func_8008A4DC(int arg0);
/**
 * Returns the save point id if Ashley is standing on a save point, 0 otherwise.
 */
int vs_battle_getSavePointId(void);
void func_8008A6FC(void);
void vs_battle_parseTim(u_long*, TIM_IMAGE*);

void vs_battle_setStateFlag(short id, char value);

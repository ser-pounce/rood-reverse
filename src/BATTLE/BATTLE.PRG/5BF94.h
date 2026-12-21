#pragma once
#include "battleEffect.h"
#include "battleUi.h"
#include "loot.h"
#include "menuState.h"
#include <sys/types.h>
#include <libgte.h>

void vs_battle_initUi(void*);
void func_800CB660(int arg0);
void func_800CE64C(void);
void func_800D2698(int);

/**
 * Bitmask for locking menu commands.
 */
enum vsMenuLock {
    vsMenuLockUnused0 = 1 << 0,
    vsMenuLockCube = 1 << 1,
    vsMenuLockHanging = 1 << 2,
    vsMenuLockWeaponSheathed = 1 << 3,
    vsMenuLockUnused4 = 1 << 4,
    vsMenuLockNoMP = 1 << 5,
    vsMenuLockNoHP = 1 << 6,
    vsMenuLockSilenced = 1 << 7,
    vsMenuLockParalyzed = 1 << 8,
    vsMenuLockScripted = 1 << 9,
    vsMenuLockContainerSave = 1 << 10,
    vsMenuLockItems = vsMenuLockUnused0 | vsMenuLockCube | vsMenuLockHanging,
    vsMenuLockMagic =
        vsMenuLockItems | vsMenuLockUnused4 | vsMenuLockNoMP | vsMenuLockSilenced,
    vsMenuLockBreakArts = vsMenuLockItems | vsMenuLockWeaponSheathed | vsMenuLockUnused4
                        | vsMenuLockNoHP | vsMenuLockParalyzed
};

/**
 * Each submenu id owns two bytes of D_800F4EE8.cursorMemories, the selected row and the
 * scroll page.
 */
#define menuCursorRow(id) D_800F4EE8.cursorMemories[(id) * 2]
#define menuCursorPage(id) D_800F4EE8.cursorMemories[(id) * 2 + 1]

// Avoids breaking .bss order
#ifndef VS_5BF94_INCLUDE
extern char vs_battle_shortcutInvoked;
extern char D_800F4E6B;
extern int* vs_battle_rowTypeBuf;
extern char vs_battle_unlockedBreakArt;
extern char* vs_battle_stringBuf;
extern char vs_battle_submenuStates[16];
extern char vs_battle_lowerScreenUiState;
extern vs_MenuResult vs_battle_menuResult;
extern enum vsMenuLock vs_battle_menuLockFlags;
extern D_800F4EE8_t D_800F4EE8;
extern char vs_battle_unlockedBattleAbility;
extern char D_800F4FDB;
extern vs_TextBox vs_battle_textBoxes[];
extern u_char vs_battle_miscItemInvoked;
extern PrintfArgs vs_battle_printfArgs;
extern vs_MenuState vs_battle_menuState;
extern ActionEffectRequest D_800F5230;
extern EffectInstance* D_800F53BC;
extern short D_800F54D0;
extern D_800F54D8_t D_800F5520[2];
extern short D_800F55A0;
#endif

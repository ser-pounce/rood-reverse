#include "common.h"
#include "143C.h"
#include "64.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/pad.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "build/assets/MENU/MENU2.PRG/battleAbilities.h"
#include "build/assets/MENU/MENU2.PRG/battleAbilitiesMenu.h"
#include <memory.h>

static u_short battleAbilityMenuStrings[] = {
#include "build/assets/MENU/MENU2.PRG/battleAbilitiesMenu.vsString"
};

/**
 * Displays the unlock message.
 *
 * @param init 1 = Display message, 0 = check if information message has been closed.
 * @return
 * - init != 0: 1 if all arts for the current weapon are already unlocked, or if the
 * requirements are not met for the next art, 0 otherwise.
 *
 * - init == 0: 1 if the information message was closed due to user action or
 * timeout, 0 othwerwise.
 */
static int breakArtUnlocked(int init)
{
    static char messageTimeout;

    if (init != 0) {
        int actionId;
        int weaponCategory = vs_battle_characterState->equippedWeaponCategory;
        int weaponCategoryMod = weaponCategory;
        u_char(*new_var)[12] = &vs_main_artsStatus.artsLearned;
        weaponCategoryMod %= 10;
        actionId = (*new_var)[weaponCategoryMod];

        if (actionId == 4) {
            return 1;
        }

        if (vs_main_artsStatus.kills.weaponCategories[weaponCategoryMod]
            < vs_main_artsPointsRequirements[weaponCategoryMod][actionId]) {
            return 1;
        }

        vs_battle_initInformationTextBox(3);

        vs_main_artsStatus.artsLearned[weaponCategoryMod] = actionId + 1;
        actionId = 184 + ((weaponCategory - 1) * 4) + actionId;
        vs_battle_printfArgs.strings[0] =
            (char*)&battleAbilityMenuStrings[battleAbilityMenuStrings[weaponCategory]];
        vs_battle_printfArgs.strings[1] = vs_main_actions[actionId].name;

        vs_mainmenu_setInformationMessage((char*)&battleAbilityMenuStrings
                [VS_battleAbilitiesMenu_OFFSET_breakArtUnlock]);

        vs_main_actions[actionId].unlocked = 1;
        messageTimeout = 120;

    } else if (vs_battle_textBoxes[7].unk0.done) {
        if ((messageTimeout == 0) || (vs_main_buttonsPressed.pad[0].low != 0)) {
            return 1;
        }
        --messageTimeout;
    }

    return 0;
}

static char unlockableChainAbilities[] = { 0x18, 0x19, 0x22, 0x25, 0x23, 0x1E, 0x1A, 0x1B,
    0x20, 0x1D, 0x1F };
static char unlockableDefenseAbilities[] = { 0x2F, 0x30, 0x31, 0x32, 0x29, 0x2A, 0x33,
    0x34, 0x2C, 0x2D, 0x35 };

/**
 * Returns a pointer to the specified ability's description.
 */
static char* getAbilityDescription(int abilityId)
{
    static char abilityDescLookup[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, VS_battleAbilities_INDEX_chainAbilityEffect2,
        VS_battleAbilities_INDEX_chainAbilityEffect3,
        VS_battleAbilities_INDEX_chainAbilityEffect4,
        VS_battleAbilities_INDEX_chainAbilityEffect5, 0,
        VS_battleAbilities_INDEX_chainAbilityEffect7,
        VS_battleAbilities_INDEX_chainAbilityEffect8,
        VS_battleAbilities_INDEX_chainAbilityEffect9,
        VS_battleAbilities_INDEX_chainAbilityEffect10, 0,
        VS_battleAbilities_INDEX_chainAbilityEffect11,
        VS_battleAbilities_INDEX_chainAbilityEffect12, 0,
        VS_battleAbilities_INDEX_chainAbilityEffect13, 0, 0, 0,
        VS_battleAbilities_INDEX_defenseAbilityEffect1,
        VS_battleAbilities_INDEX_defenseAbilityEffect2, 0,
        VS_battleAbilities_INDEX_defenseAbilityEffect4,
        VS_battleAbilities_INDEX_defenseAbilityEffect5, 0,
        VS_battleAbilities_INDEX_defenseAbilityEffect7,
        VS_battleAbilities_INDEX_defenseAbilityEffect8,
        VS_battleAbilities_INDEX_defenseAbilityEffect9,
        VS_battleAbilities_INDEX_defenseAbilityEffect10,
        VS_battleAbilities_INDEX_defenseAbilityEffect11,
        VS_battleAbilities_INDEX_defenseAbilityEffect12,
        VS_battleAbilities_INDEX_defenseAbilityEffect13 };

    u_char index = abilityDescLookup[abilityId];

    if (abilityDescLookup[abilityId] == 0) {
        return (char*)&battleAbilityMenuStrings[VS_battleAbilitiesMenu_OFFSET_unknown1];
    }

    return (char*)&battleAbilityStrings[battleAbilityStrings[index]];
}

/**
 * Manages and displays the ability unlocked notification.
 *
 * @return - initialize != 0: 1 if all abilities have been unlocked,
 * or the requirements for the next ability have not yet been met.
 *
 * - initialize == 0: 1 if the notification has been displayed
 * and closed, 0 otherwise.
 */
static int battleAbilityUnlocked(int initialize)
{
    enum state {
        init,
        bothRemaining,
        chainOnly,
        defenseOnly,
        unlockChainAbility,
        unlockDefenseAbility,
        showMessage,
        reinit
    };

    static u_char remainingChainAbilities[16];
    static u_char remainingDefenseAbilities[11];
    static u_char remainingChainAbilityCount;
    static u_char remainingDefenseAbilityCount;
    static char state;
    static char timeout;
    static char menuNotEntered;

    enum { TYPE_ROWS = 2, ABILITY_ROWS = 11 };
    char const* menuStrings[TYPE_ROWS * 2];
    int rowTypes[TYPE_ROWS];
    char const* chainAbilityMenuStrings[ABILITY_ROWS * 2];
    int chainAbilityRowTypes[ABILITY_ROWS];
    char const* defenseAbilityMenuStrings[ABILITY_ROWS * 2];
    int defenseAbilityRowTypes[ABILITY_ROWS];
    int rowCount;
    int row;
    int i;
    int abilityState;
    vs_MenuItem* menuItem;
    int action;

    if (initialize != 0) {

        i = vs_main_artsStatus.kills.battleAbilitiesUnlocked;

        if ((i == 22)
            || (vs_main_artsStatus.kills.total
                < vs_main_battleAbilitiesPointsRequirements[i])) {
            return 1;
        }

        ++vs_main_artsStatus.kills.battleAbilitiesUnlocked;

        memset(&D_800F4EE8.cursorMemories[vsSubmenuUnlockAbilityType * 2], 0, 3 * 2);

        remainingChainAbilityCount = 0;

        for (i = 0; i < ABILITY_ROWS; ++i) {
            int ability = unlockableChainAbilities[i];
            if (!vs_main_actions[ability].unlocked) {
                remainingChainAbilities[remainingChainAbilityCount++] = ability;
            }
        }

        remainingDefenseAbilityCount = 0;

        for (i = 0; i < ABILITY_ROWS; ++i) {
            int ability = unlockableDefenseAbilities[i];
            if (!vs_main_actions[ability].unlocked) {
                remainingDefenseAbilities[remainingDefenseAbilityCount++] = ability;
            }
        }

        menuNotEntered = 3;
        timeout = 120;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        abilityState = remainingChainAbilityCount != 0;

        if (remainingDefenseAbilityCount != 0) {
            abilityState += 2;
        }

        switch (abilityState) {

            enum abilityState_e {
                abilitiesNone,
                abilitiesChainOnly,
                abilitiesDefenseOnly,
                abilitiesBoth
            };

        case abilitiesNone:
            vs_mainmenu_setInformationMessage((char*)&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_allAbilitiesUnlocked]);
            state = showMessage;
            break;

        case abilitiesChainOnly:
            menuItem = vs_battle_setMenuItem(0, menuStartX, menuTopY, menuTitleWidth,
                menuItemBgTeal,
                (char*)&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_chainAbilities]);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = menuTitleX;
            menuItem->highlighted = 1;
            state = chainOnly;
            break;

        case abilitiesDefenseOnly:
            menuItem = vs_battle_setMenuItem(1, menuStartX, menuTopY, menuTitleWidth,
                menuItemBgTeal,
                (char*)&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_defenseAbilities]);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = menuTitleX;
            menuItem->highlighted = 1;
            state = defenseOnly;
            break;

        case abilitiesBoth:
            i = vs_main_settings.cursorMemory;
            menuStrings[0] = (char*)&battleAbilityMenuStrings
                [VS_battleAbilitiesMenu_OFFSET_chainAbilities];
            menuStrings[1] =
                (char*)(&battleAbilityMenuStrings[VS_battleAbilitiesMenu_OFFSET_select]);
            menuStrings[2] = (char*)(&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_defenseAbilities]);
            menuStrings[3] = menuStrings[1];
            rowTypes[0] = 0;
            rowTypes[1] = 0;
            vs_main_settings.cursorMemory = 1;

            vs_mainmenu_setMenuRows(TYPE_ROWS,
                menuRowInfo(vsSubmenuUnlockAbilityType, 0, 0), menuStrings, rowTypes);

            state = bothRemaining;
            vs_main_settings.cursorMemory = i;

            break;
        }
        break;

    case bothRemaining:
        i = vs_mainmenu_getSelectedRow() + 1;

        if (i != menuSelectionConfirm) {
            if (i < 0) {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                state = reinit;
            } else {
                vs_mainMenu_enterSubmenu(i - 1, 0);
                state += i;
            }
        }

        break;

    case chainOnly:
        if (vs_mainmenu_ready() != 0) {

            for (i = 0; i < remainingChainAbilityCount; ++i) {
                chainAbilityMenuStrings[i * 2] =
                    vs_main_actions[remainingChainAbilities[i]].name;
                chainAbilityMenuStrings[i * 2 + 1] =
                    getAbilityDescription(remainingChainAbilities[i]);
                chainAbilityRowTypes[i] = 0;
            }

            rowCount = 4;

            if (remainingChainAbilityCount == 1) {
                rowCount = 1;
            } else if (remainingChainAbilityCount < 5) {
                rowCount = remainingChainAbilityCount - 1;
            }

            i = vs_main_settings.cursorMemory;

            if (menuNotEntered & 1) {
                --menuNotEntered;
                vs_main_settings.cursorMemory = 1;
            }

            vs_mainmenu_setMenuRows(rowCount, menuRowInfo(vsSubmenuUnlockChain, 1, 0),
                chainAbilityMenuStrings, chainAbilityRowTypes);

            vs_main_settings.cursorMemory = i;
            state = unlockChainAbility;
        }
        break;

    case defenseOnly:
        if (vs_mainmenu_ready() != 0) {

            for (i = 0; i < remainingDefenseAbilityCount; ++i) {
                defenseAbilityMenuStrings[i * 2] =
                    vs_main_actions[remainingDefenseAbilities[i]].name;
                defenseAbilityMenuStrings[i * 2 + 1] =
                    getAbilityDescription(remainingDefenseAbilities[i]);
                defenseAbilityRowTypes[i] = 0;
            }

            rowCount = 4;

            if (remainingDefenseAbilityCount == 1) {
                rowCount = 1;
            } else if (remainingDefenseAbilityCount < 5) {
                rowCount = remainingDefenseAbilityCount - 1;
            }

            i = vs_main_settings.cursorMemory;

            if (menuNotEntered & 2) {
                menuNotEntered -= 2;
                vs_main_settings.cursorMemory = 1;
            }

            vs_mainmenu_setMenuRows(rowCount, menuRowInfo(vsSubmenuUnlockDefense, 1, 0),
                defenseAbilityMenuStrings, defenseAbilityRowTypes);

            vs_main_settings.cursorMemory = i;
            state = unlockDefenseAbility;
        }
        break;

    case unlockChainAbility:
        row = vs_mainmenu_getSelectedRow();
        action = row + 1;

        if (action != 0) {

            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            if (action < 0) {
                state = reinit;
                break;
            }

            vs_battle_initInformationTextBox(3);

            action = remainingChainAbilities[row];
            vs_battle_printfArgs.strings[1] = vs_main_actions[action].name;

            vs_mainmenu_setInformationMessage((char*)&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_battleAbilityUnlock]);

            vs_main_actions[action].unlocked = 1;
            state = showMessage;
        }
        break;

    case unlockDefenseAbility:
        row = vs_mainmenu_getSelectedRow();
        action = row + 1;

        if (action != 0) {

            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            if (action < 0) {
                state = reinit;
                break;
            }

            vs_battle_initInformationTextBox(3);

            action = remainingDefenseAbilities[row];
            vs_battle_printfArgs.strings[1] = vs_main_actions[action].name;

            vs_mainmenu_setInformationMessage((char*)&battleAbilityMenuStrings
                    [VS_battleAbilitiesMenu_OFFSET_battleAbilityUnlock]);

            vs_main_actions[action].unlocked = 1;
            state = showMessage;
        }
        break;

    case showMessage:
        if (vs_battle_textBoxes[7].unk0.done) {
            if ((timeout == 0) || (vs_main_buttonsPressed.pad[0].low != 0)) {
                return 1;
            }
            --timeout;
        }
        break;

    case reinit:
        if (vs_mainmenu_ready() != 0) {
            state = init;
        }
        break;
    }

    return 0;
}

/**
 * Module entrypoint.
 *
 * @return 1 if the unlock message has been displayed and closed, 0 otherwise.
 */
int vs_menu2_actionUnlock(char* state)
{
    enum state { init, breakArtInit, breakArtUnlock, abilityInit, abilityUnlock, exit };

    switch (*state) {
    case init:
        vs_mainMenu_initInformationBox();
        // Fallthrough
    case breakArtInit:
        *state = abilityInit;

        if ((vs_battle_unlockedBreakArt != 0) && (breakArtUnlocked(1) == 0)) {
            *state = breakArtUnlock;
        }

        break;

    case breakArtUnlock:
        if (breakArtUnlocked(0) != 0) {
            *state = breakArtInit;
        }
        break;

    case abilityInit:
        *state = exit;

        if ((vs_battle_unlockedBattleAbility != 0) && (battleAbilityUnlocked(1) == 0)) {
            *state = abilityUnlock;
        }

        break;

    case abilityUnlock:
        if (battleAbilityUnlocked(0) != 0) {
            *state = abilityInit;
        }

        break;

    case exit:
        if (vs_battle_dismissTextBox(7) == 0) {
            *state = init;
            return 1;
        }
        break;
    }

    return 0;
}

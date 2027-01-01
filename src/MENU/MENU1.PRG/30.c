#include "common.h"
#include "30.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/menuCommon.h"
#include "build/assets/BATTLE/BATTLE.PRG/menuStrings.h"
#include "build/assets/MENU/MENU1.PRG/strings.h"

/**
 * Prints the HP cost of a Break Art using action data.
 */
static void setHPCost(int id)
{
    static char digitBuffer[16];

    int i;
    int cost;
    int blockers = vs_battle_getActionBlockers(0, id);
    vs_mainmenu_setActionCost(actionCostLabel, "HP", uiMargin, (blockers >> 1) & 1);

    cost = vs_main_actions[id].cost;
    digitBuffer[15] = 0;

    i = 15;
    do {
        --i;
        cost = vs_battle_toBCD(cost);
        digitBuffer[i] = (cost & 0xF) + '0';
        cost >>= 4;
    } while (cost != 0);

    --i;
    digitBuffer[i] = rawTextAlignRight;

    vs_mainmenu_setActionCost(
        actionCostValue, &digitBuffer[i], actionCostValueX, (blockers >> 1) & 1);
}

/**
 * Prints kills needed to unlock the next Break Art
 * @param row Effectively the count of already unlocked arts
 */
static void setNextArtUnlockPointsRemaining(int xOffset, int weaponCategory, int row)
{
    char pointsBuf[16];
    int pos;
    int points;
    int i;
    char* pointsStr;

    int category = weaponCategory;
    category %= weaponCategories;

    i = vs_main_artsStatus.artsLearned[category];

    if (i == artsCount) {
        return;
    }

    points = vs_main_artsStatus.kills.weaponCategories[category];
    points = vs_main_artsPointsRequirements[category][i] - points;

    if (points < 0) {
        points = 0;
    }

    pos = (xOffset + menuRowX + 12) | ((menuTopY + (row + 2) * menuRowHeight) << 16);
    pointsBuf[15] = 0;
    pointsBuf[14] = 'T';
    pointsBuf[13] = 'P';

    i = 12;

    do {
        points = vs_battle_toBCD(points);
        pointsBuf[i] = (points & 0xF) + '0';
        points = points >> 4;
        --i;
    } while (points != 0);

    pointsStr = pointsBuf + i;
    pointsStr[0] = rawTextAlignRight;

    vs_battle_renderTextRaw("NEXT", pos, NULL);
    vs_battle_renderTextRaw(pointsStr, pos + 96, NULL);
}

static u_short strings[] = {
#include "build/assets/MENU/MENU1.PRG/strings.vsString"
};

enum drawArtsListOpt { opt_forceCursorMemory = 0x10 };

enum { artsViewArts = 0xFFFF };

/**
 * Displays and manages the list of arts for the selected weapon category.
 *
 * @param typeCursorMem Packed value
 * - Bits 0-3: Weapon category
 * - Bits 4-32: Forces cursor memory
 * @return The selected row, negative if user cancelled, 0 otherwise.
 */
static int weaponArtsMenu(int typeCursorMem)
{
    enum state { init, waitForSelection, returnSelection };

    static int state = 0;
    static int selectedRow = 0;
    static int forceCursorMemory = 0;
    static int weaponType = 0;
    static char isLastRow;
    static u_char animationIndex;
    static char artsLearned;
    static char remainingRows;
    static u_short actionIds[artsCount + 1];

    int i;

    if (typeCursorMem != 0) {
        vs_MenuItem* menuItem;
        isLastRow = 0;
        animationIndex = 10;
        forceCursorMemory = typeCursorMem >> 4;
        typeCursorMem &= 0xF;
        weaponType = typeCursorMem;
        menuItem = vs_battle_setMenuItem(menuItemsLevel1, menuStartX, menuSubtitleY,
            menuRowWidth, menuItemBgTeal, (char*)&strings[strings[(weaponType - 1) * 3]]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = menuTitleX;
        menuItem->highlighted = 1;
        menuItem->rowIcon = typeCursorMem;
        state = init;
        return 0;
    }

    switch (state) {
    case init: {
        enum { ROWS = artsCount + 1 };
        char const* menuStrings[ROWS * 2];
        int rowTypes[ROWS];
        int rowCount;
        int cursorMemory;

        if ((vs_battle_shortcutInvoked == 0) && (vs_mainmenu_ready() == 0)) {
            break;
        }

        rowCount = 0;

        for (i = 0; i < artsCount; ++i) {

            int actionId = actions_daggerArt1 + (weaponType - 1) * artsCount + i;

            if (vs_main_actions[actionId].unlocked) {
                menuStrings[rowCount * 2] = (char*)vs_main_actions[actionId].name;
                menuStrings[rowCount * 2 + 1] =
                    (char*)&strings[strings[VS_strings_INDEX_daggerArt1 + i
                                            + ((weaponType - 1) * artsCount)]];
                rowTypes[rowCount] = 0;

                if ((weaponType != vs_battle_player->equippedWeaponCategory)
                    || (vs_battle_getActionBlockers(0, actionId) != 0)) {
                    rowTypes[rowCount] = rowTypeDisabled;
                }

                actionIds[rowCount++] = actionId;
            }
        }

        for (i = 0; i < artsCount; ++i) {
            if (vs_battle_menuLockFlags & vsMenuLockBreakArts) {
                rowTypes[i] |= rowTypeDisabled;
            }
        }

        if (vs_battle_shortcutInvoked == 0) {
            menuStrings[rowCount * 2] = (char*)&strings[VS_strings_OFFSET_viewArts];
            menuStrings[rowCount * 2 + 1] =
                (char*)&strings[VS_strings_OFFSET_viewArtsDesc];
            rowTypes[rowCount] = rowTypeSecondary;
            actionIds[rowCount] = artsViewArts;
            ++rowCount;
        }

        cursorMemory = vs_main_settings.cursorMemory;

        if (forceCursorMemory != 0) {
            vs_main_settings.cursorMemory = 1;
            forceCursorMemory = 0;
        }

        vs_mainmenu_setMenuRows(rowCount,
            menuRowInfo(vsSubmenuBreakArts(weaponType), 2, 0), menuStrings, rowTypes);

        vs_main_settings.cursorMemory = cursorMemory;
        state = waitForSelection;
        artsLearned = rowCount;
        remainingRows = rowCount;

        break;
    }

    case waitForSelection:
        if (remainingRows != 0) {
            --remainingRows;
        }

        isLastRow = remainingRows == 0;
        selectedRow = vs_mainmenu_getSelectedRow() + 1;
        vs_mainMenu_displayActionCost = 0;

        if (selectedRow != menuSelectionConfirm) {

            isLastRow = 0;

            if (selectedRow > 0) {
                selectedRow = actionIds[selectedRow - 1];
            } else if (vs_battle_shortcutInvoked != 0) {
                selectedRow = menuSelectionQuit;
            }

            if (selectedRow == artsViewArts) {
                vs_mainMenu_clearMenuExcept(1);
            } else {
                vs_mainMenu_dismissMenu();
            }

            state = returnSelection;
        } else {
            i = actionIds[vs_mainMenu_getConfirmedRow()];
            if (i != artsViewArts) {
                setHPCost(i);
            }
        }
        break;

    case returnSelection:
        if (vs_mainmenu_ready() != 0) {
            return selectedRow;
        }
        break;
    }

    if (isLastRow != 0) {
        if (animationIndex != 0) {
            --animationIndex;
        }
    } else {
        animationIndex = vs_battle_animationIndices[animationIndex];
    }

    setNextArtUnlockPointsRemaining(
        vs_battle_rowAnimationSteps[animationIndex], weaponType, artsLearned);

    return 0;
}

/**
 * Displays and manages the first level weapon categories menu.
 *
 * @return The selected row, negative if user cancelled, 0 otherwise.
 */
static int weaponCategoriesMenu(int initialize)
{
    enum state { init, waitForSelection, returnSelection };

    static int state = init;
    static int selectedRow = 0;

    if (initialize != 0) {
        vs_MenuItem* menuItem = vs_battle_setMenuItem(menuItemsLevel1, menuStartX,
            menuSubtitleY, menuRowWidth, menuItemBgTeal,
            (char*)&strings[VS_strings_OFFSET_viewArts]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = menuTitleX;
        menuItem->highlighted = 1;
        state = init;

        return 0;
    }

    switch (state) {
    case init: {
        char const* menuStrings[weaponCategories * 2];
        int rowTypes[weaponCategories];
        int category;

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        for (category = 0; category < weaponCategories; ++category) {
            int art;

            menuStrings[category * 2] = (char*)&strings[strings[category * 3]];
            menuStrings[category * 2 + 1] = (char*)&strings[strings[category * 3 + 1]];
            rowTypes[category] = menuRowIcon(category + 1);

            for (art = 0; art < artsCount; ++art) {
                int actionId = category * artsCount + actions_daggerArt1 + art;

                if (vs_main_actions[actionId].unlocked) {
                    break;
                }
            }

            if (art == artsCount) {
                menuStrings[category * 2 + 1] =
                    (char*)&strings[strings[category * 3 + 2]];
                rowTypes[category] |= rowTypeDisabled;
            } else if (category == (vs_battle_player->equippedWeaponCategory - 1)) {
                rowTypes[category] |= rowTypeEmphasized;
            }
        }

        vs_mainmenu_setMenuRows(weaponCategories, menuRowInfo(vsSubmenuWeaponTypes, 2, 0),
            menuStrings, rowTypes);

        state = waitForSelection;

        break;
    }

    case waitForSelection:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow != menuSelectionConfirm) {

            if (selectedRow == menuSelectionQuit) {
                vs_mainMenu_dismissMenu();
            } else {
                vs_mainMenu_clearMenuExcept(1);
            }

            state = returnSelection;
        }

        break;

    case returnSelection:
        if (vs_mainmenu_ready() != 0) {
            return selectedRow;
        }

        break;
    }

    return 0;
}

/**
 * Draws header
 */
static void setMenuHeader(void)
{
    vs_MenuItem* menuItem =
        vs_battle_setMenuItem(1, menuStartX, menuTopY, menuTitleWidth, menuItemBgTeal,
            (char*)&vs_battle_menuStrings
                [vs_battle_menuStrings[VS_menuStrings_INDEX_breakArts]]);

    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = menuTitleX;
    menuItem->highlighted = 1;

    vs_mainMenu_setMenuCommand(menuActionMenu);
    vs_mainMenu_initInformationBox();
}

int vs_menu1_exec(u_char* state)
{
    enum state {
        none,
        init = 3,
        artsInit,
        artsInitWithTitle,
        artsMenu,
        weaponCategoryMenu,
        exitToMainMenu,
        executeArt,
        exit
    };

    static int weaponType = 0;

    switch (*state) {
    case init:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        vs_mainMenu_initInformationBox();

        weaponType = vs_battle_player->equippedWeaponCategory;
        // Fallthrough

    case artsInit:
        weaponArtsMenu(weaponType);
        *state = artsMenu;
        break;

    case artsInitWithTitle:
        setMenuHeader();
        weaponArtsMenu(weaponType | opt_forceCursorMemory);
        *state = artsMenu;
        break;

    case artsMenu: {
        int selectedRow = weaponArtsMenu(0);

        if (selectedRow == menuSelectionConfirm) {
            break;
        }

        if (selectedRow > 0) {
            if (selectedRow == artsViewArts) {
                *state = weaponCategoryMenu;
                weaponCategoriesMenu(1);
            } else {
                vs_battle_menuResult.params.value = selectedRow;
                vs_battle_menuState.resumeState = artsInitWithTitle;
                *state = executeArt;
            }
        } else if (selectedRow != menuSelectionQuit) {
            *state = exitToMainMenu;
        } else {
            *state = exit;
        }

        break;
    }

    case weaponCategoryMenu: {
        int row = weaponCategoriesMenu(0);

        if (row == 0) {
            break;
        }

        if (row == menuSelectionQuit) {
            *state = exit;
        } else {
            if (row > 0) {
                weaponType = row;
            }

            *state = artsInit;
        }

        break;
    }

    case exitToMainMenu:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() != 0) {
            *state = none;
            return 1;
        }

        break;

    case executeArt:
        if (vs_mainmenu_ready() != 0) {
            vs_battle_menuResult.result = menuResultArt;
            vs_battle_menuState.returnState = vs_battle_menuState.currentMenu;
            vs_battle_menuState.currentMenu = vsMenuIdBreakArts;
            *state = none;

            return 1;
        }

        break;

    case exit:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() != 0) {
            vs_battle_menuState.currentMenu = vsMenuIdBreakArts;
            *state = none;
            return 1;
        }

        break;
    }

    return 0;
}

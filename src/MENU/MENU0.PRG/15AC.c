#include "15AC.h"
#include "84.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/menuCommon.h"
#include "build/assets/BATTLE/BATTLE.PRG/menuStrings.h"
#include "build/assets/MENU/MENU0.PRG/magic.h"
#include "build/assets/MENU/MENU0.PRG/teleportation.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"

/**
 * Displays and manages Teleport menu.
 *
 * @param init 0 = Process menu, initialize otherwise
 * @return Packed teleport info, offset by one so that it is always positive
 *   Bits 0-8: Destination location ID + 1
 *   Bits 9-13: Spawn tile X
 *   Bits 14-18: Spawn tile Z
 *   Bits 19-31: MP cost
 * Negative values for user cancellation, 0 otherwise
 */
static int teleportMenu(int init)
{
    enum state { initTeleport, handleInput, returnIfReady };

    static u_char availableSavePoints[savePointCount];
    static u_short teleportCosts[savePointCount];
    static int selectedRow;
    static int currentMp;
    static char state;

    char const* menuStrings[savePointCount * 2];
    int rowTypes[savePointCount];
    int currentSavePoint;
    int i;
    int rowCount;
    int savePointState;

    if (init != 0) {
        vs_mainMenu_enterSubmenu(4, 1);
        state = initTeleport;
        currentMp = vs_battle_player->stats->currentMP;
        return 0;
    }

    switch (state) {
    case initTeleport:

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        rowCount = 0;

        for (i = 0; i < savePointCount; ++i) {

            savePointState = vs_main_stateFlags.savePointStates[i];

            if (savePointState == savePointUndiscovered) {
                continue;
            }

            menuStrings[2 * rowCount] = (char*)(&teleportationStrings
                    [teleportationStrings[i * 2 + VS_teleportation_INDEX_locations]]);
            menuStrings[(rowCount * 2) + 1] = (char*)(&teleportationStrings
                    [teleportationStrings[i * 2 + VS_teleportation_INDEX_locations + 1]]);
            teleportCosts[rowCount] = getTeleportCost(i);
            rowTypes[rowCount] = (savePointState == savePointDisabled)
                               | (currentMp < teleportCosts[rowCount]);

            if (teleportCosts[rowCount] == teleportBaseCost) {
                rowTypes[rowCount] |= rowTypeEmphasized;
                currentSavePoint = rowCount;
            }

            if (savePointState == savePointDisabled) {
                menuStrings[(rowCount * 2) + 1] =
                    (char*)(teleportationStrings
                            + VS_teleportation_OFFSET_teleportationDisabled);
            }

            availableSavePoints[rowCount] = i;
            ++rowCount;
        }

        if (vs_battle_menuLockFlags & vsMenuLockMagic) {
            for (i = 0; i < savePointCount; ++i) {
                rowTypes[i] |= rowTypeDisabled;
            }
        }

        if ((rowCount <= menuVisibleRows(2)) || (currentSavePoint < menuVisibleRows(2))) {
            menuCursorRow(vsSubmenuTeleport) = currentSavePoint;
            menuCursorPage(vsSubmenuTeleport) = 0;
        } else if (currentSavePoint >= (rowCount - (menuVisibleRows(2) - 1))) {
            menuCursorRow(vsSubmenuTeleport) =
                currentSavePoint - (rowCount - menuVisibleRows(2));
            menuCursorPage(vsSubmenuTeleport) = rowCount - menuVisibleRows(2);
        } else {
            menuCursorRow(vsSubmenuTeleport) = 3;
            menuCursorPage(vsSubmenuTeleport) = currentSavePoint - 3;
        }

        savePointState = vs_main_settings.cursorMemory;
        vs_main_settings.cursorMemory = 1;

        vs_mainmenu_setMenuRows(
            rowCount, menuRowInfo(vsSubmenuTeleport, 2, 0), menuStrings, rowTypes);

        state = handleInput;
        vs_main_settings.cursorMemory = savePointState;

        break;

    case handleInput:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow != 0) {

            vs_mainMenu_displayActionCost = 0;

            if (selectedRow == menuSelectionCancel) {
                vs_mainMenu_clearMenuExcept(0);
            } else {
                vs_mainMenu_dismissMenu();
            }

            state = returnIfReady;

        } else {
            i = teleportCosts[vs_mainMenu_getConfirmedRow()];
            setMPCostDirect(i, currentMp < i);
        }

        break;

    case returnIfReady:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        if (selectedRow > 0) {
            vs_TeleportDestination dest;
            int savePointId = availableSavePoints[selectedRow - 1];

            i = savePointData[savePointId] + 1;
            dest.roomId = i;
            dest.tileX = i >> 16;
            dest.tileZ = i >> 24;
            dest.mpCost = teleportCosts[selectedRow - 1];

            return *(int*)&dest;
        }

        return selectedRow;
    }

    return 0;
}

/**
 * Draws header when cancelling back before casting.
 */
static void setMenuHeader(void)
{
    vs_MenuItem* menuItem = vs_battle_setMenuItem(0, menuStartX, menuTopY, menuTitleWidth,
        menuItemBgTeal,
        (char*)&vs_battle_menuStrings[vs_battle_menuStrings[VS_menuStrings_INDEX_magic]]);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = menuTitleX;
    menuItem->highlighted = 1;

    vs_mainMenu_setMenuCommand(menuActionMenu);
    vs_mainMenu_initInformationBox();
}

int vs_menu0_exec(u_char* state)
{
    enum state {
        none,
        handleShortcut = 3,
        initSubmenu,
        handleSubmenu,
        resumeWarlockMenu,
        selectWarlockSpell,
        resumeShamanMenu,
        selectShamanSpell,
        resumeSorcererMenu,
        selectSorcererSpell,
        resumeEnchanterMenu,
        selectEnchanterSpell,
        selectTeleportTarget,
        exitToMainMenu,
        executeMagic,
        exit
    };

    enum { CLASSES = 4, ROWS = CLASSES + 1, stringsPerClass = 3 };
    char const* menuStrings[ROWS * 2];
    int rowTypes[ROWS];
    int selectedRow;
    int j;
    int i;

    switch (*state) {
    case handleShortcut:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        vs_mainMenu_initInformationBox();

        i = vs_battle_shortcutInvoked;

        if (i != 0) {
            enum shortcutMagicMenu { warlock = 1, shaman, sorcerer, enchanter };

            vs_battle_setMenuItem(menuItemsLevel1 + i - 1, menuStartX, menuSubtitleY,
                menuTitleWidth, menuItemBgTeal,
                (char*)&magicStrings[magicStrings[i * stringsPerClass - stringsPerClass
                                                  + VS_magic_INDEX_warlock]])
                ->highlighted = 1;

            switch (i) {
            case warlock:
                *state = selectWarlockSpell;
                warlockMagicMenu(spellMenuInit);
                break;

            case shaman:
                *state = selectShamanSpell;
                shamanMagicMenu(spellMenuInit);
                break;

            case sorcerer:
                *state = selectSorcererSpell;
                sorcererMagicMenu(spellMenuInit);
                break;

            case enchanter:
                *state = selectEnchanterSpell;
                enchanterMagicMenu(spellMenuInit);
                break;
            }

            break;
        }
        // Fallthrough

    case initSubmenu:
        for (i = 0; i < CLASSES; ++i) {
            menuStrings[i * 2] =
                (char*)&magicStrings[magicStrings[i * stringsPerClass
                                                  + VS_magic_INDEX_warlock]];
            menuStrings[i * 2 + 1] =
                (char*)&magicStrings[magicStrings[i * stringsPerClass
                                                  + VS_magic_INDEX_warlockDesc]];
            rowTypes[i] = 0;

            if (vs_battle_isSpellClassUnlocked(i) == 0) {
                rowTypes[i] |= rowTypeDisabled;
                menuStrings[i * 2 + 1] =
                    (char*)&magicStrings[magicStrings[i * stringsPerClass
                                                      + VS_magic_INDEX_warlockLocked]];
            }
        }

        if (vs_main_stateFlags.teleportationState != teleportationNotLearned) {

            for (j = 0; j < savePointCount; ++j) {
                if (vs_main_stateFlags.savePointStates[j] != savePointUndiscovered) {
                    break;
                }
            }

            menuStrings[i * 2] =
                (char*)(teleportationStrings + VS_teleportation_OFFSET_teleportation);

            menuStrings[i * 2 + 1] =
                (vs_battle_getSavePointId() != 0)
                        && (vs_main_stateFlags.teleportationState == teleportationBlocked)
                    ? (char*)(teleportationStrings
                              + VS_teleportation_OFFSET_teleportationDisabled)
                    : (char*)(teleportationStrings
                              + VS_teleportation_OFFSET_teleportationDesc);

            if ((vs_battle_getSavePointId() != 0)
                && (vs_main_stateFlags.teleportationState == teleportationBlocked)) {
                menuStrings[i * 2 + 1] =
                    (char*)(teleportationStrings
                            + VS_teleportation_OFFSET_teleportationDisabled);
            }

            rowTypes[i++] =
                ((j == savePointCount)
                    || (vs_main_stateFlags.teleportationState == teleportationBlocked)
                    || (vs_battle_getSavePointId() == 0));
        }

        j = vs_main_settings.cursorMemory;

        if (*state != handleShortcut) {
            vs_main_settings.cursorMemory = 1;
        }

        vs_mainmenu_setMenuRows(
            i, menuRowInfo(vsSubmenuMagic, 1, 0), menuStrings, rowTypes);

        vs_main_settings.cursorMemory = j;
        *state = handleSubmenu;

        break;

    case handleSubmenu:
        selectedRow = vs_mainmenu_getSelectedRow();
        i = selectedRow + 1;

        if (i == 0) {
            break;
        }

        if (i > 0) {
            enum magicSubMenu { warlock, shaman, sorcerer, enchanter, teleport };

            switch (selectedRow) {
            case warlock:
                *state = selectWarlockSpell;
                warlockMagicMenu(spellMenuInit);
                break;

            case shaman:
                *state = selectShamanSpell;
                shamanMagicMenu(spellMenuInit);
                break;

            case sorcerer:
                *state = selectSorcererSpell;
                sorcererMagicMenu(spellMenuInit);
                break;

            case enchanter:
                *state = selectEnchanterSpell;
                enchanterMagicMenu(spellMenuInit);
                break;

            case teleport:
                *state = selectTeleportTarget;
                teleportMenu(1);
                break;
            }

        } else {
            if (i == menuSelectionQuit) {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                *state = exit;
            } else {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                *state = exitToMainMenu;
            }
        }

        break;

    case resumeWarlockMenu:
        setMenuHeader();
        vs_battle_setMenuItem(menuItemsLevel1, menuStartX, menuSubtitleY, menuRowWidth,
            menuItemBgTeal, (char*)(magicStrings + VS_magic_OFFSET_warlock))
            ->highlighted = 1;
        warlockMagicMenu(spellMenuResume);

        *state = selectWarlockSpell;
        break;

    case selectWarlockSpell:
        i = warlockMagicMenu(spellMenuRun);

        if (i == 0) {
            break;
        }

        if (i > 0) {
            vs_battle_menuResult.params.value = i;
            vs_battle_menuState.resumeState = resumeWarlockMenu;
            *state = executeMagic;
        } else {
            if (i == menuSelectionQuit) {
                *state = exit;
            } else {
                *state = initSubmenu;
            }
        }

        break;

    case resumeShamanMenu:
        setMenuHeader();
        vs_battle_setMenuItem(11, menuStartX, menuSubtitleY, menuRowWidth, menuItemBgTeal,
            (char*)(magicStrings + VS_magic_OFFSET_shaman))
            ->highlighted = 1;
        shamanMagicMenu(spellMenuResume);

        *state = selectShamanSpell;
        break;

    case selectShamanSpell:
        i = shamanMagicMenu(spellMenuRun);

        if (i == 0) {
            break;
        }

        if (i > 0) {
            vs_battle_menuResult.params.value = i;
            vs_battle_menuState.resumeState = resumeShamanMenu;
            *state = executeMagic;
        } else {
            if (i == menuSelectionQuit) {
                *state = exit;
            } else {
                *state = initSubmenu;
            }
        }

        break;

    case resumeSorcererMenu:
        setMenuHeader();
        vs_battle_setMenuItem(12, menuStartX, menuSubtitleY, menuRowWidth, menuItemBgTeal,
            (char*)(magicStrings + VS_magic_OFFSET_sorcerer))
            ->highlighted = 1;
        sorcererMagicMenu(spellMenuResume);

        *state = selectSorcererSpell;
        break;

    case selectSorcererSpell:
        i = sorcererMagicMenu(spellMenuRun);

        if (i == 0) {
            break;
        }

        if (i > 0) {
            vs_battle_menuResult.params.value = i;
            vs_battle_menuState.resumeState = resumeSorcererMenu;
            *state = executeMagic;
        } else {
            if (i == menuSelectionQuit) {
                *state = exit;
            } else {
                *state = initSubmenu;
            }
        }

        break;

    case resumeEnchanterMenu:
        setMenuHeader();
        vs_battle_setMenuItem(13, menuStartX, menuSubtitleY, menuRowWidth, menuItemBgTeal,
            (char*)(magicStrings + VS_magic_OFFSET_enchanter))
            ->highlighted = 1;
        enchanterMagicMenu(spellMenuResume);

        *state = selectEnchanterSpell;
        break;

    case selectEnchanterSpell:
        i = enchanterMagicMenu(spellMenuRun);

        if (i == 0) {
            break;
        }

        if (i > 0) {
            vs_battle_menuResult.params.value = i;
            vs_battle_menuState.resumeState = resumeEnchanterMenu;
            *state = executeMagic;
        } else {
            if (i == menuSelectionQuit) {
                *state = exit;
            } else {
                *state = initSubmenu;
            }
        }

        break;

    case selectTeleportTarget:
        i = teleportMenu(0);

        if (i == 0) {
            break;
        }

        if (i > 0) {
            vs_battle_menuResult.result = menuResultTeleport;
            vs_battle_menuResult.params.value = i - 1;
            *state = exit;
        } else {
            if (i == menuSelectionQuit) {
                *state = exit;
            } else {
                *state = initSubmenu;
            }
        }

        break;

    case exitToMainMenu:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() != 0) {
            *state = none;
            return 1;
        }

        break;

    case executeMagic:
        if (vs_mainmenu_ready() != 0) {
            vs_battle_menuResult.result = menuResultMagic;
            vs_battle_menuState.returnState = vs_battle_menuState.currentMenu;
            vs_battle_menuState.currentMenu = vsMenuIdMagic;
            *state = none;
            return 1;
        }

        break;

    case exit:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() != 0) {
            vs_battle_menuState.currentMenu = vsMenuIdMagic;
            *state = none;
            return 1;
        }

        break;
    }
    return 0;
}

#include "88.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/menuCommon.h"
#include "build/assets/MENU/MENU8.PRG/menu.h"

static u_short menuStringTable[] = {
#include "build/assets/MENU/MENU8.PRG/menu.vsString"
};

static char simpleMapValues[] = { 3, 1, 0 };

enum submenuState { submenuShow, submenuSelect, submenuClose };

#define FILL_MENU_ROWS(menuStrings, rowTypes, rows, first, i)                            \
    for (i = 0; i < (rows); ++i) {                                                       \
        (menuStrings)[i * 2] =                                                           \
            (char*)&menuStringTable[menuStringTable[i * 2 + (first)]];                   \
        (menuStrings)[i * 2 + 1] =                                                       \
            (char*)&menuStringTable[menuStringTable[i * 2 + (first) + 1]];               \
        (rowTypes)[i] = 0;                                                               \
    }

#define SHOW_TOGGLE_MENU(first, subMenu, currentRow)                                     \
    {                                                                                    \
        enum { ROWS = 2 };                                                               \
        char const* menuStrings[ROWS * 2];                                               \
        int rowTypes[ROWS];                                                              \
        int i;                                                                           \
                                                                                         \
        FILL_MENU_ROWS(menuStrings, rowTypes, ROWS, first, i);                           \
        i = currentRow;                                                                  \
        rowTypes[i] |= rowTypeEmphasized;                                                \
        vs_mainmenu_setMenuRows(                                                         \
            ROWS, menuRowInfo(subMenu, 2, 0), menuStrings, rowTypes);                    \
    }

/**
 * Runs the simple map setting submenu.
 *
 * @param init nonzero when initializing menu.
 *
 * @return 0 while inconclusive, -1 if submenu is cancelled, -2 on return to battle,
 *         the (1-indexed) selected row otherwise.
 */
static int simpleMapOptionMenu(int init)
{
    static int state = submenuShow;
    static int selectedRow = 0;

    if (init != 0) {
        state = submenuShow;
        return 0;
    }

    switch (state) {
    case submenuShow: {
        enum { ROWS = 3 };
        char const* menuStrings[ROWS * 2];
        int rowTypes[ROWS];
        int i;

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        FILL_MENU_ROWS(menuStrings, rowTypes, ROWS, VS_menu_INDEX_frame, i);

        for (i = 0; i < ROWS; ++i) {
            if (vs_main_settings.simpleMap == simpleMapValues[i]) {
                rowTypes[i] |= rowTypeEmphasized;
            }
        }

        vs_mainmenu_setMenuRows(
            ROWS, menuRowInfo(vsSubmenuOptionSimpleMap, 2, 0), menuStrings, rowTypes);
        state = submenuSelect;

        break;
    }

    case submenuSelect:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow == 0) {
            break;
        }

        if (selectedRow == menuSelectionQuit) {
            vs_mainMenu_dismissMenu();
        } else {
            vs_mainMenu_clearMenuExcept(7);
        }

        state = submenuClose;

        break;

    case submenuClose:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        return selectedRow;
    }

    return 0;
}

/**
 * Defines the function running a two option setting submenu.
 *
 * @param name Function name
 * @param strings Name of the first option's entry in menuStringTable
 * @param subMenu Submenu id
 * @param currentOption Row of the current setting
 *
 * @return 0 while inconclusive, -1 if submenu is cancelled, -2 on return to battle,
 *         the (1-indexed) selected row otherwise.
 */
#define TOGGLE_MENU(name, strings, subMenu, currentOption)                               \
    static int name(int init)                                                            \
    {                                                                                    \
        static int state = submenuShow;                                                  \
        static int selectedRow = 0;                                                      \
                                                                                         \
        if (init != 0) {                                                                 \
            state = submenuShow;                                                         \
            return 0;                                                                    \
        }                                                                                \
                                                                                         \
        switch (state) {                                                                 \
        case submenuShow:                                                                \
            if (vs_mainmenu_ready() == 0) {                                              \
                break;                                                                   \
            }                                                                            \
                                                                                         \
            SHOW_TOGGLE_MENU(VS_menu_INDEX_##strings, subMenu, currentOption);           \
            state = submenuSelect;                                                       \
                                                                                         \
            break;                                                                       \
                                                                                         \
        case submenuSelect:                                                              \
            selectedRow = vs_mainmenu_getSelectedRow() + 1;                              \
                                                                                         \
            if (selectedRow == 0) {                                                      \
                break;                                                                   \
            }                                                                            \
                                                                                         \
            if (selectedRow == menuSelectionQuit) {                                      \
                vs_mainMenu_dismissMenu();                                               \
            } else {                                                                     \
                vs_mainMenu_clearMenuExcept(7);                                          \
            }                                                                            \
                                                                                         \
            state = submenuClose;                                                        \
                                                                                         \
            break;                                                                       \
                                                                                         \
        case submenuClose:                                                               \
            if (vs_mainmenu_ready() == 0) {                                              \
                break;                                                                   \
            }                                                                            \
                                                                                         \
            return selectedRow;                                                          \
        }                                                                                \
                                                                                         \
        return 0;                                                                        \
    }

TOGGLE_MENU(abilityTimingOptionMenu, abilityTimingOn, vsSubmenuOptionAbilityTiming,
    1 - vs_main_settings.abilityTimingDisplay)

TOGGLE_MENU(weaponStatusOptionMenu, weaponStatusOn, vsSubmenuOptionWeaponStatus,
    1 - vs_main_settings.weaponStatChange)

TOGGLE_MENU(armorStatusOptionMenu, armorStatusOn, vsSubmenuOptionArmorStatus,
    1 - vs_main_settings.armorStatChange)

TOGGLE_MENU(cursorMemoryOptionMenu, cursorMemoryOn, vsSubmenuOptionCursorMemory,
    1 - vs_main_settings.cursorMemory)

TOGGLE_MENU(informationOptionMenu, infoOn, vsSubmenuOptionInformation,
    1 - vs_main_settings.information)

TOGGLE_MENU(puzzleModeOptionMenu, puzzleModeOn, vsSubmenuOptionPuzzleMode,
    vs_main_settings.puzzleModeOff)

TOGGLE_MENU(soundOptionMenu, stereo, vsSubmenuOptionSound, vs_main_settings.monoSound)

/**
 * Runs the vibration setting submenu.
 *
 * @param init nonzero when initializing menu.
 *
 * @return 0 while inconclusive, -1 if submenu is cancelled, -2 on return to battle,
 *         the (1-indexed) selected row otherwise.
 */
static int vibrationOptionMenu(int init)
{
    static int state = submenuShow;
    static int selectedRow = 0;

    int currentState;

    if (init != 0) {
        state = submenuShow;
        return 0;
    }

    currentState = state;

    switch (currentState) {
    case submenuShow:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        SHOW_TOGGLE_MENU(VS_menu_INDEX_vibrationOn, vsSubmenuOptionVibration,
            1 - vs_main_settings.vibrationOn);
        state = submenuSelect;
        break;
    case submenuSelect:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow == 0) {
            break;
        }

        if (selectedRow == menuSelectionQuit) {
            vs_mainMenu_dismissMenu();
        } else {
            if (selectedRow == currentState) {
                vs_main_vibrationOnEffect(0);
            }
            vs_mainMenu_clearMenuExcept(7);
        }

        state = submenuClose;

        break;

    case submenuClose:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        return selectedRow;
    }

    return 0;
}

enum state {
    none,
    waitReady = 3,
    init,
    handleInput,
    simpleMap,
    abilityTiming,
    weaponStatus,
    armorStatus,
    cursorMemory,
    information,
    puzzleMode,
    sound,
    vibration,
    exitToMenu,
    exitToBattle
};

#define APPLY_OPTION(result, state, setting)                                             \
    if ((result) != 0) {                                                                 \
        if ((result) == -2) {                                                            \
            *(state) = exitToBattle;                                                     \
        } else {                                                                         \
            if ((result) > 0) {                                                          \
                setting;                                                                 \
            }                                                                            \
            *(state) = init;                                                             \
        }                                                                                \
    }

/**
 * Handles the settings menu and its option submenus.
 *
 * Advances the menu state over successive calls, applying chosen
 * settings and handling exits to either the main menu or battle.
 *
 * @return One when an exit transition completes, otherwise zero.
 */
int vs_menu8_exec(u_char* state)
{
    int i;

    switch (*state) {
    case waitReady:
        if (vs_mainmenu_ready() == 0) {
            break;
        }
        vs_mainMenu_initInformationBox();

        // Fallthrough

    case init: {
        enum { ROWS = 9 };
        char const* menuStrings[ROWS * 2];
        int rowTypes[ROWS];

        FILL_MENU_ROWS(menuStrings, rowTypes, ROWS, 0, i);

        if (vs_main_stateFlags.puzzleModeDisabled != 0) {
            menuStrings[13] =
                (char*)&menuStringTable[VS_menu_OFFSET_puzzleModeSettingDisabled];
            rowTypes[6] = rowTypeDisabled;
        }

        i = vs_main_settings.cursorMemory;

        if (*state != waitReady) {
            vs_main_settings.cursorMemory = 1;
        }

        vs_mainmenu_setMenuRows(
            ROWS, menuRowInfo(vsSubmenuOptions, 1, 0), menuStrings, rowTypes);

        vs_main_settings.cursorMemory = i;
        *state = handleInput;

        break;
    }

    case handleInput: {
        int selectedRow;

        selectedRow = vs_mainmenu_getSelectedRow();
        i = selectedRow + 1;

        if (i != 0) {
            if (i > 0) {

                vs_mainMenu_enterSubmenu(menuCursorRow(vsSubmenuOptions), 1);

                switch (selectedRow) {
                case 0:
                    *state = simpleMap;
                    simpleMapOptionMenu(1);
                    return 0;

                case 1:
                    *state = abilityTiming;
                    abilityTimingOptionMenu(1);
                    return 0;

                case 2:
                    *state = weaponStatus;
                    weaponStatusOptionMenu(1);
                    return 0;

                case 3:
                    *state = armorStatus;
                    armorStatusOptionMenu(1);
                    return 0;

                case 4:
                    *state = cursorMemory;
                    cursorMemoryOptionMenu(1);
                    return 0;

                case 5:
                    *state = information;
                    informationOptionMenu(1);
                    return 0;

                case 6:
                    *state = puzzleMode;
                    puzzleModeOptionMenu(1);
                    return 0;

                case 7:
                    *state = sound;
                    soundOptionMenu(1);
                    return 0;

                case 8:
                    *state = vibration;
                    vibrationOptionMenu(1);
                    return 0;
                }

            } else if (i == menuSelectionQuit) {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                *state = exitToBattle;
            } else {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                *state = exitToMenu;
            }

        } else {

            if (vs_main_stateFlags.puzzleModeDisabled == 0) {
                break;
            }

            if (vs_mainMenu_getConfirmedRow() == 6) {
                vs_battle_initInformationTextBox(1);
                vs_battle_textBoxes[7].state = 0xB;
            } else if (vs_main_settings.information != 0) {
                vs_battle_initInformationTextBox(2);
                vs_battle_textBoxes[7].state = 0xB;
            } else {
                vs_battle_textBoxes[7].state = 0;
            }

            break;
        }

        break;
    }

    case simpleMap:
        i = simpleMapOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.simpleMap = simpleMapValues[i - 1]);
        break;

    case abilityTiming:
        i = abilityTimingOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.abilityTimingDisplay = 2 - i);
        break;

    case weaponStatus:
        i = weaponStatusOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.weaponStatChange = 2 - i);
        break;

    case armorStatus:
        i = armorStatusOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.armorStatChange = 2 - i);
        break;

    case cursorMemory:
        i = cursorMemoryOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.cursorMemory = 2 - i);
        break;

    case information:
        i = informationOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.information = 2 - i;
            vs_mainMenu_initInformationBox());
        break;

    case puzzleMode:
        i = puzzleModeOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.puzzleModeOff = i - 1;
            vs_main_stateFlags.puzzleMode = 1 - vs_main_settings.puzzleModeOff);
        break;

    case sound:
        i = soundOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.monoSound = i - 1;
            vs_main_setMonoSound(vs_main_settings.monoSound));
        break;

    case vibration:
        i = vibrationOptionMenu(0);
        APPLY_OPTION(i, state, vs_main_settings.vibrationOn = 2 - i);
        break;

    case exitToMenu:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        *state = none;

        return 1;

    case exitToBattle:
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        vs_battle_menuState.currentMenu = vsMenuIdOptions;
        *state = none;

        return 1;
    }

    return 0;
}

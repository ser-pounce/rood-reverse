#include "common.h"
#include "84.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/pad.h"
#include "src/BATTLE/BATTLE.PRG/mpd.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/menuCommon.h"
#include "src/include/uiTexture.h"
#include "build/assets/MENU/MENU0.PRG/magic.h"
#include "build/assets/MENU/MENU0.PRG/teleportation.h"
#include "gpu.h"
#include "scratch.h"
#include <libetc.h>

static signed char MPCostTextBuffer[16];

/**
 * Prints the MP cost of a spell using action data.
 * @param id Action ID. Value can be negated to indicate a variable cost spell.
 */
static void setMPCost(int id)
{
    int flags;
    int i;
    int cost;
    int variableCost = 0;

    if (id < 0) {
        variableCost = 1;
        id = -id;
    }

    flags = vs_battle_getActionFlags(0, id);
    vs_mainmenu_setActionCost(1, "MP", 8, (flags >> 1) & 1);

    cost = vs_main_actions[id].cost;
    MPCostTextBuffer[15] = NULL;

    i = 15;

    if (variableCost != 0) {
        i = 13;
        MPCostTextBuffer[14] = '-';
        MPCostTextBuffer[13] = '[';
    }

    do {
        cost = vs_battle_toBCD(cost);
        MPCostTextBuffer[--i] = (cost & 0xF) + '0';
        cost >>= 4;
        if (variableCost != 0) {
            MPCostTextBuffer[--i] = '[';
        }
    } while (cost != 0);

    MPCostTextBuffer[--i] = '#';

    vs_mainmenu_setActionCost(
        0, &MPCostTextBuffer[i], variableCost * 4 + 72, (flags >> 1) & 1);
}

static char MPCostDirectTextBuffer[16];

/**
 * Prints the MP cost of a spell.
 */
void setMPCostDirect(int costDecimal, int disabled)
{
    int cost;
    int i;

    vs_mainmenu_setActionCost(1, "MP", 8, disabled);

    cost = costDecimal;
    i = 15;
    MPCostDirectTextBuffer[15] = 0;

    do {
        cost = vs_battle_toBCD(cost);
        MPCostDirectTextBuffer[--i] = (cost & 0xF) + '0';
        cost >>= 4;
    } while (cost != 0);

    MPCostDirectTextBuffer[--i] = '#';

    vs_mainmenu_setActionCost(0, &MPCostDirectTextBuffer[i], 72, disabled);
}

u_short magicStrings[] = {
#include "build/assets/MENU/MENU0.PRG/magic.vsString"
};
u_short teleportationStrings[] = {
#include "build/assets/MENU/MENU0.PRG/teleportation.vsString"
};

/**
 * Packs a teleport destination.
 * Bits 0-15: Location ID (index into the zone/map table)
 * Bits 16-23: Spawn tile X
 * Bits 24-31: Spawn tile Z
 */
#define SAVE_POINT(locationId, tileX, tileZ)                                             \
    (((tileZ) << 24) | ((tileX) << 16) | (locationId))

/**
 * Teleport destinations, ordered by save point. Unused entries are zero.
 */
int savePointData[SAVE_POINT_COUNT] = { SAVE_POINT(0x01B, 5, 3), SAVE_POINT(0x00E, 1, 8),
    SAVE_POINT(0x199, 3, 4), SAVE_POINT(0x01C, 12, 12), SAVE_POINT(0x028, 12, 7),
    SAVE_POINT(0x0CD, 2, 4), SAVE_POINT(0x035, 7, 15), SAVE_POINT(0x093, 6, 8),
    SAVE_POINT(0x0CE, 0, 6), SAVE_POINT(0x106, 8, 9), SAVE_POINT(0x111, 8, 9),
    SAVE_POINT(0x098, 3, 12), SAVE_POINT(0x0E0, 8, 9), SAVE_POINT(0x0C8, 9, 6),
    SAVE_POINT(0x0CA, 8, 5), SAVE_POINT(0x0CC, 15, 5), SAVE_POINT(0x09B, 9, 1),
    SAVE_POINT(0x07C, 7, 10), SAVE_POINT(0x0CF, 4, 0), SAVE_POINT(0x0EC, 8, 8),
    SAVE_POINT(0x0F1, 4, 2), SAVE_POINT(0x11D, 5, 7), SAVE_POINT(0x120, 8, 6),
    SAVE_POINT(0x139, 8, 4), SAVE_POINT(0x147, 8, 4), SAVE_POINT(0x14F, 4, 9),
    SAVE_POINT(0x0A2, 3, 1), SAVE_POINT(0x0A3, 12, 21), SAVE_POINT(0x0D0, 2, 3),
    SAVE_POINT(0x0D1, 6, 6), SAVE_POINT(0x08B, 7, 16), SAVE_POINT(0x0AB, 4, 1),
    SAVE_POINT(0x055, 2, 5), SAVE_POINT(0x063, 6, 7), SAVE_POINT(0x0D2, 4, 10) };

#undef SAVE_POINT

/**
 * Calculates MP cost of teleporting to a save point
 *
 * @param targetSavePointId
 * @return cost
 */
int getTeleportCost(int targetSavePointId)
{
    int i;
    int j;
    int cost;
    int closestSavePointId;
    int roomId = vs_battle_getCurrentRoomId();

    do {
        for (i = 0; i < SAVE_POINT_COUNT; ++i) {
            if ((savePointData[i] & 0xFFFF) == roomId) {
                break;
            }
        }
    } while (0);

    closestSavePointId = i;

    if (targetSavePointId < i) {
        i = targetSavePointId;
        targetSavePointId = closestSavePointId;
    }

    cost = 15;

    for (j = i; j < targetSavePointId; ++j) {
        static char savePointCosts[SAVE_POINT_COUNT] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
            4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
            4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0 };
        cost += savePointCosts[j];
    }

    return cost;
}

enum spellClass {
    spellClass_warlock,
    spellClass_shaman,
    spellClass_sorcerer,
    spellClass_enchanter
};

#define SPELL_COUNT(CLASS) ((int)sizeof(vs_battle_##CLASS##SpellIds))

#define SPELL_MENU_SHORTCUT(CLASS)                                                       \
    if (initShortcutInvoked != 0) {                                                      \
        shortcutInvoked = initShortcutInvoked == 2;                                      \
        vs_mainMenu_enterSubmenu(spellClass_##CLASS, 1);                                 \
        state = init;                                                                    \
                                                                                         \
        return 0;                                                                        \
    }

#define SPELL_MENU_INIT(CLASS, SPELL_NAME)                                               \
    {                                                                                    \
        char* menuStrings[SPELL_COUNT(CLASS) * 2];                                       \
        int rowTypes[SPELL_COUNT(CLASS)];                                                \
                                                                                         \
        if (!vs_battle_shortcutInvoked && !vs_mainmenu_ready()) {                        \
            break;                                                                       \
        }                                                                                \
                                                                                         \
        rowCount = 0;                                                                    \
                                                                                         \
        for (i = 0; i < SPELL_COUNT(CLASS); ++i) {                                       \
            int actionId = vs_battle_##CLASS##SpellIds[i];                               \
                                                                                         \
            if (!vs_main_actions[actionId].unlocked) {                                   \
                continue;                                                                \
            }                                                                            \
                                                                                         \
            menuStrings[rowCount * 2] = SPELL_NAME;                                      \
            menuStrings[rowCount * 2 + 1] =                                              \
                (char*)&magicStrings[                                                    \
                    magicStrings[i + VS_magic_INDEX_##CLASS##SpellDescs]];               \
            rowTypes[rowCount] = 0;                                                      \
                                                                                         \
            if (vs_battle_getActionFlags(0, actionId) != 0) {                            \
                rowTypes[rowCount] |= rowTypeDisabled;                                   \
            }                                                                            \
                                                                                         \
            CLASS##AvailableSpells[rowCount] = actionId;                                 \
            ++rowCount;                                                                  \
        }                                                                                \
                                                                                         \
        if (vs_battle_menuLockFlags & vsMenuLockMagic) {                                 \
            for (i = 0; i < SPELL_COUNT(CLASS); ++i) {                                   \
                rowTypes[i] |= rowTypeDisabled;                                          \
            }                                                                            \
        }                                                                                \
                                                                                         \
        i = vs_main_settings.cursorMemory;                                               \
                                                                                         \
        if (shortcutInvoked != 0) {                                                      \
            vs_main_settings.cursorMemory = 1;                                           \
        }                                                                                \
                                                                                         \
        vs_mainmenu_setMenuRows(                                                         \
            rowCount, menuRowInfo(vsSubmenuWarlock + spellClass_##CLASS, 2, 0),          \
            menuStrings, rowTypes);                                                      \
                                                                                         \
        vs_main_settings.cursorMemory = i;                                               \
        state = handleInput;                                                             \
    }

static char warlockAvailableSpells[18];
static u_char levelCursorAnimStep;

#define SPELL_LEVEL_COUNT 4

#define LEVEL_BUTTON_X(level) (96 + (level) * 32)
#define LEVEL_BUTTON_Y 100
#define LEVEL_BUTTON_POS(level) (LEVEL_BUTTON_X(level) | vs_getXY(0, LEVEL_BUTTON_Y))
#define LEVEL_LABEL_GLYPH(fromEnd)                                                       \
    prim[-3 - 5 * (fromEnd)] =                                                           \
        (u_short)prim[-3 - 5 * (fromEnd)] | (getClut(848, 223) << 16);                   \
    prim[-5 - 5 * (fromEnd)] |= (primSemiTrans << 24)
#define LEVEL_LABEL_MODE(glyphCount)                                                     \
    prim[-2 - 5 * (glyphCount)] =                                                        \
        vs_getTpage(768, 0, clut4Bit, semiTransparencyFull, ditheringOff)
#define LEVEL_LABEL_POS(level, xOffset) \
    ((99 + (xOffset) + (level) * 32) | vs_getXY(0, 103))

/**
 * Displays and manages Warlock magic menu.
 *
 * @param initShortcutInvoked
 * - 1 = initialize for main menu
 * - 2 = initialize for shortcut
 * - 0 = Process menu
 * @return The selected row, negative if user cancelled, 0 otherwise.
 */
int warlockMagicMenu(u_int initShortcutInvoked)
{
    enum state { init, handleInput, returnIfReady, levelledSpellInit, levelledSpell };

    static char levelledSpells[] = { spell_explosion, spell_thunderburst,
        spell_flameSphere, spell_gaeaStrike, spell_avalanche, spell_radialSurge,
        spell_meteor };
    static char* spellLevels[] = { "LV1", "LV2", "LV3", "LV4", "--" };

    static u_int state;
    static int selectedRow;
    static int shortcutInvoked;

    int rowCount;
    int i;

    SPELL_MENU_SHORTCUT(warlock)

    switch (state) {
    case init:
        SPELL_MENU_INIT(
            warlock, (char*)&magicStrings[magicStrings[i + VS_magic_INDEX_warlockSpells]])
        break;

    case handleInput:

        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow != 0) {

            vs_mainMenu_displayActionCost = 0;

            if (vs_battle_shortcutInvoked && (selectedRow == -1)) {
                selectedRow = -2;
            }

            if (selectedRow == -1) {
                vs_mainMenu_clearMenuExcept(0);

                state = returnIfReady;
                break;
            }

            if (selectedRow > 0) {

                selectedRow = warlockAvailableSpells[selectedRow - 1];

                for (rowCount = 0; rowCount < (int)sizeof(levelledSpells); ++rowCount) {
                    if ((selectedRow == levelledSpells[rowCount])
                        && (vs_main_actions[selectedRow + 1].unlocked)) {

                        vs_mainMenu_enterSubmenu(menuCursorRow(vsSubmenuWarlock), 2);

                        vs_mainMenu_displayActionCost = 1;
                        state = levelledSpellInit;
                    }
                }

                if (state == levelledSpellInit) {
                    break;
                }
            }

            vs_mainMenu_dismissMenu();

            state = returnIfReady;

        } else {

            i = warlockAvailableSpells[vs_mainMenu_getConfirmedRow()];

            for (rowCount = 0; rowCount < (int)sizeof(levelledSpells); ++rowCount) {
                if (i == levelledSpells[rowCount]) {
                    if (vs_main_actions[i + 1].unlocked) {
                        i = -i;
                    }
                    break;
                }
            }

            setMPCost(i);
        }

        break;

    case returnIfReady:
        if (vs_mainmenu_ready() != 0) {
            return selectedRow;
        }

        break;

    case levelledSpellInit:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        i = 2;

        if (vs_main_actions[selectedRow + 2].unlocked) {
            i = 3;
            if (vs_main_actions[selectedRow + 3].unlocked) {
                i = SPELL_LEVEL_COUNT;
            }
        }

        menuCursorPage(vsSubmenuWarlockLevel) = i;

        if (menuCursorRow(vsSubmenuWarlockLevel) >= i) {
            menuCursorRow(vsSubmenuWarlockLevel) = i - 1;
        }

        levelCursorAnimStep = 0;
        state = levelledSpell;

        break;

    case levelledSpell: {
        u_long* ot;
        int level;
        u_long* prim;

        i = menuCursorRow(vsSubmenuWarlockLevel);
        rowCount = menuCursorPage(vsSubmenuWarlockLevel);

        if (vs_main_buttonsPressed.all & PADRup) {

            vs_battle_playMenuLeaveSfx();

            vs_mainMenu_displayActionCost = 0;

            vs_mainMenu_dismissMenu();

            selectedRow = -2;
            state = returnIfReady;

            break;
        }

        if (vs_main_buttonsPressed.all & PADRdown) {

            vs_battle_playMenuLeaveSfx();

            for (i = 20; i < 30; ++i) {
                vs_mainMenu_menuItemFlyoutRight(i);
            }

            state = init;

            break;
        }

        if (vs_main_buttonsPressed.all & PADRright) {
            if (vs_battle_getActionFlags(0, selectedRow + i) == 0) {

                vs_battle_playMenuSelectSfx();

                vs_mainMenu_displayActionCost = 0;

                vs_mainMenu_dismissMenu();

                state = returnIfReady;
                selectedRow += i;

                break;

            } else {
                vs_battle_playInvalidSfx();
            }
        }

        if ((vs_main_buttonRepeat & PADLright) && (i < (rowCount - 1))) {
            ++i;
        }

        if ((vs_main_buttonRepeat & PADLleft) && (i > 0)) {
            --i;
        }

        if (i != menuCursorRow(vsSubmenuWarlockLevel)) {
            vs_battle_playMenuChangeSfx();
            menuCursorRow(vsSubmenuWarlockLevel) = i;
        }

        setMPCost(selectedRow + i);

        ot = vs_scratch.depthOt - 4;

        for (level = 0; level < SPELL_LEVEL_COUNT; ++level) {

            int levelLocked = 0;

            if (i >= level) {
                vs_battle_renderTextRaw(
                    spellLevels[level], LEVEL_LABEL_POS(level, 0), NULL);

                prim = vs_battle_setSpriteDefaultTexPage(
                    vs_battle_cursorBrightnessAnimation[levelCursorAnimStep],
                    LEVEL_BUTTON_POS(level), vs_uiWH(VS_UI_levelButton), ot);
                prim[4] = VS_UI_levelButtonActiveUV0Clut;

                levelCursorAnimStep = (levelCursorAnimStep + (level == i)) & 0xF;

            } else if (level < rowCount) {

                vs_battle_renderTextRaw(
                    spellLevels[level], LEVEL_LABEL_POS(level, 0), NULL);

                prim = vs_battle_setSpriteDefaultTexPage(
                    64, LEVEL_BUTTON_POS(level), vs_uiWH(VS_UI_levelButton), ot);
                prim[4] = VS_UI_levelButtonInactiveUV0Clut;

            } else {

                levelLocked = 1;

                vs_battle_renderTextRaw(
                    spellLevels[SPELL_LEVEL_COUNT], LEVEL_LABEL_POS(level, 3), NULL);

                prim = vs_battle_setSpriteDefaultTexPage(
                    0, LEVEL_BUTTON_POS(level), vs_uiWH(VS_UI_levelButton), ot);
                prim[1] = vs_getRGB0(primSprt, 0x00, 0x20, 0x60);
                prim[4] = VS_UI_levelButtonInactiveUV0Clut;
            }

            LEVEL_LABEL_GLYPH(0);
            LEVEL_LABEL_GLYPH(1);

            if (levelLocked != 0) {
                LEVEL_LABEL_MODE(2);
            } else {
                LEVEL_LABEL_MODE(3);
                LEVEL_LABEL_GLYPH(2);
            }
        }

        prim = vs_battle_setSpriteDefaultTexPage(128,
            vs_getXY(LEVEL_BUTTON_X(0) - vs_uiW(VS_UI_levelArrow), LEVEL_BUTTON_Y),
            vs_uiWH(VS_UI_levelArrow), ot);
        prim[4] = vs_uiUV0Clut(VS_UI_levelArrow, 976, 223);

        prim += 6;

        prim[0] = vs_getTag(u_long[9], *ot);
        prim[1] = vs_getRGB0(primPolyFT4, 128, 128, 128);
        prim[2] = vs_getXY(LEVEL_BUTTON_X(SPELL_LEVEL_COUNT), LEVEL_BUTTON_Y);
        prim[3] = vs_getUV0Clut(
            vs_uiUMirrorRight(VS_UI_levelArrow), vs_uiV(VS_UI_levelArrow), 976, 223);
        prim[4] = vs_getXY(
            LEVEL_BUTTON_X(SPELL_LEVEL_COUNT) + vs_uiW(VS_UI_levelArrow), LEVEL_BUTTON_Y);
        prim[5] = vs_getUV1Tpage(vs_uiUMirrorLeft(VS_UI_levelArrow),
            vs_uiV(VS_UI_levelArrow), 768, clut4Bit, semiTransparencyHalf, ditheringOff);
        prim[6] = vs_getXY(
            LEVEL_BUTTON_X(SPELL_LEVEL_COUNT), LEVEL_BUTTON_Y + vs_uiH(VS_UI_levelArrow));
        prim[7] =
            vs_getUV(vs_uiUMirrorRight(VS_UI_levelArrow), vs_uiVBottom(VS_UI_levelArrow));
        prim[8] = vs_getXY(LEVEL_BUTTON_X(SPELL_LEVEL_COUNT) + vs_uiW(VS_UI_levelArrow),
            LEVEL_BUTTON_Y + vs_uiH(VS_UI_levelArrow));
        prim[9] =
            vs_getUV(vs_uiUMirrorLeft(VS_UI_levelArrow), vs_uiVBottom(VS_UI_levelArrow));

        *ot = ((u_int)prim << 8) >> 8;
        vs_scratch.nextPrim = prim + 10;

        break;
    }
    }

    return 0;
}

#undef LEVEL_BUTTON_POS
#undef LEVEL_LABEL_GLYPH
#undef LEVEL_LABEL_MODE
#undef LEVEL_LABEL_POS

/**
 * Defines the menu function for a spell class that has no special spell handling.
 *
 * @param CLASS shaman, sorcerer or enchanter. Selects the function, the spell table and
 * the submenu.
 */
#define SPELL_MENU(CLASS)                                                                \
static char CLASS##AvailableSpells[SPELL_COUNT(CLASS)];                                  \
int CLASS##MagicMenu(u_int initShortcutInvoked)                                          \
{                                                                                        \
    enum state { init, handleInput, returnIfReady };                                     \
                                                                                         \
    static int state;                                                                    \
    static int selectedRow;                                                              \
    static int shortcutInvoked;                                                          \
                                                                                         \
    int i;                                                                               \
    int rowCount;                                                                        \
                                                                                         \
    SPELL_MENU_SHORTCUT(CLASS)                                                           \
                                                                                         \
    switch (state) {                                                                     \
    case init:                                                                           \
        SPELL_MENU_INIT(CLASS, vs_main_actions[actionId].name)                           \
        break;                                                                           \
                                                                                         \
    case handleInput:                                                                    \
        selectedRow = vs_mainmenu_getSelectedRow() + 1;                                  \
                                                                                         \
        if (selectedRow != 0) {                                                          \
                                                                                         \
            vs_mainMenu_displayActionCost = 0;                                           \
                                                                                         \
            if (vs_battle_shortcutInvoked && (selectedRow == -1)) {                      \
                selectedRow = -2;                                                        \
            }                                                                            \
                                                                                         \
            if (selectedRow == -1) {                                                     \
                vs_mainMenu_clearMenuExcept(0);                                          \
            } else {                                                                     \
                if (selectedRow > 0) {                                                   \
                    selectedRow = CLASS##AvailableSpells[selectedRow - 1];               \
                }                                                                        \
                vs_mainMenu_dismissMenu();                                               \
            }                                                                            \
                                                                                         \
            state = returnIfReady;                                                       \
                                                                                         \
        } else {                                                                         \
            setMPCost(CLASS##AvailableSpells[vs_mainMenu_getConfirmedRow()]);            \
        }                                                                                \
                                                                                         \
        break;                                                                           \
                                                                                         \
    case returnIfReady:                                                                  \
        if (vs_mainmenu_ready() != 0) {                                                  \
            return selectedRow;                                                          \
        }                                                                                \
                                                                                         \
        break;                                                                           \
    }                                                                                    \
                                                                                         \
    return 0;                                                                            \
}

/**
 * Displays and manages Shaman magic menu.
 *
 * @param initShortcutInvoked
 * - 1 = initialize for main menu
 * - 2 = initialize for shortcut
 * - 0 = Process menu
 * @return The selected row, -1 if user cancelled, 0 otherwise
 */
SPELL_MENU(shaman)

/**
 * Displays and manages Sorcerer magic menu.
 *
 * @param initShortcutInvoked
 * - 1 = initialize for main menu
 * - 2 = initialize for shortcut
 * - 0 = Process menu
 * @return The selected row, -1 if user cancelled, 0 otherwise
 */
SPELL_MENU(sorcerer)

/**
 * Displays and manages Enchanter magic menu.
 *
 * @param initShortcutInvoked
 * - 1 = initialize for main menu
 * - 2 = initialize for shortcut
 * - 0 = Process menu
 * @return The selected row, -1 if user cancelled, 0 otherwise
 */
SPELL_MENU(enchanter)

#undef SPELL_MENU

static UNUSED const int _ = 0;

VS_HIDDEN(setMPCostDirect);
VS_HIDDEN(magicStrings);
VS_HIDDEN(teleportationStrings);
VS_HIDDEN(savePointData);
VS_HIDDEN(getTeleportCost);
VS_HIDDEN(warlockMagicMenu);
VS_HIDDEN(shamanMagicMenu);
VS_HIDDEN(sorcererMagicMenu);
VS_HIDDEN(enchanterMagicMenu);

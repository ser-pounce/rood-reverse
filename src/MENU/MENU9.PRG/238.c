#include "common.h"
#include "238.h"
#include "9BC.h"
#include "57BC.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sfx.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/2EA3C.h"
#include "src/BATTLE/BATTLE.PRG/40564.h"
#include "src/BATTLE/BATTLE.PRG/573B8.h"
#include "src/BATTLE/BATTLE.PRG/battleUi.h"
#include "src/BATTLE/BATTLE.PRG/menuState.h"
#include "src/BATTLE/BATTLE.PRG/mpd.h"
#include "src/MENU/MAINMENU.PRG/224.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "build/assets/MENU/MENU9.PRG/menuText.h"
#include "build/assets/MENU/MENU9.PRG/miscInfo.h"
#include "build/assets/MENU/MENU9.PRG/rankText.h"
#include "build/assets/MENU/MENU9.PRG/statDescriptions.h"
#include "build/assets/MENU/MENU9.PRG/statHeaders.h"
#include "build/assets/MENU/MENU9.PRG/timeAttackDescriptions.h"
#include "build/assets/MENU/MENU9.PRG/timeAttacks.h"
#include "build/assets/MENU/MENU9.PRG/titleDescriptions.h"
#include "build/assets/MENU/MENU9.PRG/titleText.h"
#include "build/src/include/lbas.h"
#include "gpu.h"
#include "insertTPage.h"
#include "scratch.h"
#include "vs_string.h"
#include <libetc.h>
#include <stdio.h>
#include <strings.h>
#include <libgpu.h>
#include <abs.h>

/**
 * Hides or shows the menu action at the very top of the menu.
 */
void toggleMenuAction(int enable)
{
    if (enable != 0) {
        vs_mainMenu_setMenuCommand(menuActionMenu);
        vs_mainMenu_hideMenu = 0;
    } else {
        vs_mainMenu_setMenuCommand(menuActionNone);
        vs_mainMenu_hideMenu = 1;
    }
}

/**
 * Feathers the top or bottom of the item and adds the scroll arrows.
 */
void renderScrollableMenuItem(vs_MenuItem* menuItem)
{
    static char previousFrameBuf = 0;
    static char navigationAnimState = 0;

    int w;
    int frameBuf;
    int animState;
    int bgWidth;
    int isScrollable;
    char temp_v1_2;
    int brightness;
    int var_s0;
    int i;
    u_long* prim;
    u_char* menuText;
    u_int temp_a0;
    u_int xy;
    u_long* before;
    int state;
    int s5;

    menuText = menuItem->text;
    frameBuf = 0;

    if (vs_main_frameBuf == 0) {
        frameBuf = 320;
    }

    xy = *(int*)&menuItem->x;
    before = vs_scratch.frontOt + 8;
    w = menuItem->w;
    animState = menuItem->gradientState;
    isScrollable = menuItem->isScrollable - 1;
    bgWidth = menuItem->backgroundWidth;

    if (vs_main_frameBuf != previousFrameBuf) {

        ++navigationAnimState;
        previousFrameBuf = vs_main_frameBuf;

        if (navigationAnimState >= 12) {
            navigationAnimState = 0;
        }
    }

    state = menuItem->state;

    if ((state == 1) && (menuItem->x < 128u)) {

        var_s0 = navigationAnimState >> 2;

        if (isScrollable == 0) {
            var_s0 -= 5;
        } else {
            var_s0 = state - var_s0;
        }

        vs_battle_setSpriteDefaultTexPage(128,
            (menuItem->x - 14) | ((menuItem->y + var_s0) << 0x10), vs_getWH(16, 16),
            before - 1)[4] = (isScrollable << 4) | vs_getUV0Clut(0, 48, 912, 223);
    }

    i = menuItem->x + 6;

    while ((var_s0 = *menuText++) != vs_char_printString) {
        if (var_s0 == vs_char_spacing) {
            i += *menuText++;
        } else {
            i = vs_mainMenu_renderRowLabel(
                var_s0 | (isScrollable << 0x1F), i, menuItem, before);
        }
    }

    if (w == 0) {
        return;
    }

    prim = vs_scratch.nextPrim;

    for (i = 0, s5 = 0; i < 12; s5 += 8, ++i) {
        if (isScrollable == 0) {
            var_s0 = s5 + 32;
        } else {
            var_s0 = s5;
            var_s0 = 120 - s5;
        }

        prim[0] = (*before & 0xFFFFFF) | (6 << 24);
        prim[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyFull, ditheringOn);
        prim[2] = vs_battle_uiGradientStop(8 - animState, bgWidth, var_s0)
                | vs_getRGB0(primLineG2SemiTrans, 0, 0, 0);
        prim[3] = xy;
        prim[4] = vs_battle_uiGradientStop(animState, bgWidth, var_s0);
        prim[5] = ((xy + w - 1) & 0xFFFF) | ((xy >> 0x10) << 0x10);
        prim[6] = vs_getTpage(0, 0, clut4Bit, semiTransparencyFull, ditheringOff);

        *before = ((u_long)prim << 8) >> 8;
        prim += 7;
        xy += vs_getXY(0, 1);
    }

    vs_scratch.nextPrim = prim;

    if (isScrollable == 0) {
        vs_battle_addTile(before, vs_getRGB0(primTile, 0, 0, 0),
            ((xy + 2) & 0xFFFF) | ((xy >> 0x10) << 0x10), w | vs_getWH(0, 2));
    }

    if (animState != 0) {
        menuItem->gradientState = animState - 1;
    }

    xy += -12 << 16;
    w |= vs_getWH(0, 1);
    var_s0 = (menuItem->x >= 128) << 7;

    for (i = 0; i < 12; ++i) {

        if (isScrollable == 0) {
            brightness = 120 - i * 8;
        } else {
            brightness = i * 8 + 32;
        }

        prim = vs_battle_setSprite(brightness, xy, w, before);

        temp_v1_2 = xy - var_s0;
        temp_a0 = xy >> 0x10;
        xy += 1 << 16;

        prim[1] = ((u_int)(frameBuf + var_s0) >> 6)
                | vs_getTpage(
                    0, 0, semiTransparencySubtract, semiTransparencyFull, ditheringOff);
        prim[4] = temp_v1_2 | (temp_a0 << 8);
    }
}

/**
 * Stores the current cursor position and page and sets
 * the next menu rows.
 */
void setRows(int rowCount, int absoluteRow, char* text[])
{
    int rowTypes[rowCount];
    int i;
    char cursorBackup;

    for (i = 0; i < rowCount; ++i) {
        rowTypes[i] = 0;
    }

    if ((rowCount < 9) || (absoluteRow < 8)) {
        D_800F4EE8.cursorMemories[2] = absoluteRow;
        D_800F4EE8.cursorMemories[3] = 0;
    } else if (absoluteRow >= (rowCount - 8)) {
        D_800F4EE8.cursorMemories[2] = absoluteRow - (rowCount - 9);
        D_800F4EE8.cursorMemories[3] = rowCount - 9;
    } else {
        D_800F4EE8.cursorMemories[2] = 4;
        D_800F4EE8.cursorMemories[3] = absoluteRow - 4;
    }

    cursorBackup = vs_main_settings.cursorMemory;
    vs_main_settings.cursorMemory = 1;

    vs_mainmenu_setMenuRows(rowCount, menuRowInfo(1, 0, 1), text, rowTypes);

    vs_main_settings.cursorMemory = cursorBackup;
}

/**
 * Hoists the selected row to the top, or clears the menu on cancellation.
 */
int getSelectedRow(void)
{
    int row = vs_mainmenu_getSelectedRow();

    if (row < -1) {
        vs_mainMenu_clearMenuExcept(5);
    } else if (row >= 0) {
        vs_mainMenu_flyoutMenuRightAndHoistSelection(D_800F4EE8.cursorMemories[2], 1);
    }

    return row;
}

/**
 * Unused, possibly copied from another menu.
 */
static UNUSED void setMenuRow10(char* text);
static void setMenuRow10(char* text)
{
    vs_MenuItem* menuItem = vs_battle_setMenuItem(10, 320, 34, 140, 9, text);
    menuItem->state = menuItemStateSlideX;
    menuItem->targetPosition0 = 180;
    menuItem->selected = 1;
    menuItem->fontColor = 1;
}

/**
 * Unused, possibly copied from another menu.
 */
static UNUSED void clearMenuExceptRow8(void);
static void clearMenuExceptRow8(void) { vs_mainMenu_clearMenuExcept(8); }

/**
 * Unused, possibly copied from another menu.
 */
static UNUSED void menuReady(void);
static void menuReady(void) { vs_mainmenu_ready(); }

int vs_menu9_exec(u_char* state)
{
    static int initDelay;
    static int calculateProgressComplete;
    static int selectedRow;

    enum state {
        init = 3,
        initData,
        waitMenuReady,
    };

    switch (*state) {
    case init:
        vs_mainMenu_toggleBackgroundFade(1);
        initDelay = 8;
        calculateProgressComplete = 0;
        *state = initData;
        break;

    case initData:
        if (calculateProgressComplete == 0) {
            calculateProgressComplete = calculateProgress();
        }

        if (initDelay != 0) {
            --initDelay;
            break;
        }

        if (calculateProgressComplete == 0) {
            break;
        }

        func_8008A4DC(0);
        func_800CB654(1);

        D_800EB9B0 = 0x200000;
        *state = waitMenuReady;
        // Fallthrough

    case waitMenuReady:
        *state += vs_mainmenu_ready();
        break;

    case 6:
        selectedRow = menuInput();

        if (selectedRow != 0) {

            vs_mainMenu_setBackgroundRenderPriority(-4, 128);
            func_800CB654(0);

            D_800EB9B0 = 0;

            func_8008A4DC(1);
            vs_mainMenu_setMenuCommand(menuActionNone);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            *state = 7;
        }
        break;

    case 7:
        vs_mainMenu_toggleBackgroundFade(0);
        *state = 8;
        break;

    case 8:
        if (vs_mainMenu_backgroundFadeStep == 0) {

            if (selectedRow == 2) {
                vs_battle_menuState.currentMenu = 9;
            }

            vs_mainMenu_hideMenu = 0;
            *state = 0;

            return 1;
        }
        break;
    }
    return 0;
}

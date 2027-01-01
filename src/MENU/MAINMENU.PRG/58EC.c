#define VS_58EC_INCLUDE
#include "common.h"
#include "58ECPrivate.h"
#include "2D10.h"
#include "C48.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/overlay.h"
#include "src/SLUS_010.40/pad.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/BATTLE/BATTLE.PRG/battleUnk.h"
#include "gpu.h"
#include "scratch.h"
#include "vs_string.h"
#include "src/include/uiTexture.h"
#include <libetc.h>
#undef VS_58EC_INCLUDE

typedef struct TextHeader {
    char text[14];
    char disabled;
    char x;
} TextHeader;

char vs_mainMenu_actionMenuState = 0;
static u_short* sortItemsTextBuf = NULL;
static int selectedItemAction = 0;
static char actionsSubMenuId = 0;
static char itemActionCount = 0;
static char itemActionListOffset = 0;

char rangeRiskData[8];
short D_80102488[4];
char D_80102490[8];
short D_80102498[4];
char menuActionsPageOffset;
char vs_mainMenu_currentStatusViewItem;
u_short* vs_mainMenu_menu12Text;
short vs_mainMenu_strIntAgi[8];
u_char vs_mainMenu_selectedStatusViewElement;
char vs_mainMenu_itemStatPage;
short vs_mainMenu_equipmentStats[64];
u_short* vs_mainMenu_itemHelp;
char vs_mainMenu_enabledStatPages;
char vs_mainMenu_equipmentSubtype;
UNUSED char D_80102548[16];
TextHeader textHeaders[2];
char vs_mainMenu_containerEmptyBackup;

void vs_mainMenu_addMenuActions(
    int rowCount, int subMenuId, char const* menuText[], int rowTypes[])
{
    int scrollableRows;

    int i = 0;
    int scrollOffset = 0;
    menuActionsPageOffset = rowCount >> 8;
    rowCount &= 0xFF;

    if (!menuActionsPageOffset) {
        if (rowCount < 7) {
            menuActionsPageOffset = 10 - rowCount;
        } else {
            menuActionsPageOffset = 3;
        }
    }

    actionsSubMenuId = subMenuId;

    if (subMenuId == actionMenuDiscard) {
        i = 1;
    } else if ((vs_main_settings.cursorMemory != 0) && (subMenuId != 3)) {
        i = menuCursorRow(subMenuId);
        scrollOffset = menuCursorPage(subMenuId);
    }

    scrollableRows = rowCount - 7;

    if (scrollableRows < 0) {

        i += scrollOffset;
        scrollOffset = 0;

        if (i >= rowCount) {
            i = 0;
        }

    } else if (scrollableRows < scrollOffset) {

        if ((i + scrollOffset) >= rowCount) {
            i = 0;
            scrollOffset = 0;
        } else {
            i += scrollOffset - scrollableRows;
            scrollOffset = scrollableRows;
        }
    }

    if ((scrollOffset > 0) && (i == 0)) {
        i = 1;
        --scrollOffset;
    }

    if ((scrollOffset < scrollableRows) && (i == 6)) {
        i = 5;
        ++scrollOffset;
    }

    selectedItemAction = i;
    itemActionListOffset = scrollOffset;
    itemActionCount = rowCount;
    vs_mainMenu_actionMenuState = 0;

    sortItemsTextBuf = vs_main_allocHeapR(rowCount * 128);

    for (i = 0; i < rowCount; ++i) {
        char const* text;

        ((ItemsText*)sortItemsTextBuf)[i].menuRowFlags = rowTypes[i];

        if (menuText[i * 2] != NULL) {
            vs_battle_copyAligned(&sortItemsTextBuf[i * 64], menuText[i * 2], 26);

            sortItemsTextBuf[(i * 64) + 13] =
                vs_char_terminator << 8 | vs_char_terminator;
        } else {
            sortItemsTextBuf[i * 64] = vs_char_terminator << 8 | vs_char_terminator;
        }

        text = menuText[i * 2 + 1];

        if (text != NULL) {
            ((u_short*)((ItemsText*)sortItemsTextBuf)[i].description)[0] =
                vs_char_chunkSize;

            vs_battle_copyAligned(&sortItemsTextBuf[(i * 64) + 17], text, 92);

            ((u_short*)((ItemsText*)sortItemsTextBuf)[i].description)[47] =
                vs_char_terminator << 8 | vs_char_terminator;
        } else {
            ((u_short*)((ItemsText*)sortItemsTextBuf)[i].description)[0] =
                vs_char_terminator << 8 | vs_char_terminator;
        }
    }
}

int vs_mainMenu_getSelectedAction(void)
{
    return selectedItemAction + itemActionListOffset;
}

int vs_mainMenu_actionInputProcessed(void)
{
    return sortItemsTextBuf == NULL ? selectedItemAction : -1;
}

/**
 * Draws the action menu row at the specified position.
 *
 * @return The selected row.
 */
static vs_MenuItem* renderActionRow(int row, int x)
{
    vs_MenuItem* menuItem = vs_battle_setMenuItem(row + menuItemsSecondary, x,
        menuTopY + (row + menuActionsPageOffset) * menuRowHeight, menuRowWidth,
        menuItemBgBlue, ((ItemsText*)sortItemsTextBuf)[itemActionListOffset + row].name);

    int flags = ((ItemsText*)sortItemsTextBuf)[itemActionListOffset + row].menuRowFlags;

    menuItem->unselectable = flags & 1;

    if ((row == 0) && (itemActionListOffset != 0)) {
        menuItem->isScrollable = menuItem_scrollUp;
    }

    return menuItem;
}

void vs_mainMenu_renderItemActionMenu(void)
{
    static char cursorAnimStep = 0;

    int selectedAction;
    int i;
    int previousOffset;
    vs_MenuItem* menuItem;

    if (vs_mainMenu_actionMenuState < 10) {
        menuItem = renderActionRow(vs_mainMenu_actionMenuState, -194);
        menuItem->state = menuItemStateSlideLeftEdge;
        menuItem->targetPosition = 0;

        ++vs_mainMenu_actionMenuState;

        if (vs_mainMenu_actionMenuState == itemActionCount) {
            vs_mainMenu_actionMenuState = 16;
        }

        if (vs_mainMenu_actionMenuState == 7) {

            if ((vs_mainMenu_actionMenuState + itemActionListOffset) < itemActionCount) {
                menuItem->isScrollable = 2;
            }

            vs_mainMenu_actionMenuState = 16;
        }

    } else {

        menuItem = vs_battle_getMenuItem(selectedItemAction + menuItemsSecondary);

        vs_mainmenu_setInformationMessage(
            (char*)(sortItemsTextBuf
                    + (((selectedItemAction + itemActionListOffset) * 64) + 16)));

        switch (vs_mainMenu_actionMenuState) {
        case 16:
            if (vs_mainmenu_ready() != 0) {
                vs_mainMenu_actionMenuState = 17;
            }
            break;

        case 17:
            selectedAction = selectedItemAction + itemActionListOffset;
            previousOffset = itemActionListOffset;

            if (vs_main_buttonsPressed.all & PADRup) {

                vs_main_freeHeapR(sortItemsTextBuf);

                sortItemsTextBuf = NULL;
                menuCursorRow(actionsSubMenuId) = selectedItemAction;
                menuCursorPage(actionsSubMenuId) = itemActionListOffset;
                selectedItemAction = -3;
                break;
            }

            if (vs_main_buttonsPressed.all & PADRright) {
                if (menuItem->unselectable == 0) {
                    menuItem->highlighted = 1;
                    vs_main_freeHeapR(sortItemsTextBuf);
                    sortItemsTextBuf = NULL;
                    menuCursorRow(actionsSubMenuId) = selectedItemAction;
                    menuCursorPage(actionsSubMenuId) = itemActionListOffset;
                    selectedItemAction = selectedAction;
                    break;
                }
                vs_battle_playInvalidSfx();
            }

            menuItem->highlighted = 0;

            if (vs_main_buttonsPressed.all & PADRdown) {
                vs_main_freeHeapR(sortItemsTextBuf);
                sortItemsTextBuf = NULL;
                menuCursorRow(actionsSubMenuId) = selectedItemAction;
                menuCursorPage(actionsSubMenuId) = itemActionListOffset;
                selectedItemAction = -2;
                break;
            }

            if (vs_main_buttonRepeat & PADLup) {
                if (itemActionCount < 8) {
                    if (selectedItemAction == 0) {
                        selectedItemAction = itemActionCount - 1;
                    } else {
                        --selectedItemAction;
                    }
                } else if (itemActionListOffset == 0) {
                    if (selectedItemAction == 0) {
                        if (vs_main_buttonsPressed.all & PADLup) {
                            selectedItemAction = 6;
                            itemActionListOffset = itemActionCount - 7;
                        }
                    } else {
                        --selectedItemAction;
                    }
                } else if (selectedItemAction == 1) {
                    --itemActionListOffset;
                } else {
                    --selectedItemAction;
                }
            }

            if (vs_main_buttonRepeat & PADLdown) {
                if (itemActionCount < 8) {
                    if (selectedItemAction == (itemActionCount - 1)) {
                        selectedItemAction = 0;
                    } else {
                        ++selectedItemAction;
                    }
                } else if (itemActionListOffset == (itemActionCount - 7)) {
                    if (selectedItemAction == 6) {
                        if (vs_main_buttonsPressed.all & PADLdown) {
                            selectedItemAction = 0;
                            itemActionListOffset = 0;
                        }
                    } else {
                        ++selectedItemAction;
                    }
                } else if (selectedItemAction == 5) {
                    itemActionListOffset = itemActionListOffset + 1;
                } else {
                    selectedItemAction += 1;
                }
            }

            if (selectedAction != (selectedItemAction + itemActionListOffset)) {
                vs_battle_playMenuChangeSfx();

                if (itemActionListOffset != previousOffset) {
                    int actionCount;

                    char gradientStates[itemActionCount];

                    for (i = 0; i < itemActionCount; ++i) {
                        gradientStates[i] = 0;
                    }

                    actionCount = itemActionCount;

                    if (actionCount > 7u) {
                        actionCount = 7;
                    }

                    for (i = 0; i < actionCount; ++i) {
                        gradientStates[i + previousOffset] =
                            vs_battle_getMenuItem(i + menuItemsSecondary)->gradientState;
                    }

                    for (i = 0;;) {
                        menuItem = renderActionRow(i, 0);
                        menuItem->gradientState =
                            gradientStates[i + itemActionListOffset];
                        ++i;

                        if (i == itemActionCount) {
                            break;
                        }

                        if (i == 7) {
                            if ((itemActionListOffset + 7) < itemActionCount) {
                                menuItem->isScrollable = 2;
                            }
                            break;
                        }
                    }
                }
            }

            menuItem = vs_battle_getMenuItem(selectedItemAction + menuItemsSecondary);
            menuItem->highlighted = 1;
            cursorAnimStep =
                vs_mainMenu_renderCursor(cursorAnimStep, vs_getXY(0, menuItem->y - 8));

            break;
        }
    }
}

void vs_mainMenu_printInformation(int sourceRow, int actionMenuState)
{
    if (actionMenuState < 16) {
        return;
    }

    if (vs_battle_rowTypeBuf[sourceRow] & 1) {

        if ((vs_main_settings.information == 0)
            && (vs_main_buttonsState & (PADLup | PADLdown))) {
            return;
        }

        vs_battle_initInformationTextBox(informationTextBoxHeaderCaution);

        vs_battle_textBoxes[7].state = 11;

    } else if (vs_main_settings.information != 0) {

        vs_battle_initInformationTextBox(informationTextBoxHeaderInformation);

        vs_battle_textBoxes[7].state = 11;

    } else {
        vs_battle_textBoxes[7].state = 0;
    }
}

char vs_mainMenu_displayActionCost = 0;
char vs_mainMenu_cursorColor = 0;
char vs_mainMenu_hideMenu = 0;
int vs_mainMenu_backgroundFadeStep = 0;
static char backgroundFadeState = 0;
static short backgroundOtOffset = -4;
static short backgroundBrightness = 128;
static char menuActionCurrent = 0;
static char menuActionNext = 0;

void vs_mainMenu_setMenuCommand(enum vs_mainMenu_menuCommands action)
{
    menuActionNext = action;
}

/**
 * Renders the menu command, sliding in and out as necessary.
 */
static void renderMenuCommand(void)
{
    static int actionYPos = 0;
    static u_short menuActionUvs[] = { vs_getUV(0, 0), vs_uiUV(menuCommandCommand),
        vs_uiUV(menuCommandMenu), vs_uiUV(menuCommandNum), vs_uiUV(menuCommandWarning),
        vs_uiUV(menuCommandHelp), vs_uiUV(menuCommandInfo) };
    static int menuActionSizes[] = { vs_getXY(0, 0), vs_uiWH(menuCommandCommand),
        vs_uiWH(menuCommandMenu), vs_uiWH(menuCommandNum), vs_uiWH(menuCommandWarning),
        vs_uiWH(menuCommandHelp), vs_uiWH(menuCommandInfo), vs_getXY(0, 0) };

    u_long* prim;
    int action = menuActionCurrent;
    int y = actionYPos;

    if (action != menuActionNext) {
        if (y == 0) {
            menuActionCurrent = menuActionNext;
            return;
        }
        y -= 2;
    } else if (y < 12) {
        y += 2;
    }

    actionYPos = y;

    if (action != 0) {
        prim = vs_battle_setSprite((1 << 8) | 128,
            (uiScreenWidth - uiMargin - (menuActionSizes[action] & 0xFF))
                | ((actionYPos - 4) << 16),
            menuActionSizes[action], vs_scratch.frontOt);
        prim[1] = vs_uiTpageCmd(tex0, clut4Bit, semiTransparencyFull, ditheringOff);
        prim[4] = menuActionUvs[action] | vs_uiGetUV0ClutAt(0, 0, VS_UI_CLUT_1);
    }
}

void vs_mainMenu_toggleBackgroundFade(int fadeState)
{
    if (fadeState != 0) {
        backgroundOtOffset = -4;
        backgroundBrightness = 128;
    }

    backgroundFadeState = fadeState;
}

void vs_mainMenu_deactivateMenuItem(int row)
{
    vs_MenuItem* menuItem = &vs_battle_menuItems[row];
    menuItem->state = menuItemStateInactive;
}

void vs_mainMenu_dismissInformationBox(void) { vs_battle_dismissTextBox(7); }

void vs_mainMenu_initInformationBox(void)
{
    if (vs_main_settings.information != 0) {
        vs_battle_initInformationTextBox(informationTextBoxHeaderInformation);
    } else {
        vs_mainMenu_dismissInformationBox();
    }
}

void vs_mainmenu_setInformationMessage(char const* message)
{
#pragma vsstring(start)
    static char infoMessage[] =
        "|!0|000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\0\0";
#pragma vsstring(end)

    vs_battle_memcpy(&infoMessage[2], message, 96);
    vs_battle_textBoxes[7].unk0.speakerActor = 32;
    vs_battle_setTextBox(7, infoMessage);
}

void vs_mainmenu_renderButton(
    enum vs_mainMenu_buttonIDs buttonId, int x, int y, u_long* before)
{
    if (before == NULL) {
        before = vs_scratch.frontOt;
    }

    vs_battle_setSpriteDefaultTexPage(128, vs_getXY_2(x, y), vs_getWH(16, 16),
        before)[4] = vs_uiGetUV0Clut((buttonId & 3) * 16 + vs_uiU(buttonTriangle),
        ((buttonId & 4) * 4) + vs_uiV(buttonTriangle), buttonTriangle);
}

int vs_mainMenu_renderCursor(u_int animStep, int xy)
{
    int clut;
    int cursorAnimStep = animStep >> (vs_mainMenu_cursorColor * 8);

    u_long* prim = vs_battle_setSpriteDefaultTexPage(
        vs_battle_cursorBrightnessAnimation[cursorAnimStep], xy, vs_uiWH(menuCursor),
        vs_scratch.frontOt);

    if (vs_mainMenu_cursorColor == 0) {
        clut = vs_uiUV0Clut(menuCursor);
    } else {
        clut = vs_uiUV0Clut(menuCursorColor1);
    }

    prim[4] = clut;
    vs_mainMenu_cursorColor = 0;

    return (cursorAnimStep + 1) & 0xF;
}

int vs_mainMenu_renderIntColor(int value, int xy, int color, u_long* before)
{
    int buf;
    int bcd = value;

    if (value < 0) {
        bcd = -value;
    }

    do {
        bcd = vs_battle_toBCD(bcd);
        buf = ((bcd & 0xF) << 8) | ('0' << 8) | rawTextAlignRight;

        vs_battle_renderTextRawColor((char*)&buf, xy, color, before);

        bcd >>= 4;
        xy -= 8;
    } while (bcd != 0);

    if (value < 0) {
        buf = ('-' << 8) | rawTextAlignRight;
        vs_battle_renderTextRawColor((char*)&buf, xy + 1, color, before);
    }

    return xy;
}

int vs_mainMenu_renderIntWithThreshold(int value, int xy, int threshold, u_long* before)
{
    int color = vs_getRGB888(128, 128, 128);

    if (threshold < value) {
        color = vs_getRGB888(32, 64, 128);
    }

    if (value < threshold) {
        color = vs_getRGB888(128, 64, 32);
    }

    return vs_mainMenu_renderIntColor(value, xy, color, before);
}

void vs_mainMenu_renderIntColorDefault(int value, int xy, u_long* before)
{
    vs_mainMenu_renderIntColor(value, xy, vs_getRGB888(128, 128, 128), before);
}

/**
 * Fades the top or bottom 16 pixels of the icon, used for elements at the
 * very top or bottom of the menu.
 */
static void renderFeatheredIcon(int direction, int xy, int uvClut, u_long* before)
{
    int i = 0;

    if (direction < 0) {
        xy += vs_getXY(0, 15);
        uvClut += vs_getUV0Clut(0, 15, 0, 0);
    }

    do {
        ++i;

        vs_battle_setSpriteDefaultTexPage(
            (i * 8) | (1 << 8), xy, vs_getWH(16, 1), before)[4] = uvClut;

        xy += vs_getXY(0, direction);
        uvClut += vs_getUV0Clut(0, direction, 0, 0);
    } while (i < 16);
}

/**
 * Draws the material indicator character.
 */
static void renderItemMaterial(int materialId, int xy)
{
    u_long* prim = vs_battle_setSpriteDefault(vs_uiWH(materialWood), xy);
    int uv = (((materialId / 3) * 8) + vs_uiU(materialWood))
           | ((((materialId % 3) * 8) + vs_uiV(materialWood)) << 8);

    if (materialId == 2) {
        prim[4] = uv | (vs_uiGetClutAt(VS_UI_CLUT_6) << 16);
    } else {
        prim[4] = uv | (vs_uiGetClutAt(VS_UI_CLUT_5) << 16);
    }
}

/**
 * Draws the "Set" or "Eqp" icon.
 */
static void renderOutsetIcon(int icon, int xy)
{
    vs_battle_setSpriteDefault(vs_getWH(16, 16), xy)[4] =
        vs_uiGetUV0Clut(vs_uiU(labelEQP) - (icon * 16), vs_uiV(labelEQP), labelEQP);
}

void vs_mainMenu_renderMenuRowIcon(int icon, int x, int y)
{
    static u_short iconUvs[] = { vs_uiUV(iconBladeDagger), vs_uiUV(iconBladeSword),
        vs_uiUV(iconBladeGreatSword), vs_uiUV(iconBladeAxeAndMace),
        vs_uiUV(iconBladeGreatAxe), vs_uiUV(iconBladeStaff), vs_uiUV(iconBladeHeavyMace),
        vs_uiUV(iconBladePolearm), vs_uiUV(iconBladeCrossbow), vs_uiUV(iconArmorGlove),
        vs_uiUV(iconGripHilt), vs_uiUV(iconGripHaft), vs_uiUV(iconGripPolearm),
        vs_uiUV(iconGripBolt), vs_uiUV(iconArmorShield), vs_uiUV(iconArmorHelm),
        vs_uiUV(iconArmorBreastArmor), vs_uiUV(iconArmorLeggings),
        vs_uiUV(iconArmorGlove), vs_uiUV(iconArmorUnused), vs_uiUV(iconArmorAccessory),
        vs_uiUV(iconGem), vs_uiUV(padStartButton), vs_uiUV(iconCategoryWeapons),
        vs_uiUV(iconCategoryBlades), vs_uiUV(iconCategoryGrips),
        vs_uiUV(iconCategoryShields), vs_uiUV(iconCategoryArmor),
        vs_uiUV(iconCategoryGems), vs_uiUV(iconCategoryMisc),
        vs_uiUV(iconCategoryOptions), vs_uiUV(labelEQP), vs_uiUV(labelSET) };

    int fade = icon >> 16;
    int brightness = (icon >> 8) & 1;
    icon = (icon - 1) & 0xFF;

    if (fade == 0) {
        u_long* prim = vs_battle_setSpriteDefaultTexPage(
            64 << brightness, vs_getXY_2(x, y), vs_getWH(16, 16), vs_scratch.frontOt + 1);

        prim[4] = vs_uiGetUV0ClutAt(iconUvs[icon], 0, VS_UI_CLUT_16);

        if (icon >= 23) {
            prim[3] -= 12;
            prim[4] = vs_uiGetUV0ClutAt(iconUvs[icon], 0, VS_UI_CLUT_13);
        }

    } else {
        if (fade == 2) {
            fade = -1;
        }

        renderFeatheredIcon(fade, vs_getXY_2(x, y),
            vs_uiGetUV0ClutAt(iconUvs[icon], 0, VS_UI_CLUT_16), vs_scratch.frontOt + 1);
    }
}

void vs_mainmenu_setActionCost(
    enum actionCostSlot slot, char const* text, int xOffset, int disabled)
{
    vs_mainMenu_displayActionCost = 1;

    vs_battle_rMemcpy(&textHeaders[slot], text, 14);

    textHeaders[slot].disabled = disabled;
    textHeaders[slot].x = xOffset;
}

/**
 * Slides and renders the ability cost element.
 */
static void renderAbilityCost(void)
{
    static u_char animState = 8;

    u_long* scratch = vs_scratch.depthOt - 1;

    if (vs_mainMenu_displayActionCost != 0) {
        if (animState != 0) {
            --animState;
        }
    } else {
        if (animState < 5) {
            animState = 5;
        } else if (animState < 8) {
            ++animState;
        }
    }

    if (animState < 8) {
        int i;
        u_long* poly;
        int x0;
        int x1 = -vs_battle_rowAnimationSteps[animState];

        for (i = 0; i < 2; ++i) {
            vs_battle_renderTextRawColor(textHeaders[i].text,
                ((x1 + textHeaders[i].x) & 0xFFFF) | (160 << 16),
                vs_getRGB888(128, 128, 128) >> textHeaders[i].disabled, NULL);
        }

        x0 = x1 & 0xFFFF;
        poly = vs_scratch.nextPrim;

        poly[0] = (*scratch & 0xFFFFFF) | 0x0A000000;
        poly[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOn);
        poly[2] = vs_getRGB0(primPolyG4, 8, 8, 32);
        poly[3] = x0 | (160 << 16);
        poly[4] = vs_getRGB888(64, 48, 102);
        poly[5] = (x1 + actionCostWidth) | (160 << 16);
        poly[6] = vs_getRGB888(8, 8, 32);
        poly[7] = x0 | (171 << 16);
        poly[8] = vs_getRGB888(64, 48, 102);
        poly[9] = (x1 + actionCostWidth) | (171 << 16);
        poly[10] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);

        *scratch = vs_getTagAddr(poly);
        vs_scratch.nextPrim = poly + 11;

        vs_battle_addTile(scratch, vs_getRGB0(primTile, 0, 0, 0), x0 | (162 << 16),
            vs_getWH(actionCostWidth + 2, 11));
    }
}

void vs_mainmenu_renderButtonBackground(int x, int y, int w, int h)
{
    int i;
    u_long* var_t2 = vs_scratch.nextPrim;
    u_long* temp_v1 = vs_scratch.depthOt - 3;

    for (i = 0; i < h; ++i) {
        var_t2[0] = vs_getTag(u_long[6], temp_v1[0]);
        var_t2[1] = vs_getTpage(0, 0, 0, 0, ditheringOn);
        var_t2[2] = vs_getRGB0(primLineG2, 64, 56, 32);
        var_t2[3] = ((x & 0xFFFF) | ((y + i) << 0x10));
        var_t2[4] = vs_getRGB888(16, 16, 8);
        var_t2[5] = vs_getXY_2((x + w) - i, y + i);
        var_t2[6] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);
        temp_v1[0] = vs_getTagAddr(var_t2);
        var_t2 += 7;
    }

    vs_scratch.nextPrim = var_t2;
}

void vs_mainMenu_setBackgroundRenderPriority(int otOffset, int brightness)
{
    if (otOffset > 0) {
        vs_battle_lowerScreenUiState |= 2;
    } else {
        vs_battle_lowerScreenUiState &= 1;
    }

    backgroundOtOffset = otOffset;
    backgroundBrightness = brightness;
}

void vs_mainMenu_unpackMenubg(u_int* buf)
{
    static RECT rects[] = { { 640, 256, 32, 240 }, { 768, 256, 32, 240 } };

    int var_a2;
    int i;
    u_int var_v1;
    void* data = vs_overlay_slots[2];
    u_int* temp_t1 = data + 0x200;

    for (i = 0, var_a2 = 0; i < 0x1780;) {

        u_int temp_a0 = temp_t1[i++];

        for (var_v1 = temp_a0 & 0xFFFF; var_v1 != 0; --var_v1) {
            buf[var_a2++] = 0;
        }

        for (var_v1 = temp_a0 >> 16; var_v1 != 0; --var_v1) {
            buf[var_a2++] = temp_t1[i++];
        }
    }

    func_8007DFF0(0x1A, 3, 6);
    ClearImage(&rects[0], 0, 0, 0);
    ClearImage(&rects[1], 0, 0, 0);

    if (((vs_battle_menuState.currentMenu & 0x3F) == vsMenuIdData)
        && (vs_battle_menuLockFlags & vsMenuLockScripted)
        && (vs_main_stateFlags.gameOver == 1)) {
        vs_battle_renderImage(vs_getXY(640, 511), data, vs_getWH(256, 1));
    } else {
        vs_main_loadClut((u_short*)data, 3, 0, 256);
    }

    vs_battle_renderImage(vs_getXY(672, 256), buf, vs_getWH(96, 240));
    vs_mainMenu_setBackgroundRenderPriority(-4, 128);
}

char vs_mainMenu_itemsListRow = 0;
static u_short* itemsText = NULL;
static int selectedRow = 0;
static u_char currentSubMenuId = 0;
static char subMenuLevel = 0;
static char subMenuPage = 0;
static char menuRowExtraWidth = 0;
static u_short subMenuRowCount = 0;

void vs_mainmenu_setMenuRows(
    int rowCount, int rowInfo, char const* strings[], int rowTypes[])
{
    int temp_v1_2;
    int var_v0;
    u_int var_a0;

    int i = 0;
    int page = 0;
    int subMenuId = rowInfo & 0xFF;
    menuRowExtraWidth = (rowInfo >> 0xC);
    currentSubMenuId = subMenuId;
    rowInfo = (rowInfo >> 8) & 0xF;

    if (vs_main_settings.cursorMemory != 0) {
        i = menuCursorRow(subMenuId);
        page = menuCursorPage(subMenuId);
    }

    temp_v1_2 = rowCount - menuVisibleRows(rowInfo);

    if (temp_v1_2 < 0) {
        i += page;
        page = 0;
        if (i >= rowCount) {
            i = 0;
        }
    } else {
        if (temp_v1_2 < page) {
            if ((i + page) >= rowCount) {
                i = 0;
                page = 0;
            } else {
                i += page - temp_v1_2;
                page = temp_v1_2;
            }
        }

        var_v0 = page < temp_v1_2;

        if ((page > 0) && (i == 0)) {
            i = 1;
            page -= 1;
            var_v0 = page < temp_v1_2;
        }

        if (var_v0 != 0) {
            var_a0 = rowCount << 7;
            if (i == (menuVisibleRows(rowInfo) - 1)) {
                i -= 1;
                page += 1;
                ;
            }
        }
    }

    selectedRow = i;

    subMenuPage = page;
    subMenuRowCount = rowCount;
    subMenuLevel = rowInfo;
    vs_mainMenu_itemsListRow = 0;

    itemsText = vs_main_allocHeapR(rowCount * 128);

    for (i = 0; i < rowCount; ++i) {
        char const* text;

        ((ItemsText*)itemsText)[i].menuRowFlags = rowTypes[i];

        if (strings[i * 2] != NULL) {
            vs_battle_copyAligned(&itemsText[i * 64], strings[i * 2], 26);

            itemsText[(i * 64) + 13] = vs_char_terminator << 8 | vs_char_terminator;
        } else {
            itemsText[i * 64] = vs_char_terminator << 8 | vs_char_terminator;
        }

        text = strings[i * 2 + 1];

        if (text != NULL) {
            ((u_short*)((ItemsText*)itemsText)[i].description)[0] = vs_char_chunkSize;

            vs_battle_copyAligned(&itemsText[(i * 64) + 17], text, 92);

            ((u_short*)((ItemsText*)itemsText)[i].description)[47] =
                vs_char_terminator << 8 | vs_char_terminator;
        } else {
            ((u_short*)((ItemsText*)itemsText)[i].description)[0] =
                vs_char_terminator << 8 | vs_char_terminator;
        }
    }
}

int vs_mainMenu_storeCursor(void)
{
    vs_main_freeHeapR(itemsText);

    itemsText = NULL;
    menuCursorRow(currentSubMenuId) = selectedRow;
    menuCursorPage(currentSubMenuId) = subMenuPage;

    return (selectedRow + subMenuPage)
         | ((selectedRow + (subMenuLevel * menuItemsPerLevel)) << 8);
}

int vs_mainMenu_getConfirmedRow(void) { return selectedRow + subMenuPage; }

int vs_mainmenu_getSelectedRow(void) { return itemsText != NULL ? -1 : selectedRow; }

/**
 * Sets the individual properties of a row based on its rowflags.
 */
static vs_MenuItem* initItemRow(int row, int x)
{
    int temp_v1;
    vs_MenuItem* menuItem = vs_battle_setMenuItem(
        row + (subMenuLevel * menuItemsPerLevel), x,
        menuTopY + (row + subMenuLevel) * menuRowHeight, menuRowExtraWidth + menuRowWidth,
        menuItemBgBlue, ((ItemsText*)itemsText)[subMenuPage + row].name);

    int flags = ((ItemsText*)itemsText)[subMenuPage + row].menuRowFlags;

    menuItem->unselectable = flags & 1;
    // Adds menuItemBgOlive to rows flagged rowTypeSecondary
    menuItem->backgroundColor += (flags & 2) * 12;

    temp_v1 = (flags >> 3) & 1;

    menuItem->selected = temp_v1;
    menuItem->fontColor = temp_v1 | ((flags >> 2) & 1);
    menuItem->rowIcon = (flags >> 26);

    if ((row == 0) && (subMenuPage != 0)) {
        menuItem->isScrollable = menuItem_scrollUp;
    }

    row = (flags >> 9) & 0x7F;

    if (row <= 100) {
        menuItem->count = row;
    } else if (row <= 102) {
        menuItem->outsetIcon = row - 100;
    } else {
        menuItem->subText = vs_battle_limbNames[row - 103];
    }

    menuItem->material = (flags >> 16) & 7;
    menuItem->max = (flags >> 19) & 0x7F;
    return menuItem;
}

void vs_mainMenu_renderItemsList(void)
{
    static char cursorAnimStep = 0;

    int absRow;
    int temp_v1;
    int i;
    int var_s1;
    int page;
    vs_MenuItem* menuItem;

    if (subMenuRowCount == 0) {

        if (itemsText != NULL) {
            vs_main_freeHeapR(itemsText);
            itemsText = NULL;
        }

        selectedRow = -2;
        return;
    }

    if (vs_mainMenu_itemsListRow < 10) {

        menuItem = initItemRow(vs_mainMenu_itemsListRow, 320);

        menuItem->state = menuItemStateSlideRightEdge;
        ++vs_mainMenu_itemsListRow;
        menuItem->targetPosition = 194 - menuRowExtraWidth;

        if (vs_mainMenu_itemsListRow == subMenuRowCount) {
            vs_mainMenu_itemsListRow = 16;
        }

        if (vs_mainMenu_itemsListRow == menuVisibleRows(subMenuLevel)) {

            if ((vs_mainMenu_itemsListRow + subMenuPage) < subMenuRowCount) {
                menuItem->isScrollable = menuItem_scrollDown;
            }

            vs_mainMenu_itemsListRow = 16;
        }
    } else {

        menuItem =
            vs_battle_getMenuItem(selectedRow + (subMenuLevel * menuItemsPerLevel));
        vs_mainmenu_setInformationMessage(
            (char*)(itemsText + (((selectedRow + subMenuPage) * 64) + 16)));

        switch (vs_mainMenu_itemsListRow) {
        case 16:
            if (vs_mainmenu_ready()) {
                vs_mainMenu_itemsListRow = 17;
            }
            return;

        case 17:
            absRow = selectedRow + subMenuPage;
            page = subMenuPage;

            if (vs_main_buttonsPressed.all & PADRup) {

                vs_battle_playMenuLeaveSfx();
                vs_main_freeHeapR(itemsText);

                itemsText = NULL;
                menuCursorRow(currentSubMenuId) = selectedRow;
                menuCursorPage(currentSubMenuId) = subMenuPage;
                selectedRow = -3;

                return;
            }

            if (vs_main_buttonsPressed.all & PADRright) {
                if (menuItem->unselectable == 0) {

                    menuItem->highlighted = 1;

                    vs_battle_playMenuSelectSfx();
                    vs_main_freeHeapR(itemsText);

                    itemsText = NULL;
                    menuCursorRow(currentSubMenuId) = selectedRow;
                    menuCursorPage(currentSubMenuId) = subMenuPage;
                    selectedRow = absRow;

                    return;
                }

                vs_battle_playInvalidSfx();
            }

            menuItem->highlighted = 0;

            if (vs_main_buttonsPressed.all & PADRdown) {

                vs_battle_playMenuLeaveSfx();
                vs_main_freeHeapR(itemsText);

                itemsText = NULL;
                menuCursorRow(currentSubMenuId) = selectedRow;
                menuCursorPage(currentSubMenuId) = subMenuPage;
                selectedRow = -2;

                return;
            }

            if (vs_main_buttonRepeat & PADLup) {

                if (subMenuRowCount <= menuVisibleRows(subMenuLevel)) {

                    if (selectedRow == 0) {
                        selectedRow = subMenuRowCount - 1;
                    } else {
                        --selectedRow;
                    }

                } else if (subMenuPage == 0) {

                    if (selectedRow == 0) {
                        if (vs_main_buttonsPressed.all & PADLup) {
                            selectedRow = menuVisibleRows(subMenuLevel) - 1;
                            subMenuPage = subMenuLevel + (subMenuRowCount - 10);
                        }
                    } else {
                        --selectedRow;
                    }

                } else if (selectedRow == 1) {
                    --subMenuPage;
                } else {
                    --selectedRow;
                }
            }

            if (vs_main_buttonRepeat & PADLdown) {

                if (subMenuRowCount <= menuVisibleRows(subMenuLevel)) {

                    if (selectedRow == (subMenuRowCount - 1)) {
                        selectedRow = 0;
                    } else {
                        ++selectedRow;
                    }

                } else if (subMenuPage
                           == (subMenuRowCount - menuVisibleRows(subMenuLevel))) {

                    if (selectedRow == (menuVisibleRows(subMenuLevel) - 1)) {

                        if (vs_main_buttonsPressed.all & PADLdown) {
                            selectedRow = 0;
                            subMenuPage = 0;
                        }

                    } else {
                        ++selectedRow;
                    }

                } else if (selectedRow == (menuVisibleRows(subMenuLevel) - 2)) {
                    ++subMenuPage;
                } else {
                    ++selectedRow;
                }
            }

            if (absRow != (selectedRow + subMenuPage)) {

                vs_battle_playMenuChangeSfx();

                if (subMenuPage != page) {

                    char gradientStates[subMenuRowCount];

                    for (i = 0; i < subMenuRowCount; ++i) {
                        gradientStates[i] = 0;
                    }

                    var_s1 = subMenuRowCount;
                    temp_v1 = menuVisibleRows(subMenuLevel);

                    if (temp_v1 < var_s1) {
                        var_s1 = temp_v1;
                    }

                    for (i = 0; i < var_s1; ++i) {
                        gradientStates[i + page] =
                            vs_battle_getMenuItem(i + (subMenuLevel * menuItemsPerLevel))
                                ->gradientState;
                    }

                    for (i = 0;;) {
                        menuItem = initItemRow(i, 194 - menuRowExtraWidth);
                        menuItem->gradientState = gradientStates[i + subMenuPage];
                        i += 1;

                        if (i == subMenuRowCount) {
                            break;
                        }

                        if (i == menuVisibleRows(subMenuLevel)) {
                            if ((i + subMenuPage) < subMenuRowCount) {
                                menuItem->isScrollable = menuItem_scrollDown;
                            }
                            break;
                        }
                    }
                }
            }

            vs_battle_getMenuItem(selectedRow + (subMenuLevel * menuItemsPerLevel))
                ->highlighted = 1;

            cursorAnimStep = vs_mainMenu_renderCursor(cursorAnimStep,
                (180 - menuRowExtraWidth)
                    | ((((selectedRow + subMenuLevel) * 16) + 10) << 0x10));

            break;
        }
    }
}

/**
 * Renders the background with optional transparency.
 *
 * @param brightness Passed as the fade step from 0-16, if < 16 the background
 * will blend with the previous screen.
 */
static void renderBackground(int brightness)
{
    int opaque;
    u_long* prim;

    int uCoord = 0;
    u_long* before = vs_scratch.depthOt + backgroundOtOffset;

    if (vs_main_frameBuf == 0) {
        uCoord = 320;
    }

    brightness *= 8;
    opaque = brightness == 128;

    if (opaque) {
        brightness = backgroundBrightness;
    } else {
        brightness |= 256;
    }

    prim = vs_battle_setSprite(brightness, 256, vs_getWH(64, 240), before);
    prim[1] = vs_getTpage(768, 256, clut8Bit, semiTransparencyFull, ditheringOff);
    prim[4] = vs_getUV0Clut(0, 0, 768, 227);

    prim = vs_battle_setSprite(brightness, 0, vs_getWH(256, 240), before);
    prim[1] = vs_getTpage(640, 256, clut8Bit, semiTransparencyFull, ditheringOff);
    prim[4] = vs_getUV0Clut(0, 0, 768, 227);

    if (!opaque) {
        int new_var = 288;
        brightness = (256 | 128) - brightness;

        vs_battle_setSprite(brightness, 0, vs_getWH(256, 240), before)[1] =
            (((u_int)uCoord >> 6) | new_var
                | vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff));
        vs_battle_setSprite(brightness, 256, vs_getWH(64, 240), before)[1] =
            (((uCoord + 256) >> 6) | new_var
                | vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff));
    }
}

#pragma vsstring(start)
int vs_mainMenu_renderRowLabel(
    u_int character, int x, vs_MenuItem* menuItem, u_long* before)
{
    int i;
    int uvClut;
    u_long* prim;
    int new_var;

    int s7 = character >> 0x1F;
    character &= 0xFFFF;
    new_var = vs_char_nonPrinting;

    if ((character < new_var) && (character == ' ')) {
        do {
            do {
                return x + 6;
            } while (0);
        } while (0);
    }

    i = menuItem->fontColor * 16;

    if (menuItem->fontColor == 0) {
        i = menuItem->unselectable * 48;
    }

    uvClut = (((character & 0x1FF) % 21) * 0xC) | (((character & 0x1FF) / 21) * 0xC00)
           | (getClut(i + 896, 222) << 16);

    for (i = 0; i < 12; ++i) {

        prim = vs_battle_setSprite(s7 == 0 ? (i * 8) + 264 : 352 - (i * 8),
            vs_getXY_2(x, menuItem->y + i), vs_getWH(12, 1), before);
        prim[4] = uvClut;
        prim[1] = vs_getTpage(832, 0, clut4Bit, semiTransparencyFull, 0);
        uvClut += 256;
    }

    return x + vs_battle_characterWidths[character];
}
#pragma vsstring(end)

char vs_mainMenu_freezeTabArrows = 0;

void vs_mainMenu_renderTabNavigation(int mode)
{
    static char arrowAnimState = 11;
    static char const* controls[] = { "1", "L", "1", "R" };
    static int controlPositions[] = { vs_getXY(216, 8), vs_getXY(210, 8),
        vs_getXY(288, 8), vs_getXY(282, 8) };
    int i;
    int color;
    int clut;
    u_int xy;

    clut = vs_uiGetUV0Clut(0, 0, pagePrevious);
    color = vs_getRGB888(64, 64, 64);

    if ((vs_mainMenu_freezeTabArrows != 0) || (arrowAnimState != 11)) {

        clut = vs_uiGetUV0Clut(0, 0, pagePreviousActive);
        ++arrowAnimState;
        color = vs_getRGB888(128, 128, 128);

        if (arrowAnimState >= 12) {
            arrowAnimState = 0;
        }
    }

    xy = arrowAnimState >> 2;

    if (mode != 0) {
        for (i = 0; i < 4; ++i) {
            vs_battle_renderTextRawColor(controls[i], controlPositions[i], color, NULL);
        }
        i = vs_getXY(200, 5);
    } else {
        i = vs_getXY(16, 16);
    }

    vs_battle_setSpriteDefault(vs_uiWH(pagePrevious), i - xy)[4] =
        clut | vs_uiUV(pagePrevious);

    i = vs_getXY(162, 17);

    if (mode != 0) {
        i = vs_getXY(292, 6);
    }

    vs_battle_setSpriteDefault(vs_uiWH(pageNext), i + xy)[4] = clut | vs_uiUV(pageNext);
}

/**
 * Invoked on rows that have more rows above or below them.
 */
static void renderScrollableRow(vs_MenuItem* menuItem)
{
    static char previousFrameBuf = 0;
    static char animState = 0;

    int wh;
    u_int sp14;
    int gradientState;
    int backgroundColor;
    int scroll;
    int temp_v1_2;
    int i;
    u_long* prim;
    int var_s3;
    u_int xy;
    int temp_a0;
    u_long* before;

    char* ptr = &menuItem->text[0];
    sp14 = 0;

    if (vs_main_frameBuf == 0) {
        sp14 = 320;
    }

    xy = *(int*)&menuItem->x;
    before = vs_scratch.frontOt + 2;
    wh = menuItem->w;
    gradientState = menuItem->gradientState;
    scroll = menuItem->isScrollable - 1;
    backgroundColor = menuItem->backgroundColor;

    if (vs_main_frameBuf != previousFrameBuf) {

        ++animState;
        previousFrameBuf = vs_main_frameBuf;

        if (animState >= 12) {
            animState = 0;
        }
    }

    var_s3 = animState >> 2;
    var_s3 = scroll == 0 ? var_s3 - 5 : 1 - var_s3;

    if (menuItem->x == 0) {

        for (i = menuItemsSecondary; i < menuItemCount; ++i) {
            if (vs_battle_getMenuItem(i)->state >= menuItemStateSlideRightEdge) {
                break;
            }
        }

        if (i == menuItemCount) {
            prim = before - 2;
            vs_battle_setSpriteDefaultTexPage(
                128, vs_getXY_2(126, menuItem->y + var_s3), vs_getWH(16, 16), prim)[4] =
                vs_uiGetUV0Clut(scroll * 16 + vs_uiU(pagePrevious), vs_uiV(pagePrevious),
                    pagePrevious);
        }

    } else {

        for (i = 0; i < menuItemsSecondary; ++i) {
            if (vs_battle_getMenuItem(i)->state >= menuItemStateSlideRightEdge) {
                break;
            }
        }

        if (i == menuItemsSecondary) {
            vs_battle_setSpriteDefaultTexPage(128,
                vs_getXY_2(menuItem->x - 14, menuItem->y + var_s3), vs_getWH(16, 16),
                before - 2)[4] = vs_uiGetUV0Clut(scroll * 16 + vs_uiU(pagePrevious),
                vs_uiV(pagePrevious), pagePrevious);
        }
    }

    i = menuItem->x + 6;

    if (menuItem->rowIcon != 0) {
        i = menuItem->x + 22;
    }

    while ((var_s3 = *ptr++) != 0xFF) {
        if (var_s3 == vs_char_spacing) {
            i += *ptr++;
        } else {
            i = vs_mainMenu_renderRowLabel(
                var_s3 | (scroll << 0x1F), i, menuItem, before);
        }
    }

    if (wh != 0) {
        prim = vs_scratch.nextPrim;

        for (i = 0; i < 12; ++i) {

            if (scroll == 0) {
                var_s3 = i * 8 + 32;
            } else {
                var_s3 = 120 - i * 8;
            }

            prim[0] = vs_getTag(u_long[6], *before);
            prim[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyFull, ditheringOn);
            prim[2] = vs_battle_uiGradientStop(8 - gradientState, backgroundColor, var_s3)
                    | 0x52000000;
            prim[3] = xy;
            prim[4] = vs_battle_uiGradientStop(gradientState, backgroundColor, var_s3);
            prim[5] = ((xy + wh - 1) & 0xFFFF) | ((xy >> 0x10) << 0x10);
            prim[6] = vs_getTpage(0, 0, clut4Bit, semiTransparencyFull, ditheringOff);

            *before = vs_getTagAddr(prim);
            prim += 7;
            xy += vs_getXY(0, 1);
        }

        vs_scratch.nextPrim = prim;

        if (scroll == 0) {
            vs_battle_addTile(before, vs_getRGB0(primTile, 0, 0, 0),
                vs_getXY_2(xy + 2, xy >> 16), wh | vs_getWH(0, 2));
        }

        if (gradientState != 0) {
            menuItem->gradientState = gradientState - 1;
        }

        xy = xy + 0xFFF40000;

        wh |= vs_getWH(0, 1);
        var_s3 = ((menuItem->x < 0x80) ^ 1) << 7;

        for (i = 0; i < 12; ++i) {
            prim = vs_battle_setSprite(
                scroll == 0 ? 120 - i * 8 : i * 8 + 32, xy, wh, before);
            temp_v1_2 = (xy - var_s3);
            temp_a0 = xy >> 0x10;
            xy += vs_getXY(0, 1);
            prim[1] = ((sp14 + var_s3) >> 6)
                    | vs_getTpage(0, 0, semiTransparencySubtract, semiTransparencyFull,
                        ditheringOff);
            prim[4] = temp_v1_2 & 0xFF;
            prim[4] = prim[4] | (temp_a0 << 8);
        }
    }
}

static void renderMenuItems(void)
{
    int i;
    vs_MenuItem* menuItem = vs_battle_menuItems;

    for (i = 0; i < menuItemCount; ++i, ++menuItem) {
        int var_v1;
        u_long* before;
        int target;
        int origin;
        int temp_a1;

        int j = menuItem->state;

        if (j == menuItemStateInactive) {
            continue;
        }

        switch (j) {
        case menuItemStateIdle:
            break;

        case menuItemStateSlideRightEdge:
            origin = menuItem->x;
            target = menuItem->targetPosition;

            if (origin < target) {

                origin += 32;

                if (target < origin) {
                    origin = target;
                }
            } else {
                if (target < origin) {

                    for (j = 1; j < 16; ++j) {
                        if ((target + vs_battle_rowAnimationSteps[j]) >= origin) {
                            break;
                        }
                    }

                    origin = target + vs_battle_rowAnimationSteps[j - 1];

                    if ((target >= 155) && (menuItem->w < (320 - origin))) {

                        menuItem->w = 64 - origin;

                        if ((320 - origin) > 165) {
                            menuItem->w = 165;
                        }
                    }
                }
            }

            menuItem->x = origin;

            if (origin == target) {
                menuItem->state = menuItemStateIdle;
            }

            break;

        case menuItemStateSlideY:
            origin = menuItem->y;
            target = menuItem->targetPosition;

            if (origin < target) {

                for (j = 1; j < 16; ++j) {
                    if (origin >= (target - vs_battle_rowAnimationSteps[j])) {
                        break;
                    }
                }

                origin = target - vs_battle_rowAnimationSteps[j - 1];

            } else if (target < origin) {

                for (j = 1; j < 16; ++j) {
                    if ((target + vs_battle_rowAnimationSteps[j]) >= origin) {
                        break;
                    }
                }

                origin = target + vs_battle_rowAnimationSteps[j - 1];
            }

            menuItem->y = origin;

            if (origin == target) {
                menuItem->state = menuItemStateIdle;
            }

            break;

        case menuItemStateSlideXY:
            origin = menuItem->x;
            target = menuItem->targetPosition;

            if (origin != target) {

                for (j = 1; j < 16; ++j) {
                    if ((target + vs_battle_rowAnimationSteps[j]) >= origin) {
                        break;
                    }
                }

                menuItem->x = vs_battle_rowAnimationSteps[j - 1] + target;

                if (menuItem->w < (320 - menuItem->x)) {
                    menuItem->w = (64 - menuItem->x);
                }

            } else {

                origin = menuItem->y;
                target = menuItem->targetY;

                if (origin != target) {
                    for (j = 1; j < 16; ++j) {
                        if ((target + vs_battle_rowAnimationSteps[j]) >= origin) {
                            break;
                        }
                    }
                    menuItem->y = vs_battle_rowAnimationSteps[j - 1] + target;
                }

                if (menuItem->y == target) {
                    menuItem->state = menuItemStateIdle;
                }
            }
            break;

        case menuItemStateSlideLeftEdge:
            origin = menuItem->x;
            target = menuItem->targetPosition;

            if (target < origin) {

                origin -= 32;

                if (origin < target) {
                    origin = target;
                }

                if (-menuItem->w >= origin) {
                    menuItem->state = menuItemStateInactive;
                }

            } else {
                if (origin < target) {

                    for (j = 1; j < 16; ++j) {
                        if (origin >= (target - vs_battle_rowAnimationSteps[j])) {
                            break;
                        }
                    }

                    origin = target - vs_battle_rowAnimationSteps[j - 1];
                }
            }

            menuItem->x = origin;

            if (origin == target) {
                if (origin < 0) {
                    menuItem->state = menuItemStateInactive;
                } else {
                    menuItem->state = menuItemStateIdle;
                }
            }
            break;
        }

        if (vs_mainMenu_hideMenu) {
            continue;
        }

        j = menuItem->max;
        before = vs_scratch.frontOt + 2;

        if (j != 0) {
            int xy;

            if (menuItem->w == 126) {
                var_v1 = menuItem->x + 116;
                origin = var_v1 | ((menuItem->y + 1) << 0x10);
            } else {
                var_v1 = (((menuItem->x * 19) >> 4) + 96) & 0xFFFF;
                origin = var_v1 | ((menuItem->y + 1) << 0x10);
            }

            vs_mainMenu_renderIntColorDefault(j, origin, before);

            xy = origin - 30;

            vs_battle_renderTextRaw("/", xy, before);
            vs_mainMenu_renderIntColorDefault(menuItem->count, xy, before);

            if ((menuItem->y == 18) && (menuItem->x < 96)) {
                vs_mainMenu_renderIntColorDefault(
                    menuItem->itemPage, origin + 32, before);
                vs_battle_renderTextRaw("-", origin, before);
            }

        } else {

            j = menuItem->count;

            if (j != 0) {
                vs_battle_renderValue(0,
                    ((menuItem->x + menuItem->w) - 16) | ((menuItem->y + 3) << 0x10), j,
                    before);
            }
        }

        if (menuItem->x < 320) {

            if (menuItem->isScrollable != 0) {
                renderScrollableRow(menuItem);
            } else {
                vs_battle_renderMenuItem(menuItem);
            }

            j = menuItem->outsetIcon;

            if (j != 0) {
                renderOutsetIcon(j - 1, (menuItem->x - 24) | ((menuItem->y - 3) << 0x10));
            }
        }

        j = menuItem->buttonId;

        if (j != 0) {
            vs_mainmenu_renderButton(j - 1, menuItem->x + 5, menuItem->y - 2, NULL);
        }

        j = menuItem->rowIcon;

        if (j != 0) {
            vs_mainMenu_renderMenuRowIcon(
                (menuItem->isScrollable << 0x10) | (menuItem->highlighted << 8) | j,
                menuItem->x, menuItem->y - 2);
        }

        j = menuItem->material;

        if (j != 0) {
            renderItemMaterial(j - 1, (menuItem->x + 13) | ((menuItem->y - 3) << 0x10));
        }
    }
}

void vs_mainMenu_renderScreen(void)
{
    int fadeStep = vs_mainMenu_backgroundFadeStep;

    if (itemsText != NULL) {
        vs_mainMenu_renderItemsList();
    }

    if (backgroundFadeState != 0) {

        fadeStep += 2;

        if (fadeStep >= 17) {
            fadeStep = 16;
        }
    } else {
        fadeStep -= 2;

        if (fadeStep < 0) {
            fadeStep = 0;
        }
    }

    vs_mainMenu_backgroundFadeStep = fadeStep;

    if (fadeStep != 0) {
        renderBackground(fadeStep);
    }

    if (vs_battle_shortcutInvoked == 0) {
        renderMenuCommand();
    }

    if (vs_battle_menuItems != 0) {
        renderMenuItems();
    }

    renderAbilityCost();
    vs_mainMenu_drawClassAffinityType(0);
    vs_mainMenu_renderEquipStats(0);
    vs_mainMenu_renderDpPpBars(0);
}

VS_HIDDEN(vs_mainMenu_renderIntWithThreshold);
VS_HIDDEN(vs_mainMenu_renderIntColorDefault);
VS_HIDDEN(vs_mainMenu_renderScreen);
VS_HIDDEN(rangeRiskData);
VS_HIDDEN(menuActionsPageOffset);
VS_HIDDEN(D_80102548);
VS_HIDDEN(textHeaders);
VS_HIDDEN(D_80102488);
VS_HIDDEN(D_80102490);
VS_HIDDEN(D_80102498);

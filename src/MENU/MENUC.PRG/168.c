#include "common.h"
#include "168.h"
#include "9258.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/modifiers.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/BATTLE/BATTLE.PRG/mpd.h"
#include "src/BATTLE/BATTLE.PRG/equipment.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "build/assets/MENU/MENU12.BIN.h"
#include "build/src/include/lbas.h"
#include "gpu.h"
#include "scratch.h"
#include "vs_string.h"
#include <libetc.h>
#include <memory.h>

/**
 * Animates and renders the small "OK" confirmation prompt.
 */
static void drawOk(int row, int brightness)
{
    vs_battle_renderTextRawColor("OK", vs_getXY(175, row * 16 + 32),
        ((rsin(brightness * 8) >> 5) + 64) * vs_getRGB888(1, 1, 1),
        vs_scratch.depthOt - 3);
}

/**
 * Configures the target menuItem as a title element.
 */
static void setMenuTitle(int id, int textTableOffset)
{
    vs_MenuItem* menuItem;

    int y = 18;

    if (id != 0) {
        y = 34;
    }

    menuItem = vs_battle_setMenuItem(id, menuStartX, y, menuTitleWidth, menuItemBgTeal,
        (char*)&vs_mainMenu_menu12Text[textTableOffset]);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = menuTitleX;
    menuItem->highlighted = 1;
}

static u_char currentWorkshop;
static u_char combiningItem;
static u_int slotSelectionHistory[5];

/**
 * Records the selection order for a slot, or clears the history when index is
 * outside the five tracked slots.
 * @param index Zero-based slot to record; values of five or more clear history.
 */
static void pushSelectionHistory(int index)
{
    u_int i;
    u_int max = 0;

    if (index < 5) {

        for (i = 0; i < 5; ++i) {
            if (max < slotSelectionHistory[i]) {
                max = slotSelectionHistory[i];
            }
        }

        slotSelectionHistory[index] = max + 1;

        return;
    }

    vs_battle_rMemzero(slotSelectionHistory, sizeof slotSelectionHistory);
}

/**
 * Removes a slot from selection history or pops the most recently recorded slot.
 * @param index Zero-based slot to clear; values of five or more request a pop.
 * @return Zero when clearing or when history is empty; otherwise the popped
 *         slot number (one-based).
 */
static int popSelectionHistory(int index)
{
    int i;
    int max = 0;

    if (index < 5) {
        slotSelectionHistory[index] = 0;
    } else {

        for (i = 0; i < 5; ++i) {
            if (slotSelectionHistory[max] < slotSelectionHistory[i]) {
                max = i;
            }
        }

        if (slotSelectionHistory[max] != 0) {
            slotSelectionHistory[max] = 0;
            return max + 1;
        }
    }

    return 0;
}

/**
 * Creates the menu header and refreshes equipment statistics.
 */
static void initMenuItem(int TextOffset, int icon)
{
    int a0;
    vs_MenuItem* menuItem = vs_battle_setMenuItem(menuItemsSecondary, -164, menuTopY, 164,
        menuItemBgTeal, (char*)&vs_mainMenu_menu12Text[TextOffset]);
    menuItem->state = menuItemStateSlideLeftEdge;
    menuItem->targetPosition = 16;
    menuItem->highlighted = 1;
    menuItem->rowIcon = icon;

    vs_mainMenu_resetStats();
    a0 = 7;
    if (icon == 24) {
        vs_mainMenu_setRangeRisk(0, 0, 0, 1);
        a0 = 3;
    }

    vs_mainMenu_drawClassAffinityType(a0);

    a0 = 3;
    if (icon == 28) {
        a0 = 1;
    }

    vs_mainMenu_renderDpPpBars(a0);
    vs_mainMenu_renderEquipStats(1);
}

/**
 * Copies one menu row into another and deactivates the source row.
 */
static void copyMenuItem(int source, int target)
{
    if (source != target) {
        vs_battle_copyAligned(&vs_battle_menuItems[target], &vs_battle_menuItems[source],
            sizeof vs_battle_menuItems[target]);
        vs_mainMenu_deactivateMenuItem(source);
    }
}

/**
 * Displays and processes the two-choice yes/no prompt.
 * @param arg0 Nonzero initializes the prompt; zero advances its state.
 * @return Zero while pending, one for Yes, two for No, or three for cancel.
 */
static int confirmationPrompt(int arg0)
{
    static char cursorState = 0;
    static char state;
    static char selectedOption;

    int i;
    vs_MenuItem* menuItem;

    int action = 0;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        selectedOption = 0;
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
    case 1:
        menuItem = vs_battle_setMenuItem(state + 29, menuStartX,
            menuTopY + (state + 8) * menuRowHeight, menuRowWidth, menuItemBgBlue,
            (char*)&vs_mainMenu_menu12Text
                [vs_mainMenu_menu12Text[state + VS_MENU12_BIN_INDEX_optionYes]]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = menuRowX;
        ++state;
        break;
    case 2:
        state += vs_mainmenu_ready();
        break;
    case 3:
        for (i = 0; i < 2; ++i) {
            vs_battle_getMenuItem(i + 29)->highlighted = i == selectedOption;
        }
        if (vs_main_buttonsPressed.all & PADRup) {
            action = 3;
        } else if (vs_main_buttonsPressed.all & PADRdown) {
            action = 2;
        } else if (vs_main_buttonsPressed.all & PADRright) {
            action = selectedOption + 1;
        } else {
            if (vs_main_buttonRepeat & (PADLup | PADLdown)) {
                vs_battle_playMenuChangeSfx();
                selectedOption = 1 - selectedOption;
            }
            cursorState = vs_battle_drawCursor(cursorState, selectedOption + 8);
        }
        break;
    }

    if (action != 0) {
        if (action == 2) {
            vs_battle_playMenuLeaveSfx();
        }
        for (i = 29; i < 31; ++i) {
            vs_mainMenu_menuItemFlyoutRight(i);
        }
    }

    return action;
}

/**
 * Displays the three-choice confirmation used by combine operations.
 * @param arg0 Nonzero initializes the prompt and marks that option as the
 *             combine-cancellation choice; zero advances its state.
 * @return Zero while pending, one for Yes, two for No, or three for cancel.
 */
static int confirmCombine(int arg0)
{
    static char cursorState = 0;
    static char state;
    static char selectedOption;
    static char cancelCombinePos;

    int i;
    u_short* text;
    vs_MenuItem* menuItem;

    int action = 0;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        cancelCombinePos = arg0;
        selectedOption = 0;
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
    case 1:
    case 2:
        text = &vs_mainMenu_menu12Text
                   [vs_mainMenu_menu12Text[state + VS_MENU12_BIN_INDEX_optionYes]];
        if (state == cancelCombinePos) {
            text = &vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_cancelCombine];
        }
        menuItem = vs_battle_setMenuItem(state + 29, menuStartX,
            menuTopY + (state + 7) * menuRowHeight, menuRowWidth, menuItemBgBlue,
            (char*)text);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = menuRowX;
        ++state;
        break;
    case 3:
        state += vs_mainmenu_ready();
        break;
    case 4:
        for (i = 0; i < 3; ++i) {
            vs_battle_getMenuItem(i + 29)->highlighted = i == selectedOption;
        }
        if (vs_main_buttonsPressed.all & PADRup) {
            action = 3;
        } else if (vs_main_buttonsPressed.all & PADRdown) {
            action = 2;
        } else if (vs_main_buttonsPressed.all & PADRright) {
            action = selectedOption + 1;
        } else {
            i = selectedOption;
            if (vs_main_buttonRepeat & PADLup) {
                i += 2;
            }
            if (vs_main_buttonRepeat & PADLdown) {
                ++i;
            }
            if (i >= 3) {
                i -= 3;
            }
            if (i != selectedOption) {
                vs_battle_playMenuChangeSfx();
                selectedOption = i;
            }
            cursorState = vs_battle_drawCursor(cursorState, selectedOption + 7);
        }
        break;
    }

    if (action != 0) {
        if (action == 2) {
            vs_battle_playMenuLeaveSfx();
        }
        for (i = 29; i < 32; ++i) {
            vs_mainMenu_menuItemFlyoutRight(i);
        }
    }
    return action;
}

/**
 * Disassembles a weapon into its constituent blade, grip, and gems.
 * @param weaponIndex Zero-based weapon inventory index.
 */
static void disassembleWeapon(int weaponIndex)
{
    int i;
    int index;
    vs_InventoryWeapon* weapon = &vs_main_inventory.weapons[weaponIndex];

    if (weapon->blade == 0) {
        return;
    }

    for (i = 0; i < vs_main_inventory.grips[weapon->grip - 1].gemSlots; ++i) {
        index = weapon->gems[i];
        if (index != 0) {
            vs_main_inventory.gems[index - 1].setItemIndex = 0;
            weapon->gems[i] = 0;
        }
    }

    vs_main_inventory.grips[weapon->grip - 1].assembledWeaponIndex = 0;
    vs_main_inventory.blades[weapon->blade - 1].assembledWeaponIndex = 0;

    index = weapon->index;
    vs_battle_rMemzero(weapon, sizeof *weapon);
    weapon->index = index;

    vs_mainMenu_rebuildInventory(0);
}

/**
 * Assembles a weapon and updates component ownership in the inventory.
 * @param bladeIndex Zero-based blade inventory index.
 * @param gripIndex Zero-based grip inventory index.
 * @param gemInfo Packed gem inventory indices, one byte per grip slot; zero is
 *                an empty slot.
 */
static void assembleWeapon(int bladeIndex, int gripIndex, int gemInfo)
{
    int i;
    int weaponIndex;

    vs_InventoryWeapon* weapon = &vs_main_inventory.weapons[combiningItem];
    vs_InventoryBlade* blade = &vs_main_inventory.blades[bladeIndex];
    vs_InventoryGrip* grip = &vs_main_inventory.grips[gripIndex];
    int gemSlots = grip->gemSlots;

    disassembleWeapon(combiningItem);

    weapon->blade = bladeIndex + 1;
    weapon->grip = gripIndex + 1;

    for (i = 0; i < gemSlots; ++i) {
        weapon->gems[i] = gemInfo;
        gemInfo >>= 8;
    }

    weaponIndex = combiningItem + 1;
    blade->assembledWeaponIndex = weaponIndex;
    grip->assembledWeaponIndex = weaponIndex;

    for (i = 0; i < gemSlots; ++i) {
        gemInfo = weapon->gems[i];
        if (gemInfo != 0) {
            vs_main_inventory.gems[gemInfo - 1].setItemIndex = weaponIndex;
        }
    }

    memset(weapon->name, vs_char_terminator, sizeof weapon->name);
    vs_mainMenu_rebuildInventory(0);
}

/**
 * Detaches all installed gems from a shield.
 * @param index Zero-based shield inventory index.
 */
static void disassembleShield(int index)
{
    int i;
    vs_InventoryShield* shield = &vs_main_inventory.shields[index];
    int slots = shield->base.gemSlots;

    for (i = 0; i < slots; ++i) {
        int gemIndex = shield->gems[i];
        if (gemIndex != 0) {
            vs_main_inventory.gems[gemIndex - 1].setItemIndex = 0;
            shield->gems[i] = 0;
        }
    }
}

/**
 * Checks whether a blade category is supported by a grip category.
 * @return Nonzero when compatible; null components are treated as compatible.
 */
static int isValidGrip(vs_InventoryBlade* blade, vs_InventoryGrip* grip)
{
    static u_short validGripFlags[] = { 0, 0xE, 0xF0, 0x100, 0x200 };

    if ((blade == NULL) || (grip == NULL)) {
        return 1;
    }
    return (1 << blade->category) & validGripFlags[grip->category];
}

/**
 * Leaves item slot selection and restores the surrounding menu display.
 * @param arg0 Nonzero restores the equipment/stat panels.
 * @return -2 when the right-side up button requests return to battle; otherwise
 *         -1.
 */
static int leaveItemSlotSelection(int arg0)
{

    vs_battle_playMenuLeaveSfx();
    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
    vs_mainMenu_menuItemFlyoutLeft(0);

    if (arg0 != 0) {
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderEquipStats(2);
        vs_mainMenu_renderDpPpBars(4);
    }

    vs_mainMenu_setMenuCommand(menuActionMenu);

    return vs_main_buttonsPressed.all & PADRup ? menuSelectionQuit : menuSelectionCancel;
}

static u_short* itemsList;
static int itemsListSelection;
static char itemsListState;
static char listItemCount;
static char itemsListWindow;
static char rowInfoUnused;

/**
 * Builds the shared scrollable item list from paired title/description strings.
 * @param count Number of rows.
 * @param text Title and description pointers, two entries per row.
 * @param rowTypes Packed row flags and display metadata, one value per row.
 */
static void populateItemsList(int count, char const* text[], int* rowTypes)
{
    int j;
    int i;
    u_short* temp_v1;
    vs_MenuItem* menuItem;

    listItemCount = count;
    itemsListWindow = 0;
    itemsListSelection = 0;
    itemsListState = 1;
    /* Actually something along the lines of an array of
        struct ItemInfo{
            u_short title[14];
            int     rowType;
            u_short description[48];
        };
    but this doesn't match */
    itemsList = vs_main_allocHeapR(count << 7);

    for (i = 0; i < count; ++i) {

        *((int*)(&(&itemsList[i * 0x40])[14])) = rowTypes[i];

        temp_v1 = (u_short*)text[i * 2];

        if (temp_v1 != NULL) {
            for (j = 0; j < 13; ++j) {
                itemsList[(i * 0x40) + j] = temp_v1[j];
            }
            itemsList[(i * 0x40) + 13] = 0xE7E7;
        } else {
            itemsList[i * 0x40] = 0xE7E7;
        }

        temp_v1 = (u_short*)text[i * 2 + 1];

        if (temp_v1 != NULL) {
            itemsList[(i * 0x40) + 16] = 0xF8;
            for (j = 0; j < 46; ++j) {
                itemsList[(i * 0x40) + j + 17] = temp_v1[j];
            }
            itemsList[(i * 0x40) + 63] = 0xE7E7;
        } else {
            itemsList[(i * 0x40) + 16] = 0xE7E7;
        }
    }

    j = rowTypes[0];
    menuItem = vs_battle_setMenuItem(
        menuItemsLevel2, 155, menuTopY, 165, menuItemBgBlue, (char*)itemsList);
    menuItem->unselectable = j & 1;
    menuItem->rowIcon = j >> 26;
    menuItem->material = (j >> 16) & 7;
    menuItem->highlighted = 1;
    rowInfoUnused = (j >> 19) & 0x7F;
}

/**
 * Returns the active list row once the shared list has been closed.
 * @return -1 while the shared list is open; otherwise the stored row/result.
 */
static int getSelectedRow(void) { return itemsList == NULL ? itemsListSelection : -1; }

/**
 * Advances list animations and handles scrolling, selection, and cancel.
 * @param arg0 Nonzero enables the selection sound; bit 1 suppresses the
 *             back-navigation sound.
 */
static void navigateItemsList(int arg0)
{
    static char cursorAnimState = 0;

    int itemInfo;
    int previousSelection;
    int v0;
    int v1;
    int i;
    int previousWindow;
    vs_MenuItem* menuItem;

    if (itemsListState < 6) {
        if (itemsListState == listItemCount) {
            itemsListState = 16;
        } else {
            menuItem = vs_battle_setMenuItem(itemsListState + menuItemsLevel2, menuStartX,
                menuTopY + itemsListState * menuRowHeight, 151, menuItemBgBlue,
                (char*)&itemsList[itemsListState * 64]);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = 169;
            itemInfo = *(int*)&itemsList[itemsListState * 64 + 14];
            menuItem->unselectable = itemInfo & 1;
            menuItem->rowIcon = (itemInfo >> 0x1A);
            v0 = (itemInfo >> 9) & 0x7F;
            if (v0 != 0) {
                menuItem->outsetIcon = v0 - 100;
            }
            menuItem->material = (itemInfo >> 0x10) & 7;
            ++itemsListState;
            if (itemsListState == 6) {
                if (listItemCount >= 7) {
                    menuItem->isScrollable = 2;
                }
                itemsListState = 16;
            }
        }
    } else {
        previousWindow = itemsListWindow;
        previousSelection = itemsListSelection + previousWindow;

        menuItem = vs_battle_getMenuItem(itemsListSelection + menuItemsLevel2);
        vs_mainmenu_setInformationMessage((char*)&itemsList[previousSelection * 64 + 16]);

        switch (itemsListState) {
        case 16:
            if (vs_mainmenu_ready() != 0) {
                itemsListState = 17;
                return;
            }
            return;

        case 17:
            if (vs_main_buttonsPressed.all & PADRup) {
                if (!(arg0 & 2)) {
                    vs_battle_playMenuLeaveSfx();
                }

                vs_main_freeHeapR(itemsList);

                itemsList = NULL;
                itemsListSelection = -3;
                return;
            }

            if (vs_main_buttonsPressed.all & PADRright) {
                if (menuItem->unselectable != 0) {
                    vs_battle_playInvalidSfx();
                } else {
                    vs_main_freeHeapR(itemsList);

                    itemsList = NULL;
                    itemsListSelection = previousSelection;

                    if (arg0 != 0) {
                        if (previousSelection == 0) {
                            vs_main_playSfxDefault(0x7E, 0x22);
                        } else {
                            vs_main_playSfxDefault(0x7E, 0x21);
                        }
                    }
                    break;
                }
            }

            menuItem->highlighted = 0;

            if (vs_main_buttonsPressed.all & PADRdown) {

                vs_battle_playMenuLeaveSfx();
                vs_main_freeHeapR(itemsList);

                itemsList = NULL;
                itemsListSelection = -2;
                return;
            }

            if (vs_main_buttonRepeat & PADLup) {
                if (listItemCount < 7 || itemsListWindow == 0) {
                    if (itemsListSelection != 0) {
                        --itemsListSelection;
                    }
                } else {
                    if (itemsListSelection == 2) {
                        --itemsListWindow;
                    } else {
                        --itemsListSelection;
                    }
                }
            }

            if (vs_main_buttonRepeat & PADLdown) {
                if (listItemCount < 7) {
                    if (itemsListSelection < (listItemCount - 1)) {
                        ++itemsListSelection;
                    }
                } else {
                    if (itemsListWindow == (listItemCount - 6)) {
                        if (itemsListSelection < 5) {
                            ++itemsListSelection;
                        }
                    } else if (itemsListSelection == 4) {
                        ++itemsListWindow;
                    } else {
                        ++itemsListSelection;
                    }
                }
            }

            if (previousSelection != (itemsListSelection + itemsListWindow)) {

                vs_battle_playMenuChangeSfx();

                if (itemsListWindow != previousWindow) {

                    char unksp18[listItemCount];

                    for (i = 0; i < listItemCount; ++i) {
                        unksp18[i] = 0;
                    }

                    itemInfo = listItemCount;

                    if (itemInfo >= 7u) {
                        itemInfo = 6;
                    }

                    for (i = 1; i < itemInfo; ++i) {
                        menuItem = vs_battle_getMenuItem(i + menuItemsLevel2);
                        unksp18[i + previousWindow] = menuItem->gradientState;
                    }

                    for (i = 1;;) {
                        int v0;
                        menuItem = vs_battle_setMenuItem(i + menuItemsLevel2, 169,
                            menuTopY + i * menuRowHeight, 151, menuItemBgBlue,
                            (char*)&itemsList[(i + itemsListWindow) * 64]);
                        menuItem->gradientState = *(unksp18 + (i + itemsListWindow));
                        v0 = itemsListWindow;
                        v0 = i + itemsListWindow;
                        itemInfo = *(int*)&itemsList[v0 * 64 + 14];
                        menuItem->unselectable = itemInfo & 1;
                        menuItem->rowIcon = (itemInfo >> 0x1A);
                        v1 = (itemInfo >> 9) & 0x7F;

                        if (v1 != 0) {
                            menuItem->outsetIcon = v1 - 100;
                        }

                        menuItem->material = (itemInfo >> 0x10) & 7;
                        ++i;

                        if (i == listItemCount) {
                            break;
                        }

                        if (i == 6) {
                            if ((itemsListWindow + 6) < listItemCount) {
                                menuItem->isScrollable = 2;
                            }
                            break;
                        }
                    }

                    if (itemsListWindow != 0) {
                        vs_battle_getMenuItem(menuItemsLevel2 + 1)->isScrollable = 1;
                    }
                }

                itemInfo =
                    *(int*)&itemsList[(itemsListSelection + itemsListWindow) * 64 + 14];
                rowInfoUnused = (itemInfo >> 0x13) & 0x7F;
            }

            vs_battle_getMenuItem(itemsListSelection + menuItemsLevel2)->highlighted = 1;

            i = (((itemsListSelection * 16) + 10) << 0x10) | 155;

            if (itemsListSelection == 0) {
                i -= 14;
            }

            cursorAnimState = vs_mainMenu_renderCursor(cursorAnimState, i);
            break;
        }
    }
}

/**
 * Resets the stat display and shows stats for the specified blade, grip, or assembled
 * weapon (when both parameters are provided).
 */
static void setUiStats(int blade, int grip)
{
    int var_v1;

    vs_mainMenu_resetStats();
    vs_mainMenu_setRangeRisk(0, 0, 0, 1);
    vs_mainMenu_equipmentSubtype = 0;

    var_v1 = blade != 0;
    if (grip != 0) {
        var_v1 += 2;
    }

    switch (var_v1) {
    case 1:
        vs_mainMenu_setStatsFromBlade(blade);
        break;
    case 2:
        vs_mainMenu_setStatsFromGrip(grip);
        break;
    case 3:
        vs_mainMenu_setStatsFromWeapon(combiningItem + 1);
        break;
    }

    vs_mainMenu_updateStatPage(7);
    vs_mainMenu_renderDpPpBars(11);
}

/**
 * Draws the blade-assembly header from a packed component selection.
 * @param arg0 Low four bits specify the header; bits 4-9 and 10-15 carry the
 *             blade and grip indices used to update the preview.
 */
static void assembleBladeMenuHeader(int bladeGrip)
{
    vs_MenuItem* menuItem;

    int blade = (bladeGrip >> 4) & 0x3F;
    int grip = (bladeGrip >> 10) & 0x3F;
    bladeGrip &= 0xF;
    menuItem =
        vs_battle_setMenuItem(menuItemsSecondary, 16, menuTopY, 164, menuItemBgTeal,
            (char*)(&vs_mainMenu_menu12Text
                    [vs_mainMenu_menu12Text[bladeGrip + VS_MENU12_BIN_INDEX_assemble]]));
    menuItem->rowIcon = 24;
    menuItem->highlighted = 1;
    if (bladeGrip == 0) {
        setUiStats(blade, grip);
    }
}

/**
 * Starts the slide-in animation for a menu header row.
 */
static void initMenuHeader(int arg0)
{
    vs_MenuItem* menuItem = vs_battle_getMenuItem(arg0);
    menuItem->state = menuItemStateSlideXY;
    menuItem->targetPosition = 155;
    menuItem->targetY = menuTopY;
}

static char availableItems[64];

/**
 * Lists candidate blades while assembling a weapon.
 * @param params Nonzero initializes the selector: bit 7 is the init marker,
 *               low seven bits hold the blade index, and the upper byte holds
 *               the selected grip index. Zero polls the selector.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based blade index (zero may represent the empty placeholder).
 */
static int assembleBladeMenu(int params)
{
    static int selectedRow;
    static char state;
    static char bladeToAssemble;
    static char gripToAssemble;

    int bladeCount;
    int i;
    void* textBuf;
    char const** menuText;
    int itemId;
    vs_InventoryBlade* blade = NULL;
    vs_InventoryGrip* grip = NULL;

    if (params != 0) {
        bladeToAssemble = params & 0x7F;
        gripToAssemble = (params >> 8);
        initMenuHeader(menuItemsLevel1 + 1);
        state = 0;
        return 0;
    }

    if (bladeToAssemble != 0) {
        blade = &vs_main_inventory.blades[bladeToAssemble - 1];
    }
    if (gripToAssemble != 0) {
        grip = &vs_main_inventory.grips[gripToAssemble - 1];
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            textBuf = vs_main_allocHeapR(0x72C);
            menuText = textBuf + 0x6A4;
            if (blade == NULL) {
                menuText[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_blades];
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_bladesDesc];
                *vs_battle_rowTypeBuf = 1;
            } else {
                vs_mainMenu_setBladeRow(blade, menuText, vs_battle_rowTypeBuf, textBuf);
            }

            bladeCount = 1;
            availableItems[0] = bladeToAssemble;

            for (i = 0; i < 16; ++i) {
                itemId = vs_main_inventoryIndices.blades[i];

                if ((itemId != 0) && (itemId != bladeToAssemble)) {

                    blade = &vs_main_inventory.blades[itemId - 1];

                    if (blade->assembledWeaponIndex == 0) {

                        vs_mainMenu_setBladeRow(blade, menuText + bladeCount * 2,
                            &vs_battle_rowTypeBuf[bladeCount], textBuf + bladeCount * 96);

                        if (isValidGrip(blade, grip) == 0) {
                            menuText[bladeCount * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                                [VS_MENU12_BIN_OFFSET_invalidBlade];
                            vs_battle_rowTypeBuf[bladeCount] |= 1;
                        }

                        availableItems[bladeCount] = itemId;
                        ++bladeCount;
                    }
                }
            }

            populateItemsList(bladeCount, menuText, vs_battle_rowTypeBuf);
            vs_main_freeHeapR(textBuf);
            state = 1;
        }
        break;
    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];
        if (itemId != 0) {
            vs_mainMenu_setStatsFromBlade(itemId);
        } else {
            vs_mainMenu_updateStatPage(3);
            vs_mainMenu_resetStats();
            vs_mainMenu_setRangeRisk(0, 0, 0, 1);
        }

        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);

        selectedRow = getSelectedRow() + 1;

        if (selectedRow != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (selectedRow == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (selectedRow > 0) {
                selectedRow = availableItems[selectedRow - 1];
            }
            state = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return selectedRow;
        }
        break;
    }
    return 0;
}

/**
 * Lists candidate grips while assembling a weapon.
 * @param params Nonzero initializes the selector: bit 7 is the init marker,
 *               low seven bits hold the grip index, and the upper byte holds
 *               the selected blade index. Zero polls the selector.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based grip index (zero may represent the empty placeholder).
 */
static int assembleGripMenu(int params)
{
    static int D_8010BC04;
    static char state;
    static char bladeToAssemble;
    static char gripToAssemble;

    int gripCount;
    int i;
    void* textBuf;
    char const** menuText;
    int itemId;

    vs_InventoryGrip* grip = NULL;
    vs_InventoryBlade* blade = NULL;

    if (params != 0) {
        gripToAssemble = params & 0x7F;
        bladeToAssemble = params >> 8;
        initMenuHeader(menuItemsLevel1 + 2);
        state = 0;
        return 0;
    }
    if (bladeToAssemble != 0) {
        blade = &vs_main_inventory.blades[bladeToAssemble - 1];
    }
    if (gripToAssemble != 0) {
        grip = &vs_main_inventory.grips[gripToAssemble - 1];
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            textBuf = vs_main_allocHeapR(0x72CU);
            menuText = textBuf + 0x6A4;
            if (grip == NULL) {
                menuText[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_grips];
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_gripsDesc];
                *vs_battle_rowTypeBuf = 1;
            } else {
                vs_mainMenu_setGripRow(grip, menuText, vs_battle_rowTypeBuf, textBuf);
            }

            gripCount = 1;
            availableItems[0] = gripToAssemble;

            for (i = 0; i < 16; ++i) {

                itemId = vs_main_inventoryIndices.grips[i];

                if ((itemId != 0) && (itemId != gripToAssemble)) {

                    grip = &vs_main_inventory.grips[itemId - 1];

                    if (grip->assembledWeaponIndex == 0) {

                        vs_mainMenu_setGripRow(grip, menuText + gripCount * 2,
                            &vs_battle_rowTypeBuf[gripCount], textBuf + gripCount * 0x60);

                        if (isValidGrip(blade, grip) == 0) {
                            menuText[gripCount * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                                [VS_MENU12_BIN_OFFSET_invalidGrip];
                            vs_battle_rowTypeBuf[gripCount] |= 1;
                        }

                        availableItems[gripCount] = itemId;
                        ++gripCount;
                    }
                }
            }

            populateItemsList(gripCount, menuText, vs_battle_rowTypeBuf);
            vs_main_freeHeapR(textBuf);
            state = 1;
        }
        break;
    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];
        vs_mainMenu_renderDpPpBars(8);

        if (itemId != 0) {
            vs_mainMenu_setStatsFromGrip((int)itemId);
        } else {
            vs_mainMenu_updateStatPage(4);
            vs_mainMenu_resetStats();
        }

        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);

        D_8010BC04 = getSelectedRow() + 1;

        if (D_8010BC04 != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (D_8010BC04 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (D_8010BC04 > 0) {
                D_8010BC04 = availableItems[D_8010BC04 - 1];
            }
            state = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return D_8010BC04;
        }
        break;
    }
    return 0;
}

/**
 * Lists candidate gems for the requested weapon gem slot.
 * @param params Nonzero initializes the selector using packed slot, current
 *               gem-list, and gem-index data; zero polls it.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based gem index (zero clears the slot).
 */
static int attachGem(int params)
{
    static int D_8010BC0C;
    static char state;
    static char gemToAttach;

    int i;
    int itemId;
    int gemCount;
    void* textBuf;
    char const** menuText;

    vs_InventoryGem* gem = NULL;

    if (params != 0) {
        i = params & 0x7;
        gemCount = params & 0xF8;
        gemToAttach = params >> gemCount;
        initMenuHeader(i + menuItemsLevel1);
        state = 0;
        return 0;
    }

    if (gemToAttach != 0) {
        gem = &vs_main_inventory.gems[gemToAttach - 1];
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            textBuf = vs_main_allocHeapR(0x14AC);
            menuText = textBuf + 0x1324;

            if (gem == NULL) {
                menuText[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_gems];
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_gemsDesc];
                *vs_battle_rowTypeBuf = 1;
            } else {
                vs_mainMenu_setGemRow(gem, menuText, vs_battle_rowTypeBuf, textBuf);
            }

            gemCount = 1;
            availableItems[0] = gemToAttach;

            for (i = 0; i < 48; ++i) {

                itemId = vs_main_inventoryIndices.gems[i];

                if ((itemId != 0) && (itemId != gemToAttach)) {

                    gem = &vs_main_inventory.gems[itemId - 1];

                    if (gem->setItemIndex == 0) {
                        vs_mainMenu_setGemRow(gem, menuText + gemCount * 2,
                            &vs_battle_rowTypeBuf[gemCount], textBuf + gemCount * 96);
                        availableItems[gemCount] = itemId;
                        ++gemCount;
                    }
                }
            }
            populateItemsList(gemCount, menuText, vs_battle_rowTypeBuf);
            vs_main_freeHeapR(textBuf);
            state = 1;
        }
        break;
    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];
        vs_mainMenu_renderDpPpBars(8);
        if (itemId != 0) {
            vs_mainMenu_setStatsFromGem(itemId);
        } else {
            vs_mainMenu_updateStatPage(3);
            vs_mainMenu_resetStats();
        }

        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);

        D_8010BC0C = getSelectedRow() + 1;

        if (D_8010BC0C != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (D_8010BC0C == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (D_8010BC0C > 0) {
                D_8010BC0C = availableItems[D_8010BC0C - 1];
            }
            state = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return D_8010BC0C;
        }
        break;
    }
    return 0;
}

/**
 * Disassembles the in-progress weapon and exits assembly selection.
 */
static int leaveAssembleMenu(void)
{
    disassembleWeapon(combiningItem);
    return leaveItemSlotSelection(1);
}

static char workshopMaterials[] = { 0, 0xE, 0x18, 0x38, 0xC0, 0x3E, 0xFE };

/**
 * Runs the weapon assembly screen.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, -2 when returning to battle, or a nonzero
 *         completion result.
 */
static int assembleMenu(int arg0)
{
    static int cursorPositions[] = { vs_getXY(141, 10), vs_getXY(148, 26),
        vs_getXY(148, 42), vs_getXY(155, 58), vs_getXY(155, 74), vs_getXY(155, 90),
        vs_getXY(155, 106) };

    static char D_8010BB54 = 0;
    static char D_8010BB55 = 0;

    static char state;
    static char selectedOption;
    static char bladeToAssemble;
    static char gripToAssemble;
    static char gemInfo[4];

    char const* menuText[2];
    int sp20;
    int itemInfo;
    int itemSlot;
    int submenuResult;
    int temp_v1;
    int i;
    int gemSlots;
    vs_InventoryBlade* blade;
    vs_InventoryGrip* grip;
    vs_MenuItem* menuItem;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        pushSelectionHistory(5);
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        combiningItem = vs_mainMenu_getFirstEmptyItemSlot(0, NULL);
        bladeToAssemble = 0;
        gripToAssemble = 0;
        *(int*)gemInfo = 0;
        selectedOption = 0;
        state = 0;
        return 0;
    }

    gemSlots = 0;
    itemInfo = bladeToAssemble > 0;

    if (itemInfo != 0) {
        blade = &vs_main_inventory.blades[bladeToAssemble - 1];
    }

    itemSlot = gripToAssemble != 0;

    if (itemSlot != 0) {
        grip = &vs_main_inventory.grips[gripToAssemble - 1];
    }

    itemInfo &= itemSlot;

    if (itemInfo != 0) {
        gemSlots = grip->gemSlots;
    }

    D_8010BB55 += 16;

    if (state != 2) {
        D_8010BB55 = 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            initMenuItem(VS_MENU12_BIN_OFFSET_assemble, 0x18);
            vs_mainMenu_equipmentSubtype = 0;
            state = 1;
        }
        break;
    case 1:
        menuItem = vs_battle_setMenuItem(menuItemsLevel1, menuStartX, menuTopY, 0xA5,
            menuItemBgBlue, (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_weapon]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->highlighted = 1;
        menuItem->targetPosition = 155;
        menuItem = vs_battle_setMenuItem(11, 327, 34, 158, menuItemBgBlue,
            bladeToAssemble == 0
                ? (char const*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_blades]
                : vs_mainMenu_itemNames[blade->id]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = 162;
        if (bladeToAssemble != 0) {
            menuItem->rowIcon = blade->category;
            menuItem->material = blade->material;
        } else {
            menuItem->fontColor = 1;
        }
        menuItem = vs_battle_setMenuItem(0xC, 0x147, 0x32, 0x9E, menuItemBgBlue,
            gripToAssemble == 0
                ? (char const*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_grips]
                : vs_mainMenu_itemNames[vs_main_inventory.grips[gripToAssemble - 1].id]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->fontColor = gripToAssemble == 0;
        menuItem->targetPosition = 0xA2;
        if (gripToAssemble != 0) {
            menuItem->rowIcon = grip->category + 0xA;
        } else {
            menuItem->fontColor = 1;
        }

        for (i = 0; i < gemSlots; ++i) {
            int v = gemInfo[i];
            menuItem = vs_battle_setMenuItem(i + 0xD, 0x14E,
                menuTopY + (i + 3) * menuRowHeight, 0x97, menuItemBgBlue,
                v == 0 ? (char const*)(vs_mainMenu_menu12Text + 0x421)
                       : vs_mainMenu_itemNames[vs_main_inventory.gems[v - 1].id]);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = 0xA9;
            if (v != 0) {
                menuItem->rowIcon = 0x16;
            } else {
                menuItem->fontColor = 1;
            }
        }
        state = 2;
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            if (!(vs_main_buttonsPressed.all & PADRup)) {

                if (itemInfo != 0) {
                    assembleWeapon(
                        bladeToAssemble - 1, gripToAssemble - 1, *(int*)gemInfo);
                    drawOk(gemSlots + 2, D_8010BB55);
                }

                if (vs_main_buttonsPressed.all & PADRdown) {

                    itemSlot = popSelectionHistory(5);
                    disassembleWeapon(combiningItem);

                    switch (itemSlot) {
                    case 0:
                        return leaveAssembleMenu();
                    case 1:
                        bladeToAssemble = 0;
                        *(int*)gemInfo = 0;
                        for (itemInfo = 13; itemInfo < 16; ++itemInfo) {
                            vs_mainMenu_menuItemFlyoutRight(itemInfo);
                        }
                        itemInfo = VS_MENU12_BIN_OFFSET_blades;
                        break;
                    case 2:
                        gripToAssemble = 0;
                        *(int*)gemInfo = 0;
                        for (itemInfo = 13; itemInfo < 16; ++itemInfo) {
                            vs_mainMenu_menuItemFlyoutRight(itemInfo);
                        }
                        itemInfo = VS_MENU12_BIN_OFFSET_grips;
                        break;
                    default:
                        gemInfo[itemSlot - 3] = 0;
                        assembleWeapon(
                            bladeToAssemble - 1, gripToAssemble - 1, *(int*)gemInfo);
                        itemInfo = VS_MENU12_BIN_OFFSET_gems;
                        break;
                    }

                    vs_battle_playMenuLeaveSfx();
                    selectedOption = itemSlot - 1;
                    menuItem = vs_battle_setMenuItem(itemSlot + menuItemsLevel1,
                        itemSlot < 3 ? 162 : 169, menuTopY + itemSlot * menuRowHeight,
                        151, menuItemBgBlue, (char*)&vs_mainMenu_menu12Text[itemInfo]);
                    menuItem->highlighted = 1;
                    menuItem->fontColor = 1;
                    setUiStats(bladeToAssemble, gripToAssemble);
                    break;
                }

                if ((vs_main_buttonsPressed.all & PADstart) && (itemInfo != 0)) {
                    vs_battle_playMenuSelectSfx();
                    vs_battle_getMenuItem(selectedOption + menuItemsLevel1 + 1)
                        ->highlighted = 0;
                    selectedOption = gemSlots + 2;
                    state = 6;
                    break;
                }

                i = selectedOption;

                if (vs_main_buttonsPressed.all & PADRright) {
                    vs_battle_playMenuSelectSfx();
                    if (i == (gemSlots + 2)) {
                        state = 6;
                    } else {
                        int a0;
                        int a0_2;
                        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                        switch (i) {
                        case 0:
                            assembleBladeMenuHeader(1);
                            a0 = gripToAssemble << 8;
                            a0 += 128;
                            assembleBladeMenu(bladeToAssemble + a0);
                            state = 3;
                            break;
                        case 1:
                            assembleBladeMenuHeader(2);
                            a0_2 = bladeToAssemble << 8;
                            a0_2 += 128;
                            assembleGripMenu(gripToAssemble + a0_2);
                            state = 4;
                            break;
                        default:
                            assembleBladeMenuHeader(3);
                            attachGem((i + 1) | ((i - 1) * 8) | (*(int*)gemInfo << 8));
                            state = 5;
                            break;
                        }
                        break;
                    }
                }
                if (vs_main_buttonRepeat & PADLup) {
                    if (i == 0) {
                        i = gemSlots + itemInfo + 1;
                    } else {
                        --i;
                    }
                }
                if (vs_main_buttonRepeat & PADLdown) {
                    if (i == (gemSlots + itemInfo + 1)) {
                        i = 0;
                    } else {
                        ++i;
                    }
                }
                if (i != selectedOption) {
                    vs_battle_playMenuChangeSfx();
                    selectedOption = i;
                }

                for (i = 0; i < 5; ++i) {
                    vs_battle_getMenuItem(i + menuItemsLevel1 + 1)->highlighted =
                        i == selectedOption;
                }

                vs_battle_rowTypeBuf[0] = bladeToAssemble == 0;
                vs_battle_rowTypeBuf[1] = gripToAssemble == 0;

                for (i = 0; i < gemSlots; ++i) {
                    vs_battle_rowTypeBuf[i + 2] = gemInfo[i] == 0;
                }

                vs_battle_rowTypeBuf[i + 2] = 1;

                vs_mainMenu_printInformation(selectedOption, 16);

                if (selectedOption >= 2) {
                    i = VS_MENU12_BIN_INDEX_selectGem;
                    if (selectedOption == (gemSlots + 2)) {
                        i = VS_MENU12_BIN_INDEX_pressOk;
                    }
                } else {
                    i = selectedOption + VS_MENU12_BIN_INDEX_selectBladeToAssemble;
                }

                menuText[1] = (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text[i]];

                switch (selectedOption) {
                case 0:
                    if (bladeToAssemble != 0) {
                        vs_mainMenu_setBladeRow(
                            &vs_main_inventory.blades[bladeToAssemble - 1], menuText,
                            &sp20, vs_battle_stringBuf);
                    }
                    break;
                case 1:
                    if (gripToAssemble != 0) {
                        vs_mainMenu_setGripRow(
                            &vs_main_inventory.grips[gripToAssemble - 1], menuText, &sp20,
                            vs_battle_stringBuf);
                    }
                    break;
                case 2:
                case 3:
                case 4:
                    itemSlot = gemInfo[selectedOption - 2];
                    if (itemSlot != 0) {
                        vs_mainMenu_setGemRow(&vs_main_inventory.gems[itemSlot - 1],
                            menuText, &sp20, vs_battle_stringBuf);
                    }
                    break;
                }

                vs_mainmenu_setInformationMessage(menuText[1]);

                i = cursorPositions[selectedOption + 1];

                if (selectedOption == (gemSlots + 2)) {
                    i += 0xFFFC0000;
                }

                D_8010BB54 = vs_mainMenu_renderCursor(D_8010BB54, i);

            } else {
                return leaveAssembleMenu();
            }
        } else {
            D_8010BB55 = 0;
        }
        break;
    case 3:
        submenuResult = assembleBladeMenu(0);
        if (submenuResult == 0) {
            break;
        }
        if (submenuResult != menuSelectionQuit) {
            if (submenuResult > 0) {

                *(int*)gemInfo = 0;

                for (itemInfo = 13; itemInfo < 16; ++itemInfo) {
                    vs_mainMenu_menuItemFlyoutRight(itemInfo);
                }

                if (submenuResult == bladeToAssemble) {
                    bladeToAssemble = 0;
                    popSelectionHistory(0);
                    disassembleWeapon(combiningItem);
                } else {
                    bladeToAssemble = submenuResult;
                    pushSelectionHistory(0);
                    selectedOption = 1;
                    if (gripToAssemble != 0) {
                        assembleWeapon(
                            bladeToAssemble - 1, gripToAssemble - 1, *(int*)gemInfo);
                    }
                }
            }
            assembleBladeMenuHeader(bladeToAssemble * 0x10 | (gripToAssemble << 0xA));
            state = 1;
            break;
        }
        return leaveAssembleMenu();
    case 4:
        submenuResult = assembleGripMenu(0);
        if (submenuResult == 0) {
            break;
        }
        if (submenuResult != menuSelectionQuit) {
            if (submenuResult > 0) {
                *(int*)gemInfo = 0;
                for (itemInfo = 13; itemInfo < 16; ++itemInfo) {
                    vs_mainMenu_menuItemFlyoutRight(itemInfo);
                }
                if (submenuResult == gripToAssemble) {
                    gripToAssemble = 0;
                    popSelectionHistory(1);
                    disassembleWeapon(combiningItem);
                } else {
                    gripToAssemble = submenuResult;
                    pushSelectionHistory(1);
                    selectedOption = ((bladeToAssemble != 0) * 2);
                    if (bladeToAssemble != 0) {
                        assembleWeapon(
                            bladeToAssemble - 1, gripToAssemble - 1, *(int*)gemInfo);
                    }
                }
            }
            assembleBladeMenuHeader(bladeToAssemble * 0x10 | (gripToAssemble << 0xA));
            state = 1;
            break;
        }
        return leaveAssembleMenu();
    case 5:
        submenuResult = attachGem(0);
        if (submenuResult == 0) {
            break;
        }
        if (submenuResult != menuSelectionQuit) {
            if (submenuResult > 0) {
                if (submenuResult == gemInfo[selectedOption - 2]) {
                    gemInfo[selectedOption - 2] = 0;
                    popSelectionHistory(selectedOption);
                } else {
                    gemInfo[selectedOption - 2] = submenuResult;
                    pushSelectionHistory(selectedOption);
                    ++selectedOption;
                }
            }
            assembleWeapon(bladeToAssemble - 1, gripToAssemble - 1, *(int*)gemInfo);
            assembleBladeMenuHeader(bladeToAssemble * 0x10 | (gripToAssemble << 0xA));
            state = 1;
            break;
        }
        return leaveAssembleMenu();
    case 6:
        vs_mainMenu_renderEquipStats(2);
        confirmCombine(3);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_attachmentConfirm]);
        state = 7;
        break;
    case 7:
        itemSlot = confirmCombine(0);

        if (itemSlot == 0) {
            break;
        }

        switch (itemSlot) {
        case 1:
            vs_battle_playMenuSelectSfx();
            vs_mainMenu_clearMenuExcept(10);
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            state = 8;
            break;
        case 2:
            vs_mainMenu_renderEquipStats(1);
            state = itemSlot;
            break;
        case 3:
            return leaveAssembleMenu();
        }
        break;
    case 8:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_cursorColor = 0;
            vs_battle_stringBuf[0] = 0;
            vs_battle_stringBuf[1] = combiningItem;
            assembleBladeMenuHeader(4);
            vs_mainMenu_setMenuCommand(menuActionMenu);
            return 1;
        }
        break;
    }
    return 0;
}

/**
 * Adds one gem selector row to the item detail display.
 */
static void addGemSelector(UNUSED int arg0, int arg1)
{
    vs_MenuItem* temp_v0 = vs_battle_setMenuItem(arg1 + menuItemsLevel1, menuStartX,
        menuTopY + arg1 * menuRowHeight, 320 - 169, menuItemBgBlue,
        (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_gems]);
    temp_v0->state = menuItemStateSlideRightEdge;
    temp_v0->targetPosition = 169;
    temp_v0->fontColor = 1;
}

/**
 * Replaces the installed gems on the current weapon or shield and exits.
 * @param gems Three gem inventory indices, with zero for empty slots.
 * @param isShield Nonzero selects the shield rather than weapon in the shared
 *                 combining-item slot.
 * @return The item-slot selection exit result.
 */
static int attachGems(char* gems, int isShield)
{
    int i;
    int gem;
    u_char* attachedGems;
    vs_InventoryShield* shield;
    vs_InventoryWeapon* weapon;

    weapon = &vs_main_inventory.weapons[combiningItem];
    shield = &vs_main_inventory.shields[combiningItem];

    if (isShield != 0) {
        attachedGems = shield->gems;
    } else {
        attachedGems = weapon->gems;
    }

    for (i = 0; i < 3; ++i) {
        gem = attachedGems[i];
        if (gem != 0) {
            vs_main_inventory.gems[gem - 1].setItemIndex = 0;
            attachedGems[i] = 0;
        }
    }

    for (i = 0; i < 3; ++i) {
        gem = gems[i];
        if (gem != 0) {
            vs_main_inventory.gems[gem - 1].setItemIndex =
                combiningItem + ((isShield << 7) + 1);
            attachedGems[i] = gem;
        }
    }
    if (isShield != 0) {
        if (shield->isEquipped != 0) {
            vs_battle_equipShield(shield);
        }
    } else if (weapon->isEquipped != 0) {
        vs_battle_equipWeapon(weapon);
    }
    return leaveItemSlotSelection(1);
}

/**
 * Runs the gem attachment screen for a selected weapon or shield.
 * @param arg0 Nonzero initializes the screen (one for weapons, two for shields);
 *             zero advances it.
 * @return Zero while active, -1 when returning to the parent menu, or another
 *         nonzero completion/cancel result.
 */
static int attachGemsMenu(int arg0)
{
    static char D_8010BB56 = 0;
    static char D_8010BB57 = 0;

    static int selectedRow;
    static char state;
    static char D_8010BC21;
    static u_char D_8010BC22;
    static char gemSlots;
    static char isShield;
    static char D_8010BC28[4];
    static char targetGems[4];
    static u_char* attachedGems;

    char textBuf[0x300];
    enum { ROWS = 8 };
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    int var_s2;
    int j;
    int i;
    int var_a2;
    int itemInfo;
    vs_InventoryShield* shield;
    vs_InventoryWeapon* weapon;
    vs_MenuItem* menuItem;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        isShield = arg0 - 1;
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            setMenuTitle(0, vs_mainMenu_menu12Text[isShield + 32]);
            state = 1;
        }
        break;
    case 1:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        i = 0;

        for (j = 0; j < 8; ++j) {
            char* new_var = textBuf;
            itemInfo = 0;

            if (isShield != 0) {
                var_s2 = vs_main_inventoryIndices.shields[j];
                if (var_s2 != 0) {
                    shield = &vs_main_inventory.shields[var_s2 - 1];
                    vs_mainMenu_setShieldRowFromInventory(
                        shield, &menuText[i * 2], &rowTypes[i], textBuf + i * 96);
                    itemInfo = shield->base.gemSlots;
                }
            } else {
                var_s2 = vs_main_inventoryIndices.weapons[j];
                if (var_s2 != 0) {
                    weapon = &vs_main_inventory.weapons[var_s2 - 1];
                    vs_mainMenu_setWeaponRowFromInventory(
                        weapon, &menuText[i * 2], &rowTypes[i], textBuf + i * 96);
                    itemInfo = vs_main_inventory.grips[weapon->grip - 1].gemSlots;
                }
            }

            if (var_s2 != 0) {
                vs_battle_printfArgs.integers[0] = itemInfo;
                vs_battle_printf(textBuf + i * 96,
                    (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                            [isShield * 2
                                + (itemInfo == 0 ? VS_MENU12_BIN_INDEX_weaponNoGemSlots
                                                 : VS_MENU12_BIN_INDEX_weaponGemSlots)]]);
                menuText[i * 2 + 1] = new_var + i * 96;
                rowTypes[i] |= itemInfo == 0;
                ++i;
                availableItems[i] = var_s2;
            }
        }

        vs_mainmenu_setMenuRows(
            i, menuRowInfo(vsSubmenuAttachGems(isShield), 1, 25), menuText, rowTypes);
        state = 2;
        break;
    case 2:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;
        if (selectedRow != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (selectedRow < 0) {
                return selectedRow;
            }
            menuItem = vs_battle_getMenuItem(0);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->w = 164;
            menuItem->targetPosition = 16;
            menuItem = vs_battle_getMenuItem(menuItemsLevel1 + selectedRow - 1);
            menuItem->state = menuItemStateSlideXY;
            menuItem->targetPosition = 155;
            menuItem->targetY = menuTopY;
            state = 3;
        }
        break;
    case 3:
        if (vs_mainmenu_ready() != 0) {
            vs_MenuItem* menuItem = vs_battle_getMenuItem(0);

            var_a2 = 24;
            if (isShield != 0) {
                var_a2 = 27;
            }
            menuItem->rowIcon = var_a2;

            copyMenuItem(0, menuItemsSecondary);
            copyMenuItem(menuItemsLevel1 + selectedRow - 1, menuItemsLevel1);

            var_s2 = availableItems[selectedRow];
            combiningItem = var_s2 - 1;

            if (isShield != 0) {
                vs_mainMenu_setStatsFromShield(var_s2);
                shield = &vs_main_inventory.shields[var_s2 - 1];
                gemSlots = shield->base.gemSlots;
                attachedGems = shield->gems;
            } else {
                vs_mainMenu_setStatsFromWeapon(var_s2);
                weapon = &vs_main_inventory.weapons[var_s2 - 1];
                gemSlots = vs_main_inventory.grips[weapon->grip - 1].gemSlots;
                attachedGems = weapon->gems;
            }
            vs_mainMenu_drawClassAffinityType(7);
            vs_mainMenu_renderDpPpBars(3);
            vs_mainMenu_renderEquipStats(1);

            *(int*)D_8010BC28 = 0;
            for (itemInfo = 0; itemInfo < gemSlots; ++itemInfo) {
                D_8010BC28[itemInfo] = attachedGems[itemInfo];
            }
            D_8010BC21 = 0;
            D_8010BC22 = 0;
            state = 4;
            *(int*)targetGems = *(int*)D_8010BC28;
        }
        break;
    case 4:
        if (D_8010BC21 < 5) {
            ++D_8010BC21;
            if (isShield != 0) {
                menuItem =
                    vs_mainMenu_initShieldDetailsRow(D_8010BC21, combiningItem + 1, 1);
            } else {
                menuItem =
                    vs_mainMenu_initWeaponDetailsRow(D_8010BC21, combiningItem + 1, 1);
            }
            if (menuItem != NULL) {
                if (menuItem->unselectable != 0) {
                    addGemSelector(D_8010BC21 - ((1 - isShield) * 2), D_8010BC21);
                    break;
                }
            }
        } else {
            state = 5;
        }
        break;
    case 5:
        if (vs_mainmenu_ready() != 0) {
            if (!(vs_main_buttonsPressed.all & PADRup)) {
                D_8010BB57 += 16;
                drawOk(gemSlots + ((1 - isShield) * 2), D_8010BB57);
                if (vs_main_buttonsPressed.all & PADRdown) {
                    attachGems(targetGems, isShield);
                    state = 0;
                } else if (vs_main_buttonsPressed.all & PADstart) {
                    int new_var2 = 11;
                    vs_battle_playMenuSelectSfx();
                    vs_battle_getMenuItem(((1 - isShield) * 2) + (D_8010BC22 + new_var2))
                        ->highlighted = 0;
                    state = 7;
                    D_8010BC22 = gemSlots;
                } else {
                    itemInfo = D_8010BC22;
                    if (vs_main_buttonsPressed.all & PADRright) {
                        vs_battle_playMenuSelectSfx();
                        if (itemInfo == gemSlots) {
                            state = 7;
                        } else {
                            int new_var3;
                            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                            new_var3 = ((1 - isShield) * 2) + 1;
                            attachGem((itemInfo + new_var3) | ((itemInfo + 1) * 8)
                                      | (*(int*)D_8010BC28 << 8));
                            state = 6;
                        }
                    } else {
                        if (vs_main_buttonRepeat & 0x1000) {
                            if (itemInfo == 0) {
                                itemInfo = gemSlots;
                            } else {
                                --itemInfo;
                            }
                        }
                        if (vs_main_buttonRepeat & 0x4000) {
                            if (itemInfo == gemSlots) {
                                itemInfo = 0;
                            } else {
                                ++itemInfo;
                            }
                        }
                        if (itemInfo != D_8010BC22) {
                            vs_battle_playMenuChangeSfx();
                            D_8010BC22 = itemInfo;
                        }

                        for (i = 0; i < gemSlots; ++i) {
                            vs_battle_getMenuItem(11 + ((1 - isShield) * 2) + i)
                                ->highlighted = i == D_8010BC22;
                            vs_battle_rowTypeBuf[i] = D_8010BC28[i] == 0;
                        }

                        vs_battle_rowTypeBuf[i] = 1;
                        vs_mainMenu_printInformation(itemInfo, 16);
                        menuText[1] = (char*)&vs_mainMenu_menu12Text
                            [VS_MENU12_BIN_OFFSET_selectGem];
                        if (itemInfo == gemSlots) {
                            menuText[1] = (char*)&vs_mainMenu_menu12Text
                                [VS_MENU12_BIN_OFFSET_pressOk];
                        } else {
                            i = *(itemInfo + D_8010BC28);
                            if (i != 0) {
                                vs_mainMenu_setGemRow(&vs_main_inventory.gems[i - 1],
                                    menuText, rowTypes, &textBuf);
                            }
                        }
                        vs_mainmenu_setInformationMessage(menuText[1]);
                        i = 26;
                        i = ((((1 - isShield) << 5) + ((itemInfo * 16) + i)) << 0x10)
                          | 155;
                        if (itemInfo == gemSlots) {
                            i += 0xFFFC0000;
                        }
                        D_8010BB56 = vs_mainMenu_renderCursor(D_8010BB56, i);
                    }
                }
            } else {
                return attachGems(targetGems, isShield);
            }
        } else {
            D_8010BB57 = 0;
        }
        break;
    case 6:
        itemInfo = attachGem(0);
        if (itemInfo != 0) {
            if (itemInfo != menuSelectionQuit) {
                var_s2 = combiningItem + 1;
                weapon = &vs_main_inventory.weapons[var_s2 - 1];
                shield = &vs_main_inventory.shields[var_s2 - 1];
                attachedGems = isShield != 0 ? shield->gems : weapon->gems;
                if (itemInfo > 0) {
                    i = D_8010BC28[D_8010BC22];
                    if (itemInfo == i) {
                        vs_main_inventory.gems[itemInfo - 1].setItemIndex = 0;
                        attachedGems[D_8010BC22] = 0;
                        D_8010BC28[D_8010BC22] = 0;
                    } else {
                        if (i != 0) {
                            vs_main_inventory.gems[i - 1].setItemIndex = 0;
                        }
                        vs_main_inventory.gems[itemInfo - 1].setItemIndex =
                            var_s2 + (isShield << 7);
                        attachedGems[D_8010BC22] = itemInfo;
                        D_8010BC28[D_8010BC22] = itemInfo;
                        ++D_8010BC22;
                    }
                    if (isShield != 0) {
                        if (shield->isEquipped != 0) {
                            vs_battle_equipShield(shield);
                        }
                    } else if (weapon->isEquipped != 0) {
                        vs_battle_equipWeapon(weapon);
                    }
                }
                vs_mainMenu_updateStatPage(7);
                vs_mainMenu_renderDpPpBars(11);
                if (isShield != 0) {
                    vs_mainMenu_setStatsFromShield(var_s2);
                    vs_mainMenu_setShieldRowFromInventory(
                        shield, menuText, rowTypes, textBuf);
                } else {
                    vs_mainMenu_setStatsFromWeapon(var_s2);
                    vs_mainMenu_setWeaponRowFromInventory(
                        weapon, menuText, rowTypes, textBuf);
                }
                menuItem = vs_battle_setMenuItem(menuItemsLevel1, menuStartX, menuTopY,
                    137, menuItemBgBlue, menuText[0]);
                menuItem->state = menuItemStateSlideRightEdge;
                menuItem->targetPosition = 155;
                menuItem->highlighted = 1;
                i = rowTypes[0];
                menuItem->rowIcon = i >> 0x1A;
                menuItem->material = (i >> 0x10) & 7;
                D_8010BC21 = 0;
                state = 4;
            } else {
                return attachGems(targetGems, isShield);
            }
        }
        break;
    case 7:
        vs_mainMenu_renderEquipStats(2);
        confirmCombine(3);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_attachmentConfirm]);
        state = 8;
        break;
    case 8:
        itemInfo = confirmCombine(0);
        if (itemInfo == 0) {
            break;
        }
        switch (itemInfo) {
        case 1:
            vs_main_playSfxDefault(0x7E, 0x18);
            vs_mainMenu_initInformationBox();
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            vs_mainMenu_menuItemFlyoutLeft(0);
            return 1;
        case 2:
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_renderEquipStats(1);
            state = 5;
            break;
        case 3:
            return attachGems(targetGems, isShield);
            break;
        }
        break;
    }
    return 0;
}

/**
 * Presents the weapon/shield choice and dispatches to gem attachment.
 * @param arg0 Nonzero initializes the top-level menu; zero advances it.
 * @return Zero while active, a negative cancellation code, or the child result.
 */
static int attachGemsTopMenu(int arg0)
{
    static char state;
    static char noForceCursorMemory;

    enum { ROWS = 2 };
    char const* text[ROWS * 2];
    int rowTypes[ROWS * 2];
    int i;

    if (arg0 != 0) {
        noForceCursorMemory = 1;
        vs_mainMenu_enterSubmenu(1, 1);
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() == 0) {
            break;
        }
        for (i = 0; i < ROWS * 2; ++i) {
            text[i] = (char*)&vs_mainMenu_menu12Text
                [vs_mainMenu_menu12Text[VS_MENU12_BIN_INDEX_weapons + i]];
            rowTypes[i] = 0;
        }
        if (vs_mainMenu_getItemCount(0, NULL) == 0) {
            rowTypes[0] = rowTypeDisabled;
            text[1] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_noItems];
        }
        if (vs_mainMenu_getItemCount(3, NULL) == 0) {
            rowTypes[1] = rowTypeDisabled;
            text[3] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_noItems];
        }
        i = vs_main_settings.cursorMemory;
        if (noForceCursorMemory == 0) {
            vs_main_settings.cursorMemory = 1;
        }
        noForceCursorMemory = 0;
        vs_mainmenu_setMenuRows(
            ROWS, menuRowInfo(vsSubmenuAttachGemsTop, 2, 0), text, rowTypes);
        vs_main_settings.cursorMemory = i;
        state = 1;
        break;
    case 1:
        i = vs_mainmenu_getSelectedRow() + 1;
        if (i != 0) {
            if (i < 0) {
                vs_mainMenu_clearMenuExcept(0);
                return i;
            }
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            attachGemsMenu(i);
            state = 2;
        }
        break;
    case 2:
        i = attachGemsMenu(0);
        if (i != 0) {
            if (i != menuSelectionCancel) {
                return i;
            }
            state = 3;
        }
        break;
    case 3:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_initInformationBox();
            setMenuTitle(0, VS_MENU12_BIN_OFFSET_setup);
            setMenuTitle(11, VS_MENU12_BIN_OFFSET_attachGems);
            state = 0;
        }
        break;
    }
    return 0;
}

/**
 * Lists weapons or shields and confirms their disassembly.
 * @param arg0 Nonzero initializes the screen (one for weapons, two for
 *             shields); zero advances it.
 * @return Zero while active, -1 after successful disassembly, -2 when returning
 *         to battle, or another negative exit code.
 */
static int disassembleMenu(int arg0)
{
    static int selectedRow;
    static char state;
    static char D_8010BC3D;
    static char isShield;

    enum { ROWS = 8 };
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    int confirmation;
    int count;
    int i;
    int j;
    int selectedItem;
    int itemInfo;
    vs_InventoryShield* shield;
    vs_MenuItem* menuItem;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        isShield = arg0 - 1;
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            setMenuTitle(0,
                vs_mainMenu_menu12Text[isShield + VS_MENU12_BIN_INDEX_disassembleWeapon]);
            state = 1;
        }
        break;
    case 1:
        if (vs_mainmenu_ready() != 0) {
            count = 0;
            for (i = 0; i < 8; i++) {
                if (isShield != 0) {
                    selectedItem = vs_main_inventoryIndices.shields[i];
                    if (selectedItem != 0) {
                        shield = &vs_main_inventory.shields[selectedItem - 1];
                        vs_mainMenu_setShieldRowFromInventory(shield,
                            &menuText[count * 2], &rowTypes[count], vs_battle_stringBuf);
                        menuText[count * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                            [VS_MENU12_BIN_OFFSET_chooseShieldDisassemble];
                        for (j = 0; j < shield->base.gemSlots; ++j) {
                            if (shield->gems[j] != 0) {
                                break;
                            }
                        }
                        if (j == shield->base.gemSlots) {
                            menuText[count * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                                [VS_MENU12_BIN_OFFSET_noGems];
                            rowTypes[count] |= rowTypeDisabled;
                        }
                        ++count;
                        availableItems[count] = selectedItem;
                    }
                } else {
                    selectedItem = vs_main_inventoryIndices.weapons[i];
                    if (selectedItem != 0) {
                        vs_mainMenu_setWeaponRowFromInventory(
                            &vs_main_inventory.weapons[selectedItem - 1],
                            &menuText[count * 2], &rowTypes[count], vs_battle_stringBuf);
                        menuText[count * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                            [VS_MENU12_BIN_OFFSET_chooseWeaponDisassemble];
                        ++count;
                        availableItems[count] = selectedItem;
                    }
                }
            }
            vs_mainmenu_setMenuRows(count,
                menuRowInfo(vsSubmenuDisassemble(isShield), 1, 25), menuText, rowTypes);
            state = 2;
        }
        break;
    case 2:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;
        if (selectedRow == 0) {
            break;
        }
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        if (selectedRow < 0) {
            return selectedRow;
        }
        menuItem = vs_battle_getMenuItem(0);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->w = 164;
        menuItem->targetPosition = 16;
        menuItem = vs_battle_getMenuItem(menuItemsLevel1 + selectedRow - 1);
        menuItem->state = menuItemStateSlideXY;
        menuItem->targetPosition = 155;
        menuItem->targetY = menuTopY;
        state = 3;
        break;
    case 3:
        if (vs_mainmenu_ready() == 0) {
            break;
        }
        vs_battle_getMenuItem(0)->rowIcon = isShield != 0 ? 27 : 24;
        copyMenuItem(0, menuItemsSecondary);
        copyMenuItem(menuItemsLevel1 + selectedRow - 1, menuItemsLevel1);
        selectedItem = availableItems[selectedRow];
        combiningItem = selectedItem - 1;
        if (isShield != 0) {
            vs_mainMenu_setStatsFromShield(selectedItem);
        } else {
            vs_mainMenu_setStatsFromWeapon(selectedItem);
        }
        vs_mainMenu_drawClassAffinityType(7);
        vs_mainMenu_renderDpPpBars(3);
        D_8010BC3D = 0;
        state = 4;
        break;
    case 4:
        if (D_8010BC3D < 5) {
            ++D_8010BC3D;
            if (isShield != 0) {
                vs_mainMenu_initShieldDetailsRow(D_8010BC3D, combiningItem + 1, 1);
            } else {
                vs_mainMenu_initWeaponDetailsRow(D_8010BC3D, combiningItem + 1, 1);
            }
            break;
        }
        if (isShield != 0) {
            itemInfo = vs_main_inventory.shields[combiningItem].isEquipped;
        } else {
            itemInfo = vs_main_inventory.weapons[combiningItem].isEquipped;
        }
        confirmationPrompt(1);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                    [isShield * 4 + VS_MENU12_BIN_INDEX_disassembleWeaponConfirm
                        + (itemInfo != 0)]]);
        state = itemInfo + 5;
        break;
    case 5:
    case 6:
        confirmation = confirmationPrompt(0);
        if (confirmation == 0) {
            break;
        }
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderDpPpBars(4);
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        vs_mainMenu_menuItemFlyoutLeft(0);

        switch (confirmation) {
        case 1:
            vs_main_playSfxDefault(0x7E, 0x19);
            if (isShield != 0) {
                disassembleShield(combiningItem);
            } else {
                disassembleWeapon(combiningItem);
            }
            if (state == 5) {
                return menuSelectionCancel;
            }
            if (isShield != 0) {
                vs_mainMenu_unequipShield();
            } else {
                vs_mainMenu_unequipWeapon();
            }
            state = 7;
            break;
        case 2:
            state = 0;
            break;
        case 3:
            return leaveItemSlotSelection(0);
        }
        break;
    case 7:
        if (loadObject(isShield) == 0) {
            return menuSelectionCancel;
        }
        break;
    }
    return 0;
}

/**
 * Presents the weapon/shield choice and dispatches to disassembly.
 * @param arg0 Nonzero initializes the top-level menu; zero advances it.
 * @return Zero while active, or the child menu's completion/cancellation code.
 */
static int disassembleTopMenu(int arg0)
{
    static char state;
    static UNUSED char _;
    static char forceNoCursorMemory;

    enum { ROWS = 2 };
    char const* text[ROWS * 2];
    int rowTypes[ROWS];
    int selection;
    int itemCount;
    int i;

    if (arg0 != 0) {
        forceNoCursorMemory = 1;
        vs_mainMenu_enterSubmenu(2, 1);
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            for (i = 0; i < ROWS; ++i) {
                text[i * 2] = (char*)&vs_mainMenu_menu12Text
                    [vs_mainMenu_menu12Text[i * 2 + VS_MENU12_BIN_INDEX_weapons]];
                text[i * 2 + 1] = (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                        [i + VS_MENU12_BIN_INDEX_disassembleWeaponDesc]];

                itemCount = vs_mainMenu_getItemCount((i != 0) * 3, NULL);
                rowTypes[i] = (itemCount << 9) + 0x400000;

                if (itemCount == 0) {
                    text[i * 2 + 1] =
                        (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_noItems];
                    rowTypes[i] |= rowTypeDisabled;
                }
            }
            selection = vs_main_settings.cursorMemory;
            if (forceNoCursorMemory == 0) {
                vs_main_settings.cursorMemory = 1;
            }
            forceNoCursorMemory = 0;
            vs_mainmenu_setMenuRows(
                ROWS, menuRowInfo(vsSubmenuDisassembleTop, 2, 0), text, rowTypes);
            vs_main_settings.cursorMemory = selection;
            state = 1;
        }
        break;
    case 1:
        selection = vs_mainmenu_getSelectedRow() + 1;
        if (selection == 0) {
            break;
        }
        if (selection < 0) {
            vs_mainMenu_clearMenuExcept(0);
            return selection;
        }
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        disassembleMenu(selection);
        state = 2;
        break;
    case 2:
        selection = disassembleMenu(0);
        if (selection == 0) {
            break;
        }
        if (selection != menuSelectionCancel) {
            return selection;
        }
        state = 3;
        break;
    case 3:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_initInformationBox();
            setMenuTitle(0, VS_MENU12_BIN_OFFSET_setup);
            setMenuTitle(12, VS_MENU12_BIN_OFFSET_disassemble);
            state = 0;
        }
        break;
    }
    return 0;
}

/**
 * Selects a weapon and runs rename logic.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, one when text entry is ready, -2 when returning to
 *         battle, or the list's negative cancellation result.
 */
static int renameWeaponMenu(int arg0)
{
    static int selectedRow;
    static char state;
    static char D_8010BC49;

    enum { ROWS = 8 };
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    int i;
    int itemId;
    vs_MenuItem* menuItem;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_chooseWeaponRename]);
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            setMenuTitle(0, VS_MENU12_BIN_OFFSET_rename);
            state = 1;
        }
        break;
    case 1:
        if (vs_mainmenu_ready() != 0) {
            int count = 0;
            for (i = 0; i < 8; ++i) {
                itemId = vs_main_inventoryIndices.weapons[i];
                if (itemId != 0) {
                    vs_mainMenu_setWeaponRowFromInventory(
                        &vs_main_inventory.weapons[itemId - 1], &menuText[count * 2],
                        &rowTypes[count], vs_battle_stringBuf);
                    menuText[(count * 2) + 1] = (char*)&vs_mainMenu_menu12Text
                        [VS_MENU12_BIN_OFFSET_chooseWeaponRename];
                    ++count;
                    availableItems[count] = itemId;
                }
            }
            vs_mainmenu_setMenuRows(
                count, menuRowInfo(vsSubmenuRenameWeapon, 1, 25), menuText, rowTypes);
            state = 2;
        }
        break;
    case 2:
        selectedRow = vs_mainmenu_getSelectedRow() + 1;
        if (selectedRow == 0) {
            break;
        }

        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

        if (selectedRow < 0) {
            return selectedRow;
        }
        menuItem = vs_battle_getMenuItem(0);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->w = 164;
        menuItem->targetPosition = 16;
        menuItem = vs_battle_getMenuItem(menuItemsLevel1 + selectedRow - 1);
        menuItem->state = menuItemStateSlideXY;
        menuItem->targetPosition = 155;
        menuItem->targetY = menuTopY;
        state = 3;
        break;
    case 3:
        if (vs_mainmenu_ready() != 0) {
            vs_battle_getMenuItem(0)->rowIcon = 24;
            copyMenuItem(0, menuItemsSecondary);
            copyMenuItem(menuItemsLevel1 + selectedRow - 1, menuItemsLevel1);
            itemId = availableItems[selectedRow];
            combiningItem = itemId - 1;
            vs_mainMenu_setStatsFromWeapon(itemId);
            vs_mainMenu_drawClassAffinityType(7);
            vs_mainMenu_renderDpPpBars(3);
            D_8010BC49 = 0;
            state = 4;
        }
        break;
    case 4:
        if (D_8010BC49 < 5) {
            ++D_8010BC49;
            vs_mainMenu_initWeaponDetailsRow(D_8010BC49, combiningItem + 1, 1);
            return 0;
        }
        confirmationPrompt(1);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_renamePrompt]);
        state = 5;
        break;
    case 5:
        i = confirmationPrompt(0);
        if (i != 0) {
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            switch (i) {
            case 1:
                vs_battle_playMenuSelectSfx();
                vs_mainMenu_clearMenuExcept(10);
                vs_battle_getMenuItem(menuItemsLevel1)->backgroundColor =
                    menuItemBgBlueTealBlend;
                state = 6;
                break;
            case 2:
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                vs_mainMenu_menuItemFlyoutLeft(0);
                state = 0;
                break;
            case 3:
                return leaveItemSlotSelection(0);
            }
        }
        break;
    case 6:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_cursorColor = 0;
            vs_battle_stringBuf[0] = 1;
            vs_battle_stringBuf[1] = combiningItem;
            vs_mainMenu_setMenuCommand(menuActionMenu);
            return 1;
        }
        break;
    }
    return 0;
}

/**
 * Confirms and repairs eligible inventory equipment.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, -1 after repair or declining, or -2 when returning
 *         to battle.
 */
static int repairMenu(int arg0)
{
    static int returnedFromPrompt;
    static char state;

    int ppCost;
    int i;
    int new_var;

    if (arg0 != 0) {
        vs_mainMenu_enterSubmenu(4, 1);
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            confirmationPrompt(1);
            vs_mainmenu_setInformationMessage(
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_repairConfirm]);
            state = 1;
        }
        break;
    case 1:
        i = confirmationPrompt(0);
        if (i == 0) {
            break;
        }
        returnedFromPrompt = -1;
        if (i == 1) {
            vs_main_playSfxDefault(0x7E, 0xD);
            state = 2;
        } else {
            if (i == 3) {
                vs_battle_playMenuLeaveSfx();
                return menuSelectionQuit;
            }
            vs_mainMenu_initInformationBox();
            vs_mainMenu_menuItemFlyoutRight(14);
            state = 4;
        }
        break;
    case 2:
        vs_battle_initInformationTextBox(3);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_repairComplete]);

        for (i = 0; i < 16; ++i) {
            new_var = vs_main_inventoryIndices.blades[i];
            if (new_var != 0) {
                vs_InventoryBlade* blade = &vs_main_inventory.blades[new_var - 1];

                ppCost = blade->maxDp - blade->currentDp;
                ppCost = blade->currentPp - (ppCost / 100);
                blade->currentDp = blade->maxDp;

                if (ppCost >= 0) {
                    blade->currentPp = ppCost;
                } else {
                    blade->currentPp = 0;
                }
            }
        }

        for (i = 0; i < 8; ++i) {
            new_var = vs_main_inventoryIndices.weapons[i];
            if (new_var != 0) {
                vs_InventoryWeapon* weapon = &vs_main_inventory.weapons[new_var - 1];
                if (weapon->isEquipped != 0) {
                    vs_battle_equipWeapon(weapon);
                }
            }
        }

        for (i = 0; i < 8; ++i) {
            new_var = vs_main_inventoryIndices.shields[i];
            if (new_var != 0) {
                vs_InventoryShield* shield = &vs_main_inventory.shields[new_var - 1];

                ppCost = shield->base.maxDp - shield->base.currentDp;
                ppCost = shield->base.currentPp - (ppCost / 100);
                shield->base.currentDp = shield->base.maxDp;

                if (ppCost >= 0) {
                    shield->base.currentPp = ppCost;
                } else {
                    shield->base.currentPp = 0;
                }

                if (shield->isEquipped != 0) {
                    vs_battle_equipShield(shield);
                }
            }
        }

        for (i = 0; i < 16; ++i) {
            new_var = vs_main_inventoryIndices.armor[i];
            if (new_var != 0) {
                vs_InventoryArmor* armor = &vs_main_inventory.armor[new_var - 1];
                if (armor->category != 7) {

                    ppCost = armor->maxDp - armor->currentDp;
                    ppCost = armor->currentPp - (ppCost / 100);
                    armor->currentDp = armor->maxDp;

                    if (ppCost >= 0) {
                        armor->currentPp = ppCost;
                    } else {
                        armor->currentPp = 0;
                    }
                    if (armor->limb != 0) {
                        vs_battle_equipArmor(armor->limb - 1, armor);
                    }
                }
            }
        }

        state = 3;
        break;
    case 3:
        if (vs_main_buttonsPressed.pad[0].low != 0) {
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_menuItemFlyoutRight(0xE);
            if (vs_main_buttonsPressed.all & PADRup) {
                return menuSelectionQuit;
            }
            vs_mainMenu_initInformationBox();
            state = 4;
        }
        break;
    case 4:
        if (vs_mainmenu_ready() != 0) {
            return returnedFromPrompt;
        }
        break;
    }
    return 0;
}

static void* sydDataBuf = NULL;

/**
 * Loads the combination data file for blades, shields, or armor.
 * @param id One-based file selector (1 blade, 2 shield, 3 armor); zero polls
 *           the active asynchronous load.
 * @return Zero while loading; one when complete or when no load is active.
 */
static int loadSyd(int id)
{
    static int sydLbas[] = { VS_BLADE_SYD_LBA, VS_SHIELD_SYD_LBA, VS_ARMOR_SYD_LBA };
    static int sydSizes[] = { VS_BLADE_SYD_SIZE, VS_SHIELD_SYD_SIZE, VS_ARMOR_SYD_SIZE };

    static vs_CdQueueSlot* sydCdQueueSlot;
    static char sydFileLoading;

    vs_CdFile cdFile;

    if (id != 0) {
        --id;
        sydDataBuf = vs_main_allocHeapR(sydSizes[id]);
        cdFile.lba = sydLbas[id];
        cdFile.size = sydSizes[id];
        sydCdQueueSlot = vs_main_allocateCdQueueSlot(&cdFile);
        vs_main_cdEnqueue(sydCdQueueSlot, sydDataBuf);
        sydFileLoading = 1;
        return 0;
    }
    if (sydFileLoading == 0) {
        return 1;
    }

    if (sydCdQueueSlot->state == 4) {
        vs_main_freeCdQueueSlot(sydCdQueueSlot);
        sydFileLoading = 0;
        return 1;
    }
    return 0;
}

/**
 * Creates the result/placeholder row used by combination screens.
 * @param itemType Menu text category for the empty placeholder.
 * @param index Item name index, or zero for the placeholder.
 */
static vs_MenuItem* setItemRow(int itemType, int index)
{
    vs_MenuItem* menuItem = vs_battle_setMenuItem(0, 155, menuTopY, 165, menuItemBgBlue,
        (index == 0
                ? (char const*)&vs_mainMenu_menu12Text
                      [vs_mainMenu_menu12Text[itemType + VS_MENU12_BIN_INDEX_newBlade]]
                : vs_mainMenu_itemNames[index]));
    menuItem->highlighted = 1;
    return menuItem;
}

/**
 * Creates and starts the slide-in animation for a combination result row.
 */
static vs_MenuItem* initItemRow(int itemType, int index)
{
    vs_MenuItem* menuItem;

    menuItem = setItemRow(itemType, index);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 155;
    menuItem->x = 320;

    return menuItem;
}

static vs_InventoryBlade* combineBlades(
    vs_InventoryBlade*, vs_InventoryBlade*, vs_InventoryBlade*, void*);

static vs_InventoryBlade bladeBuf;
static char combiningBladeIds[2];

/**
 * Rebuilds the combination preview and displays the chosen component's
 * or result's stats.
 * @param arg0 One-based selected component (one/two), three for the combined
 *             preview, or zero to clear the preview.
 */
static void setCombineBladeUi(int arg0)
{
    int i;
    int var_s3;
    u_int temp_v1;
    int temp_s2;
    vs_InventoryBlade* blade;

    i = combiningBladeIds[0];
    temp_s2 = combiningBladeIds[1];

    var_s3 = i != 0;
    if (temp_s2 != 0) {
        var_s3 += 2;
    }

    switch (var_s3) {
    case 0:
        vs_battle_rMemzero(&bladeBuf, sizeof bladeBuf);
        break;

    case 1:
    case 2:
        vs_battle_copyAligned(
            &bladeBuf, &vs_main_inventory.blades[i + temp_s2 - 1], sizeof bladeBuf);
        break;

    case 3:
        vs_battle_rMemzero(&bladeBuf, sizeof bladeBuf);
        combineBlades(&vs_main_inventory.blades[i - 1],
            &vs_main_inventory.blades[temp_s2 - 1], &bladeBuf, sydDataBuf);
        break;
    }

    blade = &bladeBuf;
    blade->assembledWeaponIndex = 0;

    vs_mainMenu_resetStats();
    vs_mainMenu_setRangeRisk(0, 0, 0, 1);

    temp_v1 = arg0 - 1;

    if (temp_v1 >= 2) {
        if (bladeBuf.id != 0) {
            for (i = 0; i < 16; ++i) {
                vs_mainMenu_equipmentStats[i] = blade->classes[i & 7];
                vs_mainMenu_equipmentStats[16 + i] = blade->affinities[i & 7];
            }
            vs_mainMenu_setDpPp(
                blade->currentDp, blade->maxDp, blade->currentPp, blade->maxPp);
            vs_mainMenu_setStrIntAgi(
                blade->strength, blade->intelligence, blade->agility, 1);
            vs_mainMenu_setRangeRisk(blade->range.x, blade->cost, 0, 1);
            vs_mainMenu_equipmentSubtype = 2;
        }
    } else if (var_s3 & arg0) {
        vs_mainMenu_setStatsFromBlade(combiningBladeIds[temp_v1]);
    }
}

/**
 * Lists blades eligible to fill a selected slot in a blade combination.
 * @param arg0 Nonzero initializes the selector with slot 1 or 2; zero polls it.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based blade index.
 */
static int selectBlade(int arg0)
{
    static int selectedRow;
    static char state;
    static char D_8010BC61;

    int count;
    int i;
    char* textBuf;
    char const** menuText;
    int temp_a0;
    int itemId;
    vs_InventoryBlade* blade = NULL;

    if (arg0 != 0) {
        D_8010BC61 = arg0;
        initMenuHeader(arg0 + menuItemsLevel1);
        state = 0;
        return 0;
    }

    itemId = combiningBladeIds[D_8010BC61 - 1];
    if (itemId != 0) {
        blade = &vs_main_inventory.blades[itemId - 1];
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        textBuf = vs_main_allocHeapR(0x72C);
        menuText = (char const**)(textBuf + 0x6A4);

        if (blade == NULL) {
            menuText[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_blade];
            menuText[1] =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectBladeToCombine];
            *vs_battle_rowTypeBuf = 1;
        } else {
            vs_mainMenu_setBladeRow(blade, menuText, vs_battle_rowTypeBuf, textBuf);
        }

        availableItems[0] = itemId;
        count = 1;

        for (i = 0; i < 16; ++i) {

            itemId = vs_main_inventoryIndices.blades[i];

            if ((itemId != 0) && (itemId != combiningBladeIds[0])
                && (itemId != combiningBladeIds[1])) {

                int new_var = itemId;
                blade = &vs_main_inventory.blades[itemId - 1];

                vs_mainMenu_setBladeRow(blade, menuText + count * 2,
                    &vs_battle_rowTypeBuf[count], textBuf + count * 96);

                if (!((workshopMaterials[currentWorkshop] >> blade->material) & 1)) {
                    menuText[count * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                        [VS_MENU12_BIN_OFFSET_invalidBladeMaterial];
                    vs_battle_rowTypeBuf[count] |= 1;
                }

                temp_a0 = blade->assembledWeaponIndex;

                if (temp_a0 != 0) {
                    vs_battle_rowTypeBuf[count] |=
                        (vs_main_inventory.weapons[temp_a0 - 1].isEquipped == 0 ? 0xCC00
                                                                                : 0xCA00);
                }

                availableItems[count] = new_var;
                ++count;
            }
        }

        populateItemsList(count, menuText, vs_battle_rowTypeBuf);
        vs_main_freeHeapR(textBuf);
        state = 1;
        break;
    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];
        if (itemId != 0) {
            vs_mainMenu_setStatsFromBlade(itemId);
        } else {
            vs_mainMenu_resetStats();
            vs_mainMenu_setRangeRisk(0, 0, 0, 1);
        }
        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);
        selectedRow = getSelectedRow() + 1;
        if (selectedRow != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (selectedRow == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (selectedRow > 0) {
                selectedRow = availableItems[selectedRow - 1];
            }
            state = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return selectedRow;
        }
        break;
    }
    return 0;
}

/**
 * Sets the blade row's category, material, and equipped-state icon.
 */
static void setBladeMenuItem(vs_MenuItem* menuItem, vs_InventoryBlade* blade)
{
    int assembledWeapon;

    menuItem->rowIcon = blade->category;
    menuItem->material = blade->material;
    assembledWeapon = blade->assembledWeaponIndex;
    if (assembledWeapon != 0) {
        menuItem->outsetIcon =
            vs_main_inventory.weapons[assembledWeapon - 1].isEquipped == 0 ? 2 : 1;
    }
}

/**
 * Manages blade combination flow.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, -1 while waiting for the result object load,
 *         -2 when returning to battle, or a nonzero completion result.
 */
static int combineBladeMenu(int arg0)
{
    static char D_8010BB74 = 0;

    static char state;
    static char D_8010BC63;
    static char D_8010BC64;

    char const* menuText[2];
    int rowType;
    int itemId;
    int var_s1;
    int temp_v0_2;
    int i;
    char* var_a0_2;
    int i_2;
    vs_InventoryBlade* blade;
    vs_MenuItem* menuItem;

    if (arg0 != 0) {
        pushSelectionHistory(5);

        *(u_short*)&combiningBladeIds = 0;

        setCombineBladeUi(0);

        D_8010BC63 = 1;
        state = 0;
        return 0;
    }

    var_s1 = 0;

    if (combiningBladeIds[0] != 0) {
        var_s1 = combiningBladeIds[1] > 0;
    }

    D_8010BC64 += 16;

    if (state != 2) {
        D_8010BC64 = 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        initMenuItem(VS_MENU12_BIN_OFFSET_combineBlade, 24);
        // Fallthrough

    case 1:
        var_s1 = bladeBuf.id;
        menuItem = initItemRow(0, var_s1);

        if (var_s1 != 0) {
            setBladeMenuItem(menuItem, &bladeBuf);
        }

        for (i = 0; i < 2; ++i) {

            var_s1 = combiningBladeIds[i];

            if (var_s1 != 0) {
                blade = &vs_main_inventory.blades[var_s1 - 1];
            }

            menuItem = vs_battle_setMenuItem(i + menuItemsLevel1 + 1, 334,
                menuTopY + (i + 1) * menuRowHeight, 151, menuItemBgBlue,
                var_s1 == 0
                    ? (char const*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_blade]
                    : vs_mainMenu_itemNames[blade->id]);
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = 169;

            if (var_s1 == 0) {
                menuItem->fontColor = 1;
            } else {
                setBladeMenuItem(menuItem, blade);
            }
        }

        state = 2;
        break;

    case 2:
        if (vs_mainmenu_ready()) {

            if (vs_main_buttonsPressed.all & PADRup) {
                return leaveItemSlotSelection(1);
            }

            if (var_s1 != 0) {
                drawOk(2, D_8010BC64);
            }

            if (vs_main_buttonsPressed.all & PADRdown) {

                temp_v0_2 = popSelectionHistory(5);

                if (temp_v0_2 != 0) {

                    vs_battle_playMenuLeaveSfx();

                    D_8010BC63 = temp_v0_2;
                    combiningBladeIds[temp_v0_2 - 1] = 0;

                    setCombineBladeUi(temp_v0_2);

                    menuItem = vs_battle_setMenuItem(temp_v0_2 + menuItemsLevel1, 169,
                        menuTopY + temp_v0_2 * menuRowHeight, 151, menuItemBgBlue,
                        (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_blade]);
                    menuItem->highlighted = 1;
                    menuItem->fontColor = 1;

                    var_s1 = bladeBuf.id;

                    menuItem = setItemRow(0, var_s1);

                    if (var_s1 != 0) {
                        setBladeMenuItem(menuItem, &bladeBuf);
                    }

                    break;
                }

                return leaveItemSlotSelection(1);
            }

            if ((vs_main_buttonsPressed.all & PADstart) && (var_s1 != 0)) {

                vs_battle_playMenuSelectSfx();
                vs_battle_getMenuItem(D_8010BC63 + menuItemsLevel1)->highlighted = 0;

                D_8010BC63 = 3;
                state = 4;

                setCombineBladeUi(3);
                return 0;
            }

            i_2 = D_8010BC63;

            if (vs_main_buttonsPressed.all & PADRright) {
                if (i_2 == 0) {
                    vs_battle_playInvalidSfx();
                } else {

                    vs_battle_playMenuSelectSfx();

                    if (i_2 == 3) {
                        state = 4;
                    } else {
                        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                        selectBlade(i_2);
                        state = 3;
                    }

                    break;
                }
            }

            if (vs_main_buttonRepeat & PADLup) {
                if (i_2 == 0) {
                    i_2 = var_s1 + 2;
                } else {
                    --i_2;
                }
            }

            if (vs_main_buttonRepeat & PADLdown) {
                if (i_2 == (var_s1 + 2)) {
                    i_2 = 0;
                } else {
                    ++i_2;
                }
            }

            if (i_2 != D_8010BC63) {

                vs_battle_playMenuChangeSfx();

                D_8010BC63 = i_2;

                setCombineBladeUi(D_8010BC63);
            }

            vs_battle_rowTypeBuf[0] = bladeBuf.id < 1;

            for (var_s1 = 1; var_s1 < 3; ++var_s1) {

                vs_battle_getMenuItem(var_s1 + menuItemsLevel1)->highlighted =
                    var_s1 == D_8010BC63;

                vs_battle_rowTypeBuf[var_s1] = combiningBladeIds[var_s1 - 1] == 0;
            }

            vs_battle_rowTypeBuf[3] = 1;

            vs_mainMenu_printInformation(i_2, 16);

            menuText[1] =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectBladeToCombine];

            switch (i_2) {
            case 0:
                if (bladeBuf.id != 0) {
                    vs_mainMenu_setBladeRow(
                        &bladeBuf, menuText, &rowType, vs_battle_stringBuf);
                }
                break;

            case 1:
            case 2:
                var_s1 = combiningBladeIds[i_2 - 1];
                if (var_s1 != 0) {
                    vs_mainMenu_setBladeRow(&vs_main_inventory.blades[var_s1 - 1],
                        menuText, &rowType, vs_battle_stringBuf);
                }
                break;

            case 3:
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_pressOk];
                break;
            }

            vs_mainmenu_setInformationMessage(menuText[1]);

            var_s1 = (((i_2 * 16) + 10) << 0x10) | 0x9B;

            if (i_2 == 0) {
                var_s1 -= 14;
            }

            if (i_2 == 3) {
                var_s1 += 0xFFFC0000;
            }

            D_8010BB74 = vs_mainMenu_renderCursor(D_8010BB74, var_s1);
            break;
        }
        D_8010BC64 = 0;
        break;

    case 3:
        itemId = selectBlade(0);

        if (itemId == 0) {
            break;
        }

        if (itemId == menuSelectionQuit) {
            return leaveItemSlotSelection(1);
        }

        if (itemId > 0) {

            var_s1 = D_8010BC63 - 1;

            if (itemId == combiningBladeIds[D_8010BC63 - 1]) {

                combiningBladeIds[D_8010BC63 - 1] = 0;

                popSelectionHistory(var_s1);

            } else {

                combiningBladeIds[D_8010BC63 - 1] = itemId;

                pushSelectionHistory(var_s1);

                D_8010BC63 = (D_8010BC63 + 1);

                if (var_s1 == 1) {
                    if (combiningBladeIds[0] == 0) {
                        D_8010BC63 = var_s1;
                    }
                }
            }

            setCombineBladeUi(D_8010BC63);
        }

        state = 1;
        break;

    case 4:
        vs_mainMenu_renderEquipStats(2);
        confirmCombine(2);

        var_s1 = 0;

        for (i = 0; i < 2; ++i) {
            var_s1 |=
                vs_main_inventory.blades[combiningBladeIds[i] - 1].assembledWeaponIndex;
        }

        if (var_s1 == 0) {
            var_a0_2 =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_attachmentConfirm];
        } else {
            var_a0_2 =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_cancelCombineConfirm];
        }

        vs_mainmenu_setInformationMessage(var_a0_2);

        state = 5;
        break;

    case 5:
        temp_v0_2 = confirmCombine(0);

        if (temp_v0_2 == 0) {
            break;
        }

        switch (temp_v0_2) {
        case 1:
            vs_main_playSfxDefault(0x7E, 0x18);
            vs_mainMenu_initInformationBox();
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            vs_mainMenu_menuItemFlyoutLeft(0);

            for (i = 0; i < 2; ++i) {

                blade = &vs_main_inventory.blades[combiningBladeIds[i] - 1];
                var_s1 = blade->assembledWeaponIndex;

                if (var_s1 != 0) {
                    if (vs_main_inventory.weapons[var_s1 - 1].isEquipped != 0) {
                        vs_mainMenu_unequipWeapon();
                        state = 6;
                    }
                    disassembleWeapon(var_s1 - 1);
                }

                vs_mainMenu_initItem(itemCategoryBlade, combiningBladeIds[i]);
            }

            itemId = combiningBladeIds[0];
            blade = &vs_main_inventory.blades[itemId - 1];

            vs_battle_copyAligned(blade, &bladeBuf, sizeof *blade);

            blade->index = itemId;

            vs_mainMenu_rebuildInventory(1);

            return state != 6;

        case 2:
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_renderEquipStats(1);

            state = 2;
            break;

        case 3:
            return leaveItemSlotSelection(1);
        }
        break;

    case 6:
        if (loadObject(0) == 0) {
            return menuSelectionCancel;
        }
        break;
    }

    return 0;
}

/**
 * Populates stat display from a shield.
 */
static void setShieldUi(vs_InventoryShield* shield)
{
    int i;
    vs_InventoryArmor* base = &shield->base;

    vs_mainMenu_resetStats();

    for (i = 0; i < 16; ++i) {
        vs_mainMenu_equipmentStats[i] = base->classes[i & 7];
        vs_mainMenu_equipmentStats[16 + i] = base->affinities[i & 7];
    }

    for (i = 0; i < 4; ++i) {
        vs_mainMenu_equipmentStats[32 + i] = base->damageTypeValues[i];
    }

    vs_mainMenu_setDpPp(base->currentDp, base->maxDp, 0, 0);
    vs_mainMenu_setStrIntAgi(base->strength, base->intelligence, base->agility, 1);
    vs_mainMenu_strIntAgi[4] = base->strength;
    vs_mainMenu_strIntAgi[5] = base->intelligence;
    vs_mainMenu_strIntAgi[6] = base->agility;
    vs_mainMenu_equipmentSubtype = 8;
}

static vs_InventoryArmor* combineShields(
    vs_InventoryArmor*, vs_InventoryArmor*, vs_InventoryArmor*, void*);

static vs_InventoryShield shieldBuf;
static u_char itemsToCombine[16];

/**
 * Rebuilds the shield combination preview and displays the selected item's
 * statistics.
 * @param arg0 One-based selected component (one/two), three for the combined
 *             preview, or zero to clear the preview.
 */
static void initCombineShields(int arg0)
{
    u_int temp_v1;
    vs_InventoryShield* shield;

    int first = itemsToCombine[0];
    int second = itemsToCombine[1];

    int var_s2 = first > 0;

    if (second != 0) {
        var_s2 += 2;
    }

    switch (var_s2) {
    case 0:
        vs_battle_rMemzero(&shieldBuf, sizeof shieldBuf);
        break;

    case 1:
    case 2:
        vs_battle_copyAligned(
            &shieldBuf, &vs_main_inventory.shields[first + second - 1], sizeof shieldBuf);
        break;

    case 3:
        vs_battle_rMemzero(&shieldBuf, sizeof shieldBuf);
        combineShields(&vs_main_inventory.shields[first - 1].base,
            &vs_main_inventory.shields[second - 1].base, &shieldBuf.base, sydDataBuf);
        break;
    }

    shield = &shieldBuf;
    shield->isEquipped = 0;

    vs_mainMenu_resetStats();

    temp_v1 = arg0 - 1;

    if (temp_v1 > 1) {
        if (shield->base.id != 0) {
            setShieldUi(shield);
        }
    } else if (var_s2 & arg0) {
        setShieldUi(&vs_main_inventory.shields[itemsToCombine[temp_v1] - 1]);
    }
}

/**
 * Builds a shield list row while temporarily hiding its installed gems.
 */
static void initShield(
    vs_InventoryShield* shield, char const** menuText, int* rowTypes, char* stringBuf)
{
    int gems = *(int*)shield->gems;
    *(int*)shield->gems = 0;

    vs_mainMenu_setShieldRowFromInventory(shield, menuText, rowTypes, stringBuf);

    *(int*)shield->gems = gems;
}

/**
 * Lists shields eligible to fill a selected slot in a shield combination.
 * @param arg0 Nonzero initializes the selector with slot 1 or 2; zero polls it.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based shield index.
 */
static int selectShields(int arg0)
{
    static int D_8010BC68;
    static char state;
    static char D_8010BC6D;

    char const** menuText;
    int rowType;
    int i;
    void* stringBuf;
    int itemId;
    vs_InventoryShield* shield;

    shield = NULL;

    if (arg0 != 0) {

        D_8010BC6D = arg0;

        initMenuHeader(arg0 + menuItemsLevel1);
        state = 0;
        return 0;
    }

    itemId = itemsToCombine[D_8010BC6D - 1];

    if (itemId != 0) {
        shield = &vs_main_inventory.shields[itemId - 1];
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {

            stringBuf = vs_main_allocHeapR(0x3CC);

            menuText = stringBuf + 0x384;

            if (shield == NULL) {
                menuText[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_shield];
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectShield];
                *vs_battle_rowTypeBuf = 1;
            } else {
                initShield(shield, menuText, vs_battle_rowTypeBuf, stringBuf);
            }

            availableItems[0] = itemId;
            rowType = 1;

            for (i = 0; i < 8; ++i) {

                itemId = vs_main_inventoryIndices.shields[i];

                if ((itemId != 0) && (itemId != itemsToCombine[0])
                    && (itemId != itemsToCombine[1])) {

                    shield = &vs_main_inventory.shields[itemId - 1];

                    initShield(shield, menuText + rowType * 2,
                        &vs_battle_rowTypeBuf[rowType], stringBuf + rowType * 0x60);

                    if (!((workshopMaterials[currentWorkshop] >> shield->base.material)
                            & 1)) {
                        menuText[rowType * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                            [VS_MENU12_BIN_OFFSET_invalidShieldMaterial];
                        vs_battle_rowTypeBuf[rowType] |= 1;
                    }

                    if (shield->isEquipped != 0) {
                        vs_battle_rowTypeBuf[rowType] |= 0xCA00;
                    }

                    availableItems[rowType] = itemId;
                    ++rowType;
                }
            }

            populateItemsList(rowType, menuText, vs_battle_rowTypeBuf);
            vs_main_freeHeapR(stringBuf);

            state = 1;
        }
        break;

    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];

        if (itemId != 0) {
            setShieldUi(&vs_main_inventory.shields[itemId - 1]);
        } else {
            vs_mainMenu_resetStats();
        }

        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);

        D_8010BC68 = getSelectedRow() + 1;

        if (D_8010BC68 != 0) {

            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            if (D_8010BC68 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (D_8010BC68 > 0) {
                D_8010BC68 = availableItems[D_8010BC68 - 1];
            }
            state = 2;
        }
        break;

    case 2:
        if (vs_mainmenu_ready() != 0) {
            return D_8010BC68;
        }
        break;
    }

    return 0;
}

/**
 * Sets a shield row's icon, material, and equipped state indicator.
 */
static void setShieldMenuItem(vs_MenuItem* menuItem, vs_InventoryShield* shield)
{
    menuItem->rowIcon = 15;
    menuItem->material = shield->base.material;
    menuItem->outsetIcon = shield->isEquipped != 0;
}

/**
 * Runs the shield combination flow.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, -1 while waiting for the result object load,
 *         -2 when returning to battle, or a nonzero completion result.
 */
static int combineShieldMenu(int arg0)
{
    static char D_8010BB75 = 0;

    static char state;
    static char D_8010BC6F;
    static char D_8010BC70;

    char const* menuText[2];
    int rowType;
    int itemId_3;
    int var_a0;
    int var_s1;
    int i;
    u_short* var_a0_2;
    int temp_s1;
    int temp_s2;
    int temp_v1_2;
    vs_InventoryShield* shield1;
    vs_InventoryShield* shield0;
    vs_MenuItem* temp_v0;

    if (arg0 != 0) {

        pushSelectionHistory(5);

        *(u_short*)itemsToCombine = 0;

        initCombineShields(0);

        D_8010BC6F = 1;
        state = 0;
        return 0;
    }

    var_s1 = 0;

    if (itemsToCombine[0] != 0) {
        var_s1 = itemsToCombine[1] > 0;
    }

    D_8010BC70 += 0x10;

    if (state != 2) {
        D_8010BC70 = 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() == 0) {
            break;
        }
        initMenuItem(VS_MENU12_BIN_OFFSET_combineShield, 0x1B);
        // Fallthrough

    case 1:
        temp_s1 = shieldBuf.base.id;
        temp_v0 = initItemRow(1, temp_s1);

        if (temp_s1 != 0) {
            setShieldMenuItem(temp_v0, &shieldBuf);
        }

        for (i = 0; i < 2; ++i) {

            temp_s1 = itemsToCombine[i];

            if (temp_s1 != 0) {
                shield0 = &vs_main_inventory.shields[temp_s1 - 1];
            }

            temp_v0 = vs_battle_setMenuItem(i + menuItemsLevel1 + 1, 0x14E,
                menuTopY + (i + 1) * menuRowHeight, 0x97, menuItemBgBlue,
                (temp_s1 == 0 ? (char const*)&vs_mainMenu_menu12Text
                                    [VS_MENU12_BIN_OFFSET_shield]
                              : vs_mainMenu_itemNames[shield0->base.id]));
            temp_v0->state = menuItemStateSlideRightEdge;
            temp_v0->targetPosition = 0xA9;

            if (temp_s1 == 0) {
                temp_v0->fontColor = 1;
            } else {
                setShieldMenuItem(temp_v0, shield0);
            }
        }

        state = 2;
        break;

    case 2:
        if (vs_mainmenu_ready() != 0) {
            if (!(vs_main_buttonsPressed.all & PADRup)) {

                if (var_s1 != 0) {
                    drawOk(2, D_8010BC70);
                }

                if (vs_main_buttonsPressed.all & PADRdown) {

                    temp_s2 = popSelectionHistory(5);

                    if (temp_s2 != 0) {

                        vs_battle_playMenuLeaveSfx();

                        D_8010BC6F = temp_s2;
                        itemsToCombine[temp_s2 - 1] = 0;

                        initCombineShields(temp_s2);
                        temp_v0 = vs_battle_setMenuItem(temp_s2 + menuItemsLevel1, 0xA9,
                            menuTopY + temp_s2 * menuRowHeight, 0x97, menuItemBgBlue,
                            (char*)(vs_mainMenu_menu12Text + 0x439));

                        temp_v0->highlighted = 1;
                        temp_v0->fontColor = 1;
                        var_s1 = shieldBuf.base.id;
                        temp_v0 = setItemRow(1, var_s1);

                        if (var_s1 != 0) {
                            setShieldMenuItem(temp_v0, &shieldBuf);
                            return 0;
                        }

                        break;
                    }

                    return leaveItemSlotSelection(1);
                }

                if ((vs_main_buttonsPressed.all & PADstart) && (var_s1 != 0)) {
                    vs_battle_playMenuSelectSfx();
                    vs_battle_getMenuItem(D_8010BC6F + menuItemsLevel1)->highlighted = 0;

                    D_8010BC6F = 3;
                    state = 4;

                    initCombineShields(3);
                    return 0;
                }

                temp_s2 = D_8010BC6F;

                if (vs_main_buttonsPressed.all & PADRright) {

                    if (temp_s2 == 0) {
                        vs_battle_playInvalidSfx();
                    } else {

                        vs_battle_playMenuSelectSfx();

                        if (temp_s2 == 3) {
                            state = 4;
                        } else {
                            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                            selectShields(temp_s2);
                            state = 3;
                        }

                        break;
                    }
                }

                if (vs_main_buttonRepeat & PADLup) {
                    if (temp_s2 == 0) {
                        temp_s2 = var_s1 + 2;
                    } else {
                        --temp_s2;
                    }
                }

                if (vs_main_buttonRepeat & PADLdown) {
                    if (temp_s2 == (var_s1 + 2)) {
                        temp_s2 = 0;
                    } else {
                        ++temp_s2;
                    }
                }

                if (temp_s2 != D_8010BC6F) {
                    vs_battle_playMenuChangeSfx();

                    D_8010BC6F = temp_s2;

                    initCombineShields(D_8010BC6F);
                }

                vs_battle_rowTypeBuf[0] = shieldBuf.base.id < 1;

                for (var_s1 = 1; var_s1 < 3; ++var_s1) {
                    vs_battle_getMenuItem(var_s1 + menuItemsLevel1)->highlighted =
                        var_s1 == D_8010BC6F;
                    vs_battle_rowTypeBuf[var_s1] = itemsToCombine[var_s1 - 1] == 0;
                }

                vs_battle_rowTypeBuf[3] = 1;

                vs_mainMenu_printInformation(temp_s2, 0x10);

                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectShield];

                switch (temp_s2) {
                case 0:
                    if (shieldBuf.base.id != 0) {
                        initShield(&shieldBuf, menuText, &rowType, vs_battle_stringBuf);
                    }
                    break;

                case 1:
                case 2:
                    var_s1 = itemsToCombine[temp_s2 - 1];

                    if (var_s1 != 0) {

                        shield1 = &vs_main_inventory.shields[var_s1 - 1];
                        var_s1 = *(int*)shield1->gems;
                        *(int*)shield1->gems = 0;

                        initShield(shield1, menuText, &rowType, vs_battle_stringBuf);

                        *(int*)shield1->gems = var_s1;
                    }
                    break;

                case 3:
                    menuText[1] = (char*)(vs_mainMenu_menu12Text + 0x39E);
                    break;
                }

                vs_mainmenu_setInformationMessage((char*)menuText[1]);

                var_s1 = (((temp_s2 * 0x10) + 0xA) << 0x10) | 0x9B;

                if (temp_s2 == 0) {
                    var_s1 -= 0xE;
                }

                if (temp_s2 == 3) {
                    var_s1 += 0xFFFC0000;
                }

                D_8010BB75 = vs_mainMenu_renderCursor(D_8010BB75, var_s1);
                break;
            }

            return leaveItemSlotSelection(1);
        }

        D_8010BC70 = 0;
        break;

    case 3:
        temp_s2 = selectShields(0);

        if (temp_s2 == 0) {
            break;
        }

        if (temp_s2 != menuSelectionQuit) {
            if (temp_s2 > 0) {
                var_s1 = D_8010BC6F - 1;
                if (temp_s2 == itemsToCombine[D_8010BC6F - 1]) {
                    itemsToCombine[D_8010BC6F - 1] = 0;
                    popSelectionHistory(var_s1);
                } else {
                    itemsToCombine[D_8010BC6F - 1] = temp_s2;
                    pushSelectionHistory(var_s1);
                    D_8010BC6F = (D_8010BC6F + 1);
                    if (var_s1 == 1) {
                        if (itemsToCombine[0] == 0) {
                            D_8010BC6F = var_s1;
                        }
                    }
                }
                initCombineShields(D_8010BC6F);
            }
            state = 1;
            break;
        }
        return leaveItemSlotSelection(1);

    case 4:
        vs_mainMenu_renderEquipStats(2);
        confirmCombine(2);

        var_s1 = 0;

        for (i = 0; i < 2; ++i) {

            shield0 = &vs_main_inventory.shields[itemsToCombine[i] - 1];
            temp_v1_2 = shield0->base.gemSlots;
            var_s1 |= shield0->isEquipped;

            for (var_a0 = 0; var_a0 < temp_v1_2; ++var_a0) {
                var_s1 |= shield0->gems[var_a0];
            }
        }

        if (var_s1 == 0) {
            var_a0_2 = vs_mainMenu_menu12Text + 0x42B;
        } else {
            var_a0_2 = vs_mainMenu_menu12Text + 0x4A7;
        }

        vs_mainmenu_setInformationMessage((char*)var_a0_2);

        state = 5;
        break;

    case 5:
        temp_s2 = confirmCombine(0);

        if (temp_s2 == 0) {
            break;
        }

        switch (temp_s2) {
        case 1:
            vs_main_playSfxDefault(0x7E, 0x18);
            vs_mainMenu_initInformationBox();
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            vs_mainMenu_menuItemFlyoutLeft(0);

            for (i = 0; i < 2; ++i) {

                temp_s1 = itemsToCombine[i];
                itemId_3 = temp_s1 - 1;

                if (vs_main_inventory.shields[itemId_3].isEquipped != 0) {
                    vs_mainMenu_unequipShield();
                    state = 6;
                }

                disassembleShield(itemId_3);
                vs_mainMenu_initItem(itemCategoryShield, temp_s1);
            }

            temp_s2 = itemsToCombine[0];
            shield1 = &vs_main_inventory.shields[temp_s2 - 1];

            vs_battle_copyAligned(shield1, &shieldBuf, 0x30);

            shield1->index = temp_s2;

            vs_mainMenu_rebuildInventory(3);

            return state != 6;

        case 2:
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_renderEquipStats(1);

            state = temp_s2;
            break;

        case 3:
            return leaveItemSlotSelection(1);
        }
        break;

    case 6:
        if (loadObject(1) == 0) {
            return menuSelectionCancel;
        }
        break;
    }

    return 0;
}

static vs_InventoryArmor* combineArmor(
    vs_InventoryArmor*, vs_InventoryArmor*, vs_InventoryArmor*, void*);

static vs_InventoryArmor armorBuf;
static char combiningArmorIds[2];

/**
 * Rebuilds the armor combination preview and displays the selected item's
 * statistics.
 * @param arg0 One-based selected component (one/two), three for the combined
 *             preview, or zero to clear the preview.
 */
static void initCombineArmor(int arg0)
{
    int var_a0;
    u_int temp_v1;
    vs_InventoryArmor* armor;

    int i = combiningArmorIds[0];
    int temp_s3 = combiningArmorIds[1];
    int var_s2 = i != 0;

    if (temp_s3 != 0) {
        var_s2 += 2;
    }

    switch (var_s2) {
    case 0:
        vs_battle_rMemzero(&armorBuf, sizeof armorBuf);
        break;

    case 1:
    case 2:
        vs_battle_copyAligned(
            &armorBuf, &vs_main_inventory.armor[i + temp_s3 - 1], sizeof armorBuf);
        break;

    case 3:
        vs_battle_rMemzero(&armorBuf, sizeof armorBuf);
        combineArmor(&vs_main_inventory.armor[i - 1],
            &vs_main_inventory.armor[temp_s3 - 1], &armorBuf, sydDataBuf);
        break;
    }

    armor = &armorBuf;
    armor->limb = 0;

    vs_mainMenu_resetStats();

    temp_v1 = arg0 - 1;

    if (temp_v1 >= 2) {
        if (armorBuf.id != 0) {

            for (i = 0; i < 16; ++i) {
                vs_mainMenu_equipmentStats[i] = armor->classes[i & 7];
                vs_mainMenu_equipmentStats[16 + i] = armor->affinities[i & 7];
            }

            for (i = 0; i < 4; ++i) {
                vs_mainMenu_equipmentStats[32 + i] = armor->damageTypeValues[i];
                var_a0 += 2;
            }

            vs_mainMenu_setDpPp(armor->currentDp, armor->maxDp, 0, 0);
            vs_mainMenu_setStrIntAgi(
                armor->strength, armor->intelligence, armor->agility, 1);

            vs_mainMenu_equipmentSubtype = 0x10;
            vs_mainMenu_strIntAgi[4] = armor->strength;
            vs_mainMenu_strIntAgi[5] = armor->intelligence;
            vs_mainMenu_strIntAgi[6] = armor->agility;
        }
    } else if (var_s2 & arg0) {
        vs_mainMenu_setStatsFromArmor(combiningArmorIds[temp_v1]);
    }
}

/**
 * Lists armor eligible to fill a selected slot in an armor combination.
 * @param arg0 Nonzero initializes the selector with slot 1 or 2; zero polls it.
 * @return Zero while pending, -2 when cancelled to battle, or the selected
 *         one-based armor index.
 */
static int initArmor(int arg0)
{
    static int D_8010BC74;
    static char D_8010BC78;
    static char D_8010BC79;

    char const** sp10;
    int var_s4;
    int i;
    char* temp_v0;
    int itemId;
    int s0_2;
    vs_InventoryArmor* var_s2;

    var_s2 = NULL;
    if (arg0 != 0) {
        D_8010BC79 = arg0;
        initMenuHeader(arg0 + menuItemsLevel1);
        D_8010BC78 = 0;
        return 0;
    }

    itemId = combiningArmorIds[D_8010BC79 - 1];
    if (itemId != 0) {
        var_s2 = &vs_main_inventory.armor[itemId - 1];
    }

    switch (D_8010BC78) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            s0_2 = itemId;
            temp_v0 = vs_main_allocHeapR(0x72CU);
            sp10 = (char const**)(temp_v0 + 0x6A4);
            if (var_s2 == NULL) {
                sp10[0] = (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_armor];
                sp10[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectArmor];
                *vs_battle_rowTypeBuf = 1;
            } else {
                vs_mainMenu_setArmorRowFromInventory(
                    var_s2, sp10, vs_battle_rowTypeBuf, temp_v0);
            }

            *availableItems = s0_2;
            var_s4 = 1;

            for (i = 0; i < 16; ++i) {
                itemId = vs_main_inventoryIndices.armor[i];
                if ((itemId != 0) && (itemId != combiningArmorIds[0])
                    && (itemId != combiningArmorIds[1])) {
                    var_s2 = &vs_main_inventory.armor[itemId - 1];
                    if (var_s2->category != 7) {
                        vs_mainMenu_setArmorRowFromInventory(var_s2, sp10 + var_s4 * 2,
                            &vs_battle_rowTypeBuf[var_s4], temp_v0 + var_s4 * 0x60);
                        if (!((workshopMaterials[currentWorkshop] >> var_s2->material)
                                & 1)) {
                            sp10[var_s4 * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                                [VS_MENU12_BIN_OFFSET_invalidArmorMaterial];
                            vs_battle_rowTypeBuf[var_s4] |= 1;
                        }
                        if (var_s2->limb != 0) {
                            vs_battle_rowTypeBuf[var_s4] |= 0xCA00;
                        }
                        availableItems[var_s4] = itemId;
                        ++var_s4;
                    }
                }
            }
            populateItemsList(var_s4, sp10, vs_battle_rowTypeBuf);
            vs_main_freeHeapR(temp_v0);
            D_8010BC78 = 1;
        }
        break;
    case 1:
        itemId = availableItems[itemsListWindow + itemsListSelection];
        if (itemId != 0) {
            vs_mainMenu_setStatsFromArmor(itemId);
        } else {
            vs_mainMenu_resetStats();
        }
        vs_mainMenu_printInformation(
            itemsListSelection + itemsListWindow, itemsListState);
        navigateItemsList(2);
        D_8010BC74 = getSelectedRow() + 1;
        if (D_8010BC74 != 0) {
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            if (D_8010BC74 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            if (D_8010BC74 > 0) {
                D_8010BC74 = availableItems[D_8010BC74 - 1];
            }
            D_8010BC78 = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return D_8010BC74;
        }
        break;
    }
    return 0;
}

/**
 * Sets an armor row's category icon, material, and equipped-state indicator.
 */
static void setArmorMenuItem(vs_MenuItem* menuItem, vs_InventoryArmor* armor)
{
    menuItem->rowIcon = armor->category + 14;
    menuItem->material = armor->material;
    menuItem->outsetIcon = armor->limb != 0;
}

/**
 * Runs the armor combination flow.
 * @param arg0 Nonzero initializes the screen; zero advances it.
 * @return Zero while active, -1 while waiting for the result object load,
 *         -2 when returning to battle, or a nonzero completion result.
 */
static int combineArmorMenu(int arg0)
{
    static char D_8010BB76 = 0;

    static char state;
    static char D_8010BC7B;
    static char D_8010BC7C;

    char const* menuText[2];
    int rowType;
    int itemId;
    int temp_v0_6;
    int i;
    int var_s1;
    char* var_a0_2;
    int i_2;
    vs_InventoryArmor* armor;
    vs_MenuItem* temp_a0;
    vs_MenuItem* temp_v0;

    if (arg0 != 0) {
        pushSelectionHistory(5);
        *(u_short*)combiningArmorIds = 0;
        initCombineArmor(0);
        D_8010BC7B = 1;
        state = 0;
        return 0;
    }

    var_s1 = 0;
    if (combiningArmorIds[0] != 0) {
        var_s1 = combiningArmorIds[1] > 0;
    }

    D_8010BC7C += 16;

    if (state != 2) {
        D_8010BC7C = 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() == 0) {
            break;
        }
        initMenuItem(VS_MENU12_BIN_OFFSET_combineArmor, 0x1C);
        // Fallthrough
    case 1:
        var_s1 = armorBuf.id;
        temp_a0 = initItemRow(2, var_s1);
        if (var_s1 != 0) {
            setArmorMenuItem(temp_a0, &armorBuf);
        }

        for (i = 0; i < 2; ++i) {
            var_s1 = combiningArmorIds[i];
            if (var_s1 != 0) {
                armor = &vs_main_inventory.armor[var_s1 - 1];
            }
            temp_v0 = vs_battle_setMenuItem(i + menuItemsLevel1 + 1, 334,
                menuTopY + (i + 1) * menuRowHeight, 151, menuItemBgBlue,
                var_s1 == 0
                    ? (char const*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_armor]
                    : vs_mainMenu_itemNames[armor->id]);
            temp_v0->state = menuItemStateSlideRightEdge;
            temp_v0->targetPosition = 169;

            if (var_s1 == 0) {
                temp_v0->fontColor = 1;
            } else {
                setArmorMenuItem(temp_v0, armor);
            }
        }

        state = 2;
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            if (!(vs_main_buttonsPressed.all & PADRup)) {
                if (var_s1 != 0) {
                    drawOk(2, D_8010BC7C);
                }
                if (vs_main_buttonsPressed.all & PADRdown) {
                    int temp_v0_2 = popSelectionHistory(5);
                    if (temp_v0_2 != 0) {
                        vs_battle_playMenuLeaveSfx();
                        D_8010BC7B = temp_v0_2;
                        combiningArmorIds[temp_v0_2 - 1] = 0;
                        initCombineArmor(temp_v0_2);
                        temp_v0 = vs_battle_setMenuItem(temp_v0_2 + menuItemsLevel1, 169,
                            menuTopY + temp_v0_2 * menuRowHeight, 151, menuItemBgBlue,
                            (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_armor]);
                        temp_v0->highlighted = 1;
                        temp_v0->fontColor = 1;
                        var_s1 = armorBuf.id;
                        temp_a0 = setItemRow(2, var_s1);
                        if (var_s1 != 0) {
                            setArmorMenuItem(temp_a0, &armorBuf);
                        }
                        break;
                    }
                    return leaveItemSlotSelection(1);
                }
                if (vs_main_buttonsPressed.all & PADstart) {
                    if (var_s1 != 0) {
                        vs_battle_playMenuSelectSfx();
                        vs_battle_getMenuItem(D_8010BC7B + menuItemsLevel1)->highlighted =
                            0;
                        D_8010BC7B = 3;
                        state = 4;
                        initCombineArmor(3);
                        return 0;
                    }
                }
                i_2 = D_8010BC7B;
                if (vs_main_buttonsPressed.all & PADRright) {
                    if (i_2 == 0) {
                        vs_battle_playInvalidSfx();
                    } else {
                        vs_battle_playMenuSelectSfx();
                        if (i_2 == 3) {
                            state = 4;
                        } else {
                            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                            initArmor(i_2);
                            state = 3;
                        }
                        break;
                    }
                }
                if (vs_main_buttonRepeat & PADLup) {
                    if (i_2 == 0) {
                        i_2 = var_s1 + 2;
                    } else {
                        --i_2;
                    }
                }
                if (vs_main_buttonRepeat & PADLdown) {
                    if (i_2 == (var_s1 + 2)) {
                        i_2 = 0;
                    } else {
                        ++i_2;
                    }
                }

                if (i_2 != D_8010BC7B) {
                    vs_battle_playMenuChangeSfx();
                    D_8010BC7B = i_2;
                    initCombineArmor(D_8010BC7B);
                }
                vs_battle_rowTypeBuf[0] = armorBuf.id < 1;

                for (var_s1 = 1; var_s1 < 3; ++var_s1) {
                    vs_battle_getMenuItem(var_s1 + menuItemsLevel1)->highlighted =
                        var_s1 == D_8010BC7B;
                    vs_battle_rowTypeBuf[var_s1] = combiningArmorIds[var_s1 - 1] == 0;
                }

                vs_battle_rowTypeBuf[3] = 1;
                vs_mainMenu_printInformation(i_2, 16);
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_selectArmor];
                switch (i_2) {
                case 0:
                    if (armorBuf.id != 0) {
                        vs_mainMenu_setArmorRowFromInventory(
                            &armorBuf, menuText, &rowType, vs_battle_stringBuf);
                    }
                    break;
                case 1:
                case 2:
                    var_s1 = combiningArmorIds[i_2 - 1];
                    if (var_s1 != 0) {
                        vs_mainMenu_setArmorRowFromInventory(
                            &vs_main_inventory.armor[var_s1 - 1], menuText, &rowType,
                            vs_battle_stringBuf);
                    }
                    break;
                case 3:
                    menuText[1] =
                        (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_pressOk];
                    break;
                }
                vs_mainmenu_setInformationMessage((char*)menuText[1]);
                var_s1 = (((i_2 * 16) + 10) << 0x10) | 0x9B;
                if (i_2 == 0) {
                    var_s1 -= 14;
                }
                if (i_2 == 3) {
                    var_s1 += 0xFFFC0000;
                }
                D_8010BB76 = vs_mainMenu_renderCursor(D_8010BB76, var_s1);
                break;
            }
            return leaveItemSlotSelection(1);
        }
        D_8010BC7C = 0;
        break;
    case 3:
        itemId = initArmor(0);
        if (itemId == 0) {
            break;
        }
        if (itemId == menuSelectionQuit) {
            return leaveItemSlotSelection(1);
        }
        if (itemId > 0) {
            var_s1 = D_8010BC7B - 1;
            if (itemId == combiningArmorIds[D_8010BC7B - 1]) {
                combiningArmorIds[D_8010BC7B - 1] = 0;
                popSelectionHistory(var_s1);
            } else {
                combiningArmorIds[D_8010BC7B - 1] = itemId;
                pushSelectionHistory(var_s1);
                D_8010BC7B = (D_8010BC7B + 1);
                if (var_s1 == 1) {
                    if (combiningArmorIds[0] == 0) {
                        D_8010BC7B = var_s1;
                    }
                }
            }
            initCombineArmor(D_8010BC7B);
        }
        state = 1;
        break;
    case 4:
        vs_mainMenu_renderEquipStats(2);
        confirmCombine(2);

        var_s1 = 0;

        for (i = 0; i < 2; ++i) {
            var_s1 |= vs_main_inventory.armor[combiningArmorIds[i] - 1].limb;
        }
        if (var_s1 == 0) {
            var_a0_2 =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_attachmentConfirm];
        } else {
            var_a0_2 =
                (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_cancelCombineConfirm];
        }
        vs_mainmenu_setInformationMessage(var_a0_2);
        state = 5;
        break;
    case 5:
        temp_v0_6 = confirmCombine(0);

        if (temp_v0_6 == 0) {
            break;
        }

        switch (temp_v0_6) {
        case 1:
            vs_main_playSfxDefault(0x7E, 0x18);

            vs_mainMenu_initInformationBox();
            vs_mainMenu_drawClassAffinityType(-1);
            vs_mainMenu_renderDpPpBars(4);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            vs_mainMenu_menuItemFlyoutLeft(0);
            for (i = 0; i < 2; ++i) {
                armor = &vs_main_inventory.armor[combiningArmorIds[i] - 1];
                var_s1 = armor->limb;
                if (var_s1 != 0) {
                    vs_battle_equipArmor(var_s1 - 1, NULL);
                    armor->limb = 0;
                }
                vs_mainMenu_initItem(itemCategoryArmor, combiningArmorIds[i]);
            }
            itemId = combiningArmorIds[0];
            armor = &vs_main_inventory.armor[itemId - 1];
            vs_battle_copyAligned(armor, &armorBuf, sizeof *armor);
            armor->index = itemId;
            vs_mainMenu_rebuildInventory(4);
            return 1;
        case 2:
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_renderEquipStats(1);
            state = temp_v0_6;
            break;
        case 3:
            return leaveItemSlotSelection(1);
        }
        break;
    }
    return 0;
}

/**
 * Counts inventory items available to the corresponding combination screen.
 * @param arg0 Zero for blades, one for shields, or two for armor.
 */
static int countItems(int category)
{
    int i;

    vs_InventoryArmor* armor = vs_main_inventory.armor;
    int count = 0;

    if (category == 2) {
        for (i = 0; i < 16; ++i, ++armor) {
            int var_v1 = 0;
            if (armor->id != 0) {
                var_v1 = armor->category != 7;
            }
            count += var_v1;
        }
    } else {
        count = vs_mainMenu_getItemCount((category * 2) | 1, NULL);
    }
    return count;
}

/**
 * Presents the blade/shield/armor combination choice and dispatches the
 * selected combination flow.
 * @param arg0 Nonzero initializes the top-level menu; zero advances it.
 * @return Positive values indicate completion, negative cancellation, zero otherwise.
 */
static int combineTopMenu(int arg0)
{
    static int (*combineMenus[])(
        int) = { combineBladeMenu, combineShieldMenu, combineArmorMenu };

    static char state;
    static char forceNoCursorMemory;

    char const* text[6];
    int selectedRow;
    int i;
    int temp_s1;

    if (arg0 != 0) {
        forceNoCursorMemory = 1;
        vs_mainMenu_enterSubmenu(5, 1);
        state = 0;
        return 0;
    }

    switch (state) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            for (i = 0; i < 3; ++i) {
                int count = countItems(i);
                text[i * 2] = (char*)&vs_mainMenu_menu12Text
                    [vs_mainMenu_menu12Text[i + VS_MENU12_BIN_INDEX_blade]];
                text[i * 2 + 1] =
                    count < 2
                        ? (char const*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                                  [VS_MENU12_BIN_INDEX_noItems - (count * 4)]]
                        : (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                                  [i + VS_MENU12_BIN_INDEX_combineBlades]];
                vs_battle_rowTypeBuf[i] = count < 2;
            }

            temp_s1 = vs_main_settings.cursorMemory;
            if (forceNoCursorMemory == 0) {
                vs_main_settings.cursorMemory = 1;
            }
            forceNoCursorMemory = 0;
            vs_mainmenu_setMenuRows(
                3, menuRowInfo(vsSubmenuCombineTop, 2, 0), text, vs_battle_rowTypeBuf);
            vs_main_settings.cursorMemory = temp_s1;
            state = 1;
        }
        break;
    case 1:
        vs_mainMenu_printInformation(
            vs_mainMenu_getConfirmedRow(), vs_mainMenu_itemsListRow);
        selectedRow = vs_mainmenu_getSelectedRow();
        i = selectedRow + 1;
        if (i != 0) {
            if (i < 0) {
                vs_mainMenu_clearMenuExcept(0);
                return i;
            }
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            combineMenus[selectedRow](1);
            loadSyd(i);
            state = selectedRow + 2;
        }
        break;
    case 2:
    case 3:
    case 4:
        if (loadSyd(0) != 0) {
            i = combineMenus[state - 2](0);
            if (i != 0) {
                vs_main_freeHeapR(sydDataBuf);
                sydDataBuf = NULL;
                if (i == menuSelectionCancel) {
                    state = 5;
                    break;
                }
                return i;
            }
        }
        break;
    case 5:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_initInformationBox();
            setMenuTitle(0, VS_MENU12_BIN_OFFSET_setup);
            setMenuTitle(15, VS_MENU12_BIN_OFFSET_combine);
            state = 0U;
        }
        break;
    }
    return 0;
}

/**
 * Processes the setup menu.
 * @param state Pointer to the menu state; updated on each call.
 * @return Always zero; menu completion and transitions are communicated through
 *         state and global menu state.
 */
int vs_menuC_exec(u_char* state)
{
    static char D_8010BC7F;

    char const* menuText[12];
    int i;
    int selectedRow;
    vs_MenuItem* menuItem;

    switch (*state) {
    case 0:
        D_8010BC7F = 1;
        // fallthrough
    case 1:

        for (i = 0; i < 7; ++i) {
            vs_mainMenu_rebuildInventory(i);
        }
        vs_mainMenu_setBackgroundRenderPriority(2046, 128);
        menuItem = vs_battle_getMenuItem(0);
        if ((menuItem->state != menuItemStateIdle) || (menuItem->x != 180)) {
            setMenuTitle(0, VS_MENU12_BIN_OFFSET_setup);
        }
        *state = 2;
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            for (i = 0; i < 6; ++i) {
                menuText[i * 2] = (char*)&vs_mainMenu_menu12Text
                    [vs_mainMenu_menu12Text[i * 2 + VS_MENU12_BIN_INDEX_assembleWeapons]];
                menuText[i * 2 + 1] =
                    (char*)&vs_mainMenu_menu12Text[vs_mainMenu_menu12Text
                            [i * 2 + VS_MENU12_BIN_INDEX_assembleWeaponsDesc]];
                vs_battle_rowTypeBuf[i] = 0;
            }

            i = vs_mainMenu_getItemCount(0, 0);
            if (i == 8) {
                menuText[1] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_weaponsFull];
                vs_battle_rowTypeBuf[0] = 1;
            }
            if (i == 0) {
                menuText[7] =
                    (char*)&vs_mainMenu_menu12Text[VS_MENU12_BIN_OFFSET_noWeapons];
                vs_battle_rowTypeBuf[3] = 1;
            }
            currentWorkshop = vs_battle_inWorkshop();
            if (!currentWorkshop) {
                for (i = 3; i != 0;) {
                    if (++i == 6) {
                        i = 0;
                    }
                    menuText[i * 2 + 1] = (char*)&vs_mainMenu_menu12Text
                        [VS_MENU12_BIN_OFFSET_notInWorkshop];
                    vs_battle_rowTypeBuf[i] = 1;
                }
            }
            i = vs_main_settings.cursorMemory;
            if (D_8010BC7F == 0) {
                vs_main_settings.cursorMemory = 1;
            }
            D_8010BC7F = 0;
            vs_mainmenu_setMenuRows(
                6, menuRowInfo(vsSubmenuSetup, 1, 0), menuText, vs_battle_rowTypeBuf);
            vs_main_settings.cursorMemory = i;
            *state = 3;
        }
        break;
    case 3:
        vs_mainMenu_printInformation(
            vs_mainMenu_getConfirmedRow(), vs_mainMenu_itemsListRow);
        selectedRow = vs_mainmenu_getSelectedRow();
        i = selectedRow + 1;
        if (i != 0) {
            if (i < 0) {
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                if (i == menuSelectionQuit) {
                    vs_battle_textBoxes[7].state = 0;
                    *state = 0xB;
                } else {
                    vs_battle_menuState.currentMenu = vs_battle_menuState.returnState;
                    vs_battle_menuState.returnState = 0;
                    vs_battle_menuLockFlags &= ~vsMenuLockScripted;
                    *state = 0;
                }
            } else {
                switch (selectedRow) {
                case 0:
                    assembleMenu(1);
                    *state = 4;
                    break;
                case 1:
                    attachGemsTopMenu(1);
                    *state = 5;
                    break;
                case 2:
                    disassembleTopMenu(1);
                    *state = 6;
                    break;
                case 3:
                    renameWeaponMenu(1);
                    *state = 7;
                    break;
                case 4:
                    repairMenu(1);
                    *state = 8;
                    break;
                case 5:
                    combineTopMenu(1);
                    *state = 9;
                    break;
                }
            }
        }
        break;
    case 4:
        i = assembleMenu(0);
        if (i != 0) {
            if (i != menuSelectionQuit) {
                *state = 0xA;
                if (i == 1) {
                    vs_battle_menuState.currentMenu = vsMenuIdOptions;
                    vs_mainMenu_dismissInformationBox();
                } else {
                    vs_mainMenu_initInformationBox();
                }
            } else {
                *state = 0xB;
            }
        }
        break;
    case 5:
        i = attachGemsTopMenu(0);
        if (i != 0) {
            if (i == menuSelectionQuit) {
                *state = 0xB;
            } else {
                *state = 0xA;
            }
        }
        break;
    case 6:
        i = disassembleTopMenu(0);
        if (i != 0) {
            if (i == menuSelectionQuit) {
                *state = 0xB;
            } else {
                *state = 0xA;
            }
        }
        break;
    case 7:
        i = renameWeaponMenu(0);
        if (i != 0) {
            if (i != menuSelectionQuit) {
                *state = 0xA;
                if (i == 1) {
                    vs_battle_menuState.currentMenu = vsMenuIdOptions;
                }
            } else {
                *state = 0xB;
            }
        }
        break;
    case 8:
        i = repairMenu(0);
        if (i != 0) {
            if (i == menuSelectionQuit) {
                *state = 0xB;
            } else {
                *state = 0xA;
            }
        }
        break;
    case 9:
        i = combineTopMenu(0);
        if (i != 0) {
            if (i == menuSelectionQuit) {
                *state = 0xB;
            } else {
                *state = 0xA;
            }
        }
        break;
    case 10:
        vs_mainMenu_initInformationBox();
        if (vs_mainmenu_ready() != 0) {
            *state = 1;
        }
        break;
    case 11:
        vs_battle_menuState.currentMenu = vs_battle_menuState.returnState;
        vs_battle_menuState.returnState = 1;
        vs_battle_menuLockFlags &= ~vsMenuLockScripted;
        *state = 0;
        break;
    }
    return 0;
}

/**
 * Combines class/affinity values.
 * @param first First six class or seven affinity values.
 * @param second Second six class or seven affinity values.
 * @param result Receives the combined values.
 * @param materialsDifferent Nonzero selects the different-material factors.
 * @param setAffinities Nonzero processes seven affinity values; zero processes
 *                      six class values.
 */
static void setClassAffinities(signed char* first, signed char* second,
    signed char* result, int materialsDifferent, int setAffinities)
{
    static char classFactorLookup[][6] = { { 2, 0, 1, 1, 1, 0 }, { 0, 2, 0, 1, 1, 1 },
        { 1, 0, 2, 0, 1, 1 }, { 1, 1, 0, 2, 0, 1 }, { 1, 1, 1, 0, 2, 0 },
        { 0, 1, 1, 1, 0, 2 } };

    static char affinityFactorLookup[][7] = { { 2, 1, 1, 1, 1, 1, 1 },
        { 1, 2, 1, 0, 1, 1, 1 }, { 1, 1, 2, 1, 0, 1, 1 }, { 1, 0, 1, 2, 1, 1, 1 },
        { 1, 1, 0, 1, 2, 1, 1 }, { 1, 1, 1, 1, 1, 2, 0 }, { 1, 1, 1, 1, 1, 0, 2 } };

    static short sameMaterialStatFactors[] = { 4, 6, 8 };
    static short differentMaterialStatFactors[] = { 3, 5, 7 };

    short statSum;
    short statValue;
    int i;
    int nStats;
    u_int firstMaxStat;
    u_int secondMaxStat;
    signed char firstMaxVal;
    signed char secondMaxVal;
    signed char minStatVal;
    signed char maxStatValue;
    short factorLookup;

    nStats = 6;
    if (setAffinities != 0) {
        nStats = 7;
    }
    secondMaxVal = -128;
    firstMaxVal = -128;
    maxStatValue = -128;
    secondMaxStat = 0;
    firstMaxStat = 0;

    for (i = 0; i < nStats; ++i) {
        if (firstMaxVal < first[i]) {
            firstMaxVal = first[i];
            firstMaxStat = i;
        }
        if (maxStatValue < first[i]) {
            maxStatValue = first[i];
        }
    }

    for (i = 0; i < nStats; ++i) {
        if (secondMaxVal < second[i]) {
            secondMaxVal = second[i];
            secondMaxStat = i;
        }
        if (maxStatValue < second[i]) {
            maxStatValue = second[i];
        }
    }

    minStatVal = 127;

    for (i = 0; i < nStats; ++i) {
        if (first[i] < minStatVal) {
            minStatVal = first[i];
        }
    }

    for (i = 0; i < nStats; ++i) {
        if (second[i] < minStatVal) {
            minStatVal = second[i];
        }
    }

    for (i = 0; i < nStats; ++i) {
        if ((first[i] == maxStatValue) || ((second[i] == maxStatValue))) {
            result[i] = maxStatValue;
        } else if ((first[i] == minStatVal) || (second[i] == minStatVal)) {
            result[i] = minStatVal;
        } else {
            if (setAffinities == 0) {
                factorLookup = classFactorLookup[firstMaxStat][secondMaxStat];
            } else {
                factorLookup = affinityFactorLookup[firstMaxStat][secondMaxStat];
            }
            statSum = first[i] + second[i];
            if (materialsDifferent == 0) {
                statValue = (statSum * sameMaterialStatFactors[factorLookup]) / 10;
            } else {
                statValue =
                    (statSum * *(factorLookup + differentMaterialStatFactors)) / 10;
            }
            if (statValue > 100) {
                statValue = 100;
            } else if (statValue < -100) {
                statValue = -100;
            }
            result[i] = statValue;
        }
    }
}

/**
 * Combines the three attack type values.
 * @param first First type-value array (entries 1 through 3 are used).
 * @param second Second type-value array (entries 1 through 3 are used).
 * @param result Receives the combined type values.
 * @param materialsDifferent Nonzero selects the different-material factors.
 */
static void setTypeValues(
    signed char* first, signed char* second, signed char* result, int materialsDifferent)
{
    static short sameMaterialTypeFactors[] = { 6, 8 };
    static short differentMaterialTypeFactors[] = { 4, 6 };

    short typeValue;
    short typeValueSum;
    int sameMaxType;
    int i;
    u_int firstMaxType;
    u_int secondMaxType;
    signed char firstMaxVal;
    signed char secondMaxVal;

    secondMaxVal = -128;
    firstMaxVal = -128;
    secondMaxType = 1;
    firstMaxType = 1;

    for (i = 1; i < 4; ++i) {
        if (firstMaxVal < first[i]) {
            firstMaxVal = first[i];
            firstMaxType = i;
        }
    }

    for (i = 1; i < 4; ++i) {
        if (secondMaxVal < second[i]) {
            secondMaxVal = second[i];
            secondMaxType = i;
        }
    }

    for (i = 1; i < 4; ++i) {
        sameMaxType = firstMaxType == secondMaxType;
        typeValueSum = first[i] + second[i];
        if (materialsDifferent == 0) {
            typeValue = (typeValueSum * sameMaterialTypeFactors[sameMaxType]) / 10;
        } else {
            typeValue = (typeValueSum * differentMaterialTypeFactors[sameMaxType]) / 10;
        }
        if (typeValue > 100) {
            typeValue = 100;
        } else if (typeValue < -100) {
            typeValue = -100;
        }
        result[i] = typeValue;
    }
}

typedef struct {
    u_long combinationsOffset;
    u_long materialsOffset;
    u_long initDataOffset;
    char data[0];
} Syd;

static char* combinationResults;
static char* materialResults;
static void* bladeCombinationInitData;

/**
 * Produces a blade combination according to the table and two source blades.
 * @param first First source blade.
 * @param second Second source blade.
 * @param result Output blade structure, also returned.
 * @param sydData Loaded blade combination data.
 * @return result.
 */
static vs_InventoryBlade* combineBlades(vs_InventoryBlade* first,
    vs_InventoryBlade* second, vs_InventoryBlade* result, void* sydData)
{
    struct {
        char subId;
        char wepId;
        char category;
        char damageType;
        char costType;
        char cost;
        char cooldown;
        char unk7;
        char strength;
        char intelligence;
        char agility;
        char _;
        vs_Range range;
    }* info;

    combinationResults = sydData + ((Syd*)sydData)->combinationsOffset;
    materialResults = sydData + ((Syd*)sydData)->materialsOffset;
    bladeCombinationInitData = sydData + ((Syd*)sydData)->initDataOffset;

    vs_main_memcpy(result, first, sizeof *result);

    result->material = materialResults[(first->material - 3) * 500 + first->category * 50
                                       + (second->material - 3) * 10 + second->category];
    result->subId = combinationResults[(first->id * 96) + second->id];
    result->id = result->subId;
    info = bladeCombinationInitData + (result->id * 16);
    result->wepId = info->wepId;
    result->category = info->category;
    result->cost = info->cost;
    result->damageType = info->damageType & 3;
    result->costType = info->costType & 7;
    result->cooldown = info->cooldown;
    result->range = info->range;
    result->strength =
        info->strength + vs_main_materialModifiers[result->material].strength;
    result->intelligence =
        info->intelligence + vs_main_materialModifiers[result->material].intelligence;
    result->agility = info->agility + vs_main_materialModifiers[result->material].agility;
    result->maxDp = result->currentDp = (first->maxDp + second->maxDp) >> 1;
    result->maxPp = (first->maxPp + second->maxPp) >> 1;
    result->currentPp = (first->currentPp + second->currentPp) >> 1;

    if (first->material == second->material) {
        setClassAffinities(first->classes, second->classes, result->classes, 0, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 0, 1);
    } else {
        setClassAffinities(first->classes, second->classes, result->classes, 1, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 1, 1);
    }
    return result;
}

typedef struct {
    char subId;
    char wepId;
    char category;
    char gemSlots;
    char strength;
    char intelligence;
    char agility;
    char _;
} ArmorInfo;

static ArmorInfo* shieldCombinationInitData;

/**
 * Produces a shield combination according to the table and two source shields.
 * @param first First source shield's armor base.
 * @param second Second source shield's armor base.
 * @param result Output shield armor base, also returned.
 * @param sydData Loaded shield combination data.
 * @return result.
 */
static vs_InventoryArmor* combineShields(vs_InventoryArmor* first,
    vs_InventoryArmor* second, vs_InventoryArmor* result, void* sydData)
{
    ArmorInfo* info;

    combinationResults = sydData + ((Syd*)sydData)->combinationsOffset;
    materialResults = sydData + ((Syd*)sydData)->materialsOffset;
    shieldCombinationInitData = sydData + ((Syd*)sydData)->initDataOffset;

    vs_main_memcpy(result, first, sizeof *result);

    result->material = materialResults[(first->material * 8) + second->material];
    result->subId = combinationResults[(first->subId * 17) + second->subId];
    result->id = result->subId + 126;
    info = &shieldCombinationInitData[result->subId];
    result->wepId = info->wepId;
    result->category = info->category;
    result->gemSlots = info->gemSlots;
    result->strength =
        info->strength + vs_main_materialModifiers[result->material].strength;
    result->intelligence =
        info->intelligence + vs_main_materialModifiers[result->material].intelligence;
    result->agility = info->agility + vs_main_materialModifiers[result->material].agility;
    result->maxDp = result->currentDp = (first->maxDp + second->maxDp) / 2;
    result->maxPp = ((first->maxPp + second->maxPp) >> 1);
    result->currentPp = ((first->currentPp + second->currentPp) >> 1);
    if (first->material == second->material) {
        setClassAffinities(first->classes, second->classes, result->classes, 0, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 0, 1);
        setTypeValues(first->damageTypeValues, second->damageTypeValues,
            result->damageTypeValues, 0);
    } else {
        setClassAffinities(first->classes, second->classes, result->classes, 1, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 1, 1);
        setTypeValues(first->damageTypeValues, second->damageTypeValues,
            result->damageTypeValues, 1);
    }
    return result;
}

static ArmorInfo* combinationInitData;

/**
 * Produces an armor combination according to the table and two source items.
 * @param first First source armor item.
 * @param second Second source armor item.
 * @param result Output armor structure, also returned.
 * @param sydData Loaded armor combination data.
 * @return result.
 */
static vs_InventoryArmor* combineArmor(vs_InventoryArmor* first,
    vs_InventoryArmor* second, vs_InventoryArmor* result, void* sydData)
{
    ArmorInfo* info;

    combinationResults = sydData + ((Syd*)sydData)->combinationsOffset;
    materialResults = sydData + ((Syd*)sydData)->materialsOffset;
    combinationInitData = sydData + ((Syd*)sydData)->initDataOffset;

    vs_main_memcpy(result, first, sizeof *result);

    result->material = materialResults[first->material * 128 + (first->category - 2) * 32
                                       + second->material * 4 + (second->category - 2)];
    result->subId = combinationResults[(first->subId - 16) * 65 + (second->subId - 16)];
    result->id = result->subId + 126;
    info = &combinationInitData[result->subId];
    result->category = info->category;
    result->strength =
        info->strength + vs_main_materialModifiers[result->material].strength;
    result->intelligence =
        info->intelligence + vs_main_materialModifiers[result->material].intelligence;
    result->agility = info->agility + vs_main_materialModifiers[result->material].agility;
    result->maxDp = result->currentDp = (first->maxDp + second->maxDp) / 2;
    if (first->material == second->material) {
        setClassAffinities(first->classes, second->classes, result->classes, 0, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 0, 1);
        setTypeValues(first->damageTypeValues, second->damageTypeValues,
            result->damageTypeValues, 0);
    } else {
        setClassAffinities(first->classes, second->classes, result->classes, 1, 0);
        setClassAffinities(
            first->affinities, second->affinities, result->affinities, 1, 1);
        setTypeValues(first->damageTypeValues, second->damageTypeValues,
            result->damageTypeValues, 1);
    }
    return result;
}

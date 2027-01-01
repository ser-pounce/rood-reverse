#include "common.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"

/**
 * Finds the weapon from the specified blade, grip, or gem.
 *
 * @return 0 if no parent weapon exists.
 */
static int getParentWeaponIndex(int itemCategory, int index)
{
    int parentIndex = 0;

    if (itemCategory == itemCategoryBlade) {
        parentIndex = vs_main_inventory.blades[index].assembledWeaponIndex;
    }

    if (itemCategory == itemCategoryGrip) {
        parentIndex = vs_main_inventory.grips[index].assembledWeaponIndex;
    }

    if (itemCategory == itemCategoryGem) {
        parentIndex = vs_main_inventory.gems[index].setItemIndex;
        if (parentIndex & gemTargetShield) {
            parentIndex = 0;
        }
    }

    return parentIndex;
}

/**
 * Finds the shield from the specified gem.
 *
 * @return 0 if no parent shield exists.
 */
static int getParentShieldIndex(int itemCategory, int itemIndex)
{
    u_short index = 0;

    if (itemCategory == itemCategoryGem) {

        index = vs_main_inventory.gems[itemIndex].setItemIndex;

        if (!(index & gemTargetShield)) {
            index = 0;
        }
    }

    return index & 0x7F;
}

/**
 * Sets the text and rowtypes for the specified category.
 * Maps actions to misc items if selected.
 *
 * @return Item count
 */
static int populateItemRows(
    int itemCategory, char const* menuText[], int rowTypes[], char* textBuf)
{
    int i;
    char* indices = vs_mainMenu_inventoryIndices[itemCategory];
    int count = 0;

    for (i = 0; i < vs_mainMenu_inventoryItemCapacities[itemCategory];
        ++count, ++i, textBuf += 96) {

        int parentItem;
        int rowType;
        int index = indices[i];

        if (index == 0) {
            break;
        }

        index = indices[i] - 1;
        rowType = 0;

        switch (itemCategory) {
        case itemCategoryWeapon:
            vs_mainMenu_setWeaponRowFromInventory(&vs_main_inventory.weapons[index],
                &menuText[count * 2], &rowTypes[i], textBuf);

            if (vs_main_inventory.weapons[index].isEquipped != 0) {
                rowType = 0xCA00;
            }
            break;

        case itemCategoryBlade:
            vs_mainMenu_setBladeRow(&vs_main_inventory.blades[index],
                &menuText[count * 2], &rowTypes[i], textBuf);
            break;

        case itemCategoryGrip:
            vs_mainMenu_setGripRow(&vs_main_inventory.grips[index], &menuText[count * 2],
                &rowTypes[i], textBuf);
            break;

        case itemCategoryShield:
            vs_mainMenu_setShieldRowFromInventory(&vs_main_inventory.shields[index],
                &menuText[count * 2], &rowTypes[i], textBuf);

            if (vs_main_inventory.shields[index].isEquipped != 0) {
                rowType = 0xCA00;
            }
            break;

        case itemCategoryArmor:
            vs_mainMenu_setArmorRowFromInventory(&vs_main_inventory.armor[index],
                &menuText[count * 2], &rowTypes[i], textBuf);

            if (vs_main_inventory.armor[index].limb != 0) {
                rowType = 0xCA00;
            }
            break;

        case itemCategoryGem:
            vs_mainMenu_setGemRow(&vs_main_inventory.gems[index], &menuText[count * 2],
                &rowTypes[i], textBuf);
            break;

        case itemCategoryMisc: {
            u_int actionId;
            vs_mainMenu_setMiscRow(&vs_main_inventory.misc[index], &menuText[count * 2],
                &rowTypes[i], textBuf);
#ifdef ITEMMENU
            actionId =
                vs_mainMenu_miscItemToActionMap[vs_main_inventory.misc[index].id - 323];

            if ((actionId - 106) < 28) {
                int j;
                for (j = 0; j < 3; ++j) {
                    if (vs_main_actions[actionId].unlocked) {
                        ++actionId;
                    }
                }
            }

            miscActions[count] = actionId;
#endif
            break;
        }
        }

        parentItem = getParentWeaponIndex(itemCategory, index);

        if (parentItem != 0) {
            rowType = 0xCA00;
            if (vs_main_inventory.weapons[parentItem - 1].isEquipped == 0) {
                rowType = 0xCC00;
            }
        }

        parentItem = getParentShieldIndex(itemCategory, index);

        if (parentItem != 0) {
            rowType = 0xCA00;
            if (vs_main_inventory.shields[parentItem - 1].isEquipped == 0) {
                rowType = 0xCC00;
            }
        }

        rowTypes[i] |= rowType;
    }

    return count;
}

/**
 * @brief Waits for MAINMENU handling and restores saved
 * cursor position.
 */
static void restoreItemMenu(int itemCategory)
{
    int i;

    while (vs_mainMenu_itemsListRow < 16) {
        vs_mainMenu_renderItemsList();
    }

    for (i = menuItemsLevel2; i < menuItemCount; ++i) {
        vs_MenuItem* menuItem = vs_battle_getMenuItem(i);

        if (menuItem->state == menuItemStateSlideRightEdge) {
            menuItem->state = menuItemStateIdle;
            menuItem->x = menuItem->targetPosition;
        }

        menuItem->highlighted =
            (i ^ (menuCursorRow(vsSubmenuItemList(itemCategory)) + 20)) == 0;
    }
}

/**
 * Processes the items menu navigation.
 *
 * @return int
 */
static int itemNavigation(int initialize)
{
    enum state {
        none,
        init,
        waitInit = 5,
        viewDetails = 7,
        populateActions,
        processAction,
        search,
        discard,
        sort,
    };

    enum actions {
        useItem = 1,
        searchItem,
        discardItem,
        discardAllItems,
        sortItemsState,
    };

    static char availableActions[8];
    static char state;
    static char noItems;
    static char ignoreCursorMemory;
    static int selectedRow;

    enum { ROWS = 64 };
#ifdef ITEMMENU
    char const** menuText;
    int* rowTypes;
    char const** sp310;
#else
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    char const* sp310[ROWS * 2];
#endif
    int rowCount;
    char* indices;
    int i;
    u_char itemCategory;
    int var_a1_2;
    int row;
    int index;

loop_1:
    if (initialize != 0) {
        vs_MenuItem* menuItem = vs_battle_getMenuItem(3);

        if (menuItem->x > 180) {
            if (menuItem->x > 204) {
                menuItem->x -= 24;
            }
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = menuTitleX;
        }

        toggleMenuUi(1);

        secondaryTitleAnimationStep = 0;
        ignoreCursorMemory = initialize & 1;

        if (ignoreCursorMemory) {
            if (vs_main_settings.cursorMemory == 0) {
                memset(&D_800F4EE8.cursorMemories[vsSubmenuItemCategory * 2], 0, 9 * 2);
            }
        }

        state = init;
        return 0;
    }

    itemCategory = (menuCursorRow(vsSubmenuItemCategory) - 1) & 7;
    indices = vs_mainMenu_inventoryIndices[itemCategory];

    switch (state) {
    case none:
    case init: {
#ifdef ITEMMENU
        void* textBuf = vs_main_allocHeapR(ROWS * (96 + sizeof(int) + 2 * sizeof(char*)));
        rowTypes = textBuf + ROWS * 96;
        menuText = textBuf + ROWS * (96 + sizeof(int));
#else
        void* textBuf = vs_main_allocHeapR(ROWS * 96);
#endif

        vs_mainMenu_freezeTabArrows = 1;

        for (i = 0; i < 7; ++i) {
            vs_mainMenu_rebuildInventory(i);
        }

        if (itemCategory == itemCategoryOptions) {
#ifdef ITEMMENU
            for (i = 0; i < 4; ++i) {
                menuText[i] =
                    (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_equip + i]];
                rowTypes[i] = vs_main_stateFlags.introState < 3;
            }

            if (vs_battle_player->stats->statuses & 0x80000) {
                for (i = 0; i < 2; ++i) {
                    menuText[i * 2 + 1] =
                        (char*)&menuTextTable[VS_menuText_OFFSET_equipmentTarnished];
                    rowTypes[i] = rowTypeDisabled;
                }
            }
#else
            for (i = 0; i < 4; ++i) {
                menuText[i] =
                    (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_equip + i]];
                rowTypes[i] = rowTypeDisabled;
            }
#endif
            rowCount = 2;
        } else {
            rowCount = populateItemRows(itemCategory, menuText, rowTypes, textBuf);
        }

#ifdef ITEMMENU
        if (vs_battle_menuLockFlags & vsMenuLockItems) {
            for (i = 0; i < ROWS; ++i) {
                rowTypes[i] |= rowTypeDisabled;
            }
        }
#endif

        noItems = rowCount == 0;

        if (noItems) {
            vs_mainmenu_setInformationMessage(
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_noItemsInCategory]);
        } else {

            i = vs_main_settings.cursorMemory;

            if (ignoreCursorMemory) {
                ignoreCursorMemory = 0;
            } else {
                vs_main_settings.cursorMemory = 1;
            }

            var_a1_2 = vsSubmenuItemList(itemCategory);

            if (itemCategory == itemCategoryOptions) {
                var_a1_2 |= menuRowInfo(vsSubmenuMap, 2, 0);
            } else {
                var_a1_2 |= menuRowInfo(vsSubmenuMap, 2, 25);
            }

            vs_mainmenu_setMenuRows(rowCount, var_a1_2, menuText, rowTypes);

            if (state == none) {
                restoreItemMenu(itemCategory);
            }

            vs_main_settings.cursorMemory = i;
        }

        vs_main_freeHeapR(textBuf);

        state = 2;
        break;
    }

    case 2:
        statusCommandState = 1;

        if (noItems) {
            if (vs_main_buttonsPressed.all & PADRup) {
                vs_battle_playMenuLeaveSfx();
                return menuSelectionQuit;
            }

            if (vs_main_buttonsPressed.all & PADRdown) {
                vs_battle_playMenuLeaveSfx();
                return menuSelectionCancel;
            }

            if (vs_main_buttonsPressed.all & (PADRright | PADRleft)) {
                vs_battle_playInvalidSfx();
            }
        } else {

#ifdef ITEMMENU
            if (!(vs_battle_menuLockFlags & vsMenuLockItems)) {
                u_int rowCount = itemCategory;
                rowCount = rowCount < itemCategoryMisc;
                statusCommandState = rowCount + 1;
            }
#else
            int offset;
            rowCount = itemCategory < itemCategoryMisc;
            statusCommandState = rowCount + 1;
#endif

            selectedRow = vs_mainmenu_getSelectedRow() + 1;

#ifdef ITEMMENU
#define offset 1
#else
            offset = 1;
#endif

            if (selectedRow == 0) {
                if (vs_main_buttonsPressed.all & PADRleft) {
#ifdef ITEMMENU
                    if ((statusCommandState >= 2) && vs_mainmenu_ready()) {
#else
                    if ((rowCount != 0) && (vs_mainmenu_ready())) {
#endif

                        vs_battle_playMenuSelectSfx();

                        row = vs_mainMenu_storeCursor();

                        vs_battle_getMenuItem(row >> 8)->outsetIcon = 0;
                        itemStatusDispatcher(itemCategory | ((row + offset) << 4));
#undef offset
                        secondaryTitleEnabled = 0;
                        state = 7;
                        break;
                    }

                    vs_battle_playInvalidSfx();
                }
            } else {
                void* textBuf;
#ifdef ITEMMENU
                int* rowTypes;
#else
                int rowTypes[ROWS];
#endif
                int count;

                if ((selectedRow <= 0) || (itemCategory == itemCategoryOptions)) {
                    return selectedRow;
                }

#ifdef ITEMMENU
                textBuf =
                    vs_main_allocHeapR(ROWS * (96 + sizeof(int) + 2 * sizeof(char*)));
                sp310 = textBuf + ROWS * (96 + sizeof(int));
                rowTypes = textBuf + ROWS * 96;
#else
                textBuf = vs_main_allocHeapR(ROWS * 96);
#endif

                count = populateItemRows(itemCategory, sp310, rowTypes, textBuf);

                rowTypes[selectedRow - 1] |= rowTypeSelected;
                i = vs_main_settings.cursorMemory;
                vs_main_settings.cursorMemory = 1;

                vs_mainmenu_setMenuRows(count,
                    menuRowInfo(vsSubmenuItemList(itemCategory), 2, 25), sp310, rowTypes);

                vs_main_settings.cursorMemory = i;

                restoreItemMenu(itemCategory);

                statusCommandState = 1;
                vs_mainMenu_freezeTabArrows = 0;

                vs_main_freeHeapR(textBuf);

                state = 6;
                break;
            }
        }
        // Fallthrough

    case 3: {
        int moveBack;

        i = vs_main_buttonsState & (PADL1 | PADLleft);
        rowCount = vs_main_buttonsState & (PADR1 | PADLright);
        moveBack = i != 0;

        if (rowCount != 0) {
            row = moveBack ^ 1;
        } else {
            row = moveBack & 1;
        }

        if (row != 0) {

            var_a1_2 = PADL1 | PADLleft;

            if (i == (PADL1 | PADLleft)) {
                var_a1_2 = PADLleft;
            }

            if (vs_main_buttonRepeat & var_a1_2) {
                itemCategory = (itemCategory - 1) & 7;
            }

            var_a1_2 = (PADR1 | PADLright);

            if (rowCount == (PADR1 | PADLright)) {
                var_a1_2 = PADLright;
            }

            if (vs_main_buttonRepeat & var_a1_2) {
                itemCategory = (itemCategory + 1) & 7;
            }

            if (itemCategory != ((menuCursorRow(vsSubmenuItemCategory) - 1) & 7)) {

                vs_battle_playMenuChangeSfx();

                menuCursorRow(vsSubmenuItemCategory) = (itemCategory + 1) & 7;

                if (state == 2) {
                    if (noItems == 0) {
                        vs_mainMenu_storeCursor();
                        vs_mainMenu_clearMenuExcept(3);
                    }
                    state = 3;
                }
            }
        }

        if ((state == 3) && vs_mainmenu_ready()) {
            if ((vs_main_buttonsState & (PADL1 | PADR1 | PADLleft | PADLright)) && row) {
                break;
            }

            state = init;

#ifdef ITEMMENU
            initialize = 0;
            goto loop_1;
#else
            return itemNavigation(0);
#endif
        }
        break;
    }

    case 4: {
        vs_MenuItem* menuItem = vs_battle_getMenuItem(3);

        if (menuItem->x > 180) {
            if (menuItem->x > 204) {
                menuItem->x -= 24;
            }

            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = menuTitleX;
        }

        state = waitInit;
    }
        /* fallthrough */

    case waitInit:
        if (vs_mainmenu_ready()) {
            state = init;
        }
        break;

    case 6:
        if (vs_main_buttonsPressed.all & PADRleft) {
            vs_battle_playInvalidSfx();
        }

        i = vs_mainmenu_getSelectedRow() + 1;

        if (i == 0) {
            break;
        }

        rowCount = selectedRow;

        if (rowCount == i) {
            state = populateActions;
            break;
        }

        if (i > 0) {

            row = indices[i - 1];
            var_a1_2 = indices[rowCount - 1];

            if ((itemCategory == itemCategoryMisc)
                && (vs_main_inventory.misc[row - 1].id
                    == vs_main_inventory.misc[var_a1_2 - 1].id)) {

                vs_main_inventory.misc[var_a1_2 - 1].count +=
                    vs_main_inventory.misc[row - 1].count;

                if (vs_main_inventory.misc[var_a1_2 - 1].count > 100) {
                    vs_main_inventory.misc[row - 1].count =
                        vs_main_inventory.misc[var_a1_2 - 1].count - 100;
                    vs_main_inventory.misc[var_a1_2 - 1].count = 100;
                } else {
#ifdef ITEMMENU
                    vs_mainMenu_initItem(itemCategoryMisc, row);
#else
                    vs_mainMenu_initItem(itemCategoryMisc, var_a1_2);
#endif
                }
            } else {
                indices[i - 1] = var_a1_2;
                indices[rowCount - 1] = row;
            }

            vs_mainMenu_clearMenuExcept(3);

            state = 4;
            break;
        }

        if (i != menuSelectionCancel) {
            return menuSelectionQuit;
        }

        state = none;
        break;

    case viewDetails:
        i = itemStatusDispatcher(0);

        if (i == 0) {
            break;
        }

        if (i == menuSelectionQuit) {
            return menuSelectionQuit;
        }

        secondaryTitleEnabled = 1;

        {
            vs_MenuItem* menuItem = vs_battle_getMenuItem(3);

            if (menuItem->x > 180) {
                if (menuItem->x > 204) {
                    menuItem->x -= 24;
                }
                menuItem->state = menuItemStateSlideRightEdge;
                menuItem->targetPosition = menuTitleX;
            }
        }

        state = init;
        break;

    case populateActions: {
#ifdef ITEMMENU
        char const* sp310[12];
#endif
        int rowType;

        rowCount = 0;
        index = indices[selectedRow - 1] - 1;

#ifdef ITEMMENU
        vs_battle_rMemzero(vs_battle_rowTypeBuf, sizeof(int) * 6);

        if (itemCategory == itemCategoryMisc) {

            sp310[0] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_useItem];
            sp310[1] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_useItemDesc];

            if (vs_main_inventory.misc[index].id > 457) {
                *vs_battle_rowTypeBuf = 1;
                sp310[1] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_cannotUse];
            } else if (vs_battle_getActionBlockers(0, miscActions[selectedRow - 1])
                       & vsBattleActionBlockerCost) {
                *vs_battle_rowTypeBuf = 1;
                sp310[1] = (char*)&menuTextTable[VS_menuText_OFFSET_insufficientMp];
            }

            ++rowCount;
            availableActions[rowCount] = 1;
        }

        if (((char)(itemCategory - 1) < 2) || (itemCategory == itemCategoryGem)) {

            int var_s2 = itemCategory & 0xFF;
            sp310[rowCount * 2] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_searchItem];
            sp310[rowCount * 2 + 1] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_searchItemDesc];

            if ((getParentWeaponIndex(var_s2, index) == 0)
                && (getParentShieldIndex(var_s2, index) == 0)) {
                sp310[rowCount * 2 + 1] =
                    (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_invalidSearch];
                vs_battle_rowTypeBuf[rowCount] = 1;
            }

            ++rowCount;
            availableActions[rowCount] = 2;
        }
#else
        vs_battle_rMemzero(vs_battle_rowTypeBuf, sizeof(int) * 5);

        if (itemCategory == itemCategoryMisc) {

            sp310[0] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_useItem];
            sp310[1] = (char*)&menuTextTable[VS_menuText_OFFSET_itemUseProhibited];
            *vs_battle_rowTypeBuf = 1;
            rowCount = 1;
            availableActions[1] = useItem;
        }

        if (((char)(itemCategory - 1) < (itemCategoryShield - 1))
            || (itemCategory == itemCategoryGem)) {
            sp310[rowCount * 2] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_searchItem];
            sp310[rowCount * 2 + 1] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_searchItemDesc];
            if ((getParentWeaponIndex(itemCategory, index) == 0)
                && (getParentShieldIndex(itemCategory, index) == 0)) {
                sp310[rowCount * 2 + 1] =
                    (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_invalidSearch];
                vs_battle_rowTypeBuf[rowCount] = 1;
            }
            ++rowCount;
            availableActions[rowCount] = searchItem;
        }
#endif

        rowType = 0;
        sp310[rowCount * 2] =
            (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardItem];
        sp310[rowCount * 2 + 1] =
            (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardItemDesc];

        switch (itemCategory) {
        case itemCategoryWeapon:
            rowType = vs_main_inventory.weapons[index].isEquipped != 0;
            break;
        case itemCategoryShield:
            rowType = vs_main_inventory.shields[index].isEquipped != 0;
            break;
        case itemCategoryArmor:
            rowType = vs_main_inventory.armor[index].limb != 0;
            break;
        case itemCategoryMisc:
            if (vs_main_inventory.misc[index].id > 457) {
                rowType = 3;
            }
            break;
        }

        var_a1_2 = getParentWeaponIndex(itemCategory, index);

        if (var_a1_2 != 0) {
            rowType = 1;
            if (vs_main_inventory.weapons[var_a1_2 - 1].isEquipped == 0) {
                rowType = 2;
            }
        }

        var_a1_2 = getParentShieldIndex(itemCategory, index);

        if (var_a1_2 != 0) {
            rowType = 1;
            if (vs_main_inventory.shields[var_a1_2 - 1].isEquipped == 0) {
                rowType = 2;
            }
        }

        if (rowType != 0) {
            sp310[rowCount * 2 + 1] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [rowType + VS_ITEMHELP_BIN_INDEX_cannotDiscardEquipped - 1]];
            rowType = 1;
        }

        vs_battle_rowTypeBuf[rowCount] = rowType;
        ++rowCount;
        availableActions[rowCount] = discardItem;

        if (itemCategory == itemCategoryMisc) {

            sp310[rowCount * 2] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardAll];
            sp310[rowCount * 2 + 1] =
                (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardAllDesc];

            if (vs_main_inventory.misc[index].id > 457) {
                sp310[rowCount * 2 + 1] =
                    (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_cannotDiscard];
                vs_battle_rowTypeBuf[rowCount] = 1;
            }

            ++rowCount;
            availableActions[rowCount] = discardAllItems;
        }

        sp310[rowCount * 2] =
            (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_sortItem];
        sp310[rowCount * 2 + 1] =
            (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_sortItemDesc];

        ++rowCount;
        availableActions[rowCount] = sortItemsState;

        vs_mainMenu_addMenuActions(
            rowCount, itemCategory + 38, sp310, vs_battle_rowTypeBuf);

        state = processAction;
        break;
    }

    case processAction:
#ifdef ITEMMENU
        vs_mainMenu_printInformation(
            vs_mainMenu_getSelectedAction(), vs_mainMenu_actionMenuState);
#else
        row = vs_mainMenu_getSelectedAction();
        vs_mainMenu_printInformation(row, vs_mainMenu_actionMenuState);
#define index i
#endif

        vs_mainMenu_renderItemActionMenu();
        index = vs_mainMenu_actionInputProcessed() + 1;

        if (index != 0) {

#ifdef ITEMMENU
            vs_mainMenu_flyoutLeftExcept(0x28);
#endif

            if (index > 0) {

                vs_battle_playMenuSelectSfx();

#ifndef ITEMMENU
                vs_mainMenu_flyoutLeftExcept(0x28);
#endif

                switch (availableActions[index]) {
#ifdef ITEMMENU
                case useItem:
                    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

                    vs_battle_miscItemInvoked = indices[selectedRow - 1] - 1;
                    vs_battle_menuResult.params.item.actionId =
                        (short)miscActions[selectedRow - 1];
                    vs_battle_menuResult.params.item.itemId =
                        (short)vs_main_inventory.misc[vs_battle_miscItemInvoked].id;

                    return 3;

#endif
                case searchItem:
                    vs_mainMenu_initInformationBox();
                    vs_mainMenu_clearMenuExcept(3);

                    state = search;
                    break;

                case discardItem:
                    rowCount = indices[selectedRow - 1] | (itemCategory << 8);

                    if ((itemCategory == itemCategoryMisc)
                        && (vs_main_inventory.misc[indices[selectedRow - 1] - 1].count
                            >= 2)) {
                        rowCount |= 0x10000;
                    }

                    discardMenu(rowCount);

                    state = discard;
                    break;

                case discardAllItems:
                    discardMenu(indices[selectedRow - 1] | (itemCategory << 8) | 0x20000);

                    state = discard;
                    break;

                case sortItemsState:
                    vs_mainMenu_initInformationBox();
                    sortItems(itemCategory + 1);

                    state = sort;
                    break;
                }
            } else {

                vs_battle_playMenuLeaveSfx();

#ifndef ITEMMENU
                vs_mainMenu_flyoutLeftExcept(0x28);
#endif

                if (index == menuSelectionQuit) {
                    vs_mainMenu_clearMenuExcept(3);

                    return menuSelectionQuit;
                }

                vs_mainMenu_initInformationBox();

                state = none;
            }
        }

#undef index

        break;

    case search:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        i = getParentWeaponIndex(itemCategory, indices[selectedRow - 1] - 1);

        if (i == 0) {
            i = getParentShieldIndex(itemCategory, indices[selectedRow - 1] - 1);
            itemCategory = 3;
        } else {
            itemCategory = 0;
        }

        menuCursorRow(vsSubmenuItemCategory) = (itemCategory + 1) & 7;
        ((u_short*)D_800F4EE8.cursorMemories)[vsSubmenuItemList(itemCategory)] =
            vs_mainMenu_findItem(itemCategory, i - 1) - 1;

        state = init;
        break;

    case discard:
        i = discardMenu(0);

        if (i != 0) {

            vs_mainMenu_initInformationBox();
            vs_mainMenu_flyoutLeftExcept(40);
            vs_mainMenu_clearMenuExcept(3);

            if (i == menuSelectionQuit) {
                return menuSelectionQuit;
            }

            state = waitInit;
        }

        break;

    case sort:
        i = sortItems(0);

        if (i != 0) {

            vs_mainMenu_flyoutLeftExcept(40);
            vs_mainMenu_clearMenuExcept(3);

            if (i == menuSelectionQuit) {
                return menuSelectionQuit;
            }

            state = waitInit;
        }

        break;
    }

    return 0;
}

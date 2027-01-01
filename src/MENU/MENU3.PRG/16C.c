#include "common.h"
#include "16C.h"
#include "68C4.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/44F14.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/MENU/MAINMENU.PRG/224.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "build/assets/MENU/MENU3.PRG/menuText.h"
#include <memory.h>

#define ITEMMENU

#include "src/MENU/toggleUi.h"
#include "src/MENU/items0.h"
#include "src/MENU/items1.h"

static char miscActions[64];

#include "src/MENU/items2.h"

static ItemsText* itemsText;
static int selectedItemRow;
static u_char state;
static char menuRowCount;
static char itemsFirstRow;
static char equippedItem;

/**
 * Allocates and initializes the menu rows.
 */
static void populateMenuRows(int count, char const* menuText[], int* rowTypes)
{
    int i;
    int j;
    vs_MenuItem* menuItem;

    menuRowCount = count;
    itemsFirstRow = 0;
    selectedItemRow = 0;
    state = 1;

    itemsText = vs_main_allocHeapR(count * 128);

    for (i = 0; i < count; ++i) {
        u_short const* text;

        itemsText[i].menuRowFlags = rowTypes[i];

        text = (u_short const*)menuText[i * 2];

        if (text != NULL) {
            for (j = 0; j < 13; j++) {
                ((u_short*)itemsText)[i * 64 + j] = text[j];
            }
            ((u_short*)itemsText[i].name)[13] =
                vs_char_terminator << 8 | vs_char_terminator;
        } else {
            ((u_short*)itemsText[i].name)[0] =
                vs_char_terminator << 8 | vs_char_terminator;
        }

        text = (u_short const*)menuText[i * 2 + 1];

        if (text != NULL) {
            ((u_short*)itemsText[i].description)[0] = vs_char_chunkSize;
            for (j = 0; j < 46; ++j) {
                ((u_short*)itemsText)[i * 64 + j + 17] = text[j];
            }
            ((u_short*)itemsText[i].description)[47] =
                vs_char_terminator << 8 | vs_char_terminator;
        } else {
            ((u_short*)itemsText[i].description)[0] =
                vs_char_terminator << 8 | vs_char_terminator;
        }
    }

    j = rowTypes[0];
    menuItem = vs_battle_setMenuItem(
        menuItemsLevel2, 155, menuTopY, 165, menuItemBgBlue, itemsText->name);
    menuItem->unselectable = j & 1;
    menuItem->rowIcon = j >> 26;
    menuItem->material = (j >> 16) & 7;
    menuItem->highlighted = 1;
    equippedItem = (j >> 19) & 0x7F;
}

/**
 * Indicates if the user selected an item.
 *
 * @return The selected item, or -1 if selection is pending.
 */
static int getSelectedItemRow(void) { return itemsText != NULL ? -1 : selectedItemRow; }

/**
 * Common method for processing equip submenus.
 *
 * @param hasSfx set to 1 for weapons and shields
 */
static void processEquipSubMenu(int hasSfx)
{
    static char D_80109620 = 0;

    int temp_s0;
    int temp_s4;
    int i;
    int temp_s6;
    vs_MenuItem* menuItem;

    if (state < 6) {
        if (state == menuRowCount) {
            state = 16;
            return;
        }

        menuItem = vs_battle_setMenuItem(state + menuItemsLevel2, menuStartX,
            menuTopY + state * menuRowHeight, 151, menuItemBgBlue, itemsText[state].name);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = 0xA9;
        temp_s0 = itemsText[state].menuRowFlags;
        menuItem->unselectable = temp_s0 & 1;
        menuItem->rowIcon = (temp_s0 >> 0x1A);

        if (((temp_s0 >> 9) & 0x7F) != 0) {
            menuItem->outsetIcon = ((temp_s0 >> 9) & 0x7F) - 100;
        }

        menuItem->material = (temp_s0 >> 0x10) & 7;
        ++state;

        if (state == 6) {
            if (menuRowCount >= 7) {
                menuItem->isScrollable = 2;
            }

            state = 16;
        }

        return;
    }

    temp_s6 = itemsFirstRow;
    temp_s4 = selectedItemRow + temp_s6;

    menuItem = vs_battle_getMenuItem(selectedItemRow + menuItemsLevel2);
    // &itemsText[temp_s4].description doesn't match
    vs_mainmenu_setInformationMessage(
        (char*)itemsText + (temp_s4 * sizeof(ItemsText) + 0x20));

    switch (state) {
    case 16:
        if (vs_mainmenu_ready()) {
            state = 17;
        }
        break;

    case 17:
        if (vs_main_buttonsPressed.all & PADRup) {

            // Pointless check, value is always 0 in practice
            if (!(hasSfx & 2)) {
                vs_battle_playMenuLeaveSfx();
            }

            vs_main_freeHeapR(itemsText);

            itemsText = NULL;
            selectedItemRow = -3;

            break;
        }

        if (vs_main_buttonsPressed.all & PADRright) {
            if (menuItem->unselectable) {
                vs_battle_playInvalidSfx();
            } else {

                vs_main_freeHeapR(itemsText);

                itemsText = NULL;
                selectedItemRow = temp_s4;

                if (hasSfx != 0) {
                    if (temp_s4 == 0) {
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
            vs_main_freeHeapR(itemsText);

            itemsText = NULL;
            selectedItemRow = -2;

            break;
        }

        if (vs_main_buttonRepeat & PADLup) {
            if (menuRowCount < 7 || itemsFirstRow == 0) {
                if (selectedItemRow != 0) {
                    --selectedItemRow;
                }
            } else if (selectedItemRow == 2) {
                --itemsFirstRow;
            } else {
                --selectedItemRow;
            }
        }

        if (vs_main_buttonRepeat & PADLdown) {
            if (menuRowCount < 7) {
                if (selectedItemRow < (menuRowCount - 1)) {
                    ++selectedItemRow;
                }
            } else if (itemsFirstRow == (menuRowCount - 6)) {
                if (selectedItemRow < 5) {
                    ++selectedItemRow;
                }
            } else if (selectedItemRow == 4) {
                ++itemsFirstRow;
            } else {
                ++selectedItemRow;
            }
        }

        if (temp_s4 != (selectedItemRow + itemsFirstRow)) {
            vs_battle_playMenuChangeSfx();

            if (itemsFirstRow != temp_s6) {
                char buf[menuRowCount];
                for (i = 0; i < menuRowCount; ++i) {
                    buf[i] = 0;
                }
                temp_s0 = menuRowCount;

                if (menuRowCount >= 7) {
                    temp_s0 = 6;
                }
                for (i = 1; i < temp_s0; ++i) {
                    buf[i + temp_s6] =
                        vs_battle_getMenuItem(i + menuItemsLevel2)->gradientState;
                }

                for (i = 1;;) {
                    menuItem = vs_battle_setMenuItem(i + menuItemsLevel2, 0xA9,
                        menuTopY + i * menuRowHeight, 0x97, menuItemBgBlue,
                        itemsText[i + itemsFirstRow].name);
                    menuItem->gradientState = buf[i + itemsFirstRow];
                    temp_s0 = itemsText[i + itemsFirstRow].menuRowFlags;
                    menuItem->unselectable = temp_s0 & 1;
                    menuItem->rowIcon = temp_s0 >> 0x1A;

                    if (((temp_s0 >> 9) & 0x7F) != 0) {
                        menuItem->outsetIcon = ((temp_s0 >> 9) & 0x7F) - 0x64;
                    }

                    menuItem->material = (temp_s0 >> 0x10) & 7;
                    i++;

                    if (i == menuRowCount) {
                        break;
                    }
                    if (i == 6) {
                        if ((itemsFirstRow + 6) < menuRowCount) {
                            menuItem->isScrollable = 2;
                        }
                        break;
                    }
                }

                if (itemsFirstRow != 0) {
                    vs_battle_getMenuItem(menuItemsLevel2 + 1)->isScrollable = 1;
                }
            }

            temp_s0 = itemsText[selectedItemRow + itemsFirstRow].menuRowFlags;
            equippedItem = (temp_s0 >> 19) & 0x7F;
        }

        vs_battle_getMenuItem(selectedItemRow + menuItemsLevel2)->highlighted = 1;

        i = (((selectedItemRow * 0x10) + 0xA) << 0x10) | 0x9B;

        if (selectedItemRow == 0) {
            i -= 0xE;
        }

        D_80109620 = vs_mainMenu_renderCursor(D_80109620, i);
        break;
    }
}

static void populateAccessory(int accessoryId)
{

    vs_mainMenu_resetStats();

    if (accessoryId != 0) {
        int i;
        vs_Accessory accessory;

        vs_battle_applyAccessory(&accessory, &vs_mainMenu_armor[accessoryId - 1]);

        for (i = 0; i < 16; ++i) {
            vs_mainMenu_equipmentStats[i] = accessory.classes[i & 7];
            vs_mainMenu_equipmentStats[i + 16] = accessory.affinities[i & 7];
            vs_mainMenu_equipmentStats[i + 32] = accessory.damageTypeValues[i & 7];
        }

        vs_mainMenu_setStrIntAgi(
            accessory.currentStr, accessory.currentInt, accessory.currentAgility, 2);
    }

    vs_mainMenu_equipmentSubtype = 32;
    vs_mainMenu_currentStatusViewItem = accessoryId;

    vs_mainMenu_updateStatPage(7);
}

/**
 * Manages accessory changes.
 *
 * @return The selected accessory, or 0 if pending.
 */
static int equipAccessoryMenu(int initialize)
{
    enum state { init, handleInput, loadObject, waitMenuReady };

    static int selectedAccessory;
    static char state;
    static char equippedAccessory;

    int i;
    int index;

    if (initialize) {

        for (i = 0; i < 16; ++i) {
            index = vs_main_inventoryIndices.armor[i];
            if (index && (vs_main_inventory.armor[index - 1].limb == 7)) {
                break;
            }
        }

        if (i == 16) {
            index = 0;
        }

        equippedAccessory = index;

        populateAccessory(index);
        vs_mainMenu_drawClassAffinityType(7);
        vs_mainMenu_renderEquipStats(1);

        state = init;
        return 0;
    }

    switch (state) {
    case init: {
        int hasAccessory;
        int itemCount;

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        itemCount = vs_mainMenu_getItemCount(4, NULL);
        hasAccessory = 0;

        for (i = 0; i < 16; ++i) {
            if (vs_main_inventory.armor[i].limb == 7) {
                hasAccessory = 1;
            }
        }
        {
            int count = itemCount + 1;
            char textBuf[count * 96];
            char const* menuText[count * 2];
            int rowTypes[count];
            int rowCount;

            if (!hasAccessory) {
                for (i = 0; i < 2; ++i) {
                    menuText[i] =
                        (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_none + i]];
                }
                rowTypes[0] = rowTypeDisabled;
            } else {
                for (i = 0; i < itemCount; ++i) {

                    index = vs_main_inventoryIndices.armor[i];

                    if (index && (vs_main_inventory.armor[index - 1].limb == 7)) {

                        vs_mainMenu_setArmorRowFromInventory(
                            &vs_main_inventory.armor[index - 1], menuText, rowTypes,
                            textBuf);

                        rowTypes[0] |= index << 19;
                    }
                }
            }

            rowCount = 1;

            for (i = 0; i < itemCount; ++i) {

                index = vs_main_inventoryIndices.armor[i];

                if ((index != 0) && (vs_main_inventory.armor[index - 1].category == 7)
                    && (vs_main_inventory.armor[index - 1].limb == 0)) {

                    vs_mainMenu_setArmorRowFromInventory(
                        &vs_main_inventory.armor[index - 1], &menuText[rowCount * 2],
                        &rowTypes[rowCount], textBuf + rowCount * 96);

                    rowTypes[rowCount] |= index << 19;
                    ++rowCount;
                }
            }

            populateMenuRows(rowCount, menuText, rowTypes);

            state = handleInput;
        }
        break;
    }
    case handleInput:
        populateAccessory(equippedItem);
        processEquipSubMenu(1);

        selectedAccessory = getSelectedItemRow() + 1;

        if (!selectedAccessory) {
            break;
        }

        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        vs_mainMenu_menuItemFlyoutLeft(-1);
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderEquipStats(2);

        if (selectedAccessory < 0) {
            state = waitMenuReady;
        } else {
            if (equippedAccessory) {
                vs_main_inventory.armor[equippedAccessory - 1].limb = 0;
            }

            if (selectedAccessory != 1) {
                vs_InventoryArmor* armor = &vs_main_inventory.armor[equippedItem - 1];
                armor->limb = 7;

                vs_battle_equipAccessory(armor);
            } else {
                vs_battle_equipAccessory(NULL);
            }

            state = loadObject;
        }
        break;

    case loadObject:
        state = waitMenuReady;
        /* fallthrough */

    case waitMenuReady:
        if (vs_mainmenu_ready()) {
            return selectedAccessory;
        }

        break;
    }
    return 0;
}

/**
 * Manages weapon changes.
 *
 * @return The selected weapon, or 0 if pending.
 */
static int equipWeaponMenu(int initialize)
{
    enum state { init, handleInput, loadObject, waitMenuReady };

    static int selectedWeapon;
    static char state;
    static char category;
    static char wepId;
    static char material;

    int i;
    int index;
    vs_InventoryWeapon* weapon;

    if (initialize != 0) {
        for (i = 0; i < 8; ++i) {
            index = vs_main_inventoryIndices.weapons[i];
            if ((index != 0) && (vs_main_inventory.weapons[index - 1].isEquipped != 0)) {
                break;
            }
        }

        if (i == 8) {
            index = 0;
        }

        vs_mainMenu_setStatsFromWeapon(index);
        vs_mainMenu_drawClassAffinityType(7);
        vs_mainMenu_renderDpPpBars(3);
        vs_mainMenu_renderEquipStats(1);

        state = init;
        return 0;
    }

    switch (state) {
    case init: {
        int count;
        int hasWeapon;
        int rowCount;

        if (!vs_mainmenu_ready()) {
            break;
        }

        count = vs_mainMenu_getItemCount(0, NULL);
        hasWeapon = 0;

        for (i = 0; i < 8; ++i) {
            if (vs_main_inventory.weapons[i].isEquipped != 0) {
                hasWeapon = 1;
            }
        }
        {
            char textBuf[(count + 1) * 96];
            char const* menuText[(count + 1) * 2];
            int rowTypes[(count + 1)];

            if (!hasWeapon) {
                for (i = 0; i < 2; ++i) {
                    menuText[i] =
                        (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_none + i]];
                }
                rowTypes[0] = rowTypeDisabled;
            } else {
                for (i = 0; i < count; ++i) {

                    index = vs_main_inventoryIndices.weapons[i];

                    if ((index != 0)
                        && (vs_main_inventory.weapons[index - 1].isEquipped != 0)) {

                        vs_mainMenu_setWeaponRowFromInventory(
                            &vs_main_inventory.weapons[index - 1], menuText, rowTypes,
                            textBuf);

                        rowTypes[0] |= index << 0x13;
                    }
                }
            }

            rowCount = 1;

            for (i = 0; i < count; ++i) {

                index = vs_main_inventoryIndices.weapons[i];

                if (index != 0) {

                    vs_InventoryWeapon* weapon = &vs_main_inventory.weapons[index - 1];

                    if (weapon->isEquipped == 0) {

                        vs_mainMenu_setWeaponRowFromInventory(weapon,
                            &menuText[rowCount * 2], &rowTypes[rowCount],
                            textBuf + rowCount * 96);

                        rowTypes[rowCount] |= index << 0x13;
                        ++rowCount;
                    }
                }
            }

            populateMenuRows(rowCount, menuText, rowTypes);

            state = handleInput;
        }
        break;
    }
    case handleInput:
        vs_mainMenu_setStatsFromWeapon(equippedItem);
        processEquipSubMenu(0);

        selectedWeapon = getSelectedItemRow() + 1;

        if (selectedWeapon == 0) {
            break;
        }

        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        vs_mainMenu_menuItemFlyoutLeft(-1);
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderDpPpBars(4);
        vs_mainMenu_renderEquipStats(2);

        if (selectedWeapon < 0) {
            state = waitMenuReady;
        } else {

            vs_mainMenu_unequipWeapon();

            if (selectedWeapon == 1) {
                category = 10;
                wepId = 0;
                material = 0;
            } else {
                vs_InventoryBlade* blade;

                weapon = &vs_main_inventory.weapons[equippedItem - 1];
                weapon->isEquipped = 1;

                blade = &vs_main_inventory.blades[weapon->blade - 1];
                category = blade->category;
                wepId = blade->wepId;
                material = blade->material;

                if (vs_mainMenu_weaponHands[category - 1] != 0) {
                    vs_mainMenu_unequipShield();
                }

                vs_battle_equipWeapon(weapon);
            }
            state = loadObject;
        }
        break;

    case loadObject:
        if (loadObjectData(category, wepId, material)) {
            break;
        }

        state = waitMenuReady;
        // Fallthrough

    case waitMenuReady:
        if (vs_mainmenu_ready() != 0) {
            return selectedWeapon;
        }

        break;
    }

    return 0;
}

/**
 * Manages shield changes.
 *
 * @return The selected shield, or 0 if pending.
 */
static int equipShieldMenu(int initialize)
{
    enum state { init, handleInput, loadObject, waitMenuReady };

    static int selectedShield;
    static char state;
    static char wepId;
    static char material;

    int i;
    int index;

    if (initialize != 0) {
        for (i = 0; i < 8; ++i) {
            index = vs_main_inventoryIndices.shields[i];

            if (index && vs_main_inventory.shields[index - 1].isEquipped) {
                break;
            }
        }

        if (i == 8) {
            index = 0;
        }

        vs_mainMenu_setStatsFromShield(index);
        vs_mainMenu_drawClassAffinityType(7);
        vs_mainMenu_renderDpPpBars(3);
        vs_mainMenu_renderEquipStats(1);

        state = init;

        return 0;
    }

    switch (state) {
    case init: {
        int count;
        int hasShield;
        int rowCount;

        if (!vs_mainmenu_ready()) {
            break;
        }

        count = vs_mainMenu_getItemCount(3, NULL);
        hasShield = 0;

        for (i = 0; i < 8; ++i) {
            if (vs_main_inventory.shields[i].isEquipped != 0) {
                hasShield = 1;
            }
        }
        {
            char textBuf[(count + 1) * 96];
            char const* menuText[(count + 1) * 2];
            int rowTypes[(count + 1)];

            if (!hasShield) {
                for (i = 0; i < 2; ++i) {
                    menuText[i] =
                        (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_none + i]];
                }
                rowTypes[0] = rowTypeDisabled;
            } else {
                for (i = 0; i < count; ++i) {

                    index = vs_main_inventoryIndices.shields[i];

                    if ((index != 0)
                        && (vs_main_inventory.shields[index - 1].isEquipped != 0)) {

                        vs_mainMenu_setShieldRowFromInventory(
                            &vs_main_inventory.shields[index - 1], menuText, rowTypes,
                            textBuf);

                        rowTypes[0] |= index << 0x13;
                    }
                }
            }

            rowCount = 1;

            for (i = 0; i < count; ++i) {
                index = vs_main_inventoryIndices.shields[i];
                if (index != 0) {
                    if (vs_main_inventory.shields[index - 1].isEquipped == 0) {
                        vs_mainMenu_setShieldRowFromInventory(
                            &vs_main_inventory.shields[index - 1],
                            &menuText[rowCount * 2], &rowTypes[rowCount],
                            textBuf + rowCount * 96);
                        rowTypes[rowCount] |= index << 0x13;
                        ++rowCount;
                    }
                }
            }

            populateMenuRows(rowCount, menuText, rowTypes);

            state = handleInput;
        }
        break;
    }

    case handleInput:
        vs_mainMenu_setStatsFromShield(equippedItem);
        processEquipSubMenu(0);

        selectedShield = getSelectedItemRow() + 1;

        if (selectedShield == 0) {
            break;
        }

        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        vs_mainMenu_menuItemFlyoutLeft(-1);
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderDpPpBars(4);
        vs_mainMenu_renderEquipStats(2);

        if (selectedShield < 0) {
            state = waitMenuReady;
        } else {

            vs_mainMenu_unequipShield();

            if (selectedShield == 1) {
                wepId = 0;
                material = 0;
            } else {
                vs_ActorStats* stats;
                vs_InventoryShield* shield = &vs_main_inventory.shields[equippedItem - 1];
                shield->isEquipped = 1;

                stats = vs_battle_player->stats;
                wepId = shield->base.wepId;
                material = shield->base.material;

                if (stats->weapon.blade.id
                    && vs_mainMenu_weaponHands[stats->weapon.blade.category - 1]) {
                    vs_mainMenu_unequipWeapon();
                }

                vs_battle_equipShield(shield);
            }
            state = loadObject;
        }
        break;

    case loadObject:
        if (loadObjectData(0, wepId, material)) {
            break;
        }
        state = waitMenuReady;
        // Fallthrough

    case waitMenuReady:
        if (vs_mainmenu_ready()) {
            return selectedShield;
        }
        break;
    }

    return 0;
}

/**
 * Manages armor changes.
 *
 * @param initBodyPart Target body part for initialization, 0 otherwise.
 * @return The selected armor, or 0 if pending.
 */
static int equipArmorMenu(int initBodyPart)
{
    enum state { init, handleInput, loadObject, waitMenuReady };

    static char bodyPartCategories[] = { 0, 5, 5, 2, 3, 4, 6, 7 };

    static int selectedArmor;
    static char state;
    static char armorIndex;
    static u_char bodyPart;

    int i;
    int index;

    if (initBodyPart != 0) {

        bodyPart = initBodyPart;

        for (i = 0; i < 16; ++i) {

            index = vs_main_inventoryIndices.armor[i];

            if ((index != 0)
                && (vs_main_inventory.armor[index - 1].limb == initBodyPart)) {
                break;
            }
        }

        if (i == 16) {
            index = 0;
        }

        armorIndex = index;

        vs_mainMenu_setStatsFromArmor(index);
        vs_mainMenu_drawClassAffinityType(7);
        vs_mainMenu_renderDpPpBars(1);
        vs_mainMenu_renderEquipStats(1);

        state = init;

        return 0;
    }

    switch (state) {
    case init: {
        int hasArmor;
        int count;
        int rowCount;

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        count = vs_mainMenu_getItemCount(4, NULL);
        hasArmor = 0;

        for (i = 0; i < 16; ++i) {
            if (vs_main_inventory.armor[i].limb == bodyPart) {
                hasArmor = 1;
            }
        }
        {
            char textBuf[(count + 1) * 96];
            char const* menuText[(count + 1) * 2];
            int rowTypes[(count + 1)];

            if (!hasArmor) {
                for (i = 0; i < 2; ++i) {
                    menuText[i] =
                        (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_none + i]];
                }
                rowTypes[0] = rowTypeDisabled;
            } else {
                for (i = 0; i < count; ++i) {

                    index = vs_main_inventoryIndices.armor[i];

                    if ((index != 0)
                        && (vs_main_inventory.armor[index - 1].limb == bodyPart)) {

                        vs_mainMenu_setArmorRowFromInventory(
                            &vs_main_inventory.armor[index - 1], menuText, rowTypes,
                            textBuf);

                        rowTypes[0] |= index << 0x13;
                    }
                }
            }

            rowCount = 1;

            for (i = 0; i < count; ++i) {

                index = vs_main_inventoryIndices.armor[i];

                if ((index != 0)
                    && (vs_main_inventory.armor[index - 1].category
                        == bodyPartCategories[bodyPart])
                    && (vs_main_inventory.armor[index - 1].limb == 0)) {

                    vs_mainMenu_setArmorRowFromInventory(
                        &vs_main_inventory.armor[index - 1], &menuText[rowCount * 2],
                        &rowTypes[rowCount], textBuf + rowCount * 0x60);

                    rowTypes[rowCount] |= index << 0x13;
                    ++rowCount;
                }
            }
            populateMenuRows(rowCount, menuText, rowTypes);

            state = handleInput;
        }

        break;
    }

    case handleInput:
        vs_mainMenu_setStatsFromArmor(equippedItem);
        processEquipSubMenu(1);

        selectedArmor = getSelectedItemRow() + 1;

        if (selectedArmor == 0) {
            break;
        }

        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        vs_mainMenu_menuItemFlyoutLeft(-1);
        vs_mainMenu_drawClassAffinityType(-1);
        vs_mainMenu_renderDpPpBars(4);
        vs_mainMenu_renderEquipStats(2);

        if (selectedArmor < 0) {
            state = 3;
        } else {
            if (armorIndex != 0) {
                vs_main_inventory.armor[armorIndex - 1].limb = 0;
            }
            if (selectedArmor == 1) {
                vs_battle_equipArmor(bodyPart - 1, NULL);
            } else {
                vs_InventoryArmor* armor = &vs_main_inventory.armor[equippedItem - 1];
                armor->limb = bodyPart;

                vs_battle_equipArmor(bodyPart - 1, armor);
            }

            state = loadObject;
        }
        break;

    case loadObject:
        state = waitMenuReady;
        // Fallthrough

    case waitMenuReady:
        if (vs_mainmenu_ready() != 0) {
            return selectedArmor;
        }
        break;
    }

    return 0;
}

/**
 * Invokes the selected equip submenu.
 *
 * @return The result of the invoked row.
 */
static int dispatchEquipMenu(int row)
{
    static int (*equipMenuHandlers[])(
        int) = { equipArmorMenu, equipWeaponMenu, equipShieldMenu, equipAccessoryMenu };

    static u_char currentEquipMenu;

    if (row != 0) {
        if (row == 8) {
            currentEquipMenu = 3;
        } else if (row > 2) {
            row -= 2;
            currentEquipMenu = 0;
        } else {
            currentEquipMenu = row;
        }
    }

    return equipMenuHandlers[currentEquipMenu](row);
}

/**
 * Top level equip menu handler.
 *
 * @return Negative when user has returned, 0 otherwise.
 */
static int equipMenu(int initialize)
{
    enum state { init, initMenu, topMenu, quit, initEquipSubMenu, equipSubMenu };

    static char equipMenuRowTypes[] = { 0x78, 0x79, 0x69, 0x6A, 0x68, 0x6D, 0x6B, 0x7A };

    static int selectedRow;
    static char state;

    enum { ROWS = 8 };
    char const* rowStrings[ROWS * 2];
    int rowTypes[ROWS];
    char buf[ROWS][96];
    int j;
    int i;
    vs_MenuItem* menuItem;
    vs_InventoryShield* shield;
    vs_InventoryWeapon* weapon;

    if (initialize != 0) {
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

        selectedItemCategoryIconOnTop = 1;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        menuItem = vs_battle_setMenuItem(menuItemAux1, menuStartX, menuTopY, menuRowWidth,
            menuItemBgTeal, (char*)&menuTextTable[VS_menuText_OFFSET_equip]);
        menuItem->state = menuItemStateSlideRightEdge;
        menuItem->targetPosition = menuTitleX;
        menuItem->highlighted = 1;
        state = initMenu;
        // Fallthrough

    case initMenu:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        selectedItemCategoryIconOnTop = 1;

        for (i = 0; i < ROWS; ++i) {
            for (j = 0; j < 2; ++j) {
                rowStrings[i * 2 + j] =
                    (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_none + j]];
            }
            rowTypes[i] = 0;
        }

        weapon = vs_main_inventory.weapons;

        for (j = 0; j < 8; ++j, ++weapon) {
            if (weapon->isEquipped != 0) {
                vs_mainMenu_setWeaponRowFromInventory(
                    weapon, (char const**)rowStrings, rowTypes, buf[0]);
                break;
            }
        }

        shield = vs_main_inventory.shields;

        for (j = 0; j < 8; ++j, ++shield) {
            if (shield->isEquipped != 0) {
                vs_mainMenu_setShieldRowFromInventory(
                    shield, &rowStrings[2], &rowTypes[1], buf[1]);
                break;
            }
        }

        for (i = 2; i < ROWS; ++i) {
            vs_InventoryArmor* armor = vs_main_inventory.armor;

            for (j = 0; j < 16; ++j, ++armor) {
                if (((i != 7) + armor->limb) == i) {
                    vs_mainMenu_setArmorRowFromInventory(
                        armor, &rowStrings[i * 2], &rowTypes[i], buf[i]);
                    break;
                }
            }
        }

        for (i = 0; i < ROWS; ++i) {
            rowTypes[i] |= equipMenuRowTypes[i] << 9;
        }

        vs_mainmenu_setMenuRows(
            ROWS, menuRowInfo(vsSubmenuEquip, 1, 25), &rowStrings[0], rowTypes);
        state = topMenu;

        break;

    case topMenu:
        if (vs_main_buttonsPressed.all & PADRleft) {
            vs_battle_playInvalidSfx();
        }

        selectedRow = vs_mainmenu_getSelectedRow() + 1;

        if (selectedRow == menuSelectionConfirm) {
            break;
        }

        if (selectedRow < 0) {
            selectedItemCategoryIconOnTop = -selectedRow;

            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            state = quit;
        } else {
            startMenuTransition(selectedRow - 1 + 10);

            state = initEquipSubMenu;
        }
        break;

    case quit:
        if ((selectedRow == menuSelectionQuit) || vs_mainmenu_ready()) {
            return selectedRow;
        }

        break;

    case initEquipSubMenu:
        if (!vs_mainmenu_ready()) {
            break;
        }

        ashleyRenderState = 1;

        continueMenuTransition(menuItemsLevel1 + selectedRow - 1);

        itemCategoryIconsEnabled = 0;
        statusCommandState = 0;

        dispatchEquipMenu(selectedRow);

        state = equipSubMenu;
        break;

    case equipSubMenu:
        selectedRow = dispatchEquipMenu(0);

        if (selectedRow == 0) {
            break;
        }

        if (selectedRow == menuSelectionQuit) {
            state = quit;
            break;
        }

        ashleyRenderState = 0;
        itemCategoryIconsEnabled = 1;
        selectedItemCategoryIconOnTop = 2;
        statusCommandState = 1;
        state = init;

        break;
    }

    if (state == topMenu) {
        menuItem = vs_battle_setMenuItem(menuItemAux1, menuTitleX, menuTopY,
            menuTitleWidth, menuItemBgTeal,
            (char*)&menuTextTable[menuTextTable[VS_menuText_INDEX_equipWeapon
                                                + vs_mainMenu_getConfirmedRow()]]);
        menuItem->highlighted = 1;
    }

    return 0;
}

#include "src/MENU/renderAshley.h"

/**
 * Module entrypoint
 */
int vs_menu3_exec(u_char* state)
{
    enum state {
        none,
        init = 3,
        loadItemNamesWait,
        itemsTop,
        equip,
        quit = 9,
        quitToBattle,
        resumeAfterItem = 13
    };

    static char D_80109649 = 0;
    static char D_80109710;

    int category;
    int row;
    char temp_a1;
    char temp_a1_2;

    switch (*state) {
    case init:
        toggleMenuUi(0);
        vs_mainMenu_populateBaseStats(16);

        secondaryTitleAnimationStep = 0;
        itemCategoryIconsAnimationStep = 0;
        statusCommandAnimationStep = 0;
        selectedItemCategoryIconOnTop = 0;

        if (vs_mainMenu_itemNames == NULL) {
            vs_mainMenu_loadItemText(1);
        }

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        func_8008A4DC(0);
        vs_mainMenu_initInformationBox();
        func_800CB654(1);

        D_800EB9B0 = 0x200000;

        renderAshley(1);
        itemNavigation(D_80109649 + 1);

        D_80109649 = 0;
        *state = loadItemNamesWait;
        // Fallthrough

    case loadItemNamesWait:
        if (vs_mainMenu_loadItemText(0) == 0) {
            break;
        }

        *state = itemsTop;
        // Fallthrough

    case itemsTop:
        row = itemNavigation(0);

        if (row == 0) {
            break;
        }

        if (row > 0) {
            switch (row) {
            case 1:
                equipMenu(1);

                vs_mainMenu_freezeTabArrows = 0;
                *state = equip;

                break;

            case 2:
                ashleyRenderState = 3;

                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

                secondaryTitleEnabled = 0;
                itemCategoryIconsEnabled = 0;
                statusCommandState = 0;
                *state = 7;

                break;

            case 3:
                toggleMenuUi(0);
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                func_8008A4DC(1);

                vs_battle_menuState.resumeState = resumeAfterItem;
                *state = 12;

                func_800CB654(0);

                D_800EB9B0 = 0;

                renderAshley(2);

                break;
            }
        } else {
            if (row == menuSelectionQuit) {
                *state = quitToBattle;
            } else {
                *state = quit;

                toggleMenuUi(0);
                vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
                func_8008A4DC(1);
                func_800CB654(0);

                D_800EB9B0 = 0;

                renderAshley(2);
            }
        }
        break;

    case equip:
        row = equipMenu(0);

        if (row != 0) {
            if (row == menuSelectionQuit) {
                secondaryTitleEnabled = 0;
                secondaryTitleAnimationStep = 0;
                *state = quitToBattle;
                break;
            }

            itemCategoryIconsEnabled = 1;
            selectedItemCategoryIconOnTop = 0;
            statusCommandState = 1;

            itemNavigation(1);

            *state = itemsTop;
        }

        break;

    case 7:
        if (vs_mainmenu_ready()) {
            renderAshley(2);

            *state = 8;
            temp_a1 = vs_battle_menuState.currentMenu;
            vs_battle_menuState.currentMenu = vsMenuIdSetup;
            vs_battle_menuState.returnState = temp_a1;
            vs_battle_menuLockFlags |= vsMenuLockScripted;
        }
        break;

    case 8:
        if (vs_battle_menuState.returnState != 0) {
            vs_mainMenu_setBackgroundRenderPriority(-4, 128);
            func_8008A4DC(1);
            toggleMenuUi(0);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            func_800CB654(0);

            D_800EB9B0 = 0;
            D_80109710 = 10;

            *state = 11;
        } else if (vs_mainmenu_ready()) {
            toggleMenuUi(0);

            secondaryTitleAnimationStep = 0;
            itemCategoryIconsAnimationStep = 0;
            statusCommandAnimationStep = 0;
            selectedItemCategoryIconOnTop = 0;

            renderAshley(1);
            itemNavigation(1);

            *state = itemsTop;
        }
        break;

    case quit:
        vs_mainMenu_toggleBackgroundFade(0);
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (vs_mainmenu_ready() && vs_mainMenu_ensureItemTextUnloaded()) {
            *state = none;
            return 1;
        }

        break;

    case quitToBattle:
        func_8008A4DC(1);
        toggleMenuUi(0);
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        func_800CB654(0);

        D_800EB9B0 = 0;

        renderAshley(2);

        D_80109710 = 10;
        *state = 11;

        break;

    case 11:
        vs_mainMenu_toggleBackgroundFade(0);
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if (D_80109710 != 0) {
            --D_80109710;
            break;
        }

        if (vs_mainmenu_ready() && vs_mainMenu_ensureItemTextUnloaded()) {
            vs_battle_menuState.currentMenu = vsMenuIdItems;
            *state = none;
            return 1;
        }

        break;

    case 12:
        vs_mainMenu_toggleBackgroundFade(0);
        vs_mainMenu_dismissInformationBox();
        vs_mainMenu_setMenuCommand(menuActionNone);

        if ((vs_mainMenu_backgroundFadeStep == 0)
            && vs_mainMenu_ensureItemTextUnloaded()) {

            vs_battle_menuResult.result = menuResultItem;
            temp_a1_2 = vs_battle_menuState.currentMenu;
            vs_battle_menuState.currentMenu = vsMenuIdItems;
            vs_battle_menuState.returnState = temp_a1_2;
            *state = none;

            return 1;
        }

        break;

    case resumeAfterItem:
        D_80109649 = 1;
        *state = none;

        break;
    }

    if (secondaryTitleEnabled != 0) {
        if (secondaryTitleAnimationStep < 10) {
            ++secondaryTitleAnimationStep;
        }
        row = vs_battle_rowAnimationSteps[10 - secondaryTitleAnimationStep];
    } else {
        if (secondaryTitleAnimationStep != 0) {
            --secondaryTitleAnimationStep;
        }
        row = (10 - secondaryTitleAnimationStep) << 5;
    }

    if ((secondaryTitleAnimationStep != 0) && (selectedItemCategoryIconOnTop == 0)) {

        int category = (menuCursorRow(vsSubmenuItemCategory) - 1) & 7;

        vs_MenuItem* menuitem = vs_battle_setMenuItem(menuItemAux1, row + menuTitleX,
            menuSubtitleY, menuTitleWidth, menuItemBgTeal,
            (char*)&menuTextTable[menuTextTable[category]]);
        menuitem->highlighted = 1;

        if (category != 7) {
            menuitem->max = vs_mainMenu_inventoryItemCapacities[category];
            menuitem->count = vs_mainMenu_getItemCount(category, 0);
        }
    }

    renderAshley(0);

    if (itemCategoryIconsEnabled) {
        if (itemCategoryIconsAnimationStep < 4) {
            ++itemCategoryIconsAnimationStep;
        }
    } else if (itemCategoryIconsAnimationStep != 0) {
        --itemCategoryIconsAnimationStep;
    }

    renderItemCategory(itemCategoryIconsAnimationStep, selectedItemCategoryIconOnTop);

    if (statusCommandState) {
        if (statusCommandAnimationStep < 10) {
            ++statusCommandAnimationStep;
        }
        row = vs_battle_rowAnimationSteps[10 - statusCommandAnimationStep];
    } else {
        if (statusCommandAnimationStep != 0) {
            --statusCommandAnimationStep;
        }
        row = (10 - statusCommandAnimationStep) << 5;
    }

    if (statusCommandAnimationStep != 0) {
        vs_mainmenu_renderButtonBackground(16 - row, 38, 88, 10);
        vs_mainmenu_renderButton(buttonIdSquare, 8 - row, 36, NULL);
        vs_battle_renderTextRawColor("STATUS", vs_getXY(28 - row, 38),
            vs_getRGB888(32, 32, 32) << statusCommandState, NULL);
    }

    return 0;
}

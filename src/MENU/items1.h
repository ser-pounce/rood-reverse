#include "common.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "build/assets/MENU/ITEMHELP.BIN.h"
#include "gpu.h"
#include "vs_string.h"
#include <libetc.h>
#include <limits.h>

static int itemPaging(int items, int page);
static void startMenuTransition(int id);
static void continueMenuTransition(int id);

static int ashleyYOffset = 0;
static int ashleyRenderState = 0;
extern char secondaryTitleEnabled;
extern char itemCategoryIconsEnabled;
extern char statusCommandState;

static void initMenuLayout(int selectedItem, int classAffinityType)
{
    ashleyRenderState = 1;
    itemCategoryIconsEnabled = 0;
    statusCommandState = 0;

    continueMenuTransition(selectedItem);
    vs_mainMenu_drawClassAffinityType(classAffinityType);
    vs_mainMenu_renderEquipStats(1);
}

/**
 * Updates the UI after a new page is selected with L1 / R1
 */
static void switchItemStatusPage(int row, char const* text[], u_int rowType, int page)
{
    vs_MenuItem* menuItem;

    vs_battle_playMenuChangeSfx();

    menuItem = vs_battle_setMenuItem(row, 155, menuTopY, 165, menuItemBgBlue, text[0]);
    menuItem->highlighted = 1;
    menuItem->rowIcon = (rowType >> 0x1A);
    menuItem->material = (rowType >> 0x10) & 7;

    vs_mainmenu_setInformationMessage(text[1]);
    vs_battle_getMenuItem(menuItemAux1)->itemPage = page + 1;
}

/**
 * Combined method for setting the cursor memory and mapping the
 * item ID to a row index.
 */
static int getItemIndex(int itemCategory, int itemId)
{
    menuCursorRow(vsSubmenuItemList(itemCategory)) = 0;
    menuCursorPage(itemCategory + 30) = itemId;
    return vs_mainMenu_inventoryIndices[itemCategory][itemId];
}

static char secondaryTitleAnimationStep;
static char itemCategoryIconsAnimationStep;
static char statusCommandAnimationStep;
static char selectedItemCategoryIconOnTop;
static int exitToBattle;

/**
 * Restores items view.
 *
 * @param clearDpPp Set to 1 if status view has DP and PP bars
 */
static void exitStatusView(int clearDpPp)
{
    vs_battle_playMenuLeaveSfx();
    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
    vs_mainMenu_menuItemFlyoutLeft(-1);
    vs_mainMenu_drawClassAffinityType(-1);
    vs_mainMenu_renderEquipStats(2);

    selectedItemCategoryIconOnTop = 2;
    exitToBattle = vs_main_buttonsPressed.all & PADRup;

    if (clearDpPp != 0) {
        vs_mainMenu_renderDpPpBars(4);
    }
}

/**
 * Manages and displays the status view for weapons.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int weaponStatusView(int itemInfo)
{
    enum state { init, initWeapon, manageInput, returnMenuReady };

    static char state;
    static char initRow;
    static char itemRow;
    static u_char itemIndex;
    static char _;

    char const* menuText[2];
    int rowType;
    int newIndex;
    int i;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        _ = 0;
        initRow = 0;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            initMenuLayout(itemRow, 7);
            vs_mainMenu_setStatsFromWeapon(vs_main_inventoryIndices.weapons[itemIndex]);
            vs_mainMenu_renderDpPpBars(3);
            state = initWeapon;
        }
        break;

    case initWeapon:
        if (initRow < 10) {
            if (++initRow < 6) {
                vs_mainMenu_initWeaponDetailsRow(
                    initRow, vs_main_inventoryIndices.weapons[itemIndex], 1);
                return 0;
            }
            break;
        }

        state = manageInput;
        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(1);
            state = 3;
            break;
        }

        newIndex = itemPaging(0, itemIndex);

        if (newIndex != itemIndex) {
            int weaponToDisplay;

            itemIndex = newIndex;
            weaponToDisplay = getItemIndex(0, newIndex);

            vs_mainMenu_setWeaponRowFromInventory(
                &vs_main_inventory.weapons[weaponToDisplay - 1], menuText, &rowType,
                vs_battle_stringBuf);

            do {
                vs_mainMenu_setStatsFromWeapon(weaponToDisplay);
                switchItemStatusPage(itemRow, menuText, rowType, newIndex);

                for (i = 1; i < 6; ++i) {
                    vs_mainMenu_initWeaponDetailsRow(
                        i, vs_main_inventoryIndices.weapons[newIndex], 0);
                }
            } while (0);
        }
        break;

    case returnMenuReady:
        return vs_mainmenu_ready();
    }

    return 0;
}

/**
 * Manages and displays the status view for blades.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int bladeStatusView(int itemInfo)
{
    enum state { init, wait, manageInput, returnMenuReady };

    static char state;
    static char animationTimer;
    static char itemRow;
    static u_char itemIndex;

    char const* menuText[2];
    int rowType;
    int newIndex;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        animationTimer = 10;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if ((state == 0) && (vs_mainmenu_ready() != 0)) {
            initMenuLayout(itemRow, 3);
            vs_mainMenu_setStatsFromBlade(vs_main_inventoryIndices.blades[itemIndex]);
            vs_mainMenu_renderDpPpBars(3);
            state = wait;
        }
        break;

    case wait:
        if (animationTimer != 0) {
            --animationTimer;
        } else {
            state = manageInput;
        }
        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(1);
            state = returnMenuReady;
            break;
        }

        newIndex = itemPaging(1, (int)itemIndex);

        if (newIndex != itemIndex) {
            int bladeToDisplay;

            itemIndex = newIndex;
            bladeToDisplay = getItemIndex(1, newIndex);

            vs_mainMenu_setBladeRow(&vs_main_inventory.blades[bladeToDisplay - 1],
                menuText, &rowType, vs_battle_stringBuf);
            vs_mainMenu_setStatsFromBlade(bladeToDisplay);
            switchItemStatusPage(itemRow, menuText, rowType, newIndex);
        }
        break;

    case returnMenuReady:
        return vs_mainmenu_ready();
    }

    return 0;
}

/**
 * Manages and displays the status view for grips.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int gripStatusView(int itemInfo)
{
    enum state { init, wait, manageInput, returnMenuReady };

    static char* gemSlotCountBuf = "X     0";

    static char state;
    static char animationTimer;
    static char itemRow;
    static u_char itemIndex;
    static char _;

    char const* menuText[2];
    int rowType;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        _ = 0;
        animationTimer = 0;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            initMenuLayout(itemRow, 4);
            vs_mainMenu_setStatsFromGrip(vs_main_inventoryIndices.grips[itemIndex]);
            state = wait;
        }
        break;

    case wait:
        if (animationTimer < 10) {
            ++animationTimer;
        } else {
            state = manageInput;
        }
        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(0);
            state = returnMenuReady;
        } else {
            int newIndex = itemPaging(2, itemIndex);

            if (newIndex != itemIndex) {
                int gripToDisplay;
                itemIndex = newIndex;
                gripToDisplay = getItemIndex(2, newIndex);

                vs_mainMenu_setGripRow(&vs_main_inventory.grips[gripToDisplay - 1],
                    menuText, &rowType, vs_battle_stringBuf);

                vs_mainMenu_setStatsFromGrip(gripToDisplay);
                switchItemStatusPage(itemRow, menuText, rowType, newIndex);
            }
        }

        // BUG: rodata .write
        gemSlotCountBuf[6] =
            vs_main_inventory.grips[vs_main_inventoryIndices.grips[itemIndex] - 1]
                .gemSlots
            + '0';

        vs_mainMenu_renderMenuRowIcon(mainMenuIconGem | (1 << 8), 256, 32);
        vs_battle_renderTextRaw(gemSlotCountBuf, vs_getXY(280, 36), NULL);

        break;

    case 3:
        return vs_mainmenu_ready();
    }
    return 0;
}

/**
 * Manages and displays the status view for shields.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int shieldStatusView(int itemInfo)
{
    enum state { init, initShield, manageInput, returnMenuReady };

    static char state;
    static char initRow;
    static char itemRow;
    static u_char itemIndex;
    static char _;

    char const* menuText[2];
    int rowType;
    int newIndex;
    int i;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        _ = 0;
        initRow = 0;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            initMenuLayout(itemRow, 7);
            vs_mainMenu_setStatsFromShield(vs_main_inventoryIndices.shields[itemIndex]);
            vs_mainMenu_renderDpPpBars(3);

            state = initShield;
        }
        break;

    case initShield:
        if (initRow < 10) {

            ++initRow;

            if (initRow < 4) {
                vs_mainMenu_initShieldDetailsRow(
                    initRow, vs_main_inventoryIndices.shields[itemIndex], 1);
            }
            break;
        }

        if (vs_mainmenu_ready() != 0) {
            state = manageInput;
        }

        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(1);
            state = returnMenuReady;
            break;
        }

        newIndex = itemPaging(3, itemIndex);

        if (newIndex != itemIndex) {
            itemIndex = newIndex;
            i = getItemIndex(3, newIndex);

            vs_mainMenu_setShieldRowFromInventory(&vs_main_inventory.shields[i - 1],
                menuText, &rowType, vs_battle_stringBuf);

            vs_mainMenu_setStatsFromShield(i);
            switchItemStatusPage(itemRow, menuText, rowType, newIndex);

            for (i = 1; i < 4; ++i) {
                vs_mainMenu_initShieldDetailsRow(
                    i, vs_main_inventoryIndices.shields[newIndex], 0);
            }
        }

        break;

    case returnMenuReady:
        return vs_mainmenu_ready();
    }

    return 0;
}

/**
 * Manages and displays the status view for armor.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int armorStatusView(int itemInfo)
{
    enum state { init, wait, manageInput, returnMenuReady };

    static char status;
    static char animationTimer;
    static char itemRow;
    static u_char itemIndex;

    char const* menuText[2];
    int rowType;
    int newIndex;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        animationTimer = 10;
        status = 0;

        return 0;
    }

    switch (status) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            initMenuLayout(itemRow, 7);
            vs_mainMenu_setStatsFromArmor(vs_main_inventoryIndices.armor[itemIndex]);
            if (vs_main_inventory.armor[vs_main_inventoryIndices.armor[itemIndex] - 1]
                    .category
                != 7) {
                vs_mainMenu_renderDpPpBars(1);
            }

            status = wait;
        }
        break;

    case wait:
        if (animationTimer != 0) {
            --animationTimer;
        } else {
            status = manageInput;
        }
        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(1);
            status = returnMenuReady;

            break;
        }

        newIndex = itemPaging(4, itemIndex);

        if (newIndex != itemIndex) {
            int armorToDisplay;

            itemIndex = newIndex;
            armorToDisplay = getItemIndex(4, newIndex);

            vs_mainMenu_setArmorRowFromInventory(
                &vs_main_inventory.armor[armorToDisplay - 1], menuText, &rowType,
                vs_battle_stringBuf);
            vs_mainMenu_setStatsFromArmor(armorToDisplay);
            switchItemStatusPage(itemRow, menuText, rowType, newIndex);

            return 0;
        }

        break;

    case returnMenuReady:
        return vs_mainmenu_ready();
    }

    return 0;
}

/**
 * Manages and displays the status view for gems.
 *
 * @param itemInfo Packed value
 * - Bits 0-7: Inventory index
 * - Bits 8+: Row in current view
 * @return The value of vs_mainmenu_ready if itemInfo == 0, 0 otherwise.
 */
static int gemStatusView(int itemInfo)
{
    enum state { init, wait, manageInput, returnMenuReady };

    static char state;
    static char animationTimer;
    static char itemRow;
    static u_char itemIndex;

    char const* menuText[2];
    int rowType;
    int newIndex;

    if (itemInfo != 0) {
        itemRow = itemInfo >> 8;
        itemIndex = (itemInfo - 1) & 0xFF;

        startMenuTransition(itemRow);

        animationTimer = 10;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            initMenuLayout(itemRow, 3);
            vs_mainMenu_setStatsFromGem(vs_main_inventoryIndices.gems[itemIndex]);

            state = wait;
        }
        break;

    case wait:
        if (animationTimer != 0) {
            --animationTimer;
        } else {
            state = manageInput;
        }
        break;

    case manageInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            exitStatusView(0);

            state = returnMenuReady;
            exitToBattle = vs_main_buttonsPressed.all & PADRup;

            break;
        }

        newIndex = itemPaging(5, itemIndex);

        if (newIndex != itemIndex) {
            int gemToDisplay;

            itemIndex = newIndex;
            gemToDisplay = getItemIndex(5, newIndex);

            vs_mainMenu_setGemRow(&vs_main_inventory.gems[gemToDisplay - 1], menuText,
                &rowType, vs_battle_stringBuf);
            vs_mainMenu_setStatsFromGem(gemToDisplay);
            switchItemStatusPage(itemRow, menuText, rowType, newIndex);

            return 0;
        }

        break;

    case returnMenuReady:
        return vs_mainmenu_ready();
    }

    return 0;
}

/**
 * Invokes the status view for the selected item category.
 *
 * @param itemInfo Packed value:
 * - Bits 0-3: Item category
 * - Bits 4+: Page to display
 * @return int
 */
static int itemStatusDispatcher(int itemInfo)
{
    static int (*statusViewDispatch[])(int) = { weaponStatusView, bladeStatusView,
        gripStatusView, shieldStatusView, armorStatusView, gemStatusView };

    static u_char itemCategory;

    int page = 0;
    int new_var;

    if (itemInfo != 0) {
        page = itemInfo >> 4;
        itemCategory = itemInfo & 0xF;
        selectedItemCategoryIconOnTop = 1;
        exitToBattle = 0;

        vs_mainMenu_resetStatusViewCursor();
        vs_battle_getMenuItem(menuItemAux1)->itemPage = page & 0xFF;
        vs_mainMenu_setMenuCommand(menuActionNone);
    }

    page = statusViewDispatch[itemCategory](page);
    new_var = page != 0;

    if (new_var) {
        if (exitToBattle == 0) {
            itemCategoryIconsEnabled = 1;
            selectedItemCategoryIconOnTop = 0;
            statusCommandState = 1;
            ashleyRenderState = 0;

            vs_mainMenu_setMenuCommand(menuActionMenu);

            return page;
        }

        return menuSelectionQuit;
    }

    if (vs_mainmenu_ready() != 0) {

        vs_mainMenu_cursorColor = vs_mainMenu_selectedStatusViewElement != 9;

        vs_mainMenu_renderTabNavigation(1);
        vs_mainMenu_renderStatusView();
    }

    return page;
}

/**
 * Maps a numerical value to a weapon stat.
 *
 * @param stat Must be in the range 0-24
 */
static int getWeaponStatValue(int stat, vs_Weapon* weapon)
{
    switch (stat) {
    case 0:
        return -weapon->blade.category;
    case 1:
        return -weapon->blade.material;
    case 2:
        return weapon->range.x;
    case 3:
        return -weapon->damageType;
    case 4:
        return weapon->currentDp;
    case 5:
        return weapon->maxDp;
    case 6:
        return weapon->currentPp;
    case 7:
        return weapon->maxPp;
    case 8:
        return weapon->currentStr;
    case 9:
        return weapon->currentInt;
    case 10:
        return weapon->currentAgility;
    default:
        if (stat >= 17) {
            return weapon->classAffinity.affinity.buffed[stat - 17];
        }
        return weapon->classAffinity.class.buffed[stat - 11];
    }
}

/**
 * Sorts weapons by the selected stat.
 */
static void sortWeapons(int stat)
{
    vs_Weapon weaponStats;
    char sortedIndices[8];
    int i;
    int sortedPos;

    vs_InventoryWeapon* weapon = vs_main_inventory.weapons;
    char* indices = vs_main_inventoryIndices.weapons;

    vs_battle_rMemzero(sortedIndices, 8);

    sortedPos = 0;

    while (1) {
        int index;
        int maxValue = -INT_MAX - 1;

        for (i = 0; i < 8; ++i) {
            index = indices[i];

            if (index != 0) {
                int value;

                vs_battle_applyWeapon(&weaponStats, &weapon[index - 1]);

                value = getWeaponStatValue(stat, &weaponStats);

                if (maxValue < value) {
                    maxValue = value;
                }
            }
        }

        if (maxValue == -INT_MAX - 1) {
            break;
        }

        for (i = 0; i < 8; ++i) {
            index = indices[i];

            if (index != 0) {

                vs_battle_applyWeapon(&weaponStats, &weapon[index - 1]);

                if (getWeaponStatValue(stat, &weaponStats) == maxValue) {
                    sortedIndices[sortedPos++] = index;
                    indices[i] = 0;
                }
            }
        }
    }

    vs_battle_memcpy(indices, sortedIndices, 8);
}

/**
 * Maps a numerical value to a shield stat.
 *
 * @param stat Must be in the disjoint range 0-10 | 27-43
 */
static int getShieldStatValue(int stat, vs_Shield* shield)
{
    switch (stat) {
    case 1:
        return -shield->base.material;
    case 4:
        return shield->currentDp;
    case 5:
        return shield->maxDp;
    case 6:
        return shield->currentPp;
    case 7:
        return shield->maxPp;
    case 8:
        return shield->currentStr;
    case 9:
        return shield->currentInt;
    case 10:
        return shield->currentAgility;
    default:
        if (stat < 33) {
            return shield->classAffinity.class.buffed[stat - 27];
        }

        if (stat > 39) {
            return shield->damageTypeValues[stat - 39];
        }

        return shield->classAffinity.affinity.buffed[stat - 33];
    }
}

/**
 * Sorts shields by the selected stat.
 */
static void sortShields(int stat)
{
    vs_Shield shieldStats;
    char sortedIndices[8];
    int i;
    int sortedPos;

    vs_InventoryShield* shield = &vs_main_inventory.shields[0];
    char* indices = vs_main_inventoryIndices.shields;

    vs_battle_rMemzero(sortedIndices, sizeof sortedIndices);

    sortedPos = 0;

    while (1) {
        int index;
        int maxValue = -INT_MAX - 1;

        for (i = 0; i < 8; ++i) {
            int value;
            index = indices[i];

            if (index != 0) {

                vs_battle_applyShield(&shieldStats, &shield[index - 1]);

                value = getShieldStatValue(stat, &shieldStats);

                if (maxValue < value) {
                    maxValue = value;
                }
            }
        }

        if (maxValue == -INT_MAX - 1) {
            break;
        }

        for (i = 0; i < 8; ++i) {
            index = indices[i];

            if (index != 0) {

                vs_battle_applyShield(&shieldStats, &shield[index - 1]);

                if (getShieldStatValue(stat, &shieldStats) == maxValue) {
                    sortedIndices[sortedPos++] = index;
                    indices[i] = 0;
                }
            }
        }
    }

    vs_battle_memcpy(indices, sortedIndices, 8);
}

/**
 * Maps a numerical value to a misc item stat.
 *
 * @param stat 0 = ID, count otherwise.
 */
static int getMiscStatValue(int stat, vs_InventoryMisc* misc)
{
    if (stat == 0) {
        return -misc->id;
    }
    return misc->count;
}

/**
 * Sorts misc items by the selected stat.
 */
static void sortMisc(int stat)
{
    char sortedIndices[64];
    int i;
    int sortedPos;

    vs_InventoryMisc* misc = vs_main_inventory.misc;
    char* indices = vs_main_inventoryIndices.misc;

    vs_battle_rMemzero(sortedIndices, sizeof sortedIndices);
    sortedPos = 0;

    while (1) {
        int index;
        int maxValue = -INT_MAX - 1;

        for (i = 0; i < 0x40; ++i) {
            index = indices[i];

            if (index != 0) {
                int value = getMiscStatValue(stat, &misc[index - 1]);

                if (maxValue < value) {
                    maxValue = value;
                }
            }
        }

        if (maxValue == -INT_MAX - 1) {
            break;
        }

        for (i = 0; i < 0x40; ++i) {
            index = indices[i];

            if ((index != 0) && (getMiscStatValue(stat, &misc[index - 1]) == maxValue)) {
                sortedIndices[sortedPos++] = index;
                indices[i] = 0;
            }
        }
    }

    vs_battle_memcpy(indices, sortedIndices, sizeof sortedIndices);
}

/**
 * Maps a numerical value to an equipment stat.
 *
 * @param stat Must be in the range 0-42
 */
static int getEquipmentStatValue(int stat, vs_Equipment* equipment)
{
    switch (stat) {
    case 0:
        return -equipment->category;
    case 1:
        return -equipment->material;
    case 2:
        return equipment->range.x;
    case 3:
        return -equipment->damageType;
    case 4:
        return equipment->currentDp;
    case 5:
        return equipment->maxDp;
    case 6:
        return equipment->currentPp;
    case 7:
        return equipment->maxPp;
    case 8:
        return equipment->strength;
    case 9:
        return equipment->intelligence;
    case 10:
        return equipment->agility;
    default:
        if (stat >= 27) {
            stat -= 16;
        }

        if (stat < 17) {
            return equipment->classes[stat - 11];
        }

        if (stat > 23) {
            return equipment->damageTypeValues[stat - 23];
        }

        return equipment->affinities[stat - 17];
    }
}

/**
 * Copies equipment for the selected category.
 */
static void copyEquipment(vs_Equipment* equipment, int itemCategory, int itemIndex)
{
    switch (itemCategory) {
    case itemCategoryBlade:
        vs_battle_copyInventoryBladeStats(
            equipment, &vs_main_inventory.blades[itemIndex]);
        return;
    case itemCategoryGrip:
        vs_battle_copyInventoryGripStats(equipment, &vs_main_inventory.grips[itemIndex]);
        return;
    case itemCategoryArmor:
        vs_battle_copyInventoryArmorStats(equipment, &vs_main_inventory.armor[itemIndex]);
        return;
    case itemCategoryGem:
        vs_battle_copyInventoryGemStats(equipment, &vs_main_inventory.gems[itemIndex]);
        return;
    }
}

/**
 * Sorts equipment by the selected stat.
 */
static void sortEquipment(int itemCategory, int stat)
{
    vs_Equipment equipment;
    int i;
    int sortedPos = 0;
    int capacity = vs_mainMenu_inventoryItemCapacities[itemCategory];
    {
        char sortedIndices[capacity];
        char* indices = vs_mainMenu_inventoryIndices[itemCategory];

        vs_battle_rMemzero(sortedIndices, capacity);

        while (1) {
            int index;
            int maxValue = -INT_MAX - 1;

            for (i = 0; i < capacity; ++i) {
                index = indices[i];

                if (index != 0) {
                    int value;

                    copyEquipment(&equipment, itemCategory, index - 1);

                    value = getEquipmentStatValue(stat, &equipment);

                    if (maxValue < value) {
                        maxValue = value;
                    }
                }
            }

            if (maxValue == -INT_MAX - 1) {
                break;
            }

            for (i = 0; i < capacity; ++i) {
                index = indices[i];

                if (index != 0) {

                    copyEquipment(&equipment, itemCategory, index - 1);

                    if (getEquipmentStatValue(stat, &equipment) == maxValue) {
                        sortedIndices[sortedPos++] = index;
                        indices[i] = 0;
                    }
                }
            }
        }

        vs_battle_memcpy(indices, sortedIndices, capacity);
    }
}

/**
 * Dispatches category-based sort.
 *
 * @return The stat used for sorting, negative if user cancelled, 0 otherwise.
 */
static int sortItems(int initItemCategory)
{
    enum state { init, sort };

    static u_char weaponSortStats[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
        15, 16, 17, 18, 19, 20, 21, 22, 23 };
    static u_char bladeSortStats[] = { 0, 8, 9, 10, 24, 25, 26 };
    static u_char gripSortStats[] = { 1, 4, 5, 6, 7, 8, 9, 10, 40, 41, 42, 27, 28, 29, 30,
        31, 32, 33, 34, 35, 36, 37, 38, 39 };
    static u_char shieldSortStats[] = { 0, 1, 4, 5, 8, 9, 10, 40, 41, 42, 27, 28, 29, 30,
        31, 32, 33, 34, 35, 36, 37, 38, 39 };
    static u_char equipmentSortStats[] = { 8, 9, 10, 27, 28, 29, 30, 31, 32, 33, 34, 35,
        36, 37, 38, 39 };
    static u_char miscSortStats[] = { 0, 56 };

    static u_char sortStatSizes[] = { sizeof weaponSortStats, sizeof weaponSortStats,
        sizeof bladeSortStats, sizeof gripSortStats, sizeof shieldSortStats,
        sizeof equipmentSortStats, sizeof miscSortStats };

    static u_char* sortStats[] = { weaponSortStats, weaponSortStats, bladeSortStats,
        gripSortStats, shieldSortStats, equipmentSortStats, miscSortStats };

    static u_char state;
    static u_char itemCategory;

    enum { ROWS = 24 };
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    int i;

    if (initItemCategory != 0) {
        itemCategory = initItemCategory - 1;
        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            u_char* categoryStats = sortStats[itemCategory];

            for (i = 0; i < sortStatSizes[itemCategory]; ++i) {
                menuText[i * 2] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [categoryStats[i] * 2 + VS_ITEMHELP_BIN_INDEX_sortRange - 4]];
                menuText[i * 2 + 1] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [categoryStats[i] * 2 + VS_ITEMHELP_BIN_INDEX_sortRangeDesc - 4]];
                rowTypes[i] = 0;
            }

            vs_mainMenu_addMenuActions(
                i, itemCategory + actionMenuSort, menuText, rowTypes);

            state = 1;
        }
        break;

    case sort:
        vs_mainMenu_renderItemActionMenu();

        i = vs_mainMenu_actionInputProcessed();

        if ((i + 1) != 0) {
            if (i >= 0) {
                vs_battle_playMenuSelectSfx();

                switch (itemCategory) {
                case itemCategoryWeapon:
                    sortWeapons(weaponSortStats[i]);
                    break;

                case itemCategoryShield:
                    sortShields(gripSortStats[i]);
                    break;

                case itemCategoryMisc:
                    sortMisc(miscSortStats[i]);
                    break;

                default:
                    sortEquipment(itemCategory, sortStats[itemCategory][i]);
                    break;
                }
            } else {
                vs_battle_playMenuLeaveSfx();
            }

            return i + 1;
        }

        break;
    }

    return 0;
}

/**
 * Sets up and processes discarding one or more items.
 *
 * @param params Packed value for initialization:
 *
 * - Bits 0-7: Selected item
 *
 * - Bits 8-15: Item category
 *
 * - Bit 16: Type of discard: 0 = single, 1 = multiple
 *
 * @return Row discarded, negative on user cancel, 0 otherwise.
 */
static int discardMenu(int params)
{
#pragma vsstring(start)

    enum state {
        init,
        discardOneInit,
        discardMultipleInit,
        discardOne,
        clearTemplate,
        determineDiscardAmount,
        discardMultipleConfirm,
        discardMultiple
    };

    static char discardTemplate[] = "|>48|000/000\0";
    static char discardSteps[] = { 1, 10, 100 };
    static char cursorBrightness = 0;

    static char state;
    static char itemCategory;
    static char selectedItem;
    static char discardType;
    static u_char discardStep;
    static char discardCount;
    static char maxAmount;

    enum { ROWS = 2 };
    char const* menuText[ROWS * 2];
    int rowTypes[ROWS];
    int i;
    vs_MenuItem* menuItem;
    int nextStep;
    int nextCount;

    if (params != 0) {
        discardType = params >> 16;
        itemCategory = params >> 8;
        selectedItem = params & 0xFF;

        vs_battle_initInformationTextBox(1);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [discardType + VS_ITEMHELP_BIN_INDEX_discardConfirm]]);

        state = init;

        return 0;
    }

    switch (state) {
    case init:
        if (vs_battle_textBoxes[7].unk0.done) {
            if (vs_mainmenu_ready() != 0) {
                state = ((discardType & 1) + discardOneInit);
            }
        }
        break;

    case discardOneInit:
        for (i = 0; i < ROWS; ++i) {

            menuText[i * 2] = (char*)&vs_mainMenu_itemHelp
                [vs_mainMenu_itemHelp[i + VS_ITEMHELP_BIN_INDEX_confirmYes]];
            menuText[i * 2 + 1] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [discardType + VS_ITEMHELP_BIN_INDEX_discardConfirm]];
            rowTypes[i] = 0;
        }

        vs_mainMenu_addMenuActions(ROWS, actionMenuDiscard, menuText, rowTypes);

        state = discardOne;
        break;

    case discardMultipleInit:
        maxAmount = vs_main_inventory.misc[selectedItem - 1].count;

        i = vs_battle_toBCD(maxAmount);

        discardTemplate[8] = i & 0xF;

        i = vs_battle_toBCD(i >> 4);

        discardTemplate[7] = i & 0xF;
        discardTemplate[6] = i >> 4;

        for (i = 2; i < 5; ++i) {
            discardTemplate[i] = '0';
        }

        menuItem = vs_battle_setMenuItem(menuItemsSecondary + 2, -126, 130, menuRowWidth,
            menuItemBgBlue, discardTemplate);
        menuItem->state = menuItemStateSlideLeftEdge;
        menuItem->targetPosition = 0;

        discardStep = 0;
        discardCount = 0;
        state = clearTemplate;
        break;

    case discardOne:
        vs_mainMenu_renderItemActionMenu();
        i = vs_mainMenu_actionInputProcessed() + 1;

        if (i != 0) {
            if (i == 1) {
                vs_main_playSfxDefault(0x7E, 28);
                vs_mainMenu_initItem(itemCategory, selectedItem);
            } else {
                vs_battle_playMenuLeaveSfx();
            }
            return i;
        }

        break;

    case clearTemplate:
        if (vs_mainmenu_ready() == 0) {
            break;
        }

        for (i = 2; i < 5; ++i) {
            discardTemplate[i] = ' ';
        }

        vs_battle_setMenuItem(menuItemsSecondary + 2, 0, 130, menuRowWidth,
            menuItemBgBlue, discardTemplate);

        state = determineDiscardAmount;
        // Fallthrough

    case determineDiscardAmount:
        if (vs_main_buttonsPressed.all & (PADRup | PADRright | PADRdown)) {

            i = vs_battle_toBCD(discardCount);

            discardTemplate[4] = i & 0xF;

            i = vs_battle_toBCD(i >> 4);

            discardTemplate[3] = i & 0xF;
            discardTemplate[2] = i >> 4;

            vs_battle_setMenuItem(menuItemsSecondary + 2, 0, 130, menuRowWidth,
                menuItemBgBlue, discardTemplate);

            if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {

                vs_battle_playMenuLeaveSfx();

                if (vs_main_buttonsPressed.all & PADRup) {
                    return menuSelectionQuit;
                }

                return menuSelectionCancel;
            }
            if (discardCount == 0) {
                vs_battle_playMenuLeaveSfx();

                return menuSelectionCancel;
            }

            vs_battle_playMenuSelectSfx();

            state = discardMultipleConfirm;
            break;
        }

        i = 0;
        nextStep = nextCount = discardCount;

        if (vs_main_buttonRepeat & PADLup) {
            i = 1;
        }

        if (vs_main_buttonRepeat & PADLdown) {
            --i;
        }

        if (i == 1) {
            nextStep = nextCount + discardSteps[discardStep];
        } else if (i == -1) {
            nextStep = nextCount - discardSteps[discardStep];
        }

        if (nextStep >= 0) {
            if (maxAmount >= nextStep) {
                discardCount = nextStep;
            }
        }

        i = 0;
        nextStep = discardStep;

        if (vs_main_buttonRepeat & PADLright) {
            --i;
        }

        if (vs_main_buttonRepeat & PADLleft) {
            ++i;
        }

        if (i == 1) {
            if ((nextStep & 0xFF) == 2) {
                if (discardCount != maxAmount) {
                    discardCount = maxAmount;
                }
            } else {
                ++discardStep;
            }
        } else if (i == -1) {
            if (!(nextStep & 0xFF)) {
                if (discardCount != 0) {
                    discardCount = 0;
                }
            } else {
                --discardStep;
            }
        }

        if ((nextStep != discardStep) || (nextCount != discardCount)) {
            vs_battle_playMenuChangeSfx();
        }

        vs_battle_setFontStyle(5);

        i = vs_battle_toBCD(discardCount);
        vs_battle_printVariableWidthFontChar(i & 0xF, 66, 130, vs_scratch.frontOt - 3);
        i = vs_battle_toBCD(i >> 4);
        vs_battle_printVariableWidthFontChar(i & 0xF, 60, 130, vs_scratch.frontOt - 3);
        vs_battle_printVariableWidthFontChar(i >> 4, 54, 130, vs_scratch.frontOt - 3);

        cursorBrightness = vs_mainMenu_renderCursor(
            cursorBrightness, (54 - (discardStep * 6)) | (114 << 16));

        break;

    case discardMultipleConfirm:
        if (vs_mainmenu_ready() != 0) {

            char const* menuText[ROWS * 2];
            int rowTypes[ROWS];

            for (i = 0; i < ROWS; ++i) {
                menuText[i * 2] = (char*)&vs_mainMenu_itemHelp
                    [vs_mainMenu_itemHelp[i + VS_ITEMHELP_BIN_INDEX_confirmYes]];
                menuText[i * 2 + 1] =
                    (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardConfirm];
                rowTypes[i] = 0;
            }

            vs_mainMenu_addMenuActions(ROWS, actionMenuDiscard, menuText, rowTypes);
            state = discardMultiple;
        }

        break;

    case discardMultiple:
        vs_mainMenu_renderItemActionMenu();
        i = vs_mainMenu_actionInputProcessed() + 1;

        if (i != 0) {
            if (i == 1) {
                vs_main_playSfxDefault(0x7E, 0x1C);

                if (vs_main_inventory.misc[selectedItem - 1].count == discardCount) {
                    vs_mainMenu_initItem(itemCategory, selectedItem);
                } else {
                    vs_main_inventory.misc[selectedItem - 1].count =
                        vs_main_inventory.misc[selectedItem - 1].count - discardCount;
                }
            } else {
                vs_battle_playMenuLeaveSfx();
            }

            return i;
        }

        break;
    }

    return 0;

#pragma vsstring(end)
}

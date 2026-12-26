#include "common.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/uiEquipment.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "build/assets/MENU/ITEMHELP.BIN.h"
#include "build/assets/MENU/MENUD.PRG/menuText.h"
#include "gpu.h"
#include "scratch.h"
#include "vs_string.h"
#include <libetc.h>
#include <memory.h>
#include <limits.h>

enum copyContainerFlags { copyContainerFlagsCopy = 0x10 };
static int copyContainerItem(int, vs_ContainerData*, int, vs_ContainerData*);
static int func_80106C64(int, char const**, int*, char*);

void vs_menuD_initUiWeapon(
    vs_UiWeapon* target, vs_InventoryWeapon* source, vs_ContainerData* container)
{
    int i;
    vs_WeaponIntermediate* temp = vs_main_allocHeapR(sizeof *temp);
    vs_main_bzero(temp, sizeof *temp);

    if (source != NULL) {
        temp->index = source->index;
        if (source->blade != 0) {
            vs_battle_copyInventoryBladeStats(
                &temp->blade, &container->blades[source->blade - 1]);
            temp->material = container->blades[source->blade - 1].material;
        }

        if (source->grip != 0) {
            vs_battle_copyInventoryGripStats(
                &temp->grip, &container->grips[source->grip - 1]);
        }

        for (i = 0; i < 3; ++i) {
            if (source->gems[i] != 0) {
                vs_battle_copyInventoryGemStats(
                    &temp->gems[i], &container->gems[source->gems[i] - 1]);
            }
        }
    }

    for (i = 0; i < 24; ++i) {
        temp->name[i] = source->name[i];
    }

    vs_battle_applyWeaponStats(target, temp);
    vs_main_freeHeapR(temp);
}

void vs_menuD_initUiShield(
    vs_UiShield* target, vs_InventoryShield* source, vs_ContainerData* container)
{
    int i;
    vs_ShieldIntermediate* temp = vs_main_allocHeapR(sizeof *temp);
    vs_main_bzero(temp, sizeof *temp);

    if (source != NULL) {
        temp->index = source->index;
        vs_battle_copyInventoryArmorStats(&temp->base, &source->base);
        temp->material = source->base.material;

        for (i = 0; i < 3; ++i) {
            if (source->gems[i] != 0) {
                vs_battle_copyInventoryGemStats(
                    &temp->gems[i], &container->gems[(source->gems[i] & 0x7F) - 1]);
            }
        }
    }
    vs_battle_applyShieldStats(target, temp);
    vs_main_freeHeapR(temp);
}

static u_short menuTextTable[] = {
#include "build/assets/MENU/MENUD.PRG/menuText.vsString"
};
static u_short containerItemCapacities[] = { 32, 64, 64, 32, 64, 192, 256, 2 };

static u_short* getContainerIndicesOffset(int itemCategory, vs_Container* container)
{
    int i;
    int offset;

    offset = 0;
    for (i = 0; i < itemCategory; ++i) {
        offset += containerItemCapacities[i];
    }
    return (u_short*)&container->indices + offset;
}

static int getContainerItemIndex(int itemCategory, int index, u_short* indices)
{
    int i;

    for (i = 0; i < containerItemCapacities[itemCategory]; ++i) {
        if (indices[i] == (index + 1)) {
            return i + 1;
        }
    }
    return 0;
}

static void setContainerItemIndex(int itemCategory, int index, u_short* indices)
{
    int i;

    for (i = 0; i < containerItemCapacities[itemCategory]; ++i) {
        if (indices[i] == 0) {
            indices[i] = index + 1;
            return;
        }
    }
}

static void initContainerObject(int itemCategory, int index, vs_ContainerData* container)
{
    int i;

    switch (itemCategory) {
    case itemCategoryWeapon: {
        vs_InventoryWeapon* weapon = &container->weapons[index];

        initContainerObject(1, weapon->blade - 1, container);
        initContainerObject(2, weapon->grip - 1, container);

        for (i = 0; i < 3; ++i) {
            int gem = weapon->gems[i];
            if (gem != 0) {
                initContainerObject(itemCategoryGem, gem - 1, container);
            }
        }

        vs_battle_rMemzero(weapon, sizeof *weapon);
        weapon->index = index + 1;
        break;
    }
    case itemCategoryBlade: {
        vs_InventoryBlade* blade = &container->blades[index];
        vs_battle_rMemzero(blade, sizeof *blade);
        blade->index = index + 1;
        break;
    }
    case itemCategoryGrip: {
        vs_InventoryGrip* grip = &container->grips[index];
        vs_battle_rMemzero(grip, sizeof *grip);
        grip->index = index + 1;
        break;
    }
    case itemCategoryShield: {
        vs_InventoryShield* shield = &container->shields[index];

        for (i = 0; i < 3; ++i) {
            int gem = shield->gems[i];
            if (gem != 0) {
                initContainerObject(itemCategoryGem, gem - 1, container);
            }
        }

        vs_battle_rMemzero(shield, sizeof *shield);
        shield->index = index + 1;
        break;
    }
    case itemCategoryArmor: {
        vs_InventoryArmor* armor = &container->armor[index];
        vs_battle_rMemzero(armor, sizeof *armor);
        armor->index = index + 1;
        break;
    }
    case itemCategoryGem: {
        vs_InventoryGem* gem = &container->gems[index];
        vs_battle_rMemzero(gem, sizeof *gem);
        gem->index = index + 1;
        break;
    }
    case itemCategoryMisc: {
        vs_InventoryMisc* item = &container->misc[index];
        vs_battle_rMemzero(item, sizeof *item);
        item->index = index + 1;
        break;
    }
    }
}

static int getContainerItemId(int type, int index, vs_ContainerData* container)
{
    int ret = 0;

    switch (type) {
    case itemCategoryWeapon:
        ret = container->weapons[index].blade;
        break;
    case itemCategoryBlade:
        ret = container->blades[index].id;
        break;
    case itemCategoryGrip:
        ret = container->grips[index].id;
        break;
    case itemCategoryShield:
        ret = container->shields[index].base.id;
        break;
    case itemCategoryArmor:
        ret = container->armor[index].id;
        break;
    case itemCategoryGem:
        ret = container->gems[index].id;
        break;
    case itemCategoryMisc:
        ret = container->misc[index].id;
        break;
    }
    return ret;
}

static int countContainerItems(int itemCategory, vs_ContainerData* container)
{
    int i;
    int count = 0;

    for (i = 0; i < containerItemCapacities[itemCategory]; ++i) {
        if (getContainerItemId(itemCategory, i, container) != 0) {
            ++count;
        }
    }
    return count;
}

static int getEmptyContainerSlot(int itemCategory, vs_ContainerData* container)
{
    int i;

    for (i = 0; i < containerItemCapacities[itemCategory]; ++i) {
        if (getContainerItemId(itemCategory, i, container) == 0) {
            break;
        }
    }
    return i;
}

static u_char D_80109A7A;
static char D_80109A7B;
static char D_80109A7C;
static char D_80109A7D;
static char D_80109A7E;
static char D_80109A7F;
static char D_80109A80;
static char D_80109A81;
static u_short D_80109A82;
static int D_80109A84;
static vs_Container* D_80109A88;
vs_Container* vs_menuD_containerData;

static void func_801031A0(void)
{
    int i;
    int var_a2;
    vs_ContainerData* container = &vs_menu_inventoryStorage->unk4BB0;

    vs_battle_memcpy(&container->misc, D_80109A88->data.misc, sizeof container->misc);

    for (var_a2 = vs_menu_inventoryStorage->itemsToTransfer[0], i = 0; var_a2 != 0;
        ++i, var_a2 = vs_menu_inventoryStorage->itemsToTransfer[i]) {
        if ((var_a2 >> 8) == itemCategoryMisc) {
            copyContainerItem(copyContainerFlagsCopy | itemCategoryMisc, container,
                (var_a2 - 1) & 0xFF, &vs_menu_inventoryStorage->unk87B0);
        }
    }
}

static void func_80103270(void)
{
    func_801031A0();
    D_80109A82 =
        countContainerItems(itemCategoryMisc, &vs_menu_inventoryStorage->unk4BB0);
}

static int copyContainerItem(int itemCategory, vs_ContainerData* targetContainer,
    int sourceSlot, vs_ContainerData* sourceContainer)
{
    int copyFlag;
    int targetSlot;
    int parentIndex;
    int itemCount;
    int i;
    int subItemCount;
    int index;

    parentIndex = itemCategory >> 8;
    copyFlag = (itemCategory >> 4) & 1;
    itemCategory = itemCategory & 0xF;
    index = 0;
    itemCount = countContainerItems(itemCategory, targetContainer);
    targetSlot = getEmptyContainerSlot(itemCategory, targetContainer);

    switch (itemCategory) {
    case itemCategoryWeapon: {
        vs_InventoryWeapon* source = &sourceContainer->weapons[sourceSlot];
        vs_InventoryWeapon* target = &targetContainer->weapons[targetSlot];

        if (((itemCount != 32)
                && (countContainerItems(itemCategoryBlade, targetContainer) != 64))
            && (countContainerItems(itemCategoryGrip, targetContainer) != 64)) {

            subItemCount = 0;

            for (i = 0; i < 3; ++i) {
                if (source->gems[i] != 0) {
                    ++subItemCount;
                }
            }

            if ((countContainerItems(itemCategoryGem, targetContainer) + subItemCount)
                > 192) {
                break;
            }

            index = targetSlot + 1;

            if (copyFlag != 0) {
                vs_battle_rMemzero(target, sizeof *target);
                target->index = index;
                target->blade = copyContainerItem(
                    (index << 8) | copyContainerFlagsCopy | itemCategoryBlade,
                    targetContainer, source->blade - 1, sourceContainer);
                target->grip = copyContainerItem(
                    (index << 8) | copyContainerFlagsCopy | itemCategoryGrip,
                    targetContainer, source->grip - 1, sourceContainer);
                for (i = 0; i < 3; ++i) {
                    if (source->gems[i] != 0) {
                        target->gems[i] = copyContainerItem(
                            (index << 8) | copyContainerFlagsCopy | itemCategoryGem,
                            targetContainer, source->gems[i] - 1, sourceContainer);
                    }
                }
                vs_battle_rMemcpy(target->name, source->name, sizeof target->name);
            }
        }
        break;
    }
    case itemCategoryBlade: {
        vs_InventoryBlade* source = &sourceContainer->blades[sourceSlot];
        vs_InventoryBlade* target = &targetContainer->blades[targetSlot];

        if (itemCount == 64) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            vs_battle_copyAligned(target, source, sizeof *target);
            target->index = index;
            target->assembledWeaponIndex = parentIndex;
        }
        break;
    }
    case itemCategoryGrip: {
        vs_InventoryGrip* source = &sourceContainer->grips[sourceSlot];
        vs_InventoryGrip* target = &targetContainer->grips[targetSlot];

        if (itemCount == 64) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            vs_battle_copyAligned(target, source, sizeof *target);
            target->index = index;
            target->assembledWeaponIndex = parentIndex;
        }
        break;
    }
    case itemCategoryShield: {
        vs_InventoryShield* source = &sourceContainer->shields[sourceSlot];
        vs_InventoryShield* target = &targetContainer->shields[targetSlot];

        if (itemCount == 32) {
            break;
        }

        subItemCount = 0;

        for (i = 0; i < 3; ++i) {
            if (source->gems[i] != 0) {
                ++subItemCount;
            }
        }

        if ((countContainerItems(itemCategoryGem, targetContainer) + subItemCount)
            > 192) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            vs_battle_rMemzero(target, sizeof *target);
            vs_battle_copyAligned(&target->base, &source->base, sizeof target->base);
            target->index = index;
            for (i = 0; i < 3; ++i) {
                if (source->gems[i] != 0) {
                    target->gems[i] =
                        copyContainerItem(((index | gemTargetShield) << 8)
                                              | copyContainerFlagsCopy | itemCategoryGem,
                            targetContainer, source->gems[i] - 1, sourceContainer);
                }
            }
        }
        break;
    }
    case itemCategoryArmor: {
        vs_InventoryArmor* source = &sourceContainer->armor[sourceSlot];
        vs_InventoryArmor* target = &targetContainer->armor[targetSlot];

        if (itemCount == 64) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            vs_battle_copyAligned(target, source, sizeof *target);
            target->index = index;
        }
        break;
    }
    case itemCategoryGem: {
        vs_InventoryGem* source = &sourceContainer->gems[sourceSlot];
        vs_InventoryGem* target = &targetContainer->gems[targetSlot];

        if (itemCount == 192) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            vs_battle_copyAligned(target, source, sizeof *target);
            target->index = index;
            target->setItemIndex = parentIndex;
        }
        break;
    }
    case itemCategoryMisc: {
        vs_InventoryMisc* target = targetContainer->misc;
        vs_InventoryMisc* source = &sourceContainer->misc[sourceSlot];

        subItemCount = source->count;

        for (i = 0; i < 256; ++i) {
            if (target[i].id == source->id) {
                if (copyFlag != 0) {
                    if ((100 - target[i].count) >= subItemCount) {
                        target[i].count = target[i].count + subItemCount;
                        subItemCount = 0;
                    } else {
                        int v0 = subItemCount - 100;
                        subItemCount = v0 + target[i].count;
                        target[i].count = 100;
                    }
                } else {
                    int v0 = subItemCount - 100;
                    subItemCount = v0 + target[i].count;
                    if (subItemCount < 0) {
                        subItemCount = 0;
                    }
                }
            }
        }

        if (subItemCount == 0) {
            index = 1;
            break;
        }
        if (itemCount == 256) {
            break;
        }

        index = targetSlot + 1;

        if (copyFlag != 0) {
            target[targetSlot].id = source->id;
            target[targetSlot].count = subItemCount;
        }
        break;
    }
    }
    return index;
}

static void defragmentContainerItems(int itemCategory, vs_Container* container)
{
    int i;
    int j;
    int var_a1;
    int source;
    int capacity;
    u_short* indexOffset;

    indexOffset = getContainerIndicesOffset(itemCategory, container);
    capacity = containerItemCapacities[itemCategory];

    for (i = 0; i < capacity; ++i) {
        source = indexOffset[i];
        if ((source != 0)
            && (getContainerItemId(itemCategory, source - 1, &container->data) == 0)) {
            indexOffset[i] = 0;
        }
    }

    i = 0;

    while (1) {
        if (indexOffset[i] != 0) {
            ++i;
            if (i == (capacity - 1)) {
                break;
            }
        } else {
            for (var_a1 = i + 1; var_a1 < capacity; ++var_a1) {
                if (indexOffset[var_a1] != 0) {
                    break;
                }
            }

            if (var_a1 == capacity) {
                break;
            }

            for (j = var_a1; j < capacity; ++j) {
                indexOffset[(j + i) - var_a1] = indexOffset[j];
            }

            for (j = j + (i - var_a1); j < capacity; ++j) {
                indexOffset[j] = 0;
            }
        }
    }

    for (i = 0; i < capacity; ++i) {
        if ((getContainerItemId(itemCategory, i, &container->data) != 0)
            && (getContainerItemIndex(itemCategory, i, indexOffset) == 0)) {
            setContainerItemIndex(itemCategory, i, indexOffset);
        }
    }
}

static void copyInventoryToContainer(void)
{
    int i;

    vs_Inventory* inventory = &vs_main_inventory;
    vs_Container* container = &vs_menu_inventoryStorage->unk105B0;

    vs_battle_rMemzero(&container->data, sizeof container->data);
    vs_battle_rMemzero(&vs_menu_inventoryStorage->unk105B0.indices,
        sizeof vs_menu_inventoryStorage->unk105B0.indices);

    for (i = 0; i < 7; ++i) {
        int j;
        char* sourceIndex = vs_mainMenu_inventoryIndices[i];
        u_short* targetIndex = getContainerIndicesOffset(i, container);

        for (j = 0; j < vs_mainMenu_inventoryItemCapacities[i]; ++j) {
            targetIndex[j] = sourceIndex[j];
        }
    }

    vs_battle_memcpy(
        container->data.weapons, inventory->weapons, sizeof container->data.weapons / 4);
    vs_battle_memcpy(
        container->data.blades, inventory->blades, sizeof container->data.blades / 4);
    vs_battle_memcpy(
        container->data.grips, inventory->grips, sizeof container->data.grips / 4);
    vs_battle_memcpy(
        container->data.shields, inventory->shields, sizeof container->data.shields / 4);
    vs_battle_memcpy(
        container->data.armor, inventory->armor, sizeof container->data.armor / 4);
    vs_battle_memcpy(
        container->data.gems, inventory->gems, sizeof container->data.gems / 4);
    vs_battle_memcpy(
        container->data.misc, inventory->misc, sizeof container->data.misc / 4);
}

static void copyContainerToInventory(void)
{
    int i;

    vs_Container* container = &vs_menu_inventoryStorage->unk105B0;
    vs_Inventory* inventory = &vs_main_inventory;

    for (i = 0; i < 7; ++i) {
        int j;
        int k;
        char* targetIndex = vs_mainMenu_inventoryIndices[i];
        u_short* sourceIndex = getContainerIndicesOffset(i, container);

        for (j = 0; j < 7; ++j) {
            defragmentContainerItems(j, container);
        }

        for (k = 0; k < vs_mainMenu_inventoryItemCapacities[i]; ++k) {
            targetIndex[k] = sourceIndex[k];
        }
    }

    vs_battle_memcpy(
        inventory->weapons, container->data.weapons, sizeof inventory->weapons);
    vs_battle_memcpy(inventory->blades, container->data.blades, sizeof inventory->blades);
    vs_battle_memcpy(inventory->grips, container->data.grips, sizeof inventory->grips);
    vs_battle_memcpy(
        inventory->shields, container->data.shields, sizeof inventory->shields);
    vs_battle_memcpy(inventory->armor, container->data.armor, sizeof inventory->armor);
    vs_battle_memcpy(inventory->gems, container->data.gems, sizeof inventory->gems);
    vs_battle_memcpy(inventory->misc, container->data.misc, sizeof inventory->misc);
}

static int getParentItemIndex(int itemCategory, int index, vs_ContainerData* container)
{
    int parentIndex = 0;

    if (itemCategory == itemCategoryBlade) {
        parentIndex = container->blades[index].assembledWeaponIndex;
    }
    if (itemCategory == itemCategoryGrip) {
        parentIndex = container->grips[index].assembledWeaponIndex;
    }
    if (itemCategory == itemCategoryGem) {
        parentIndex = container->gems[index].setItemIndex;
        if (parentIndex & gemTargetShield) {
            parentIndex = 0;
        }
    }
    return parentIndex;
}

static int getSetShieldIndex(int itemCategory, int index, vs_ContainerData* container)
{
    int parentIndex = 0;

    if (itemCategory == itemCategoryGem) {
        parentIndex = container->gems[index].setItemIndex;
        if (!(container->gems[index].setItemIndex & gemTargetShield)) {
            parentIndex = 0;
        }
    }
    return parentIndex & 0x7F;
}

static void func_80103D50(char arg0)
{
    D_80109A7B = arg0;
    D_80109A7C = arg0;
    D_80109A7D = arg0;
}

static int pollItemNavigation(int itemCategory, int currentSelection)
{
    int previousSelection;
    int count;
    int temp_a0;

    if ((vs_main_buttonsState & (PADL1 | PADR1)) != (PADL1 | PADR1)) {

        previousSelection = currentSelection;
        count = countContainerItems(itemCategory, &vs_menuD_containerData->data);
        temp_a0 = count;

        if (vs_main_buttonRepeat & PADL1) {
            int temp = currentSelection - 1;
            currentSelection = temp + count;
        }

        do {
            if (vs_main_buttonRepeat & PADR1) {
                ++currentSelection;
            }
            if (currentSelection >= temp_a0) {
                currentSelection -= temp_a0;
            }
        } while (0);

        if ((vs_main_buttonsPressed.all & (PADL1 | PADR1))
            && (currentSelection == previousSelection)) {
            vs_battle_playInvalidSfx();
        }
    }
    return currentSelection;
}

static void func_80103E24(int arg0, int arg1)
{
    int i;
    u_long* var_v1;
    vs_MenuItem* temp_v0;

    int temp_s4 = (menuCursorRow(vsSubmenuTransferCategory) - 1) & 7;

    if (arg0 == 4) {
        vs_mainMenu_renderTabNavigation(0);
    }

    arg0 = (arg0 * 8) - 16;

    for (i = 0; i < 8; ++i) {

        int temp_s0 = (((i + 1) & 7) * 0x10) + 0x20;

        if ((i == temp_s4) && (arg1 == 1)) {
            temp_v0 = vs_battle_getMenuItem(menuItemAux1);
            if (temp_s0 >= (temp_v0->x - 0xC)) {
                temp_v0->rowIcon = i + 0x18;
                continue;
            } else {
                var_v1 = vs_battle_setSpriteDefault(0x100010, temp_s0 | 0x100000);
            }
        } else {
            var_v1 = vs_battle_setSpriteDefaultTexPage(
                0x80, temp_s0 | (arg0 << 0x10), 0x100010, vs_scratch.depthOt - 0xC);
        }

        var_v1[4] = (0x78 + i * 0x10) | 0x8000 | (i == temp_s4 ? 0x37FD0000 : 0x37FE0000);
    }
}

static void func_80103F64(int arg0)
{
    vs_MenuItem* menuItem;

    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

    menuItem = vs_battle_getMenuItem(menuItemAux1);
    menuItem->state = menuItemStateSlideY;
    menuItem->targetPosition = menuTopY;

    menuItem = vs_battle_getMenuItem(arg0);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 0x9B;
    menuItem->highlighted = 1;
    menuItem->subText = NULL;
    menuItem->unselectable = 0;
}

static void func_80103FD4(int arg0)
{
    vs_MenuItem* menuItem;

    menuItem = vs_battle_getMenuItem(menuItemAux1);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 0x10;
    menuItem->w = 0xA4;

    menuItem = vs_battle_getMenuItem(arg0);
    menuItem->state = menuItemStateSlideY;
    menuItem->targetPosition = menuTopY;
}

static void func_80104034(int arg0, int arg1)
{
    D_80109A7C = 0;
    D_80109A7D = 0;
    func_80103FD4(arg0);
    vs_mainMenu_drawClassAffinityType(arg1);
    vs_mainMenu_renderEquipStats(1);
}

static void func_80104078(int arg0, char const* arg1[], u_int arg2, int arg3)
{
    vs_MenuItem* menuItem;

    vs_battle_playMenuChangeSfx();
    menuItem = vs_battle_setMenuItem(arg0, 0x9B, menuTopY, 0xA5, menuItemBgBlue, arg1[0]);
    menuItem->highlighted = 1;
    menuItem->rowIcon = (arg2 >> 0x1A);
    menuItem->material = (arg2 >> 0x10) & 7;
    vs_mainmenu_setInformationMessage(arg1[1]);
    vs_battle_getMenuItem(menuItemAux1)->itemPage = arg3 + 1;
}

static int func_80104114(int arg0, int arg1)
{
    menuCursorRow(vsSubmenuTransferItemList(arg0)) = 0;
    menuCursorPage(vsSubmenuTransferItemList(arg0)) = arg1;
    return getContainerIndicesOffset(arg0, vs_menuD_containerData)[arg1];
}

static void func_80104170(int arg0)
{
    vs_battle_playMenuLeaveSfx();
    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
    vs_mainMenu_menuItemFlyoutLeft(-1);
    vs_mainMenu_drawClassAffinityType(-1);
    vs_mainMenu_renderEquipStats(2);
    D_80109A81 = 2;
    D_80109A84 = vs_main_buttonsPressed.all & PADRup;
    if (arg0 != 0) {
        vs_mainMenu_renderDpPpBars(4);
    }
}

static void setWeaponUi(vs_ContainerData* container, char const* rowStrings[],
    int* rowTypes, char* buf, int index)
{
    vs_UiWeapon weapon;

    vs_menuD_initUiWeapon(&weapon, &container->weapons[index], container);
    vs_mainMenu_setWeaponRow(&weapon, rowStrings, rowTypes, buf);
    rowStrings[0] = container->weapons[index].name;
}

static void setShieldUi(vs_ContainerData* container, char const* rowStrings[],
    int* rowTypes, char* buf, int index)
{
    vs_UiShield shield;

    vs_menuD_initUiShield(&shield, &container->shields[index], container);
    vs_mainMenu_setShieldRow(&shield, rowStrings, rowTypes, buf);
}

static int weaponNavigation(int weaponIndex)
{
    static char D_80109A30;
    static char D_80109A31;
    static char D_80109A32;
    static u_char lastSelectedWeapon;
    static char D_80109A34;

    enum state { init, animate, handleInput, exit };

    char const* text[2];
    int rowId;
    int selectedWeapon;
    int i;

    if (weaponIndex != 0) {
        D_80109A32 = weaponIndex >> 8;
        lastSelectedWeapon = weaponIndex - 1;
        func_80103F64(D_80109A32);
        D_80109A34 = 0;
        D_80109A31 = 0;
        D_80109A30 = 0;
        return 0;
    }

    switch (D_80109A30) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A32, 7);
            vs_mainMenu_setStatsFromWeapon(
                vs_menuD_containerData->indices.weapons[lastSelectedWeapon]);
            vs_mainMenu_renderDpPpBars(3);
            D_80109A30 = animate;
        }
        break;
    case animate:
        if (D_80109A31 < 10) {
            ++D_80109A31;
            if (D_80109A31 < 6) {
                vs_mainMenu_initWeaponDetailsRow(D_80109A31,
                    vs_menuD_containerData->indices.weapons[lastSelectedWeapon], 1);
            }
            break;
        }
        D_80109A30 = handleInput;
        break;
    case handleInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(1);
            D_80109A30 = exit;
        } else {
            selectedWeapon = pollItemNavigation(0, lastSelectedWeapon);
            if (selectedWeapon != lastSelectedWeapon) {
                lastSelectedWeapon = selectedWeapon;
                i = func_80104114(0, selectedWeapon);
                setWeaponUi(&vs_menuD_containerData->data, text, &rowId,
                    vs_battle_stringBuf, i - 1);
                vs_mainMenu_setStatsFromWeapon(i);

                func_80104078(D_80109A32, text, rowId, selectedWeapon);
                for (i = 1; i < 6; ++i) {
                    vs_mainMenu_initWeaponDetailsRow(
                        i, vs_menuD_containerData->indices.weapons[selectedWeapon], 0);
                }
            }
        }
        break;
    case exit:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int bladeNavigation(int bladeIndex)
{
    static char D_80109A35;
    static char D_80109A36;
    static char D_80109A37;
    static u_char D_80109A38;

    enum state { init, animate, handleInput, exit };

    char const* text[2];
    int sp18;
    int selectedBlade;
    int temp_v0_3;

    if (bladeIndex != 0) {
        D_80109A37 = bladeIndex >> 8;
        D_80109A38 = bladeIndex - 1;
        func_80103F64(D_80109A37);
        D_80109A36 = 10;
        D_80109A35 = 0;
        return 0;
    }

    switch (D_80109A35) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A37, 3);
            vs_mainMenu_setStatsFromBlade(
                vs_menuD_containerData->indices.blades[D_80109A38]);
            vs_mainMenu_renderDpPpBars(3);
            D_80109A35 = animate;
        }
        break;
    case animate:
        if (D_80109A36 != 0) {
            --D_80109A36;
        } else {
            D_80109A35 = handleInput;
        }
        break;
    case handleInput:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(1);
            D_80109A35 = exit;
        } else {
            selectedBlade = pollItemNavigation(1, D_80109A38);
            if (selectedBlade != D_80109A38) {
                D_80109A38 = selectedBlade;
                temp_v0_3 = func_80104114(1, selectedBlade);
                vs_mainMenu_setBladeRow(
                    &vs_menuD_containerData->data.blades[temp_v0_3 - 1], text, &sp18,
                    vs_battle_stringBuf);
                vs_mainMenu_setStatsFromBlade(temp_v0_3);
                func_80104078(D_80109A37, text, sp18, selectedBlade);
            }
        }
        break;
    case exit:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int gripNavigation(int arg0)
{
    static char* D_80109954 = "X     0";

    static char D_80109A39;
    static char D_80109A3A;
    static char D_80109A3B;
    static u_char D_80109A3C;
    static char D_80109A3D;

    char const* sp10[2];
    int sp18;
    int temp_v0_2;
    int temp_v0_3;

    if (arg0 != 0) {
        D_80109A3B = arg0 >> 8;
        D_80109A3C = arg0 - 1;
        func_80103F64(D_80109A3B);
        D_80109A3D = 0;
        D_80109A3A = 0;
        D_80109A39 = 0;
        return 0;
    }
    switch (D_80109A39) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A3B, 4);
            vs_mainMenu_setStatsFromGrip(
                vs_menuD_containerData->indices.grips[D_80109A3C]);
            D_80109A39 = 1U;
        }
        break;
    case 1:
        if (D_80109A3A < 0xAU) {
            D_80109A3A = (D_80109A3A + 1);
        } else {
            D_80109A39 = 2U;
        }
        break;
    case 2:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(0);
            D_80109A39 = 3U;
        } else {
            temp_v0_2 = pollItemNavigation(2, D_80109A3C);
            if (temp_v0_2 != D_80109A3C) {
                D_80109A3C = temp_v0_2;
                temp_v0_3 = func_80104114(2, temp_v0_2);
                vs_mainMenu_setGripRow(&vs_menuD_containerData->data.grips[temp_v0_3 - 1],
                    sp10, &sp18, vs_battle_stringBuf);
                vs_mainMenu_setStatsFromGrip(temp_v0_3);
                func_80104078(D_80109A3B, sp10, sp18, temp_v0_2);
            }
        }
        // BUG: write to .rodata
        D_80109954[6] = (vs_menuD_containerData->data
                             .grips[vs_menuD_containerData->indices.grips[D_80109A3C] - 1]
                             .gemSlots
                         + 0x30);

        vs_mainMenu_renderMenuRowIcon(mainMenuIconGem | (1 << 8), 256, 32);
        vs_battle_renderTextRaw(D_80109954, vs_getXY(280, 36), NULL);
        break;

    case 3:
        return vs_mainmenu_ready();
    }

    return 0;
}

static int shieldNavigation(int arg0)
{
    static char D_80109A3E;
    static char D_80109A3F;
    static char D_80109A40;
    static u_char D_80109A41;
    static char D_80109A42;

    char const* sp18[2];
    int sp20;
    int temp_v0_2;
    int i;

    if (arg0 != 0) {
        D_80109A40 = arg0 >> 8;
        D_80109A41 = arg0 - 1;
        func_80103F64(D_80109A40);
        D_80109A42 = 0;
        D_80109A3F = 0;
        D_80109A3E = 0;
        return 0;
    }

    switch (D_80109A3E) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A40, 7);
            vs_mainMenu_setStatsFromShield(
                vs_menuD_containerData->indices.shields[D_80109A41]);
            vs_mainMenu_renderDpPpBars(3);
            D_80109A3E = 1;
        }
        break;
    case 1:
        if (D_80109A3F < 10) {
            ++D_80109A3F;
            if (D_80109A3F < 4) {
                vs_mainMenu_initShieldDetailsRow(
                    D_80109A3F, vs_menuD_containerData->indices.shields[D_80109A41], 1);
            }
            break;
        }
        if (vs_mainmenu_ready() != 0) {
            D_80109A3E = 2;
        }
        break;
    case 2:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(1);
            D_80109A3E = 3;
        } else {
            temp_v0_2 = pollItemNavigation(3, D_80109A41);
            if (temp_v0_2 != D_80109A41) {
                D_80109A41 = temp_v0_2;
                i = func_80104114(3, temp_v0_2);
                setShieldUi(&vs_menuD_containerData->data, sp18, &sp20,
                    vs_battle_stringBuf, i - 1);
                vs_mainMenu_setStatsFromShield(i);
                func_80104078(D_80109A40, sp18, sp20, temp_v0_2);
                for (i = 1; i < 4; ++i) {
                    vs_mainMenu_initShieldDetailsRow(
                        i, vs_menuD_containerData->indices.shields[temp_v0_2], 0);
                }
                return 0;
            }
        }
        break;
    case 3:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int armorNavigation(int arg0)
{
    static char D_80109A43;
    static char D_80109A44;
    static char D_80109A45;
    static u_char D_80109A46;

    char const* sp10[2];
    int sp18;
    int temp_v0_2;
    int temp_v0_3;

    if (arg0 != 0) {
        D_80109A45 = arg0 >> 8;
        D_80109A46 = (arg0 - 1);
        func_80103F64(D_80109A45);
        D_80109A44 = 10;
        D_80109A43 = 0;
        return 0;
    }

    switch (D_80109A43) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A45, 7);
            vs_mainMenu_setStatsFromArmor(
                vs_menuD_containerData->indices.armor[D_80109A46]);
            if (vs_main_inventory
                    .armor[vs_menuD_containerData->indices.armor[D_80109A46] - 1]
                    .category
                != 7) {
                vs_mainMenu_renderDpPpBars(1);
            }
            D_80109A43 = 1;
        }
        break;
    case 1:
        if (D_80109A44 != 0) {
            D_80109A44 = (D_80109A44 - 1);
        } else {
            D_80109A43 = 2;
        }
        break;
    case 2:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(1);
            D_80109A43 = 3;
        } else {
            temp_v0_2 = pollItemNavigation(4, D_80109A46);
            if (temp_v0_2 != D_80109A46) {
                D_80109A46 = temp_v0_2;
                temp_v0_3 = func_80104114(4, temp_v0_2);
                vs_mainMenu_setArmorRowFromInventory(
                    &vs_menuD_containerData->data.armor[temp_v0_3 - 1], sp10, &sp18,
                    vs_battle_stringBuf);
                vs_mainMenu_setStatsFromArmor(temp_v0_3);
                func_80104078(D_80109A45, sp10, sp18, temp_v0_2);
            }
        }
        break;
    case 3:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int gemNavigation(int arg0)
{
    static u_char D_80109A47;
    static u_char D_80109A48;
    static u_char D_80109A49;
    static u_char D_80109A4A;

    char const* sp10[2];
    int sp18;
    int temp_v0_2;
    int temp_v0_3;

    if (arg0 != 0) {
        D_80109A49 = arg0 >> 8;
        D_80109A4A = arg0 - 1;
        func_80103F64(D_80109A49);
        D_80109A48 = 10;
        D_80109A47 = 0;
        return 0;
    }

    switch (D_80109A47) {
    case 0:
        if (vs_mainmenu_ready() != 0) {
            func_80104034(D_80109A49, 3);
            vs_mainMenu_setStatsFromGem(vs_menuD_containerData->indices.gems[D_80109A4A]);
            D_80109A47 = 1;
        }
        break;
    case 1:
        if (D_80109A48 != 0) {
            D_80109A48 -= 1;
        } else {
            D_80109A47 = 2;
        }
        break;
    case 2:
        if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
            func_80104170(0);
            D_80109A47 = 3;
            D_80109A84 = vs_main_buttonsPressed.all & 0x10;
        } else {
            temp_v0_2 = pollItemNavigation(5, D_80109A4A);
            if (temp_v0_2 != D_80109A4A) {
                D_80109A4A = temp_v0_2;
                temp_v0_3 = func_80104114(5, temp_v0_2);
                vs_mainMenu_setGemRow(&vs_menuD_containerData->data.gems[temp_v0_3 - 1],
                    sp10, &sp18, vs_battle_stringBuf);
                vs_mainMenu_setStatsFromGem(temp_v0_3);
                func_80104078(D_80109A49, sp10, sp18, temp_v0_2);
            }
        }
        break;
    case 3:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int func_80105008(int arg0)
{
    static int (*D_80109958[])(int) = { weaponNavigation, bladeNavigation, gripNavigation,
        shieldNavigation, armorNavigation, gemNavigation };

    static u_char D_80109A4B;

    int temp_v0;
    int var_s0 = 0;

    if (arg0 != 0) {
        var_s0 = arg0 >> 4;
        D_80109A4B = arg0 & 0xF;
        D_80109A81 = 1;
        D_80109A84 = 0;
        vs_mainMenu_resetStatusViewCursor();
        vs_battle_getMenuItem(menuItemAux1)->itemPage = var_s0 & 0xFF;
        vs_mainMenu_setMenuCommand(menuActionNone);
    }

    temp_v0 = D_80109958[D_80109A4B](var_s0);

    if (temp_v0 != 0) {
        if (D_80109A84 != 0) {
            return menuSelectionQuit;
        }
        D_80109A7C = 1;
        D_80109A81 = 0;
        D_80109A7D = 1;
        vs_mainMenu_setMenuCommand(menuActionMenu);
    } else if (vs_mainmenu_ready() != 0) {
        vs_mainMenu_cursorColor = vs_mainMenu_selectedStatusViewElement != 9;
        vs_mainMenu_renderTabNavigation(1);
        vs_mainMenu_renderStatusView();
    }
    return temp_v0;
}

static int getWeaponStat(int type, vs_UiWeapon* weapon)
{
    switch (type) {
    case 0:
        return -weapon->blade.category;
    case 1:
        return -weapon->blade.material;
    case 2:
        return weapon->range.range;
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
        if (type >= 17) {
            return weapon->classAffinityCurrent.affinity[0][type - 17];
        }
        return weapon->classAffinityCurrent.class[0][type - 11];
    }
}

static void sortWeaponsByStat(int stat)
{
    vs_UiWeapon target;
    u_short sortedIndices[32];
    int i;
    int maxStatValue;
    int sortedIndex;
    int sourceIndex;

    vs_InventoryWeapon* sourceWeapons = vs_menuD_containerData->data.weapons;
    u_short* targetIndices =
        getContainerIndicesOffset(itemCategoryWeapon, vs_menuD_containerData);
    vs_battle_rMemzero(sortedIndices, sizeof sortedIndices);
    sortedIndex = 0;

    while (1) {
        maxStatValue = -INT_MAX - 1;

        for (i = 0; i < 32; ++i) {
            int statValue;
            sourceIndex = targetIndices[i];
            if (sourceIndex == 0) {
                continue;
            }
            vs_menuD_initUiWeapon(
                &target, &sourceWeapons[sourceIndex - 1], &vs_menuD_containerData->data);
            statValue = getWeaponStat(stat, &target);
            if (maxStatValue < statValue) {
                maxStatValue = statValue;
            }
        }

        if (maxStatValue == (-INT_MAX - 1)) {
            break;
        }

        for (i = 0; i < 32; ++i) {
            sourceIndex = targetIndices[i];
            if (sourceIndex == 0) {
                continue;
            }
            vs_menuD_initUiWeapon(
                &target, &sourceWeapons[sourceIndex - 1], &vs_menuD_containerData->data);
            if (getWeaponStat(stat, &target) == maxStatValue) {
                sortedIndices[sortedIndex++] = sourceIndex;
                targetIndices[i] = 0;
            }
        }
    }
    vs_battle_memcpy(targetIndices, &sortedIndices, sizeof sortedIndices);
}

static int getShieldStatValue(int arg0, vs_UiShield* shield)
{
    switch (arg0) {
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
        if (arg0 < 33) {
            return shield->classAffinityCurrent.class[0][arg0 - 27];
        }
        if (arg0 >= 40) {
            return shield->types[arg0 - 39];
        }
        return shield->classAffinityCurrent.affinity[0][arg0 - 33];
    }
}

static void sortShieldsByStat(int arg0)
{
    vs_UiShield sp10;
    u_short sp178[0x20];
    int temp_v0;
    int i;
    int var_s3;
    int temp_s0;

    vs_InventoryShield* temp_s5 = vs_menuD_containerData->data.shields;
    u_short* temp_s6 = getContainerIndicesOffset(3, vs_menuD_containerData);
    int var_s4 = 0;

    vs_battle_rMemzero(&sp178, sizeof sp178);

    while (1) {
        var_s3 = 0x80000000;

        for (i = 0; i < 32; ++i) {
            temp_s0 = temp_s6[i];
            if (temp_s0 != 0) {
                vs_menuD_initUiShield(
                    &sp10, &temp_s5[temp_s0 - 1], &vs_menuD_containerData->data);
                temp_v0 = getShieldStatValue(arg0, &sp10);
                if (var_s3 < temp_v0) {
                    var_s3 = temp_v0;
                }
            }
        }

        if (var_s3 == 0x80000000) {
            break;
        }

        for (i = 0; i < 32; ++i) {
            temp_s0 = temp_s6[i];
            if (temp_s0 != 0) {
                vs_menuD_initUiShield(
                    &sp10, &temp_s5[temp_s0 - 1], &vs_menuD_containerData->data);
                if (getShieldStatValue(arg0, &sp10) == var_s3) {
                    sp178[var_s4++] = temp_s0;
                    temp_s6[i] = 0;
                }
            }
        }
    }
    vs_battle_memcpy(temp_s6, &sp178, sizeof sp178);
}

static int getItemStat(int arg0, vs_InventoryMisc* item)
{
    if (arg0 == 0) {
        return -item->id;
    }
    return item->count;
}

static void sortItemsByStat(int arg0)
{
    u_short sp10[0x100];
    int temp_v0;
    int i;
    int var_s4;
    int var_s5;
    int temp_s0;
    u_short* temp_s7;
    vs_InventoryMisc* item;

    item = vs_menuD_containerData->data.misc;
    temp_s7 = getContainerIndicesOffset(6, vs_menuD_containerData);
    vs_battle_rMemzero(&sp10, sizeof sp10);
    var_s5 = 0;

    while (1) {
        var_s4 = 0x80000000;

        for (i = 0; i < 256; ++i) {
            temp_s0 = temp_s7[i];
            if (temp_s0 != 0) {
                temp_v0 = getItemStat(arg0, &item[temp_s0 - 1]);
                if (var_s4 < temp_v0) {
                    var_s4 = temp_v0;
                }
            }
        }

        if (var_s4 == 0x80000000) {
            break;
        }

        for (i = 0; i < 256; ++i) {
            temp_s0 = temp_s7[i];
            if ((temp_s0 != 0) && (getItemStat(arg0, &item[temp_s0 - 1]) == var_s4)) {
                sp10[var_s5++] = temp_s0;
                temp_s7[i] = 0;
            }
        }
    }
    vs_battle_memcpy(temp_s7, &sp10, sizeof sp10);
}

static int getEquipmentStat(int stat, vs_UiEquipment* item)
{
    switch (stat) {
    case 0:
        return -item->category;
    case 1:
        return -item->material;
    case 2:
        return item->range.range;
    case 3:
        return -item->damageType;
    case 4:
        return item->currentDp;
    case 5:
        return item->maxDp;
    case 6:
        return item->currentPp;
    case 7:
        return item->maxPp;
    case 8:
        return item->strength;
    case 9:
        return item->intelligence;
    case 10:
        return item->agility;
    default:
        if (stat >= 27) {
            stat -= 16;
        }
        if (stat < 17) {
            return item->classes[stat - 11];
        }
        if (stat >= 24) {
            return item->types[stat - 23];
        }
        return item->affinities[stat - 17];
    }
}

static void sortEquipment(vs_UiEquipment* item, int type, int index)
{
    switch (type) {
    case itemCategoryBlade:
        vs_battle_copyInventoryBladeStats(
            item, &vs_menuD_containerData->data.blades[index]);
        return;
    case itemCategoryGrip:
        vs_battle_copyInventoryGripStats(
            item, &vs_menuD_containerData->data.grips[index]);
        return;
    case itemCategoryArmor:
        vs_battle_copyInventoryArmorStats(
            item, &vs_menuD_containerData->data.armor[index]);
        return;
    case itemCategoryGem:
        vs_battle_copyInventoryGemStats(item, &vs_menuD_containerData->data.gems[index]);
        return;
    }
}

static void copyEquipmentByStat(int arg0, int arg1)
{
    vs_UiEquipment sp10;
    int temp_v0;
    int i;
    int var_s4;
    int var_s6;
    int temp_s0;
    int temp_s5;
    u_short* temp_s7;

    var_s6 = 0;
    temp_s5 = containerItemCapacities[arg0];

    {
        u_short sp40[temp_s5];
        temp_s7 = getContainerIndicesOffset(arg0, vs_menuD_containerData);
        vs_battle_rMemzero(sp40, temp_s5 * 2);

        while (1) {
            var_s4 = 0x80000000;

            for (i = 0; i < temp_s5; ++i) {
                temp_s0 = temp_s7[i];
                if (temp_s0 != 0) {
                    sortEquipment(&sp10, arg0, temp_s0 - 1);
                    temp_v0 = getEquipmentStat(arg1, &sp10);
                    if (var_s4 < temp_v0) {
                        var_s4 = temp_v0;
                    }
                }
            }

            if (var_s4 == 0x80000000) {
                break;
            }

            for (i = 0; i < temp_s5; ++i) {
                temp_s0 = temp_s7[i];
                if (temp_s0 != 0) {
                    sortEquipment(&sp10, arg0, temp_s0 - 1);
                    if (getEquipmentStat(arg1, &sp10) == var_s4) {
                        sp40[var_s6++] = temp_s0;
                        temp_s7[i] = 0;
                    }
                }
            }
        }
        vs_battle_memcpy(temp_s7, sp40, temp_s5 * 2);
    }
}

static int displaySortMenu(int arg0)
{
    static char D_80109970[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23 };
    static char D_80109988[] = { 0, 8, 9, 10, 24, 25, 26 };
    static char D_80109990[] = { 1, 4, 5, 6, 7, 8, 9, 10, 40, 41, 42, 27, 28, 29, 30, 31,
        32, 33, 34, 35, 36, 37, 38, 39 };
    static char D_801099A8[] = { 0, 1, 4, 5, 8, 9, 10, 40, 41, 42, 27, 28, 29, 30, 31, 32,
        33, 34, 35, 36, 37, 38, 39 };
    static char D_801099C0[] = { 8, 9, 10, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38,
        39 };
    static char D_801099D0[] = { 0, 56 };
    static char D_801099D4[] = { sizeof D_80109970, sizeof D_80109970, sizeof D_80109988,
        sizeof D_80109990, sizeof D_801099A8, sizeof D_801099C0, sizeof D_801099D0 };
    static char* D_801099DC[] = { D_80109970, D_80109970, D_80109988, D_80109990,
        D_801099A8, D_801099C0, D_801099D0 };

    static char D_80109A4C;
    static u_char D_80109A4D;

    enum state { init, display };

    enum { ROWS = 24 };
    char const* sp10[ROWS * 2];
    int spD0[ROWS];
    int i;
    char* new_var;

    if (arg0 != 0) {
        D_80109A4D = arg0 - 1;
        D_80109A4C = 0;
        return 0;
    }

    switch (D_80109A4C) {
    case init:
        if (vs_mainmenu_ready() != 0) {
            new_var = D_801099DC[D_80109A4D];

            for (i = 0; i < D_801099D4[D_80109A4D]; ++i) {
                sp10[i * 2] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [new_var[i] * 2 + VS_ITEMHELP_BIN_INDEX_sortMenu]];
                sp10[i * 2 + 1] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [new_var[i] * 2 + VS_ITEMHELP_BIN_INDEX_sortMenuDesc]];
                spD0[i] = 0;
            }
            vs_mainMenu_addMenuActions(i, D_80109A4D + 96, sp10, spD0);
            D_80109A4C = display;
        }
        break;
    case display:
        vs_mainMenu_renderItemActionMenu();
        i = vs_mainMenu_actionInputProcessed();
        if ((i + 1) != 0) {
            if (i >= 0) {
                vs_battle_playMenuSelectSfx();
                switch (D_80109A4D) {
                case 0:
                    sortWeaponsByStat(D_80109970[i]);
                    break;
                case 3:
                    sortShieldsByStat(D_80109990[i]);
                    break;
                case 6:
                    sortItemsByStat(D_801099D0[i]);
                    break;
                default:
                    copyEquipmentByStat(D_80109A4D, D_801099DC[D_80109A4D][i]);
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

static int discardMenu(int arg0)
{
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

#pragma vsstring(start)
    static char countTemplate[] = "|>48|000/000\0";
#pragma vsstring(end)

    static char discardSteps[] = { 1, 10, 100 };
    static char D_80109A07 = 0;

    static char state;
    static char itemCategory;
    static u_char selectedItem;
    static char discardType;
    static u_char discardStep;
    static char discardCount;
    static char maxAmount;

    enum { ROWS = 2 };
    char const* discardOneText[ROWS * 2];
    int discardOneRowTypes[ROWS];
    char const* discardMultipleText[ROWS * 2];
    int discardMultipleRowTypes[ROWS];
    int i;
    int temp_v0_7;
    int var_v0;
    int a2;
    vs_MenuItem* menuItem;
    int a0;

    if (arg0 != 0) {
        discardType = arg0 >> 0x10;
        itemCategory = (arg0 >> 0xC) & 0xF;
        selectedItem = arg0 - 1;
        vs_battle_initInformationTextBox(1);
        vs_mainmenu_setInformationMessage(
            (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [discardType + VS_ITEMHELP_BIN_INDEX_discardConfirm]]);
        state = init;
        return 0;
    }
    switch (state) {
    case init:
        var_v0 = 0;
        if (vs_battle_textBoxes[7].unk0.done) {
            if (vs_mainmenu_ready() != 0) {
                state = ((discardType & 1) + 1);
            }
        }
        break;
    case discardOneInit:
        for (i = 0; i < ROWS; ++i) {
            discardOneText[i * 2] = (char*)&vs_mainMenu_itemHelp
                [vs_mainMenu_itemHelp[i + VS_ITEMHELP_BIN_INDEX_confirmYes]];
            discardOneText[i * 2 + 1] = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [discardType + VS_ITEMHELP_BIN_INDEX_discardConfirm]];
            discardOneRowTypes[i] = 0;
        }

        vs_mainMenu_addMenuActions(
            ROWS, actionMenuDiscard, discardOneText, discardOneRowTypes);
        state = discardOne;
        break;
    case discardMultipleInit:
        maxAmount = vs_menuD_containerData->data.misc[selectedItem].count;
        i = vs_battle_toBCD(maxAmount);
        countTemplate[8] = i & 0xF;
        i = vs_battle_toBCD(i >> 4);

        countTemplate[7] = i & 0xF;
        countTemplate[6] = i >> 4;

        for (i = 2; i < 5; ++i) {
            countTemplate[i] = 0;
        }

        menuItem = vs_battle_setMenuItem(menuItemsSecondary + 2, -0x7E, 0x82,
            menuRowWidth, menuItemBgBlue, countTemplate);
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
                vs_main_playSfxDefault(0x7E, 0x1C);
                initContainerObject(
                    itemCategory, selectedItem, &vs_menuD_containerData->data);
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
#pragma vsstring(start)
            countTemplate[i] = ' ';
#pragma vsstring(end)
        }

        vs_battle_setMenuItem(
            menuItemsSecondary + 2, 0, 0x82, menuRowWidth, menuItemBgBlue, countTemplate);
        state = determineDiscardAmount;
        // Fallthrough
    case determineDiscardAmount:
        if (vs_main_buttonsPressed.all & (PADRup | PADRright | PADRdown)) {
            i = vs_battle_toBCD(discardCount);
            countTemplate[4] = i & 0xF;
            i = vs_battle_toBCD(i >> 4);
            countTemplate[3] = i & 0xF;
            countTemplate[2] = i >> 4;
            vs_battle_setMenuItem(menuItemsSecondary + 2, 0, 0x82, menuRowWidth,
                menuItemBgBlue, countTemplate);
            if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
                vs_battle_playMenuLeaveSfx();
                if ((vs_main_buttonsPressed.all & PADRup)) {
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
        a0 = a2 = discardCount;
        if (vs_main_buttonRepeat & PADLup) {
            i = 1;
        }
        if (vs_main_buttonRepeat & PADLdown) {
            --i;
        }
        if (i == 1) {
            a0 = discardCount + discardSteps[discardStep];
        } else if (i == -1) {
            a0 = discardCount - discardSteps[discardStep];
        }
        if (a0 >= 0) {
            if (maxAmount >= a0) {
                discardCount = a0;
            }
        }
        i = 0;
        a0 = discardStep;
        if (vs_main_buttonRepeat & PADLright) {
            i = -1;
        }
        if (vs_main_buttonRepeat & PADLleft) {
            ++i;
        }
        if (i == 1) {
            if ((a0 & 0xFF) == 2) {
                if (discardCount != maxAmount) {
                    discardCount = maxAmount;
                }
            } else {
                discardStep = a0 + 1;
            }
        } else if (i == -1) {
            if (!(a0 & 0xFF)) {
                if (discardCount != 0) {
                    discardCount = 0;
                }
            } else {
                discardStep = a0 - 1;
            }
        }
        if ((a0 != discardStep) || (a2 != discardCount)) {
            vs_battle_playMenuChangeSfx();
        }
        vs_battle_setFontStyle(5);
        temp_v0_7 = vs_battle_toBCD(discardCount);
        vs_battle_printVariableWidthFontChar(
            temp_v0_7 & 0xF, 0x42, 0x82, vs_scratch.frontOt - 0xC);
        temp_v0_7 = vs_battle_toBCD(temp_v0_7 >> 4);
        vs_battle_printVariableWidthFontChar(
            temp_v0_7 & 0xF, 0x3C, 0x82, vs_scratch.frontOt - 0xC);
        vs_battle_printVariableWidthFontChar(
            temp_v0_7 >> 4, 0x36, 0x82, vs_scratch.frontOt - 0xC);
        D_80109A07 =
            vs_mainMenu_renderCursor(D_80109A07, (0x36 - (discardStep * 6)) | 0x720000);
        break;
    case discardMultipleConfirm:
        if (vs_mainmenu_ready() != 0) {
            for (i = 0; i < ROWS; ++i) {
                discardMultipleText[i * 2] = (char*)&vs_mainMenu_itemHelp
                    [vs_mainMenu_itemHelp[i + VS_ITEMHELP_BIN_INDEX_confirmYes]];
                discardMultipleText[i * 2 + 1] =
                    (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_discardConfirm];
                discardMultipleRowTypes[i] = 0;
            }

            vs_mainMenu_addMenuActions(
                ROWS, actionMenuDiscard, discardMultipleText, discardMultipleRowTypes);
            state = discardMultiple;
        }
        break;
    case discardMultiple:
        vs_mainMenu_renderItemActionMenu();
        i = vs_mainMenu_actionInputProcessed() + 1;
        if (i != 0) {
            if (i == 1) {
                vs_main_playSfxDefault(0x7E, 0x1C);
                if (vs_menuD_containerData->data.misc[selectedItem].count
                    == discardCount) {
                    initContainerObject(
                        itemCategory, selectedItem, &vs_menuD_containerData->data);
                } else {
                    vs_menuD_containerData->data.misc[selectedItem].count -= discardCount;
                }
            } else {
                vs_battle_playMenuLeaveSfx();
            }
            return i;
        }
        break;
    }
    return 0;
}

static char const* D_80109A08[] = { "GADGET BAG", "CONTAINER" };
static char const* D_80109A10[] = { "$WEAPON", "$BLADE", "$GRIP", "$SHIELD", "$ARMOR",
    "$GEM", "$MISC" };

static void func_80106464(int arg0, int arg1, int arg2)
{
    int var_s2;
    int temp_s0;

    var_s2 = 0x808080;
    vs_mainMenu_renderIntColor(arg0, arg1, 0x808080, 0);
    temp_s0 = arg1 - 0x20;
    vs_battle_renderTextRawColor("/", temp_s0, 0x808080, NULL);
    if ((arg2 * 2) < arg0) {
        var_s2 = 0x804020;
    }
    vs_mainMenu_renderIntColor(arg2, temp_s0, var_s2, 0);
}

static void func_80106504(void)
{
    int i;
    int var_s1_2;

    for (i = 0; i < 2; ++i) {
        vs_battle_renderTextRaw(D_80109A08[i], (0x3A + i * 0x80) | 0x580000, NULL);
    }

    for (i = 0; i < 7; ++i, var_s1_2 += 0xC) {
        func_80106464(vs_mainMenu_inventoryItemCapacities[i],
            ((0x64 + 0xC * i) << 16) | 0x70,
            countContainerItems(i, &vs_menu_inventoryStorage->unk105B0.data));
        vs_battle_renderTextRaw(D_80109A10[i], ((0x64 + 0xC * i) << 16) | 0xA0, NULL);
        func_80106464(containerItemCapacities[i], ((0x64 + 0xC * i) << 16) | 0xF8,
            countContainerItems(i, &vs_menu_inventoryStorage->unkC430.data));
    }
}

static int getWeaponsubItemCount(int arg0)
{
    int i;
    vs_InventoryWeapon* temp = &vs_menuD_containerData->data.weapons[arg0];
    int count = 0;

    for (i = 0; i < vs_menuD_containerData->data.grips[temp->grip - 1].gemSlots; ++i) {
        count += temp->gems[i] != 0;
    }
    return count;
}

static int getShieldsubItemCount(int arg0)
{
    int i;
    vs_InventoryShield* shield = &vs_menuD_containerData->data.shields[arg0];
    int count = 0;

    for (i = 0; i < shield->base.gemSlots; ++i) {
        count += shield->gems[i] != 0;
    }
    return count;
}

static int func_801066DC(int arg0, int arg1)
{
    int temp_s0 = countContainerItems(arg0, &D_80109A88->data);
    int temp_s1 =
        arg1 + (temp_s0 + countContainerItems(arg0, &vs_menu_inventoryStorage->unk87B0));

    if (D_80109A7A != 0) {
        return containerItemCapacities[arg0] < temp_s1;
    }
    return vs_mainMenu_inventoryItemCapacities[arg0] < temp_s1;
}

static int func_80106784(int arg0, int arg1)
{
    int i;

    for (i = 0; i < 64; ++i) {
        if (vs_menu_inventoryStorage->itemsToTransfer[i] == 0) {
            break;
        }
    }

    if (arg0 == 0) {
        i += 2 + getWeaponsubItemCount(arg1);
    }

    if (arg0 == 3) {
        i += getShieldsubItemCount(arg1);
    }

    if (i >= 64) {
        return 1;
    }

    if (func_801066DC(arg0, 1) != 0) {
        return 2;
    }

    if (arg0 == 0) {
        if (func_801066DC(1, 1) != 0) {
            return 2;
        }
        if (func_801066DC(2, 1) != 0) {
            return 2;
        }
        if (func_801066DC(5, getWeaponsubItemCount(arg1)) != 0) {
            return 2;
        }
    }

    if (arg0 == 3 && func_801066DC(5, getShieldsubItemCount(arg1)) != 0) {
        return 2;
    }

    return 0;
}

static void func_801068BC(int arg0)
{
    int temp_s0_2;
    int temp_s2;
    int temp_s0;

    temp_s0 = vs_menu_inventoryStorage->itemsToTransfer[arg0];
    temp_s2 = temp_s0 >> 8;
    temp_s0_2 = (temp_s0 - 1) & 0xFF;
    copyContainerItem(temp_s2 | 0x10, &vs_menuD_containerData->data, temp_s0_2,
        &vs_menu_inventoryStorage->unk87B0);
    initContainerObject(temp_s2, temp_s0_2, &vs_menu_inventoryStorage->unk87B0);
}

static void func_80106948(int arg0, int arg1)
{
    copyContainerItem(arg0 | 0x10, &vs_menu_inventoryStorage->unk87B0, arg1,
        &vs_menuD_containerData->data);
    initContainerObject(arg0, arg1, &vs_menuD_containerData->data);
}

static int func_801069B0(int arg0, int arg1)
{
    int i;

    for (i = 0; i < 64; ++i) {
        if (vs_menu_inventoryStorage->itemsToTransfer[i] == ((arg0 << 8) | (arg1 + 1))) {
            return i + 1;
        }
    }
    return 0;
}

static void func_80106A04(int arg0, int arg1)
{
    int i;
    u_short* var_v1;

    i = 0;
    var_v1 = (u_short*)vs_menu_inventoryStorage + 0x61D8;
    for (i = 0; i < 64; ++i) {
        if (var_v1[i] == 0) {
            var_v1[i] = ((arg0 << 8) | (arg1 + 1));
            return;
        }
    }
}

static void func_80106A50(void)
{
    int j;
    int var_a1;
    int i;
    int k;
    u_short* temp_s2 = vs_menu_inventoryStorage->itemsToTransfer;

    for (i = 0; i < 64; ++i) {
        int source = temp_s2[i];
        if ((source != 0)
            && (getContainerItemId((source >> 8), (source - 1) & 0xFF,
                    &vs_menu_inventoryStorage->unk87B0)
                == 0)) {
            temp_s2[i] = 0;
        }
    }

    i = 0;

    while (1) {
        if (temp_s2[i] != 0) {
            ++i;
            if (i == 0x3F) {
                break;
            }
        } else {
            for (var_a1 = i + 1; var_a1 < 0x40; ++var_a1) {
                if (temp_s2[var_a1] != 0) {
                    break;
                }
            }

            if (var_a1 == 0x40) {
                break;
            }

            for (j = var_a1; j < 0x40; ++j) {
                temp_s2[j + i - var_a1] = temp_s2[j];
            }

            for (j = j + (i - var_a1); j < 64; ++j) {
                temp_s2[j] = 0;
            }
        }
    }

    for (k = 0; k < 7; ++k) {
        for (i = 0; i < containerItemCapacities[k]; ++i) {
            if ((getContainerItemId(k, i, &vs_menu_inventoryStorage->unk87B0) != 0)
                && (func_801069B0(k, i) == 0)) {
                func_80106A04(k, i);
            }
        }
    }
}

static int func_80106C64(
    int itemCategory, char const** text, int* rowTypes, char* textBuf)
{
    int itemCount;
    u_short* indices;
    int itemIndex;
    int parentIndex;
    int i;
    int rowType;
    vs_ContainerData* container = &vs_menu_inventoryStorage->unk87B0;
    char* c;
    itemCount = 0;
    c = textBuf;

    if (itemCategory == 7) {

        for (i = 0; i < 64; ++i, c += 0x60) {
            itemIndex = vs_menu_inventoryStorage->itemsToTransfer[i];
            itemCategory = itemIndex >> 8;
            itemIndex &= 0xFF;

            if (itemIndex == 0) {
                break;
            }

            --itemIndex;
            rowType = 0;

            switch (itemCategory) {
            case 0:
                setWeaponUi(container, &text[i * 2], &rowTypes[i], c, itemIndex);
                break;
            case 1:
                vs_mainMenu_setBladeRow(
                    &container->blades[itemIndex], &text[i * 2], &rowTypes[i], c);
                break;
            case 2:
                vs_mainMenu_setGripRow(
                    &container->grips[itemIndex], &text[i * 2], &rowTypes[i], c);
                break;
            case 3:
                setShieldUi(container, &text[i * 2], &rowTypes[i], c, itemIndex);
                break;
            case 4:
                vs_mainMenu_setArmorRowFromInventory(
                    &container->armor[itemIndex], &text[i * 2], &rowTypes[i], c);
                break;
            case 5:
                vs_mainMenu_setGemRow(
                    &container->gems[itemIndex], &text[i * 2], &rowTypes[i], c);
                if (getSetShieldIndex(5, itemIndex, container) != 0) {
                    rowType = 0xCC01;
                }
                break;
            case 6:
                vs_mainMenu_setMiscRow(
                    &container->misc[itemIndex], &text[i * 2], &rowTypes[i], c);
                break;
            }
            if (getParentItemIndex(itemCategory, itemIndex, container) != 0) {
                rowType = 0xCC01;
            }
            ++itemCount;
            rowTypes[i] |= rowType;
        }
    } else {
        char const** t;
        int* r;
        indices = getContainerIndicesOffset(itemCategory, vs_menuD_containerData);
        if (itemCategory == 6) {
            int j;
            for (i = 0, j = 0; i < 256;) {
                t = &text[j * 2];
                r = &rowTypes[j];
                itemIndex = indices[i];

                if (itemIndex == 0) {
                    break;
                }

                --itemIndex;

                vs_mainMenu_setMiscRow(
                    &vs_menuD_containerData->data.misc[itemIndex], t, r, c);
                ++itemCount;
                ++j;
                ++i;
                c += 0x60;
            }
        } else {

            for (i = 0; i < containerItemCapacities[itemCategory]; ++i, c += 0x60) {
                itemIndex = indices[i];

                if (itemIndex == 0) {
                    break;
                }

                --itemIndex;
                rowType = 0;

                switch (itemCategory) {
                case 0:
                    setWeaponUi(&vs_menuD_containerData->data, &text[i * 2], &rowTypes[i],
                        c, itemIndex);
                    if (vs_menuD_containerData->data.weapons[itemIndex].isEquipped != 0) {
                        rowType = 0xCA00;
                    }
                    break;
                case 1:
                    vs_mainMenu_setBladeRow(
                        &vs_menuD_containerData->data.blades[itemIndex], &text[i * 2],
                        &rowTypes[i], c);
                    break;
                case 2:
                    vs_mainMenu_setGripRow(&vs_menuD_containerData->data.grips[itemIndex],
                        &text[i * 2], &rowTypes[i], c);
                    break;
                case 3:
                    setShieldUi(&vs_menuD_containerData->data, &text[i * 2], &rowTypes[i],
                        c, itemIndex);
                    if (vs_menuD_containerData->data.shields[itemIndex].isEquipped != 0) {
                        rowType = 0xCA00;
                    }
                    break;
                case 4:
                    vs_mainMenu_setArmorRowFromInventory(
                        &vs_menuD_containerData->data.armor[itemIndex], &text[i * 2],
                        &rowTypes[i], c);
                    if (vs_menuD_containerData->data.armor[itemIndex].limb != 0) {
                        rowType = 0xCA00;
                    }
                    break;
                case 5:
                    vs_mainMenu_setGemRow(&vs_menuD_containerData->data.gems[itemIndex],
                        &text[i * 2], &rowTypes[i], c);
                    break;
                }
                parentIndex = getParentItemIndex(
                    itemCategory, itemIndex, &vs_menuD_containerData->data);
                if (parentIndex != 0) {
                    rowType = 0xCA00;
                    if (vs_menuD_containerData->data.weapons[parentIndex - 1].isEquipped
                        == 0) {
                        rowType = 0xCC00;
                    }
                }
                parentIndex = getSetShieldIndex(
                    itemCategory, itemIndex, &vs_menuD_containerData->data);
                if (parentIndex != 0) {
                    rowType = 0xCA00;
                    if (vs_menuD_containerData->data.shields[parentIndex - 1].isEquipped
                        == 0) {
                        rowType = 0xCC00;
                    }
                }

                ++itemCount;
                rowTypes[i] |= rowType;
            }
        }
    }
    return itemCount;
}

static void func_801071D8(int arg0)
{
    int temp_v0_2;
    int i;

    while (vs_mainMenu_itemsListRow < 16) {
        vs_mainMenu_renderItemsList();
    }

    for (i = menuItemsLevel2; i < menuItemCount; ++i) {

        vs_MenuItem* temp_v0 = vs_battle_getMenuItem(i);

        if (temp_v0->state == menuItemStateSlideRightEdge) {
            temp_v0->state = menuItemStateIdle;
            temp_v0->x = temp_v0->targetPosition;
        }

        temp_v0_2 = i ^ (menuCursorRow(vsSubmenuTransferItemList(arg0)) + 20);
        temp_v0->highlighted = temp_v0_2 == 0;
    }
}

static int func_801072B0(int arg0)
{
    static int D_80109A58;
    static char D_80109A5C;

    enum { ROWS = 2 };
    char const* sp10[ROWS * 2];
    int sp20[ROWS];
    int i;
    int temp_s0;

    if (arg0 != 0) {
        vs_battle_initInformationTextBox(1);
        D_80109A7D = 5;
        vs_mainMenu_freezeTabArrows = 0;
        D_80109A58 = 0;
        D_80109A5C = 0;
        return 0;
    }

    temp_s0 = D_80109A5C;

    switch (temp_s0) {
    case 0:
        for (i = 0; i < ROWS; ++i) {
            sp10[i * 2] = (char*)&menuTextTable[menuTextTable[8 + i]];
            sp10[i * 2 + 1] = (char*)&menuTextTable[menuTextTable[D_80109A7A + 10]];
            sp20[i] = 0;
        }

        vs_mainMenu_addMenuActions(ROWS, 3, sp10, sp20);
        D_80109A5C = 1;
        break;
    case 1:
        vs_mainMenu_renderItemActionMenu();
        D_80109A58 = vs_mainMenu_actionInputProcessed() + 1;

        if (D_80109A58 != 0) {
            vs_mainMenu_menuItemFlyoutLeft(0);
            vs_mainMenu_menuItemFlyoutLeft(1);
            if (D_80109A58 == temp_s0) {
                vs_battle_playMenuSelectSfx();
                vs_mainMenu_clearMenuExcept(0);
                func_80103D50(0);
            } else {
                vs_battle_playMenuLeaveSfx();
                if (D_80109A58 == 2) {
                    D_80109A58 = -1;
                }
            }
            D_80109A5C = 2;
        }
        break;
    case 2:
        if (vs_mainmenu_ready() != 0) {
            return D_80109A58;
        }
    }
    return 0;
}

static int func_80107490(int arg0)
{
    static char D_80109A60[8];
    static char D_80109A68;
    static char D_80109A69;
    static char D_80109A6A;
    static int D_80109A6C;

    u_short* sp10[8];
    int temp_a0;
    int temp_s0;
    int temp_s2;
    int temp_s3;
    int temp_v0_17;
    int temp_v0_18;
    int temp_v0_8;
    int var_a1;
    int var_a2;
    int var_s4;
    int var_v0_3;
    int* temp_s1_3;
    int* temp_s1_4;
    int* temp_s6;
    char const** temp_s0_2;
    char const** temp_s3_7;
    char const** temp_s5;
    u_short* temp_s1;
    void* temp_v0_19;
    void* temp_v0_7;
    vs_MenuItem* temp_v0_11;

loop_1:
    if (arg0 != 0) {
        D_80109A6A = 1;
        func_80103D50(1);
        D_80109A7E = 0;
        if (vs_main_settings.cursorMemory == 0) {
            memset(&D_800F4EE8.cursorMemories[vsSubmenuTransferCategory * 2], 0, 9 * 2);
        }
        vs_battle_rMemzero(
            &vs_menu_inventoryStorage->unk87B0, sizeof vs_menu_inventoryStorage->unk87B0);
        vs_battle_rMemzero(vs_menu_inventoryStorage->itemsToTransfer,
            sizeof vs_menu_inventoryStorage->itemsToTransfer);
        D_80109A7A = arg0 - 1;
        if (D_80109A7A) {
            vs_menuD_containerData = &vs_menu_inventoryStorage->unk105B0;
            D_80109A88 = &vs_menu_inventoryStorage->unkC430;
        } else {
            vs_menuD_containerData = &vs_menu_inventoryStorage->unkC430;
            D_80109A88 = &vs_menu_inventoryStorage->unk105B0;
        }
        D_80109A68 = 1;
        return 0;
    }
    var_s4 = (menuCursorRow(vsSubmenuTransferCategory) - 1) & 7;
    temp_s1 = getContainerIndicesOffset(var_s4, vs_menuD_containerData);

    switch (D_80109A68) { /* switch 1 */
    case 0:
        vs_mainMenu_initInformationBox();
        /* fallthrough */
    case 1:
        temp_s1 = vs_main_allocHeapR(0x6C00);
        temp_s6 = (void*)temp_s1 + 0x6000;
        temp_s5 = (void*)temp_s1 + 0x6400;
        vs_mainMenu_freezeTabArrows = 1;

        for (temp_s3 = 0; temp_s3 < 7; ++temp_s3) {
            defragmentContainerItems(temp_s3, vs_menuD_containerData);
        }

        func_80106A50();
        temp_s2 = func_80106C64(var_s4, temp_s5, temp_s6, (char*)temp_s1);
        D_80109A69 = temp_s2 == 0;
        if (D_80109A69 != 0) {
            vs_mainmenu_setInformationMessage((
                char*)&menuTextTable[menuTextTable[D_80109A7A + 27 + (var_s4 == 7) * 2]]);
        } else {
            temp_s3 = vs_main_settings.cursorMemory;
            if (D_80109A6A == 0) {
                vs_main_settings.cursorMemory = 1;
            }
            D_80109A6A = 0;
            vs_mainmenu_setMenuRows(temp_s2,
                menuRowInfo(vsSubmenuTransferItemList(var_s4), 2, 25), temp_s5, temp_s6);
            if (D_80109A68 == 0) {
                func_801071D8(var_s4);
            }
            vs_main_settings.cursorMemory = temp_s3;
        }
        vs_main_freeHeapR(temp_s1);
        D_80109A68 = 2;
        break;
    case 2:
        D_80109A7D = 1;
        if (D_80109A69 != 0) {
            if (vs_main_buttonsPressed.all & 0x10) {
                vs_battle_playMenuLeaveSfx();
                return menuSelectionQuit;
            }
            if (vs_main_buttonsPressed.all & 0x40) {
                vs_battle_playMenuLeaveSfx();
                if (vs_menu_inventoryStorage->itemsToTransfer[0] == 0) {
                    return menuSelectionCancel;
                }
                if (var_s4 == 7) {
                    func_801072B0(1);
                    D_80109A68 = 0xF;
                } else {
                    menuCursorRow(vsSubmenuTransferCategory) = 0;
                    vs_mainMenu_clearMenuExcept(0);
                    D_80109A68 = 0xD;
                }
                break;
            }
            if (vs_main_buttonsPressed.all & 0xA0) {
                vs_battle_playInvalidSfx();
            }
        } else {
            int s6 = 1;
            temp_s0 = var_s4 < 6;
            D_80109A7D = temp_s0 + 1;
            D_80109A6C = vs_mainmenu_getSelectedRow() + 1;
            if (D_80109A6C == 0) {
                if (vs_main_buttonsPressed.all & 0x80) {
                    if ((temp_s0 != 0) && (vs_mainmenu_ready() != 0)) {
                        vs_battle_playMenuSelectSfx();
                        temp_s0 = vs_mainMenu_storeCursor();
                        vs_battle_getMenuItem(temp_s0 >> 8)->outsetIcon = 0;
                        func_80105008(var_s4 | ((temp_s0 + s6) * 0x10));
                        D_80109A7B = 0;
                        D_80109A68 = 7;
                        break;
                    }
                    vs_battle_playInvalidSfx();
                }
            } else if (D_80109A6C > 0) {
                if (var_s4 == 7) {
                    func_801068BC(D_80109A6C - 1);
                    func_80103270();
                    vs_mainMenu_clearMenuExcept(0);
                    D_80109A68 = 4;
                } else {
                    temp_v0_7 = vs_main_allocHeapR(0x6C00U);
                    temp_s0_2 = temp_v0_7 + 0x6400;
                    temp_s1_3 = temp_v0_7 + 0x6000;
                    temp_s0 = func_80106C64(var_s4, temp_s0_2, temp_s1_3, temp_v0_7);
                    temp_s1_3[D_80109A6C - 1] |= 8;
                    temp_s3 = vs_main_settings.cursorMemory;
                    vs_main_settings.cursorMemory = 1;
                    vs_mainmenu_setMenuRows(temp_s0,
                        menuRowInfo(vsSubmenuTransferItemList(var_s4), 2, 25), temp_s0_2,
                        temp_s1_3);
                    vs_main_settings.cursorMemory = temp_s3;
                    func_801071D8(var_s4);
                    D_80109A7D = 1;
                    vs_mainMenu_freezeTabArrows = 0;
                    vs_main_freeHeapR(temp_v0_7);
                    D_80109A68 = 6;
                }
            } else if (D_80109A6C == menuSelectionQuit) {
                return menuSelectionQuit;
            } else {
                if (vs_menu_inventoryStorage->itemsToTransfer[0] == 0) {
                    vs_mainMenu_clearMenuExcept(0);
                    return menuSelectionCancel;
                }
                if (var_s4 != 7) {
                    menuCursorRow(vsSubmenuTransferCategory) = 0;
                    vs_mainMenu_clearMenuExcept(0);
                    D_80109A68 = 0xD;
                } else {
                    func_801072B0(1);
                    D_80109A68 = 0xF;
                }
                break;
            }
        }
        // fallthrough
    case 3:
        temp_s3 = vs_main_buttonsState & 0x8004;
        temp_s2 = vs_main_buttonsState & 0x2008;
        temp_v0_8 = (temp_s3 != 0);
        if (temp_s2 != 0) {
            temp_s0 = temp_v0_8 ^ 1;
        } else {
            temp_s0 = temp_v0_8 & 1;
        }
        if (temp_s0 != 0) {
            var_a2 = 0x8004;
            if (temp_s3 == 0x8004) {
                var_a2 = 0x8000;
            }
            if (vs_main_buttonRepeat & var_a2) {
                var_s4 = (var_s4 - 1) & 7;
            }
            var_a2 = 0x2008;
            if (temp_s2 == 0x2008) {
                var_a2 = 0x2000;
            }
            var_v0_3 = vs_main_buttonRepeat & var_a2;
            if (var_v0_3 != 0) {
                var_s4 = (var_s4 + 1) & 7;
            }
            if (var_s4 != ((menuCursorRow(vsSubmenuTransferCategory) - 1) & 7)) {
                vs_battle_playMenuChangeSfx();
                menuCursorRow(vsSubmenuTransferCategory) = (var_s4 + 1) & 7;
                if (D_80109A68 == 2) {
                    if (D_80109A69 == 0) {
                        vs_mainMenu_storeCursor();
                        vs_mainMenu_clearMenuExcept(0);
                    }
                    D_80109A68 = 3;
                }
            }
        }
        if (D_80109A68 == 3) {
            if (vs_mainmenu_ready() != 0) {
                if (vs_main_buttonsState & 0xA00C) {
                    if (temp_s0 != 0) {
                        break;
                    }
                }
                D_80109A68 = 1;
                arg0 = 0;
                goto loop_1;
            }
        }
        break;
    case 4:
        if (vs_mainmenu_ready() != 0) {
            D_80109A68 = 1;
        }
        break;
    case 5:
        if (vs_mainmenu_ready() != 0) {
            D_80109A68 = 0;
        }
        break;
    case 6:
        if (vs_main_buttonsPressed.all & 0x80) {
            vs_battle_playInvalidSfx();
        }
        temp_s3 = vs_mainmenu_getSelectedRow() + 1;
        if (temp_s3 != 0) {
            temp_s2 = D_80109A6C;
            if (temp_s2 == temp_s3) {
                D_80109A68 = 8;
                break;
            }
            if (temp_s3 > 0) {
                temp_s0 = temp_s1[temp_s3 - 1];
                var_a2 = temp_s1[temp_s2 - 1];
                if ((var_s4 == 6)
                    && (vs_menuD_containerData->data.misc[temp_s0 - 1].id
                        == vs_menuD_containerData->data.misc[var_a2 - 1].id)) {
                    vs_menuD_containerData->data.misc[var_a2 - 1].count +=
                        vs_menuD_containerData->data.misc[temp_s0 - 1].count;
                    if (vs_menuD_containerData->data.misc[var_a2 - 1].count > 0x64) {
                        vs_menuD_containerData->data.misc[temp_s0 - 1].count =
                            vs_menuD_containerData->data.misc[var_a2 - 1].count - 0x64;
                        vs_menuD_containerData->data.misc[var_a2 - 1].count = 0x64;
                    } else {
                        initContainerObject(
                            6, temp_s0 - 1, &vs_menuD_containerData->data);
                    }
                } else {
                    temp_s1[temp_s3 - 1] = var_a2;
                    temp_s1[temp_s2 - 1] = temp_s0;
                }
                vs_mainMenu_clearMenuExcept(0);
                D_80109A68 = 4;
                break;
            }
            if (temp_s3 != menuSelectionCancel) {
                return menuSelectionQuit;
            }
            D_80109A68 = 0;
        }
        break;
    case 7:
        temp_s3 = func_80105008(0);
        if (temp_s3 != 0) {
            if (temp_s3 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            D_80109A7B = 1;
            temp_v0_11 = vs_battle_getMenuItem(0);
            if (temp_v0_11->x >= 0xB5) {
                if (temp_v0_11->x >= 0xCD) {
                    temp_v0_11->x = (u_short)temp_v0_11->x - 0x18;
                }
                temp_v0_11->state = menuItemStateSlideRightEdge;
                temp_v0_11->targetPosition = menuTitleX;
            }
            D_80109A68 = 1;
        }
        break;
    case 8:
        D_80109A7D = 0;
        temp_s3 = temp_s1[D_80109A6C - 1] - 1;
        vs_battle_rMemzero(vs_battle_rowTypeBuf, 0x10);
        temp_s0 = 0;
        temp_s2 = 0x33;
        switch (var_s4) {
        case 0:
            temp_s0 = vs_menuD_containerData->data.weapons[temp_s3].isEquipped;
            temp_s2 = 0x4A;
            break;
        case 3:
            temp_s0 = vs_menuD_containerData->data.shields[temp_s3].isEquipped;
            temp_s2 = 0x4A;
            break;
        case 4:
            temp_s0 = vs_menuD_containerData->data.armor[temp_s3].limb;
            temp_s2 = 0x4A;
            break;
        case 6:
            temp_s0 = (vs_menuD_containerData->data.misc[temp_s3].id < 0x1CA) ^ 1;
            break;
        }

        var_a2 = getParentItemIndex(var_s4, temp_s3, &vs_menuD_containerData->data);
        var_a1 = 8;

        if (var_a2 != 0) {
            temp_s0 = 1;
            temp_s2 =
                menuTextTable[vs_menuD_containerData->data.weapons[var_a2 - 1].isEquipped
                                      == 0
                                  ? 5
                                  : 4];
        }

        var_a2 = getSetShieldIndex(var_s4, temp_s3, &vs_menuD_containerData->data);
        var_a1 = 8;

        if (var_a2 != 0) {
            temp_s0 = 1;
            temp_s2 =
                menuTextTable[vs_menuD_containerData->data.shields[var_a2 - 1].isEquipped
                                      == 0
                                  ? 5
                                  : 4];
        }

        var_a2 = temp_s0;

        if (temp_s0 != 0) {
            sp10[1] = &menuTextTable[temp_s2];
        } else if (var_s4 == 6) {
            int temp_s0 = 0;

            for (temp_s2 = 0; temp_s2 < 7; ++temp_s2) {
                temp_s0 +=
                    countContainerItems(temp_s2, &vs_menu_inventoryStorage->unk87B0);
            }

            func_801031A0();
            var_a2 = copyContainerItem(6, &vs_menu_inventoryStorage->unk4BB0, temp_s3,
                &vs_menuD_containerData->data);
            if ((D_80109A7A == 0) && (var_a2 > 0x40)) {
                var_a2 = 0;
            }
            temp_s2 = 0xAB;
            if (var_a2 != 0) {
                if (temp_s0 == 0x40) {
                    int i;
                    int temp_a0 = vs_menuD_containerData->data.misc[temp_s3].count;
                    for (i = 0; i < 256; ++i) {
                        if (vs_menu_inventoryStorage->unk87B0.misc[i].id
                            == vs_menuD_containerData->data.misc[temp_s3].id) {
                            temp_a0 +=
                                vs_menu_inventoryStorage->unk87B0.misc[i].count - 0x64;
                        }
                    }
                    var_a2 = temp_a0 < 1;
                    temp_s2 = 0x82;
                }
            }
            var_a2 = var_a2 == 0;
            sp10[1] = &menuTextTable[temp_s2];
        } else {
            var_a2 = func_80106784(var_s4, temp_s3);
            sp10[1] = &menuTextTable[menuTextTable[var_a2 + 5]];
        }

        sp10[0] = &menuTextTable[menuTextTable[D_80109A7A * 2 + 0x1F]];

        if (var_a2 != 0) {
            vs_battle_rowTypeBuf[0] = 1;
        } else {
            sp10[1] = &menuTextTable[menuTextTable[D_80109A7A * 2 + 0x20]];
        }
        D_80109A60[1] = 1;
        temp_s2 = 1;
        if (((u_int)(var_s4 - 1) < 2) || ((var_s4 == 5))) {
            sp10[2] = vs_mainMenu_itemHelp + 0x3527;
            sp10[3] = vs_mainMenu_itemHelp + 0x352C;
            if ((getParentItemIndex(var_s4, temp_s3, &vs_menuD_containerData->data) == 0)
                && (getSetShieldIndex(var_s4, temp_s3, &vs_menuD_containerData->data)
                    == 0)) {
                sp10[3] = vs_mainMenu_itemHelp + 0x35B2;
                vs_battle_rowTypeBuf[1] = 1;
            }
            ++temp_s2;
            D_80109A60[temp_s2] = 2;
        }
        temp_s0 = 0;
        sp10[temp_s2 * 2] = vs_mainMenu_itemHelp + 0x354A;
        sp10[temp_s2 * 2 + 1] = vs_mainMenu_itemHelp + 0x354F;
        switch (var_s4) {
        case 0:
            temp_s0 = vs_menuD_containerData->data.weapons[temp_s3].isEquipped != 0;
            break;
        case 3:
            temp_s0 = vs_menuD_containerData->data.shields[temp_s3].isEquipped != 0;
            break;
        case 4:
            temp_s0 = vs_menuD_containerData->data.armor[temp_s3].limb != 0;
            break;
        case 6:
            if (vs_menuD_containerData->data.misc[temp_s3].id >= 0x1CA) {
                temp_s0 = 3;
            }
            break;
        }
        var_a2 = getParentItemIndex(var_s4, temp_s3, &vs_menuD_containerData->data);
        if (var_a2 != 0) {
            temp_s0 = 1;
            if (vs_menuD_containerData->data.weapons[var_a2 - 1].isEquipped == 0) {
                temp_s0 = 2;
            }
        }
        var_a2 = getSetShieldIndex(var_s4, temp_s3, &vs_menuD_containerData->data);
        if (var_a2 != 0) {
            temp_s0 = 1;
            if (vs_menuD_containerData->data.shields[var_a2 - 1].isEquipped == 0) {
                temp_s0 = 2;
            }
        }
        if (temp_s0 != 0) {
            sp10[temp_s2 * 2 + 1] =
                &vs_mainMenu_itemHelp[vs_mainMenu_itemHelp[temp_s0 + 663]];
            temp_s0 = 1;
        }
        vs_battle_rowTypeBuf[temp_s2++] = temp_s0;
        D_80109A60[temp_s2] = 3;
        if (var_s4 == 6) {
            sp10[temp_s2 * 2] = vs_mainMenu_itemHelp + 0x356D;
            sp10[temp_s2 * 2 + 1] = vs_mainMenu_itemHelp + 0x3574;
            if (vs_menuD_containerData->data.misc[temp_s3].id >= 0x1CA) {
                sp10[temp_s2 * 2 + 1] = vs_mainMenu_itemHelp + 0x350E;
                vs_battle_rowTypeBuf[temp_s2] = 1;
            }
            ++temp_s2;
            D_80109A60[temp_s2] = 4;
        }

        sp10[temp_s2 * 2] = vs_mainMenu_itemHelp + 0x3586;
        sp10[temp_s2 * 2 + 1] = vs_mainMenu_itemHelp + 0x358A;
        ++temp_s2;
        D_80109A60[temp_s2] = 5;
        vs_mainMenu_addMenuActions(
            temp_s2, var_s4 + 0x59, (char const**)&sp10, (int*)vs_battle_rowTypeBuf);
        D_80109A68 = 9;
        break;
    case 9:
        vs_mainMenu_printInformation(
            vs_mainMenu_getSelectedAction(), vs_mainMenu_actionMenuState);
        vs_mainMenu_renderItemActionMenu();
        temp_s3 = vs_mainMenu_actionInputProcessed() + 1;
        if (temp_s3 != 0) {
            vs_mainMenu_flyoutLeftExcept(0x28);
            if (temp_s3 > 0) {
                vs_battle_playMenuSelectSfx();
                switch (D_80109A60[temp_s3]) {
                case 1:
                    vs_mainMenu_initInformationBox();
                    func_80106948(var_s4, getContainerIndicesOffset(var_s4,
                                              vs_menuD_containerData)[D_80109A6C - 1]
                                              - 1);
                    vs_mainMenu_clearMenuExcept(0);
                    D_80109A68 = 4;
                    break;
                case 2:
                    vs_mainMenu_initInformationBox();
                    vs_mainMenu_clearMenuExcept(0);
                    D_80109A68 = 10;
                    break;
                case 3:
                    temp_s2 = temp_s1[D_80109A6C - 1] | (var_s4 << 0xC);
                    if ((var_s4 == 6)
                        && (vs_menuD_containerData->data.misc[temp_s1[D_80109A6C - 1] - 1]
                                .count
                            >= 2)) {
                        temp_s2 |= 0x10000;
                    }
                    discardMenu(temp_s2);
                    D_80109A68 = 0xB;
                    break;
                case 4:
                    discardMenu(temp_s1[D_80109A6C - 1] | (var_s4 << 0xC) | 0x20000);
                    D_80109A68 = 0xB;
                    break;
                case 5:
                    vs_mainMenu_initInformationBox();
                    displaySortMenu(var_s4 + 1);
                    D_80109A68 = 0xC;
                    break;
                }
                break;
            }
            vs_battle_playMenuLeaveSfx();
            if (temp_s3 == menuSelectionQuit) {
                vs_mainMenu_dismissInformationBox();
                return menuSelectionQuit;
            }
            D_80109A68 = 0;
        }
        break;
    case 10:
        if (vs_mainmenu_ready() != 0) {
            temp_s3 = getParentItemIndex(
                var_s4, temp_s1[D_80109A6C - 1] - 1, &vs_menuD_containerData->data);
            if (temp_s3 != 0) {
                var_s4 = 0;
            } else {
                temp_s3 = getSetShieldIndex(
                    var_s4, temp_s1[D_80109A6C - 1] - 1, &vs_menuD_containerData->data);
                var_s4 = 3;
            }
            temp_s2 = countContainerItems(var_s4, &vs_menuD_containerData->data);
            temp_v0_17 = getContainerItemIndex(var_s4, temp_s3 - 1,
                getContainerIndicesOffset(var_s4, vs_menuD_containerData));
            temp_s3 = temp_v0_17 - 1;
            if ((temp_s2 < 9) || (temp_s3 < 8)) {
                temp_s2 = 0;
            } else {
                temp_a0 = (temp_s2 - 8);
                if (temp_a0 < temp_s3) {
                    temp_s2 = temp_a0;
                    temp_s3 -= temp_s2;
                } else {
                    temp_s2 = temp_v0_17 - 2;
                    temp_s3 = 1;
                }
            }
            menuCursorRow(vsSubmenuTransferCategory) = (var_s4 + 1) & 7;
            temp_v0_18 = vsSubmenuTransferItemList(var_s4);
            menuCursorRow(temp_v0_18) = temp_s3;
            menuCursorPage(temp_v0_18) = temp_s2;
            D_80109A68 = 1;
        }
        break;
    case 11:
        temp_s3 = discardMenu(0);
        if (temp_s3 != 0) {
            vs_mainMenu_initInformationBox();
            vs_mainMenu_flyoutLeftExcept(0x28);
            vs_mainMenu_clearMenuExcept(0);
            if (temp_s3 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            D_80109A68 = 4;
        }
        break;
    case 12:
        temp_s3 = displaySortMenu(0);
        if (temp_s3 != 0) {
            vs_mainMenu_flyoutLeftExcept(0x28);
            vs_mainMenu_clearMenuExcept(0);
            if (temp_s3 == menuSelectionQuit) {
                return menuSelectionQuit;
            }
            D_80109A68 = 4;
        }
        break;
    case 13:
        if (vs_mainmenu_ready() != 0) {
            temp_v0_19 = vs_main_allocHeapR(0x6C00U);
            temp_s3_7 = temp_v0_19 + 0x6400;
            temp_s1_4 = temp_v0_19 + 0x6000;
            temp_s2 = func_80106C64(7, temp_s3_7, temp_s1_4, temp_v0_19);
            D_80109A69 = temp_s2 == 0;
            if (D_80109A69 != 0) {
                vs_mainmenu_setInformationMessage(
                    (char*)&menuTextTable[menuTextTable[D_80109A7A + 0x1D]]);
            } else {
                vs_mainmenu_setMenuRows(temp_s2,
                    menuRowInfo(vsSubmenuTransferItemList(var_s4), 2, 25), temp_s3_7,
                    temp_s1_4);
            }
            vs_main_freeHeapR(temp_v0_19);
            D_80109A68 = 0xE;
        }
        break;
    case 14:
        if (vs_mainmenu_ready() != 0) {
            vs_mainMenu_storeCursor();
            func_801072B0(1);
            D_80109A68 = 0xF;
        }
        break;
    case 15:
        temp_s3 = func_801072B0(0);
        if (temp_s3 != 0) {
            vs_mainMenu_initInformationBox();
            if (temp_s3 < 0) {
                if (temp_s3 == menuSelectionQuit) {
                    return menuSelectionQuit;
                } else {
                    D_80109A68 = 5;
                    break;
                }
            } else {
                // Pointless check and duplicated loops
                if (D_80109A7A != 0) {
                    while ((temp_s2 = vs_menu_inventoryStorage->itemsToTransfer[0])) {
                        copyContainerItem((temp_s2 >> 8) | 0x10, &D_80109A88->data,
                            (temp_s2 - 1) & 0xFF, &vs_menu_inventoryStorage->unk87B0);
                        initContainerObject((temp_s2 >> 8), (temp_s2 - 1) & 0xFF,
                            &vs_menu_inventoryStorage->unk87B0);
                        func_80106A50();
                    }
                } else {
                    while ((temp_s2 = vs_menu_inventoryStorage->itemsToTransfer[0])) {
                        copyContainerItem((temp_s2 >> 8) | 0x10, &D_80109A88->data,
                            (temp_s2 - 1) & 0xFF, &vs_menu_inventoryStorage->unk87B0);
                        initContainerObject((temp_s2 >> 8), (temp_s2 - 1) & 0xFF,
                            &vs_menu_inventoryStorage->unk87B0);
                        func_80106A50();
                    }
                }
                for (temp_s3 = 0; temp_s3 < 7; ++temp_s3) {
                    defragmentContainerItems(temp_s3, D_80109A88);
                }
                vs_mainMenu_clearMenuExcept(0);
                D_80109A68 = 17;
            }
        }
        break;
    case 17:
        return vs_mainmenu_ready();
    }
    return 0;
}

static int func_801089BC(int arg0)
{
    static char D_80109A2C = 0;
    static char D_80109A2D = 0;
    static char D_80109A2E = 1;
    static UNUSED char _0 = 1;

    static char D_80109A70;

    int i;
    int var_s1;
    vs_MenuItem* temp_v0_2;
    int v;
    char* a0;

    if (arg0 != 0) {
        if (D_80109A2E != 0) {
            D_80109A2E = 0;
            if (vs_main_settings.cursorMemory == 0) {
                ((u_short*)D_800F4EE8.cursorMemories)[vsSubmenuTransferTop] = 0;
            }
        }
        D_80109A2C = 0;
        D_80109A70 = 0;
        return 0;
    }

    switch (D_80109A70) {
    case 0:
    case 1:
        temp_v0_2 = vs_battle_setMenuItem(D_80109A70 + menuItemsLevel1, menuStartX,
            menuTopY + (D_80109A70 + 1) * menuRowHeight, menuRowWidth, menuItemBgBlue,
            (char*)&menuTextTable[menuTextTable[D_80109A70 * 2 + 12]]);
        temp_v0_2->state = 2;
        temp_v0_2->targetPosition = menuRowX;
        ++D_80109A70;
        break;
    case 2:
        D_80109A70 += vs_mainmenu_ready();
        break;
    case 3:
        var_s1 = ((u_short*)D_800F4EE8.cursorMemories)[vsSubmenuTransferTop];

        for (i = 0; i < 2; ++i) {
            vs_battle_getMenuItem(i + menuItemsLevel1)->highlighted = i == var_s1;
        }
        if (vs_main_buttonsPressed.all & 0x10) {
            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
            return menuSelectionQuit;
        }
        if (vs_main_buttonsPressed.all & 0x40) {
            vs_battle_playMenuLeaveSfx();
            return menuSelectionCancel;
        }
        if (vs_main_buttonsPressed.all & 0x20) {
            vs_battle_playMenuSelectSfx();
            return var_s1 + 1;
        }
        D_80109A2C += 16;
        vs_battle_renderTextRawColor("OK", 0x4200C8,
            ((rsin((D_80109A2C) * 8) >> 5) + 0x40) * 0x10101, vs_scratch.depthOt - 0xC);
        v = 0x1A;
        D_80109A2D = vs_mainMenu_renderCursor(
            D_80109A2D, (((var_s1 * 0x10) - (((var_s1 * 2) & 4) - v)) << 0x10) | 0xB4);
        if (vs_main_buttonRepeat & 0x1000) {
            var_s1 += 2;
        }
        if (vs_main_buttonRepeat & 0x4000) {
            ++var_s1;
        }
        if (var_s1 >= 3) {
            var_s1 -= 3;
        }
        if (var_s1 != ((u_short*)D_800F4EE8.cursorMemories)[vsSubmenuTransferTop]) {
            vs_battle_playMenuChangeSfx();
            ((u_short*)D_800F4EE8.cursorMemories)[vsSubmenuTransferTop] = var_s1;
        }
        if (var_s1 != 2) {
            a0 = (char*)&menuTextTable[menuTextTable[var_s1 * 2 + 13]];
        } else {
            a0 = (char*)&menuTextTable[VS_menuText_OFFSET_endTransfer];
        }
        vs_mainmenu_setInformationMessage(a0);
        break;
    }
    func_80106504();
    return 0;
}

#define vs_getXY_4(x, y) (((x)) + ((y) << 16))

int vs_menuD_exec(u_char* arg0)
{
    static u_int D_80109A74;
    static char D_80109A78;
    static u_char D_80109A79;

    int temp_a2;
    int temp_s0;
    int temp_s0_2;
    int i;
    int var_s6;
    int var_a0;
    int var_v0;
    vs_MenuItem* menuItem;

    vs_mainMenu_weapons = vs_menuD_containerData->data.weapons;
    vs_mainMenu_blades = vs_menuD_containerData->data.blades;
    vs_mainMenu_grips = vs_menuD_containerData->data.grips;
    vs_mainMenu_shields = vs_menuD_containerData->data.shields;
    vs_mainMenu_armor = vs_menuD_containerData->data.armor;
    vs_mainMenu_gems = vs_menuD_containerData->data.gems;

    switch (*arg0) {
    case 0:
        vs_mainMenu_loadItemText(1);
        vs_mainMenu_initInformationBox();
        func_80103D50(0);
        vs_battle_memcpy(&vs_menu_inventoryStorage->unkC430.data,
            &vs_menu_inventoryStorage->unkFB0,
            sizeof vs_menu_inventoryStorage->unkC430.data);
        copyInventoryToContainer();
        D_80109A79 = 0;
        D_80109A78 = 0;
        D_80109A7E = 0;
        D_80109A7F = 0;
        D_80109A80 = 0;
        *arg0 = 1;
        return 0;
    case 1:
        *arg0 += vs_mainMenu_loadItemText(0);
        break;
    case 2:
        if (D_80109A78 != 0) {
            --D_80109A78;
        } else {
            func_801089BC(1);
            *arg0 = 3;
        }
        break;
    case 3:
        D_80109A74 = func_801089BC(0);
        if (D_80109A74 != 0) {
            if (D_80109A74 < 3) {
                vs_mainMenu_clearMenuExcept(0);
                vs_battle_setMenuItem(0, menuTitleX, menuTopY, menuTitleWidth,
                    menuItemBgTeal,
                    (char*)&menuTextTable[menuTextTable[D_80109A74 + 0xF]])
                    ->highlighted = 1;
                *arg0 = 4;
            } else {
                *arg0 = 6;
            }
        }
        break;
    case 4:
        if (vs_mainmenu_ready() != 0) {
            func_80107490(D_80109A74);
            *arg0 = 5;
        }
        break;
    case 5:
        D_80109A74 = func_80107490(0);
        if (D_80109A74 != 0) {
            func_80103D50(0);
            if (D_80109A74 == menuSelectionQuit) {
                *arg0 = 6;
            } else {
                vs_battle_setMenuItem(0, menuTitleX, menuTopY, menuTitleWidth,
                    menuItemBgTeal, (char*)&menuTextTable[VS_menuText_OFFSET_container])
                    ->highlighted = 1;
                D_80109A78 = 5;
                *arg0 = 2;
            }
        }
        break;
    case 6:
        if (vs_mainMenu_ensureItemTextUnloaded() != 0) {
            copyContainerToInventory();
            for (i = 0; i < 7; ++i) {
                defragmentContainerItems(i, &vs_menu_inventoryStorage->unkC430);
            }
            for (i = 0; i < 7; ++i) {
                if (countContainerItems(i, &vs_menu_inventoryStorage->unkC430.data)
                    != 0) {
                    break;
                }
            }
            vs_main_settings.containerEmpty = i == 7;
            vs_mainMenu_clearMenuExcept(0);
            vs_battle_menuState.currentMenu = vs_battle_menuState.returnState;
            vs_battle_menuState.returnState = D_80109A74 + 2;
            *arg0 = 0;
            return 0;
        }
        break;
    }

    if (D_80109A7B != 0) {
        if (D_80109A7E < 10) {
            ++D_80109A7E;
        }
        i = vs_battle_rowAnimationSteps[0xA - D_80109A7E];
    } else {
        if (D_80109A7E != 0) {
            --D_80109A7E;
        }
        i = (10 - D_80109A7E) << 5;
    }
    if (D_80109A7E != 0) {
        if (D_80109A81 == 0) {
            if (*arg0 != 6) {
                int itemCategory = ((menuCursorRow(vsSubmenuTransferCategory) - 1) & 7);
                menuItem = vs_battle_setMenuItem(menuItemAux1, i + menuTitleX,
                    menuSubtitleY, menuTitleWidth, menuItemBgTeal,
                    (char*)&menuTextTable[menuTextTable[itemCategory + 0x12
                                                        + (itemCategory == 7
                                                            && D_80109A7A != 0)]]);
                menuItem->highlighted = 1;
                if (itemCategory == 7) {
                    for (i = 0; i < 64; ++i) {
                        if (vs_menu_inventoryStorage->itemsToTransfer[i] == 0) {
                            break;
                        }
                    }
                    menuItem->max = 64;
                    menuItem->count = i;
                } else {
                    menuItem->max = D_80109A7A != 0
                                      ? vs_mainMenu_inventoryItemCapacities[itemCategory]
                                      : containerItemCapacities[itemCategory];
                    menuItem->count =
                        countContainerItems(itemCategory, &vs_menuD_containerData->data);
                }
            }
        }
    }

    if (D_80109A7C != 0) {
        if (D_80109A7F < 4) {
            ++D_80109A7F;
        }
    } else if (D_80109A7F != 0) {
        --D_80109A7F;
    }

    func_80103E24(D_80109A7F, D_80109A81);

    if (D_80109A7D != 0) {
        if (D_80109A80 == 0) {
            func_80103270();
        }
        if (D_80109A80 < 0xAU) {
            ++D_80109A80;
        }
        i = vs_battle_rowAnimationSteps[0xA - D_80109A80];
    } else {
        if (D_80109A80 != 0) {
            --D_80109A80;
        }
        i = (10 - D_80109A80) << 5;
    }
    if (D_80109A80 != 0) {
        int s3;
        i = 0x10 - i;
        vs_mainmenu_renderButtonBackground(i, 0x26, 0x90, 0xA);
        vs_mainmenu_renderButtonBackground(i, 0x36, 0x48, 0xA);
        temp_s0 = i - 8;
        vs_mainmenu_renderButton(buttonIdSquare, temp_s0, 0x24, NULL);
        vs_mainmenu_renderButton(buttonIdTriangle, i + 0x40, 0x24, NULL);
        vs_mainmenu_renderButton(buttonIdCross, temp_s0, 0x34, NULL);
        s3 = (i + 0xC) & 0xFFFF;
        vs_battle_renderTextRawColor(
            "STATUS", s3 | 0x260000, 0x202020 << (D_80109A7D & 3), NULL);
        vs_battle_renderTextRaw("CANCEL", (s3 + 0x48) | 0x260000, NULL);
        vs_battle_renderTextRawColor(
            "END", s3 | 0x360000, 0x808080 >> (D_80109A7D >> 2), NULL);

        if ((D_80109A7D >> 2) != 0) {
            if (D_80109A79 < 0xAU) {
                ++D_80109A79;
            }
            var_v0 = D_80109A79 << 5;
        } else {
            if (D_80109A79 != 0) {
                --D_80109A79;
            }
            var_v0 = vs_battle_rowAnimationSteps[D_80109A79];
        }

        i -= var_v0;
        vs_battle_renderTextRaw(D_80109A08[D_80109A7A], vs_getXY_4(i, 0x4C), NULL);
        s3 = 0;
        var_s6 = vs_getXY_4(0x70, 0x58);

        for (;; ++s3) {
            vs_battle_renderTextRaw(
                D_80109A10[s3] + 1, vs_getXY_4(8 + i, 0x58 + s3 * 12), NULL);
            if (s3 == 6) {
                break;
            }
            temp_s0_2 = countContainerItems(s3, &D_80109A88->data);
            temp_a2 =
                temp_s0_2 + countContainerItems(s3, &vs_menu_inventoryStorage->unk87B0);
            if (D_80109A7A != 0) {
                var_a0 = containerItemCapacities[s3];
            } else {
                var_a0 = vs_mainMenu_inventoryItemCapacities[s3];
            }
            func_80106464(var_a0, i + var_s6, temp_a2);
            var_s6 += vs_getXY_4(0, 12);
        }
        func_80106464(D_80109A7A != 0 ? 0x100 : 0x40, i + 0xA00070, D_80109A82);
    }
    return 0;
}

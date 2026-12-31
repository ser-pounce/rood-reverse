#include "common.h"
#include "120.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/BATTLE/BATTLE.PRG/camera.h"
#include "src/BATTLE/BATTLE.PRG/menuState.h"
#include "src/BATTLE/BATTLE.PRG/uiEquipment.h"
#include "src/MENU/MAINMENU.PRG/224.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "src/include/uiTexture.h"
#include "build/assets/MENU/ITEMHELP.BIN.h"
#include "build/assets/MENU/ITEMNAME.BIN.h"
#include "build/assets/MENU/MENU4.PRG/status.h"
#include "gpu.h"
#include <libetc.h>

static u_short statusStrings[] = {
#include "build/assets/MENU/MENU4.PRG/status.vsString"
};

/**
 * Renders stats for the supplied weapon.
 */
static void drawWeaponInfo(vs_UiWeapon* weapon)
{
    vs_mainMenu_equipmentSubtype = 1;

    vs_mainMenu_resetStats();
    vs_mainMenu_setRangeRisk(0, 0, 0, 1);

    if (weapon->blade.id != 0) {
        int i;

        vs_battle_memcpy(vs_mainMenu_equipmentStats, &weapon->classAffinityCurrent,
            sizeof weapon->classAffinityCurrent);
        vs_battle_memcpy(vs_mainMenu_equipmentStats + 48, &weapon->classAffinityBaseline,
            sizeof weapon->classAffinityBaseline);

        vs_mainMenu_equipmentStats[63] =
            weapon == &vs_battle_characterState->stats->weapon;

        for (i = 0; i < 4; ++i) {
            vs_mainMenu_equipmentStats[i + 32] = weapon->grip.types[i];
        }

        vs_mainMenu_equipmentStats[36] = weapon->damageType;

        vs_mainMenu_setDpPp(
            weapon->currentDp, weapon->maxDp, weapon->currentPp, weapon->maxPp);
        vs_mainMenu_setStrIntAgi(
            weapon->currentStr, weapon->currentInt, weapon->currentAgility, 1);

        vs_mainMenu_strIntAgi[4] = weapon->baseStr;
        vs_mainMenu_strIntAgi[5] = weapon->baseInt;
        vs_mainMenu_strIntAgi[6] = weapon->baseAgility;

        vs_mainMenu_setRangeRisk(weapon->range.x, weapon->risk, 0, 1);
    }

    vs_mainMenu_updateStatPage(7);
}

/**
 * Renders stats for the supplied shield.
 */
static void drawShieldInfo(vs_UiShield* shield)
{
    vs_mainMenu_equipmentSubtype = 8;

    vs_mainMenu_resetStats();

    if (shield->base.id != 0) {
        int i;

        vs_battle_memcpy(vs_mainMenu_equipmentStats, &shield->classAffinityCurrent,
            sizeof shield->classAffinityCurrent);
        vs_battle_memcpy(vs_mainMenu_equipmentStats + 48, &shield->classAffinityBaseline,
            sizeof shield->classAffinityBaseline);

        vs_mainMenu_equipmentStats[63] =
            shield == &vs_battle_characterState->stats->shield;

        for (i = 0; i < 4; ++i) {
            vs_mainMenu_equipmentStats[i + 32] = shield->types[i];
        }

        vs_mainMenu_setDpPp(
            shield->currentDp, shield->maxDp, shield->currentPp, shield->maxPp);
        vs_mainMenu_setStrIntAgi(
            shield->currentStr, shield->currentInt, shield->currentAgility, 1);

        vs_mainMenu_strIntAgi[4] = shield->baseStr;
        vs_mainMenu_strIntAgi[5] = shield->baseInt;
        vs_mainMenu_strIntAgi[6] = shield->baseAgility;
    }
    vs_mainMenu_updateStatPage(7);
}

/**
 * Renders stats for the supplied armor.
 */
static void drawArmorInfo(vs_UiArmor* armor)
{
    vs_mainMenu_equipmentSubtype = 16;

    vs_mainMenu_resetStats();

    if (armor->armor.id != 0) {
        int i;

        vs_battle_memcpy(vs_mainMenu_equipmentStats, &armor->classAffinityCurrent,
            sizeof armor->classAffinityCurrent);
        vs_battle_memcpy(vs_mainMenu_equipmentStats + 48, &armor->classAffinityBaseline,
            sizeof armor->classAffinityBaseline);

        vs_mainMenu_equipmentStats[63] = 0;

        for (i = 0; i < 5; ++i) {
            vs_mainMenu_equipmentStats[63] |=
                armor == &vs_battle_characterState->stats->limbs[i].armor;
        }

        for (i = 0; i < 4; ++i) {
            vs_mainMenu_equipmentStats[i + 32] = armor->types[i];
        }

        vs_mainMenu_setDpPp(armor->currentDp, armor->maxDp, 0, 0);
        vs_mainMenu_setStrIntAgi(
            armor->currentStr, armor->currentInt, armor->currentAgility, 1);

        vs_mainMenu_strIntAgi[4] = armor->baseStr;
        vs_mainMenu_strIntAgi[5] = armor->baseInt;
        vs_mainMenu_strIntAgi[6] = armor->baseAgility;
    }

    vs_mainMenu_updateStatPage(7);
}

/**
 * Renders stats for the supplied accessory.
 */
static void drawAccessoryInfo(vs_UiAccessory* accessory)
{
    vs_mainMenu_equipmentSubtype = 32;

    vs_mainMenu_resetStats();

    if (accessory->accessory.id != 0) {
        int i;
        for (i = 0; i < 16; ++i) {
            vs_mainMenu_equipmentStats[i] = accessory->classes[i & 7];
            vs_mainMenu_equipmentStats[i + 16] = accessory->affinities[i & 7];
            vs_mainMenu_equipmentStats[i + 32] =
                accessory->types[i & 7]; // BUG? Copies past end
        }

        vs_mainMenu_setStrIntAgi(
            accessory->currentStr, accessory->currentInt, accessory->currentAgility, 2);
    }

    vs_mainMenu_updateStatPage(7);
}

/**
 * Renders stats for the supplied blade.
 */
static void drawBladeInfo(vs_UiWeapon* weapon)
{
    int i;

    vs_UiEquipment* blade = &weapon->blade;
    vs_mainMenu_equipmentSubtype = 2;

    for (i = 0; i < 16; ++i) {
        vs_mainMenu_equipmentStats[i] = blade->classes[i & 7];
        vs_mainMenu_equipmentStats[i + 16] = blade->affinities[i & 7];
    }

    vs_mainMenu_setDpPp(blade->currentDp, blade->maxDp, weapon->currentPp, weapon->maxPp);
    vs_mainMenu_setStrIntAgi(blade->strength, blade->intelligence, blade->agility, 1);
    vs_mainMenu_setRangeRisk(blade->range.x, blade->cost, 0, 1);
    vs_mainMenu_updateStatPage(3);
    vs_mainMenu_renderDpPpBars(11);
}

/**
 * Renders stats for the supplied grip.
 */
static void drawGripInfo(vs_UiEquipment* grip)
{
    int i;

    vs_mainMenu_equipmentSubtype = 4;

    for (i = 0; i < 4; ++i) {
        vs_mainMenu_equipmentStats[i + 32] = grip->types[i];
    }

    vs_mainMenu_setStrIntAgi(grip->strength, grip->intelligence, grip->agility, 1);
    vs_mainMenu_updateStatPage(4);
    vs_mainMenu_renderDpPpBars(8);
}

/**
 * Renders stats for the supplied gem.
 */
static void drawGemInfo(vs_UiEquipment* gem)
{
    int i;

    vs_mainMenu_equipmentSubtype = 64;

    for (i = 0; i < 16; ++i) {
        vs_mainMenu_equipmentStats[i] = gem->classes[i & 7];
        vs_mainMenu_equipmentStats[i + 16] = gem->affinities[i & 7];
    }

    vs_mainMenu_setStrIntAgi(gem->strength, gem->intelligence, gem->agility, 1);
    vs_mainMenu_updateStatPage(3);
    vs_mainMenu_renderDpPpBars(8);
}

/**
 * Prints the blade description.
 */
static void initBladeDescription(
    vs_UiEquipment* blade, char const* menuText[], UNUSED int rowTypes[])
{
    char* str;

    vs_battle_printfArgs.strings[9] =
        vs_mainMenu_itemNames[blade->material - 1 + VS_ITEMNAME_BIN_INDEX_wood];
    vs_battle_printfArgs.strings[8] = (char*)&vs_mainMenu_itemHelp
        [vs_mainMenu_itemHelp[blade->category + VS_ITEMHELP_BIN_INDEX_dagger - 1]];
    vs_battle_printfArgs.strings[7] = (char*)&vs_mainMenu_itemHelp
        [vs_mainMenu_itemHelp[blade->damageType + VS_ITEMHELP_BIN_INDEX_blunt - 1]];
    vs_battle_printfArgs.strings[6] = (char*)&vs_mainMenu_itemHelp
        [vs_mainMenu_itemHelp[vs_mainMenu_weaponHands[blade->category - 1]
                              + VS_ITEMHELP_BIN_INDEX_oneHanded]];

    str = vs_battle_printf(vs_battle_stringBuf,
        (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp[blade->id - 1]]);
    vs_battle_printf(
        str, (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_weaponDescTemplate]);

    menuText[1] = vs_battle_stringBuf;
}

/**
 * Prints the grip description.
 */
static void initGripInfo(
    vs_UiEquipment* grip, char const* menuText[], UNUSED int rowTypes[])
{
    char* str;

    u_short* gripId = &grip->id;

    vs_battle_printfArgs.strings[5] = (char*)&vs_mainMenu_itemHelp
        [vs_mainMenu_itemHelp[grip->category + VS_ITEMHELP_BIN_INDEX_hiltGrip - 1]];

    str = vs_battle_printf(vs_battle_stringBuf,
        (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp[*gripId - 6]]);
    vs_battle_printf(
        str, (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_gripTemplate]);

    menuText[1] = vs_battle_stringBuf;
}

/**
 * Prints the gem description.
 */
static void initGemInfo(
    vs_UiEquipment* gem, char const* menuText[], UNUSED int rowTypes[])
{
    vs_battle_memcpy(vs_battle_stringBuf,
        &vs_mainMenu_itemHelp[vs_mainMenu_itemHelp[gem->id - 261
                                                   + VS_ITEMHELP_BIN_INDEX_gemFeldspar]],
        96);

    menuText[1] = vs_battle_stringBuf;
}

static char* limbStatuses[] = { "DYING", "BAD", "AVERAGE", "GOOD", "EXCELLENT", NULL };

/**
 * Renders weapon components.
 *
 * @return The description text.
 */
static char const* drawWeaponInfoRow(int row, vs_UiWeapon* weapon)
{
    char const* menuText[2];
    int rowType;

    menuText[1] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_noGems];

    switch (row) {
    case 0:
        vs_mainMenu_setWeaponRow(weapon, menuText, &rowType, vs_battle_stringBuf);
        menuText[0] = weapon->name;
        break;

    case 1:
        initBladeDescription(&weapon->blade, menuText, &rowType);
        drawBladeInfo(weapon);
        break;

    case 2:
        initGripInfo(&weapon->grip, menuText, &rowType);
        drawGripInfo(&weapon->grip);
        break;

    case 3:
    case 4:
    case 5:
        if (weapon->gems[row - 3].id != 0) {
            initGemInfo(&weapon->gems[row - 3], menuText, &rowType);
            drawGemInfo(&weapon->gems[row - 3]);
        } else {
            vs_mainMenu_renderDpPpBars(8);
            vs_mainMenu_resetStats();
        }
        break;
    }

    vs_battle_getMenuItem(row + menuItemsLevel2)->highlighted = 1;

    return menuText[1];
}

/**
 * Renders shield components.
 *
 * @return The description text.
 */
static char const* drawShieldInfoRow(int row, vs_UiShield* shield)
{
    char const* menuText[2];
    int rowType;

    menuText[1] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_noGems];

    if (row == 0) {
        vs_mainMenu_setShieldRow(shield, menuText, &rowType, vs_battle_stringBuf);
    } else if (row < 0) {

    } else if (row < 4) {
        if (shield->gems[row - 1].id != 0) {
            initGemInfo(&shield->gems[row - 1], menuText, &rowType);
            drawGemInfo(&shield->gems[row - 1]);
        } else {
            vs_mainMenu_renderDpPpBars(8);
            vs_mainMenu_resetStats();
        }
    }
    vs_battle_getMenuItem(row + menuItemsLevel2)->highlighted = 1;
    return menuText[1];
}

/**
 * Renders armor row.
 *
 * @return The description text.
 */
static char const* drawArmorInfoRow(vs_UiArmor* arg0)
{
    char const* menuText[2];
    int rowType;

    vs_mainMenu_setArmorRow(arg0, menuText, &rowType, vs_battle_stringBuf);

    return menuText[1];
}

/**
 * Renders accessory row.
 *
 * @return The description text.
 */
static char const* drawAccessoryInfoRow(vs_UiAccessory* arg0)
{
    char const* menuText[2];
    vs_InventoryArmor armor;
    int rowType[2];

    vs_battle_copyUiAccessoryStats(&armor, arg0);
    vs_mainMenu_setArmorRowFromInventory(&armor, menuText, rowType, vs_battle_stringBuf);

    return menuText[1];
}

/**
 * Indicates whether the desired element is reachable from
 * the current element.
 *
 * @return True / false
 */
static int equipmentDetailElementSelectable(int newSelection, int flags)
{
    int v0;
    int v1;
    int ret = 0;

    switch (newSelection) {
    case 0:
        ret = (flags >> 5) & 1;
        break;

    case 1:
        ret = (flags >> 6) & 1;
        break;

    case 5:
    case 6:
    case 7:
        ret = vs_mainMenu_itemStatPage != statPageType;
        break;

    case 8:
        ret = vs_mainMenu_itemStatPage == statPageAffinity;
        break;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        v1 = newSelection - 9;
        v0 = flags & 0xF;
        ret = (v0 < v1) ^ 1;
        break;

    case 16:
    case 17:
        ret = (flags >> 4) & 1;
        break;

    case 2:
    case 3:
    case 4:
    case 18:
    case 19:
    case 20:
        ret = 1;
        break;
    }

    return ret;
}

/**
 * Iterates through the navigationMap to determine the next element
 * to select.
 *
 * @return The next element to select.
 */
static int updateEquipmentDetailSelection(u_int newSelection, int flags)
{
    int direction = 0;
    int previousSelection = newSelection;

    if (vs_main_buttonRepeat & PADLup) {
        direction = 1;
    } else if (vs_main_buttonRepeat & PADLdown) {
        direction = 2;
    } else if (vs_main_buttonRepeat & PADLleft) {
        direction = 3;
    } else if (vs_main_buttonRepeat & PADLright) {
        direction = 4;
    }
    if (direction != 0) {
        newSelection =
            vs_mainMenu_statusViewNavigationMap[previousSelection][direction - 1];
    }

    while (1) {
        if (equipmentDetailElementSelectable(newSelection, flags)) {
            break;
        }

        if (previousSelection == newSelection) {

            if ((newSelection - 2) < 14) {
                do {
                    --newSelection;
                } while (!equipmentDetailElementSelectable(newSelection, flags));

                return newSelection;
            }

            do {
                ++newSelection;
            } while (!equipmentDetailElementSelectable(newSelection, flags));

            return newSelection;
        }

        previousSelection = newSelection;
        newSelection =
            vs_mainMenu_statusViewNavigationMap[previousSelection][direction - 1];
    }

    return newSelection;
}

static int screenXPos = 0;
static int screenYPos = 0;
static int previousActor = 0;
static int selectedActor = 0;
static int drawBackgroundFirst = 0;
static int fadeScreen = 0;
static int screenAnimationStep = 0;
static char renderBasicStatsState = 0;
static char basicStatsAnimState = 0;
static char basicStatsAnimDelay = 0;
static char initializedActor = 0;

/**
 * Resets values.
 *
 * @param arg0
 */
static void initEquipmentScreen(int actor)
{
    if (actor == 0) {
        renderBasicStatsState = 1;
        basicStatsAnimDelay = 4;
    } else if (initializedActor == 0) {
        func_800CB654(1);
        renderBasicStatsState = 4;
        basicStatsAnimDelay = 4;
    } else {
        renderBasicStatsState = 2;
        basicStatsAnimDelay = 4;
    }

    initializedActor = actor;
}

/**
 * Determines the next actor for L1 / R1 navigation.
 */
static int getNextValidActor(int currentActor, int targetActor)
{
    int temp_a0;

    while (1) {

        currentActor = (currentActor + targetActor) % 15;
        temp_a0 = vs_battle_getActorFlags(currentActor);

        if ((vs_battle_actors[currentActor] != NULL)
            && (vs_battle_actors[currentActor]->role < 5)
            && (temp_a0 & 0x01000001) == 1) {
            break;
        }
    }

    return currentActor;
}

static char delayScreenUpdate = 0;

/**
 * Slides to the next or previous actor.
 *
 * @param init Packed value
 *
 * - Bits 0-3: Target actor
 *
 * - Bit 4: 1 == forward, 0 == reverse
 * @return True if animation complete.
 */
static int switchCurrentActor(int init)
{
    enum state {
        menuLoaded,
        menuLoading,
        animateForward,
        menuLoadedReverse,
        menuLoadingReverse,
        animateReverse,
        complete
    };

    static u_int state = menuLoaded;

    if (init != 0) {
        if (selectedActor == 0) {
            state = menuLoading;
        } else {
            vs_battle_playSfx10();
            state = menuLoaded;
        }

        if (init & 0x10) {
            state += 3;
        }

        selectedActor = init & 0xF;

        vs_battle_setMenuItem(4, menuTitleX, menuTopY, menuTitleWidth, menuItemBgTeal,
            vs_battle_actors[selectedActor - 1]->stats->name)
            ->highlighted = 1;

        return 0;
    }

    switch (state) {
    case menuLoaded:
        if (screenAnimationStep < 160) {
            drawBackgroundFirst = 1;
            screenAnimationStep += 32;
            break;
        } else {
            drawBackgroundFirst = 0;
            func_800F9E0C();
        }
        // Fallthrough

    case menuLoading:
        fadeScreen = 1;

        func_800F9A24(selectedActor - 1);

        delayScreenUpdate = 1;
        screenAnimationStep = -160;
        state = animateForward;

        break;

    case animateForward:
        if (screenAnimationStep < 0) {
            screenAnimationStep += 32;
            break;
        }

        fadeScreen = 0;
        state = complete;

        return 1;

    case menuLoadedReverse:
        if (screenAnimationStep >= -159) {
            fadeScreen = 1;
            screenAnimationStep -= 32;
            break;
        }

        func_800F9E0C();
        // Fallthrough

    case menuLoadingReverse:
        fadeScreen = 0;

        func_800F9A24(selectedActor - 1);

        delayScreenUpdate = 1;
        screenAnimationStep = 160;
        state = animateReverse;

        break;

    case animateReverse:
        if (screenAnimationStep > 0) {
            drawBackgroundFirst = 1;
            screenAnimationStep -= 32;
            break;
        }

        drawBackgroundFirst = 0;
        state = complete;
        return 1;

    case complete:
        return 1;
    }

    return 0;
}

/**
 * Used for the stats of unanalyzed enemies.
 *
 * @param withMax Optionally appends "· ???" for values with a maximum.
 */
static void renderUnknownValue(int xy, int withMax, u_long* before)
{
    int i;

    if (withMax != 0) {
        for (i = 0; i < 3; ++i) {
            vs_battle_setSprite(128, xy, vs_uiWH(questionMarkSmall), before)[4] =
                vs_uiUV0Clut(questionMarkSmall);
            xy -= 5;
        }
        vs_battle_renderValue(2, xy, 0, before);
        xy -= 7;
    }

    xy += -1 << 16;

    for (i = 0; i < 3; ++i) {
        vs_battle_setSprite(128, xy, vs_uiWH(questionMarkLarge), before)[4] =
            vs_uiUV0Clut(questionMarkLarge);
        xy -= 6;
    }
}

/**
 * Renders a single bar
 *
 * @param colorIndex High byte indicates if enemy has been analyzed,
 * if not then the bar is rendered as if it were full.
 */
static void renderStatBar(int colorIndex, int current, int max, int xy)
{
    if (max == 0) {
        current = 0;
        max = 1;
    }

    if ((colorIndex >> 8) == 0) {
        current = max;
    }

    current <<= 6;

    vs_battle_renderStatBar(
        colorIndex & 0xFF, ((current + max) - 1) / max, vs_scratch.depthOt - 3, xy);
}

/**
 * Renders HP / MP / Risk stats of current actor.
 */
static void renderBasicStats(void)
{
    int i;
    int y;
    vs_ActorStats* stats = vs_battle_actors[selectedActor - 1]->stats;
    u_long* insertBefore = vs_scratch.depthOt - 3;

    switch (renderBasicStatsState) {
    case 0:
        break;
    case 1:
        if (basicStatsAnimState == 0) {
            if (basicStatsAnimDelay == 0) {
                func_800CB654(0);
                renderBasicStatsState = 0;
            } else {
                --basicStatsAnimDelay;
            }
        } else {
            --basicStatsAnimState;
            stats = vs_battle_actors[previousActor - 1]->stats;
        }
        break;

    case 2:
        if (basicStatsAnimState != 0) {
            --basicStatsAnimState;
            stats = vs_battle_actors[previousActor - 1]->stats;
        } else if (basicStatsAnimDelay == 0) {
            renderBasicStatsState = 3;
        } else {
            --basicStatsAnimDelay;
        }
        break;

    case 3:
        if (basicStatsAnimState < 4) {
            ++basicStatsAnimState;
        } else {
            renderBasicStatsState = 0;
        }
        break;

    case 4:
        if (D_800EB9B0 == 0x200000) {
            if (basicStatsAnimDelay == 0) {
                renderBasicStatsState = 3;
            } else {
                --basicStatsAnimDelay;
            }
        }
        break;
    }

    if (basicStatsAnimState == 0) {
        return;
    }

    y = ((basicStatsAnimState * 8) - 22) << 16;

    if (stats->isAnalyzed) {

        i = vs_battle_renderValue(0, y | 66, stats->maxHP, insertBefore);
        vs_battle_renderValue(2, i, 0, insertBefore);
        vs_battle_renderValue(1, i + 0xFFFEFFF9, stats->currentHP, insertBefore);

        i = vs_battle_renderValue(0, y | 136, stats->maxMP, insertBefore);
        vs_battle_renderValue(2, i, 0, insertBefore);
        vs_battle_renderValue(1, i + vs_getXY(-7, -2), stats->currentMP, insertBefore);

        y += 15 << 16;

        vs_battle_renderValue(1, y | 64, stats->risk, insertBefore);

        y += 1 << 16;
    } else {
        renderUnknownValue(y | 66, 1, insertBefore);
        renderUnknownValue(y | 136, 1, insertBefore);

        y += 16 << 16;

        renderUnknownValue(y | 64, 0, insertBefore);
    }

    for (i = 0; i < 3; ++i) {
        vs_battle_setSpriteDefaultTexPage(384,
            D_800EBBEC[i] + ((basicStatsAnimState - 4) << 0x13), D_800EBBFC[i] | 0x90000,
            insertBefore)[4] = D_800EBC00[i] | 0x37F60000;
    }

    y += -8 << 16;
    i = stats->isAnalyzed << 8;

    renderStatBar(i, stats->currentHP, stats->maxHP, y | 10);
    renderStatBar(i | 1, stats->currentMP, stats->maxMP, y | 80);

    y += 4 << 16;

    renderStatBar(i | 2, stats->risk, 100, y | 10);
}

/**
 * Status represented as a colored square.
 *
 * @param subdued Final color shifted right by this amount, in practice either 0 or 1.
 */
static void drawStatusIndicator(int colorIndex, int xy, int subdued)
{
    u_int color;
    u_long* prim;
    u_long* temp_t1;

    temp_t1 = vs_scratch.frontOt;
    prim = vs_scratch.nextPrim;
    color = D_800EBC54[colorIndex] >> subdued;
    prim[0] = (*temp_t1 & 0xFFFFFF) | 0x06000000;
    prim[1] = color | (primTile << 24);
    prim[2] = xy;
    prim[3] = vs_getWH(7, 7);
    prim[4] = (color * 2) | (primTile << 24);
    prim[5] = xy + vs_getXY(1, 1);
    prim[6] = vs_getWH(5, 5);
    *temp_t1 = vs_getTagAddr(prim);
    vs_scratch.nextPrim = prim + 7;
}

/**
 * Draws the lines extending from the model to the limb name.
 */
static void drawLimbLeaderLine(int limb, int xy, UNUSED int arg2, int opaque)
{
    int temp_t2;
    int temp_v0;
    u_long* prim;
    u_long* temp_t0;
    int x;

    opaque = (0x687018 << opaque) | ((33 - opaque) << 25);
    temp_t2 = limb * 16 + 42;
    limb = ((xy >> 16) - temp_t2);

    prim = vs_scratch.nextPrim;
    temp_t0 = vs_scratch.depthOt;

    x = (short)xy;

    if (limb < 0) {
        limb = -limb;
    }

    limb = (limb * 3) >> 1;

    prim[0] = (temp_t0[-1] & 0xFFFFFF) | 0x08000000;
    prim[1] = 0xE1000000;
    prim[2] = opaque;
    prim[3] = xy;
    temp_v0 = ((x + ((limb * 2) / 3)) & 0xFFFF) | (temp_t2 << 0x10);
    prim[4] = temp_v0;
    prim[5] = (temp_t0[-1] & 0xFFFFFF) | 0x03000000;
    prim[6] = opaque;
    prim[7] = temp_v0;
    prim[8] = (temp_t2 << 0x10) | 216;
    temp_t0[-1] = vs_getTagAddr(prim);
    prim += 9;
    vs_scratch.nextPrim = prim;
}

/**
 * Displays the stats's current status effects, sliding in from the left
 * depending on the animation step.
 */
static void renderStatusIcons(vs_ActorStats* stats, int animationStep)
{
    int i;

    u_int flags = vs_battle_getStatusFlags(stats);
    int statusCount = 0;

    for (i = 0; i < 32; ++i) {

        int column = statusCount & 7;

        if ((flags >> i) & 1) {
            int x;
            int y;
            int new_var = 16;
            int row = statusCount >> 3;
            ++statusCount;
            column *= 16;
            x = column - (animationStep - new_var);
            y = ((row * new_var) + 144) << new_var;

            if (i >= new_var) {
                // Element indicator
                vs_battle_setSpriteDefaultTexPage(128, ((x + 8) & 0xFFFF) | y,
                    vs_getWH(8, 8), vs_scratch.depthOt - 2)[4] =
                    ((((i & 3) * 8) + vs_uiUV(elementAir))
                        | (vs_uiGetClutAt(VS_UI_CLUT_18) << 16));
            }

            // Nasty match hack
            stats = (vs_ActorStats*)vs_battle_setSpriteDefaultTexPage(
                128, (x & 0xFFFF) | y, vs_getWH(16, 16), vs_scratch.depthOt - 2);

            // 0x0F0F906A = Flags for toggling the icon palette
            ((u_long*)stats)[4] =
                (vs_battle_statusIconTexOffsets[i]
                    | (((0x0F0F906A >> i) & 1) ? (vs_uiGetClutAt(VS_UI_CLUT_5) << 16)
                                               : (vs_uiGetClutAt(VS_UI_CLUT_4) << 16)));
            // 0x37F90000 : 0x37F80000
        }
    }
}

static u_char selectedElement;

/**
 * Updates the description box and ensures status navigation is
 * bounded correctly.
 */
static int navigateStatusModifiers(vs_ActorStats* stats, int arg1)
{
    static char animationState = 0;
    static char activeStatusModifiers[32];
    static u_char selectedStatusModifier;
    static u_char statusModifierCount;
    static UNUSED vs_ActorStats* previousStats;

    int yPos;
    int xPos;

    if (stats != NULL) {

        xPos = vs_battle_getStatusFlags(stats);

        if (xPos == 0) {
            return 1;
        }

        previousStats = stats;
        statusModifierCount = 0;

        for (yPos = 0; yPos < 32; ++yPos) {
            if ((xPos >> yPos) & 1) {
                activeStatusModifiers[statusModifierCount++] = yPos;
            }
        }

        if (arg1 == 0) {
            if (selectedStatusModifier >= statusModifierCount) {
                selectedStatusModifier = statusModifierCount - 1;
            }
        } else if (selectedElement == 11) {
            selectedStatusModifier = 0;
        } else {
            if (statusModifierCount < 8) {
                selectedStatusModifier = statusModifierCount - 1;
            } else {
                selectedStatusModifier = 7;
            }
        }

    } else {

        arg1 = 1;

        if (vs_main_buttonsPressed.all & PADRup) {
            return 2;
        }

        if (vs_main_buttonsPressed.all & PADRdown) {
            return 3;
        }

        if (vs_main_buttonsState & PADRleft) {

            xPos = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickX);
            yPos = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickY);

            if (xPos == 0) {
                if (yPos == 0) {
                    if (vs_main_buttonsState & PADLup) {
                        yPos = -64;
                    }
                    if (vs_main_buttonsState & PADLdown) {
                        yPos = 64;
                    }
                    if (vs_main_buttonsState & PADLleft) {
                        xPos = -64;
                    }
                    if (vs_main_buttonsState & PADLright) {
                        xPos = 64;
                    }
                }
            }

            screenXPos += xPos;
            screenYPos -= yPos;

            if (screenYPos < 0) {
                screenYPos = 0;
            }

            if (screenYPos > 896) {
                screenYPos = 896;
            }

            return 0;
        }

        yPos = selectedStatusModifier;

        if (vs_main_buttonRepeat & PADLup) {
            if (yPos < 8) {
                vs_battle_playMenuChangeSfx();
                selectedElement = 11;
                return 1;
            }
            yPos -= 8;
        }

        if (vs_main_buttonRepeat & PADLdown) {
            if ((statusModifierCount >= 8) && (yPos < 8)) {
                yPos += 8;
                if (yPos >= statusModifierCount) {
                    yPos = statusModifierCount - 1;
                }
            }
        }

        if (vs_main_buttonRepeat & PADLleft) {
            if (yPos & 7) {
                --yPos;
            }
        }

        if (vs_main_buttonRepeat & PADLright) {

            if (((yPos & 7) == 7) || (yPos == statusModifierCount - 1)) {
                vs_battle_playMenuChangeSfx();
                selectedElement = 6;
                return 1;
            }

            if (++yPos >= statusModifierCount) {
                yPos = statusModifierCount - 1;
            }
        }

        if (yPos != selectedStatusModifier) {
            vs_battle_playMenuChangeSfx();
            selectedStatusModifier = yPos;
        }
    }

    vs_mainmenu_setInformationMessage(
        (char*)&statusStrings[statusStrings[activeStatusModifiers[selectedStatusModifier]
                                            + VS_status_INDEX_strDown]]);

    if (arg1 != 0) {
        animationState = vs_mainMenu_renderCursor(
            animationState, (((selectedStatusModifier & 7) * 16) + 2)
                                | ((((selectedStatusModifier >> 3) * 16) + 136) << 0x10));
        vs_mainMenu_cursorColor = 1;
    }

    return 0;
}

/**
 * Returns limb count from 0-6  (although in practice any actor has at least 1).
 */
static int getLimbCount(int actor)
{
    int i;

    for (i = 0; i < 6; ++i) {
        if (vs_battle_actors[actor]->stats->limbs[i].nameIndex == 0) {
            break;
        }
    }

    return i;
}

/**
 * Determines equipment row count.
 *
 * @return Number of limbs + 2, +1 if the actor has an accessory.
 */
static int getEquipmentListRowCount(void)
{
    return getLimbCount(selectedActor - 1) + 2
         + (vs_battle_actors[selectedActor - 1]->stats->accessory.accessory.id != 0);
}

enum renderLimbUiState { renderLimbUiNone, renderLimbUiInit };

/**
 * Draws the condition, text, lines etc. for all limbs.
 *
 * @param init
 * @return Current state if init == -3, 0 otherwise.
 */
static int renderLimbUi(int init)
{
    static char state = 0;
    static u_char tempSelectedActor = 0;
    static int limbAnimSteps[6];

    int lineXy[2];
    vs_ActorStats* stats;
    vs_UiEquipment_limb* limb;
    int limbCount;
    int sp20;
    int sp24;
    int temp_s6;
    int limbStatus;
    int i;
    int step;

    stats = vs_battle_actors[tempSelectedActor]->stats;
    limbCount = getLimbCount(tempSelectedActor);

    if (init != 0) {
        if (init > 0) {
            menuCursorRow(vsSubmenuStatusLimb) = init - 1;
            return 0;
        }

        if (init == -3) {
            return state;
        }

        if (init == -2) {
            state = 3;
        } else {
            tempSelectedActor = selectedActor - 1;
            vs_mainMenu_populateBaseStats(tempSelectedActor);
            for (i = 0; i < 6; ++i) {
                limbAnimSteps[i] = 12 + i;
            }
            state = 1;
        }

        return 0;
    }

    switch (state) {
    case renderLimbUiNone:
        break;

    case renderLimbUiInit:
        renderStatusIcons(stats, vs_battle_rowAnimationSteps[limbAnimSteps[0]]);

        for (i = 0; i < limbCount; ++i) {

            limb = &stats->limbs[i];
            step = limbAnimSteps[i];

            vs_battle_renderTextRaw(vs_battle_limbNames[limb->nameIndex],
                (vs_battle_rowAnimationSteps[step] + 216) | ((34 + i * 16) << 16), NULL);

            limbStatus = vs_battle_getLimbStatus(limb);

            drawStatusIndicator(limbStatus,
                (vs_battle_rowAnimationSteps[step] + 216) | ((36 + i * 16) << 16), 0);
            vs_battle_renderTextRaw(limbStatuses[limbStatus],
                (vs_battle_rowAnimationSteps[step] + 224) | ((34 + i * 16) << 16), 0);

            if (step < 8) {
                func_800A13EC(1, limb->unk5, lineXy, 0);
                drawLimbLeaderLine(i, lineXy[0], 8 - step, 0);
            }

            limbStatus = 0;

            if (step != 0) {
                limbAnimSteps[i] = step - 1;
            } else {
                limbStatus = 1;
            }
        }

        if (limbStatus != 0) {
            state = 2;
        }

        break;

    case 2:
        renderStatusIcons(stats, 0);

        step = menuCursorRow(vsSubmenuStatusLimb);

        for (i = 0; i < limbCount; ++i) {

            limb = &stats->limbs[i];
            temp_s6 = step >> 7;
            sp20 = step - 128;
            sp24 = temp_s6 - 1;

            vs_battle_renderTextRawColor(vs_battle_limbNames[limb->nameIndex],
                216 | ((34 + i * 16) << 16),
                i == sp20 ? vs_getRGB888(128, 128, 128) >> sp24
                          : vs_getRGB888(128, 128, 128) >> temp_s6,
                0);

            limbStatus = vs_battle_getLimbStatus(limb);

            drawStatusIndicator(
                limbStatus, (0x24 + i * 0x10) * 0x10000 | 0xD8, temp_s6 - (i == sp20));
            vs_battle_renderTextRawColor(limbStatuses[limbStatus],
                224 | ((34 + i * 16) << 16),
                i == sp20 ? vs_getRGB888(128, 128, 128) >> sp24
                          : vs_getRGB888(128, 128, 128) >> temp_s6,
                0);

            func_800A13EC(1, limb->unk5, lineXy, 0);

            if (!(step & 0x80) && ((fadeScreen | drawBackgroundFirst) == 0)) {
                drawLimbLeaderLine(i, lineXy[0], 8, i == step);
            }
        }
        break;

    case 3:
        renderStatusIcons(stats, limbAnimSteps[0] << 5);

        for (i = 0; i < limbCount; ++i) {
            if (limbAnimSteps[i] < 8) {

                limb = &stats->limbs[i];
                ++limbAnimSteps[i];

                vs_battle_renderTextRaw(vs_battle_limbNames[limb->nameIndex],
                    ((limbAnimSteps[i] << 5) + 216) | ((34 + i * 16) << 16), 0);

                limbStatus = vs_battle_getLimbStatus(limb);

                drawStatusIndicator(limbStatus,
                    ((limbAnimSteps[i] << 5) + 216) | ((36 + i * 16) << 16), 0);
                vs_battle_renderTextRaw(limbStatuses[limbStatus],
                    ((limbAnimSteps[i] << 5) + 224) | ((34 + i * 16) << 16), 0);
            } else {
                state = 0;
            }
        }
        break;
    }
    return 0;
}

/**
 *  Slides the selected row to the left.
 */
static void setActiveRow(int row)
{
    vs_MenuItem* menuItem;

    vs_mainMenu_menuItemFlyoutRight(4);

    menuItem = vs_battle_getMenuItem(row + menuItemsLevel1);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 155;
    menuItem->highlighted = 1;
    menuItem->subText = NULL;
}

/**
 * Sets the title and initiates the transition animation for the
 * equiment details screen.
 *
 * @param selectedRow
 */
static void animateEquipmentDetailTransition(int selectedRow)
{
    char icon;
    vs_MenuItem* menuItem =
        vs_battle_setMenuItem(menuItemsSecondary, -164, menuTopY, 164, menuItemBgTeal,
            (char*)&statusStrings[statusStrings[selectedRow < 2
                                                    ? selectedRow + VS_status_INDEX_weapon
                                                    : VS_status_INDEX_armor]]);

    menuItem->state = menuItemStateSlideLeftEdge;
    menuItem->targetPosition = 16;
    menuItem->highlighted = 1;

    icon = 28;

    if (selectedRow == 0) {
        icon = 24;
    } else if (selectedRow == 1) {
        icon = 27;
    }

    menuItem->rowIcon = icon;

    menuItem = vs_battle_getMenuItem(selectedRow + menuItemsLevel1);
    menuItem->state = menuItemStateSlideY;
    menuItem->targetPosition = menuTopY;
}

/**
 * General UI init routines.
 */
static void initUi(int selectedRow, int classAffinity)
{
    animateEquipmentDetailTransition(selectedRow);
    vs_mainMenu_drawClassAffinityType(classAffinity);
    vs_mainMenu_renderEquipStats(1);
}

/**
 * Renders the weapon and gems if any.
 */
static void setWeaponRow(int row, vs_UiWeapon* weapon, int init)
{
    char const* menuText[2];
    u_int rowType;

    int xOffset = 158;
    int gemSlots = weapon->grip.gemSlots;

    if (row == 1) {
        vs_InventoryBlade blade;
        vs_battle_copyUiBladeStats(&blade, &weapon->blade);
        vs_mainMenu_setBladeRow(&blade, menuText, &rowType, vs_battle_stringBuf);
    } else if (row == 2) {
        vs_InventoryGrip grip;
        vs_battle_copyUiGripStats(&grip, &weapon->grip);
        vs_mainMenu_setGripRow(&grip, menuText, &rowType, vs_battle_stringBuf);
    } else {

        // xOffset temporarily reused as the gem index
        xOffset = row - 3;

        if (xOffset < gemSlots) {
            menuText[1] = 0;
            menuText[0] = (char*)&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_none];
            rowType = 0x58000000;

            if (weapon->gems[xOffset].id != 0) {
                vs_InventoryGem gem;
                vs_battle_copyUiGemStats(&gem, &weapon->gems[xOffset]);
                vs_mainMenu_setGemRow(&gem, menuText, &rowType, vs_battle_stringBuf);
            }

            xOffset = 151;
        } else {
            xOffset = 0;
        }
    }

    vs_mainMenu_deactivateMenuItem(row + menuItemsLevel2);

    if (xOffset != 0) {
        vs_MenuItem* menuItem =
            vs_battle_setMenuItem(row + menuItemsLevel2, 320 - xOffset,
                menuTopY + row * menuRowHeight, xOffset, menuItemBgBlue, menuText[0]);

        menuItem->unselectable = menuText[1] == 0;

        if (init & 1) {
            menuItem->x = 320;
            menuItem->state = menuItemStateSlideRightEdge;
            menuItem->targetPosition = 320 - xOffset;
        }

        menuItem->rowIcon = rowType >> 26;
        menuItem->material = ((rowType & 0xFFFF0000) >> 16) & 7;
    }
}

/**
 * Renders the shield and gems if any.
 */
static void setShieldRow(int row, vs_UiShield* shield, int init)
{
    char const* menuText[2];
    int rowType;
    int gemSlot = row - 1;

    if (gemSlot < shield->base.gemSlots) {

        menuText[1] = NULL;
        menuText[0] = (char*)(&vs_mainMenu_itemHelp[VS_ITEMHELP_BIN_OFFSET_none]);
        rowType = 0x58000000;

        if (shield->gems[gemSlot].id != 0) {
            vs_InventoryGem gem;
            vs_battle_copyUiGemStats(&gem, &shield->gems[gemSlot]);
            vs_mainMenu_setGemRow(&gem, menuText, &rowType, vs_battle_stringBuf);
        }

        gemSlot = 151;
    } else {
        gemSlot = 0;
    }

    vs_mainMenu_deactivateMenuItem(row + menuItemsLevel2);

    if (gemSlot != 0) {
        vs_MenuItem* meuItem = vs_battle_setMenuItem(row + menuItemsLevel2, 320 - gemSlot,
            menuTopY + row * menuRowHeight, gemSlot, menuItemBgBlue, menuText[0]);
        meuItem->unselectable = menuText[1] == 0;

        if (init & 1) {
            meuItem->x = 320;
            meuItem->state = menuItemStateSlideRightEdge;
            meuItem->targetPosition = 320 - gemSlot;
        }

        meuItem->rowIcon = 22;
    }
}

/**
 * Clears and restores UI when leaving the details screen.
 *
 * @param clearDpPp Always true in practice.
 */
static void exitEquipmentDetail(int clearDpPp)
{
    vs_battle_playMenuLeaveSfx();
    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
    vs_mainMenu_menuItemFlyoutLeft(0);
    vs_mainMenu_drawClassAffinityType(-1);
    vs_mainMenu_renderEquipStats(2);

    if (clearDpPp != 0) {
        vs_mainMenu_renderDpPpBars(4);
    }
}

/**
 * Manages the sub-display of the selected equipment item.
 *
 * @return -1 on menu quit, positive equipment row to return to
 * if user returns, 0 otherwise.
 */
static int equipmentDetailScreen(int row)
{
    enum state { init };

    static char cursorAnimState = 0;
    static char equipmentDetailState;
    static char selectedEquipmentRow;
    static char equipmentDetailRowToRender;
    static char equipmentDetailSelectedElement;

    char const* sp18[2];
    vs_InventoryArmor armor;
    u_int sp48;
    int limbs;
    int equipmentCount;
    int var_a0_5;
    int var_s0_2;
    int i;
    int var_s2;
    int newSelection;
    char const* var_s3;
    int previousSelection;
    vs_MenuItem* menuItem;
    unsigned char state;

    vs_ActorStats* stats = vs_battle_actors[selectedActor - 1]->stats;

    if (row != 0) {
        selectedEquipmentRow = row - 1;
        renderBasicStatsState = 0;

        func_800CB654(1);
        setActiveRow(selectedEquipmentRow);
        vs_mainMenu_setMenuCommand(menuActionNone);

        equipmentDetailSelectedElement = 9;
        equipmentDetailRowToRender = 0;
        equipmentDetailState = init;

        return 0;
    }

    limbs = getLimbCount(selectedActor - 1);

    state = equipmentDetailState;

    switch (state) {
    case init:
        if (basicStatsAnimState != 0) {
            --basicStatsAnimState;
        }

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        initUi(selectedEquipmentRow, 7);

        switch (selectedEquipmentRow) {
        case 0:
            vs_mainMenu_renderDpPpBars(3);
            drawWeaponInfo(&stats->weapon);
            break;

        case 1:
            vs_mainMenu_renderDpPpBars(3);
            drawShieldInfo(&stats->shield);
            break;

        default:
            if ((selectedEquipmentRow - 2) < limbs) {
                vs_mainMenu_renderDpPpBars(1);
                drawArmorInfo(&stats->limbs[selectedEquipmentRow - 2].armor);
            } else {
                vs_mainMenu_renderDpPpBars(0);
                drawAccessoryInfo(&stats->accessory);
            }
            break;
        }

        equipmentDetailState = 1;
        break;

    case 1:
        if (equipmentDetailRowToRender < 10) {

            ++equipmentDetailRowToRender;
            screenAnimationStep =
                128 - vs_battle_rowAnimationSteps[10 - equipmentDetailRowToRender];

            if (equipmentDetailRowToRender < 6) {
                if (basicStatsAnimState != 0) {
                    --basicStatsAnimState;
                }

                renderBasicStatsState = 0;

                func_800CB654(1);

                if (selectedEquipmentRow != 0 && selectedEquipmentRow != state) {
                    return 0;
                }

                if (selectedEquipmentRow == 0) {
                    setWeaponRow(equipmentDetailRowToRender, &stats->weapon, 1);
                } else if (selectedEquipmentRow == 1) {
                    setShieldRow(equipmentDetailRowToRender, &stats->shield, 1);
                }
            }
            break;
        }

        equipmentDetailState = 2;
        break;

    case 2:
        if ((vs_main_buttonsState & (PADL1 | PADR1)) != (PADL1 | PADR1)) {
            int a1;
            var_s0_2 = 0;
            equipmentCount = getEquipmentListRowCount();
            var_s2 = selectedEquipmentRow;

            if (vs_main_buttonRepeat & PADL1) {
                var_s0_2 = equipmentCount - 1;
            }

            if (vs_main_buttonRepeat & PADR1) {
                var_s0_2 = 1;
            }

            a1 = var_s2;

            while (1) {
                if ((var_s2 += var_s0_2) >= equipmentCount) {
                    var_s2 -= equipmentCount;
                }

                if (var_s2 == a1) {
                    goto here;
                }

                switch (var_s2) {
                case 0:
                    if (stats->weapon.blade.id != 0) {
                        equipmentCount = 0;
                    }
                    break;

                case 1:
                    if (stats->shield.base.id != 0) {
                        equipmentCount = 0;
                    }
                    break;

                default:
                    if ((var_s2 - 2) >= limbs
                        || (stats->limbs[var_s2 - 2].armor.armor.id != 0)) {
                        equipmentCount = 0;
                    }
                }

                if (equipmentCount == 0) {
                    break;
                }
            }

            if (var_s2 != selectedEquipmentRow) {

                vs_battle_playMenuChangeSfx();

                for (i = menuItemsLevel1; i < 26; ++i) {
                    vs_mainMenu_deactivateMenuItem(i);
                }

                selectedEquipmentRow = var_s2;

                switch (var_s2) {
                case 0:
                    vs_mainMenu_renderDpPpBars(11);
                    drawWeaponInfo(&stats->weapon);

                    for (i = 1; i < 6; ++i) {
                        setWeaponRow(i, &stats->weapon, 0);
                    }

                    vs_mainMenu_setWeaponRow(
                        &stats->weapon, sp18, &sp48, vs_battle_stringBuf);

                    sp18[0] = (char*)&stats->weapon;
                    break;

                case 1:
                    vs_mainMenu_renderDpPpBars(11);
                    drawShieldInfo(&stats->shield);

                    for (i = 1; i < 4; ++i) {
                        setShieldRow(i, &stats->shield, 0);
                    }

                    vs_mainMenu_setShieldRow(
                        &stats->shield, sp18, &sp48, vs_battle_stringBuf);

                    break;

                default:
                    if ((var_s2 - 2) < limbs) {
                        vs_mainMenu_renderDpPpBars(
                            renderDpPpBarsTargetDp | renderDpPpBarsStateStatic);
                        drawArmorInfo(&stats->limbs[var_s2 - 2].armor);
                        vs_mainMenu_setArmorRow(&stats->limbs[var_s2 - 2].armor, sp18,
                            &sp48, vs_battle_stringBuf);
                    } else {
                        vs_mainMenu_renderDpPpBars(
                            renderDpPpBarsTargetNone | renderDpPpBarsStateStatic);
                        drawAccessoryInfo((vs_UiAccessory*)&stats->accessory);
                        vs_battle_copyUiAccessoryStats(&armor, &stats->accessory);
                        vs_mainMenu_setArmorRowFromInventory(
                            &armor, sp18, &sp48, vs_battle_stringBuf);
                    }

                    break;
                }

                menuItem = vs_battle_setMenuItem(var_s2 + menuItemsLevel1, 155, menuTopY,
                    165, menuItemBgBlue, sp18[0]);
                menuItem->highlighted = 1;
                menuItem->rowIcon = (sp48 >> 0x1A);
                menuItem->material = ((sp48 & 0xFFFF0000) >> 16) & 7;

                vs_mainmenu_setInformationMessage(sp18[1]);

                menuItem = vs_battle_setMenuItem(menuItemsSecondary, 0x10, menuTopY, 0xA4,
                    menuItemBgTeal,
                    (char*)&statusStrings
                        [statusStrings[var_s2 < 2 ? (var_s2 + VS_status_INDEX_weapon)
                                                  : VS_status_INDEX_armor]]);
                menuItem->highlighted = 1;
                i = 0x1C;

                if (var_s2 == 0) {
                    i = 0x18;
                } else if (var_s2 == 1) {
                    i = 0x1B;
                }

                menuItem->rowIcon = i;
                equipmentDetailSelectedElement = 9;
                vs_mainMenu_cursorColor = 0;
                cursorAnimState = vs_mainMenu_renderCursor(
                    cursorAnimState, vs_mainMenu_statusViewCursorPositions[9]);
                vs_mainMenu_freezeTabArrows = 1;

                vs_mainMenu_renderTabNavigation(1);

                return 0;
            }
        }

    here:
        for (i = 21; i < 26; ++i) {
            vs_battle_getMenuItem(i)->highlighted = 0;
        }

        previousSelection = equipmentDetailSelectedElement;

        switch (selectedEquipmentRow) {
        case 0:
            vs_mainMenu_renderDpPpBars(11);
            drawWeaponInfo(&stats->weapon);

            newSelection = updateEquipmentDetailSelection(
                previousSelection, stats->weapon.grip.gemSlots + 114);

            break;

        case 1:
            vs_mainMenu_renderDpPpBars(11);
            drawShieldInfo(&stats->shield);

            newSelection = updateEquipmentDetailSelection(
                previousSelection, stats->shield.base.gemSlots + 96);

            break;

        default:
            var_a0_5 = 8;
            if ((selectedEquipmentRow - 2) < limbs) {
                var_a0_5 = 9;
            }

            vs_mainMenu_renderDpPpBars(var_a0_5);
            newSelection = updateEquipmentDetailSelection(
                previousSelection, ((selectedEquipmentRow - 2) < limbs) << 6);

            break;
        }

        if (newSelection != equipmentDetailSelectedElement) {
            vs_battle_playMenuChangeSfx();
            equipmentDetailSelectedElement = newSelection;
        }

        if (newSelection < 2) {
            var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [VS_ITEMHELP_BIN_INDEX_phantomPointsDesc - newSelection]];
        } else if (newSelection < 9) {
            switch (vs_mainMenu_itemStatPage) {
            case statPageClass:
                var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [newSelection + VS_ITEMHELP_BIN_INDEX_damagePointsDesc]];
                break;

            case statPageAffinity:
                var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [newSelection + VS_ITEMHELP_BIN_INDEX_evilClassDesc - 1]];
                break;

            case statPageType:
                var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                        [newSelection + VS_ITEMHELP_BIN_INDEX_darkAffinityDesc - 1]];
                break;
            }
        } else if (newSelection < 16) {
            switch (selectedEquipmentRow) {
            case 0:
                var_s3 = drawWeaponInfoRow(newSelection - 9, &stats->weapon);
                break;

            case 1:
                var_s3 = drawShieldInfoRow(newSelection - 9, &stats->shield);
                break;

            default:
                if ((selectedEquipmentRow - 2) < limbs) {
                    var_s3 =
                        drawArmorInfoRow(&stats->limbs[selectedEquipmentRow - 2].armor);
                } else {
                    var_s3 = drawAccessoryInfoRow(&stats->accessory);
                }
                break;
            }
        } else {

            var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                    [newSelection + VS_ITEMHELP_BIN_INDEX_humanClassDesc]];

            if (newSelection >= 18) {
                if (selectedEquipmentRow == 0) {
                    var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                            [newSelection + VS_ITEMHELP_BIN_INDEX_hiltGrip - 1]];
                } else if ((selectedEquipmentRow - 2) < limbs) {
                    var_s3 = (char*)&vs_mainMenu_itemHelp[vs_mainMenu_itemHelp
                            [newSelection + VS_ITEMHELP_BIN_INDEX_polearmGrip]];
                }
            }
        }

        vs_mainmenu_setInformationMessage(var_s3);

        i = vs_mainMenu_statusViewCursorPositions[newSelection];

        if ((selectedEquipmentRow == 1) && ((equipmentDetailSelectedElement - 10) < 2U)) {
            i += 7;
        }

        vs_mainMenu_cursorColor = equipmentDetailSelectedElement != 9;
        cursorAnimState = vs_mainMenu_renderCursor(cursorAnimState, i);

        if (vs_main_buttonsPressed.all & PADRup) {
            exitEquipmentDetail(1);
            return -1;
        }

        if (vs_main_buttonsPressed.all & PADRdown) {
            initEquipmentScreen(selectedActor - 1);
            exitEquipmentDetail(1);
            vs_mainMenu_setMenuCommand(menuActionMenu);
            return selectedEquipmentRow + 1;
        }

        vs_mainMenu_freezeTabArrows = 1;

        vs_mainMenu_renderTabNavigation(1);
        break;
    }

    return 0;
}

/**
 * Manages the equipment submenu.
 *
 * @return Negative on user exit, 0 otherwise.
 */
static int equipmentScreen(int element)
{
    enum state {
        init,
        animWait,
        handleInput,
        waitChangeActor,
        waitActorInit,
        equipDetailScreen
    };

    static char equipmentScreenState;
    static u_char timer;

    enum { ROWS = 9 };
    char const* rowStrings[ROWS * 2];
    int rowTypes[ROWS];
    char equipmentDescriptions[ROWS][96];
    vs_InventoryArmor sp3E0;
    int rowCount;
    int limbCount;
    int rowType;
    int temp_s5;
    int i;
    int temp_s1_2;
    vs_MenuItem* menuItem;
    int new_var;

    vs_ActorStats* stats = vs_battle_actors[selectedActor - 1]->stats;
    vs_UiEquipment_limb* limbs = stats->limbs;

    limbCount = getLimbCount(selectedActor - 1);
    rowCount = getEquipmentListRowCount();

    if (element != 0) {
        menuCursorRow(vsSubmenuStatusEquipment) = element + 1;
        equipmentScreenState = init;
        return 0;
    }

    switch (equipmentScreenState) {
    case init:
        for (i = 0; i < ROWS; ++i) {
            rowStrings[i * 2] = (char*)&statusStrings[VS_status_OFFSET_none];
            rowStrings[i * 2 + 1] =
                (char*)&statusStrings[VS_status_OFFSET_nothingEquipped];
            rowTypes[i] = rowTypeDisabled;
        }

        if (stats->weapon.blade.id != 0) {
            vs_mainMenu_setWeaponRow(
                &stats->weapon, rowStrings, rowTypes, equipmentDescriptions[0]);
            rowStrings[0] = stats->weapon.name;
        }

        if (stats->shield.base.id != 0) {
            vs_mainMenu_setShieldRow(
                &stats->shield, &rowStrings[2], rowTypes + 1, equipmentDescriptions[1]);
        }

        temp_s5 = (stats->isAnalyzed == 0) & (selectedActor != 1); // Disable row
        new_var = 0xF000;
        temp_s1_2 = 0xF200;
        rowTypes[0] |= temp_s5 | new_var;
        rowTypes[1] |= temp_s5 | temp_s1_2;

        for (i = 2; i < rowCount; ++i, ++limbs) {
            vs_InventoryArmor* p = &sp3E0;
            rowType = temp_s5 | 0xF400;

            if ((i - 2) < limbCount) {
                if (limbs->armor.armor.id != 0) {
                    vs_mainMenu_setArmorRow(&limbs->armor, &rowStrings[i * 2],
                        &rowTypes[i], equipmentDescriptions[i]);
                }

                rowTypes[i] |= ((limbs->nameIndex + 103) << 9) + temp_s5;

            } else {
                vs_battle_copyUiAccessoryStats(p, &stats->accessory);
                vs_mainMenu_setArmorRowFromInventory(
                    p, &rowStrings[i * 2], &rowTypes[i], equipmentDescriptions[i]);

                rowTypes[i] |= rowType;
            }
        }

        temp_s1_2 = vs_main_settings.cursorMemory;
        vs_main_settings.cursorMemory = 1;

        vs_mainmenu_setMenuRows(
            rowCount, menuRowInfo(vsSubmenuStatusEquipment, 1, 25), rowStrings, rowTypes);

        vs_main_settings.cursorMemory = temp_s1_2;

        if (screenAnimationStep != 0) {
            timer = 10;
        } else {
            timer = 0;
        }

        equipmentScreenState = animWait;
        break;

    case animWait:
        if (timer != 0) {
            --timer;
            screenAnimationStep = vs_battle_rowAnimationSteps[timer];
        } else {
            equipmentScreenState = handleInput;
        }
        break;

    case handleInput:
        i = vs_mainmenu_getSelectedRow() + 1;

        if (i != 0) {

            vs_mainMenu_populateBaseStats(selectedActor + 15);
            vs_mainMenu_clearMenuExcept(4);

            if (i < 0) {
                temp_s5 = menuCursorRow(vsSubmenuStatusEquipment) - 2;
                if (temp_s5 < 0) {
                    temp_s5 = 0;
                }
                if (temp_s5 >= limbCount) {
                    temp_s5 = limbCount - 1;
                }
                selectedElement = temp_s5;
                return i;
            }

            equipmentDetailScreen(i);

            equipmentScreenState = equipDetailScreen;
            break;
        }

        if ((vs_main_buttonsState & (PADL1 | PADR1)) != (PADL1 | PADR1)) {

            i = selectedActor - 1;

            if (vs_main_buttonsPressed.all & PADL1) {
                i = getNextValidActor(i, 14);
                temp_s5 = 1;
            }

            if (vs_main_buttonsPressed.all & PADR1) {
                i = getNextValidActor(i, 1);
                temp_s5 = 1 | (1 << 4);
            }

            if (i != (selectedActor - 1)) {

                previousActor = selectedActor;

                initEquipmentScreen(i);
                switchCurrentActor(i + temp_s5);
                vs_mainMenu_storeCursor();
                vs_mainMenu_clearMenuExcept(4);

                equipmentScreenState = waitChangeActor;
            }
        }
        break;

    case waitChangeActor:
        if (switchCurrentActor(0)) {
            equipmentScreenState = waitActorInit;
        }
        break;

    case waitActorInit:
        if (vs_mainmenu_ready() != 0) {

            menuItem = vs_battle_getMenuItem(4);

            if (menuItem->x >= 181) {
                menuItem->state = menuItemStateSlideRightEdge;
                menuItem->targetPosition = menuTitleX;
                menuItem->highlighted = 1;
            }

            equipmentScreenState = init;
        }
        break;

    case equipDetailScreen:
        i = equipmentDetailScreen(0);

        if (i != 0) {
            if (i < 0) {
                return menuSelectionQuit;
            }
            menuCursorRow(vsSubmenuStatusEquipment) = i - 1;
            equipmentScreenState = waitActorInit;
        }

        break;
    }
    return 0;
}

/**
 * Fade effect for the model when sliding in from the left.
 */
static void fadeScreenLeft(void)
{
    int uv1Tpage;
    u_long* prim = vs_scratch.nextPrim;
    u_long* temp_t1 = vs_scratch.depthOt;

    if (fadeScreen == 0) {
        return;
    }

    prim[0] = (temp_t1[-1] & 0xFFFFFF) | (13 << 24);
    prim[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);
    prim[2] = vs_getRGB0(primPolyGT4, 0, 0, 0);
    prim[3] = vs_getXY(0, 0);
    prim[4] = vs_getUV0Clut(0, 0, 0, 0);
    prim[5] = vs_getRGB888(128, 128, 128);
    prim[6] = vs_getXY(96, 0);

    uv1Tpage = vs_getUV1Tpage(96, 0, 0, 0, direct16Bit, semiTransparencyHalf);

    if (vs_main_frameBuf == 0) {
        uv1Tpage = vs_getUV1Tpage(96, 0, 320, 0, direct16Bit, semiTransparencyHalf);
    }

    prim[7] = uv1Tpage;
    prim[8] = vs_getRGB888(0, 0, 0);
    prim[9] = vs_getXY(0, 240);
    prim[10] = vs_getUV(0, 240);
    prim[11] = vs_getRGB888(128, 128, 128);
    prim[12] = vs_getXY(96, 240);
    prim[13] = vs_getUV(96, 240);

    temp_t1[-1] = vs_getTagAddr(prim);

    vs_scratch.nextPrim = prim + 14;
}

/**
 *  Re-renders background image each frame.
 */
static void drawMenuBackground(void)
{
    int uv1Tpage;

    u_long* prim = vs_scratch.nextPrim;
    void* temp_a0 = vs_scratch.depthOt;
    u_int* var_t9 = temp_a0 + 0x1FF4;

    if (drawBackgroundFirst != 0) {
        var_t9 = temp_a0 - 4;
    }

    prim[0] = (*var_t9 & 0xFFFFFF) | (13 << 24);
    prim[1] = vs_getRGB0(primPolyGT4SemiTrans, 16, 16, 16);
    prim[2] = vs_getXY(64, 0);
    prim[3] = vs_getUV0Clut(64, 0, 768, 227);
    prim[4] = vs_getRGB888(144, 144, 144);
    prim[5] = vs_getXY(160, 0);
    prim[6] = vs_getUV1Tpage(160, 0, 640, 256, clut8Bit, semiTransparencyFull);
    prim[7] = vs_getRGB888(16, 16, 16);
    prim[8] = vs_getXY(64, 240);
    prim[9] = vs_getUV(64, 240);
    prim[10] = vs_getRGB888(144, 144, 144);
    prim[11] = vs_getXY(160, 240);
    prim[12] = vs_getUV(160, 240);
    prim[13] = vs_getTpage(0, 0, 0, 0, ditheringOn);
    *var_t9 = vs_getTagAddr(prim);

    prim += 14;
    prim[0] = (int)((*var_t9 & 0xFFFFFF) | (8 << 24));
    prim[1] = vs_getTpage(704, 256, 1, 1, 0);
    prim[2] = vs_getRGB0(primSprt, 128, 128, 128);
    prim[3] = vs_getXY(160, 0);
    prim[4] = vs_getUV0Clut(32, 0, 768, 227);
    prim[5] = vs_getWH(96, 240);
    prim[6] = vs_getRGB0(primTile, 0, 0, 0);
    prim[7] = vs_getXY(256, 0);
    prim[8] = vs_getWH(64, 240);
    *var_t9 = vs_getTagAddr(prim);

    prim += 9;
    prim[0] = (int)((*var_t9 & 0xFFFFFF) | (13 << 24));
    prim[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);
    prim[2] = vs_getRGB0(primPolyGT4, 128, 128, 128);
    prim[3] = vs_getXY(64, 0);
    prim[4] = vs_getUV0Clut(64, 0, 0, 0);
    prim[5] = vs_getRGB888(0, 0, 0);
    prim[6] = vs_getXY(160, 0);
    uv1Tpage = vs_getUV1Tpage(160, 0, 0, 0, direct16Bit, semiTransparencyHalf);

    if (vs_main_frameBuf == 0) {
        uv1Tpage = vs_getUV1Tpage(160, 0, 320, 0, direct16Bit, semiTransparencyHalf);
    }

    prim[7] = uv1Tpage;
    prim[8] = vs_getRGB888(128, 128, 128);
    prim[9] = vs_getXY(64, 240);
    prim[10] = vs_getUV(64, 240);
    prim[11] = vs_getRGB888(0, 0, 0);
    prim[12] = vs_getXY(160, 240);
    prim[13] = vs_getUV(160, 240);
    *var_t9 = vs_getTagAddr(prim);

    vs_scratch.nextPrim = prim + 14;
}

/**
 * Updates screen.
 */
static void drawScreen(void)
{
    int temp_lo_5;
    int xOffset = (128 - screenAnimationStep);
    int z = vs_battle_shpModels[1]->menuCameraDistance;
    int x = vs_battle_shpModels[1]->menuCameraHeightOffset;
    vs_Camera* camera = &vs_scratch.camera;

    camera->lookAt.vx = ((-rsin(screenXPos) * xOffset) >> 8) * z;
    camera->lookAt.vy = -(x * ONE / 2);
    camera->lookAt.vz = ((rcos(screenXPos) * xOffset) >> 8) * z;
    camera->position.vx =
        camera->lookAt.vx + ((rcos(screenXPos) * rcos(screenYPos)) >> 0xA) * z;
    camera->position.vy = camera->lookAt.vy - rsin(screenYPos) * z * 4;

    temp_lo_5 = (rsin(screenXPos) * rcos(screenYPos) >> 0xA) * z;
    camera->angles.vx = 0;
    camera->angles.vy = 0;
    camera->angles.vz = 0;
    camera->farClip = ONE;
    camera->position.vz = camera->lookAt.vz + temp_lo_5;

    vs_battle_updateViewMatrix();

    if (delayScreenUpdate) {
        --delayScreenUpdate;
    } else {
        func_800F9EB8(&vs_scratch.viewMatrix);
    }

    drawMenuBackground();
    fadeScreenLeft();
    renderLimbUi(0);
    renderBasicStats();
}

/**
 * Retrieves limb condition text.
 */
static void renderSelectedLimbCondition(void)
{
    vs_UiEquipment_limb* limb =
        &vs_battle_actors[selectedActor - 1]->stats->limbs[selectedElement];
    vs_battle_printfArgs.strings[0] =
        (char*)&vs_battle_statusStrings[vs_battle_statusStrings[limb->nameIndex]];
    vs_battle_printfArgs.strings[1] =
        (char*)&statusStrings[statusStrings[vs_battle_getLimbStatus(limb)
                                            + VS_status_INDEX_critical]];
    vs_battle_printf(vs_battle_stringBuf, (char*)&statusStrings[VS_status_OFFSET_values]);
    vs_mainmenu_setInformationMessage(vs_battle_stringBuf);
    renderLimbUi(selectedElement + 1);
}

/**
 * Syncs the menu stats with the currently selected limb.
 */
static void renderSelectedLimbStats(void)
{
    int i;
    vs_UiEquipment_limb* limb =
        &vs_battle_actors[selectedActor - 1]->stats->limbs[selectedElement];

    for (i = 0; i < 16; ++i) {
        vs_mainMenu_equipmentStats[i + 16] = limb->affinities[i & 7];
    }
    for (i = 0; i < 4; ++i) {
        vs_mainMenu_equipmentStats[i + 32] = limb->types[i];
    }

    renderLimbUi(selectedElement + 0x81);
}

static char selectedStatRow;
static UNUSED char _[16];

/**
 * Module entrypoint.
 *
 * @return 1 if user exited, 0 otherwise.
 */
int vs_menu4_exec(u_char* state)
{
    enum state {
        none,
        init = 3,
        waitForMenu,
        viewEquipment = 7,
        waitQuitToMenu = 11,
        quitToMenu,
        waitQuitToBattle,
        quitToBattle
    };

    static int D_801080C8[] = { 0x001400A0, 0x002400A0, 0x003400A0, 0x004400A0,
        0x005400A0, 0x006400A0, 0x00920098, 0x009C0098, 0x00A60098, 0x0004FFFC,
        0x00040042, 0x000CFFFC, 0x000C0042 };

    static int D_801080FC[] = { 0x000A010A, 0x010A0200, 0x020A0301, 0x030A0402,
        0x040A0503, 0x050A0604, 0x060D0705, 0x070D0806, 0x080D0807, 0x0A090B09,
        0x0009000A, 0x000B0D09 };

    static int animWait = 0;
    static int screenEnabled = 0;
    static int D_80108134 = 0;
    static int D_80108188;
    static MATRIX D_80108198;
    static vs_Camera D_801081B8;
    static u_char animationIndex;

    int limbs;
    int var_s5;
    int var_s6;
    int userInput;

    var_s5 = 0;
    var_s6 = 0;

    switch (*state) {
    case init:
        screenEnabled = 0;
        animationIndex = 10;

        if (vs_mainMenu_itemNames == NULL) {
            vs_mainMenu_loadItemText(1);
        }

        if (vs_mainmenu_ready() == 0) {
            break;
        }

        D_800EB9AE = 1;

        func_8008A4DC(0);
        vs_mainMenu_setBackgroundRenderPriority(2046, 128);

        drawBackgroundFirst = 0;
        fadeScreen = 0;
        selectedActor = 0;
        previousActor = 0;
        renderBasicStatsState = 0;
        basicStatsAnimState = 0;
        initializedActor = 0;

        switchCurrentActor(1);

        screenEnabled = 1;
        animWait = 1;
        D_80108188 = vs_main_projectionDistance;

        vs_battle_setProjectionDistance(0x200);

        {

            D_80108198 = vs_scratch.viewMatrix;
            D_801081B8 = vs_scratch.camera;
            vs_scratch.camera.farClip = ONE;
            vs_scratch.camera.angles.vx = 0;
            vs_scratch.camera.angles.vy = 0;
            vs_scratch.camera.angles.vz = 0;
            screenXPos = ONE / 16 * 11;
            screenYPos = 0;

            vs_mainMenu_initInformationBox();

            selectedElement = 0;
            vs_mainMenu_enabledStatPages = 0;

            renderSelectedLimbCondition();

            *state = 5;
        }
        break;

    case waitForMenu:
        if (animWait != 0) {

            --animWait;

            renderLimbUi(-1);
            vs_mainMenu_renderEquipStats(1);

        } else {

            renderSelectedLimbCondition();

            *state = 5;
        }
        break;

    case 5:
        var_s5 = 0;

        if ((selectedActor == 1)
            || vs_battle_actors[selectedActor - 1]->stats->isAnalyzed) {
            var_s5 = 1;
        }

        if (animWait != 0) {
            if (switchCurrentActor(0)) {

                animWait = 0;

                renderLimbUi(-1);
                vs_mainMenu_renderEquipStats(1);

                userInput = selectedElement;

                if (userInput < VS_status_INDEX_statDesc) {
                    limbs = getLimbCount(selectedActor - 1) - 1;
                    if (limbs < userInput) {
                        selectedElement = limbs;
                    }

                    renderSelectedLimbCondition();
                } else {
                    vs_mainmenu_setInformationMessage(
                        (char*)&statusStrings[statusStrings[userInput
                                                            - VS_status_INDEX_statDesc]]);
                }
            }
        } else if (vs_mainMenu_loadItemText(0) != 0) {
            if (renderLimbUi(-3) == 2) {
                if (vs_main_buttonsPressed.all & PADRup) {

                    vs_battle_playMenuLeaveSfx();

                    *state = waitQuitToBattle;
                    break;

                } else if (vs_main_buttonsPressed.all & PADRdown) {

                    vs_battle_playMenuLeaveSfx();

                    *state = waitQuitToMenu;
                    break;

                } else if ((vs_main_buttonsPressed.all & PADRright)
                           && ((selectedElement < getLimbCount(selectedActor - 1))
                               != 0)) {

                    vs_battle_playMenuSelectSfx();
                    vs_mainMenu_renderEquipStats(2);
                    renderLimbUi(-2);

                    animWait = 8;
                    *state = viewEquipment;
                    break;
                }

                var_s6 = 0;

                if (var_s5 != 0) {
                    int temp_s0_2 = selectedElement;
                    var_s6 = temp_s0_2 < getLimbCount(selectedActor - 1);
                }

                if (vs_main_buttonsPressed.all & PADRleft) {
                    if (var_s6 != 0) {

                        vs_battle_playMenuSelectSfx();
                        renderSelectedLimbStats();
                        vs_mainMenu_drawClassAffinityType(6);

                        selectedStatRow = 0;
                        animWait = 10;
                        *state = 9;
                        break;
                    }
                    vs_battle_playInvalidSfx();
                }

                if (vs_main_buttonsState & PADL2) {

                    userInput = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickX);
                    limbs = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickY);

                    if (userInput == 0) {
                        if (limbs == 0) {
                            if (vs_main_buttonsState & PADLup) {
                                limbs = -64;
                            }
                            if (vs_main_buttonsState & PADLdown) {
                                limbs = 64;
                            }
                            if (vs_main_buttonsState & PADLleft) {
                                userInput = -64;
                            }
                            if (vs_main_buttonsState & PADLright) {
                                userInput = 64;
                            }
                        }
                    }

                    screenXPos += userInput;
                    screenYPos -= limbs;

                    if (screenYPos < 0) {
                        screenYPos = 0;
                    }
                    if (screenYPos > 896) {
                        screenYPos = 896;
                    }
                } else {

                    userInput = selectedElement;
                    limbs = D_801080FC[userInput];

                    if (vs_main_buttonRepeat & PADLup) {
                        userInput = limbs;
                    } else if (vs_main_buttonRepeat & PADLdown) {
                        userInput = limbs >> 8;
                    } else if (vs_main_buttonRepeat & PADLleft) {
                        userInput = limbs >> 16;
                    } else {
                        userInput = selectedElement;
                        if (vs_main_buttonRepeat & PADLright) {
                            userInput = limbs >> 24;
                        }
                    }

                    userInput &= 0xFF;

                    renderLimbUi(7);

                    if (userInput == 13) {
                        if (navigateStatusModifiers(
                                vs_battle_actors[selectedActor - 1]->stats, 1)
                            == 0) {
                            vs_battle_playMenuChangeSfx();
                            *state = 6;
                            break;
                        }
                        userInput = selectedElement;
                    }

                    if (userInput < 6) {

                        limbs = getLimbCount(selectedActor - 1);

                        if (userInput < limbs) {
                            renderLimbUi(userInput + 1);
                        } else {
                            userInput = 6;
                            if (!(vs_main_buttonRepeat & PADLdown)) {
                                userInput = limbs - 1;
                                if (!(vs_main_buttonRepeat & PADLup)) {
                                    selectedElement = userInput;
                                }
                            }
                        }
                    }

                    vs_mainMenu_cursorColor =
                        (userInput < getLimbCount(selectedActor - 1)) ^ 1;
                    D_80108134 =
                        vs_mainMenu_renderCursor(D_80108134, D_801080C8[userInput]);

                    if (userInput != selectedElement) {

                        vs_battle_playMenuChangeSfx();

                        if (userInput != 13) {
                            selectedElement = userInput;
                        }
                    }

                    if (userInput < 6) {
                        renderSelectedLimbCondition();
                    } else {
                        vs_mainmenu_setInformationMessage((char*)&statusStrings
                                [statusStrings[userInput - VS_status_INDEX_statDesc]]);
                    }
                }
            }
            userInput = selectedActor - 1;

            if (vs_main_buttonsPressed.all & PADR1) {
                userInput = getNextValidActor(userInput, 1);
                limbs = 17;
            }

            if (vs_main_buttonsPressed.all & PADL1) {
                userInput = getNextValidActor(userInput, 14);
                limbs = 1;
            }

            if (userInput != (selectedActor - 1)) {

                previousActor = selectedActor;

                renderLimbUi(-2);
                vs_mainMenu_renderEquipStats(2);
                initEquipmentScreen(userInput);
                switchCurrentActor(userInput + limbs);

                animWait = 1;
            }
        }

        vs_mainMenu_cursorColor = (selectedElement < getLimbCount(selectedActor - 1)) ^ 1;
        break;

    case 6:
        var_s5 = 0;

        if ((selectedActor == 1)
            || vs_battle_actors[selectedActor - 1]->stats->isAnalyzed) {
            var_s5 = 1;
        }

        if (animWait != 0) {
            if (switchCurrentActor(0)) {

                navigateStatusModifiers(vs_battle_actors[selectedActor - 1]->stats, 0);

                animWait = 0;

                renderLimbUi(-1);
                vs_mainMenu_renderEquipStats(1);
            }
        } else {
            if (renderLimbUi(-3) == 2) {

                userInput = navigateStatusModifiers(0, 1);

                if (userInput != 0) {
                    switch (userInput) {
                    case 1:
                        *state = 5;
                        break;
                    case 2:
                        vs_battle_playMenuLeaveSfx();
                        *state = 13;
                        break;
                    case 3:
                        vs_battle_playMenuLeaveSfx();
                        *state = 11;
                        break;
                    }
                }
            }

            userInput = selectedActor - 1;

            if (vs_main_buttonsPressed.all & PADR1) {
                userInput = getNextValidActor(userInput, 1);
                limbs = 17;
            }

            if (vs_main_buttonsPressed.all & PADL1) {
                userInput = getNextValidActor(userInput, 14);
                limbs = 1;
            }

            if (userInput != (selectedActor - 1)) {

                previousActor = selectedActor;

                renderLimbUi(-2);
                vs_mainMenu_renderEquipStats(2);
                initEquipmentScreen(userInput);
                switchCurrentActor(userInput + limbs);

                animWait = 1;

                if (vs_battle_getStatusFlags(vs_battle_actors[userInput]->stats) == 0) {
                    *state = 5;
                }
            }
        }
        break;

    case viewEquipment:
        if (animWait == 0) {
            equipmentScreen(selectedElement + 1);
            *state = 8;
        } else {
            --animWait;
        }
        break;

    case 8:
        userInput = equipmentScreen(0);

        if (userInput != 0) {
            if (userInput != menuSelectionQuit) {
                animWait = 8;
                *state = waitForMenu;
            } else {
                *state = 13;
            }
        }
        break;

    case 9:
        if (animWait != 0) {
            screenAnimationStep = 128 - vs_battle_rowAnimationSteps[--animWait];
        } else if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {

            vs_battle_playMenuLeaveSfx();
            vs_mainMenu_drawClassAffinityType(-1);

            if (vs_main_buttonsPressed.all & PADRup) {
                *state = waitQuitToBattle;
                break;
            }

            animWait = 10;
            *state = 10;
        } else {
            if ((vs_main_buttonsState & (PADL1 | PADR1)) != (PADL1 | PADR1)) {

                userInput = selectedElement;
                limbs = getLimbCount(selectedActor - 1);

                if (vs_main_buttonRepeat & PADL1) {
                    char new_var = 1;
                    userInput = (userInput - new_var) + limbs;
                }

                if (vs_main_buttonRepeat & PADR1) {
                    ++userInput;
                }

                if (userInput >= limbs) {
                    userInput -= limbs;
                }

                if (userInput != selectedElement) {

                    vs_battle_playMenuChangeSfx();

                    selectedElement = userInput;

                    renderSelectedLimbStats();
                }
            }

            userInput = selectedStatRow;
            limbs = 11 - vs_mainMenu_itemStatPage * 4;

            if (userInput >= limbs) {
                userInput = limbs - 1;
            }

            if (vs_main_buttonRepeat & PADLup) {
                char new_var = 1;
                userInput = (userInput - new_var) + limbs;
            }

            if (vs_main_buttonRepeat & PADLdown) {
                ++userInput;
            }

            if (userInput >= limbs) {
                userInput -= limbs;
            }

            if (userInput != selectedStatRow) {
                vs_battle_playMenuChangeSfx();
                selectedStatRow = userInput;
            }

            vs_mainmenu_setInformationMessage((char*)&statusStrings
                    [statusStrings[userInput
                                   + (limbs != 3 ? VS_status_INDEX_physicalDefense
                                                 : VS_status_INDEX_bluntDefense)]]);

            D_80108134 =
                vs_mainMenu_renderCursor(D_80108134, ((userInput * 16) + 50) << 16);
        }
        break;

    case 10:
        var_s5 = 1;

        if (animWait != 0) {
            screenAnimationStep = vs_battle_rowAnimationSteps[--animWait];
        } else {
            renderLimbUi(selectedElement + 1);
            *state = 5;
        }
        break;

    case waitQuitToMenu:
    case waitQuitToBattle:
        vs_mainMenu_renderEquipStats(2);
        renderLimbUi(-2);
        renderLimbUi(0);
        initEquipmentScreen(0);
        renderBasicStats();
        vs_battle_setProjectionDistance(D_80108188);

        vs_scratch.viewMatrix = D_80108198;
        vs_scratch.camera = D_801081B8;

        func_8008A4DC(1);
        vs_mainMenu_setMenuCommand(menuActionNone);
        vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
        func_800F9E0C();
        vs_mainMenu_setBackgroundRenderPriority(-2, 128);

        D_800EB9AE = 0;
        animWait = 8;
        screenEnabled = 0;
        ++*state;
        break;

    case quitToMenu:
        renderLimbUi(0);
        renderBasicStats();
        vs_mainMenu_toggleBackgroundFade(0);
        vs_mainMenu_dismissInformationBox();

        if (animWait <= 0) {
            if (vs_mainMenu_ensureItemTextUnloaded() != 0) {
                *state = none;
                return 1;
            }
        }

        --animWait;
        break;

    case quitToBattle:
        renderLimbUi(0);
        renderBasicStats();
        vs_mainMenu_toggleBackgroundFade(0);
        vs_mainMenu_dismissInformationBox();

        if (animWait <= 0) {
            if (vs_mainMenu_ensureItemTextUnloaded() != 0) {
                vs_battle_menuState.currentMenu = 5;
                *state = none;
                return 1;
            }
        }

        --animWait;
        break;
    }

    if (screenEnabled != 0) {
        drawScreen();
    }

    if (var_s5 != 0) {
        if (animationIndex != 0) {
            --animationIndex;
        }
    } else {
        animationIndex = vs_battle_animationIndices[animationIndex];
    }

    if (animationIndex < 10) {

        userInput = vs_battle_rowAnimationSteps[animationIndex];

        vs_mainmenu_renderButtonBackground(16 - userInput, 38, 88, 10);
        vs_mainmenu_renderButton(buttonIdSquare, 8 - userInput, 36, 0);
        vs_battle_renderTextRawColor(
            "STATUS", ((0x1C - userInput) & 0xFFFF) | 0x260000, 0x404040 << var_s6, 0);
    }

    return 0;
}

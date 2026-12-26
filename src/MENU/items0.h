#include "src/SLUS_010.40/pad.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "gpu.h"
#include "scratch.h"
#include "src/include/uiTexture.h"
#include <libetc.h>

/**
 * Process L1/R1 input.
 *
 * @return The new page to display.
 */
static int itemPaging(int items, int page)
{
    if ((vs_main_buttonsState & (PADL1 | PADR1)) != (PADL1 | PADR1)) {

        int previousPage = page;

        items = vs_mainMenu_getItemCount(items, NULL);

        if (vs_main_buttonRepeat & PADL1) {
            page += items - 1;
        }

        if (vs_main_buttonRepeat & PADR1) {
            ++page;
        }

        if (page >= items) {
            page -= items;
        }

        if ((vs_main_buttonsPressed.all & (PADL1 | PADR1)) && (page == previousPage)) {
            vs_battle_playInvalidSfx();
        }
    }

    return page;
}

/**
 * Draws the item categories, optionally highlighting the selection.
 */
static void renderItemCategory(int animationStep, int highlightSelected)
{
    int i;
    int selectedCategory = (menuCursorRow(vsSubmenuItemCategory) - 1) & 7;

    if (animationStep == 4) {
        vs_mainMenu_renderTabNavigation(0);
    }

    animationStep = (animationStep * 8) - 16;

    for (i = 0; i < 8; ++i) {
        u_long* texPage;
        int x = (((i + 1) & 7) * 16) + 32;

        if (i == selectedCategory && highlightSelected == 1) {

            vs_MenuItem* menuItem = vs_battle_getMenuItem(menuItemAux1);

            if (x >= (menuItem->x - 12)) {
                menuItem->rowIcon = i + 24;
                continue;
            }

            texPage = vs_battle_setSpriteDefault(vs_getWH(16, 16), x | (16 << 16));

        } else {
            texPage = vs_battle_setSpriteDefaultTexPage(
                128, x | (animationStep << 0x10), vs_getWH(16, 16), vs_scratch.depthOt);
        }

        texPage[4] =
            (vs_uiU(iconCategoryWeapons) + i * 16) | (vs_uiV(iconCategoryWeapons) << 8)
            | (i == selectedCategory ? vs_uiGetUV0Clut(0, 0, iconCategoryWeaponsSelected)
                                     : vs_uiGetUV0Clut(0, 0, iconCategoryWeapons));
    }
}

/**
 * Hoists the item category and selected item to the top of the menu
 * during the start of the menu transition animation.
 */
static void startMenuTransition(int id)
{
    vs_MenuItem* menuItem;

    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

    menuItem = vs_battle_getMenuItem(menuItemAux1);
    menuItem->state = menuItemStateSlideY;
    menuItem->targetPosition = menuTopY;

    menuItem = vs_battle_getMenuItem(id);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 155;
    menuItem->highlighted = 1;
    menuItem->subText = NULL;
}

/**
 * Outdents the category and hoists the selected row to the top.
 */
static void continueMenuTransition(int id)
{
    vs_MenuItem* menuItem = vs_battle_getMenuItem(menuItemAux1);
    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = 16;
    menuItem->w = 164;

    menuItem = vs_battle_getMenuItem(id);
    menuItem->state = menuItemStateSlideY;
    menuItem->targetPosition = menuTopY;
}

#ifdef ITEMMENU
static u_short menuTextTable[] = {
#include "build/assets/MENU/MENU3.PRG/menuText.vsString"
};
#else
static u_short menuTextTable[] = {
#include "build/assets/MENU/MENUB.PRG/menuText.vsString"
};
#endif

#pragma once
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"

/**
 * Clears the menu, hides the information box and resets the menu command.
 */
static inline void vs_mainMenu_dismissMenu(void)
{
    vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);
    vs_mainMenu_dismissInformationBox();
    vs_mainMenu_setMenuCommand(menuActionNone);
}

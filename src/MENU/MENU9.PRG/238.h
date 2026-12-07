#pragma once

#include "src/BATTLE/BATTLE.PRG/battleUi.h"

/**
 * Module entrypoint.
 *
 * @return Returns 1 if menu is exiting for any reason, 0 otherwise
 */
int vs_menu9_exec(u_char* state);

void toggleMenuAction(int enable);
void renderScrollableMenuItem(vs_MenuItem* menuItem);
void setRows(int rowCount, int absoluteRow, char* text[]);
int getSelectedRow(void);

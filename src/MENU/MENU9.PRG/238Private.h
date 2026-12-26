#pragma once

#include "238.h"
#include "src/BATTLE/BATTLE.PRG/battleUi.h"

void toggleMenuAction(int enable);
void renderScrollableMenuItem(vs_MenuItem* menuItem);
void setRows(int rowCount, int absoluteRow, char const* text[]);
int getSelectedRow(void);

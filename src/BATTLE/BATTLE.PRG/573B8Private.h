#pragma once
#include "common.h"

short runScript(u_char** next, short slot);
void releaseScriptControl(void);
int resolveActorSlot(u_short);
int evaluateEasing(short mode, short frame, short duration);
void loadEvt(int file, void* buffer);
short getShort(u_char* arg0);

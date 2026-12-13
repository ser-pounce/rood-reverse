#pragma once
#include "entity.h"
#include <sys/types.h>
#include <libgte.h>

void vs_battle_saveEnemyState(int, int);
void func_8008B430(CVECTOR*, int);
int* func_8008EB24(void);
void func_8008EB30(int*);
void vs_battle_exec(void);

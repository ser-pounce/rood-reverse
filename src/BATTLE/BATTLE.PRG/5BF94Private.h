#pragma once
#include "common.h"
#include "5BF94.h"
#include "gim.h"

int func_800C4794(SVECTOR*);
int func_800C58F8(u_char*);
int selectTextBox(u_char);
void loadGim(int, int);
void func_800C64D0(u_long* arg0, int* arg1);
void activateGimImage(u_int, void*, u_char*);
void unloadGim(void);
void updateMenu(void);
void func_800CAB40(void);
void func_800CB23C(void);
D_800F18EC_t* func_800CB66C(void);
void freeMenuItems(void);
void func_800CB158(vs_LootListNode*);
void func_800CB18C(vs_Loot*);
void func_800CB1C0(int);
void setArtAndAbilityToUnlock(int art, int battleAbility);
void displaySceneMessage(int, int, int);
int func_800CB45C(void);
void func_800CB50C(void);
void func_800CB550(void);
void func_800CB560(void);
void loadScreenEffects(void);
void unloadScreenEffects(void);
TextOffset func_800CCE10(int arg0, int arg1, int arg2, int arg3);
int removeMiscItem(int);
int func_800CEEBC(void);
void rearmEffectStage(int arg0);
int func_800CEF74(int);
int func_800CF0E8(ActionEffectRequest*, int, int);
void cancelEffects(void);
int func_800CF3F8(ActionEffectRequest*, int);
int func_800CF48C(void);
void startTrailEffect(int, int, int, int);
void fadeOutTrails(int, int);
void func_800CF8BC(void);
void func_800CF920(void);
int validateShortcutSelection(int shortcut);
void func_800C8778(void);
void func_800C9F88(void);
void func_800CA2DC(void);
int openMenu(int menuId, int mode);
void func_800CB83C(void);
int func_800CF060(void);
void func_800D5260(VECTOR* arg0);
void func_800D5294(int* arg0);
extern u_char D_800EB708[];
extern u_char D_800EB7B4[];
extern u_char D_800EB7D4[];
extern u_short D_800EB98C[];
extern u_char D_800EB9AC;
extern signed char loadedSubMenu;
extern Gim* gims;
extern char D_800EB9CC;
extern char D_800EB9CD;
extern char D_800EB9CE;
extern u_char D_800EB9D0[];
extern u_int* menuBgUnpackedBuf;
extern int* D_800EB9D8;
extern u_int D_800EBBB8[];
extern u_int D_800EBBC0[];
extern int D_800EBBDC[];
extern int D_800EBC04[];
extern u_short D_800EBC68[];
extern char D_800EBC78;
extern int D_800EBC88[];
extern u_char D_800EBC98[];
extern u_char D_800EBCA0[];
extern int D_800EBCA8[];
extern u_short D_800EBCB8[];
extern u_char D_800EBCC0[];
extern u_char D_800EBCC8[];
extern int D_800EBCD0[];
extern u_short D_800EBCE0[];
extern u_char D_800EBCE8;
extern int D_800EBCEC[];
extern int D_800EBD14[];
extern int D_800EBD3C[];
extern u_short D_800EBD64;
extern u_char D_800EBD68[];
extern u_char spellClassCounts[];
extern u_char* spellIds[];

// Avoids breaking .bss order
#ifndef VS_5BF94_INCLUDE
extern int D_800F5330[33];
extern u_char D_800F4CB4;
extern ActionEffectRequest D_800F53C0;
extern short D_800F5160;
#endif

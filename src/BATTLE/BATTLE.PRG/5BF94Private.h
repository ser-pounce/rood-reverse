#pragma once
#include "common.h"
#include "5BF94.h"
#include "gim.h"

int func_800C4794(SVECTOR*);
VS_HIDDEN(func_800C4794);

int func_800C58F8(u_char*);
VS_HIDDEN(func_800C58F8);

int selectTextBox(u_char);
VS_HIDDEN(selectTextBox);

void loadGim(int, int);
VS_HIDDEN(loadGim);

void func_800C64D0(u_long* arg0, int* arg1);
VS_HIDDEN(func_800C64D0);

void activateGimImage(u_int, void*, u_char*);
VS_HIDDEN(activateGimImage);

void unloadGim(void);
VS_HIDDEN(unloadGim);

void updateMenu(void);
VS_HIDDEN(updateMenu);

void func_800CAB40(void);
VS_HIDDEN(func_800CAB40);

void func_800CB23C(void);
VS_HIDDEN(func_800CB23C);

D_800F18EC_t* func_800CB66C(void);
VS_HIDDEN(func_800CB66C);

void freeMenuItems(void);
VS_HIDDEN(freeMenuItems);

void func_800CB158(vs_LootListNode*);
VS_HIDDEN(func_800CB158);

void func_800CB18C(vs_Loot*);
VS_HIDDEN(func_800CB18C);

void func_800CB1C0(int);
VS_HIDDEN(func_800CB1C0);

void setArtAndAbilityToUnlock(int art, int battleAbility);
VS_HIDDEN(setArtAndAbilityToUnlock);

void displaySceneMessage(int, int, int);
VS_HIDDEN(displaySceneMessage);

int func_800CB45C(void);
VS_HIDDEN(func_800CB45C);

void func_800CB50C(void);
VS_HIDDEN(func_800CB50C);

void func_800CB550(void);
VS_HIDDEN(func_800CB550);

void func_800CB560(void);
VS_HIDDEN(func_800CB560);

void loadScreenEffects(void);
VS_HIDDEN(loadScreenEffects);

void unloadScreenEffects(void);
VS_HIDDEN(unloadScreenEffects);

TextOffset func_800CCE10(int arg0, int arg1, int arg2, int arg3);
VS_HIDDEN(func_800CCE10);

int removeMiscItem(int);
VS_HIDDEN(removeMiscItem);

int func_800CEEBC(void);
VS_HIDDEN(func_800CEEBC);

void rearmEffectStage(int arg0);
VS_HIDDEN(rearmEffectStage);

int func_800CEF74(int);
VS_HIDDEN(func_800CEF74);

int func_800CF0E8(ActionEffectRequest*, int, int);
VS_HIDDEN(func_800CF0E8);

void cancelEffects(void);
VS_HIDDEN(cancelEffects);

int func_800CF3F8(ActionEffectRequest*, int);
VS_HIDDEN(func_800CF3F8);

int func_800CF48C(void);
VS_HIDDEN(func_800CF48C);

void startTrailEffect(int, int, int, int);
VS_HIDDEN(startTrailEffect);

void fadeOutTrails(int, int);
VS_HIDDEN(fadeOutTrails);

void func_800CF8BC(void);
VS_HIDDEN(func_800CF8BC);

void func_800CF920(void);
VS_HIDDEN(func_800CF920);

int validateShortcutSelection(int shortcut);
VS_HIDDEN(validateShortcutSelection);

void func_800C8778(void);
VS_HIDDEN(func_800C8778);

void func_800C9F88(void);
VS_HIDDEN(func_800C9F88);

void func_800CA2DC(void);
VS_HIDDEN(func_800CA2DC);

int openMenu(int menuId, int mode);
VS_HIDDEN(openMenu);

void func_800CB83C(void);
VS_HIDDEN(func_800CB83C);

int func_800CF060(void);
VS_HIDDEN(func_800CF060);

void func_800D5260(VECTOR* arg0);
VS_HIDDEN(func_800D5260);

void func_800D5294(int* arg0);
VS_HIDDEN(func_800D5294);

extern u_char D_800EB708[];
VS_HIDDEN(D_800EB708);

extern u_char D_800EB7B4[];
VS_HIDDEN(D_800EB7B4);

extern u_char D_800EB7D4[];
VS_HIDDEN(D_800EB7D4);

extern u_short D_800EB98C[];
VS_HIDDEN(D_800EB98C);

extern u_char D_800EB9AC;
VS_HIDDEN(D_800EB9AC);

extern signed char loadedSubMenu;
VS_HIDDEN(loadedSubMenu);

extern Gim* gims;
VS_HIDDEN(gims);

extern char D_800EB9CC;
VS_HIDDEN(D_800EB9CC);

extern char D_800EB9CD;
VS_HIDDEN(D_800EB9CD);

extern char D_800EB9CE;
VS_HIDDEN(D_800EB9CE);

extern u_char D_800EB9D0[];
VS_HIDDEN(D_800EB9D0);

extern u_int* menuBgUnpackedBuf;
VS_HIDDEN(menuBgUnpackedBuf);

extern int* D_800EB9D8;
VS_HIDDEN(D_800EB9D8);

extern u_int D_800EBBB8[];
VS_HIDDEN(D_800EBBB8);

extern u_int D_800EBBC0[];
VS_HIDDEN(D_800EBBC0);

extern int D_800EBBDC[];
VS_HIDDEN(D_800EBBDC);

extern int D_800EBC04[];
VS_HIDDEN(D_800EBC04);

extern u_short D_800EBC68[];
VS_HIDDEN(D_800EBC68);

extern char D_800EBC78;
VS_HIDDEN(D_800EBC78);

extern int D_800EBC88[];
VS_HIDDEN(D_800EBC88);

extern u_char D_800EBC98[];
VS_HIDDEN(D_800EBC98);

extern u_char D_800EBCA0[];
VS_HIDDEN(D_800EBCA0);

extern int D_800EBCA8[];
VS_HIDDEN(D_800EBCA8);

extern u_short D_800EBCB8[];
VS_HIDDEN(D_800EBCB8);

extern u_char D_800EBCC0[];
VS_HIDDEN(D_800EBCC0);

extern u_char D_800EBCC8[];
VS_HIDDEN(D_800EBCC8);

extern int D_800EBCD0[];
VS_HIDDEN(D_800EBCD0);

extern u_short D_800EBCE0[];
VS_HIDDEN(D_800EBCE0);

extern u_char D_800EBCE8;
VS_HIDDEN(D_800EBCE8);

extern int D_800EBCEC[];
VS_HIDDEN(D_800EBCEC);

extern int D_800EBD14[];
VS_HIDDEN(D_800EBD14);

extern int D_800EBD3C[];
VS_HIDDEN(D_800EBD3C);

extern u_short D_800EBD64;
VS_HIDDEN(D_800EBD64);

extern u_char D_800EBD68[];
VS_HIDDEN(D_800EBD68);

extern u_char spellClassCounts[];
VS_HIDDEN(spellClassCounts);

extern u_char* spellIds[];
VS_HIDDEN(spellIds);

// Avoids breaking .bss order
#ifndef VS_5BF94_INCLUDE
extern int D_800F5330[33];
extern u_char D_800F4CB4;
extern ActionEffectRequest D_800F53C0;
extern short D_800F5160;
#endif
VS_HIDDEN(D_800F5330);
VS_HIDDEN(D_800F4CB4);
VS_HIDDEN(D_800F53C0);
VS_HIDDEN(D_800F5160);

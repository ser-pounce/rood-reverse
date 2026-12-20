#include "common.h"
#include "58578Private.h"
#include "5BF94Private.h"
#include "battleUiPrivate.h"
#include "src/GIM/SCREFF2.PRG/0.h"
#include "src/SLUS_010.40/actions.h"
#include "gpu.h"
#include "src/include/uiTexture.h"

u_char D_800EB708[] = { 0x10, 0x11, 0x90, 0x55, 0xD5, 0x69, 0x12, 0x15, 0x41, 0x59, 0x51,
    0x55, 0x55, 0x55, 0x15, 0x90, 0x15, 0x50, 0x45, 0x64, 0x55, 0x41, 0x59, 0x55, 0x55,
    0x59, 0x51, 0x15, 0x90, 0x55, 0x51, 0x40, 0x64, 0x56, 0xD5, 0x5D, 0x55, 0x55, 0x55,
    0x65, 0x55, 0xD5, 0x59, 0x95, 0x55, 0x55, 0x55, 0x41, 0x9D, 0x55, 0x55, 0x59, 0x55,
    0x55, 0x94, 0x55, 0x95, 0x95, 0x09, 0x00, 0x40, 0x48, 0x00, 0x00, 0x04, 0x60, 0x15,
    0x84, 0x14, 0x01, 0x40, 0x50, 0x55, 0x55, 0x9D, 0x55, 0x9D, 0x6A, 0x55, 0x55, 0xD4,
    0x59, 0x55, 0x95, 0x05, 0x11, 0x41, 0x59, 0x01, 0x04, 0x04, 0x11, 0x00, 0x84, 0x04,
    0x40, 0x94, 0x65, 0x55, 0xC5, 0x5D, 0x55, 0x55, 0x59, 0x01, 0x00, 0x80, 0x04, 0x40,
    0x54, 0x01, 0x15, 0x01, 0x58, 0x11, 0x54, 0x55, 0x65, 0x66, 0xD5, 0x5A, 0xA5, 0x95,
    0x75, 0xA6, 0xC6, 0x99, 0x55, 0x55, 0x55, 0x56, 0x55, 0xD4, 0x55, 0x55, 0x55, 0x25,
    0x51, 0x81, 0x58, 0x11, 0x05, 0x04, 0x66, 0x55, 0xE8, 0x6A, 0x55, 0x95, 0x55, 0x16,
    0x41, 0x5D, 0x55, 0x55, 0x45, 0x12, 0x15, 0x88, 0x14, 0x11, 0x40, 0x60, 0x55, 0x45,
    0xAD, 0x55, 0x55, 0x55 };

u_char D_800EB7B4[] = { 0x41, 0x05, 0xA0, 0x00, 0x55, 0x88, 0x74, 0x64, 0x99, 0x99, 0x99,
    0x99, 0x99, 0x04, 0x88, 0x88, 0x90, 0x88, 0x89, 0x98, 0x48, 0x87, 0xB9, 0x99, 0x99,
    0x98, 0x99, 0xD9, 0x89, 0x09 };

u_char D_800EB7D4[] = { 0x20, 0x24, 0xC4, 0x00, 0x00, 0xAA, 0x00, 0x00, 0xD2, 0xD8, 0xE8,
    0xA2, 0xF7, 0x9A, 0xF3, 0x30, 0x36, 0x40, 0x4A, 0x54, 0x5E, 0x68, 0x72, 0x7C, 0x86,
    0x90, 0xE0, 0x00, 0xB4, 0xCA, 0xBC, 0x28, 0x00, 0x01, 0x0B, 0x13, 0x1B, 0x25, 0x2D,
    0x35, 0x3F, 0x47, 0x4B, 0x53, 0x5B, 0x65, 0x71, 0x7B, 0x85, 0x8F, 0x99, 0xA1, 0xAB,
    0xB5, 0xBF, 0xC9, 0xD7, 0xE1, 0xE9, 0x00 };

char vs_battle_characterWidths[] = { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 12, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 12, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 8, 5, 7, 8, 7, 7, 7, 6, 6, 6, 7, 7, 7, 9, 7, 7, 7, 7, 6, 7, 7, 6, 8, 7, 8,
    8, 9, 8, 8, 4, 7, 5, 7, 7, 6, 8, 7, 7, 7, 6, 8, 6, 8, 8, 7, 6, 7, 6, 8, 8, 7, 7, 8, 7,
    5, 6, 7, 6, 7, 7, 7, 8, 12, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 12, 7, 7, 7, 7, 7, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 6, 12, 12, 12, 12, 12, 12, 8, 12, 6, 5, 4, 12, 12, 12, 12, 4, 6, 6,
    12, 12, 6, 6, 3, 3, 3, 4, 6, 12, 6, 6, 6, 12, 5, 6, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12 };

u_short glyphPalette[] = { vs_getRGB5551(0, 0, 0, 0), vs_getRGB5551(5, 5, 5, 0),
    vs_getRGB5551(6, 6, 6, 0), vs_getRGB5551(7, 7, 7, 0), vs_getRGB5551(8, 8, 8, 0),
    vs_getRGB5551(9, 9, 9, 0), vs_getRGB5551(9, 9, 9, 0), vs_getRGB5551(10, 10, 10, 0),
    vs_getRGB5551(11, 11, 11, 0), vs_getRGB5551(12, 12, 12, 0),
    vs_getRGB5551(13, 13, 13, 0), vs_getRGB5551(15, 15, 15, 0),
    vs_getRGB5551(16, 16, 16, 0), vs_getRGB5551(18, 18, 18, 0),
    vs_getRGB5551(20, 20, 20, 0), vs_getRGB5551(21, 21, 21, 0) };

u_char D_800EB9AC = 0;
signed char loadedSubMenu = 0;
char D_800EB9AE = 0;
char D_800EB9AF = 0;
int D_800EB9B0 = 0;
ScreenEffects* screenEffects = NULL;
D_800EB9B8_t* D_800EB9B8 = NULL;
Gim* gims = NULL;
vs_MenuItem* vs_battle_menuItems = NULL;
vs_LootListNode* D_800EB9C4 = NULL;
vs_Loot* D_800EB9C8 = NULL;
char D_800EB9CC = 0;
char D_800EB9CD = 0;
char D_800EB9CE = 0;
u_char D_800EB9D0[] = { 0xFF, 0xFF, 0xFF, 0 };
u_int* menuBgUnpackedBuf = NULL;
int* D_800EB9D8 = NULL;

u_short vs_battle_menuStrings[] = {
#include "build/assets/BATTLE/BATTLE.PRG/menuStrings.vsString"
};

u_int D_800EBBB8[] = { vs_getRGB888(64, 48, 102), vs_getRGB888(64, 56, 32) };

u_int D_800EBBC0[] = { vs_getRGB888(8, 8, 32), vs_getRGB888(16, 16, 8) };

u_char vs_battle_rowAnimationSteps[] = { 0, 1, 2, 4, 8, 16, 32, 56, 80, 104, 128, 152,
    176, 200, 224, 248, 0xFF, 0xFF, 0xFF, 0xFF };

int D_800EBBDC[] = { vs_getXY(10, 18), vs_getXY(80, 18), vs_getXY(10, 22),
    vs_getXY(80, 22) };

int D_800EBBEC[] = { vs_getXY(10, 10), vs_getXY(80, 10), vs_getXY(10, 26),
    vs_getXY(80, 26) };

char D_800EBBFC[] = { vs_uiW(VS_UI_labelHP), vs_uiW(VS_UI_labelMP),
    vs_uiW(VS_UI_labelRisk), vs_uiW(VS_UI_labelWT) };

u_char D_800EBC00[] = { vs_uiU(VS_UI_labelHP), vs_uiU(VS_UI_labelMP),
    vs_uiU(VS_UI_labelRisk), vs_uiU(VS_UI_labelWT) };

int D_800EBC04[] = { vs_getRGB888(45, 224, 207), vs_getRGB888(220, 120, 159),
    vs_getRGB888(66, 207, 52), vs_getRGB888(166, 122, 179) };

u_short vs_battle_statusIconTexOffsets[] = { vs_uiUV(VS_UI_statusStrDown),
    vs_uiUV(VS_UI_statusStrUp), vs_uiUV(VS_UI_statusIntDown), vs_uiUV(VS_UI_statusIntUp),
    vs_uiUV(VS_UI_statusAglDown), vs_uiUV(VS_UI_statusAglUp),
    vs_uiUV(VS_UI_statusQuicken), vs_uiUV(VS_UI_statusSilent),
    vs_uiUV(VS_UI_statusParalysis), vs_uiUV(VS_UI_statusPoison),
    vs_uiUV(VS_UI_statusNumbness), vs_uiUV(VS_UI_statusCurse),
    vs_uiUV(VS_UI_statusRegenerate), vs_uiUV(VS_UI_statusMagicWard),
    vs_uiUV(VS_UI_statusEquipDown), vs_uiUV(VS_UI_statusEquipUp),
    vs_uiUV(VS_UI_elementAtkUp), vs_uiUV(VS_UI_elementAtkUp), vs_uiUV(VS_UI_elementAtkUp),
    vs_uiUV(VS_UI_elementAtkUp), vs_uiUV(VS_UI_elementAtkDown),
    vs_uiUV(VS_UI_elementAtkDown), vs_uiUV(VS_UI_elementAtkDown),
    vs_uiUV(VS_UI_elementAtkDown), vs_uiUV(VS_UI_elementDefUp),
    vs_uiUV(VS_UI_elementDefUp), vs_uiUV(VS_UI_elementDefUp), vs_uiUV(VS_UI_elementDefUp),
    vs_uiUV(VS_UI_elementDefDown), vs_uiUV(VS_UI_elementDefDown),
    vs_uiUV(VS_UI_elementDefDown), vs_uiUV(VS_UI_elementDefDown) };

u_int D_800EBC54[] = { vs_getRGB888(88, 0, 24), vs_getRGB888(112, 64, 0),
    vs_getRGB888(120, 112, 8), vs_getRGB888(32, 104, 24), vs_getRGB888(24, 112, 104) };

u_short D_800EBC68[] = { 0x0041, 0x0082, 0x0014, 0x0028, 0x4100, 0x8200, 0x1400, 0x2800 };

char D_800EBC78 = 0;

char vs_battle_animationIndices[] = { 6, 6, 6, 6, 6, 6, 8, 8, 10, 10, 10 };

int D_800EBC88[] = { vs_getXY(65, 100), vs_getXY(56, 109), vs_getXY(74, 109),
    vs_getXY(65, 118) };

u_char D_800EBC98[] = { 89, 70, 98, 80, 101, 115, 113, 127 };

u_char D_800EBCA0[] = { 94, 27, 103, 16, 99, 112, 111, 124 };

int D_800EBCA8[] = { vs_uiWH(VS_UI_battleMenuItems), vs_uiWH(VS_UI_battleMenuDefense),
    vs_uiWH(VS_UI_battleMenuChain), vs_uiWH(VS_UI_battleMenuBreakArts) };

u_short D_800EBCB8[] = { vs_uiUV(VS_UI_battleMenuItems), vs_uiUV(VS_UI_battleMenuDefense),
    vs_uiUV(VS_UI_battleMenuChain), vs_uiUV(VS_UI_battleMenuBreakArts) };

u_char D_800EBCC0[] = { 77, 53, 87, 63, 101, 115, 113, 127 };

u_char D_800EBCC8[] = { 84, 0, 94, 9, 99, 113, 111, 125 };

int D_800EBCD0[] = { vs_uiWH(VS_UI_battleMenuShaman), vs_uiWH(VS_UI_battleMenuSorcerer),
    vs_uiWH(VS_UI_battleMenuWarlock), vs_uiWH(VS_UI_battleMenuEnchanter) };

u_short D_800EBCE0[] = { vs_uiUV(VS_UI_battleMenuShaman),
    vs_uiUV(VS_UI_battleMenuSorcerer), vs_uiUV(VS_UI_battleMenuWarlock),
    vs_uiUV(VS_UI_battleMenuEnchanter) };

u_char D_800EBCE8 = 10;

int D_800EBCEC[] = { vs_getXY(8, 8), vs_getXY(24, 8), vs_getXY(16, 0), vs_getXY(16, 8),
    vs_getXY(8, 16), vs_getXY(0, 8), vs_getXY(24, 8), vs_getXY(16, 0), vs_getXY(16, 8),
    vs_getXY(8, 16) };

int D_800EBD14[] = { vs_uiWH(VS_UI_limbRightArmNormalMode),
    vs_uiWH(VS_UI_limbLeftArmNormalMode), vs_uiWH(VS_UI_limbHead),
    vs_uiWH(VS_UI_limbBody), vs_uiWH(VS_UI_limbLegs),
    vs_uiWH(VS_UI_limbRightArmBattleMode), vs_uiWH(VS_UI_limbLeftArmBattleMode),
    vs_uiWH(VS_UI_limbHead), vs_uiWH(VS_UI_limbBody), vs_uiWH(VS_UI_limbLegs) };

int D_800EBD3C[] = { vs_uiUV0Clut(VS_UI_limbRightArmNormalMode, 832, 223),
    vs_uiUV0Clut(VS_UI_limbLeftArmNormalMode, 832, 223),
    vs_uiUV0Clut(VS_UI_limbHead, 832, 223), vs_uiUV0Clut(VS_UI_limbBody, 832, 223),
    vs_uiUV0Clut(VS_UI_limbLegs, 832, 223),
    vs_uiUV0Clut(VS_UI_limbRightArmBattleMode, 832, 223),
    vs_uiUV0Clut(VS_UI_limbLeftArmBattleMode, 832, 223),
    vs_uiUV0Clut(VS_UI_limbHead, 832, 223), vs_uiUV0Clut(VS_UI_limbBody, 832, 223),
    vs_uiUV0Clut(VS_UI_limbLegs, 832, 223) };

u_short D_800EBD64 = 0;

u_char D_800EBD68[] = { 0x36, 0x86, actions_daggerArt1, 0xE0, 0x16, 0x36 };

u_char vs_battle_warlockSpellIds[] = { spell_solidShock, spell_lightningBolt,
    spell_fireball, spell_vulcanLance, spell_aquaBlast, spell_spiritSurge,
    spell_darkChant, spell_exorcism, spell_banish, spell_explosion, spell_thunderburst,
    spell_flameSphere, spell_gaeaStrike, spell_avalanche, spell_radialSurge, spell_meteor,
    spell_drainHeart, spell_drainMind };

u_char vs_battle_shamanSpellIds[] = { 0x60, 0x57, 0x58, 0x5A, 0x5B, 0x4D };

u_char vs_battle_sorcererSpellIds[] = { 0x3C, 0x36, 0x3D, 0x37, 0x3E, 0x38, 0x3F, 0x39,
    0x4B, 0x4C, 0x52, 0x53, 0x55, 0x4F, 0x50, 0x5C, 0x5D, 0x3A };

u_char vs_battle_enchanterSpellIds[] = { 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49 };

u_char spellClassCounts[] = { 18, 6, 18, 8 };

u_char* spellIds[] = { vs_battle_warlockSpellIds, vs_battle_shamanSpellIds,
    vs_battle_sorcererSpellIds, vs_battle_enchanterSpellIds };

char vs_battle_chainAbilityOffsets[] = { 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D,
    0x1E, 0x1F, 0x20, 0x22, 0x23, 0x25 };

char vs_battle_defenseAbilityOffsets[] = { 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35 };

u_short vs_battle_doorStrings[] = {
#include "build/assets/BATTLE/BATTLE.PRG/doorStrings.vsString"
};

static UNUSED u_short D_800EBF56 = 0;

char vs_battle_keyStrings[][24] = {
#include "build/assets/BATTLE/BATTLE.PRG/keyStrings.vsStringFixed"
};

VS_HIDDEN(D_800EB708);
VS_HIDDEN(D_800EB7B4);
VS_HIDDEN(D_800EB7D4);
VS_HIDDEN(glyphPalette);
VS_HIDDEN(D_800EB9AC);
VS_HIDDEN(loadedSubMenu);
VS_HIDDEN(gims);
VS_HIDDEN(D_800EB9CC);
VS_HIDDEN(D_800EB9CD);
VS_HIDDEN(D_800EB9CE);
VS_HIDDEN(D_800EB9D0);
VS_HIDDEN(menuBgUnpackedBuf);
VS_HIDDEN(D_800EB9D8);
VS_HIDDEN(D_800EBBB8);
VS_HIDDEN(D_800EBBC0);
VS_HIDDEN(D_800EBBDC);
VS_HIDDEN(D_800EBC04);
VS_HIDDEN(D_800EBC68);
VS_HIDDEN(D_800EBC78);
VS_HIDDEN(D_800EBC88);
VS_HIDDEN(D_800EBC98);
VS_HIDDEN(D_800EBCA0);
VS_HIDDEN(D_800EBCA8);
VS_HIDDEN(D_800EBCB8);
VS_HIDDEN(D_800EBCC0);
VS_HIDDEN(D_800EBCC8);
VS_HIDDEN(D_800EBCD0);
VS_HIDDEN(D_800EBCE0);
VS_HIDDEN(D_800EBCE8);
VS_HIDDEN(D_800EBCEC);
VS_HIDDEN(D_800EBD14);
VS_HIDDEN(D_800EBD3C);
VS_HIDDEN(D_800EBD64);
VS_HIDDEN(D_800EBD68);
VS_HIDDEN(spellClassCounts);
VS_HIDDEN(spellIds);
VS_HIDDEN(D_800EB9B8);

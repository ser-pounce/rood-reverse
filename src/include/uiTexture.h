#pragma once
#include "gpu.h"

/* Clut rows in VRAM as x, y, numbered by ascending x, then y */
#define VS_UI_CLUT_0 832, 223
#define VS_UI_CLUT_1 848, 223
#define VS_UI_CLUT_2 864, 223
#define VS_UI_CLUT_3 880, 223
#define VS_UI_CLUT_4 896, 223
#define VS_UI_CLUT_5 912, 223
#define VS_UI_CLUT_6 928, 223
#define VS_UI_CLUT_7 944, 223
#define VS_UI_CLUT_8 960, 220
#define VS_UI_CLUT_9 960, 221
#define VS_UI_CLUT_10 960, 222
#define VS_UI_CLUT_11 976, 220
#define VS_UI_CLUT_12 976, 222
#define VS_UI_CLUT_13 976, 223
#define VS_UI_CLUT_14 992, 220
#define VS_UI_CLUT_15 992, 222
#define VS_UI_CLUT_16 992, 223
#define VS_UI_CLUT_17 1008, 220
#define VS_UI_CLUT_18 1008, 223
#define VS_UI_CLUT_NONE -1, -1

/* Sprites: u, v, w, h, clut. A sprite drawn with another clut has a second entry. */
#define VS_UI_labelHP 144, 0, 16, 9, VS_UI_CLUT_2
#define VS_UI_labelMP 160, 0, 18, 9, VS_UI_CLUT_2
#define VS_UI_font 0, 76, 256, 20, VS_UI_CLUT_2
#define VS_UI_fontMinus 154, 76, 8, 10, VS_UI_CLUT_2
#define VS_UI_fontPlus 162, 76, 8, 10, VS_UI_CLUT_2
#define VS_UI_digitSmall 0, 0, 6, 10, VS_UI_CLUT_0
#define VS_UI_digitSmallDimmed vs_uiRect(digitSmall), VS_UI_CLUT_3
#define VS_UI_digitSmallSlash 60, 0, 4, 10, VS_UI_CLUT_NONE
#define VS_UI_digitLarge 64, 0, 7, 12, VS_UI_CLUT_0
#define VS_UI_questionMarkSmall 228, 0, 6, 9, VS_UI_CLUT_0
#define VS_UI_questionMarkLarge 234, 0, 7, 10, VS_UI_CLUT_0
#define VS_UI_labelRisk 180, 0, 26, 9, VS_UI_CLUT_2
#define VS_UI_labelWT 208, 0, 19, 9, VS_UI_CLUT_2
#define VS_UI_textWaitingForCommand 144, 9, 84, 7, VS_UI_CLUT_NONE
#define VS_UI_labelNumber 242, 0, 13, 8, VS_UI_CLUT_0
#define VS_UI_colon 248, 8, 3, 8, VS_UI_CLUT_0
#define VS_UI_dot 32, 9, 5, 7, VS_UI_CLUT_0
#define VS_UI_statusStrDown 16, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusStrUp 32, 16, 16, 16, VS_UI_CLUT_5
#define VS_UI_statusIntDown 48, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusIntUp 64, 16, 16, 16, VS_UI_CLUT_5
#define VS_UI_statusAglDown 80, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusAglUp 96, 16, 16, 16, VS_UI_CLUT_5
#define VS_UI_statusSlow 112, 16, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_statusPageBar 0, 12, 25, 4, VS_UI_CLUT_0
#define VS_UI_statusPageMarker 26, 12, 4, 4, VS_UI_CLUT_0
#define VS_UI_pipCounter 40, 12, 15, 3, VS_UI_CLUT_NONE
#define VS_UI_pipCounterAlt 232, 12, 15, 3, VS_UI_CLUT_NONE
#define VS_UI_statusQuicken 128, 16, 16, 16, VS_UI_CLUT_5
#define VS_UI_statusSilent 144, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusParalysis 160, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusPoison 176, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusNumbness 192, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusCurse 208, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusRegenerate 224, 16, 16, 16, VS_UI_CLUT_5
#define VS_UI_statusMagicWard 240, 16, 16, 16, VS_UI_CLUT_4
#define VS_UI_iconNewGamePlus vs_uiRect(statusMagicWard), VS_UI_CLUT_5
#define VS_UI_elementAtkUp 184, 48, 16, 16, VS_UI_CLUT_5
#define VS_UI_elementAtkDown 152, 48, 16, 16, VS_UI_CLUT_4
#define VS_UI_elementDefUp 200, 48, 16, 16, VS_UI_CLUT_5
#define VS_UI_elementDefDown 168, 48, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusEquipDown 0, 32, 16, 16, VS_UI_CLUT_4
#define VS_UI_statusEquipUp 16, 32, 16, 16, VS_UI_CLUT_5
#define VS_UI_cubeUseCount 96, 32, 16, 16, VS_UI_CLUT_13
#define VS_UI_pagePrevious 0, 48, 16, 16, VS_UI_CLUT_5
#define VS_UI_pagePreviousActive vs_uiRect(pagePrevious), VS_UI_CLUT_4
#define VS_UI_pageNext 16, 48, 16, 16, VS_UI_CLUT_5
#define VS_UI_pageNextActive vs_uiRect(pageNext), VS_UI_CLUT_4
#define VS_UI_elementAir 104, 48, 8, 8, VS_UI_CLUT_18
#define VS_UI_elementFire 112, 48, 8, 8, VS_UI_CLUT_18
#define VS_UI_elementEarth 120, 48, 8, 8, VS_UI_CLUT_18
#define VS_UI_elementWater 128, 48, 8, 8, VS_UI_CLUT_18
#define VS_UI_elementLight 136, 48, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_elementDark 144, 48, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_menuCursor 32, 48, 16, 16, VS_UI_CLUT_4
#define VS_UI_menuCursorColor1 vs_uiRect(menuCursor), VS_UI_CLUT_6
#define VS_UI_offscreenPointer 48, 48, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_pointerRight 64, 48, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_levelArrow 80, 48, 16, 16, VS_UI_CLUT_13
#define VS_UI_labelTIME 104, 56, 19, 8, VS_UI_CLUT_1
#define VS_UI_labelSAVE 128, 56, 22, 8, VS_UI_CLUT_1
#define VS_UI_fontAsterisk 232, 75, 7, 11, VS_UI_CLUT_2
#define VS_UI_percent 170, 76, 10, 10, VS_UI_CLUT_2
#define VS_UI_buttonTriangle 0, 128, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonSquare 16, 128, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonCircle 32, 128, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonCross 48, 128, 16, 16, VS_UI_CLUT_7
#define VS_UI_materialWood 216, 200, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialLeather 216, 208, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialBronze 216, 216, 7, 7, VS_UI_CLUT_6
#define VS_UI_materialIron 224, 200, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialHagane 224, 208, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialSilver 224, 216, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialDamascus 232, 200, 7, 7, VS_UI_CLUT_5
#define VS_UI_materialG 232, 211, 7, 7, VS_UI_CLUT_NONE
#define VS_UI_iconProhibited 0, 16, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconExclamation 98, 49, 5, 13, VS_UI_CLUT_NONE
#define VS_UI_iconKey 216, 185, 8, 14, VS_UI_CLUT_NONE
#define VS_UI_iconChest 233, 187, 13, 13, VS_UI_CLUT_NONE
#define VS_UI_buttonDPad 184, 160, 30, 30, VS_UI_CLUT_7
#define VS_UI_buttonShoulderBg 216, 170, 16, 12, VS_UI_CLUT_NONE
#define VS_UI_buttonFaceBg 232, 169, 14, 14, VS_UI_CLUT_NONE
#define VS_UI_buttonL1 0, 144, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonR1 16, 144, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonL2 32, 144, 16, 16, VS_UI_CLUT_7
#define VS_UI_buttonR2 48, 144, 16, 16, VS_UI_CLUT_7
#define VS_UI_padStartButton 176, 112, 16, 16, VS_UI_CLUT_7
#define VS_UI_padStartButtonRow vs_uiRect(padStartButton), VS_UI_CLUT_16
#define VS_UI_levelButton 192, 112, 32, 16, VS_UI_CLUT_13
#define VS_UI_levelButtonInactive vs_uiRect(levelButton), VS_UI_CLUT_16
#define VS_UI_labelCLEAR 224, 112, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelMAP 224, 120, 17, 8, VS_UI_CLUT_1
#define VS_UI_menuCommandCommand 0, 64, 62, 10, VS_UI_CLUT_1
#define VS_UI_menuCommandMenu 64, 64, 36, 10, VS_UI_CLUT_1
#define VS_UI_menuCommandNum 100, 64, 30, 10, VS_UI_CLUT_1
#define VS_UI_menuCommandWarning 132, 64, 56, 10, VS_UI_CLUT_1
#define VS_UI_menuCommandHelp 188, 64, 30, 10, VS_UI_CLUT_1
#define VS_UI_menuCommandInfo 0, 74, 32, 10, VS_UI_CLUT_1
#define VS_UI_iconBladeDagger 80, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeSword 144, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeGreatSword 160, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeAxeAndMace 112, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeGreatAxe 128, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeStaff 176, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeUnused 192, 96, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconBladeHeavyMace 208, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladePolearm 96, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconBladeCrossbow 48, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorShield 64, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorHelm 80, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorBreastArmor 96, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorLeggings 112, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorGlove 128, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorUnused 144, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconArmorAccessory 160, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconMiscRoot 0, 96, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconMiscPotion 16, 96, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconGem 32, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconMiscMeat 48, 96, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconMiscKey 64, 96, 16, 16, VS_UI_CLUT_NONE
#define VS_UI_iconGripHilt 0, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconGripHaft 16, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconGripPolearm 32, 112, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconGripBolt 224, 96, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryWeapons 120, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryWeaponsSelected vs_uiRect(iconCategoryWeapons), VS_UI_CLUT_13
#define VS_UI_iconCategoryBlades 136, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryBladesSelected vs_uiRect(iconCategoryBlades), VS_UI_CLUT_13
#define VS_UI_iconCategoryGrips 152, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryGripsSelected vs_uiRect(iconCategoryGrips), VS_UI_CLUT_13
#define VS_UI_iconCategoryShields 168, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryShieldsSelected vs_uiRect(iconCategoryShields), VS_UI_CLUT_13
#define VS_UI_iconCategoryArmor 184, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryArmorSelected vs_uiRect(iconCategoryArmor), VS_UI_CLUT_13
#define VS_UI_iconCategoryGems 200, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryGemsSelected vs_uiRect(iconCategoryGems), VS_UI_CLUT_13
#define VS_UI_iconCategoryMisc 216, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryMiscSelected vs_uiRect(iconCategoryMisc), VS_UI_CLUT_13
#define VS_UI_iconCategoryOptions 232, 128, 16, 16, VS_UI_CLUT_16
#define VS_UI_iconCategoryOptionsSelected vs_uiRect(iconCategoryOptions), VS_UI_CLUT_13
#define VS_UI_aoePlaneArrowUp 220, 48, 9, 11, VS_UI_CLUT_13
#define VS_UI_aoeCenter 232, 48, 7, 7, VS_UI_CLUT_13
#define VS_UI_aoeCursorUpper 232, 56, 10, 7, VS_UI_CLUT_13
#define VS_UI_aoeCursorLower 232, 64, 10, 7, VS_UI_CLUT_13
#define VS_UI_aoePlaneArrowDown 220, 60, 9, 11, VS_UI_CLUT_13
#define VS_UI_labelExit 104, 144, 18, 8, VS_UI_CLUT_1
#define VS_UI_labelFactory 124, 144, 36, 8, VS_UI_CLUT_NONE
#define VS_UI_labelWorkshop 144, 216, 44, 7, VS_UI_CLUT_1
#define VS_UI_labelContainer 218, 144, 36, 8, VS_UI_CLUT_1
#define VS_UI_labelLocked 192, 144, 26, 8, VS_UI_CLUT_2
#define VS_UI_labelOpen 192, 152, 19, 8, VS_UI_CLUT_NONE
#define VS_UI_mapCurrentLocation 64, 128, 16, 16, VS_UI_CLUT_13
#define VS_UI_mapDoorLocked 216, 152, 8, 8, VS_UI_CLUT_4
#define VS_UI_mapMarker1 224, 152, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_mapMarker2 232, 152, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_mapTextIn 240, 152, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_labelUnlockable 216, 160, 39, 8, VS_UI_CLUT_2
#define VS_UI_iconLocked 160, 144, 16, 16, VS_UI_CLUT_13
#define VS_UI_iconUnlockable 176, 144, 16, 16, VS_UI_CLUT_13
#define VS_UI_labelEQP 96, 128, 16, 16, VS_UI_CLUT_13
#define VS_UI_labelSET 80, 128, 16, 16, VS_UI_CLUT_13
#define VS_UI_labelWeapon 72, 160, 32, 8, VS_UI_CLUT_1
#define VS_UI_labelShield 76, 168, 28, 8, VS_UI_CLUT_1
#define VS_UI_labelRArm 78, 176, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelLArm 78, 184, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelHead 82, 192, 22, 8, VS_UI_CLUT_1
#define VS_UI_labelBody 82, 200, 22, 8, VS_UI_CLUT_1
#define VS_UI_labelLegs 82, 208, 22, 8, VS_UI_CLUT_1
#define VS_UI_labelHuman 104, 160, 28, 8, VS_UI_CLUT_1
#define VS_UI_labelBeast 104, 168, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelUndead 104, 176, 30, 8, VS_UI_CLUT_1
#define VS_UI_labelPhantom 104, 184, 36, 8, VS_UI_CLUT_1
#define VS_UI_labelDragon 104, 192, 32, 8, VS_UI_CLUT_1
#define VS_UI_labelEvil 104, 200, 18, 8, VS_UI_CLUT_1
#define VS_UI_labelPhysics 144, 160, 30, 8, VS_UI_CLUT_1
#define VS_UI_labelAir 144, 168, 14, 8, VS_UI_CLUT_1
#define VS_UI_labelFire 144, 176, 18, 8, VS_UI_CLUT_1
#define VS_UI_labelEarth 144, 184, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelWater 144, 192, 26, 8, VS_UI_CLUT_1
#define VS_UI_labelLight 144, 200, 22, 8, VS_UI_CLUT_1
#define VS_UI_labelDarkness 144, 208, 36, 8, VS_UI_CLUT_1
#define VS_UI_signArrowUp 104, 208, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_signArrowDown 112, 208, 8, 8, VS_UI_CLUT_NONE
#define VS_UI_signMinus 120, 208, 8, 8, VS_UI_CLUT_1
#define VS_UI_signPlus 128, 208, 8, 8, VS_UI_CLUT_1
#define VS_UI_textCaution 64, 145, 33, 7, VS_UI_CLUT_1
#define VS_UI_textReturnToMoveMode 32, 32, 64, 12, VS_UI_CLUT_NONE
#define VS_UI_textCheck 64, 153, 26, 7, VS_UI_CLUT_1
#define VS_UI_textInformation 96, 153, 50, 7, VS_UI_CLUT_1
#define VS_UI_limbHead 0, 160, 12, 12, VS_UI_CLUT_0
#define VS_UI_limbRightArmBattleMode 12, 160, 18, 20, VS_UI_CLUT_0
#define VS_UI_limbLeftArmNormalMode 32, 160, 12, 18, VS_UI_CLUT_0
#define VS_UI_limbLegs 44, 160, 28, 24, VS_UI_CLUT_0
#define VS_UI_limbBody 0, 172, 12, 14, VS_UI_CLUT_0
#define VS_UI_limbRightArmNormalMode 16, 184, 12, 20, VS_UI_CLUT_0
#define VS_UI_limbLeftArmBattleMode 32, 184, 16, 22, VS_UI_CLUT_0

#define VS_UI_battleMenuItems 0, 113, 34, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuBreakArts 36, 113, 67, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuChain 104, 113, 45, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuDefense 152, 113, 57, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuWarlock 0, 101, 52, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuShaman 52, 101, 47, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuSorcerer 100, 101, 58, 9, VS_UI_CLUT_11
#define VS_UI_battleMenuEnchanter 160, 101, 58, 9, VS_UI_CLUT_11
#define VS_UI_compassCross 2, 128, 43, 3, VS_UI_CLUT_10
#define VS_UI_compassTick 2, 132, 43, 3, VS_UI_CLUT_10
#define VS_UI_compassN 48, 128, 8, 8, VS_UI_CLUT_9
#define VS_UI_compassS 56, 128, 8, 8, VS_UI_CLUT_17
#define VS_UI_compassE 64, 128, 8, 8, VS_UI_CLUT_17
#define VS_UI_compassW 72, 128, 8, 8, VS_UI_CLUT_17
#define VS_UI_compassLetterBg 1, 137, 14, 14, VS_UI_CLUT_10
#define VS_UI_compassLetterBgNorth vs_uiRect(compassLetterBg), VS_UI_CLUT_12
#define VS_UI_compassArrow 20, 136, 16, 18, VS_UI_CLUT_15
#define VS_UI_emoteBubble 64, 16, 24, 23, VS_UI_CLUT_14
#define VS_UI_emoteBubbleWide 91, 24, 29, 16, VS_UI_CLUT_NONE
#define VS_UI_emoteBubbleSpiky 121, 17, 30, 30, VS_UI_CLUT_14
#define VS_UI_emoteAware 160, 17, 20, 13, VS_UI_CLUT_14
#define VS_UI_emoteAlert 152, 17, 7, 12, VS_UI_CLUT_14
#define VS_UI_emoteQuestionMark 183, 17, 7, 12, VS_UI_CLUT_14
#define VS_UI_emoteHeart 152, 32, 16, 16, VS_UI_CLUT_14
#define VS_UI_emotePip 90, 18, 5, 5, VS_UI_CLUT_14
#define VS_UI_statusTextStrike 64, 48, 16, 10, VS_UI_CLUT_11
#define VS_UI_textBattleMode 64, 0, 73, 10, VS_UI_CLUT_11
#define VS_UI_textBoxBackground 0, 0, 64, 64, VS_UI_CLUT_14
#define VS_UI_abilityTimingCue 192, 0, 22, 32, VS_UI_CLUT_9
#define VS_UI_quickMenuBullet 192, 128, 6, 6, VS_UI_CLUT_11
#define VS_UI_statusTextStrIntFragment 0, 64, 36, 12, VS_UI_CLUT_11
#define VS_UI_statusTextStr 0, 64, 24, 12, VS_UI_CLUT_11
#define VS_UI_statusTextInt 24, 64, 20, 12, VS_UI_CLUT_11
#define VS_UI_statusTextAgl 44, 64, 24, 12, VS_UI_CLUT_11
#define VS_UI_statusTextUp 224, 64, 16, 12, VS_UI_CLUT_11
#define VS_UI_statusTextDown 212, 76, 32, 12, VS_UI_CLUT_11
#define VS_UI_statusTextParalysisFragment 150, 64, 26, 12, VS_UI_CLUT_NONE
#define VS_UI_statusTextQuicken 68, 64, 40, 12, VS_UI_CLUT_11
#define VS_UI_statusTextSilent 108, 64, 30, 12, VS_UI_CLUT_11
#define VS_UI_statusTextParalysis 138, 64, 50, 12, VS_UI_CLUT_11
#define VS_UI_statusTextPoison 188, 64, 36, 12, VS_UI_CLUT_11
#define VS_UI_statusTextNumbness 0, 76, 52, 12, VS_UI_CLUT_11
#define VS_UI_statusTextCurse 52, 76, 30, 12, VS_UI_CLUT_11
#define VS_UI_statusTextRegenerate 144, 88, 58, 12, VS_UI_CLUT_11
#define VS_UI_statusTextMagicWard 120, 76, 60, 12, VS_UI_CLUT_11
#define VS_UI_statusTextEquip 180, 76, 30, 12, VS_UI_CLUT_11
#define VS_UI_statusTextPlus 136, 88, 8, 12, VS_UI_CLUT_11
#define VS_UI_statusTextResist 104, 88, 32, 12, VS_UI_CLUT_11
#define VS_UI_statusTextWaterResistFragment 76, 88, 40, 12, VS_UI_CLUT_NONE
#define VS_UI_statusTextAir 0, 88, 16, 12, VS_UI_CLUT_11
#define VS_UI_statusTextFire 20, 88, 20, 12, VS_UI_CLUT_11
#define VS_UI_statusTextEarth 40, 88, 30, 12, VS_UI_CLUT_11
#define VS_UI_statusTextWater 72, 88, 32, 12, VS_UI_CLUT_11
#define VS_UI_statChangeFull 82, 76, 20, 12, VS_UI_CLUT_11
#define VS_UI_statChangeHP 102, 76, 16, 12, VS_UI_CLUT_11
#define VS_UI_statChangeMP 220, 100, 18, 12, VS_UI_CLUT_11
#define VS_UI_statChangeRisk 152, 52, 26, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffPercent200 182, 40, 30, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffPercent50 214, 40, 24, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffRisk 152, 52, 28, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffAttack 180, 52, 40, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffParry 220, 52, 30, 12, VS_UI_CLUT_11
#define VS_UI_limbDebuffMove 216, 28, 28, 12, VS_UI_CLUT_11

/* Calls macro m with the sprite's u, v, w, h, clut x, y (and any other arguments) */
#define VS_UI_tex0 768, 0
#define VS_UI_tex1 448, 256
#define VS_UI_APPLY_(m, ...) m(__VA_ARGS__)

#define vs_uiRect(n) VS_UI_APPLY_(vs_uiRect_, VS_UI_##n)
#define vs_uiRect_(u, v, w, h, x, y) u, v, w, h
#define vs_uiClut(n) VS_UI_APPLY_(vs_uiClut_, VS_UI_##n)
#define vs_uiClut_(u, v, w, h, x, y) x, y
#define vs_uiU(n) VS_UI_APPLY_(vs_uiU_, VS_UI_##n)
#define vs_uiU_(u, v, w, h, x, y) (u)
#define vs_uiV(n) VS_UI_APPLY_(vs_uiV_, VS_UI_##n)
#define vs_uiV_(u, v, w, h, x, y) (v)
#define vs_uiW(n) VS_UI_APPLY_(vs_uiW_, VS_UI_##n)
#define vs_uiW_(u, v, w, h, x, y) (w)
#define vs_uiH(n) VS_UI_APPLY_(vs_uiH_, VS_UI_##n)
#define vs_uiH_(u, v, w, h, x, y) (h)
#define vs_uiU2(n) VS_UI_APPLY_(vs_uiU2_, VS_UI_##n)
#define vs_uiU2_(u, v, w, h, x, y) ((u) + (w))
#define vs_uiV2(n) VS_UI_APPLY_(vs_uiV2_, VS_UI_##n)
#define vs_uiV2_(u, v, w, h, x, y) ((v) + (h))
#define vs_uiUV(n) VS_UI_APPLY_(vs_uiUV_, VS_UI_##n)
#define vs_uiUV_(u, v, w, h, x, y) vs_getUV((u), (v))
#define vs_uiWH(n) VS_UI_APPLY_(vs_uiWH_, VS_UI_##n)
#define vs_uiWH_(u, v, w, h, x, y) vs_getWH((w), (h))
#define vs_uiUV0Clut(n) VS_UI_APPLY_(vs_uiUV0Clut_, VS_UI_##n)
#define vs_uiUV0Clut_(u, v, w, h, x, y) vs_getUV0Clut((u), (v), (x), (y))
#define vs_uiGetUV0Clut(u, v, n) VS_UI_APPLY_(vs_getUV0Clut, u, v, vs_uiClut(n))
#define vs_uiGetClut(n) VS_UI_APPLY_(getClut, vs_uiClut(n))
#define vs_uiSetClut(prim, n) VS_UI_APPLY_(setClut, prim, vs_uiClut(n))
#define vs_uiSetClutAt(prim, c) VS_UI_APPLY_(setClut, prim, c)
#define vs_uiGetTPage(tp, abr, n) VS_UI_APPLY_(getTPage, tp, abr, VS_UI_##n)
#define vs_uiTpageCmd(n, tp, abr, dtd) VS_UI_APPLY_(vs_getTpage, VS_UI_##n, tp, abr, dtd)
#define vs_uiGetXY(n) VS_UI_APPLY_(vs_getXY, VS_UI_##n)
#define vs_uiSetTPage(prim, abr, n) VS_UI_APPLY_(setTPage, prim, 0, abr, VS_UI_##n)

#define vs_uiCornersUV(n) VS_UI_APPLY_(vs_uiCornersUV_, VS_UI_##n)
#define vs_uiCornersUV_(u, v, w, h, x, y)                                                \
    vs_getUV((u), (v)), vs_getUV((u) + (w), (v)), vs_getUV((u), (v) + (h)),              \
        vs_getUV((u) + (w), (v) + (h))
#define vs_uiCornersUVMirrored(n) VS_UI_APPLY_(vs_uiCornersUVMirrored_, VS_UI_##n)
#define vs_uiCornersUVMirrored_(u, v, w, h, x, y)                                        \
    vs_getUV((u) + (w) - 1, (v)), vs_getUV((u) - 1, (v)),                                \
        vs_getUV((u) + (w) - 1, (v) + (h)), vs_getUV((u) - 1, (v) + (h))

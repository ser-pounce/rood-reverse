#pragma once
#include "gpu.h"

#define VS_UI_labelHP 144, 0, 16, 9
#define VS_UI_labelMP 160, 0, 18, 9
#define VS_UI_labelNumber 242, 0, 13, 8
#define VS_UI_colon 248, 8, 3, 8
#define VS_UI_dot 32, 9, 5, 7
#define VS_UI_equipDebuff 0, 32, 16, 16
#define VS_UI_equipBuff 16, 32, 16, 16
#define VS_UI_cubeUseCount 96, 32, 16, 16
#define VS_UI_menuCursor 32, 48, 16, 16
#define VS_UI_levelArrow 80, 48, 16, 16
#define VS_UI_labelTIME 104, 56, 19, 8
#define VS_UI_labelSAVE 128, 56, 22, 8
#define VS_UI_fontAsterisk 232, 75, 7, 11
#define VS_UI_percent 170, 76, 10, 10
#define VS_UI_padStartButton 176, 112, 16, 16
#define VS_UI_levelButton 192, 112, 32, 16
#define VS_UI_labelCLEAR 224, 112, 26, 8
#define VS_UI_labelMAP 224, 120, 17, 8
#define VS_UI_menuCommandCommand 0, 64, 62, 10
#define VS_UI_menuCommandMenu 64, 64, 36, 10
#define VS_UI_menuCommandNum 100, 64, 30, 10
#define VS_UI_menuCommandWarning 132, 64, 56, 10
#define VS_UI_menuCommandHelp 188, 64, 30, 10
#define VS_UI_menuCommandInfo 0, 74, 32, 10
#define VS_UI_textCaution 64, 145, 33, 7
#define VS_UI_textCheck 64, 153, 26, 7
#define VS_UI_textInformation 96, 153, 50, 7
#define VS_UI_limbHead 0, 160, 12, 12
#define VS_UI_limbRightArmBattleMode 12, 160, 18, 20
#define VS_UI_limbLeftArmNormalMode 32, 160, 12, 18
#define VS_UI_limbLegs 44, 160, 28, 24
#define VS_UI_limbBody 0, 172, 12, 14
#define VS_UI_limbRightArmNormalMode 16, 184, 12, 20
#define VS_UI_limbLeftArmBattleMode 32, 184, 16, 22

#define vs_uiUV(s) vs_uiUV_(s)
#define vs_uiUV_(u, v, w, h) vs_getUV((u), (v))
#define vs_uiWH(s) vs_uiWH_(s)
#define vs_uiWH_(u, v, w, h) vs_getWH((w), (h))
#define vs_uiUV0Clut(s, x, y) vs_uiUV0Clut_(s, (x), (y))
#define vs_uiUV0Clut_(...) vs_uiUV0Clut__(__VA_ARGS__)
#define vs_uiUV0Clut__(u, v, w, h, x, y) vs_getUV0Clut((u), (v), (x), (y))

#define VS_UI_levelButtonActiveUV0Clut vs_uiUV0Clut(VS_UI_levelButton, 976, 223)
#define VS_UI_levelButtonInactiveUV0Clut vs_uiUV0Clut(VS_UI_levelButton, 992, 223)

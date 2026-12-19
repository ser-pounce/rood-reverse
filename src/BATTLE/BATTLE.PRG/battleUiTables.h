#pragma once
#include "common.h"
#include "gpu.h"
#include "src/include/uiTexture.h"
#include <libgte.h>
#include <libgpu.h>

// Static tables of the BATTLE.PRG lower-screen UI (sprite corners, label rectangles).
// Some MENU overlays also contain an unused copy of these tables.

static int const D_80068F04[][4] = { { vs_getXY(-6, -22), vs_getXY(18, -22),
                                         vs_getXY(-6, 1), vs_getXY(18, 1) },
    { vs_getXY(-17, -22), vs_getXY(7, -22), vs_getXY(-17, 1), vs_getXY(7, 1) },
    { vs_getXY(-10, -29), vs_getXY(20, -29), vs_getXY(-10, 1), vs_getXY(20, 1) },
    { vs_getXY(-19, -29), vs_getXY(9, -29), vs_getXY(-19, 1), vs_getXY(9, 1) },
    { vs_getXY(-9, -16), vs_getXY(11, -16), vs_getXY(-9, -3), vs_getXY(11, -3) },
    { vs_getXY(-10, -16), vs_getXY(10, -16), vs_getXY(-10, -3), vs_getXY(10, -3) } };

static u_short const D_80068F64[][4] = { { vs_getUV(64, 16), vs_getUV(88, 16),
                                             vs_getUV(64, 39), vs_getUV(88, 39) },
    { vs_getUV(87, 16), vs_getUV(63, 16), vs_getUV(87, 39), vs_getUV(63, 39) },
    { vs_getUV(121, 17), vs_getUV(151, 17), vs_getUV(121, 47), vs_getUV(151, 47) },
    { vs_getUV(150, 17), vs_getUV(120, 17), vs_getUV(150, 47), vs_getUV(120, 47) },
    { vs_getUV(160, 17), vs_getUV(180, 17), vs_getUV(160, 30), vs_getUV(180, 30) },
    { vs_getUV(179, 17), vs_getUV(159, 17), vs_getUV(179, 30), vs_getUV(159, 30) } };

static int const D_80068F94[] = { vs_getXY(-2, -16), vs_getXY(-14, -16), vs_getXY(0, -21),
    vs_getXY(-7, -21), vs_getXY(3, -11), vs_getXY(3, -11) };

static RECT const D_80068FAC[] = { { VS_UI_statusTextStrIntFragment },
    { VS_UI_statusTextStr }, { VS_UI_statusTextInt }, { VS_UI_statusTextAgl },
    { VS_UI_statusTextUp }, { VS_UI_statusTextDown },
    { VS_UI_statusTextParalysisFragment }, { VS_UI_statusTextQuicken },
    { VS_UI_statusTextSilent }, { VS_UI_statusTextParalysis }, { VS_UI_statusTextPoison },
    { VS_UI_statusTextNumbness }, { VS_UI_statusTextCurse },
    { VS_UI_statusTextRegenerate }, { VS_UI_statusTextMagicWard },
    { VS_UI_statusTextEquip }, { VS_UI_statusTextPlus }, { VS_UI_statusTextResist },
    { VS_UI_statusTextWaterResistFragment }, { VS_UI_statusTextAir },
    { VS_UI_statusTextFire }, { VS_UI_statusTextEarth }, { VS_UI_statusTextWater },
    { VS_UI_statChangeHP }, { VS_UI_statChangeMP }, { VS_UI_statChangeRisk },
    { VS_UI_limbDebuffPercent200 }, { VS_UI_limbDebuffPercent50 },
    { VS_UI_limbDebuffRisk }, { VS_UI_limbDebuffAttack }, { VS_UI_limbDebuffParry },
    { VS_UI_statusTextSilent }, { VS_UI_limbDebuffMove } };

static const struct {
    u_char count;
    u_char labels[2];
    u_char color;
} D_800690B4[] = { { 1, { 31, 0 }, 0 }, { 2, { 29, 27 }, 0 }, { 2, { 30, 27 }, 0 },
    { 2, { 28, 26 }, 0 }, { 2, { 32, 27 }, 0 }, { 2, { 1, 5 }, 0 }, { 2, { 1, 4 }, 1 },
    { 2, { 2, 5 }, 0 }, { 2, { 2, 4 }, 1 }, { 2, { 3, 5 }, 0 }, { 2, { 3, 4 }, 1 },
    { 1, { 7, 0 }, 2 }, { 1, { 8, 0 }, 2 }, { 1, { 9, 0 }, 2 }, { 1, { 10, 0 }, 2 },
    { 1, { 11, 0 }, 2 }, { 1, { 12, 0 }, 2 }, { 1, { 13, 0 }, 3 }, { 1, { 14, 0 }, 3 },
    { 2, { 15, 5 }, 0 }, { 2, { 15, 4 }, 1 }, { 2, { 16, 19 }, 2 }, { 2, { 16, 20 }, 2 },
    { 2, { 16, 21 }, 2 }, { 2, { 16, 22 }, 2 }, { 2, { 17, 19 }, 2 },
    { 2, { 17, 20 }, 2 }, { 2, { 17, 21 }, 2 }, { 2, { 17, 22 }, 2 }, { 0, { 0, 0 }, 0 },
    { 0, { 0, 0 }, 0 }, { 0, { 0, 0 }, 0 } };

static CVECTOR const D_80069134[] = { { 208, 208, 208 }, { 64, 192, 255 },
    { 255, 208, 48 }, { 160, 224, 96 } };

static RECT const D_80069144[] = { { VS_UI_labelWeapon }, { VS_UI_labelShield },
    { VS_UI_labelRArm }, { VS_UI_labelLArm }, { VS_UI_labelHead }, { VS_UI_labelBody },
    { VS_UI_labelLegs } };

static RECT const D_8006917C[] = { { VS_UI_labelHuman }, { VS_UI_labelBeast },
    { VS_UI_labelUndead }, { VS_UI_labelPhantom }, { VS_UI_labelDragon },
    { VS_UI_labelEvil }, { VS_UI_labelPhysics }, { VS_UI_labelAir }, { VS_UI_labelFire },
    { VS_UI_labelEarth }, { VS_UI_labelWater }, { VS_UI_labelLight },
    { VS_UI_labelDarkness } };

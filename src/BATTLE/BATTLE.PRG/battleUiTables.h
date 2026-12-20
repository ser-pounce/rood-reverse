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

static u_short const D_80068F64[][4] = { { vs_uiCornersUV(emoteBubble) },
    { vs_uiCornersUVMirrored(emoteBubble) }, { vs_uiCornersUV(emoteBubbleSpiky) },
    { vs_uiCornersUVMirrored(emoteBubbleSpiky) }, { vs_uiCornersUV(emoteAware) },
    { vs_uiCornersUVMirrored(emoteAware) } };

static int const D_80068F94[] = { vs_getXY(-2, -16), vs_getXY(-14, -16), vs_getXY(0, -21),
    vs_getXY(-7, -21), vs_getXY(3, -11), vs_getXY(3, -11) };

static RECT const D_80068FAC[] = { { vs_uiRect(statusTextStrIntFragment) },
    { vs_uiRect(statusTextStr) }, { vs_uiRect(statusTextInt) },
    { vs_uiRect(statusTextAgl) }, { vs_uiRect(statusTextUp) },
    { vs_uiRect(statusTextDown) }, { vs_uiRect(statusTextParalysisFragment) },
    { vs_uiRect(statusTextQuicken) }, { vs_uiRect(statusTextSilent) },
    { vs_uiRect(statusTextParalysis) }, { vs_uiRect(statusTextPoison) },
    { vs_uiRect(statusTextNumbness) }, { vs_uiRect(statusTextCurse) },
    { vs_uiRect(statusTextRegenerate) }, { vs_uiRect(statusTextMagicWard) },
    { vs_uiRect(statusTextEquip) }, { vs_uiRect(statusTextPlus) },
    { vs_uiRect(statusTextResist) }, { vs_uiRect(statusTextWaterResistFragment) },
    { vs_uiRect(statusTextAir) }, { vs_uiRect(statusTextFire) },
    { vs_uiRect(statusTextEarth) }, { vs_uiRect(statusTextWater) },
    { vs_uiRect(statChangeHP) }, { vs_uiRect(statChangeMP) },
    { vs_uiRect(statChangeRisk) }, { vs_uiRect(limbDebuffPercent200) },
    { vs_uiRect(limbDebuffPercent50) }, { vs_uiRect(limbDebuffRisk) },
    { vs_uiRect(limbDebuffAttack) }, { vs_uiRect(limbDebuffParry) },
    { vs_uiRect(statusTextSilent) }, { vs_uiRect(limbDebuffMove) } };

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

static RECT const D_80069144[] = { { vs_uiRect(labelWeapon) }, { vs_uiRect(labelShield) },
    { vs_uiRect(labelRArm) }, { vs_uiRect(labelLArm) }, { vs_uiRect(labelHead) },
    { vs_uiRect(labelBody) }, { vs_uiRect(labelLegs) } };

static RECT const D_8006917C[] = { { vs_uiRect(labelHuman) }, { vs_uiRect(labelBeast) },
    { vs_uiRect(labelUndead) }, { vs_uiRect(labelPhantom) }, { vs_uiRect(labelDragon) },
    { vs_uiRect(labelEvil) }, { vs_uiRect(labelPhysics) }, { vs_uiRect(labelAir) },
    { vs_uiRect(labelFire) }, { vs_uiRect(labelEarth) }, { vs_uiRect(labelWater) },
    { vs_uiRect(labelLight) }, { vs_uiRect(labelDarkness) } };

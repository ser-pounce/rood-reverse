#include "common.h"
#include "18.h"
#include "12AC.h"
#include "FB0.h"
#include "src/SLUS_010.40/main.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/SLUS_010.40/zoneState.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/BATTLE/BATTLE.PRG/6E4CC.h"
#include "src/BATTLE/BATTLE.PRG/camera.h"
#include "src/BATTLE/BATTLE.PRG/mainInterface.h"
#include "src/BATTLE/BATTLE.PRG/menuState.h"
#include "src/BATTLE/BATTLE.PRG/mpd.h"
#include "src/BATTLE/BATTLE.PRG/objectData.h"
#include "src/BATTLE/BATTLE.PRG/zone.h"
#include "build/src/include/lbas.h"
#include "scratch.h"
#include <memory.h>

typedef struct {
    size_t unk0;
    size_t unk4;
    size_t unk8;
    size_t unkC;
    size_t unk10;
    size_t unk14;
    size_t unk18;
    size_t unk1C;
} System_dat_h;

static void func_800FA6B8(void);
static void func_800F9CCC(void);

#pragma vsstring(start)

// Defaulted elements deliberately omitted for brevity, refer to the definition of
// vs_CharInitData if you need to modify these.
static vs_CharInitData D_800FAB18 = {
    .subType           = 174,
    .reach             = 7,
    .name              = "Ashley|>6|Riot\0",
    .hp                = 250,
    .mp                = 50,
    .strength          = 100,
    .intelligence      = 100,
    .agility           = 100,
    .unk23             = 1,
    .walkType          = 2,
    .walkSpeed         = 10,
    .runType           = 4,
    .runSpeed          = 20,
    .movementLimbs     = {4},
    .defaultTargetLimb = 3,
    .weapon = {
        .blade = {
            .id           = 14,
            .subId        = 14,
            .wepId        = 16,
            .category     = 2,
            .strength     = 9,
            .intelligence = 1,
            .agility      = -3,
            .currentDp    = 12600,
            .maxDp        = 12600,
            .maxPp        = 136,
            .damageType   = 2,
            .costType     = 2,
            .cost         = 1,
            .range        = {
                .range            = 3,
                .unk1             = 2,
                .unk2             = 3,
                .attackShape      = 1,
            },
            .classes      = {-1, -1, -2, -1, -1, -5},
            .affinities   = {8, 5, 5, -3, -3, 2, 2, 0},
        },
        .grip = {
            .id           = 96,
            .subId        = 1,
            .category     = 1,
            .strength     = 1,
            .agility      = -1,
            .types        = {0, 0, 4, 1},
        },
        .material = 3,
        .name = "Fandango\0",
    },
    .accessory = {
        .equip = {
            .id           = 223,
            .subId        = 97,
            .category     = 7,
            .intelligence = 1,
            .classes      = {0, 0, 5, -5, -5, 5},
            .affinities   = {5, 0, 0, 0, 0, 5, -5, 0},
        },
    },
    .limbs = {
        {
            .hp = 200,
            .actions = {
                {.id = 1},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
            .unk20 = {
                .equip = {
                    .id           = 191,
                    .subId        = 65,
                    .category     = 5,
                    .strength     = 1,
                    .intelligence = 13,
                    .currentDp    = 3350,
                    .maxDp        = 3350,
                    .types        = {0, 1, 0, 0},
                    .affinities   = {2, 5, 5, -1, -1, -5, -5, 0},
                },
                .material = 2,
                .unk32    = 1,
            },
            .dpSplash = {100, 0, 0, 5, 0, 0},
        },
        {
            .hp = 200,
            .actions = {
                {.id = 1},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
            .unk20 = {
                .equip = {
                    .id           = 191,
                    .subId        = 65,
                    .category     = 5,
                    .strength     = 1,
                    .intelligence = 13,
                    .currentDp    = 3350,
                    .maxDp        = 3350,
                    .types        = {0, 1, 0, 0},
                    .affinities   = {2, 5, 5, -1, -1, -5, -5, 0},
                 },
                .material = 2,
                .unk32    = 1,
            },
            .dpSplash = {0, 100, 0, 5, 0, 0},
        },
        {
            .hp = 200,
            .actions = {
                {0},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
            .unk20 = {
                .equip = {
                    .id           = 143,
                    .subId        = 17,
                    .category     = 2,
                    .strength     = 1,
                    .intelligence = 8,
                    .currentDp    = 3800,
                    .maxDp        = 3800,
                    .affinities = {2, 5, 5, -1, -1, -5, -5, 0},
                },
                .material = 2,
                .unk32    = 1,
            },
            .dpSplash = {0, 0, 100, 10, 0, 0},
        },
        {
            .hp = 200,
            .actions = {
                {0},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
            .unk20 = {
                .equip = {
                    .id           = 159,
                    .subId        = 33,
                    .category     = 3,
                    .strength     = 5,
                    .intelligence = 10,
                    .currentDp    = 5500,
                    .maxDp        = 5500,
                    .types        = {0, 1, 1, 0},
                    .affinities   = {2, 5, 5, -1, -1, -5, -5, 0},
                },
                .material = 2,
                .unk32 = 1,
            },
            .dpSplash = {5, 5, 5, 100, 5, 0},
        },
        {
            .hp = 200,
            .actions = {
                {0},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
            .unk20 = {
                .equip = {
                    .id           = 175,
                    .subId        = 49,
                    .category     = 4,
                    .strength     = 1,
                    .intelligence = 12,
                    .currentDp    = 4050,
                    .maxDp        = 4050,
                    .affinities   = {2, 5, 5, -1, -1, -5, -5, 0},
                },
                .material = 2,
                .unk32    = 1,
            },
            .dpSplash = {0, 0, 0, 5, 100, 0},
        },
        {
            .actions = {
                {0},
                {.index = 1},
                {.index = 2},
                {.index = 3},
            },
        },
    },
};

#pragma vsstring(end)

extern int D_800F1874;
extern int D_800F18F4;
extern int D_800F196C;
extern void* D_800F19CC;

static void initUnlockedActions(void)
{
    int i;
    int var_v0;

    for (i = 0; i < 256; ++i) {
        var_v0 = i;
        if (i < 0) {
            var_v0 = i + 7;
        }
        if (vs_main_actionsLearned[var_v0 >> 3] & (0x80 >> (i - ((var_v0 >> 3) * 8)))) {
            vs_main_actions[i].unlocked = 1;
        } else {
            vs_main_actions[i].unlocked = 0;
        }
    }
}

static void loadSystemDat(void)
{
    RECT rect;
    RECT* p_hdr;
    System_dat_h* buf;

    buf = (System_dat_h*)vs_main_allocHeapR(VS_SYSTEM_DAT_SIZE);
    vs_main_diskLoadFile(VS_SYSTEM_DAT_LBA, VS_SYSTEM_DAT_SIZE, buf);

    p_hdr = (void*)buf + buf->unk0;
    setRECT(&rect, p_hdr->x, p_hdr->y, p_hdr->w, p_hdr->h);
    LoadImage(&rect, (void*)(p_hdr + 1));
    DrawSync(0);

    p_hdr = (void*)buf + buf->unk4;
    setRECT(&rect, p_hdr->x, p_hdr->y, p_hdr->w, p_hdr->h);
    LoadImage(&rect, (void*)(p_hdr + 1));
    DrawSync(0);

    p_hdr = (void*)buf + buf->unk8;
    // BUG: This setion in SYSTEM.DAT only has w and h, p_hdr->x
    // in theory should be the w value but it is set to 128,
    // copying in data far beyond the end of this section which only
    // has 16 colors.
    vs_main_loadClut((u_short*)p_hdr + 2, 0xF, 0, p_hdr->x);

    p_hdr = (void*)buf + buf->unkC;
    setRECT(&rect, p_hdr->x, p_hdr->y, p_hdr->w, p_hdr->h);
    LoadImage(&rect, (void*)(p_hdr + 1));
    DrawSync(0);

    p_hdr = (void*)buf + buf->unk10;
    setRECT(&rect, p_hdr->x, p_hdr->y, p_hdr->w, p_hdr->h);
    LoadImage(&rect, (void*)(p_hdr + 1));
    DrawSync(0);

    p_hdr = (void*)buf + buf->unk14;
    setRECT(&rect, p_hdr->x, p_hdr->y, p_hdr->w, p_hdr->h);
    LoadImage(&rect, (void*)(p_hdr + 1));
    DrawSync(0);

    p_hdr = (void*)buf + buf->unk18;
    setRECT(&rect, 768, 240, p_hdr->x, p_hdr->y);
    LoadImage(&rect, (u_long*)p_hdr + 1);
    DrawSync(0);

    vs_battle_initUi((void*)buf + buf->unk1C);
    vs_main_freeHeapR(buf);
}

static void func_800F9AB0(void) { }

static int func_800F9AB8(void) { return vs_battle_getEmptyObjectDataSlot(); }

static void restoreCharacterSnapshot(void)
{
    int j;
    int i;
    vs_ActorStats* stats = vs_battle_characterState->stats;
    vs_CharacterSnapshotStats* snapshot = &vs_main_characterSnapshot.stats;

    stats->currentHP = snapshot->currentHP;
    stats->maxHP = snapshot->maxHP;
    stats->currentMP = snapshot->currentMP;
    stats->maxMP = snapshot->maxMP;
    stats->strength = snapshot->strength;
    stats->totalStrength = snapshot->totalStrength;
    stats->intelligence = snapshot->intelligence;
    stats->totalIntelligence = snapshot->totalIntelligence;
    stats->agility = snapshot->agility;
    stats->totalAgility = snapshot->totalAgility;
    stats->risk = snapshot->risk;
    stats->actionDelay = snapshot->actionDelay;

    func_80086FA8(snapshot->statuses, stats);

    for (i = 0; i < 8; ++i) {
        stats->statusTimers[i] = snapshot->statusTimers[i];
    }

    for (i = 0; i < 6; ++i) {
        stats->limbs[i].hp = snapshot->limbs[i].hp;
        stats->limbs[i].maxHp = snapshot->limbs[i].maxHp;

        for (j = 0; j < 4; ++j) {
            stats->limbs[i].types[j] = snapshot->limbs[i].types[j];
        }

        for (j = 0; j < 8; ++j) {
            stats->limbs[i].affinities[j] = snapshot->limbs[i].affinities[j];
        }
    }

    vs_battle_characterState->weaponDrawn = snapshot->weaponDrawn;

    if (snapshot->weaponDrawn & 1) {
        func_8009D934(0, 1, 2);
        func_800CB660(1);
    }

    vs_main_characterSnapshot.stats.restorePending = 0;
    vs_battle_cameraCurrentSpherical.delta.pitch = snapshot->cameraPitch;
    vs_battle_cameraCurrentSpherical.initialDistance = snapshot->cameraDistance;
}

static void func_800F9CCC(void)
{
    int i;
    int bladeIndex;
    int shieldIndex;
    int j;
    int shieldWepId;
    int bladeWepId;
    int bladeMaterial;
    int shieldMaterial;

    vs_TilePosition sp20;

    sp20.x = 4;
    sp20.z = 2;
    sp20.surface = 0;
    sp20.extra = 128;

    bladeWepId = 0;
    bladeIndex = 0;

    for (i = 0; i < 8; ++i) {
        if (vs_main_inventory.weapons[i].isEquipped != 0) {
            bladeIndex = i + 1;
            bladeWepId =
                vs_main_inventory.blades[vs_main_inventory.weapons[i].blade - 1].wepId;
            bladeMaterial =
                vs_main_inventory.blades[vs_main_inventory.weapons[i].blade - 1].material;
        }
    }

    shieldWepId = 0;
    shieldIndex = 0;

    for (i = 0; i < 8; ++i) {
        if (vs_main_inventory.shields[i].isEquipped != 0) {
            shieldIndex = i + 1;
            shieldWepId = vs_main_inventory.shields[i].base.wepId;
            shieldMaterial = vs_main_inventory.shields[i].base.material;
        }
    }

    vs_battle_characterState = func_800774FC(
        0, 0, bladeWepId, bladeMaterial, shieldWepId, shieldMaterial, &sp20, 0);

    func_80076F24(0, &D_800FAB18, 0x10, 0, 0x80, 0);
    if (bladeIndex != 0) {
        vs_battle_applyWeapon(&vs_battle_characterState->stats->weapon,
            &vs_main_inventory.weapons[bladeIndex - 1]);
    } else {
        vs_battle_applyWeapon(&vs_battle_characterState->stats->weapon, NULL);
    }

    vs_battle_characterState->stats->currentRange =
        vs_battle_characterState->stats->weapon.range.range
        + vs_battle_characterState->stats->reach;
    vs_battle_characterState->stats->unk39 =
        vs_battle_characterState->stats->weapon.range.unk1
        + vs_battle_characterState->stats->reach;
    vs_battle_characterState->stats->unk3A =
        vs_battle_characterState->stats->weapon.range.unk2
        + vs_battle_characterState->stats->reach;
    vs_battle_characterState->stats->currentAttackShapeAngle =
        vs_battle_characterState->stats->weapon.range.attackShapeAngle;
    vs_battle_characterState->stats->unk3B_0 = 1;

    if (shieldIndex != 0) {
        vs_battle_applyShield(&vs_battle_characterState->stats->shield,
            &vs_main_inventory.shields[shieldIndex - 1]);
    } else {
        vs_battle_applyShield(&vs_battle_characterState->stats->shield, NULL);
    }

    for (i = 0; i < 6; ++i) {
        vs_battle_applyArmor(&vs_battle_characterState->stats->limbs[i].armor, NULL);

        for (j = 0; j < 16; ++j) {
            if (vs_main_inventory.armor[j].limb == i + 1) {
                vs_battle_applyArmor(&vs_battle_characterState->stats->limbs[i].armor,
                    &vs_main_inventory.armor[j]);
            }
        }
    }

    vs_battle_applyAccessory(&vs_battle_characterState->stats->accessory, NULL);

    for (i = 0; i < 16; ++i) {
        if (vs_main_inventory.armor[i].limb == 7) {
            vs_battle_applyAccessory(
                &vs_battle_characterState->stats->accessory, &vs_main_inventory.armor[i]);
        }
    }

    vs_battle_nop0(vs_battle_characterState->stats);

    if (vs_main_characterSnapshot.stats.restorePending != 0) {
        restoreCharacterSnapshot();
    }

    func_800F9AB0();

    while (func_800F9AB8() != 0) {
        vs_battle_processObjectDataQueue();
        vs_main_gametimeUpdate(0);
    }
}

static void initTransitionState(void)
{
    RECT sp18;
    memset(&sp18, 0, sizeof sp18);

    SetPolyF4(&vs_battle_screenTransitionPolyF4[0]);
    setRGB0(&vs_battle_screenTransitionPolyF4[0], 0, 0, 0);
    setXY4(&vs_battle_screenTransitionPolyF4[0], 0, 0, 320, 0, 0, 240, 320, 240);
    SetSemiTrans(&vs_battle_screenTransitionPolyF4[0], 1);
    vs_battle_screenTransitionPolyF4[1] = vs_battle_screenTransitionPolyF4[0];

    SetPolyF4(&vs_battle_screenTransitionWipePolyF4[0].covered);
    setRGB0(&vs_battle_screenTransitionWipePolyF4[0].covered, 0, 0, 0);
    SetSemiTrans(vs_battle_screenTransitionWipePolyF4, 0);
    setRGB0(&vs_battle_screenTransitionWipePolyF4[0].covered, 0, 0, 1);
    vs_battle_screenTransitionWipePolyF4[0].edge =
        vs_battle_screenTransitionWipePolyF4[0].covered;
    vs_battle_screenTransitionWipePolyF4[1] = vs_battle_screenTransitionWipePolyF4[0];

    SetPolyG4(&vs_battle_screenTransitionEdgePolyG4[0]);
    setRGB0(&vs_battle_screenTransitionEdgePolyG4[0], 255, 255, 255);
    setRGB2(&vs_battle_screenTransitionEdgePolyG4[0], 255, 255, 255);
    setRGB1(&vs_battle_screenTransitionEdgePolyG4[0], 0, 0, 0);
    setRGB3(&vs_battle_screenTransitionEdgePolyG4[0], 0, 0, 0);
    setXY4(&vs_battle_screenTransitionEdgePolyG4[0], 0, 0, 320, 0, 0, 240, 320, 240);
    SetSemiTrans(vs_battle_screenTransitionEdgePolyG4, 1);
    vs_battle_screenTransitionEdgePolyG4[1] = vs_battle_screenTransitionEdgePolyG4[0];

    SetDrawMode(vs_battle_screenTransitionDrMode, 0, 1, getTPage(0, 2, 0, 0), &sp18);
    vs_battle_screenTransitionDrMode[1] = vs_battle_screenTransitionDrMode[0];

    vs_battle_screenTransitionAlpha = 255;
}

void func_800FA35C(UNUSED int startState)
{
    int _0[2];
    RECT rect;
    VECTOR vector;
    int _1[6];
    int i;

    rect = (RECT) { 0, 0, 0x400, 0x200 };
    vector = (VECTOR) { 0x71C, 0x71C, 0x71C };

    DrawSync(0);
    DrawSync(0);
    vs_main_resetSound();
    vs_main_initHeap((void*)0x8010C000, 0xF2000);
    vs_main_prims[1] = 0;
    vs_main_prims[0] = NULL;
    vs_main_ot[0] = vs_main_allocHeap(0x2088);
    vs_main_ot[1] = vs_main_allocHeap(0x2088);
    SetDrawStp(&D_800F1970[0], 0);
    SetDrawStp(&D_800F1970[1], 0);
    SetDrawStp(&D_800F1988[0], 1);
    SetDrawStp(&D_800F1988[1], 1);
    vs_main_clutInit();
    initTransitionState();
    func_8007D3F8();
    initScriptFunctionTable();
    func_800CE64C();
    func_800FA6B8();
    func_800FA7B0();
    func_8007DF48();
    loadSystemDat();
    func_800E6EAC();
    vs_main_resetPadAct();
    initUnlockedActions();
    zoneContext.unk68 = 0;
    zoneContext.unk38 = 0;
    zoneContext.mapId = 0;
    zoneContext.zndId = 0;
    zoneContext.unk18 = 0;
    zoneContext.mpd.cdFile = NULL;
    zoneContext.zndCdFile = NULL;
    zoneContext.mpd.data = NULL;
    zoneContext.zndData = NULL;
    zoneContext.musicSlot = 0;
    zoneContext.musicId = 0;
    zoneContext.switchMusic = 1;
    zoneContext.unk14 = 0;
    vs_battle_spawnPoint = vs_main_spawnPoint;
    vs_battle_screenTransitionEffect = 0;
    vs_battle_screenTransitionStep = 4;
    vs_battle_screenTransitionSpeed = 8;
    vs_battle_screenTransitionWipeAngle = 0xC00;
    D_800F1968 = 0;
    lootListHead = NULL;
    D_800F1874 = 0;
    D_800F196C = 0;
    vs_gametime_vblanksPerFrame = 2;
    vs_main_projectionDistance = 0x200;
    vs_main_nearClip = 0x40;
    vs_main_battleTimer.mode = battleTimerOff;
    vs_main_battleTimer.time.t.h = 0;
    vs_main_battleTimer.time.t.m = 0;
    vs_main_battleTimer.time.t.s = 0;
    vs_main_battleTimer.time.t.f = 0;
    // Saved spawn points reuse unlockFlag to hold the scene id.
    zoneContext.unk68 = vs_main_spawnPoint.unlockFlag;
    vs_battle_cameraTransition = NULL;
    func_80077EC4();
    vs_scratch.camera.farClip = 0x1000;
    vs_battle_cameraCurrentSpherical.delta.pitch = 0x800;
    vs_battle_cameraCurrentSpherical.values.yaw = 0x800;
    vs_battle_cameraCurrentSpherical.values.pitch = -0x180;
    vs_battle_cameraCurrentSpherical.initialDistance = 0x600;
    vs_battle_cameraCurrentSpherical.values.distance = 0x600;
    vs_battle_cameraCurrentSpherical.delta.yaw = 0;
    vs_battle_cameraCurrentSpherical.delta.distance = 0;
    vs_battle_cameraCurrentSpherical.delta.mode = 1;
    vs_battle_cameraCurrentSpherical.unk24 = 0;

    func_8009FB64(&vector);

    for (i = 0; i < 16; ++i) {
        vs_battle_actors[i] = NULL;
    }

    func_800F9CCC();
    D_800F19CC = vs_main_allocHeapR(0x2C10);
    vs_main_bzero(D_800F19CC, 0x2C10);
    D_800F190C = 1;
    D_800F18F4 = 0;
    func_800760CC(0x140, 0xF0, vs_main_projectionDistance, 0, 0, 0);
}

static void func_800FA6B8(void)
{
    vs_main_bzero(D_800F1CE0, sizeof D_800F1CE0);
    vs_main_bzero(&vs_battle_roomData, sizeof vs_battle_roomData);
    vs_main_bzero(&D_800F1CC8, sizeof D_800F1CC8);
    vs_main_bzero(&vs_battle_menu9CursorMemory, sizeof vs_battle_menu9CursorMemory);
    vs_main_bzero(&vs_battle_manualDisplayState, sizeof vs_battle_manualDisplayState);
    D_800F1BA8 = vs_main_allocHeap(0x800);
    D_800F1BAC = vs_main_allocHeap(sizeof *D_800F1BAC);
    D_800F1CBC = vs_main_allocHeap(0x80);
    vs_battle_doorEntered = -1;
    D_800F1BA4 = 0;
    D_800F1BB0.unk6 = 0;
    vs_battle_submenuState = 0;
    vs_battle_sceneBuffer = NULL;
    D_800F1CD6 = 1;
    D_800F1CD4 = 8;
    func_8008E88C();
    func_8008B6B4();
    func_8008EB30((int*)D_800F1CE0);
}

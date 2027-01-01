#include "common.h"
#include "224.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/memory.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/2842C.h"
#include "src/BATTLE/BATTLE.PRG/40564.h"
#include "src/BATTLE/BATTLE.PRG/44F14.h"
#include "src/BATTLE/BATTLE.PRG/49268.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/battleUnk.h"
#include "src/BATTLE/BATTLE.PRG/entity.h"
#include "src/BATTLE/BATTLE.PRG/objectData.h"
#include "scratch.h"

// Thematically this module appears to be part of BATTLE.PRG and may have been
// linked into MAINMENU.PRG by accident.

static UNUSED int _;

void func_800F9A24(int arg0)
{
    func_800F9A78(arg0);
    func_800F9CB0();

    vs_battle_shpModels[1]->unk0.weaponDrawn = 1;

    vs_battle_setActorAnimation(1, 1, 0, 0);
}

void func_800F9A78(int arg0)
{
    vs_ObjectData sp10;
    vs_ShpModel* temp_s0;
    vs_ShpModel* temp_s2;
    int i;
    vs_ShpModel* temp_s3;
    void* temp_v0;

    temp_s2 = vs_battle_shpModels[arg0];
    temp_s3 = vs_main_allocHeap(sizeof(vs_ShpModel));
    sp10.dataType = objectDataParseShp;
    sp10.index = 1;
    sp10.fileId = temp_s2->unk6E6;
    sp10.dataAddr = arg0;
    sp10.unk4 = temp_s3;
    sp10.param.actorSlot = actorSlotNone;
    sp10.variant = temp_s2->unk0.unk10;
    sp10.material = 0;

    vs_battle_populateDataSlot(&sp10);

    if (temp_s2->unk17FD >= 2) {
        temp_s0 = vs_battle_shpModels[temp_s2->unk17FD];
        temp_v0 = vs_main_allocHeap(sizeof(vs_ShpModel));
        sp10.dataType = objectDataParseShp;
        sp10.index = 16;
        sp10.fileId = temp_s0->unk6E6;
        sp10.dataAddr = temp_s2->unk17FD;
        sp10.unk4 = temp_v0;
        sp10.param.actorSlot = 1;
        sp10.unk11 = 0xFC;
        sp10.variant = temp_s2->unk0.unk10;
        sp10.material = 0;

        vs_battle_populateDataSlot(&sp10);
    }

    for (i = 0; i < 2; ++i) {
        vs_WepModel* temp_s0 = vs_battle_wepModels[(temp_s2->unk0.unkF * 2) + i];
        if (temp_s0 != 0) {
            temp_v0 = vs_main_allocHeap(sizeof *temp_s0);
            sp10.dataType = objectDataParseWep;
            sp10.index = i + 2;
            sp10.fileId = temp_s0->modelId;
            sp10.dataAddr = arg0 * 2 + i;
            sp10.unk4 = temp_v0;
            sp10.param.actorSlot = 1;
            sp10.unk11 = temp_s0->unkC;
            sp10.material = temp_s0->material;
            vs_battle_populateDataSlot(&sp10);
        }
    }

    while (vs_battle_processObjectDataQueue() != 0)
        ;

    temp_s3->unk5D4 = temp_s2->unk5D4;

    if (temp_s2->unk0.unkF == 0) {
        temp_s3->unk5D8 = vs_main_allocHeap(0x7800);

        func_8009C378(temp_s3->unk5D8, temp_s2->unk5D8);
    } else {
        temp_s3->unk5D8 = temp_s2->unk5D8;
    }

    temp_s3->unk5B1 = temp_s2->unk5B1;
    temp_s3->unk5B4 = temp_s2->unk5B4;
    temp_s3->unk5B5 = temp_s2->unk5B5;
}

void func_800F9CB0(void)
{
    CVECTOR sp10;
    int new_var;
    EdgeHighlight sp18;
    vs_ShpModel* temp_s0;
    int i;

    temp_s0 = vs_battle_shpModels[1];

    for (i = 0; i < 2; ++i) {
        if (vs_battle_wepModels[2 + i] != NULL) {
            vs_battle_wepModels[2 + i]->unk8_4 = 1;
        }
    }

    func_8009D468(1);

    temp_s0->unk0.position.vx = 0;
    temp_s0->unk0.position.vy = 0;
    temp_s0->unk0.position.vz = 0;
    temp_s0->unk5B0_4 = 0;
    temp_s0->unk0.disabled = 0;
    temp_s0->unk0.unk9_7 = 0;
    sp10.r = -1;
    sp10.g = -1;
    sp10.b = -1;

    sp18.x = 2;
    sp18.y = 254;
    sp18.z = 2;
    sp18.otDepth = 16;

    if (vs_battle_shpModels[16] == NULL) {
        vs_battle_setActorEdgeHighlight(1, 1, &sp18, &sp10);
    } else {
        vs_battle_shpModels[16]->unk0.disabled = 0;
    }

    sp10.r = 0;
    sp10.g = 0;
    sp10.b = 0;

    func_800A0768(1, &sp10);
    setActorLightColor(1, NULL);

    temp_s0->unk648_16 = 0;
}

void func_800F9E0C(void)
{
    void* sp10[2];
    void* temp_s1;

    temp_s1 = vs_battle_shpModels[1];
    sp10[0] = vs_battle_wepModels[2];
    sp10[1] = vs_battle_wepModels[3];

    func_8009CFB0(1);
    vs_main_freeHeap(temp_s1);

    temp_s1 = vs_battle_shpModels[16];

    if (temp_s1 != NULL) {
        func_8009CFB0(0x10);
        vs_main_freeHeap(temp_s1);
    }

    if (sp10[0] != NULL) {
        vs_main_freeHeap(sp10[0]);
    }

    if (sp10[1] != NULL) {
        vs_main_freeHeap(sp10[1]);
    }
}

int func_800F9EB8(MATRIX* arg0)
{
    int _[2];
    int i;
    vs_ShpModel* temp_s1;
    temp_s1 = vs_battle_shpModels[1];

    if (temp_s1 == NULL) {
        return -1;
    }

    if (temp_s1->unk0.nBones == 0) {
        return -1;
    }

    if (temp_s1->unk0.disabled) {
        return -1;
    }

    func_800AECA0(arg0);

    temp_s1->unk5B2 = ((int)(vs_gametime_vblanksPerFrame
                             + (((u_int)vs_gametime_vblanksPerFrame) >> 0x1F)))
                   >> 1;

    if (temp_s1->unk0.animated) {
        func_800AB4F0(temp_s1);
        func_800AF6E8(temp_s1);
    } else {
        func_800AEAE8(temp_s1);
    }

    func_800B28A8(temp_s1, arg0, 0);

    if (temp_s1->unk17FD > 1) {
        func_800AB4F0(vs_battle_shpModels[16]);
    }

    if (temp_s1->unk17FD != 0) {
        vs_Scratch* p = VS_SCRATCH;
        p->depthOt += temp_s1->unk6F4.otDepth + 0x30;

        applyVector(&temp_s1->unk0.position, temp_s1->unk6F4.x, temp_s1->unk6F4.y,
            temp_s1->unk6F4.z, +=);

        func_800B002C(temp_s1, temp_s1->unk17FD);
        func_800B28A8(temp_s1, arg0, temp_s1->unk17FD);

        p = VS_SCRATCH;
        p->depthOt -= temp_s1->unk6F4.otDepth + 0x30;

        applyVector(&temp_s1->unk0.position, temp_s1->unk6F4.x, temp_s1->unk6F4.y,
            temp_s1->unk6F4.z, -=);
    }

    if (temp_s1->unk0.unk9_4) {
        return -2;
    }

    for (i = 0; i < 2; ++i) {
        int v = i + 2;
        vs_WepModel* temp_a0 = vs_battle_wepModels[v];

        if ((temp_a0 != 0) && temp_a0->unk8_4) {
            MATRIX* bone = &temp_s1->bones[temp_a0->unkD];

            bone->t[0] -= temp_s1->unk6F4.x;
            bone->t[1] -= temp_s1->unk6F4.y;
            bone->t[2] -= temp_s1->unk6F4.z;

            func_800B217C(temp_a0, bone);

            bone->t[0] += temp_s1->unk6F4.x;
            bone->t[1] += temp_s1->unk6F4.y;
            bone->t[2] += temp_s1->unk6F4.z;
        }
    }

    return 0;
}

int vs_mainMenu_getTileActorOffset(u_int arg0, u_int arg1, int* arg2)
{
    int i;
    int var_t2 = 0;
    int ret = 0;
    Cube** var_t0 = vs_battle_cubes;

    for (i = 0; i < 16; ++i) {
        Cube* temp_v1 = var_t0[i];
        if ((var_t0[i] != 0)
            && ((((!var_t0[i]->unk0.disabled) && (!temp_v1->unk0.unk9_0))
                    && (temp_v1->unk0.unk1A == 0))
                && (temp_v1->unk0.currentTile.x == arg0))
            && (temp_v1->unk0.currentTile.z == arg1)) {
            if (temp_v1->cubeState.magnetState == 2) {
                ret = 1;
            } else {
                var_t2 -= 0x80;
            }
        }
    }

    *arg2 = var_t2;
    return ret;
}

static UNUSED int func_800FA238(u_int arg0, u_int arg1, int arg2)
{
    int i;
    Cube** var_t0 = vs_battle_cubes;
    int new_var = arg2 + 0x80;

    for (i = 0; i < 16; ++i) {
        Cube* temp_v1 = var_t0[i];

        if (var_t0[i] && !var_t0[i]->unk0.disabled && !temp_v1->unk0.unk9_0
            && (temp_v1->unk0.currentTile.x == arg0)
            && (temp_v1->unk0.currentTile.z == arg1)
            && (temp_v1->unk0.position.vy >= arg2)
            && (new_var >= temp_v1->unk0.position.vy)) {
            return 1;
        }
    }

    return 0;
}

void func_800FA2CC(void)
{
    u_short* sp10;
    int i;
    int i_2;
    vs_ShpModel* temp_s1;

    temp_s1 = vs_battle_shpModels[0];

    for (i = 0; i < 2; ++i) {
        vs_WepModel* var_a0 = vs_battle_wepModels[i];

        if (var_a0 != 0) {
            if (temp_s1->unk0.weaponDrawn) {
                var_a0->unk11 = 0x40;
                var_a0->unk8_4 = 1;
            } else {
                var_a0->unk11 = 0;
            }
        }
    }

    func_8009E634(temp_s1);

    i_2 = 1;

    if (temp_s1->unk0.weaponDrawn) {
        i_2 = 101;
    }

    temp_s1->animationId = i_2;
    temp_s1->unk5AC_20 = 0;
    temp_s1->unk187C = func_800AD494(temp_s1, i_2, &sp10);
    temp_s1->unk6E3 = D_800F49DC;
    temp_s1->unk5BC = *sp10;

    func_800AD008(temp_s1, &temp_s1->unkC54);
    func_800AFA28(temp_s1, &temp_s1->unkC54, 1);
    vs_main_memcpy(&temp_s1->unk704, &temp_s1->unkC54, sizeof temp_s1->unk704);

    temp_s1->unkC54.unk540 = 0;
    temp_s1->unk6E0 = 0;
    temp_s1->unk5CD = 0;
    temp_s1->unk5CC = 0;
}

void func_800FA3FC(int arg0)
{
    vs_ObjectData sp10;

    func_8009CC20(0, 0);

    sp10.dataType = objectDataLoadSeq;
    sp10.index = 0;
    sp10.fileId = arg0;
    sp10.param.seqType = seqTypeActor;

    vs_battle_populateDataSlot(&sp10);
}

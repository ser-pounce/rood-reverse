#include "common.h"
#include "6E4CCPrivate.h"
#include "74088Private.h"
#include "7DDDCPrivate.h"
#include "7EE98Private.h"
#include "146CPrivate.h"
#include "38C1CPrivate.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/memory.h"
#include "tilePosition.h"
#include <abs.h>

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void func_800E5EC0(int, int, int);

static int (*behaviors[])(func_800E78F4_t*) = {
    standardBehavior,
    closeRangeBehavior,
    seekAllyBehavior,
    followBehavior,
    leadBehavior,
    takeCoverBehavior,
    patrolBehavior,
    looseFollowBehavior,
    followPlayerBehavior,
    NULL,
};

static u_int detectionFovs[] = { 360, 190, 85, 40 };

static u_int climbHeights[] = { 0, 130, 258, 514 };

static u_char trackingSpeeds[] = { 0, 4, 8, 16 };

int func_800E5568(vs_Range* arg0)
{
    int (*fn)(int);
    int mask;
    int r;
    int v;

    mask = 1 << arg0->shape;
    if (mask & 0x16) {
        r = arg0->z;
        fn = rcos;
    } else if (mask & 0x8) {
        r = arg0->y;
        fn = rcos;
    } else {
        r = arg0->y;
        fn = rsin;
    }
    v = fn(arg0->angle << 7);
    return ((r << 5) * ABS(v)) >> 12;
}

int func_800E5600(func_800E78F4_t* arg0, int actionId, u_int arg2)
{
    vs_Action* action = &vs_main_actions[actionId];
    int r = 0;
    int v;

    if (action->flagsE.unk13 << 0x1D) {
        r = action->aoe.y << 5;
    } else if (action->flagsE.unk7 << 0x17) {
        v = func_800E5568(&action->aoe);
        if (v < arg2) {
            r = v;
        }
    }
    return r;
}

int func_800E5698(func_800E78F4_t* arg0, int actionId)
{
    vs_Action* action = &vs_main_actions[actionId];
    vs_Range* range;
    u_int v;

    if (action->range.x == 0xFF) {
        range = &arg0->unk5C->currentRange;
    } else {
        range = &action->range;
    }
    v = func_800E5568(range);
    if (v > 0x20) {
        v -= 0x20;
    }
    return v * v;
}

void func_800E5710(func_800E78F4_t* arg0)
{
    int row;
    int column;

    if (!arg0->unk88) {
        arg0->unk17 = 1;
        return;
    }

    for (row = 0; row < 6; ++row) {
        for (column = 0; column < 4; ++column) {
            int id = arg0->unk5C->limbActions[row][column].actionId;
            vs_Action* action = &vs_main_actions[id];
            func_800DD604_t* entry = &arg0->unk230[row][column];
            int mask = 1 << action->unk2_4;

            entry->unk4 = func_800E5698(arg0, id);
            entry->unk0_8 = func_800E5600(arg0, id, SquareRoot0(entry->unk4));
            entry->unk0_5 = entry->unk4 > 0x51000 && !action->flagsE.unk13;

            if (mask & 0x4198) {
                entry->unk0_1 = 1;
            }

            if (mask & 0x154) {
                entry->unk0_2 = 1;
            }

            if (mask & 0xA) {
                entry->unk0_3 = 1;
            } else if (mask & 0x40A0) {
                entry->unk0_3 = 2;
            } else if (mask & 0x1954) {
                entry->unk0_3 = 3;
            }

            entry->unk0_6 = D_800F58BC->unkA && action->type != actionTypeSpell
                         && action->type != actionTypeBreakArt && (mask & 0x4000) != 0;

            if (action->type == actionTypeSpell && arg0->unk17 < action->cost) {
                arg0->unk17 = action->cost;
            }
        }
    }
}

void func_800E5998(void)
{
    vs_Actor* actor = vs_battle_actors[0]->nextCombatant;

    while (actor != NULL) {
        if (D_800F5878[actor->slot]->leaderActorSlot == actorNone) {
            vs_Actor* other = vs_battle_actors[0]->nextCombatant;

            while (other != NULL) {
                if (other->aiSpawnSettings.groupMemberId
                    == actor->aiSpawnSettings.groupLeaderId) {
                    break;
                }
                other = other->nextCombatant;
            }
            if (other != NULL) {
                D_800F5878[actor->slot]->leaderActorSlot = other->slot;
            }
        }
        actor = actor->nextCombatant;
    }
}

void func_800E5A74(int* arg0, ActorAiSpawnSettings* arg1)
{
    *arg0 = ((u_short)(arg1->traitOverride & 0xFFE) << 20) | (*arg0 & 0x1FFFFF);
}

void func_800E5A9C(func_800E78F4_t* arg0, ActorAiTraits* arg1)
{
    static const u_char patrolPersistence[] = { 9, 7 };
    vs_Actor* actor = arg0->unk54;
    u_int range = detectionRanges[arg1->detectionRange];
    u_int step;
    int mode;

    arg0->detectionRange = range;

    if (range >= 1536 * 1536) {
        range = 1536 * 1536;
    }

    arg0->trackingRange = range;
    arg0->detectionFov = detectionFovs[arg1->detectionFov];
    arg0->detectionFovCos = rcos(arg0->detectionFov / 2 * ONE / 360);
    arg0->ignoresLineOfSight = arg1->ignoresLineOfSight;
    arg0->usesRegionRoutes = arg1->usesRegionRoutes;
    arg0->searchesForLostTarget = arg1->searchesForLostTarget;
    arg0->usesLongRangeAnchors = 0;

    if (D_800F58C0) {
        int i;

        for (i = 0; i < 8; ++i) {
            if (longRangeAnchors->markers[i].active) {
                break;
            }
        }

        if (i != 8) {
            arg0->usesLongRangeAnchors = arg1->usesLongRangeAnchors;
        }
    }

    arg0->jumpDistance = arg1->jumpLevel + 1;
    arg0->climbHeight = climbHeights[arg1->climbLevel];
    step = arg0->unk94 > 128 ? 32 : 128;

    arg0->trackingTurnStep = step * trackingSpeeds[arg1->trackingSpeed] / 16;
    arg0->unk23 = 1;
    arg0->acquiresAllyAggro = arg1->acquiresAllyAggro;
    arg0->dropsAggroOnTargetLost = arg1->dropsAggroOnTargetLost;
    arg0->allegiance = arg1->allegiance;
    arg0->retreatCondition = arg1->retreatCondition;
    arg0->trapAwareness = arg1->trapAwareness;
    arg0->acquiresTemporaryAggro = arg1->acquiresTemporaryAggro;
    arg0->moveTime = wanderTimings[arg1->wanderPattern].moveTime;
    arg0->restTime = wanderTimings[arg1->wanderPattern].restTime;
    arg0->wanderPersistence = wanderTimings[arg1->wanderPattern].wanderPersistence;
    arg0->charmable = arg1->charmable;
    arg0->acquiresPermanentAggro = arg1->acquiresPermanentAggro;

    if (!(arg0->unk15E & 0xC0)) {
        arg0->trapAvoidanceMask = trapAvoidanceMasks[arg0->trapAwareness];
    }

    arg0->turnsToRetreat = arg1->turnsToRetreat;
    mode = actor->aiSpawnSettings.forcedActions;
    arg0->forceMagic = mode >> 1;
    arg0->forceAttack = mode & 1;
    arg0->patrolPersistence = patrolPersistence[actor->aiSpawnSettings.erraticPatrol];
    arg0->patrolRoute = actor->aiSpawnSettings.patrolRoute;
    arg0->wanderRadius = actor->aiSpawnSettings.wanderRadius;
    arg0->homeTile.x = actor->aiSpawnSettings.homeTileX;
    arg0->homeTile.z = actor->aiSpawnSettings.homeTileZ;

    if (actor->actorTypeId == 172 || actor->actorTypeId == 173) {
        arg0->behavior = func_800E7F8C;
        arg0->unk19 = 1;
        func_800E7660(arg0);
    } else {
        arg0->behavior = behaviors[actor->aiSpawnSettings.behavior];
    }

    arg0->leaderActorSlot = actorNone;
    func_800E5998();
    func_800E5710(arg0);
}

void func_800E5EC0(int arg0, int arg1, int arg2)
{
    D_800F16EC_t* step;
    int i;
    int value = arg2 & 0x3FF;

    D_800F58D0[arg1][arg0] = (D_800F58D0[arg1][arg0] & 0xFC00) | value | 0x2000;

    for (i = 0, step = D_800F16EC; i < 4; ++i, step += 2) {
        u_int x = arg0 + step->dx;
        u_int z = arg1 + step->dz;

        if (x < 32 && z < 32 && (D_800F58B8[z][x] & 0x20)
            && !(D_800F58D0[z][x] & 0x2000)) {
            func_800E5EC0(x, z, arg2);
        }
    }
}

int func_800E5FDC(int arg0, int arg1)
{
    int i;
    u_int x;
    u_int z;

    for (i = 0; i < 4; i++) {
        x = arg0 + D_800F16EC[i * 2].dx;
        z = arg1 + D_800F16EC[i * 2].dz;
        if (x < 32 && z < 32 && !(D_800F58B8[z][x] & 0x70)) {
            return getTerrainHeight(x << 7 | 0x40, z << 7 | 0x40) >> 6;
        }
    }
    return -1;
}

void func_800E6098(void)
{
    int x;
    int z;

    for (z = 0; z < 32; ++z) {
        for (x = 0; x < 32; ++x) {
            if ((D_800F58B8[z][x] & 0x20) && !(D_800F58D0[z][x] & 0x2000)) {
                int r = func_800E5FDC(x, z);
                if (r >= 0) {
                    func_800E5EC0(x, z, r);
                }
            }
        }
    }
}

void func_800E6158(void) { func_800E6F9C(); }

int func_800E6178(vs_Actor* actor, short arg1)
{
    func_800E78F4_t* state;
    vs_ShpModel* model;
    vs_ActorStats* stats;
    int actorSlot = actor->slot;
    ActorAiTraits traits;
    int isOverridden;
    u_int radius;
    SVECTOR result;

    if (actor->role & (actorRoleAshley | actorRoleEngagedEnemy | actorRoleModelOnly)) {
        D_800F590C |= 1 << actorSlot;
    }

    if (actor->modelType == actorModelCube) {
        Cube* object = (Cube*)actor->entity;

        if (object->cubeState.cubeType == cubePush
            || object->cubeState.cubeType == cubeCarry) {
            int i;

            for (i = 0; i < 4; ++i) {
                if (D_800F58BC->unk28[i] == NULL) {
                    D_800F58BC->unk28[i] = actor;
                    break;
                }
            }
        }
    }

    if (!(actor->role & (actorRoleAshley | actorRoleEngagedEnemy))) {
        return 0;
    }

    state = vs_main_allocHeap(sizeof *state);
    D_800F5878[actorSlot] = state;
    func_800E4288(state, sizeof *state);
    state->unk88 = actorSlot;
    state->unk54 = actor;
    model = (vs_ShpModel*)actor->entity;
    state->unk58 = model;
    state->unk5C = actor->stats;
    getActorPoint(state->unk88, 250, &result, 0);
    state->unk82 = result.vy - model->unk0.position.vy;
    radius = model->unk63C;

    if (!actorSlot) {
        state->unk92 = 40;
    } else if (radius < 63) {
        state->unk92 = radius;
    } else {
        state->unk92 = 62;
    }

    if (radius > 128) {
        state->fullTurnStep = 32;
        state->unk94 = radius;
    } else {
        radius = state->unk92;
        state->fullTurnStep = 128;
        state->unk94 = radius;
    }

    state->unk60 = &model->unk0.position;
    state->unk64 = &model->unk0.currentTile;
    state->unk89 = 0;
    state->unk8A = 0;
    state->patrolDirection = 1;
    state->unk2A = findBoneIndex(actorSlot, 2, 3) >= 0;
    stats = actor->stats;
    state->unk224 = stats->walkType;
    state->unk225 = stats->runType;
    state->unk226 = stats->walkSpeed;
    state->unk227 = stats->runSpeed;

    if (state->unk224 & 8) {
        state->unkB4 = state->unk226 * 128;
    } else if (state->unk225 & 8) {
        state->unkB4 = state->unk227 * 128;
    }

    func_800E6828(state);
    state->unkB3 = MAX(state->unk226, state->unk227);
    isOverridden = actor->aiSpawnSettings.traitOverride & 1;
    traits = actor->aiTraits;

    if (isOverridden) {
        func_800E5A74((int*)&traits, &actor->aiSpawnSettings);
    }

    func_800E5A9C(state, &traits);
    func_800E7370(state);

    if (state->detectionRange < (state->unkB4 - 64) * (state->unkB4 - 64)) {
        state->unkB4 = SquareRoot0(state->detectionRange) - 64;
    }

    state->unkBC = -256;
    state->unkBE = -128;
    state->unkB8 = model->menuCameraHeightOffset;
    state->unk34 = *state->unk64;
    state->unk110 = *state->unk64;
    state->unk194 = -1;
    state->unk9C = -1;
    state->unk184 = state->unk60->vy * ONE;

    if (actorSlot) {
        if ((state->unk15E & 0x30) && (state->unk15E & 0xC6)
            && (D_800F58B8[model->unk0.currentTile.z][model->unk0.currentTile.x] & 0x10)
            && !(model->unk0.unkA_5 << 21)) {
            state->unk170 = model->unk0.currentTile;
            func_800DEEFC(state, 12);
        } else if ((arg1 < 0) || ((arg1 << 26) >= 0)) {
            if (actor->initialPose) {
                func_800DEEFC(state, 1);
                state->unk12D = 1;
            }
        }
    }

    actor->command = actorCommandNone;
    actor->readyIndicatorRequest = actorReadyIndicatorNone;
    actor->sfxRequest = 0;
    state->unk124 = actor->command;
    state->unk38 = (vs_TilePosition) { -1, -1, -1, -1 };
    state->unk42 = arg1;
    restoreAiState();

    if (state->unk88) {
        while (func_800DEC88(NULL)) { }
    }

    return (arg1 >= 0) && ((arg1 << 26) < 0);
}

VS_HIDDEN(func_800E5998);
VS_HIDDEN(func_800E6158);
VS_HIDDEN(func_800E6178);
VS_HIDDEN(func_800E6098);

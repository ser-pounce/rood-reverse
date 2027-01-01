#include "common.h"
#include "30DB0.h"
#include "6E4CCPrivate.h"
#include "146C.h"
#include "4DEA8.h"
#include "7DDDCPrivate.h"
#include "battleUnk.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/overlay.h"
#include "build/src/include/lbas.h"
#include "scratch.h"
#include "tilePosition.h"
#include <abs.h>
#include <rand.h>

void (*D_800F16BC[])(void) = {
    func_800E65DC,
    func_800E50C8,
    func_800E5100,
    func_800D8EF4,
    func_800DAED0,
    func_800DC0D0,
    func_800E5110,
    func_800D9538,
    NULL,
};

signed char D_800F16E0[3][4] = {
    { 1, 0, 7, 0 },
    { 2, -1, 6, 0 },
    { 3, 4, 5, 0 },
};

D_800F16EC_t D_800F16EC[8] = {
    { 0, 0, -1, 0 },
    { -1, 0, -1, 0 },
    { -1, 0, 0, 0 },
    { -1, 0, 1, 0 },
    { 0, 0, 1, 0 },
    { 1, 0, 1, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, -1, 0 },
};

int D_800F16F4 = 490;

func_800E78F4_t* D_800F5878[16];
u_short (*D_800F58B8)[32];
D_800F58BC_t* D_800F58BC;
u_int* D_800F58C0;
int D_800F58C4;
TileMarkerList* longRangeAnchors;
u_char* D_800F58CC;
u_short (*D_800F58D0)[32];
int D_800F58D4;
TileMarkerList* patrolRoutes;
static UNUSED int D_800F58DC;

static inline int historyRepeats(func_800E78F4_t* state)
{
    return state->unk70[0] == state->unk70[4] && state->unk70[1] == state->unk70[5]
        && state->unk70[2] == state->unk70[6] && state->unk70[3] == state->unk70[7]
        && state->unk78[0] == state->unk78[4] && state->unk78[1] == state->unk78[5]
        && state->unk78[2] == state->unk78[6] && state->unk78[3] == state->unk78[7];
}

static inline int historyStalled(func_800E78F4_t* state)
{
    return state->unk81 == 255 ? historyRepeats(state) : 0;
}

u_int func_800D8400(func_800E78F4_t* arg0, int arg1, int arg2, int arg3)
{
    vs_TileWord pos;
    vs_TilePosition source;
    u_int directions;
    int count;
    int i;
    int result;

    if (arg0->unk7 != 0) {
        return 0;
    }

    source = arg0->unk34;
    pos.fields.extra = 1;

    if (arg1 == arg2) {
        directions = arg3;
        count = 1;
    } else {
        u_int quadrant = (u_int)(arg3 & 0xFFF) >> 10;

        arg3 = (arg3 & 0x3FF) >= 0x201U ? ((quadrant + 1) & 3) * 2 : quadrant * 2;
        directions = (arg3 == arg1 ? arg2 << 16 : arg1 << 16) | arg3;
        count = 2;
    }

    for (i = 0; i < count; ++i) {
        arg3 = (directions >> (i * 16)) & 0xFFFF;
        pos.fields.x = source.x + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[arg3].dx;
        pos.fields.z = source.z + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[arg3].dz;

        result = func_800D96C8(arg0, source, pos.fields, arg3);

        if (result > 0) {
            result = func_800D954C(arg0, pos.fields);
            if (result >= 0) {
                if (result != 0) {
                    pos.fields.surface = 0;
                    return pos.value;
                }
                return 0;
            }
        } else if (result >= 0) {
            pos.value = func_800DB93C(arg0, pos.fields, arg3, source);
            if (pos.fields.extra == 1) {
                pos.fields.surface = 0;
                return pos.value;
            }
            if (pos.fields.extra == 0) {
                continue;
            }
        }
        goto fail;
    }

    return 0;

fail:
    pos.fields.extra = 2;
    pos.fields.surface = 0;
    return pos.value;
}

int func_800D85D8(func_800E78F4_t* arg0)
{
    int i;
    int changed = 0;
    u_char status;
    vs_Actor* actor;

    for (i = 0; i < arg0->unk470; ++i) {
        func_800DCAA0_t* entry = arg0->unk430[i];

        if (entry->unkC_19 && entry->unk4_13 <= D_800F58BC->unk18
            && (!func_800E4CF4(arg0, entry, entry->unkC_0)
                || !func_800E4DF8(arg0, entry->unk4_0, entry->unk4_3))) {
            entry->unkC_19 = 0;
        }
    }

    if (arg0->unk470 > 0 && !arg0->unk430[0]->unkC_19) {
        changed = 1;

        for (i = 1; i < arg0->unk470; ++i) {
            func_800DCAA0_t* entry = arg0->unk430[i];

            if (entry->unkC_19) {
                arg0->unk430[0] = entry;
                func_800D9DD8(arg0);
                goto done;
            }
        }

        arg0->unk470 = 0;
    }

done:
    if (!arg0->unk470) {
        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            if (arg0->relations[actor->slot].attitude == attitudeHostile) {
                break;
            }
        }

        status = actor == NULL ? 3 : 2;
    } else {
        status = D_800F58BC->unk18 + 30 < arg0->unk430[0]->unk4_13;
    }

    arg0->unk131 = status;
    return changed;
}

static inline int checkExtent(
    SVECTOR* from, SVECTOR* to, func_800E78F4_t* state, int actorSlot)
{
    func_800E78F4_t* other = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot];
    int extent = other != NULL ? other->unkB8 : 128;

    return func_800E44E8(from, to, extent, state->unkB8);
}

static inline int checkHeight(
    SVECTOR* from, SVECTOR* to, func_800E78F4_t* state, int actorSlot)
{
    func_800E78F4_t* other = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot];
    int height = other != NULL ? ABS(other->unk82) : 64;

    return func_800E44E8(from, to, height, ABS(state->unk82));
}

void func_800D87E8(func_800E78F4_t* arg0, int actorSlot)
{
    int height;
    ActorRelation relation;
    ActorRelation final;
    EntityBase* object;
    func_800E78F4_t* other;
    vs_Actor* actor;
    int owner;
    int blocked;
    int heading;
    int x;
    int z;
    u_int radius;
    u_int targetDistance;

    if (D_800F5878[actorSlot] != NULL) {
        vs_ShpModel* target = vs_battle_shpModels[actorSlot];

        if ((target->unk0.unkA_3 << 19) && (target->unk0.position.vy > arg0->unk4C.vy)) {
            height = -D_800F5878[actorSlot]->unkB8;
        } else {
            height = D_800F5878[actorSlot]->unk82;
        }
    } else {
        height = -64;
    }

    arg0->unk1E4[actorSlot] = func_800E4624(&arg0->unk4C,
        &vs_battle_actors[actorSlot]->entity->position, arg0->unk82, height);

    if (vs_battle_cubes[actorSlot]
        || ((object = vs_battle_actors[actorSlot]->entity),
            ((object->currentTile.x == arg0->unk34.x)
                && (object->currentTile.z == arg0->unk34.z)))
        || ((object->unkA_3 << 19)
            && ((object->lastTouchedTile.x == arg0->unk34.x)
                && (object->lastTouchedTile.z == arg0->unk34.z)))) {
        arg0->relations[actorSlot].unk0_2 = 1;
        arg0->relations[actorSlot].unk0_30 = 1;
    } else {
        if (++arg0->unk12B & 1) {
            arg0->relations[actorSlot].unk0_30 =
                !checkExtent(&object->position, &arg0->unk4C, arg0, actorSlot);
        } else {
            arg0->relations[actorSlot].unk0_2 =
                !checkHeight(&object->position, &arg0->unk4C, arg0, actorSlot);
        }

        if (arg0->relations[actorSlot].unk0_2) {
            arg0->relations[actorSlot].unk0_30 = 1;
        }
    }

    arg0->relations[actorSlot].unk0_3 =
        func_800E437C(&arg0->unk4C, &vs_battle_actors[actorSlot]->entity->position,
            arg0->unk58->unk0.facing + arg0->unk58->unk0.unk14, arg0->unk1E4[actorSlot])
        >= arg0->detectionFovCos;

    memcpy(&relation, &arg0->relations[actorSlot], sizeof relation);

    if (arg0->unk88 == actorSlot) {
        relation.detected = 1;
        relation.tracked = 1;
        relation.unk0_1 = 0;
    } else {
        relation.detected = (arg0->unk1E4[actorSlot] <= arg0->detectionRange)
                         && relation.unk0_3 && actorSlot != arg0->unk88
                         && (arg0->ignoresLineOfSight || relation.unk0_30);

        if (relation.unk0_15) {
            --relation.unk0_15;
            relation.detected = 1;
        }

        relation.unk0_1 = !relation.detected && arg0->relations[actorSlot].detected;
        relation.tracked =
            relation.detected
            || ((arg0->unk1E4[actorSlot] < arg0->trackingRange) && relation.unk0_30);
    }

    if ((*VS_SCRATCH_AT(
            u_short(**)[32], 0x3C0))[vs_battle_actors[actorSlot]->entity->currentTile.z]
                                    [vs_battle_actors[actorSlot]->entity->currentTile.x]
        & 0x2000) {
        relation.unk0_31 = 1;
    } else {
        relation.unk0_31 = relation.detected;
    }

    memcpy(&arg0->relations[actorSlot], &relation, sizeof relation);
    blocked = 0;
    radius = 63;

    x = arg0->unk58->unk0.position.vx;
    z = arg0->unk58->unk0.position.vz;

    owner = arg0->unk88;
    targetDistance = arg0->unk1E4[actorSlot];
    heading = ratan2(vs_battle_actors[actorSlot]->entity->position.vx - x,
        vs_battle_actors[actorSlot]->entity->position.vz - z);
    other = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot];

    if (other != NULL) {
        radius = other->unk92;
    }

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        int candidate = actor->slot;
        int angle;
        int distance;

        if (candidate == owner || candidate == actorSlot
            || (arg0->unk1E4[candidate] > targetDistance)) {
            continue;
        }

        angle = ratan2(vs_battle_shpModels[candidate]->unk0.position.vx - x,
                    vs_battle_shpModels[candidate]->unk0.position.vz - z)
              - heading;

        if (rcos(angle) < 0) {
            continue;
        }

        distance = (SquareRoot0(arg0->unk1E4[candidate]) * rsin(angle)) >> 12;
        distance = ABS(distance);

        if (distance < radius) {
            blocked = 1;
            break;
        }
    }

    arg0->relations[actorSlot].unk0_27 = blocked;

    if (arg0->unk88 == actorSlot
        || VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot] == NULL) {
        return;
    }

    final = arg0->relations[actorSlot];

    if (final.unk0_20) {
        --final.unk0_20;

        if (!final.unk0_20) {
            final.attitude = final.unk0_28;
        }
    }

    if (arg0->dropsAggroOnTargetLost && final.attitude == attitudeHostile) {
        if (final.detected) {
            final.undetectedTime = 0;
        } else {
            ++final.undetectedTime;

            if (final.undetectedTime >= 121) {
                final.attitude = attitudeNeutral;
            }
        }
    }

    arg0->relations[actorSlot] = final;
}

void func_800D8EF4(void)
{
    vs_Actor* actor;

    D_800F58E0 = 0;
    D_800F58BC->unk24 = 0;

    if (D_800F58BC->unk18 < 65534) {
        ++D_800F58BC->unk18;
    }

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        int flags = actor->commandState;
        func_800E78F4_t* state;
        vs_ShpModel* object;
        vs_Actor* other;
        int actorSlot;
        int i;
        int arg;
        int alert;
        int current;
        int max;
        u_int x;
        u_int z;

        actor->sfxRequest = 0;
        actorSlot = actor->slot;
        state = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot];
        state->unk1D[0] = 0;
        object = state->unk58;
        state->unk90 = actor->stats->cooldown;

        if (flags & commandStateDormant) {
            func_800D82CC(state);
            func_800D821C(state);
            func_800DBF00(state);
            state->unk14[0] = 1;
            continue;
        }

        func_800D8280(state);
        func_800E4358(state);

        if (flags & commandStatePending) {
            state->unk14[0] = 1;
            continue;
        }

        func_800DBFE4(state);

        if ((flags & commandStateExecuting) || (state->unk18C != 0)
            || (object->unk0.unkA_0 | object->unk0.unkA_3 | object->unk5AC_15)
            || (actorSlot == 0)) {
            state->unk14[0] = 1;
            continue;
        }

        if (object->unk0.unkB_7) {
            state->unk1D[0] = 1;
            do {
            } while (0);
            func_800D87E8(state, 0);
            state->unk14[0] = 1;
            continue;
        }

        arg = func_800E45B4();

        if (D_800F16F4 < arg) {
            func_800E48F8(state);
            state->unk14[0] = 1;
            continue;
        }

        *VS_SCRATCH_AT(int*, 0x3FC) = arg;

        if (state->unk18 != 0) {
            if ((state->unk12A != 0) && (state->unk138 == 6)) {
            idle:
                func_800E48F8(state);
                state->unk14[0] = 1;
                continue;
            }

            state->unk18 = 0;
        }

        if (state->unk19A != 0) {
            --state->unk19A;
            func_800E2CCC(state);
            func_800D87E8(state, 0);
            state->unk1D[0] = 1;

            if (state->unk46 >= 2) {
                --state->unk46;
            }

            goto idle;
        }

        state->unk14[0] = 0;

        if ((state->unk64->x == state->unk34.x) && (state->unk64->z == state->unk34.z)) {
            if ((state->unk46 != 0) && (--state->unk46 == 0)) {
                state->unk38 = *state->unk64;
                state->unkFB = 16;
                state->unk1C = 1;
                state->unk45 = 40;
            }

            if ((state->unk45 != 0) && (--state->unk45 == 0)) {
                if (++state->unkFA >= 5) {
                    state->unkFA = 1;
                }

                state->unk45 = 40;
            }

            state->unk8 = 1;
        } else {
            state->unk46 = 2700;
            state->unk8 = 0;

            if (state->unk1C != 0) {
                func_800E4CE8(state);
                state->unk1C = 0;
            }
        }

        if ((state->unk124 != actorCommandStop) && (actor->command != actorCommandStop)
            && (state->unk124 != actor->command)) {
            func_800E48A8(state, 1, 64);
        }

        state->unk124 = actor->command;
        state->unk34 = state->unk58->unk0.currentTile;
        x = ((u_int*)state->unk60)[0];
        z = ((u_int*)state->unk60)[1];
        ((u_int*)&state->unk4C)[0] = x;
        ((u_int*)&state->unk4C)[1] = z;
        state->unk120 = (((z & 0xFFFF) >> 6) << 16) | ((x & 0xFFFF) >> 6);

        if ((0x12600 >> state->unk124) & 1) {
            if (historyStalled(state)) {
                state->unk81 = 0;
                state->unk19A = 30;
                goto idle;
            }

            state->unk70[state->unk80] = state->unk4C.vx;
            state->unk78[state->unk80] = state->unk4C.vz;
            state->unk81 |= 1 << state->unk80;
            state->unk80 = (state->unk80 + 1) & 7;
        } else {
            state->unk81 = 0;
        }

        if (state->unk190.count > 0) {
            --state->unk190.count;
        }

        arg = 0;

        for (i = 0; i < 2; ++i) {
            func_800D87E8(state, arg);
            arg = D_800F58D4;

            if (arg == 0) {
                break;
            }
        }

        func_800E4F14(state);

        if (func_800D85D8(state)) {
            goto idle;
        }

        alert = 0;
        current = *(u_int*)&state->unk54->stats->currentHP & 0xFFFF;
        max = *(u_int*)&state->unk54->stats->currentHP >> 16;

        if (state->retreatCondition != retreatNever) {
            if (state->retreatCondition == retreatBelowQuarterHp) {
                alert = current * 4 < max;
            } else if (state->retreatCondition == retreatBelowHalfHp) {
                if (current * 2 < max) {
                    alert = 1;
                }
            } else if (state->unk114 != 0) {
                alert = 1;
            } else {
                for (other = vs_battle_actors[0]; other != NULL;
                    other = other->nextCombatant) {
                    if (state->relations[other->slot].tracked
                        && (state->relations[other->slot].attitude == attitudeHostile)) {
                        alert = 1;
                        break;
                    }
                }
            }

            if (state->unk131 == 2) {
                alert = 1;
            }
        }

        state->retreating = alert;

        if (state->unk156 != 0) {
            --state->unk156;
        }

        if ((state->unk1C == 0) && VS_TILE_IS_SET(state->unk38)) {
            int targetSlot = state->unk38.extra;

            if ((state->unk40 == 0) || (--state->unk40 == 0)
                || (vs_battle_shpModels[targetSlot] == NULL)
                || (vs_battle_shpModels[targetSlot]->unk0.currentTile.x != state->unk3C.x)
                || (vs_battle_shpModels[targetSlot]->unk0.currentTile.z
                    != state->unk3C.z)) {
                func_800E4CE8(state);
            }
        }
    }
}

void func_800D9538(void) { D_800F58C4 = *VS_SCRATCH_AT(int*, 0x3F8); }

VS_HIDDEN(func_800D8400);
VS_HIDDEN(func_800D85D8);
VS_HIDDEN(func_800D8EF4);
VS_HIDDEN(func_800D9538);
VS_HIDDEN(D_800F16BC);
VS_HIDDEN(D_800F16E0);
VS_HIDDEN(D_800F16EC);
VS_HIDDEN(D_800F16F4);
VS_HIDDEN(D_800F5878);
VS_HIDDEN(D_800F58B8);
VS_HIDDEN(D_800F58BC);
VS_HIDDEN(D_800F58C0);
VS_HIDDEN(D_800F58C4);
VS_HIDDEN(longRangeAnchors);
VS_HIDDEN(D_800F58CC);
VS_HIDDEN(D_800F58D0);
VS_HIDDEN(D_800F58D4);
VS_HIDDEN(patrolRoutes);

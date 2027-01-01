#include "common.h"
#include "30DB0.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "7EE98Private.h"
#include "146C.h"
#include "4DEA8.h"
#include "battleUnk.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/overlay.h"
#include "build/src/include/lbas.h"
#include "scratch.h"
#include "tilePosition.h"
#include <abs.h>
#include <rand.h>

int D_800F58E0;
static UNUSED int D_800F58E4;

int func_800D9E18(func_800E78F4_t* arg0, func_800DCAA0_t* arg1)
{
    int actorSlot;
    int flag;
    u_int distance;
    u_int limit;
    int active = 0;
    SVECTOR point;
    int x;
    int z;
    int y;

    if (!arg0->unk470) {
        return 0;
    }

    actorSlot = arg1->unkC_0;

    if (actorSlot == 16 || !VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actorSlot]) {
        return 0;
    }

    switch (arg0->unk12E) {
    case 1:
    normal:
        limit = 0x1F80;

        if (!(arg0->unk15E & 8)) {
            limit = SquareRoot0(arg1->unk8) + arg0->unkB3 * 32;
        }

        limit = limit * limit;

        if (arg0->relations[actorSlot].attitude == attitudeAlly) {
            distance = arg1->unk8;
            flag = 0;
            active = 1;
        } else {
            if (func_800DB8AC(arg0, arg1)) {
                distance = arg1->unk8;
                active = 1;
            } else {
                u_int minimum;

                distance = limit;
                minimum = 640 * 640;

                if (distance < minimum) {
                    distance = minimum;
                }
            }

            flag = 1;
        }

        distance = SquareRoot0(distance);

        if (active) {
            ++D_800F58BC->unk24;

            if (arg0->unk1E4[actorSlot] < limit
                && arg0->relations[arg1->unkC_0].detected) {
                func_800D836C(arg0);
            }
        }

    move:
        if (func_800DB370(arg0, actorSlot, distance, flag)) {
            return 1;
        }

        return func_800DB74C(arg0, actorSlot) != 0;

    case 2:
        if (!func_800DBCB4(arg0, arg1)) {
            goto normal;
        }

        if (arg1->unk10.unk1) {
            point.vx = arg0->longRangeAnchor.x * 128 + 64;
            point.vz = arg0->longRangeAnchor.z * 128 + 64;
            point.vy = func_800E42D4(point.vx, point.vz);

            if (SquareRoot0(
                    func_800E4624(&point, &vs_battle_shpModels[actorSlot]->unk0.position,
                        arg0->unk82, D_800F5878[actorSlot]->unk82))
                < SquareRoot0(arg1->unk8) - arg1->unk10.unk6) {
                goto normal;
            }
        }

        x = arg0->unk168.x * 128 + 64;
        z = arg0->unk168.z * 128 + 64;
        y = func_800E42D4(x, z);

        if (func_800E4660(x - arg0->unk4C.vx, y - arg0->unk4C.vy, z - arg0->unk4C.vz)
            <= 65535) {
            arg0->unk15C = actorSlot;
            func_800DB5B8(arg0, arg0->longRangeAnchor, 2);
        } else {
            arg0->unk1 = 1;
            func_800DB5DC(arg0, arg0->longRangeAnchor, 256);
        }

        return 1;

    case 4:
        return func_800DB61C(arg0, 0);

    case 7:
        func_800D82CC(arg0);
        actorSlot = 0;
        flag = 1;

        if (arg0->relations[actorSlot].attitude == attitudeHostile) {
            distance = 640;
            goto move;
        }
        break;
    }

    return 0;
}

int func_800DA1D4(func_800E78F4_t* arg0)
{
    int i;
    int actorSlot = -1;
    u_int nearest = -1;
    int flag;
    int distance;
    func_800DCAA0_t* entry;
    vs_Actor* actor;

    switch (arg0->unk131) {
    case 0:
        entry = arg0->unk430[0];
        actorSlot = entry->unkC_0;

        if (func_800D9E18(arg0, entry)) {
            return 1;
        }

        for (i = 1; i < arg0->unk470; ++i) {
            entry = arg0->unk430[i];

            if (entry->unk4_13 < D_800F58BC->unk18 && entry->unkC_0 != actorSlot) {
                return func_800D9E18(arg0, entry);
            }
        }

        return 0;

    case 1:
        func_800D82CC(arg0);

        if (arg0->relations[0].attitude == attitudeHostile) {
            if (func_800DB370(arg0, 0, 640, 1)) {
                return 1;
            }

            if (func_800DB74C(arg0, 0)) {
                return 1;
            }
        }

        actorSlot = arg0->unk430[0]->unkC_0;

        if (arg0->relations[actorSlot].attitude == attitudeHostile) {
            flag = 1;
            distance = 640;
        } else {
            if (arg0->unk470 < 2) {
                return 0;
            }

            flag = 0;
            distance = SquareRoot0(arg0->unk430[1]->unk8);
        }

        if (func_800DB370(arg0, actorSlot, distance, flag)) {
            return 1;
        }

        if (func_800DB74C(arg0, actorSlot)) {
            return 1;
        }
        // Fallthrough

    case 2:
        func_800D82CC(arg0);

        if (arg0->relations[0].attitude == attitudeHostile) {
            if (func_800DB370(arg0, 0, 640, 1)) {
                return 1;
            }

            if (func_800DB74C(arg0, 0)) {
                return 1;
            }
        }

        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            if (arg0->relations[actor->slot].attitude == attitudeHostile
                && arg0->unk1E4[actor->slot] < nearest) {
                nearest = arg0->unk1E4[actor->slot];
                actorSlot = actor->slot;
            }
        }

        if (actorSlot >= 0) {
            if (func_800DB370(arg0, actorSlot, 640, 1)) {
                return 1;
            }

            if (func_800DB74C(arg0, actorSlot)) {
                return 1;
            }
        }
        break;
    }

    return 0;
}

int func_800DA4BC(func_800E78F4_t* arg0, func_800DCAA0_t* arg1)
{
    if (func_800DB8AC(arg0, arg1)) {
        int actorSlot = arg1->unkC_0;
        int distance = SquareRoot0(arg1->unk8);
        int range = distance + arg0->unkB3 * 32;

        range *= range;
        ++D_800F58BC->unk24;

        if (arg0->unk1E4[actorSlot] < range && arg0->relations[arg1->unkC_0].detected) {
            func_800D836C(arg0);
        }

        if (func_800DB370(arg0, actorSlot, distance, 1)) {
            return 1;
        }

        if (func_800DB74C(arg0, actorSlot)) {
            return 1;
        }
    }

    return 0;
}

int followBehavior(func_800E78F4_t* arg0)
{
    func_800DCAA0_t* entry = arg0->unk430[0];
    int actorSlot;

    if (!arg0->unk131 && func_800DA4BC(arg0, entry)) {
        return 1;
    }

    actorSlot = arg0->leaderActorSlot;

    if (actorSlot < 16) {
        if (func_800DB370(arg0, actorSlot, 288, 1)) {
            if (arg0->unkE9 == 1 && arg0->unk12E != 7) {
                arg0->unk15C = entry->unkC_0;
                func_800E678C(arg0);
                func_800E2CCC(arg0);
            }

            return 1;
        }

        if (func_800DB74C(arg0, actorSlot)) {
            return 1;
        }
    }

    return 0;
}

int leadBehavior(func_800E78F4_t* arg0)
{
    int actorSlot;

    if (arg0->retreating) {
        return func_800DB61C(arg0, 1);
    }

    actorSlot = func_800DBB2C(arg0, NULL, attitudeHostile);

    if (actorSlot >= 0 && func_800DBB2C(arg0, NULL, attitudeAlly) >= 0
        && func_800DB370(arg0, actorSlot, 1024, 1)) {
        return 1;
    }

    return func_800DA1D4(arg0);
}

int takeCoverBehavior(func_800E78F4_t* arg0)
{
    vs_TilePosition point;
    int active = 0;
    int old;
    int candidate = func_800DBB2C(arg0, &point, attitudeHostile);
    int target = arg0->leaderActorSlot;
    int valid = candidate >= 0;

    if (arg0->unk88 != target && target != actorNone
        && VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[target]
        && arg0->relations[target].attitude == attitudeAlly) {
        active = 1;
    }

    old = arg0->unkF;
    arg0->unkF = active;

    if (valid && active && arg0->relations[target].tracked) {
        int x;
        int z;
        vs_TilePosition tile = vs_battle_shpModels[target]->unk0.currentTile;
        int angle = ratan2(
            point.x * 128 - (x = vs_battle_shpModels[target]->unk0.position.vx - 64),
            point.z * 128 - (z = vs_battle_shpModels[target]->unk0.position.vz - 64));
        int heading =
            ratan2(arg0->unk4C.vx - vs_battle_shpModels[target]->unk0.position.vx,
                arg0->unk4C.vz - vs_battle_shpModels[target]->unk0.position.vz);
        int cosAngle = rcos(angle);
        int cosHeading = rcos(heading);
        int sinAngle = rsin(angle);
        int dot = cosAngle * cosHeading + sinAngle * rsin(heading);

        dot >>= 12;

        if (arg0->unk44) {
            --arg0->unk44;
        }

        if (dot >= -1200 || arg0->unk44) {
            func_800E1388(arg0, tile, ratan2(point.x - tile.x, point.z - tile.z), 320);
            arg0->unk1 = 1;
            func_800E50A0(arg0, 0, 0);

            if (!arg0->unk44) {
                arg0->unk44 = 10;
            }

            return 1;
        }
    }

    if (active) {
        if (valid
            && VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[target]->unk1E4[candidate]
                   < 384 * 384) {
            arg0->unk15C = target;
            func_800E2CCC(arg0);
            return 1;
        }

        if (func_800DB370(arg0, target, 320, 1)) {
            return 1;
        }

        if (func_800DB74C(arg0, target)) {
            return 1;
        }
    }

    if (valid) {
        if (old) {
            if (func_800E45D4(128) < 128u) {
                arg0->unk18 = 1;
            }

            func_800D8260(arg0, 6, 0);
        }

        if (func_800DB61C(arg0, 1)) {
            return 1;
        }
    }

    return func_800DB61C(arg0, 1);
}

int patrolBehavior(func_800E78F4_t* arg0)
{
    if (arg0->retreating) {
        if (!func_800DB61C(arg0, 1)) {
            func_800DB5B0(arg0);
        }

        return 1;
    }

    if (!func_800DA1D4(arg0)) {
        func_800DB5FC(arg0);
    }

    return 1;
}

int looseFollowBehavior(func_800E78F4_t* arg0)
{
    func_800DCAA0_t* entry = arg0->unk430[0];
    int actorSlot;
    vs_Actor* actor;

    if (!arg0->unk131 && func_800DA4BC(arg0, entry)) {
        return 1;
    }

    actorSlot = arg0->leaderActorSlot;

    if (actorSlot < 16) {
        if (func_800DB370(arg0, actorSlot, 384, 0)) {
            if (arg0->unkE9 == 1 && arg0->unk12E != 7) {
                arg0->unk15C = entry->unkC_0;
                func_800E678C(arg0);
                func_800E2CCC(arg0);
            }

            return 1;
        }

        if (func_800DB74C(arg0, actorSlot)) {
            return 1;
        }
    }

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        if (arg0->relations[actor->slot].attitude != attitudeHostile
            && arg0->relations[actor->slot].unk0_20) {
            arg0->relations[actor->slot].attitude = attitudeHostile;

            if (func_800DB61C(arg0, 0)) {
                arg0->relations[actor->slot].attitude =
                    arg0->relations[actor->slot].unk0_28;
                return 1;
            }

            arg0->relations[actor->slot].attitude = arg0->relations[actor->slot].unk0_28;
        }
    }

    return 0;
}

int func_800DAC80(func_800E78F4_t* arg0, func_800DCAA0_t* arg1)
{
    if (!func_800DBD80(arg0, arg1)) {
        return 0;
    }

    func_800D836C(arg0);

    if (func_800D826C(arg0)) {
        vs_ShpModel* actor;

        arg0->unk22C = arg1;
        D_800F58E0 = 1;
        actor = vs_battle_shpModels[arg1->unkC_0];

        if (actor != NULL && actor->unk0.unkA_3) {
            arg1->unkC_4 = func_800E45D4(2);
            arg1->unkC_7 = 217;
        }

        func_800DEEFC(arg0, 15);

        if (func_800DBC60(arg0, arg1)) {
            arg0->unk13F = arg0->charmed == 0 ? D_800F58BC->unk8 : 50;
        }

        return 1;
    }

    return 0;
}

int func_800DAD9C(func_800E78F4_t* arg0)
{
    int i;
    int j;
    func_800DCAA0_t* entry;

    for (i = 0; i < arg0->unk470; ++i) {
        entry = arg0->unk430[i];

        if (func_800DAC80(arg0, entry)) {
            return 1;
        }
    }

    entry = &arg0->unk140;

    if (entry->unk4_5) {
        for (j = 0; j < 4; ++j) {
            vs_Actor* actor = D_800F58BC->unk28[j];

            if (actor != NULL) {
                Cube* model;

                entry->unkC_0 = actor->slot;
                model = vs_battle_cubes[actor->slot];

                if (model->unk0.unk12 && model->unk0.unk1A == 0
                    && func_800DAC80(arg0, entry)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void func_800DAED0(void)
{
    vs_Actor* actor;

    for (actor = vs_battle_actors[0]->nextCombatant; actor != NULL;
        actor = actor->nextCombatant) {
        func_800E78F4_t* state = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actor->slot];
        int distance;
        int tile;

        if (state->unk14[0] != 0 && state->unk1D[0] == 0) {
            continue;
        }

        distance = func_800E45B4();

        if (D_800F16F4 < distance) {
            func_800DEEFC(state, 0x11);
            continue;
        }

        *VS_SCRATCH_AT(int*, 0x3FC) = distance;

        if (state->unk14[0] != 0 && state->unk1D[0] != 0) {
            func_800E78F4_t* player = D_800F5878[0];
            int offset;

            if (player != NULL) {
                if (vs_battle_shpModels[0]->unk0.unkA_3 != 0
                    && vs_battle_shpModels[0]->unk0.position.vy > state->unk4C.vy) {
                    offset = -player->unkB8;
                } else {
                    offset = D_800F5878[0]->unk82;
                }
            } else {
                offset = -0x40;
            }

            state->unk1E4[0] = func_800E4624(&state->unk4C,
                &vs_battle_actors[0]->entity->position, state->unk82, offset);
            func_800DAD9C(state);
        } else {
            ((VECTOR*)state)->vx = 0;
            ((VECTOR*)state)->vy = 0;
            ((VECTOR*)state)->vz = 0;
            *(short*)&state->unkA[2] = 0;
            state->unk15C = actorNone;
            VS_TILE_CLEAR(state->unk48);
            tile =
                (*VS_SCRATCH_AT(u_short(**)[32], 0x3C0))[state->unk34.z][state->unk34.x]
                & 15;
            state->unk154[0] = tile;
            state->unk132[0] = tile;
            *VS_SCRATCH_AT(int*, 0x3D0) = 0;
            func_800DB820(state);
            func_800DB7B4(state);
        }
    }
}

int func_800DB0BC(func_800E78F4_t* arg0)
{
    if (D_800F5920 != NULL) {
        return 0;
    }

    if ((arg0->unk34.x == arg0->unk38.x) && (arg0->unk34.z == arg0->unk38.z)) {
        arg0->unk2 = 1;

        if (!arg0->unkFA) {
            u_char directions[4];
            vs_TilePosition probe;
            u_int angle = ratan2(arg0->unk4C.vx - arg0->unk168.x * 128 - 64,
                arg0->unk4C.vz - arg0->unk168.z * 128 - 64);
            u_int quadrant;
            int first;
            int second;
            int i;

            angle &= 0xFFF;
            first = (angle >> 9) & 7;
            second = ((angle >> 9) + 2) & 7;
            quadrant = angle / (ONE / 4);

            if (((angle & 0x3FF) > ONE / 8 ? ((quadrant + 1) & 3) * 2 : quadrant * 2)
                == first) {
                directions[0] = first;
                directions[1] = second;
            } else {
                directions[0] = second;
                directions[1] = first;
            }

            if (func_800E45D4(2)) {
                directions[2] = (first + 4) & 7;
                directions[3] = (second + 4) & 7;
            } else {
                directions[2] = (second + 4) & 7;
                directions[3] = (first + 4) & 7;
            }

            memcpy(arg0->unk118, directions, sizeof(directions));
            *(u_int*)&probe = 0;

            for (i = 0; i < 4; ++i) {
                probe.x =
                    arg0->unk34.x + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[directions[i]].dx;
                probe.z =
                    arg0->unk34.z + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[directions[i]].dz;

                if (func_800D954C(arg0, probe) > 0) {
                    arg0->unkFA = i;
                    break;
                }
            }

            ++arg0->unkFA;
        }

        if (arg0->unkFA >= 5) {
            func_800E4CE8(arg0);
            arg0->unk1C = 0;
            arg0->unkFA = 0;
            return 0;
        }

        arg0->unk168.x =
            arg0->unk34.x
            + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[arg0->unk118[arg0->unkFA - 1]].dx;
        arg0->unk168.z =
            arg0->unk34.z
            + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[arg0->unk118[arg0->unkFA - 1]].dz;
        arg0->unk15C = arg0->unkFB;

        if (func_800D954C(arg0, arg0->unk168) > 0) {
            func_800E50A0(arg0, 0, 0);
        } else {
            ++arg0->unkFA;
        }

        return 1;
    }

    arg0->unkFA = 0;
    return 0;
}

VS_HIDDEN(func_800D9E18);
VS_HIDDEN(func_800DA1D4);
VS_HIDDEN(followBehavior);
VS_HIDDEN(leadBehavior);
VS_HIDDEN(takeCoverBehavior);
VS_HIDDEN(patrolBehavior);
VS_HIDDEN(looseFollowBehavior);
VS_HIDDEN(func_800DAD9C);
VS_HIDDEN(func_800DAED0);
VS_HIDDEN(func_800DB0BC);
VS_HIDDEN(D_800F58E0);

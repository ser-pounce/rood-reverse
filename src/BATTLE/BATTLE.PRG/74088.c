#include "common.h"
#define VS_74088_INCLUDE
#include "30DB0.h"
#include "74088Private.h"
#undef VS_74088_INCLUDE
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "7EE98Private.h"
#include "146CPrivate.h"
#include "4DEA8Private.h"
#include "battleUnk.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/modifiers.h"
#include "src/SLUS_010.40/overlay.h"
#include "build/src/include/lbas.h"
#include "scratch.h"
#include "tilePosition.h"
#include <abs.h>
#include <rand.h>

static vs_ActorStats* D_800F58E8;
static func_800DCAA0_t (*D_800F58EC)[16];

int D_800F58F0;
int D_800F58F4;
func_800DCAA0_t* D_800F58F8;
static UNUSED int D_800F58FC;
static ActionOutcome* D_800F5900;

u_char (*D_800F5904)[256];
void func_800DC888(func_800DC888_t* arg0)
{
    int i;
    func_800DC888_t* row;

    if (D_800F5900->sourceEffects.kind == 0) {
        vs_Action* action = &vs_main_actions[D_800F5900->actionIndex];

        row = &arg0[D_800F5900->sourceEffects.affected.actor.slot];

        switch (action->type) {
        case actionTypeSpell:
            func_800DC30C(&row->unk8, &row->unkA, action->cost, 1);
            break;

        case actionTypeBreakArt:
            func_800DC30C(&row->unk4, &row->unk6, action->cost, 1);
            break;

        case actionTypeBaseAttack:
            func_800DC30C(&row->unk10, &row->unk12, action->cost, 1);
            break;
        }
    }

    for (i = -1; i < D_800F5900->targetCount; ++i) {
        ActionEffects* entry =
            i < 0 ? &D_800F5900->sourceEffects : &D_800F5900->targetEffects[i];

        if (entry->kind == 0) {
            row = &arg0[entry->affected.actor.slot];
            func_800DC30C(
                &row->unk4, &row->unk6, entry->affected.actor.hp, entry->hpEffect);
            func_800DC30C(
                &row->unk8, &row->unkA, entry->affected.actor.mp, entry->mpEffect);
            func_800DC30C(
                &row->unk10, &row->unk12, entry->weaponDp, entry->weaponDpEffect);
            func_800DC30C(&row->unk14, &row->unk16, entry->armorDp, entry->armorDpEffect);
            row->unkC |= entry->inflictStatuses;
            row->unkC &= ~entry->removeStatuses;
        }
    }
}

void func_800DCAA0(
    func_800E78F4_t* arg0, func_800DC888_t* arg1, func_800DCAA0_t* arg2, int arg3)
{
    SVECTOR sp20;
    SVECTOR sp28;
    int temp_s0 = arg2->unkC_0;
    int temp_v0;

    if (arg3 != 3) {
        temp_v0 =
            func_8008631C(arg2->unk4_5, arg0->unk88, temp_s0, arg2->unkC_4, D_800F5900);
    } else {
        vs_ShpModel* actor = vs_battle_shpModels[temp_s0];
        sp28.vx = actor->unk0.position.vx;
        sp28.vz = actor->unk0.position.vz;
        sp28.vy = actor->unk0.position.vy - arg2->unkC_7;
        *(int*)&sp20.vx = *(int*)&sp28.vx;
        sp20.vz = sp28.vz + SquareRoot0(arg2->unk8);
        temp_v0 = func_800863A4(
            arg2->unk4_5, arg0->unk88, temp_s0, arg2->unkC_4, &sp20, &sp28, D_800F5900);
    }
    if (temp_v0 != 0) {
        func_800DC888(arg1);
    }
}

void func_800DCBD8(func_800DCAA0_t* arg0)
{
    int i;
    int hitChance = 0;
    int actorSlot = arg0->unkC_0;

    for (i = 0; i < D_800F5900->targetCount; ++i) {
        ActionEffects* entry = &D_800F5900->targetEffects[i];
        if ((entry->kind == 0)
            && (actorSlot == D_800F5900->targetEffects[i].affected.actor.slot)) {
            hitChance = D_800F5900->targetEffects[i].affected.actor.hitChance;
            break;
        }
    }

    arg0->unkC_19 = hitChance + (hitChance >> 2) + (hitChance >> 5);
}

// RCS id of the original source file, followed by two stray padding bytes.
const char D_80069B68[84] =
    "$Header: /dfs/c/vs/routine/RCS/kashitan.lib,v 4.4 2000/02/17 05:24:45 ktani Exp $\0#\x12";

const u_int D_80069BBC[] = { 0x7E0, 0x810, 0x1FF80000, 0x2000, 0x8000 };

static inline int getStatusScore(func_800DC888_t* stats)
{
    static const signed char statusScores[] = { -51, -39, -39, -39, -26, -51, 50, -13, 12,
        -13, 12, 25, -51, -26, -45, -26, -39, 76, 19, -13, 12, 12, 12, 12, 12, 12, 12, 12,
        12, 0, 0, 0 };
    int score = 0;
    int i;
    int noCost = D_800F5878[stats->unk0_0]->unk17 == 0;

    for (i = 0; i < 32; ++i) {
        if (stats->unkC & (1 << i) && (i != 12 || !noCost)) {
            score += statusScores[i];
        }
    }

    if (stats->unk4 == 0) {
        score -= 128;
    }

    if (stats->unk4 * 128 < stats->unk6 * 44) {
        score -= 84;
    }

    return score;
}

static inline int getHpRatio(func_800DC888_t* stats, int actorSlot)
{
    if (stats[actorSlot].unk6 == 0) {
        return 0;
    }

    return stats[actorSlot].unk4 * 128 / stats[actorSlot].unk6;
}

static inline int getMpRatio(func_800DC888_t* stats, int actorSlot)
{
    if (stats[actorSlot].unkA == 0) {
        return 0;
    }

    return stats[actorSlot].unk8 * 128 / stats[actorSlot].unkA;
}

static inline int getExtraRatio(func_800DC888_t* stats, int actorSlot)
{
    int ratio = 0;

    if (stats[actorSlot].unk12 != 0) {
        ratio = stats[actorSlot].unk10 * 128 / stats[actorSlot].unk12;
    }

    if (stats[actorSlot].unk16 != 0) {
        ratio += stats[actorSlot].unk14 * 128 / stats[actorSlot].unk16;
    }

    return ratio;
}

void func_800DCC94(
    func_800E78F4_t* arg0, func_800DCAA0_t* arg1, int arg2, vs_Action* arg3)
{
    int special = 0;
    vs_ActionFlags flags = { 0 };
    vs_Actor* actor;
    func_800DC888_t* stats;

    if (arg3 != NULL) {
        flags = arg3->flagsE;
    }

    if (flags.unk5 && (rand() & 0x7F) < 115) {
        arg1->unk0 = 0x80000000;
        return;
    }

    arg1->unk0 = 0;
    arg1->unkC_19 = 128;
    stats = VS_SCRATCH_AT(func_800DC888_t*, 0x18C);
    func_800DC424(stats);

    if (arg0->forceAttack && flags.unk4) {
        special = 1;
        arg1->unkC_19 = 40;
    } else if (arg2 != 0) {
        func_800DCAA0(arg0, stats, arg1, arg2);
        func_800DCBD8(arg1);
    }

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        int actorSlot = actor->slot;
        int kind = arg0->relations[actorSlot].attitude;
        int value;

        if (kind == attitudeNeutral) {
            continue;
        }

        value =
            func_800DC284(getStatusScore(&stats[actorSlot]), getHpRatio(stats, actorSlot),
                getMpRatio(stats, actorSlot), getExtraRatio(stats, actorSlot));

        if (kind != attitudeAlly) {
            value = -value;
        }

        arg1->unk0 += value;
    }

    if (special) {
        ++arg1->unk0;
    }

    arg1->unk0 = arg1->unk0 * 128 + arg1->unkC_19;
}

void func_800DD000(func_800E78F4_t* arg0, ActionOutcome* arg1)
{
    int actorSlot;
    int source;
    int action;
    int i;
    int skip;
    vs_Action* info;
    func_800E78F4_t* other;

    if (arg1 == NULL || arg1->sourceEffects.kind) {
        return;
    }

    actorSlot = arg0->unk88;

    if (actorSlot == 0) {
        return;
    }

    info = &vs_main_actions[arg1->actionIndex];
    skip = info->hitParams[0].prerequisiteFunction == 3
        || info->hitParams[1].prerequisiteFunction == 3;

    if (skip) {
        return;
    }

    source = arg1->sourceEffects.affected.actor.slot;
    action = arg1->actionIndex;
    other = D_800F5878[source];

    for (i = 0; i < arg1->targetCount; ++i) {
        ActionEffects* entry = &arg1->targetEffects[i];

        if (entry->kind || entry->affected.actor.slot != actorSlot
            || source == actorSlot) {
            continue;
        }

        if (arg0->unk12D == 1) {
            arg0->unk12D = 2;
        }

        if (func_800DC48C(action, arg0->unk88)) {
            if (source == 0 && arg0->charmed == 0 && arg0->charmable) {
                charmActor(arg0, 0);
            } else if (other->relations[0].attitude == attitudeHostile) {
                breakCharm(arg0);
            }
        }

        arg0->relations[source].unk0_15 = 28;

        if (!func_800DC484(action, arg0->unk88)) {
            continue;
        }

        if (D_800F5920 != NULL && source == 0 && entry->hpEffect != 2
            && entry->affected.actor.hp > 0) {
            D_800F5920->unkA = 0;
        }

        if (source == 0 && arg0->charmable) {
            breakCharm(arg0);
        }

        if (arg0->acquiresPermanentAggro
            && (arg0->acquiresTemporaryAggro == 0 || source == 0)) {
            func_800DC784(arg0, source);
        } else if (arg0->relations[source].attitude != attitudeHostile) {
            if (other->relations[actorSlot].unk0_20) {
                other->relations[actorSlot].unk0_20 = 0;
                other->relations[actorSlot].attitude =
                    other->relations[actorSlot].unk0_28;
            } else {
                arg0->relations[source].unk0_20 = 127;
                arg0->relations[source].unk0_28 = arg0->relations[source].attitude;

                if (arg0->acquiresTemporaryAggro) {
                    func_800DC784(arg0, source);
                }
            }
        }
    }
}

void func_800DD344(func_800E78F4_t* arg0)
{
    vs_Actor* actor;
    vs_Actor* target;
    vs_Actor* ally;

    if (arg0->charmed) {
        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            int actorSlot = actor->slot;
            func_800E78F4_t* other = D_800F5878[actorSlot];
            int kind;

            if (actorSlot == arg0->unk88 || actorSlot == 0
                || other->allegiance == allegiancePlayer) {
                kind = attitudeAlly;
            } else if (!other->charmed) {
                if (other->relations[0].attitude == attitudeHostile) {
                    kind = attitudeHostile;
                    arg0->relations[actorSlot].unk0_20 = 0;
                } else {
                    kind = attitudeNeutral;
                }
            } else {
                kind = attitudeNeutral;
            }

            arg0->relations[actorSlot].attitude = kind;
        }
    } else if (arg0->acquiresAllyAggro) {
        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            func_800E78F4_t* other = D_800F5878[actor->slot];

            if (arg0->relations[actor->slot].attitude != attitudeAlly
                || other->relations[arg0->unk88].attitude != attitudeAlly) {
                continue;
            }

            for (target = vs_battle_actors[0]; target != NULL;
                target = target->nextCombatant) {
                int actorSlot = target->slot;

                if (arg0->relations[actorSlot].attitude != attitudeNeutral
                    || !arg0->relations[actorSlot].detected
                    || other->relations[actorSlot].attitude != attitudeHostile) {
                    continue;
                }

                for (ally = vs_battle_actors[0]; ally != NULL;
                    ally = ally->nextCombatant) {
                    func_800E78F4_t* allyState = D_800F5878[ally->slot];

                    if (arg0->relations[ally->slot].attitude == attitudeAlly
                        && allyState->relations[arg0->unk88].attitude == attitudeAlly
                        && (allyState->relations[actorSlot].attitude == attitudeAlly
                            || (allyState->relations[actorSlot].unk0_20
                                && allyState->relations[actorSlot].unk0_28
                                       == attitudeAlly))) {
                        break;
                    }
                }

                if (ally == NULL) {
                    func_800DC784(arg0, actorSlot);
                }
            }
        }
    }
}

void func_800DD604(func_800E78F4_t* arg0)
{
    u_int best = 0;
    int row;
    int col;
    func_800DCAA0_t* choice = &arg0->unk140;
    vs_ActorStats* stats = arg0->unk5C;

    for (row = 0; row < 6; ++row) {
        for (col = 0; col < 4; ++col) {
            int action = stats->limbActions[row][col].actionId;
            func_800DD604_t* config = &arg0->unk230[row][col];
            func_800DCAA0_t2 flags;

            if (!func_800E4DF8(arg0, row, col) || !config->unk0_6
                || best >= config->unk4) {
                continue;
            }

            best = config->unk4;
            choice->unk8 = best;
            choice->unk4_3 = col;
            choice->unk4_0 = row;
            choice->unk4_5 = action;
            choice->unk10.unk1 = 0;
            flags = choice->unk10;
            flags.unk2 = vs_main_actions[action].flagsE.unk12;
            choice->unkC_19 = 128;
            flags.unk0 = 0;
            flags.unk3 = 0;
            choice->unk10 = flags;
        }
    }

    if (best == 0) {
        choice->unk4_5 = 0;
    }
}

void func_800DD7CC(func_800E78F4_t* arg0, vs_TilePosition* arg1)
{
    int i;
    u_int nearest = -1;
    u_short(*map)[32] = *VS_SCRATCH_AT(u_short(**)[32], 0x3BC);

    *VS_SCRATCH_AT(u_short(**)[32], 0x3BC) = D_800F58D0;

    for (i = 0; i < 8; ++i) {
        int x;
        int z;
        int dx;
        int dz;
        u_int distance;

        if (!longRangeAnchors->markers[i].active) {
            continue;
        }

        x = longRangeAnchors->markers[i].x * 128 + 64;
        z = longRangeAnchors->markers[i].z * 128 + 64;
        dx = arg0->unk4C.vx - x;
        dz = arg0->unk4C.vz - z;
        distance = func_800E4660(dx, arg0->unk4C.vy - func_800E42D4(x, z), dz);

        if (distance < nearest) {
            arg1->x = longRangeAnchors->markers[i].x;
            nearest = distance;
            arg1->z = longRangeAnchors->markers[i].z;
        }
    }

    *VS_SCRATCH_AT(u_short(**)[32], 0x3BC) = map;
}

void func_800DD918(func_800E78F4_t* arg0, int arg1)
{
    func_800DCAA0_t* list = VS_SCRATCH_AT(func_800DCAA0_t*, 0x30C);
    func_800DCAA0_t* candidate;
    int pass;
    int row;
    int col;
    int limb;
    int part;
    int last;
    vs_Actor* actor;
    func_800E78F4_t* target;

    func_800E4288(list, sizeof *list);
    list[0].unk8 = 256;
    list[0].unk4_13 = arg1;
    func_800DCC94(arg0, list, 0, NULL);
    func_800DC2E0(&list[1], list);
    list[1].unk4_13 = arg1;
    candidate = &list[1];

    for (row = 0; row < 6; ++row) {
        for (col = 0; col < 4; ++col) {
            int action = arg0->unk5C->limbActions[row][col].actionId;
            func_800DD604_t* config = &arg0->unk230[row][col];
            vs_Action* info = &vs_main_actions[action];
            int flag;

            if (action == 0 || !config->unk0_7) {
                continue;
            }

            list[1].unk4_3 = col;
            list[1].unk4_0 = row;
            list[1].unk4_5 = action;
            flag = info->flagsE.unk13;
            list[1].unk10.unk1 = info->flagsE.unk7 | flag;
            list[1].unk10.unk2 = info->flagsE.unk12;
            list[1].unk10.unk3 = config->unk0_2;
            list[1].unk10.unk6 = config->unk0_8;
            list[1].unk8 = config->unk4;

            for (actor = vs_battle_actors[0]; actor != NULL;
                actor = actor->nextCombatant) {
                u_int actorSlot = actor->slot;

                if (D_800F5878[actorSlot]->unk1B) {
                    continue;
                }

                list[1].unkC_0 = actorSlot;
                list[1].unk10.unk4 = func_800DC484(action, actorSlot);
                list[1].unk10.unk5 = func_800DC48C(action, actorSlot);
                list[1].unk10.unk0 = config->unk0_5 && list[1].unk10.unk4;

                if (!func_800E4CF4(arg0, candidate, actorSlot)
                    || D_800F5904[actorSlot][action]) {
                    continue;
                }

                switch (config->unk0_3) {
                case 1:
                    func_800DCC94(arg0, candidate, 1, info);
                    func_800DC4F0(candidate, info);

                    if (list[1].unk0 > list[0].unk0) {
                        func_800DC344(arg0, candidate);
                    }
                    break;

                case 2:
                    last = -1;
                    func_800DC2E0(&list[2], list);
                    func_800DC2E0(&list[3], list);

                    for (limb = 0; limb < 6; ++limb) {
                        int chance;

                        if ((actor->stats->limbs + limb)->maxHp == 0) {
                            continue;
                        }

                        last = limb;
                        list[1].unkC_4 = last;
                        func_800DCC94(arg0, candidate, 2, info);
                        chance = list[1].unkC_19;

                        if ((rand() & 0x7F) < chance && list[1].unk0 > list[2].unk0) {
                            func_800DC2E0(&list[2], candidate);
                        }

                        if (list[1].unk0 > list[3].unk0) {
                            func_800DC2E0(&list[3], &list[1]);
                        }
                    }

                    part = rand();
                    part = (part & 3) + ((part >> 2) & 1) + ((part >> 3) & 1);

                    if ((actor->stats->limbs + part)->maxHp == 0 && last >= 0) {
                        part = last;
                    }

                    if (part >= 0) {
                        list[1].unkC_4 = part;
                        func_800DC4F0(&list[1], info);
                    }

                    if (list[2].unk0 > list[0].unk0) {
                        func_800DC344(arg0, &list[2]);
                    } else if (list[0].unk0 < list[3].unk0) {
                        func_800DC344(arg0, &list[3]);
                    }
                    break;

                case 3:
                    target = D_800F5878[actor->slot];
                    func_800DC2E0(&list[2], list);
                    func_800DC2E0(&list[3], list);
                    list[1].unkC_7 = 0;

                    for (pass = 0; pass < 1; ++pass) {
                        int chance;

                        list[1].unkC_7 = ABS(target->unk82);
                        func_800DCC94(arg0, candidate, 3, info);
                        chance = list[1].unkC_19;

                        if ((rand() & 0x7F) < chance && list[1].unk0 > list[2].unk0) {
                            func_800DC2E0(&list[2], candidate);
                        }

                        if (list[1].unk0 > list[3].unk0) {
                            func_800DC2E0(&list[3], &list[1]);
                        }
                    }

                    func_800DC4F0(&list[1], info);

                    if (list[2].unk0 > list[0].unk0) {
                        func_800DC344(arg0, &list[2]);
                    } else if (list[0].unk0 < list[3].unk0) {
                        func_800DC344(arg0, &list[3]);
                    }
                    break;
                }
            }
        }
    }
}

void func_800DE030(int arg0)
{
    vs_Actor* actor;
    int ticks = (arg0 >> 5) + (arg0 >> 9);

    D_800F58BC->unk18 += arg0;

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        vs_ActorStats* stats = actor->stats;
        int statuses = stats->statuses;
        func_800E78F4_t* state;
        int i;
        int limb;
        int amount;
        int row;
        int column;

        if (D_800F58BC->unk18 > 2880) {
            for (limb = 0; limb < 6; ++limb) {
                vs_ActorLimb* limbs = &stats->limbs[limb];

                limbs->currentHp += 2;

                if (limbs->currentHp > limbs->maxHp) {
                    limbs->currentHp = limbs->maxHp;
                }
            }
        }

        if (stats->limbs[stats->movementLimbs[0]].currentHp >= 2
            || stats->limbs[stats->movementLimbs[1]].currentHp >= 2) {
            statuses &= ~vsBattleStatusMovementDown;
        }

        amount = arg0 / 240;

        if (amount > 0) {
            stats->currentHp += amount - 1;
        }

        if (stats->currentHp > stats->maxHp) {
            stats->currentHp = stats->maxHp;
        }

        amount = arg0 / 180;

        if (amount > 0) {
            stats->currentMp += amount - 1;
        }

        if (stats->currentMp > stats->maxMp) {
            stats->currentMp = stats->maxMp;
        }

        if (statuses & 0x4000) {
            int scale = stats->maxHp * 5;

            stats->currentHp -=
                ticks / vs_main_statusEffectParams[14].tickInterval * scale / 100;

            if (stats->currentHp < 0) {
                stats->currentHp = 0;
            }
        }

        if (statuses & 0x20000) {
            int scale = stats->maxHp * 5;

            stats->currentHp +=
                ticks / vs_main_statusEffectParams[17].tickInterval * scale / 100;

            if (stats->currentHp < 0) {
                stats->currentHp = 0;
            }
        }

        for (i = 0; i < 5; ++i) {
            if (statuses & D_80069BBC[i]) {
                int duration = stats->statusTimers[i];

                duration = duration * 32 - duration * 2;

                if (D_800F58BC->unk18 >= duration) {
                    statuses &= ~D_80069BBC[i];
                }
            }
        }

        stats->statuses = statuses;
        state = D_800F5878[actor->slot];
        func_800E4F14(state);

        for (row = 0; row < 6; ++row) {
            for (column = 0; column < 4; ++column) {
                func_800E4DF8(state, row, column);
            }
        }
    }
}

static inline int snapshotActorStats(void)
{
    vs_Actor* actor;

    D_800F58E8 = vs_main_allocHeapR(sizeof *D_800F58E8 * 16);

    if (D_800F58E8 == NULL) {
        return 0;
    }

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        func_800DC3E8(actor->stats, &D_800F58E8[actor->slot]);
    }

    return 1;
}

static inline void restoreActorStats(void)
{
    vs_Actor* actor;

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        func_800DC3E8(&D_800F58E8[actor->slot], actor->stats);
    }

    vs_main_freeHeapR(D_800F58E8);
}

void func_800DE3E4(func_800E78F4_t* arg0)
{
    int delays[3] = { 0, 455, 2900 };
    int quotas[3] = { 10, 3, 3 };
    int selected[3];
    int row;
    int column;
    int pass;
    int i;
    int j;
    int delay;
    int minDelay;
    vs_Actor* actor;
    vs_ActorStats* stats = arg0->unk5C;
    vs_Actor* self;

    D_800F58F0 = 0;
    D_800F58F4 = 0;

    for (row = 0; row < 6; ++row) {
        for (column = 0; column < 4; ++column) {
            for (actor = vs_battle_actors[0]; actor != NULL;
                actor = actor->nextCombatant) {
                D_800F5904[actor->slot][stats->limbActions[row][column].actionId] = 0;
            }
        }
    }

    arg0->unk470 = 0;

    if (arg0->unk88 == 0) {
        return;
    }

    if (snapshotActorStats()) {
        minDelay = MAX(arg0->unk13F, arg0->unk5C->cooldown / 35);
        D_800F58BC->unk18 = 0;

        for (pass = 0; pass < 3; ++pass) {
            delay = MAX(delays[pass], minDelay);
            func_800DE030(delay);
            func_800DD918(arg0, (short)delay);
            func_800DC3CC(arg0);

            if (pass == 1) {
                selected[1] = MAX(16 - selected[0] - quotas[2], 0);
                selected[pass] = MIN(selected[1], arg0->unk470);
            } else {
                selected[pass] = MIN(arg0->unk470, quotas[pass]);
            }

            for (i = 0; i < selected[pass]; ++i) {
                func_800DC2E0(&D_800F58EC[pass][i], arg0->unk430[i]);
            }

            for (i = selected[pass]; i < arg0->unk470; ++i) {
                D_800F5904[arg0->unk430[i]->unkC_0][arg0->unk430[i]->unk4_5] = 0;
            }

            arg0->unk470 = 0;
        }

        for (pass = 0; pass < 3; ++pass) {
            for (j = 0; j < selected[pass]; ++j) {
                int index = arg0->unk470;
                func_800DCAA0_t* entry = &arg0->unk2F0[index];

                func_800DC2E0(entry, &D_800F58EC[pass][j]);
                arg0->unk430[index] = entry;
                arg0->unk470 = index + 1;

                if (index + 1 >= 16) {
                    goto restore;
                }
            }
        }

        if (arg0->unk470 == 0 && arg0->forceMagic) {
            for (i = 0; i < D_800F58F0; ++i) {
                func_800DCAA0_t* fallback = &arg0->unk2F0[i];

                func_800DC2E0(fallback, &D_800F58F8[i]);
                fallback->unkC_19 = 128;
                arg0->unk430[i] = fallback;
            }

            arg0->unk470 = D_800F58F0;
            func_800DC3CC(arg0);
        }

    restore:
        restoreActorStats();
        D_800F58BC->unk18 = 0;
    } else {
        func_800DD918(arg0, 0);
        func_800DC3CC(arg0);
    }

    if (arg0->unk470 >= 2) {
        for (pass = 0; pass < 3; ++pass) {
            if (selected[pass] != 0) {
                func_800DC574(arg0, selected[pass]);
                break;
            }
        }
    }

    for (i = 0; i < arg0->unk470; ++i) {
        if (i > 0 && arg0->unk430[i]->unk4_13 - arg0->unk430[0]->unk4_13 < 80) {
            arg0->unk430[i]->unk4_13 = arg0->unk430[0]->unk4_13 + 80;
        }

        arg0->unk430[i]->unk4_13 += rand() & 7;
    }

    func_800D85D8(arg0);

    if (arg0->unk470 == 0) {
        arg0->unk12E = 7;
    } else {
        func_800D9DD8(arg0);
    }

    if (D_800F5920 == NULL) {
        return;
    }

    self = (vs_Actor*)arg0->unk54;

    if (getStateFlag(0xA6) == 4 && self->command == actorCommandAction
        && self->commandArgs.limbAction.limb == 4
        && self->commandArgs.limbAction.actionSlot == 0) {
        vs_battle_setStateFlag(0xA6, 5);
    }

    if (D_800F5920->unk16 && self->actorTypeId - 172 < 2u) {
        D_800F5920->unk17 = arg0->unk470;
        arg0->unk470 = 0;
    }
}

void func_800DEB10(ActionOutcome* arg0)
{
    int i;
    int j;
    func_800E78F4_t* entry;
    vs_Actor* temp_t1;

    if (arg0 == NULL) {
        return;
    }

    if (arg0->sourceEffects.kind != 0) {
        return;
    }

    entry = D_800F5878[arg0->sourceEffects.affected.actor.slot];
    temp_t1 = entry->unk54;

    if (entry == NULL) {
        return;
    }

    if (temp_t1->command != actorCommandAction) {
        return;
    }

    for (i = 0; i < entry->unk470; ++i) {
        func_800DCAA0_t** list = entry->unk430;
        func_800DCAA0_t* temp_a2 = list[i];

        if ((arg0->actionIndex == temp_a2->unk4_5)
            && (temp_t1->commandArgs.limbAction.limb == temp_a2->unk4_0)
            && (temp_t1->commandArgs.limbAction.actionSlot == temp_a2->unk4_3)) {
            entry->unkFB = temp_a2->unkC_0;
            for (j = 0; j < arg0->targetCount; ++j) {
                ActionEffects* elem = &arg0->targetEffects[j];

                if (elem->kind == 0) {
                    Cube* actor = vs_battle_cubes[elem->affected.actor.slot];

                    if ((actor == NULL)
                        || (((1 << cubePush | 1 << cubeCarry)
                                >> actor->cubeState.cubeType)
                            & 1)) {
                        func_800E4CE8(entry);
                        return;
                    }
                }
            }
        }
    }

    func_800E4C8C(entry);
}

int func_800DEC88(void* arg0)
{
    ActionOutcome* action = arg0;
    func_800DEC88_t* heap;
    vs_Actor* actor;

    D_800F58BC->unk18 = 0;
    heap = vs_main_allocHeapR(sizeof *heap);
    D_800F5900 = &heap->unk0;
    D_800F58EC = heap->unk9CC;
    D_800F5904 = heap->unkD8C;
    D_800F58F8 = heap->unk1D8C;

    if (heap != NULL) {
        func_800DEB10(action);

        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            func_800E78F4_t* state = D_800F5878[actor->slot];

            state->unkE8 = 0;
            state->unkE7 = 0;
            state->unk19A = 0;
            func_800E685C(state->unk88, actor->stats->walkSpeed, actor->stats->runSpeed);
            func_800DD604(state);

            if (action != NULL && action->sourceEffects.kind == 0
                && action->sourceEffects.affected.actor.slot == state->unk88) {
                state->unk9A = 0;
            }
        }

        func_800DC810(action);

        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            D_800F5878[actor->slot]->unk1B = actor->stats->currentHp == 0;
        }

        for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
            func_800E78F4_t* state = D_800F5878[actor->slot];

            func_800DE3E4(state);

            if (state->charmed) {
                if (actor->commandState & commandStateDormant) {
                    func_800D821C(state);
                } else {
                    func_800D820C(state->unk88, 128);
                }
            }
        }

        D_800F58BC->unk18 = 0;

        if (D_800F5900 != NULL) {
            vs_main_freeHeapR(D_800F5900);
        }
    }

    return 0;
}

void func_800DEEA4(ActionOutcome* arg0)
{
    if (arg0 != NULL) {
        if (arg0->sourceEffects.kind == 0) {
            func_800E78F4_t* entry = D_800F5878[arg0->sourceEffects.affected.actor.slot];

            if (entry != NULL) {
                entry->unk9A = 0;
            }
        }

        func_800DC810(arg0);
    }
}

VS_HIDDEN(D_800F58F0);
VS_HIDDEN(D_800F58F4);
VS_HIDDEN(D_800F58F8);
VS_HIDDEN(D_800F5904);
VS_HIDDEN(func_800DD000);
VS_HIDDEN(func_800DD344);
VS_HIDDEN(func_800DD7CC);
VS_HIDDEN(func_800DEC88);
VS_HIDDEN(func_800DEEA4);

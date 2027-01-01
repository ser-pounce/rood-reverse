#include "common.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "7EE98Private.h"
#include "146CPrivate.h"
#include "30DB0.h"
#include "entity.h"
#include "mpdPrivate.h"
#include "scratch.h"
#include "src/SLUS_010.40/memory.h"
#include <abs.h>
#include <memory.h>

#ifdef NON_MATCHING

static void func_800E6974(func_800DCAA0_t** list, int lo, int hi);
static int func_800E71DC(int x, int z);

extern u_char initialAttitudes[];

static u_int* D_800F5908;
int D_800F590C;
D_800F5910_t* D_800F5910;

void func_800E65DC(void)
{
    // The original copies 17 words here. The last is D_800F58B8, which goes to
    // 0x3BC and is overwritten by D_800F58D0 below.
    memcpy(VS_SCRATCH_AT(func_800E78F4_t**, 0x37C), D_800F5878, 16 * sizeof *D_800F5878);
    *VS_SCRATCH_AT(u_short(**)[32], 0x3BC) = D_800F58D0;
    *VS_SCRATCH_AT(u_short(**)[32], 0x3C0) = D_800F58B8;
    *VS_SCRATCH_AT(u_char**, 0x3C4) = D_800F58CC;
    *VS_SCRATCH_AT(u_int**, 0x3F4) = D_800F58C0;
    *VS_SCRATCH_AT(int*, 0x3F8) = D_800F58C4;
    memcpy(VS_SCRATCH_AT(signed char (*)[4], 0x3E0), D_800F16E0, sizeof D_800F16E0);
    memcpy(VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC), D_800F16EC, sizeof D_800F16EC);
    memcpy(VS_SCRATCH_AT(char*, 0x3DC), D_800F58BC->unk4, sizeof D_800F58BC->unk4);
}

short packAiState(int actorSlot)
{
    func_800E78F4_t* state = D_800F5878[actorSlot];

    if (state == NULL) {
        return -1;
    }

    return state->charmed | (state->relations[0].attitude << 1)
         | (state->relations[0].unk0_28 << 3) | ((state->unk12D == 0) << 5)
         | (state->relations[0].unk0_20 << 6);
}

void func_800E6700(int actorSlot)
{
    vs_Actor* actor = vs_battle_actors[actorSlot];
    vs_ShpModel* entity;

    if (actor == NULL
        || !((1 << actor->command)
             & ((1 << actorCommandMoveToTile) | (1 << 12) | (1 << actorCommandFlyToTile)
                 | (1 << actorCommandLand) | (1 << actorCommandTeleportToTile)))) {
        return;
    }

    entity = vs_battle_shpModels[actorSlot];

    if (entity->unk0.unkA_0 == 0 && entity->unk0.unkA_3 == 0
        && (entity->unk0.unkB_0 & 0xB) == 0 && D_800F5878[actorSlot] != NULL) {
        func_800E678C(D_800F5878[actorSlot]);
    }
}

void func_800E6764(int actorSlot)
{
    func_800E78F4_t* state = D_800F5878[actorSlot];

    if (state != NULL) {
        func_800E678C(state);
        state->unk1A = 1;
    }
}

void func_800E678C(func_800E78F4_t* state)
{
    int x = state->unk170.x;
    int z = state->unk170.z;

    state->unk1A = 0;

    if (x >= D_800F58BC->unk2 && x <= D_800F58BC->unk0 && z >= D_800F58BC->unk3
        && z <= D_800F58BC->unk1) {
        func_800E4C28(x, z);
    }

    if (state->unk19B != 0) {
        // Potential bug in original, needs investigating.
        // The mask is built from unkE itself and negated, not inverted, so unkE is
        // set to 0 whenever it is below 32. The negate is a trapping sub, so an unkE
        // whose low 5 bits are all set raises an overflow exception.
        D_800F58BC->unkE &= -(1 << D_800F58BC->unkE);
    }
}

void func_800E6828(func_800E78F4_t* state)
{
    u_short flags = (state->unk225 << 8) | state->unk225 | state->unk224;

    state->unk15E = flags;

    if (flags & 0x30) {
        state->unk125 = 1;
    } else if (flags & 8) {
        state->unk125 = 2;
    } else {
        state->unk125 = 0;
    }
}

void func_800E685C(int actorSlot, int arg1, int arg2)
{
    func_800E78F4_t* state = D_800F5878[actorSlot];

    if (state != NULL) {
        state->unkB3 = MAX(arg1, arg2);
        state->unk226 = arg1;
        state->unk227 = arg2;
    }
}

void func_800E6898(Cube* object)
{
    vs_TilePosition* tile = &object->unk0.currentTile;
    u_short* cell;

    if (D_800F58B8 == NULL) {
        return;
    }

    // Potential bug in original, needs investigating.
    // The row offset is taken from bits 10 to 23 of the tile word, so a quarter of
    // the surface byte is added to the cell address.
    cell = (u_short*)((u_char*)&D_800F58D0[tile->z][tile->x] + (tile->surface >> 2));
    *cell += 0x400;
}

void func_800E68A0(Cube* object)
{
    vs_TilePosition* tile = &object->unk0.currentTile;
    u_short* cell;

    if (D_800F58B8 == NULL) {
        return;
    }

    // Potential bug in original, needs investigating.
    // The row offset is taken from bits 10 to 23 of the tile word, so a quarter of
    // the surface byte is added to the cell address.
    cell = (u_short*)((u_char*)&D_800F58D0[tile->z][tile->x] + (tile->surface >> 2));
    *cell -= 0x400;
}

void func_800E68EC(int x, int z)
{
    if (D_800F58B8 != NULL) {
        D_800F58B8[z][x] |= 0x400;
    }
}

int func_800E6920(int x, int z)
{
    // Probably unreachable, needs investigating.
    // Nothing in BATTLE.PRG calls this address or holds a pointer to it.
    return ((getRoomTile(x, z, 0)->unk0_20 >> 7) & 3) != 3;
}

void func_800E6958(func_800DCAA0_t** list, int lo, int hi)
{
    func_800E6974(list, lo, hi);
}

static void func_800E6974(func_800DCAA0_t** list, int lo, int hi)
{
    func_800DCAA0_t* temp;
    int last;
    int i;

    if (lo >= hi) {
        return;
    }

    i = (lo + hi) / 2;
    temp = list[lo];
    list[lo] = list[i];
    list[i] = temp;
    last = lo;

    for (i = lo + 1; i <= hi; ++i) {
        if (list[lo]->unk0 < list[i]->unk0) {
            ++last;
            temp = list[last];
            list[last] = list[i];
            list[i] = temp;
        }
    }

    temp = list[last];
    list[last] = list[lo];
    list[lo] = temp;
    func_800E6974(list, lo, last - 1);

    // Potential bug in original, needs investigating.
    // The original saves lo, hi and $s0 packed into one word. When last is 0, the
    // -1 passed as hi above fills that word, so the call below gets 0x10000 as lo
    // and list[1] to list[hi] is left unsorted.
    if (last != 0) {
        func_800E6974(list, last + 1, hi);
    }
}

int func_800E6A6C(int x, int z, int toX, int toZ)
{
    int dx = (toX - x) >> 4;
    int dz = (toZ - z) >> 4;
    int lowest = 0;
    int height;
    int i;

    for (i = 0; i < 16; ++i) {
        x += dx;
        z += dz;
        height = (func_800E4318(x, z) << 17) >> 17;

        if (height < lowest) {
            lowest = height;
        }
    }

    return lowest;
}

void func_800E6B24(int actorSlot)
{
    func_800E78F4_t* state = D_800F5878[actorSlot];

    if (state != NULL) {
        state->unk1A = 0;
    }
}

void func_800E6B4C(void)
{
    void* stack = vs_main_allocHeapR(0x8000);

    if (stack == NULL) {
        return;
    }

    // The original points $sp at the end of this block for the call, so
    // func_800E6098 runs on a 32 KB stack of its own.
    func_800E6098();
    vs_main_freeHeapR(stack);
}

static int func_800E6BA0(int x, int y, int z)
{
    // Potential bug in original, needs investigating.
    // The buffer holds 4 entries, so a fifth moving cloudstone overwrites the
    // saved return address.
    SVECTOR stones[4];
    int count = func_8008D2C0(stones);
    int i;

    for (i = 0; i < count; ++i) {
        // The original zero-extends vx in this block (vy and vz are signed),
        // probably a bug so vx is signed here.
        if (ABS(stones[i].vx - x) < 64 && ABS(stones[i].vy + 32 - y) < 32
            && ABS(stones[i].vz - z) < 64) {
            return 0;
        }
    }

    return 1;
}

int func_800E6C34(SVECTOR* from, SVECTOR* to, SVECTOR* out, int self)
{
    int x = from->vx;
    int y = from->vy;
    int z = from->vz;
    int dx = (to->vx - from->vx) >> 5;
    int dy = (to->vy - from->vy) >> 5;
    int dz = (to->vz - from->vz) >> 5;
    int step;
    int i;

    // The original keeps from->vx and from->vz in the GTE registers IR0 and IR2
    // for the whole loop, so it overwrites both.
    for (step = 0; step < 32; ++step) {
        int hit = 0;

        x += dx;
        y += dy;
        z += dz;

        for (i = 0; i < 16; ++i) {
            vs_Actor* actor = vs_battle_actors[i];
            Cube* object;
            vs_ShpModel* entity;
            SVECTOR* position;
            int radius;
            int halfHeight;
            int px;
            int py;
            int pz;

            if (actor == NULL || (actor->role & 0xEA) || i == self) {
                continue;
            }

            object = vs_battle_cubes[i];

            if (object != NULL) {
                if (object->unk0.unk12 == 0 || (object->unk0.unk1A & 0xFF) != 0) {
                    continue;
                }

                position = &object->unk0.position;
                radius = 0x3F;
                halfHeight = 0x40;
            } else {
                entity = vs_battle_shpModels[i];

                if (entity == NULL || entity->unk0.unkB_0 == 1 || entity->unk0.unkB_0 == 2
                    || entity->inactive) {
                    continue;
                }

                position = &entity->unk0.position;
                radius = entity->unk63C;
                halfHeight = entity->menuCameraHeightOffset >> 1;
            }

            px = position->vx;
            py = position->vy - halfHeight;
            // The original zero-extends vz in this block (vx and vy are signed),
            // probably a bug so vz is signed here.
            pz = position->vz;

            if ((px - from->vx) * dx + (pz - from->vz) * dz < 0) {
                continue;
            }

            if (ABS(px - x) < radius && ABS(py - y) < halfHeight
                && ABS(pz - z) < radius) {
                hit = i + 1;
                break;
            }
        }

        if (hit != 0 || func_800E6BA0(x, y, z) == 0
            || y >= (getTerrainHeight(x, z) << 17) >> 17) {
            out->vx = x;
            out->vy = y;
            out->vz = z;
            out->pad = hit;
            return (int)out;
        }
    }

    return 0;
}

void func_800E6EAC(void) { }

void func_800E6EB0(int actorSlot)
{
    vs_Actor* actor = vs_battle_actors[actorSlot];
    func_800E78F4_t* state = D_800F5878[actorSlot];

    // Potential bug in original, needs investigating.
    // This only returns when both are NULL, so a NULL actor or state is still
    // read when the other is set.
    if (actor == NULL && state == NULL) {
        return;
    }

    if (((1 << actor->command)
            & ((1 << actorCommandMoveToTile) | (1 << actorCommandHoverToTile)))
        && state->unk170.surface != 0 && state->unk58->unk0.unkC_0 == 0) {
        func_800E4BD8(state->unk170.surface);
    }
}

void func_800E6F1C(void)
{
    vs_Actor* actor = vs_battle_actors[0];

    do {
        func_800E7454(actor);
        actor = actor->nextCombatant;
    } while (actor != NULL);

    D_800F58D0 = NULL;
    D_800F58B8 = NULL;
    D_800F58C0 = NULL;
    vs_main_freeHeap(D_800F58BC);
    D_800F58BC = NULL;
}

void func_800E6F9C(void)
{
    u_int size;
    u_int info;
    u_int bounds;
    int flags;
    int x;
    int z;

    D_800F58C0 = (void*)func_8008B6FC();
    patrolRoutes = (TileMarkerList*)((u_char*)D_800F58C0 + 1024);
    longRangeAnchors = (TileMarkerList*)((u_char*)D_800F58C0 + 1088);
    D_800F5908 = (u_int*)((u_char*)D_800F58C0 + 1104);
    D_800F5910 = (D_800F5910_t*)((u_char*)D_800F58C0 + 1108);
    D_800F58CC = (u_char*)D_800F58C0 + 1176;

    D_800F58BC = vs_main_allocHeap(0x1038);
    func_800E4288(D_800F58BC, 0x1038);
    D_800F58B8 = (void*)(D_800F58BC + 1);
    D_800F58D0 = D_800F58B8 + 32;

    size = getCollisionMapDimensions(0);
    size = ((size & 0xFFFF) >> 4) | (size >> 12);
    D_800F58BC->unk4[0] = size;
    D_800F58BC->unk4[1] = size >> 8;
    D_800F58BC->unk0 = size;
    D_800F58BC->unk1 = size >> 8;
    D_800F58BC->unk14 = -(func_8008E4AC() << 6);

    // The original does not set flags here, so it starts from whatever $s2 held
    // on entry.
    flags = 0;

    for (z = 0; z < 32; ++z) {
        for (x = 0; x < 32; ++x) {
            MpdTile* tile = getRoomTile(x, z, 0);
            MpdRoomSection9* section;

            if (tile == NULL) {
                // Potential bug in original, needs investigating.
                // flags is not reset for a missing tile, so it gets the previous tile's
                // flags with 0x8000 set.
                flags |= 0x8000;
            } else {
                flags = ((tile->unk0_20 >> 3) & 0xF) | (((tile->unk0_20 >> 7) & 1) << 4)
                      | (tile->unk0_17 << 5) | (((tile->unk0_20 >> 8) & 1) << 6)
                      | (((tile->unk0_20 >> 11) & 1) << 11)
                      | (((tile->unk0_20 >> 10) & 1) << 12)
                      | (((tile->unk0_20 >> 9) & 1) << 13);
                D_800F58D0[z][x] = (func_800E71DC(x, z) >> 6) & 0x3FF;
                section = func_8008D438(x, z, 0);

                if (section != NULL && (u_short)section->unk6 < 16
                    && (u_short)section->unk8.s16 < 2) {
                    flags |= (1 << section->unk8.s16) << 8;
                }
            }

            D_800F58B8[z][x] = flags;
        }
    }

    func_800E6B4C();

    if (D_800F58C0 == NULL) {
        D_800F58BC->unk8 = 150;
    } else {
        bounds = D_800F58C0[293];
        D_800F58BC->unk0 = bounds;
        D_800F58BC->unk1 = bounds >> 8;
        D_800F58BC->unk2 = bounds >> 16;
        D_800F58BC->unk3 = bounds >> 24;
        info = *D_800F5908;
        D_800F58BC->unkD = info >> 29;
        D_800F58BC->unk8 = info >> 21;
        D_800F58BC->unkA = (info >> 20) & 1;
    }

    func_800DC638();
}

static int func_800E71DC(int x, int z)
{
    int baseX = x << 7;
    int baseZ = z << 7;
    int best = getTerrainHeight(baseX + 64, baseZ + 64);
    int fallback = 0;
    int mask = 0;
    int i;

    for (i = 0; i < 16; ++i) {
        int height = getTerrainHeight(baseX + (i >> 2) * 32, baseZ + (i & 3) * 32);

        if (i == 10) {
            fallback = height;
        }

        if (height < 0) {
            mask |= 1 << i;
        }

        if (((best << 17) >> 17) < ((height << 17) >> 17)) {
            best = height;
        }
    }

    if (mask == 0) {
        return best;
    }

    // Potential bug in original, needs investigating.
    // The loop stops at 9, so the 2x2 block at bits 10, 11, 14 and 15 is
    // never tested.
    for (i = 0; i < 10; ++i) {
        if (i != 3 && i != 7 && !(mask & (0x33 << i))) {
            return best;
        }
    }

    return fallback;
}

void restoreAiState(void)
{
    vs_Actor* actor = vs_battle_actors[0];
    func_800E78F4_t* state;
    int value;

    do {
        state = D_800F5878[actor->slot];
        value = state->unk42;

        if (value >= 0) {
            state->relations[0].detected = 0;
            state->relations[0].unk0_1 = 0;
            state->relations[0].unk0_2 = 0;
            state->relations[0].unk0_3 = 0;
            state->relations[0].unk0_28 = value >> 3;
            state->relations[0].attitude = value >> 1;
            state->relations[0].unk0_20 = value >> 6;

            if (value & 1) {
                charmActor(state, 1);
            }
        }

        actor = actor->nextCombatant;
    } while (actor != NULL);
}

void func_800E7370(func_800E78F4_t* state)
{
    vs_Actor* actor;

    for (actor = vs_battle_actors[0]; actor != NULL; actor = actor->nextCombatant) {
        int actorSlot = actor->slot;
        func_800E78F4_t* other = D_800F5878[actorSlot];
        int value = attitudeAlly;
        int linked;

        if (state->unk88 != actorSlot) {
            value = initialAttitudes[state->allegiance * 2
                                     + (actorSlot >= 1
                                         && other->allegiance < allegiancePlayer)];
        }

        linked = other->relations[state->unk88].attitude;
        state->relations[actorSlot].attitude = value;

        if (linked == attitudeUnset) {
            func_800E7370(other);
        }
    }
}

void func_800E7454(vs_Actor* actor)
{
    func_800E78F4_t* state;
    vs_Actor* other;
    int actorSlot;
    int i;

    // Potential bug in the original, needs investigating.
    // In the original, the actor is read from $s0 and the argument is not used.
    // func_8008A3A0 calls this with its loop counter (2) in $s0, not D_800F192C.
    if (D_800F58B8 == NULL) {
        return;
    }

    actorSlot = actor->slot;

    if (actor->role & (actorRoleEngagedEnemy | actorRoleModelOnly)) {
        // Potential bug in original, needs investigating.
        // The bit is subtracted, not cleared, so a bit that is not set borrows from
        // the ones above it.
        D_800F590C -= 1 << actorSlot;
    }

    for (other = vs_battle_actors[0]; other != NULL; other = other->nextCombatant) {
        state = D_800F5878[other->slot];

        if (state->leaderActorSlot == actorSlot) {
            state->leaderActorSlot = actorNone;
        }
    }

    for (i = 3; i >= 0; --i) {
        if (D_800F58BC->unk28[i] == actor) {
            D_800F58BC->unk28[i] = NULL;
        }
    }

    if (!(actor->role & (actorRoleAshley | actorRoleEngagedEnemy))) {
        return;
    }

    state = D_800F5878[actorSlot];
    func_800E5240(actorSlot);
    // Potential bug in original, needs investigating.
    // state is passed to func_800E678C before it is tested for NULL below.
    func_800E678C(state);

    if (actorSlot == 0) {
        return;
    }

    if (D_800F58BC->unk10 & (1 << actorSlot)) {
        D_800F58BC->unk10 &= ~(1 << actorSlot);
        --D_800F58BC->unk12;
    }

    actor->sfxRequest = 0;

    if (state != NULL) {
        func_800D821C(state);
        func_800DBF00(state);
        vs_main_freeHeap(state);
        D_800F5878[actorSlot] = NULL;
    }

    if (actor->actorTypeId == 172 || actor->actorTypeId == 173) {
        vs_main_freeHeap(D_800F5920);
        D_800F5920 = NULL;
    }
}

int func_800E75EC(void)
{
    if (D_800F58BC == NULL) {
        return 0;
    }

    return D_800F58BC->unk14;
}

void func_800E7608(int actorSlot)
{
    vs_Actor* actor = vs_battle_actors[0];
    func_800E78F4_t* state;

    do {
        state = D_800F5878[actor->slot];

        if (state->leaderActorSlot == actorSlot) {
            state->leaderActorSlot = actorNone;
        }

        actor = actor->nextCombatant;
    } while (actor != NULL);

    func_800D82CC(D_800F5878[actorSlot]);
}

void func_800E7660(UNUSED func_800E78F4_t* arg0)
{
    D_800F5920 = vs_main_allocHeap(sizeof *D_800F5920);
    func_800E4288(D_800F5920, sizeof *D_800F5920);
    D_800F5920->unkC = 900;
}

#endif

VS_HIDDEN(packAiState);
VS_HIDDEN(func_800E6700);
VS_HIDDEN(func_800E68EC);
VS_HIDDEN(func_800E6B24);
VS_HIDDEN(func_800E6C34);
VS_HIDDEN(func_800E6F1C);
VS_HIDDEN(func_800E7454);
VS_HIDDEN(func_800E7608);
VS_HIDDEN(func_800E685C);
VS_HIDDEN(func_800E6898);
VS_HIDDEN(func_800E68A0);
VS_HIDDEN(func_800E65DC);
VS_HIDDEN(func_800E678C);
VS_HIDDEN(func_800E6828);
VS_HIDDEN(func_800E6958);
VS_HIDDEN(func_800E6A6C);
VS_HIDDEN(func_800E7370);
VS_HIDDEN(D_800F590C);
VS_HIDDEN(D_800F5910);

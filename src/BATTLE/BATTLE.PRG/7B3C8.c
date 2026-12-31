#include "common.h"
#include "6E4CCPrivate.h"
#include "146C.h"
#include "30DB0.h"
#include "7DDDCPrivate.h"
#include "actor.h"
#include "entity.h"
#include "scratch.h"
#include "tilePosition.h"
#include "src/SLUS_010.40/memory.h"
#include <abs.h>
#include <libgte.h>
#include <memory.h>

#ifdef NON_MATCHING

void func_800DF8A4(func_800E78F4_t*);
void func_800E1908(func_800E78F4_t*);
void func_800E19FC(func_800E78F4_t*);
static int func_800E3C54(func_800E78F4_t* state);
static int func_800E3FB4(
    func_800E78F4_t* state, func_800E78F4_path_t* path, int boundX, int boundZ);
static int func_800E4084(
    func_800E78F4_t* state, func_800E78F4_path_t* path, int direction);
static u_int func_800E4604(int x, int z, vs_TilePosition tile);
static int func_800E5158(int id);

extern volatile int D_80030FE4;

extern void (*jtbl_800F1740[])(func_800E78F4_t*, int);
extern u_char D_800F1758[];

static void func_800E3BC8(func_800E78F4_t* state)
{
    int boundX = 0;
    int boundZ = 0;

    if (state->unk168.x != state->unk34.x) {
        boundX = state->unk168.x + (state->unk34.x < state->unk168.x);
    }

    if (state->unk168.z != state->unk34.z) {
        boundZ = state->unk168.z + (state->unk34.z < state->unk168.z);
    }

    // The original ORs boundX in without a mask, so a boundX of 32 or more also sets
    // bits of boundZ.
    state->unk190.boundX = boundX;
    state->unk190.boundZ = boundZ | (boundX >> 5);
}

int func_800E3C30(
    func_800E78F4_t* state, int clockwise, int counter, func_800E3D5C_t test)
{
    int result;

    if (!func_800E3C54(state)) {
        return 0;
    }

    // The original keeps $ra, state and result in the GTE registers VXY0, VXY1 and
    // VZ0 around these calls, so it overwrites them.
    result = func_800E3EAC(state, clockwise, counter, test);
    func_800E3BC8(state);

    return result;
}

int func_800E3C3C(func_800E78F4_t* state, int direction, int side, func_800E3D5C_t test)
{
    int result;

    if (!func_800E3C54(state)) {
        return 0;
    }

    // The original keeps $ra, state and result in the GTE registers VXY0, VXY1 and
    // VZ0 around these calls, so it overwrites them.
    result = func_800E3FF4(state, direction, side, test);
    func_800E3BC8(state);

    return result;
}

int func_800E3C48(func_800E78F4_t* state, int direction, func_800E3D5C_t test)
{
    int result;

    if (!func_800E3C54(state)) {
        return 0;
    }

    // The original keeps $ra, state and result in the GTE registers VXY0, VXY1 and
    // VZ0 around these calls, so it overwrites them.
    result = func_800E40F0(state, direction, test);
    func_800E3BC8(state);

    return result;
}

static int func_800E3C54(func_800E78F4_t* state)
{
    int dx = (state->unk168.x - state->unk34.x) * 128;
    int dz;

    // Potential bug in original, needs investigating.
    // The z offset is taken from bits 9 to 23 of the tile word, so half of the
    // surface byte is added to it.
    dz = ((state->unk168.z << 7) | (state->unk168.surface >> 1))
       - ((state->unk34.z << 7) | (state->unk34.surface >> 1));

    return dx * dx + dz * dz < 0x31000 && (state->unk4 & 1);
}

static void func_800E3CDC(func_800E78F4_t* state, func_800E78F4_path_t* path)
{
    vs_TileWord last;
    int stuck;
    int count;

    last.value = state->unk194;
    stuck = state->unk198 + 1;

    if (last.fields.x != state->unk34.x || last.fields.z != state->unk34.z) {
        stuck = 0;
    }

    if (stuck >= 5) {
        state->unk19A = 120;
        stuck = 0;
    }

    last.fields = state->unk34;
    state->unk194 = last.value;
    state->unk198 = stuck;
    state->unk156 = 0;
    count = 126;

    if (state->unk23 == 0) {
        if (func_800E45D4(4) == 0) {
            count = 31;
        }

        // Potential bug in original, needs investigating.
        // func_800E45D4 uses $a1 as its base register, so the path passed in is
        // replaced by 0x1F800000 here.
        *path = (func_800E78F4_path_t) { 0, 0, 0, 0, 0, 0, 0, 0, 30, 3 };
    }

    path->count = count;
}

int func_800E3D5C(func_800E78F4_t* state, func_800E3D5C_t test)
{
    int first;
    int second;
    int third;

    // The original keeps $ra, state and test in the GTE registers MAC1, SXY0 and
    // SXY1 and the first three results in IR0 to IR2, so it overwrites them.
    first = test(state, 0);
    second = test(state, 2);
    third = test(state, 4);

    return (first << 3) | (second << 2) | (third << 1) | test(state, 6);
}

static void func_800E3DDC(
    func_800E78F4_t* state, func_800E78F4_path_t* path, func_800E3D5C_t test)
{
    state->unk199 = state->unk1;

    if (path->count == 0 || path->stop || state->unk4) {
        path->stop = 0;
        path->clockwise = func_800E45D4(2);
        func_800E4180(state, 8, 1, state->unk89);
    }

    // Potential bug in original, needs investigating.
    // changed is cleared only when every field but count is 0, so the clear never
    // changes anything.
    path->visited = 0;
    path->cell = func_800E3D5C(state, test);
}

int func_800E3EAC(
    func_800E78F4_t* state, int clockwise, int counter, func_800E3D5C_t test)
{
    func_800E78F4_path_t path = state->unk190;
    int step;
    int direction;

    func_800E3DDC(state, &path, test);
    step = path.clockwise ? 2 : -2;
    direction = (counter + (((clockwise + step) & 7) == counter ? step : 4)) & 7;

    if (!test(state, direction)) {
        direction = (path.direction + step) & 7;

        if (!test(state, direction)) {
            state->unk190 = path;
            return 0;
        }
    }

    path.direction = direction;
    func_800E3CDC(state, &path);

    return func_800E3FB4(state, &path,
        state->unk34.x == state->unk168.x
            ? 0
            : state->unk34.x + (state->unk34.x < state->unk168.x),
        state->unk34.z == state->unk168.z
            ? 0
            : state->unk34.z + (state->unk34.z < state->unk168.z));
}

static int func_800E3FB4(
    func_800E78F4_t* state, func_800E78F4_path_t* path, int boundX, int boundZ)
{
    // The original ORs boundX in without a mask, so a boundX of 32 or more also sets
    // bits of boundZ.
    path->boundX = boundX;
    path->boundZ = boundZ | (boundX >> 5);
    path->unk0 = 1;
    state->unk190 = *path;

    return 1;
}

int func_800E3FF4(func_800E78F4_t* state, int direction, int side, func_800E3D5C_t test)
{
    func_800E78F4_path_t path = state->unk190;
    int step;
    int next;

    func_800E3DDC(state, &path, test);
    step = path.clockwise ? 1 : -1;

    if (step != side) {
        next = (direction + 4) & 7;

        if (!test(state, next)) {
            next = (next - step * 2) & 7;

            if (!test(state, next)) {
                state->unk190 = path;
                return 0;
            }
        }

        direction = next;
    }

    return func_800E4084(state, &path, direction);
}

static int func_800E4084(
    func_800E78F4_t* state, func_800E78F4_path_t* path, int direction)
{
    path->direction = direction;
    func_800E3CDC(state, path);

    if (path->direction & 2) {
        return func_800E3FB4(
            state, path, 0, state->unk34.z + (state->unk34.z < state->unk168.z));
    }

    return func_800E3FB4(
        state, path, state->unk34.x + (state->unk34.x < state->unk168.x), 0);
}

int func_800E40F0(func_800E78F4_t* state, int direction, func_800E3D5C_t test)
{
    func_800E78F4_path_t path = state->unk190;
    int step;
    int next;

    func_800E3DDC(state, &path, test);
    step = path.clockwise ? 2 : -2;
    next = (direction - step) & 7;

    if (!test(state, next)) {
        next = (next + 4) & 7;

        if (!test(state, next)) {
            next = (direction + 4) & 7;

            if (!test(state, next)) {
                state->unk190 = path;
                return 0;
            }
        }
    }

    return func_800E4084(state, &path, next);
}

int func_800E4180(func_800E78F4_t* state, int chance, int type, int slot)
{
    int kind = state->unk474[slot * 2];
    int timer = state->unk474[slot * 2 + 1];

    if (timer == 0) {
        if (type == 3 || chance < func_800E45D4(128)) {
            return 0;
        }

        timer = D_800F1758[type];
        kind = type;
    }

    state->unk474[slot * 2] = kind;
    state->unk474[slot * 2 + 1] = timer - 1;
    state->unk13A = 64;

    if (type == 2) {
        state->unk188 = timer >= 11 ? 1280 : 0;
    } else if (type == 1) {
        if (timer >= 53) {
            state->unk188 = 800;
        } else if (timer >= 18) {
            state->unk188 = -800;
        } else {
            state->unk188 = 0;
        }
    } else {
        return 0;
    }

    func_800DEEFC(state, 16);

    return timer >= 2;
}

void func_800E4278(func_800E78F4_t* state, int slot)
{
    // Probably unreachable, needs investigating.
    // Nothing in BATTLE.PRG calls this address or holds a pointer to it.
    state->unk474[slot * 2] = 0;
    state->unk474[slot * 2 + 1] = 0;
}

void func_800E4288(void* dst, int size)
{
    u_int* word;
    u_int count;

    if (size & ~3) {
        memset(dst, 0, size & ~3);
        return;
    }

    // Potential bug in original, needs investigating.
    // For a size of 0 to 3 the original's word count starts at 0 and is tested only
    // after the first store, so it clears 1 << 30 words from dst.
    word = dst;

    for (count = 1 << 30; count != 0; --count) {
        *word++ = 0;
    }
}

int func_800E42D4(int x, int z) { return getMovementHeight(x >> 7, z >> 7); }

int getMovementTileHeight(vs_TilePosition tile)
{
    return getMovementHeight(tile.x, tile.z);
}

// Movement compares the low 15 bits as a signed height.
static int signedMovementHeight(int height)
{
    return (height & 0x3FFF) - (height & 0x4000);
}

int getMovementHeight(int x, int z)
{
    return signedMovementHeight(getRawMovementHeight(x, z));
}

static int getRawMovementTileHeight(vs_TilePosition tile)
{
    return getRawMovementHeight(tile.x, tile.z);
}

int func_800E4318(int x, int z) { return getRawMovementHeight(x >> 7, z >> 7); }

int getRawMovementHeight(int x, int z)
{
    int cell = (*VS_SCRATCH_AT(u_short(**)[32], 0x3BC))[z][x];

    int baseHeight = (cell & 0x1FF) - (cell & 0x200);
    int offset = (cell >> 10) & 7;

    return baseHeight * 64 - offset * 128;
}

void func_800E4358(func_800E78F4_t* state)
{
    if (state->unk154[1] != 0) {
        --state->unk154[1];
    }

    if (state->unk13F != 0) {
        --state->unk13F;
    }
}

int func_800E437C(SVECTOR* from, SVECTOR* to, int angle, u_int enabled)
{
    VECTOR delta;
    VECTOR normal;
    int dot;

    if (enabled == 0) {
        return ONE;
    }

    angle = (ONE * 3 / 4 - angle) & (ONE - 1);
    delta.vx = to->vx - from->vx;
    delta.vy = 0;
    delta.vz = to->vz - from->vz;
    VectorNormal(&delta, &normal);
    dot = (normal.vx * rcos(angle) + normal.vz * rsin(angle)) >> 12;

    if (dot < -ONE) {
        return -ONE;
    }

    if (dot >= ONE) {
        return ONE;
    }

    return dot;
}

static int func_800E4478(int x, int y, int z)
{
    int height = 0;

    x >>= 7;
    z >>= 7;

    if (!((*VS_SCRATCH_AT(u_short(**)[32], 0x3BC))[z][x] & 0x2000)) {
        height = getMovementHeight(x, z);
    }

    return y < height;
}

int func_800E44E8(SVECTOR* from, SVECTOR* to, int fromOffset, int toOffset)
{
    int x;
    int y;
    int z;
    int dx;
    int dy;
    int dz;
    int i;

    // The original zero-extends `from` and `to` vx (vy and vz are signed),
    // probably a bug so vx is signed here.
    x = from->vx;
    y = from->vy - fromOffset;
    z = from->vz;
    dx = (to->vx - x) >> 4;
    dy = (to->vy - toOffset - y) >> 4;
    dz = (to->vz - z) >> 4;

    for (i = 0; i < 16; ++i) {
        x += dx;
        y += dy;
        z += dz;

        if (!func_800E4478(x, y, z)) {
            return 1;
        }
    }

    return 0;
}

int func_800E45B4(void) { return (*(volatile int*)0x1F801110 - D_80030FE4) & 0xFFFF; }

int func_800E45D4(int range)
{
    int seed = *VS_SCRATCH_AT(short*, 0x3F8) + *VS_SCRATCH_AT(int*, 0x3FC);

    *VS_SCRATCH_AT(int*, 0x3F8) = seed;

    return seed & (range - 1);
}

u_int func_800E45F4(vs_TilePosition from, vs_TilePosition to)
{
    return func_800E4604(from.x, from.z, to);
}

static u_int func_800E4604(int x, int z, vs_TilePosition tile)
{
    return func_800E4660(x - tile.x, 0, z - tile.z);
}

int func_800E4624(SVECTOR* from, SVECTOR* to, int fromOffset, int toOffset)
{
    return func_800E4660(from->vx - to->vx, from->vy + fromOffset - (to->vy + toOffset),
        from->vz - to->vz);
}

u_int func_800E4660(int x, int y, int z)
{
    SVECTOR delta;

    // The original squares these with the GTE, which reads each as a signed 16-bit
    // value. It adds the last square with a trapping add, so a sum above 0x7FFFFFFF
    // raises an overflow exception.
    delta.vx = x;
    delta.vy = y;
    delta.vz = z;

    return delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz;
}

int func_800E4690(vs_TilePosition tile, int direction)
{
    int x = tile.x;
    int z = tile.z;
    int from = getMovementHeight(x, z);
    int to = getRawMovementHeight(x + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[direction].dx,
        z + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[direction].dz);

    if (to < 0) {
        return 1;
    }

    return ABS(from - ((to << 17) >> 17)) >= 64;
}

int func_800E4764(func_800E78F4_t* state, int* target, int* mode)
{
    if (state->unk1 != 0) {
        // Potential bug in original, needs investigating.
        // With none of the four flags set, the original goes back to the 0x20 test
        // after the 0x10 test and never returns.
        for (;;) {
            if (state->unk224 & 0x20 || state->unk225 & 0x20) {
                *target = state->unk224 & 0x20 ? state->unk226 : state->unk227;
                *mode = 10;
                return 1;
            }

            if (state->unk224 & 0x10 || state->unk225 & 0x10) {
                *target = state->unk224 & 0x10 ? state->unk226 : state->unk227;
                *mode = 9;
                return 1;
            }
        }
    }

    if (state->unk224 & 0x10 || state->unk225 & 0x10) {
        *target = state->unk224 & 0x10 ? state->unk226 : state->unk227;
        *mode = 9;
        return 1;
    }

    if (state->unk224 & 0x20 || state->unk225 & 0x20) {
        *target = state->unk224 & 0x20 ? state->unk226 : state->unk227;
        *mode = 10;
        return 1;
    }

    return 0;
}

int func_800E47E4(func_800E78F4_t* state, u_int target)
{
    vs_TileWord tile;
    D_800F4538_t* entity;
    int angle;
    int dx;
    int dz;

    if (state->unkA[2] != 0) {
        return 0;
    }

    tile.value = target;
    dx = tile.fields.x - state->unk34.x;
    dz = tile.fields.z - state->unk34.z;

    if (state->unk15C < 16) {
        entity = D_800F4538[state->unk15C];
        // The original reads these positions unsigned.
        angle = ratan2((u_short)state->unk4C.vx - (u_short)entity->unk0.position.vx,
            (u_short)state->unk4C.vz - (u_short)entity->unk0.position.vz);
    } else {
        angle = D_800F4538[state->unk88]->unk0.facing;
    }

    angle = ONE * 3 / 4 - angle;

    return rsin(angle) * dz + rcos(angle) * dx < 0;
}

void func_800E48A8(func_800E78F4_t* state, int flag, int range)
{
    Actor* actor;
    int roll = func_800E45D4(range);

    if (state->unk154[1] != 0 || state->unk18C != NULL || roll >= range) {
        return;
    }

    actor = state->unk54;
    state->unk154[1] = 30;
    // Potential bug in original, needs investigating.
    // The original works out (unkB & 0xFC) | flag but stores flag itself, so
    // unkB_2 and unkB_4 take its upper bits.
    actor->unkB_0 = flag;
    actor->unkB_2 = flag >> 2;
    actor->unkB_4 = flag >> 4;
}

void func_800E48F8(func_800E78F4_t* state)
{
    if (state->unk89 == 1) {
        func_800E4904(state);
    }
}

void func_800E4904(func_800E78F4_t* state)
{
    D_800F4538_t* entity;
    VECTOR* waypoint;
    int surface;

    if (VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[state->unkE5] == NULL) {
        return;
    }

    entity = D_800F4538[state->unkE5];

    if (entity->unk0.unkA_0 || entity->unk0.unkA_3) {
        surface = entity->unk0.lastTouchedTile.surface;

        if (surface == 0) {
            state->unkF4 = entity->unk0.lastPosition.vx >> 6;
            state->unkF6 = entity->unk0.lastPosition.vz >> 6;
            return;
        }
    } else {
        surface = entity->unk0.currentTile.surface;

        if (surface < 2) {
            state->unkF4 = entity->unk0.position.vx >> 6;
            state->unkF6 = entity->unk0.position.vz >> 6;
            return;
        }
    }

    waypoint = func_8008E2D4(surface - 2);
    func_800DFA54(
        surface - 2, waypoint->vx, waypoint->vz, (vs_TilePosition*)&state->unkF4);
    state->unkF4 *= 2;
    state->unkF6 *= 2;
}

u_int probeBeyondObstacle(func_800E78F4_t* state, u_int target, int direction, int limit)
{
    vs_TileWord tile;
    int actorHeight;
    int rawHeight;
    int obstacleHeight;
    int steps;
    int i;
    int x;
    int z;
    int nx;
    int nz;

    if (*VS_SCRATCH_AT(int*, 0x3F4) == 0) {
        return 0;
    }

    tile.value = target;
    actorHeight = getMovementTileHeight(state->unk34);
    rawHeight = getRawMovementTileHeight(tile.fields);
    if (rawHeight < 0) {
        return 0;
    }

    obstacleHeight = signedMovementHeight(rawHeight);
    if (actorHeight >= obstacleHeight) {
        return 0;
    }

    if (limit == 0) {
        return 0;
    }

    // The adjacent tile counts toward the limit, but the do-while still probes
    // one tile beyond it when the limit is one.
    steps = limit - 1;
    x = tile.fields.x;
    z = tile.fields.z;
    i = 0;

    do {
        nx = x + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[direction].dx;
        nz = z + VS_SCRATCH_AT(D_800F16EC_t*, 0x3EC)[direction].dz;

        // Only the first tile below the obstacle is considered, even if rejected.
        if (getMovementHeight(nx, nz) < obstacleHeight) {
            target = (target & 0xFF00FF00) | (nz << 16) | nx;
            tile.value = target;

            if (func_800D96C8(state, state->unk34, tile.fields, direction) <= 0
                || func_800D954C(state, tile.fields) <= 0) {
                return 0;
            }

            return target;
        }

        x = nx;
        z = nz;
    } while (++i < steps);

    return 0;
}

void func_800E4B10(func_800E78F4_t* state)
{
    state->unk228 = 0;
    state->unk170 = state->unk34;
    func_800DEEFC(state, 11);
}

void func_800E4B18(func_800E78F4_t* state)
{
    state->unk228 = 0;
    state->unk170 = state->unk34;
    func_800DEEFC(state, 12);
}

void func_800E4B2C(func_800E78F4_t* state, UNUSED int arg1)
{
    if (state->unk19B != 0) {
        func_800DF8A4(state);
        return;
    }

    if (state->unk168.x == state->unk34.x && state->unk168.z == state->unk34.z) {
        func_800E2CCC(state);
        return;
    }

    state->unk17C = state->unk168.x * 128 + 64;
    state->unk180 = state->unk168.z * 128 + 64;
    func_800E19FC(state);
}

void func_800E4B70(func_800E78F4_t* state, int angle)
{
    if (state->unk1A != 0) {
        func_800E1908(state);
        return;
    }

    if (state->unk19B != 0) {
        func_800DF8A4(state);
        return;
    }

    state->unk2 = 1;
    VS_SCRATCH_AT(D_1F8003D0_t*, 0x3D0)->unk0 = 0;
    func_800E3600(state, angle & (ONE - 1), 1);
}

void func_800E4BB8(func_800E78F4_t* state)
{
    state->unk190.unk0 = 0;
    state->unk190.count = state->unk23 != 0 ? 30 : 0;
}

void func_800E4BD8(int bit)
{
    // The original picks AND or OR by the sign of the mask, so for bit 31 this sets
    // every bit of unkE and func_800E4BE0 clears every bit.
    if (D_800F58BC != NULL) {
        D_800F58BC->unkE &= ~(1 << bit);
    }
}

void func_800E4BE0(int bit)
{
    if (D_800F58BC != NULL) {
        D_800F58BC->unkE |= 1 << bit;
    }
}

void func_800E4C1C(int x, int z)
{
    if (D_800F58B8 != NULL) {
        D_800F58B8[z][x] |= 0x80;
    }
}

void func_800E4C28(int x, int z)
{
    if (D_800F58B8 != NULL) {
        D_800F58B8[z][x] &= 0xFF7F;
    }
}

void func_800E4C64(int id)
{
    func_800E78F4_t* state;

    if (id == 0) {
        return;
    }

    state = D_800F5878[id];

    if (state == NULL) {
        return;
    }

    state->unk13F = 30;
    func_800E4C8C(state);
}

void func_800E4C8C(func_800E78F4_t* state)
{
    int id;

    if (state->unk470 <= 0 || state->unk19 != 0) {
        return;
    }

    id = state->unk430[0]->unkC_0;
    state->unk38 = state->unk34;
    state->unk38.extra = id;
    state->unk40 = 900;
    state->unk3C = D_800F4538[id]->unk0.currentTile;
}

void func_800E4CE8(func_800E78F4_t* state) { VS_TILE_CLEAR(state->unk38); }

int func_800E4CF4(func_800E78F4_t* state, func_800DCAA0_t* entry, int id)
{
    func_800E78F4_t* other = D_800F5878[id];
    vs_ActionFlags flags;
    int level;
    int mask;

    if (other == NULL) {
        return 0;
    }

    level = state->unk1A4[id].unk0_6;

    if (level < 2) {
        return 0;
    }

    if (entry->unk10.unk5) {
        if (level >= 3) {
            return 0;
        }

        flags = vs_main_actions[entry->unk4_5].flagsE;

        if (!(flags.unk8 & 1)) {
            mask = (other->unk10[0] & 1) | ((other->unk10[1] & 1) << 1)
                 | ((other->unk10[2] & 1) << 2);

            if (!((flags.unk8 >> 1) & mask)) {
                return 0;
            }
        }
    }

    if (entry->unk10.unk4 && level < 3) {
        return 0;
    }

    if (id == state->unk88 && state->unk230[entry->unk4_0][entry->unk4_3].unk0_1) {
        return 0;
    }

    return 1;
}

int func_800E4DF8(func_800E78F4_t* state, int limb, int index)
{
    vs_ActorStats* stats = state->unk54->stats;
    vs_Action* action = &vs_main_actions[stats->armor[limb][index].id];
    int usable = 0;

    if (stats->limbs[limb].hp >= 2
        && (!(stats->statuses & vsBattleStatusParalysis) || ((1 << action->type) & 6))) {
        switch (action->type) {
        case actionTypeSpell:
            usable = stats->currentMP >= action->cost
                  && !(stats->statuses & vsBattleStatusSilent);
            break;

        case actionTypeBreakArt:
            usable =
                (u_short)stats->currentHP >= action->cost + (u_short)stats->maxHP / 2;
            break;

        case 4:
            usable = (short)stats->weapon.currentPp >= action->cost;
            break;

        default:
            usable = 1;
            break;
        }
    }

    state->unk230[limb][index].unk0_7 = usable;

    return usable;
}

void func_800E4F14(func_800E78F4_t* state)
{
    vs_ActorStats* stats = state->unk54->stats;
    int statuses = stats->statuses;

    state->unk10[2] = (u_short)stats->currentHP * 2 < (u_short)stats->maxHP;
    state->unk10[1] = state->unk17 != 0
                   && ((u_short)stats->currentMP < state->unk17
                       || (u_short)stats->currentMP * 2 < (u_short)stats->maxMP);
    // Potential bug in original, needs investigating.
    // The mask is loaded as 0x9E2B0 but the low half is put in with an or from
    // $zero, so Curse and EquDown (0x90000) are not tested.
    state->unk10[0] =
        (statuses
            & (vsBattleStatusMovementDown | vsBattleStatusStrDown | vsBattleStatusIntDown
                | vsBattleStatusAgiDown | vsBattleStatusParalysis | vsBattleStatusPoison
                | vsBattleStatusNumbness))
        || (state->unk17 != 0 && (statuses & vsBattleStatusSilent));
}

int func_800E4FB0(func_800E78F4_t* state, int id, UNUSED int range)
{
    // Potential bug in original, needs investigating.
    // range gets 0x80 added for an actor with unk9 10, but the original then squares
    // the 10 it compared unk9 with, so unk1E4 is always tested against 100.
    return state->unk1E4[id] > 100;
}

void func_800E4FE0(func_800E78F4_t* state, int arg1)
{
    state->unk1 = arg1;
    state->unk9 = 1;
    state->unk158 = state->unk17C;
    // The original ORs unk17C in without a mask, so its upper half also goes into
    // unk15A.
    state->unk15A = state->unk180 | (state->unk17C >> 16);
    func_800E50A0(state, 1,
        ratan2(state->unk17C - state->unk4C.vx, state->unk180 - state->unk4C.vz));
}

void func_800E5030(func_800E78F4_t* state, int range)
{
    int height = getMovementTileHeight(state->unk168);

    if (func_800E4660(state->unk168.x * 128 + 64 - state->unk4C.vx,
            height - state->unk4C.vy, state->unk168.z * 128 + 64 - state->unk4C.vz)
        < range * range) {
        func_800DEEFC(state, 0);
        return;
    }

    func_800E50A0(state, 0, 0);
}

void func_800E50A0(func_800E78F4_t* state, int arg1, int arg2)
{
    jtbl_800F1740[state->unk125 * 2 + arg1](state, arg2);
}

void func_800E50C8(void)
{
    int slot = D_800F58D4;

    do {
        slot = (slot + 1) & 0xF;
    } while (!(D_800F590C & (1 << slot)));

    D_800F58D4 = slot;
}

void func_800E5100(void)
{
    // The original saves $sp at 0x1F800378 and points $sp at 0x1F800374, so the
    // calls after this one in D_800F16BC run on a stack in the scratchpad.
}

void func_800E5110(void)
{
    // The original loads $sp back from 0x1F800378.
}

void func_800E511C(void)
{
    void (**call)(void);

    if (D_800F58B8 == NULL) {
        return;
    }

    for (call = D_800F16BC; *call != NULL; ++call) {
        (*call)();
    }
}

int func_800E5154(int id)
{
    func_800E78F4_t* copy;

    if (!func_800E5158(id)) {
        return 2;
    }

    copy = D_800F5878[id]->unk18C;

    if (copy == NULL) {
        return 2;
    }

    return copy->unk64->x != copy->unk168.x || copy->unk64->z != copy->unk168.z;
}

static int func_800E5158(int id) { return D_800F58B8 != NULL && D_800F5878[id] != NULL; }

static void func_800E51C8(int id, func_800E78F4_t* copy)
{
    vs_main_memcpy(copy, D_800F5878[id], sizeof *copy);
    copy->unk88 = id;
    copy->unkB0 = 320;
    copy->moveRange = 3;
    copy->unk190 = (func_800E78F4_path_t) { 0 };
    copy->unk19A = 0;
    copy->unk29 = 3;
    copy->unk23 = 1;
}

void func_800E5240(int id)
{
    func_800E78F4_t* state;
    func_800E78F4_t* copy;

    if (!func_800E5158(id)) {
        return;
    }

    state = D_800F5878[id];
    copy = state->unk18C;

    if (copy == NULL) {
        return;
    }

    state->unk18C = NULL;
    vs_main_freeHeapR(copy);
}

void func_800E527C(int id, int x, int z)
{
    func_800E78F4_t* state;
    func_800E78F4_t* copy;

    if (!func_800E5158(id)) {
        return;
    }

    state = D_800F5878[id];
    func_800D82CC(state);
    func_800D821C(state);
    func_800DBF00(state);
    copy = state->unk18C;

    if (copy == NULL) {
        copy = vs_main_allocHeapR(sizeof *copy);

        if (copy == NULL) {
            return;
        }

        state->unk18C = copy;
        func_800E4288(copy, sizeof *copy);
    } else {
        // Potential bug in original, needs investigating.
        // The original passes state itself here, so when unk18C is already set state
        // is copied onto itself and reset in place of the copy.
        copy = state;
    }

    func_800E51C8(state->unk88, copy);
    // The original ORs x in without a mask, so a negative x also sets every bit of
    // unk162.
    copy->unk160 = x;
    copy->unk162 = z | (x >> 16);
}

void func_800E5308(void)
{
    Actor* actor;
    func_800E78F4_t* copy;
    D_800F4538_t* entity;
    vs_TileWord tile;
    u_short x;
    u_short z;
    int distance;

    func_800E65DC();
    // The original saves $sp at 0x1F800378 and points $sp at 0x1F800374 for the
    // loop, so it runs on a stack in the scratchpad.
    actor = vs_battle_actors[0];

    do {
        if (actor->unk8 & 0xC0) {
            continue;
        }

        // The original does not test the state for NULL, so a missing state reads
        // unk18C from address 0x18C.
        copy = VS_SCRATCH_AT(func_800E78F4_t**, 0x37C)[actor->slot]->unk18C;
        *VS_SCRATCH_AT(int*, 0x3FC) = func_800E45B4();

        if (copy == NULL) {
            continue;
        }

        copy->unk19A = 0;

        if (copy->unk156 != 0) {
            --copy->unk156;
        }

        if (copy->unk190.count != 0) {
            --copy->unk190.count;
        }

        copy->unk6 = 1;
        copy->unk1 = 0;
        copy->unk15C = 16;
        copy->unk2 = 0;
        copy->unk3 = 0;
        entity = D_800F4538[actor->slot];
        // Potential bug in original, needs investigating.
        // The original clears the low two bits of byte 3 of the actor, the top byte of
        // next, which is 0x80 or 0 and so is left as it was.
        copy->unk34 = entity->unk0.currentTile;
        copy->unk4C = entity->unk0.position;
        x = entity->unk0.position.vx;
        z = entity->unk0.position.vz;
        copy->unk120 = ((z >> 6) << 16) | (x >> 6);
        copy->unk132[0] = D_800F58B8[copy->unk34.z][copy->unk34.x] & 0xF;
        copy->unk154[0] = copy->unk132[0];
        *VS_SCRATCH_AT(int*, 0x3D0) = 0;

        if (copy->unk125 == 0) {
            distance = func_800E4660(copy->unk160 - x, 0, copy->unk162 - z);

            if (distance >= 0x400) {
                if (copy->unk19B != 0) {
                    func_800DF8A4(copy);
                    continue;
                }

                copy->unk17C = copy->unk160;
                copy->unk180 = copy->unk162;
                tile.value = (copy->unk160 >> 7) | ((copy->unk162 >> 7) << 16);
                copy->unk168 = tile.fields;
                // Potential bug in original, needs investigating.
                // The original also works out ratan2 of the offset to the target and
                // passes it in $a1, which func_800E19FC does not take.
                func_800E19FC(copy);
                continue;
            }
        } else if (copy->unk168.x != copy->unk34.x || copy->unk168.z != copy->unk34.z) {
            tile.value = (copy->unk160 >> 7) | ((copy->unk162 >> 7) << 16);
            copy->unk168 = tile.fields;
            func_800E50A0(copy, 0, 0);
            continue;
        }

        func_800DEEFC(copy, 0);
        func_800E5240(copy->unk88);
    } while ((actor = actor->next) != NULL);

    func_800D9538();
}

#endif

VS_HIDDEN(func_800E527C);
VS_HIDDEN(func_800E4C1C);
VS_HIDDEN(func_800E4C28);
VS_HIDDEN(func_800E5154);
VS_HIDDEN(func_800E45B4);
VS_HIDDEN(func_800E511C);
VS_HIDDEN(func_800E5308);
VS_HIDDEN(func_800E4BD8);
VS_HIDDEN(func_800E3C30);
VS_HIDDEN(func_800E3C3C);
VS_HIDDEN(func_800E3C48);
VS_HIDDEN(func_800E3D5C);
VS_HIDDEN(func_800E3EAC);
VS_HIDDEN(func_800E3FF4);
VS_HIDDEN(func_800E40F0);
VS_HIDDEN(func_800E4180);
VS_HIDDEN(func_800E4288);
VS_HIDDEN(func_800E42D4);
VS_HIDDEN(getMovementTileHeight);
VS_HIDDEN(getMovementHeight);
VS_HIDDEN(func_800E4318);
VS_HIDDEN(getRawMovementHeight);
VS_HIDDEN(func_800E4358);
VS_HIDDEN(func_800E437C);
VS_HIDDEN(func_800E44E8);
VS_HIDDEN(func_800E45D4);
VS_HIDDEN(func_800E45F4);
VS_HIDDEN(func_800E4624);
VS_HIDDEN(func_800E4660);
VS_HIDDEN(func_800E4690);
VS_HIDDEN(func_800E4764);
VS_HIDDEN(func_800E47E4);
VS_HIDDEN(func_800E48A8);
VS_HIDDEN(func_800E48F8);
VS_HIDDEN(func_800E4904);
VS_HIDDEN(probeBeyondObstacle);
VS_HIDDEN(func_800E4B10);
VS_HIDDEN(func_800E4B18);
VS_HIDDEN(func_800E4B2C);
VS_HIDDEN(func_800E4B70);
VS_HIDDEN(func_800E4BB8);
VS_HIDDEN(func_800E4BE0);
VS_HIDDEN(func_800E4C8C);
VS_HIDDEN(func_800E4CE8);
VS_HIDDEN(func_800E4CF4);
VS_HIDDEN(func_800E4DF8);
VS_HIDDEN(func_800E4F14);
VS_HIDDEN(func_800E4FB0);
VS_HIDDEN(func_800E4FE0);
VS_HIDDEN(func_800E5030);
VS_HIDDEN(func_800E50A0);
VS_HIDDEN(func_800E50C8);
VS_HIDDEN(func_800E5100);
VS_HIDDEN(func_800E5110);
VS_HIDDEN(func_800E5240);

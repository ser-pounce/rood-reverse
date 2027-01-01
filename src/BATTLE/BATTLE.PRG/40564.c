#include "common.h"
#include "mpdPrivate.h"
#include "40564Private.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "44F14Private.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "battleUnk.h"
#include "entity.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/sound.h"
#include "scratch.h"
#include "tilePosition.h"
#include <abs.h>

typedef struct {
    u_char* unk0;
    u_char* unk4;
    u_short unk8[0];
} func_800AD494_t;

enum FadeClutMode {
    fadeClutDeathAnimation,
    fadeClutToBlack,
    fadeClutImmediateWhite,
    fadeClutTeleportOut,
    fadeClutTeleportIn,
    fadeClutCubeDespawn,
    fadeClutImmediateBlack,
};

void func_800AA984(int, short, int);
void func_800AAA88(int arg0, SVECTOR* arg1, int arg2);
void func_800AA290(int, vs_TilePosition*, int, int);
void func_800AA490(int, vs_TilePosition*, int, int);
static int fadeClutColors(u_short*, int, int, enum FadeClutMode, u_short*);

extern u_char D_800F2450[];
extern u_char D_800E8F2C;

static inline DR_MOVE* vs_battlePacketBegin(void) { return VS_SCRATCH->nextPrim; }
static inline void vs_battlePacketEnd(DR_MOVE* p) { VS_SCRATCH->nextPrim = p + 1; }

static func_800AAE9C_t D_800E90D4[][28] = {
    { { 1, 2 }, { 3, 2 }, { 4, 1 }, { 5, 2 }, { 4, 1 }, { 3, 1 }, { 1, 1 }, { 2, 1 },
        { 3, 1 }, { 4, 1 }, { 6, 2 }, { 4, 1 }, { 1, 1 }, { 3, 1 }, { 4, 1 }, { 5, 2 },
        { 4, 1 }, { 3, 1 }, { 4, 1 }, { 5, 2 }, { 4, 1 }, { 3, 1 }, { 1, 1 }, { 5, 2 },
        { 4, 1 }, { 3, 1 }, { 2, 1 }, { 0, 0 } },
    { { 1, 1 }, { 2, 1 }, { 3, 1 }, { 4, 1 }, { 5, 2 }, { 4, 1 }, { 3, 1 }, { 9, 2 },
        { 3, 1 }, { 8, 1 }, { 6, 2 }, { 8, 2 }, { 4, 2 }, { 8, 1 }, { 9, 2 }, { 4, 1 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 4, 1 }, { 5, 1 }, { 3, 1 }, { 8, 1 }, { 9, 1 }, { 8, 1 }, { 5, 1 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
        { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }
};

static func_800AAE9C_t D_800E917C[][8] = {
    { { 1, 100 }, { 2, 1 }, { 3, 2 }, { 2, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 50 }, { 2, 1 }, { 3, 1 }, { 4, 1 }, { 5, 50 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
};

// Inlined copy of 3A1A0 func_800A4A24
static inline SVECTOR* func_800A4A24(int id)
{
    SVECTOR platforms[4];
    SVECTOR* result;
    int count;
    int i;

    id -= 2;
    count = func_8008D2C0(platforms);

    for (i = 0; i < count; ++i) {
        if (platforms[i].pad == id) {
            // BUG: returns stack variable
            result = &platforms[i];
            return result;
        }
    }

    return NULL;
}

MpdTile* getWalkableTileAtPosition(SVECTOR* arg0, int arg1)
{
    int temp_s1 = arg0->vx / 128;
    int temp_s0 = arg0->vz / 128;
    MpdTile* temp_v0 = getRoomTile(temp_s1, temp_s0, arg1);

    if (temp_v0 == NULL) {
        return NULL;
    }

    temp_s1 = arg0->vx - (temp_s1 << 7);
    temp_s0 = arg0->vz - (temp_s0 << 7);

    // BUG: potentially unhandled values
    switch (temp_v0->shape) {
    case tileShapeFull:
        return temp_v0;

    case tileShapeTriangle0:
        if ((temp_s1 + temp_s0) > 0x80) {
            return NULL;
        }
        return temp_v0;

    case tileShapeTriangle1:
        if ((temp_s1 - temp_s0) > 0) {
            return NULL;
        }
        return temp_v0;

    case tileShapeTriangle2:
        if ((temp_s1 + temp_s0) < 0x80) {
            return NULL;
        }
        return temp_v0;

    case tileShapeTriangle3:
        if ((temp_s1 - temp_s0) < 0) {
            return NULL;
        }
        return temp_v0;

    case tileShapeBlocked:
        return NULL;
    }
}

int func_800A8E84(vs_ShpModel* actor, SVECTOR* position)
{
    D_1F8003BC_t* scratch = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    int i;

    if (actor->unk0.unkF != 0) {
        return 1;
    }

    if (actor->unk5AC_11) {
        return 1;
    }

    if (actor->unk5AC_12) {
        return 1;
    }

    for (i = 2; i < 17; ++i) {
        vs_ShpModel* other = vs_battle_shpModels[i];
        int radius;

        if (other == NULL || other == actor) {
            continue;
        }

        if (other->unk0.disabled || (other->inactive) || other->unk0.unk13 == 0xFC
            || other->unk0.unkB_0 == 2 || scratch->excluded[i]) {
            continue;
        }

        radius = other->unk640;

        if (other->unk0.position.vx + radius < position->vx
            || position->vx < other->unk0.position.vx - radius
            || other->unk0.position.vz + radius < position->vz
            || position->vz < other->unk0.position.vz - radius
            || other->unk0.position.vy < actor->unk0.position.vy - actor->unk642
            || actor->unk0.position.vy < other->unk0.position.vy - other->unk642) {
            continue;
        }

        return 0;
    }

    return 1;
}

int func_800A8FD4(vs_ShpModel* actor, SVECTOR* motion)
{
    D_1F8003BC_t* scratch = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    D_1F8003BC_t* clear;
    vs_ShpModel** entry;
    int i;
    int radius;
    int minX;
    int maxX;
    int minY;
    int minZ;
    int maxZ;

    for (i = 16, clear = (D_1F8003BC_t*)((u_char*)scratch + 16); i >= 0; --i) {
        clear->excluded[0] = 0;
        clear = (D_1F8003BC_t*)((u_char*)clear - 1);
    }

    if (actor->unk5AC_11) {
        return actor->unk5AC_11 << 11;
    }

    radius = actor->unk640;
    minY = actor->unk0.position.vy - actor->unk642;
    minX = actor->unk0.position.vx - radius;
    maxX = actor->unk0.position.vx + radius;
    minZ = actor->unk0.position.vz - radius;
    maxZ = actor->unk0.position.vz + radius;
    i = 2;

    if (actor->unk5AC_3) {
        minY -= 128;
    }

    for (entry = &vs_battle_shpModels[i]; i < 17; ++entry) {
        vs_ShpModel* other = *entry;
        int otherRadius;
        int dx;
        int dz;
        int oldDistance;

        if (other != NULL
            && !(other->unk0.disabled || (other->inactive) || other->unk0.unk13 == 0xFC
                 || other->unk0.unkB_0 == 2)) {
            otherRadius = other->unk640;

            if (!(other->unk0.position.vx + otherRadius < minX
                    || maxX < other->unk0.position.vx - otherRadius
                    || other->unk0.position.vz + otherRadius < minZ
                    || maxZ < other->unk0.position.vz - otherRadius
                    || other->unk0.position.vy < minY
                    || actor->unk0.position.vy
                           < other->unk0.position.vy - other->unk642)) {
                scratch->excluded[i] = 1;
                dx = other->unk0.position.vx - actor->unk0.position.vx;
                dx *= dx;
                dz = other->unk0.position.vz - actor->unk0.position.vz;
                dz *= dz;
                oldDistance = dx + dz;
                dx = other->unk0.position.vx - (actor->unk0.position.vx + motion->vx);
                dx *= dx;
                dz = other->unk0.position.vz - (actor->unk0.position.vz + motion->vz);
                dz *= dz;
                dx += dz;
                ++i;

                if (dx < oldDistance) {
                    return 0;
                }

                continue;
            }
        }

        ++i;
    }

    return 1;
}

int func_800A91DC(u_int arg0, u_int arg1, int arg2)
{
    UNUSED int _[2];
    int i;

    int var_t2 = ONE;
    int var_t3 = 0;

    for (i = 0; i < 16; ++i) {
        Cube* temp_v1 = vs_battle_cubes[i];
        if ((temp_v1 != NULL) && !(temp_v1->unk0.disabled)
            && ((arg2 == 0) || (temp_v1->unk0.unk1A == 0))
            && (temp_v1->unk0.unk12 == actorSlotNone)
            && (temp_v1->cubeState.carrierActorSlot == temp_v1->unk0.unk12)
            && (temp_v1->unk0.currentTile.x == arg0)
            && (temp_v1->unk0.currentTile.z == arg1)
            && (var_t2 >= temp_v1->unk0.position.vy)) {
            var_t2 = temp_v1->unk0.position.vy;
            var_t3 = i;
        }
    }

    if (var_t3 == 0) {
        return 0;
    }

    return var_t3;
}

inline int func_800A92B8(u_int arg0, u_int arg1)
{
    int var_t0;
    int i;

    var_t0 = 0xBB8;
    D_800F49F8 = 0;

    for (i = 0; i < 16; ++i) {

        Cube* temp_v1 = vs_battle_cubes[i];

        if (temp_v1 == NULL) {
            continue;
        }

        if (!temp_v1->unk0.disabled && (temp_v1->unk0.currentTile.x == arg0)
            && (temp_v1->unk0.currentTile.z == arg1) && !temp_v1->unk0.unk9_0
            && (temp_v1->unk0.unk1A != 0xFE) && (temp_v1->unk0.position.vy < var_t0)) {

            var_t0 = temp_v1->unk0.position.vy;
            D_800F49F8 = i;
        }
    }

    var_t0 -= 128;

    if (var_t0 > 0) {
        var_t0 = 0;
    }

    return var_t0;
}

int func_800A9378(int arg0, int arg1, int arg2, int arg3)
{
    SVECTOR sp10[4];
    int count;
    int i;

    D_800F49F4 = 0;
    count = func_8008D2C0(sp10);

    if (count == 0) {
        return 0;
    }

    for (i = 0; i < count; ++i) {
        if ((arg0 >= sp10[i].vx + 64) || (arg0 < sp10[i].vx - 64)) {
            continue;
        }

        if ((arg2 >= sp10[i].vz + 64) || (arg2 < sp10[i].vz - 64)) {
            continue;
        }

        switch (arg3) {
        case 0:
            if (sp10[i].vy < arg1 - 256) {
                continue;
            }
            break;

        case 1:
            if (sp10[i].vy < arg1 - 256) {
                return sp10[i].vy + 96;
            }
            continue;

        case 2:
            if ((sp10[i].vy >= arg1) || (sp10[i].vy < arg1 - 128)) {
                continue;
            }
            break;

        case 3:
            if ((sp10[i].vy >= arg1) || (sp10[i].vy < arg1 - D_800F4B00)) {
                continue;
            }
            return sp10[i].vy + 96;
        }

        D_800F49F4 = sp10[i].pad + 2;
        return sp10[i].vy;
    }

    return 0;
}

int func_800A9530(vs_ShpModel* actor, SVECTOR* offset)
{
    int position = actor->unk63C;
    int direction = D_800F49F9 >> 1;
    int edge;
    int surface;
    int distance;

    actor->unk1800 = direction * (ONE / 4);

    if (actor->unk0.unkC_0) {
        SVECTOR* platform = func_800A4A24(actor->unk0.unkC_0);

        edge = 65;

        if (direction < 2) {
            position = -position;
        } else {
            edge = -65;
        }

        if (direction & 1) {
            position += actor->unk0.position.vx;
            edge += platform->vx;
            offset->vx = edge - position;
        } else {
            position += actor->unk0.position.vz;
            edge += platform->vz;
            offset->vz = edge - position;
        }
    } else {
        edge = 0;

        if (direction < 2) {
            position = -position;
        } else {
            edge = 127;
        }

        if (direction & 1) {
            position += actor->unk0.position.vx;
            offset->vx = edge - (position & 127);
        } else {
            position += actor->unk0.position.vz;
            offset->vz = edge - (position & 127);
        }

        if (offset->vx > 32) {
            offset->vx -= 64;
        }

        if (offset->vx < -32) {
            offset->vx += 64;
        }

        if (offset->vz > 32) {
            offset->vz -= 64;
        }

        if (offset->vz < -32) {
            offset->vz += 64;
        }

        if (actor->unk5AC_28) {
            offset->vy += 12;
        }

        offset->vy += 8;
    }

    surface = actor->unk0.unkC_0;
    actor->unk0.unkC_0 = 0;
    actor->unk0.position.vx += offset->vx;
    actor->unk0.position.vz += offset->vz;
    distance = rsin(ONE / 8);
    distance *= actor->unk63C;
    distance /= ONE;
    func_800A70DC(actor, distance);
    actor->unk0.position.vx -= offset->vx;
    actor->unk0.position.vz -= offset->vz;
    actor->unk0.unkC_0 = surface;

    if (actor->unk5AC_12) {
        actor->unk5AC_12 = 0;
        return 0;
    }

    return 1;
}

void moveActorToTile(int arg0, vs_TilePosition* arg1, int arg2, int arg3)
{
    int angle;

    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (arg2 == 0 && arg3 == 0) {

        func_800AA290(arg0, arg1, -1, 0);

        angle = arg1->extra;
        angle <<= 4;
        angle %= ONE;
        angle -= actor->unk0.facing;

        func_800AA984(arg0, (short)angle, 0);

        actor->unk5AC_0 = 0;
        actor->unk0.currentTile.x = arg1->x;
        actor->unk0.currentTile.surface = arg1->surface;
        actor->unk0.currentTile.z = arg1->z;
    } else {
        if (arg3 == -1) {
            actor->unk5C6 = actor->unk5C0;
        } else {
            actor->unk5C6 = arg3;
        }

        if (arg2 == -1) {
            actor->unk5C4 = actor->unk5C2;
        } else {
            actor->unk5C4 = arg2;
        }

        func_800AA490(arg0, arg1, -1, actor->unk5C6);

        actor->unk5EC.vec.vx = (arg1->x * 128) + 64;
        actor->unk5EC.vec.vz = (arg1->z * 128) + 64;
        actor->unk5EC.vec.vy = func_800A6EE8(&actor->unk5EC.vec, 0, 0, 1);
        angle = 0x8000;

        if (arg1->extra == 0xFF) {
            actor->unk5EC.vec.pad = angle;
        } else {
            actor->unk5EC.vec.pad = arg1->extra * 16;
        }

        actor->unk5AC_0 = 1;
        actor->unk5AC_2 = 0;
    }
}

void moveActorToCoordinate(int actorSlot, SVECTOR* target, int arg2, int arg3)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    int angle;
    int dz;

    if (arg2 == 0 && arg3 == 0) {
        u_short facing = target->pad;

        if (facing == 0x8000) {
            angle = target->vx - actor->unk0.position.vx;
            dz = target->vz - actor->unk0.position.vz;

            if (angle == 0 && dz == 0) {
                angle = (short)facing;
            } else {
                angle = ONE * 3 / 4 - ratan2(dz, angle);
                angle &= 0xFFF;
            }

            angle = (short)angle;
            actor->unk0.facing = angle;
        } else {
            actor->unk0.facing = facing;
        }

        actor->unk0.unk18 = 0;
        slideActorToCoordinate(actorSlot, target, 0);
        return;
    }

    angle = target->vx - actor->unk0.position.vx;
    dz = target->vz - actor->unk0.position.vz;

    if (angle == 0 && dz == 0) {
        u_short facing = target->pad;

        if (facing == 0x8000) {
            return;
        }

        angle = (short)facing;
    } else {
        angle = ONE * 3 / 4 - ratan2(dz, angle);
        angle &= 0xFFF;
    }

    angle = (short)angle;
    turnActorToFacing(actorSlot, angle, arg3);

    if (arg2 == -1) {
        actor->unk5C4 = actor->unk5C2;
    } else {
        actor->unk5C4 = arg2;
    }

    if (arg3 == -1) {
        actor->unk5C6 = actor->unk5C0;
    } else {
        actor->unk5C6 = arg3;
    }

    actor->unk5EC.vec.vx = target->vx;
    actor->unk5EC.vec.vz = target->vz;
    angle = (u_short)target->vy;

    if (angle == 0x8000) {
        angle = func_8008DA24(target->vx, target->vz);
        angle <<= 17;
        angle >>= 17;
        // BUG: passes the x tile twice
        dz = func_800A92B8(target->vx / 128, target->vx / 128);

        if (dz != 0) {
            angle = dz;
        }

        actor->unk5EC.vec.vy = angle;
    } else {
        actor->unk5EC.vec.vy = angle;
    }

    actor->unk5EC.vec.pad = target->pad;
    actor->unk5AC_0 = 1;
    actor->unk5AC_2 = 0;
}

void slideActorToTile(int arg0, vs_TilePosition* arg1, int arg2)
{
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (arg2 == -1) {
        func_800AA290(arg0, arg1, -1, temp_s0->unk5C2);
    } else {
        func_800AA290(arg0, arg1, -1, arg2);
    }

    temp_s0->unk0.currentTile.x = arg1->x;
    temp_s0->unk0.currentTile.surface = arg1->surface;
    temp_s0->unk0.currentTile.z = arg1->z;
}

void turnActorToFaceTile(int arg0, vs_TilePosition* arg1, int arg2)
{
    vs_ShpModel* new_var = vs_battle_shpModels[arg0];

    if (arg2 == -1) {
        func_800AA490(arg0, arg1, -1, new_var->unk5C0);
    } else {
        func_800AA490(arg0, arg1, -1, arg2);
    }
}

void func_800A9D24(int arg0, SVECTOR* arg1, int arg2)
{
    u_short temp_s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    if (arg2 == -1) {
        func_800AA698(arg0, arg1, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C2;
    temp_s1->unk5C2 = arg2;

    func_800AA698(arg0, arg1, -1);

    temp_s1->unk5C2 = temp_s0;
}

void slideActorToCoordinate(int arg0, SVECTOR* arg1, int arg2)
{
    SVECTOR sp10;
    u_short temp_s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    sp10.vx = arg1->vx - temp_s1->unk0.position.vx;
    sp10.vy = arg1->vy - temp_s1->unk0.position.vy;
    sp10.vz = arg1->vz - temp_s1->unk0.position.vz;

    if (arg2 == -1) {
        func_800AA698(arg0, &sp10, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C2;
    temp_s1->unk5C2 = arg2;

    func_800AA698(arg0, &sp10, -1);

    temp_s1->unk5C2 = temp_s0;
}

void turnActorToRelativeFacing(int arg0, short arg1, int arg2)
{
    u_short temp_s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    if (arg2 == -1) {
        func_800AA984(arg0, arg1, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C0;
    temp_s1->unk5C0 = arg2;

    func_800AA984(arg0, arg1, -1);

    temp_s1->unk5C0 = temp_s0;
}

void turnActorToFacing(int arg0, short arg1, int arg2)
{
    u_short temp_s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    arg1 -= temp_s1->unk0.facing;

    if (arg1 > ONE / 2) {
        arg1 -= ONE;
    }

    if (arg1 < -ONE / 2) {
        arg1 += ONE;
    }

    if (arg2 == -1) {
        func_800AA984(arg0, arg1, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C0;
    temp_s1->unk5C0 = arg2;

    func_800AA984(arg0, arg1, -1);

    temp_s1->unk5C0 = temp_s0;
}

void func_800A9F64(int arg0, SVECTOR* arg1, int arg2)
{
    u_short temp_s0;

    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    if (arg2 == -1) {
        func_800AAA88(arg0, arg1, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C0;
    temp_s1->unk5C0 = arg2;

    func_800AAA88(arg0, arg1, -1);

    temp_s1->unk5C0 = temp_s0;
}

void func_800A9FD0(int arg0, SVECTOR* arg1, int arg2)
{
    SVECTOR sp10;
    int temp_s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    sp10.vx = arg1->vx - temp_s1->unk0.unk24;

    if (sp10.vx > ONE / 2) {
        sp10.vx -= ONE;
    }

    if (sp10.vx < -ONE / 2) {
        sp10.vx += ONE;
    }

    sp10.vy = arg1->vy - temp_s1->unk0.facing;

    if (sp10.vy > ONE / 2) {
        sp10.vy -= ONE;
    }

    if (sp10.vy < -ONE / 2) {
        sp10.vy += ONE;
    }

    sp10.vz = arg1->vz - temp_s1->unk0.unk28;

    if (sp10.vz > ONE / 2) {
        sp10.vz -= ONE;
    }

    if (sp10.vz < -ONE / 2) {
        sp10.vz += ONE;
    }

    if (arg2 == -1) {
        func_800AAA88(arg0, &sp10, -1);
        return;
    }

    temp_s0 = temp_s1->unk5C0;
    temp_s1->unk5C0 = arg2;

    func_800AAA88(arg0, &sp10, -1);

    temp_s1->unk5C0 = temp_s0;
}

void func_800AA108(int arg0, vs_TilePosition* arg1, int arg2, int arg3)
{
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0 != NULL) {

        temp_s0->unk5C4 = arg2;

        if ((arg2 == 0) && (arg3 == 0)) {
            int temp_a1;

            func_800AA290(arg0, arg1, -1, 0);

            temp_a1 = arg1->extra;
            temp_a1 *= 0x10;
            temp_a1 %= 0x1000;
            temp_a1 -= temp_s0->unk0.facing;

            func_800AA984(arg0, temp_a1, 0);
            temp_s0->unk5AC_0 = 0;
        } else {
            func_800AA490(arg0, arg1, arg3, temp_s0->unk5C0);
            temp_s0->unk5AC_0 = 1;
        }

        temp_s0->unk0.currentTile.x = arg1->x;
        temp_s0->unk0.currentTile.surface = arg1->surface;
        temp_s0->unk0.currentTile.z = arg1->z;
        temp_s0->unk5AC_2 = 1;
    }
}

void func_800AA218(int arg0, vs_TilePosition* arg1, int arg2)
{
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0 != NULL) {
        func_800AA290(arg0, arg1, arg2, temp_s0->unk5C2);
        temp_s0->unk0.currentTile.x = arg1->x;
        temp_s0->unk0.currentTile.surface = arg1->surface;
        temp_s0->unk0.currentTile.z = arg1->z;
    }
}

void func_800AA290(int arg0, vs_TilePosition* arg1, int arg2, int arg3)
{
    SVECTOR target;
    int dist;
    int temp;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (actor == NULL) {
        return;
    }

    target.vx = arg1->x * 128 + 64;
    target.vz = arg1->z * 128 + 64;
    actor->unk0.unk34.vx = target.vx - actor->unk0.position.vx;
    actor->unk0.unk34.vz = target.vz - actor->unk0.position.vz;
    actor->unk0.unk34.vy = func_800A6EE8(&target, 0, 0, 4) - actor->unk0.position.vy;

    if ((actor->unk0.unk34.vx == 0) && (actor->unk0.unk34.vz == 0)
        && (actor->unk0.unk34.vy == 0)) {
        return;
    }

    if (arg2 == 0) {
        actor->unk0.unk1A = 0;
    move:
        addVector(&actor->unk0.position, &actor->unk0.unk34);
        return;
    }

    if (arg2 == -1) {
        temp = actor->unk0.unk34.vx;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist = temp;
        temp = actor->unk0.unk34.vz;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist += temp;
        temp = actor->unk0.unk34.vy;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist = SquareRoot0(dist + temp) * arg3;
        temp = dist / 128;
        actor->unk0.unk1A = temp;
        if (dist & 0x7F) {
            actor->unk0.unk1A = temp + 1;
        }
        if (actor->unk0.unk1A == 0u) {
            goto move;
        }
        return;
    }

    actor->unk0.unk1A = arg2;
}

void func_800AA454(int arg0, vs_TilePosition* arg1, int arg2)
{
    func_800AA490(arg0, arg1, arg2, vs_battle_shpModels[arg0]->unk5C0);
}

void func_800AA490(int arg0, vs_TilePosition* arg1, int arg2, int arg3)
{
    int angle;
    int dz;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (actor == NULL) {
        return;
    }

    angle = arg1->x - actor->unk0.currentTile.x;
    dz = arg1->z - actor->unk0.currentTile.z;

    if (angle == 0 && dz == 0) {
        angle = arg1->extra * 16;
    } else {
        angle = 0xC00 - ratan2(dz, angle);
        angle %= ONE;
    }

    angle -= actor->unk0.facing;

    if (angle >= ONE / 2) {
        angle -= ONE;
    }

    if (angle < -ONE / 2) {
        angle += ONE;
    }

    actor->unk0.unk3E = angle;
    actor->unk0.unk3C = 0;
    actor->unk0.unk40 = 0;

    if (angle == 0) {
        return;
    }

    if (arg2 == 0) {
        actor->unk0.unk18 = 0;
    turn:
        actor->unk0.facing = (actor->unk0.facing + actor->unk0.unk3E) & 0xFFF;
        return;
    }

    if (arg2 == -1) {
        if (angle < 0) {
            angle = -angle;
        }
        angle *= arg3;
        actor->unk0.unk18 = angle / ONE;
        if (angle & 0xFFF) {
            actor->unk0.unk18 = angle / ONE + 1;
        }
        if (actor->unk0.unk18 == 0) {
            goto turn;
        }
        return;
    }

    actor->unk0.unk18 = arg2;
}

void func_800AA600(int arg0, SVECTOR* arg1, int arg2) { func_800AA698(arg0, arg1, arg2); }

void func_800AA620(int arg0, SVECTOR* arg1, int arg2)
{
    SVECTOR sp10;
    vs_ShpModel* temp_a3 = vs_battle_shpModels[arg0];

    if (temp_a3 != NULL) {
        sp10.vx = arg1->vx - temp_a3->unk0.position.vx;
        sp10.vy = arg1->vy - temp_a3->unk0.position.vy;
        sp10.vz = arg1->vz - temp_a3->unk0.position.vz;

        func_800AA698(arg0, &sp10, arg2);
    }
}

void func_800AA698(int arg0, SVECTOR* arg1, int arg2)
{
    int dist;
    int temp;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (actor == NULL) {
        return;
    }

    actor->unk0.unk34.vx = arg1->vx;
    actor->unk0.unk34.vy = arg1->vy;
    actor->unk0.unk34.vz = arg1->vz;

    if (arg2 == 0) {
        actor->unk0.unk1A = 0;
    move:
        actor->unk0.position.vx += arg1->vx;
        actor->unk0.position.vy += arg1->vy;
        actor->unk0.position.vz += arg1->vz;
        actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
        actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
        return;
    }

    if (arg2 == -1) {
        temp = actor->unk0.unk34.vx;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist = temp;
        temp = actor->unk0.unk34.vz;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist += temp;
        temp = actor->unk0.unk34.vy;
        temp *= temp;
        if (temp < 0) {
            temp = -temp;
        }
        dist = SquareRoot0(dist + temp) * actor->unk5C2;
        actor->unk0.unk1A = dist / 128;
        if (dist & 0x7F) {
            actor->unk0.unk1A = dist / 128 + 1;
        }
        if (actor->unk0.unk1A == 0u) {
            goto move;
        }
        return;
    }

    actor->unk0.unk1A = arg2;
}

void func_800AA82C(int arg0, short arg1, int arg2) { func_800AA984(arg0, arg1, arg2); }

void func_800AA850(int arg0, short arg1, int arg2)
{
    short temp_a1;
    short var_v1;
    vs_ShpModel* temp_v0 = vs_battle_shpModels[arg0];

    if (temp_v0 == NULL) {
        return;
    }

    temp_a1 = arg1 - temp_v0->unk0.facing;
    var_v1 = temp_a1;

    if (temp_a1 > ONE / 2) {
        var_v1 = temp_a1 - ONE;
    }

    if (var_v1 < -ONE / 2) {
        var_v1 += ONE;
    }

    func_800AA984(arg0, var_v1, arg2);
}

void func_800AA8D0(int arg0, short arg1, int arg2)
{
    int arg2_2;
    int var_v0;
    vs_ShpModel* temp_v0 = vs_battle_shpModels[arg0];

    if (temp_v0 == NULL) {
        return;
    }

    arg1 -= temp_v0->unk0.facing;

    if (arg1 > ONE / 2) {
        arg1 -= ONE;
    }

    if (arg1 < -ONE / 2) {
        arg1 += ONE;
    }

    var_v0 = arg1;

    var_v0 = ABS(var_v0);
    arg2 = ABS(arg2);

    arg2_2 = var_v0 / arg2;

    if ((var_v0 % arg2) != 0) {
        ++arg2_2;
    }

    func_800AA984(arg0, arg1, arg2_2);
}

void func_800AA984(int arg0, short arg1, int arg2)
{
    int m;
    vs_ShpModel* a = vs_battle_shpModels[arg0];

    if (a == NULL) {
        return;
    }

    m = arg1;
    a->unk0.unk3E = m;
    a->unk0.unk3C = 0;
    a->unk0.unk40 = 0;

    if (arg2 == 0) {
        short sum;
        a->unk0.unk18 = 0;
    recenter:
        sum = (u_short)a->unk0.facing + a->unk0.unk3E;
        a->unk0.facing = sum;
        a->unk0.facing = sum % ONE;
    } else if (arg2 == -1) {
        int speed;

        if (m < 0) {
            m = -m;
        }

        speed = m * a->unk5C0;
        a->unk0.unk18 = speed / ONE;

        if (speed & 0xFFF) {
            a->unk0.unk18 = (speed / ONE) + 1;
        }

        if (a->unk0.unk18 != 0) {
            return;
        }

        goto recenter;

    } else {
        a->unk0.unk18 = arg2;
    }
}

void func_800AAA68(int arg0, SVECTOR* arg1, int arg2) { func_800AAA88(arg0, arg1, arg2); }

void func_800AAA88(int arg0, SVECTOR* arg1, int arg2)
{
    vs_ShpModel* a = vs_battle_shpModels[arg0];
    int m;

    a->unk0.unk3C = arg1->vx;
    a->unk0.unk3E = arg1->vy;
    a->unk0.unk40 = arg1->vz;

    if (arg2 == 0) {
        a->unk0.unk18 = 0;
    recenter:
        a->unk0.unk24 += a->unk0.unk3C;
        a->unk0.facing += a->unk0.unk3E;
        a->unk0.unk28 += a->unk0.unk40;
        a->unk0.unk24 &= 0xFFF;
        a->unk0.facing &= 0xFFF;
        a->unk0.unk28 &= 0xFFF;
    } else if (arg2 == -1) {
        m = ABS(a->unk0.unk3C);

        if (m < ABS(a->unk0.unk3E)) {
            m = ABS(a->unk0.unk3E);
        }

        if (m < ABS(a->unk0.unk40)) {
            m = ABS(a->unk0.unk40);
        }

        m *= a->unk5C0;
        a->unk0.unk18 = m / ONE;

        if (m & 0xFFF) {
            a->unk0.unk18 = (m / ONE) + 1;
        }

        if (a->unk0.unk18 != 0) {
            return;
        }

        goto recenter;

    } else {
        a->unk0.unk18 = arg2;
    }
}

void setActorScale(int arg0, SVECTOR* arg1, int arg2)
{
    vs_ShpModel* temp_a3 = vs_battle_shpModels[arg0];

    if (temp_a3 != NULL) {

        if (arg2 == 0) {
            temp_a3->unk5C8 = 0;
            temp_a3->unk0.unk2C = arg1->vx;
            temp_a3->unk0.unk2E = arg1->vy;
            temp_a3->unk0.unk30 = arg1->vz;
            return;
        }

        temp_a3->unk0.unk44.vx = arg1->vx - temp_a3->unk0.unk2C;
        temp_a3->unk0.unk44.vy = arg1->vy - temp_a3->unk0.unk2E;
        temp_a3->unk0.unk44.vz = arg1->vz - temp_a3->unk0.unk30;

        if (temp_a3->unk0.unk44.vx == 0 && temp_a3->unk0.unk44.vy == 0
            && temp_a3->unk0.unk44.vz == 0) {
            temp_a3->unk5C8 = 0;
            return;
        }

        temp_a3->unk5C8 = arg2;
    }
}

void func_800AAC80(RECT* arg0, int arg1, int arg2)
{
    DR_MOVE* drMove = VS_SCRATCH->nextPrim;
    SetDrawMove(drMove, arg0, arg1, arg2);
    func_8007A824(drMove);
    VS_SCRATCH->nextPrim = drMove + 1;
}

void func_800AACDC(void)
{
    void* new_var;
    RECT sp10;
    DR_MOVE* temp_s0;

    sp10.x = 470;
    sp10.y = 384;
    sp10.w = 18;
    sp10.h = 36;

    new_var = VS_SCRATCH;
    temp_s0 = VS_SCRATCH->nextPrim;
    new_var = (void*)0x10;

    SetDrawMove(temp_s0, &sp10, 16, 400);
    func_8007A824(temp_s0);

    VS_SCRATCH->nextPrim = temp_s0 + 1;
}

int func_800AAD4C(int actorSlot, int index, int value, int mode)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    D_800F4538_unk180C* slot;

    if (actor == NULL) {
        return -1;
    }

    if (index >= 2) {
        return -1;
    }

    if (mode == 1 && value == 0) {
        return 0;
    }

    slot = &actor->unk180C[index];

    switch (mode) {
    case 0:
        slot->unk0_4 = 0;
        break;

    case 1:
        if (slot->unk0_4 == 1 && slot->unk0_0 == value) {
            return 0;
        }

        slot->unk0_0 = value;
        slot->unk2 = 0;

        slot->unk3 = (index == 1) ? actorSlot * 10 : 0;

        slot->unk0_4 = mode;
        break;

    case 2:
        switch (slot->unk0_4) {
        case 0:
            break;

        case 1:
            slot->unk0_4 = 2;
            break;

        case 2:
            slot->unk0_4 = 1;
            break;
        }
        break;
    }

    return 0;
}

int func_800AAE9C(vs_ShpModel* actor)
{
    int i;

    if (D_800F2450[D_800E8F2C] == 0) {
        return 0;
    }

    for (i = 0; i < 2; ++i) {
        D_800F4538_unk180C* slot = &actor->unk180C[i];
        func_800AAE9C_t* p;

        if (slot->unk0_0 == 0) {
            continue;
        }

        switch (slot->unk0_4) {
        case 2:
            continue;

        case 0:
            if (slot->unk1 == 1) {
                slot->unk0_0 = 0;
                continue;
            }
            // Fallthrough
        case 1:
            if (i == 0) {
                p = &D_800E90D4[slot->unk0_0 - 1][slot->unk2];
            } else {
                p = &D_800E917C[slot->unk0_0 - 1][slot->unk2];
            }

            ++slot->unk3;

            if (p->unk1 < slot->unk3) {
                slot->unk3 = 0;
                ++slot->unk2;
                ++p;

                if (p->unk0 == 0) {
                    slot->unk2 = 0;
                    p = (i == 0) ? D_800E90D4[slot->unk0_0 - 1]
                                 : D_800E917C[slot->unk0_0 - 1];
                }
            }

            if (p->unk0 == 0) {
                return;
            }

            slot->unk1 = p->unk0;
            break;
        }

        func_800AB098(actor, i, slot->unk1 - 1);
    }

    // BUG: no return value, in practice it isn't read by the only caller.
}

void func_800AB098(vs_ShpModel* actor, int index, int frame)
{
    TexMapAnimation fallback;
    RECT rect;
    DR_MOVE* packet;
    TexMapAnimation* animation;
    TexMapOverlay* overlay;
    int srcX;
    int srcY;
    int dstX;
    int width;
    int height;
    int x;
    int y;
    int row;
    int py;

    if (actor->unk183E[D_800E8F2C] == 0xFF) {
        return;
    }

    animation = &actor->unk1804[index];

    if (animation->columns == 0) {
        fallback.overlay = index ? 7 : 5;
        fallback.x = actor->unk614[index].x;
        fallback.y = actor->unk614[index].y;
        fallback.columns = actor->unk614[index].columns;

        if (fallback.columns == 0) {
            return;
        }

        animation = &fallback;
    }

    srcX = animation->x;
    srcY = animation->y;
    overlay = &actor->texMapOverlays[animation->overlay - 1];
    dstX = overlay->x;
    width = overlay->w;
    height = overlay->h;

    if (!(actor->unk5AC_27)) {
        srcX /= 4;
        width /= 4;
        dstX /= 4;
    } else {
        srcX /= 2;
        width /= 2;
        dstX /= 2;
    }

    srcX += (frame % animation->columns) * width;
    srcY += (frame / animation->columns) * height;
    srcY += actor->unk183E[D_800E8F2C];
    packet = vs_battlePacketBegin();
    x = D_800E8F30[actor->unk5BB * 2];
    y = D_800E8F30[actor->unk5BB * 2 + 1];
    row = D_800E8F90[actor->unk5BB];
    py = overlay->y;
    frame = D_800F2450[D_800E8F2C] & 15;
    setRECT(&rect, (frame * 64) + srcX, srcY + 256, width, height);
    srcY = (y * 256) + (row * 64) + py;
    SetDrawMove(packet, &rect, dstX + (x * 64), srcY);
    func_8007A824(packet);
    vs_battlePacketEnd(packet);
}

void func_800AB2AC(int arg0)
{

    if (arg0 == D_800E8F2C) {
        int i;

        for (i = 0; i < 17; ++i) {
            vs_ShpModel* temp_s0 = vs_battle_shpModels[i];
            if ((temp_s0 != NULL) && (temp_s0->unk183E[arg0] != 0xFF)) {
                func_800AB098(temp_s0, 0, 0);
                func_800AB098(temp_s0, 1, 0);
            }
        }
    }
}

void func_800AB358(int index, u_char* script)
{
    RECT rect;
    DR_MOVE* packet;
    vs_ShpModel* actor = vs_battle_shpModels[index];
    TexMapOverlay* overlay;
    int srcX;
    int srcY;
    int dstX;
    int width;
    int height;
    int x;
    int y;
    int row;
    int py;

    if (D_800F2450[D_800E8F2C] == 0) {
        return;
    }

    srcX = script[2];
    srcY = script[3];
    srcY += actor->unk183E[D_800E8F2C];
    overlay = &actor->texMapOverlays[script[1]];
    dstX = overlay->x;
    width = overlay->w;
    height = overlay->h;

    if (!(actor->unk5AC_27)) {
        srcX /= 4;
        width /= 4;
        dstX /= 4;
    } else {
        srcX /= 2;
        width /= 2;
        dstX /= 2;
    }

    packet = vs_battlePacketBegin();
    x = D_800E8F30[actor->unk5BB * 2];
    y = D_800E8F30[actor->unk5BB * 2 + 1];
    row = D_800E8F90[actor->unk5BB];
    py = overlay->y;
    setRECT(
        &rect, ((D_800F2450[D_800E8F2C] & 15) * 64) + srcX, srcY + 256, width, height);
    SetDrawMove(packet, &rect, dstX + (x * 64), (y * 256) + (row * 64) + py);
    func_8007A824(packet);
    vs_battlePacketEnd(packet);
}

void func_800AB4F0(vs_ShpModel* actor)
{
    int originX = D_800E8F30[actor->unk5BB * 2] * 64;
    int originY =
        (D_800E8F30[actor->unk5BB * 2 + 1] * 256) + (D_800E8F90[actor->unk5BB] * 64);
    int i;
    int height;

    for (i = 0; i < 4; ++i) {
        D_800F4538_unk61C* bounds = &actor->unk61C[i];
        D_800F4538_unk181C* scroll;
        TexMapOverlay* overlay;
        RECT rect;
        DR_MOVE* packet;
        int x;
        int y;
        int width;
        int scrollX;
        int scrollY;
        int dx;
        int dy;
        int minX;
        int maxX;
        int maxY;
        int dstX;

        if (bounds->w == 0) {
            continue;
        }

        scroll = &actor->unk181C[i];
        scroll->timer += vs_gametime_vblanksPerFrame / 2;

        if (scroll->timer <= scroll->interval) {
            continue;
        }

        scroll->timer = 0;
        overlay = &actor->texMapOverlays[i];

        // BUG: height is read before it is first set
        if (bounds->w == 0 || bounds->w == height) {
            continue;
        }

        width = overlay->w;
        scrollX = scroll->x;
        dx = scroll->dx;
        scrollY = scroll->y;
        dy = scroll->dy;
        minX = bounds->x;
        height = overlay->h;
        x = scrollX + dx;
        y = scrollY + dy;
        maxX = minX + bounds->w;
        maxY = bounds->y + bounds->h;

        if (maxX < x + width || x < minX) {
            if (bounds->unk6_0) {
                x -= dx * 2;
                scroll->dx = -scroll->dx;
            } else {
                x = minX;
            }
        }

        if (maxY < y + height || y < bounds->y) {
            if (bounds->unk6_0) {
                y -= scroll->dy * 2;
                scroll->dy = -scroll->dy;
            } else {
                y = bounds->y;
            }
        }

        scroll->x = x;
        scroll->y = y;

        if (!(actor->unk5AC_27)) {
            x /= 4;
            width /= 4;
            dstX = overlay->x >> 2;
        } else {
            x /= 2;
            width /= 2;
            dstX = overlay->x >> 1;
        }

        rect.x = originX + x;
        packet = vs_battlePacketBegin();
        rect.y = originY + y;
        rect.w = width;
        rect.h = height;
        SetDrawMove(packet, &rect, originX + dstX, originY + overlay->y);
        func_8007A824(packet);
        vs_battlePacketEnd(packet);
    }
}

void func_800AB788(vs_ShpModel* actor, Cube* object, int arg2)
{
    D_800F4538_unk64* state;
    int count;
    int value;
    int i;
    UNUSED int _[2];

    if (actor == NULL) {
        count = 16;
        state = &object->unk0.unk64;
    } else {
        count = 160;

        if (!(actor->unk5AC_27)) {
            count = 16;
        }

        state = &actor->unk0.unk64;
    }

    value = state->unk1;

    if (vs_gametime_vblanksPerFrame == 4) {
        if (!(state->unk2 & 2)) {
            value += 2;

            if (value >= 16) {
                state->unk2 |= 2;
            }
        } else {
            value -= 2;

            if (value <= 0) {
                state->unk2 &= ~2;
            }
        }
    }

    if (!(state->unk2 & 2)) {
        value += 2;

        if (value >= 16) {
            state->unk2 |= 2;
        }
    } else {
        value -= 2;

        if (value <= 0) {
            state->unk2 &= ~2;
        }
    }

    state->unk1 = value;

    for (i = 0; i < count; ++i) {
        int r;
        int g;
        int b;
        int color = (actor == NULL) ? object->unk12C[i] : actor->unk1424[i];

        if (color == 0) {
            continue;
        }

        r = color & 31;
        g = (color >> 5) & 31;
        b = (color >> 10) & 31;
        color &= 0x8000;

        if (value == 16) {
            r += 8;

            if (r > 31) {
                r = 31;
            }

            g += 18;

            if (g > 31) {
                g = 31;
            }

            b += 30;
        } else {
            r -= value / 2;

            if (r < 0) {
                r = 0;
            }

            g += value / 2;

            if (g > 31) {
                g = 31;
            }

            b += value;
        }

        if (b > 31) {
            b = 31;
        }

        if (actor == NULL) {
            object->unk14C[i] = color | (b << 10) | (g << 5) | r;
        } else {
            actor->unk16A4[i] = color | (b << 10) | (g << 5) | r;
        }
    }

    if (actor == NULL) {
        vs_main_loadClut(object->unk14C, 31, object->unk0.unkF * 16, count);
    } else {
        vs_main_loadClut(actor->unk16A4, actor->unk0.unkF + 22, 0, count);
    }
}

void func_800AB9A4(void* entity)
{
    vs_ShpModel* actor = entity;
    SVECTOR p0;
    SVECTOR p1;
    u_short* frames;
    Cube* object;
    u_short* colors;
    int count;
    vs_WepModel* wep;
    u_short* reference;
    int doubleClut;
    int step;
    enum FadeClutMode mode;
    int changed;
    int i;
    int value;
    int offset;
    int n;
    u_short* ref;

    if (actor->unk0.unk9_0 < 6 && actor->unk0.unkA_0) {

        int ref = rsin(ONE / 8) * actor->unk63C;

        ref /= ONE;

        func_800A70DC(actor, ref);
        func_800A7524(actor, &actor->unk0.unk34);

        actor->unk0.unk34.vx /= 2;
        actor->unk0.unk34.vz /= 2;

        func_800AC690(actor->unk0.unkF, actor);

        if (actor->unk0.unkA_0 >= 4 && actor->unk0.unkF != 0) {

            func_800AD494(actor, 0xAB, &frames);

            if (frames != NULL) {
                actor->inactive = 0;

                vs_battle_setActorAnimation(actor->unk0.unkF, 0x47, 0, 8);

                actor->inactive = 1;
            }
        }
    }

    step = vs_gametime_vblanksPerFrame / 2;

    if (actor->unk0.unk8_7) {

        if (actor->unk5AC_27) {
            doubleClut = 1;
            count = 0xA0;
        } else {
            doubleClut = 0;
            count = 0x10;
        }

        colors = &actor->unk1424[0xA0 + doubleClut];
        reference = &actor->unk1424[doubleClut];

    } else {
        object = (Cube*)actor;
        doubleClut = 0;
        count = 0x10;
        colors = object->unk14C;
        reference = object->unk12C;

        if (actor->unk0.unk9_0 == 2) {
            step *= 2;
        }
    }

    switch (actor->unk0.unk9_0) {
    case 2:
        mode = fadeClutDeathAnimation;
        changed = 0;
    fade:
        changed |= fadeClutColors(colors, count - doubleClut, step, mode, reference);

        if (actor->unk0.unk8_7) {
            for (i = 0; i < 2; ++i) {

                wep = vs_battle_wepModels[actor->unk0.unkF * 2 + i];

                if (wep != NULL) {
                    n = wep->nClutColors;
                    ref = wep->unk440;
                    changed |= fadeClutColors(wep->unk500, n, step, mode, ref);
                }
            }
        }

        if (actor->unk0.unk9_0 == 3 && !changed) {

            *(int*)&actor->unk0.unk54 = 0x404040;

            fadeClutColors(
                colors, count - doubleClut, step, fadeClutImmediateWhite, reference);

            if (actor->unk0.unk8_7) {
                for (i = 0; i < 2; ++i) {

                    wep = vs_battle_wepModels[actor->unk0.unkF * 2 + i];

                    if (wep != NULL) {
                        n = wep->nClutColors;
                        ref = wep->unk440;
                        fadeClutColors(wep->unk500, n, step, fadeClutImmediateWhite, ref);
                    }
                }
            }
        }

    load:
        if (actor->unk0.unk8_7) {

            vs_main_loadClut(&actor->unk1424[0xA0], actor->unk0.unkF + 4, 0, count);

            for (i = 0, offset = 0xA0; i < 2; ++i, offset += 0x30) {

                wep = vs_battle_wepModels[actor->unk0.unkF * 2 + i];

                if (wep != NULL) {
                    wep->unk9_0 = actor->unk0.unk9_0;
                    vs_main_loadClut(
                        wep->unk500, actor->unk0.unkF + 4, offset, wep->nClutColors);
                }
            }
        } else {
            vs_main_loadClut(object->unk14C, 31, object->unk0.unkF * 16, 16);
        }

        if (!changed) {

            ++actor->unk0.unk9_0;

            if (actor->unk0.unk8_7) {
                for (i = 0; i < 2; ++i) {

                    wep = vs_battle_wepModels[actor->unk0.unkF * 2 + i];

                    if (wep != NULL) {
                        wep->unk9_0 = actor->unk0.unk9_0;
                    }
                }
            }
        }
        break;

    case 3:
        changed = 0;
        mode = fadeClutToBlack;

        goto fade;

    case 4:
        if (actor->unk5AC_3) {

            object = vs_battle_cubes[actor->unk0.unk13];

            getActorPoint(object->unk0.unk12, 0xF0, &p0, 1);
            getActorPoint(object->unk0.unk12, 0xF1, &p1, 1);

            object->unk0.position.vx = actor->unk0.position.vx;
            object->unk0.position.vz = actor->unk0.position.vz;
            object->unk0.position.vy = (p0.vy + p1.vy) / 2 + 60;
            object->unk0.facing = (object->unk0.facing + actor->unk0.facing) & 0xFFF;
            object->unk0.unk1A = 0xFC;
            *(int*)&object->unk0.unk34 = 0;
            object->unk0.unk12 = actorSlotNone;
            actor->unk5AC_3 = 0;
            D_800F4B19 = actor->unk0.unk13;
        }

        changed = 0;
        value = actor->unk0.unk54.r - step * 4;

        if (value < 0) {
            value = 0;
        }

        if (value != 0) {
            changed = 1;
        }

        i = actor->unk6F2;
        i += step * 2;
        actor->unk0.unk54.r = value;
        actor->unk0.unk54.g = value;
        actor->unk0.unk54.b = value;

        if (i > 64) {
            i = 64;
        }

        if (i != 64) {
            changed = 1;
        }

        actor->unk6F2 = i;

        goto load;

    case 6:
        mode = fadeClutTeleportOut;
        changed = ++actor->unk0.unk54.cd < 15;
        i = actor->unk6F2;
        i += step * 2;

        if (i > 64) {
            i = 64;
        }

        actor->unk6F2 = i;

        goto fade;

    case 7:
        changed = 0;
        mode = fadeClutToBlack;
        i = actor->unk6F2;
        i += step * 2;

        if (i > 64) {
            i = 64;
        }

        actor->unk6F2 = i;

        goto fade;

    case 9:
        changed = 0;
        mode = fadeClutImmediateWhite;
        actor->unk0.unk54.r = 0xFF;
        actor->unk0.unk54.g = 0xFF;
        actor->unk0.unk54.b = 0xFF;

        goto fade;

    case 10:
        changed = 0;
        i = actor->unk6F2;
        i -= step * 2;
        value = actor->unk6F1;
        mode = fadeClutTeleportIn;

        if (i < value) {
            i = value;
        }

        if (i != value) {
            changed = 1;
        }

        actor->unk6F2 = i;
        changed |= func_800AC0D4(&actor->unk0.unk54.r, &actor->unk0.unk58.r, -step * 8);

        goto fade;

    case 11:
        actor->unk0.unk9_0 = 0;
        break;

    case 12:
        changed = 0;
        mode = fadeClutCubeDespawn;
        goto fade;

    case 14:
        actor->unk6F2 = 64;
        mode = fadeClutImmediateBlack;
        changed = 0;
        goto fade;

    case 1:
    case 5:
    case 8:
    case 13:
    case 15:
        break;
    }
}

int func_800AC0D4(u_char* arg0, u_char* arg1, int arg2)
{
    int i;
    int var_t0 = 0;

    for (i = 0; i < 3; ++i) {
        if (arg2 < 0) {
            if (*arg1 < *arg0) {
                var_t0 = 1;
                *arg0 += arg2;
                if (*arg0 < *arg1) {
                    *arg0 = *arg1;
                }
            }
        } else {
            if (*arg0 < *arg1) {
                var_t0 = 1;
                *arg0 += arg2;
                if (*arg1 < *arg0) {
                    *arg0 = *arg1;
                }
            }
        }
        ++arg0;
        ++arg1;
    }

    return var_t0;
}

static int fadeClutColors(
    u_short* colors, int count, int amount, enum FadeClutMode mode, u_short* reference)
{
    int i;
    int changed = 0;
    int baseR;
    int baseG;
    int baseB;
    int delta;

    for (i = 0; i < count; ++i, ++colors, ++reference) {
        int b = *colors;
        int r = b & 31;
        int g = (b >> 5) & 31;

        b = (b >> 10) & 31;

        switch (mode) {
        case fadeClutDeathAnimation:
            delta = amount * 2;
            r -= delta;

            if (r < 0) {
                r = 0;
            }

            g -= delta;

            if (g < 0) {
                g = 0;
            }

            r |= g << 5;

            if (r != 0) {
                changed = 1;
            }

            r |= b << 10;
            *colors = r | ~0x7FFF;
            break;

        case fadeClutToBlack:
            delta = amount * 4;
        fade:
            b -= delta;

            if (b < 0) {
                b = 0;
            }

            r -= delta;

            if (r < 0) {
                r = 0;
            }

            g -= delta;

            if (g < 0) {
                g = 0;
            }

            r |= g << 5;
            r |= b << 10;

            if (r != 0) {
                changed = 1;
            }

            *colors = r | ~0x7FFF;
            break;

        case fadeClutImmediateWhite:
            *colors = 0xFFFF;
            break;

        case fadeClutTeleportOut:
            r += amount;

            if (r >= 32) {
                r = 31;
            }

            g += amount * 2;

            if (g >= 32) {
                g = 31;
            }

            b += amount * 2;

            if (b >= 32) {
                b = 31;
            }

            r |= g << 5;
            r |= b << 10;
            *colors = r | ~0x7FFF;
            break;

        case fadeClutTeleportIn:
            baseB = *reference;
            r -= amount * 2;
            baseR = baseB & 31;
            baseG = (baseB >> 5) & 31;
            baseB = (baseB >> 10) & 31;

            if (r < baseR) {
                r = baseR;
            }

            g -= amount * 2;

            if (g < baseG) {
                g = baseG;
            }

            b -= amount * 2;

            if (b < baseB) {
                b = baseB;
            }

            r |= g << 5;
            r |= b << 10;

            if (r != (*reference & 0x7FFF)) {
                changed = 1;
            }

            *colors = (*reference & 0x8000) | r;
            break;

        case fadeClutCubeDespawn:
            delta = amount;
            goto fade;

        case fadeClutImmediateBlack:
            *colors = 0x8000;
            break;
        }
    }

    return changed;
}

void fadeActor(int actorSlot, int preset)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

    switch (preset) {
    case 0:
        actor->unk0.unk9_0 = 14;
        break;
    case 1:
        actor->unk0.unk9_0 = 6;
        break;
    case 2:
        actor->unk0.unk9_0 = 9;
        break;
    }
    if (actor->unk17FD > 1) {
        fadeActor(actor->unk17FD, preset);
    }
}

void func_800AC440(vs_ShpModel* arg0, int arg1, int arg2)
{
    int sp10;
    int i;
    Bone* temp_s2 = &arg0->unk0.unk68->skeleton[arg1];

    for (i = 0; i < 2; ++i) {
        if (arg2 == 0) {
            if (arg0->unk18D0[i] == arg1) {
                arg0->unk18D0[i] = 0;
                temp_s2->unkC = 0;
                return;
            }
        } else if (arg0->unk18D0[i] == 0) {
            func_800A1720(arg0->unk0.unkF, arg1, &arg0->unk1890[i], &sp10);
            temp_s2->unkC = i + 1;
            arg0->unk18D0[i] = arg1;
            return;
        }
    }
}

void func_800AC500(vs_ShpModel* arg0)
{
    int i;

    arg0->unk18D0[0] = 0;
    arg0->unk18D0[1] = 0;

    for (i = 0; i < arg0->unk0.nBones; ++i) {
        arg0->unk0.unk68->skeleton[i].unkC = 0;
    }
}

void processActorMove(int arg0, vs_ShpModel* arg1)
{

    switch (arg1->unk5AC_0) {
    case 1:
        if (arg1->unk0.unk18 == 0) {

            if (arg1->unk0.unkA_5) {
                vs_battle_setActorAnimation(arg0, 0x1F, 0, 8);
            } else {
                vs_battle_setActorAnimation(arg0, arg1->unk6E5, 0, 8);
            }

            if (!(arg1->unk5AC_2)) {
                slideActorToCoordinate(arg0, &arg1->unk5EC.vec, arg1->unk5C4);
            } else {
                func_800AA620(arg0, &arg1->unk5EC.vec, arg1->unk5C4);
            }

            arg1->unk5AC_0 = 2;
        }
        break;

    case 2:
        if (arg1->unk0.unk1A == 0u) {
            u_short facing;

            vs_battle_setActorAnimation(arg0, 1, 0, 8);

            facing = arg1->unk5EC.vec.pad;

            if (facing != 32768) {
                facing = facing & 0xFFF;
                if ((arg1->unk5AC_2) == 0) {
                    turnActorToFacing(arg0, facing, arg1->unk5C6);
                } else {
                    func_800AA850(arg0, facing, arg1->unk5C6);
                }
            }
            arg1->unk5AC_0 = 0;
        }
        break;
    }
}

static inline int getJumpAnimationIndex(vs_ShpModel* actor)
{
    if (actor->unk0.unk9_0) {
        return 3;
    }

    if (actor->unk0.unkA_6) {
        return 4;
    }

    if (actor->unk0.unkA_5) {
        return 5;
    }

    if (actor->unk5AC_3) {
        return 6;
    }

    return actor->unk5B0_0 & 3;
}

void func_800AC690(int actorSlot, vs_ShpModel* actor)
{
    SVECTOR* position;
    int jumpIndex = getJumpAnimationIndex(actor);
    int state = actor->unk0.unkA_0;

    switch (state) {
    case 2:
        if (actor->unk0.unk11 > 0) {

            actor->unk0.unk11 -= vs_gametime_vblanksPerFrame / 2;

            if (actor->unk0.unk11 < 2) {
                vs_battle_setActorAnimation(actorSlot, D_800E92E8[jumpIndex], 0, 8);
                actor->unk0.unk11 = 0;
            }

            break;
        }

        if (actor->unk181A == 0) {
            actor->unk0.unk34.vy = -30;
        }

        actor->unk5B7 = 0;
        actor->unk0.unkA_0 = 3;

        if (actor->unk0.unkC_0) {
            func_8008C49C(actor->unk0.unkC_0 - 2, -1);
            actor->unk0.unkC_0 = 0;
        }

        break;

    case 3: {
        int limit;
        int y;
        int top;

        if (actor->unk0.unk11 > 0) {

            actor->unk0.unk11 -= vs_gametime_vblanksPerFrame / 2;

            if (actor->unk0.unk11 > 0) {
                break;
            }

            vs_battle_setActorAnimation(actor->unk0.unkF, 0x2F, 0, 8);

            actor->unk0.unk11 = 0;
        }

        if (actor->unk0.unkA_6) {
            y = vs_gametime_vblanksPerFrame / 2;
            actor->unk5B7 += y;
            limit = 7;
            y = actor->unk5B7 >> 1;
            actor->unk5B7 -= y * 2;
        } else {
            limit = 9;
            y = (vs_gametime_vblanksPerFrame / 2) * state;
        }

        actor->unk0.unk34.vy += y;

        if (actor->unk0.unk34.vy < 0) {
            int floor = func_8008DD0C(actor->unk0.position.vx, actor->unk0.position.vz);
            int ground;

            y = 1;
            floor <<= 17;
            floor >>= 17;

            if (actorSlot != 0) {
                y = 3;
                D_800F4B00 = actor->menuCameraHeightOffset + 0x40;
            }

            ground = func_800A9378(actor->unk0.position.vx, actor->unk0.position.vy,
                actor->unk0.position.vz, y);

            if (ground != 0 && floor < ground) {
                floor = ground;
            }

            top = actor->unk0.position.vy + actor->unk0.unk34.vy - 0xC0;

            if (top < floor) {

                actor->unk0.unk34.vy = -actor->unk0.unk34.vy;

                if (actorSlot != 0) {
                    actor->unk0.unk34.vx = 0;
                    actor->unk0.unk34.vz = 0;
                    actor->unk181A = 0;

                    func_800E4C28(actor->unk5EC.tile.x, actor->unk5EC.tile.z);
                }
            }
        }

        y = actor->unk0.unk34.vy;

        if (y <= limit) {
            if (y >= -limit) {
                vs_battle_setActorAnimation(actorSlot, D_800E92F0[jumpIndex], 0, 16);
            }
        } else {
            vs_battle_setActorAnimation(actorSlot, D_800E92F8[jumpIndex], 0, 8);
        }

        switch (actor->unk181A) {
        case 0:
            if (actor->unk0.unk34.vy < 0) {
                goto airborne;
            }

            break;

        case 1:
        stopAtTarget: {
            short speedX = actor->unk0.unk34.vx;
            short speedZ;

            if (speedX != 0) {
                int nextX = actor->unk0.position.vx + speedX;
                int hit;

                if (speedX > 0) {
                    hit = actor->unk1814 < nextX;
                } else {
                    hit = nextX < actor->unk1814;
                }

                if (hit) {
                    actor->unk0.unk34.vx = 0;
                }
            }

            speedZ = actor->unk0.unk34.vz;

            if (speedZ != 0) {
                int nextZ = actor->unk0.position.vz + speedZ;
                int hit;

                if (speedZ > 0) {
                    hit = actor->unk1818 < nextZ;
                } else {
                    hit = nextZ < actor->unk1818;
                }

                if (hit) {
                    actor->unk0.unk34.vz = 0;
                }
            }

            break;
        }

        case 2:
            --actor->unk1816;

            if (actor->unk0.unk34.vy < 0) {
                goto airborne;
            }

            y = func_800A9378(actor->unk0.position.vx + actor->unk0.unk34.vx,
                actor->unk0.position.vy + actor->unk0.unk34.vy,
                actor->unk0.position.vz + actor->unk0.unk34.vz, 2);

            if (D_800F49F4 != 0 && D_800F49F4 != actor->unk5EC.tile.surface) {

                actor->unk6E4 = D_800F49F4;
                actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
                actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
                actor->unk0.currentTile.surface = 0;

                func_8008C49C(D_800F49F4 - 2, actorSlot);
                func_8008C49C(D_800F49F4 - 2, -1);

                D_800F49F4 = 0;

                func_800E6764(actorSlot);
                goto land;
            }

            if (actor->unk1816 > 0) {
                goto airborne;
            }

            goto stopAtTarget;

        default:
            break;
        }

        position = &actor->unk0.position;

        y = func_800A6EE8(position, actor->unk0.unk34.vx, actor->unk0.unk34.vz, 1);

        if (y == 3000 && D_800E9278[D_800F49F0->unk0_0] == 20
            && actor->unk0.position.vy <= 0
            && actor->unk0.position.vy + actor->unk0.unk34.vy >= 0) {
            func_8006F450(position);
        }

        top = actor->unk0.position.vy + actor->unk0.unk34.vy;

        if (top >= y) {

            if (D_800F49F4 != 0 && y - top < -0x80) {
                actor->unk0.unk34.vx = 0;
                actor->unk0.unk34.vz = 0;
            } else {
                int drop;

            land:
                if (D_800F49F8 != 0 && vs_battle_cubes[D_800F49F8]->unk0.unk1A != 0) {
                    actor->unk0.position.vy =
                        vs_battle_cubes[D_800F49F8]->unk0.position.vy - 0x80;
                    break;
                }

#ifdef NON_MATCHING
                actor->unk6EE = 0;
                actor->unk6EF = 0;
#else
                *(short*)&actor->unk6EE = 0;
#endif
                actor->unk0.unkC_0 = D_800F49F4;
                actor->unk0.currentTile.surface = D_800F49F4;
                actor->unk5AC_28 = D_800F49F8;
                actor->unk0.unk34.vy = y - actor->unk0.position.vy;
                actor->unk0.unkA_0 = 4;

                func_800AA698(actorSlot, &actor->unk0.unk34, 0);

                drop = actor->unk0.position.vy - actor->unk0.lastPosition.vy;
                drop /= 64;
                actor->unk0.unk11 = 0;

                if (y < 3000
                    && (actor->unk0.unkF != 0 || !actor->unk0.unk9_0
                        || actor->unk0.unk9_0 >= 6)) {

                    if (drop >= 4) {

                        func_800AE828(actorSlot, actor, 0x42);

                        if (drop >= 6 && actorSlot == 0) {
                            actor->unk0.unk11 = 8;
                        }
                    } else {
                        func_800AE828(actorSlot, actor, 0x41);
                    }
                }

                actor->unk181A = 0;
                actor->unk5AC_26 = 0;

                vs_battle_setActorAnimation(actorSlot, D_800E9300[jumpIndex], 0, 8);

                break;
            }
        }

    airborne:
        func_800AA698(actorSlot, &actor->unk0.unk34, 0);
        break;
    }

    case 4:
        if (actor->unk0.unkA_5) {
            actor->unk0.unkA_5 = 0;
            actor->unk0.unkA_6 = 0;
        }

        func_800ACF54(actor);

        actor->unk0.unk11 -= vs_gametime_vblanksPerFrame / 2;

        if (actor->unk0.unk11 < 0) {
            actor->unk0.unk11 = 0;
        }

        if (actor->unk0.unk11 != 0) {
            break;
        }

        actor->unk6EC = 0;

        if (actor->unk0.unkF != 0) {

            if (!actor->unk0.unkA_6 && actor->unk5CC != 0) {
                break;
            }

            if (jumpIndex != 3) {
                vs_battle_setActorAnimation(actorSlot, 1, 0, 8);
            }

            func_800E4C28(actor->unk0.currentTile.x, actor->unk0.currentTile.z);
            func_800E6EB0(actor->unk0.unkF);
        }

        actor->unk1846 = 0;
        actor->unk0.unkA_0 = 0;
        break;
    }
}

void func_800ACF54(vs_ShpModel* arg0)
{

    arg0->unk0.lastTouchedTile = arg0->unk0.currentTile;
    memcpy(&arg0->unk0.lastPosition, &arg0->unk0.position, sizeof(SVECTOR));

    if (!(arg0->unk0.unkC_0)) {
        arg0->unk1868 = arg0->unk0.currentTile;
    }

    arg0->unk0.lastPosition.pad = arg0->unk0.facing;
}

inline void func_800ACFA0(SVECTOR* arg0, u_char* arg1, int arg2)
{
    int a3;
    a3 = arg1[0];
    a3 <<= 8;
    a3 |= arg1[1];
    a3 *= 2;
    arg0->vx = a3;

    a3 = arg1[2];
    a3 <<= 8;
    a3 |= arg1[3];
    a3 *= 2;
    arg0->vy = a3;

    a3 = arg1[4];
    a3 <<= 8;
    a3 |= arg1[5];
    a3 *= 2;
    arg0->vz = a3;

    arg0->pad = 6;

    if (arg2 != 0xFF) {
        arg0->pad = 0;
    }

    arg0 += 84;
    arg0->pad = 0;
}

void func_800AD008(vs_ShpModel* actor, D_800F4538_unkC54* pose)
{
    u_short* header;
    func_800AD494_t* anim;
    u_char* data;
    SVECTOR* key;
    int frame;
    int i;

    if (actor->unk5AC_23) {
        func_800AE47C(actor);
    }

    actor->unk5AC_23 = 0;
    pose->unk540 = 0;
    pose->unk549 = 0;
    *(int*)&pose->unk298.vx = 0;
    *(int*)&pose->unk298.vz = 0;
    pose->unk538.pad = 0;
    anim = func_800AD494(actor, actor->animationId, &header);

    if (anim == NULL) {
        return;
    }

    if (header[2] == 0) {
        pose->unk542 = 0xFFFF;
    } else {
        data = anim->unk0;
        data += header[2];
        i = data[0];

        if (i == 255) {
            i = data[1] + 255;
            data += 2;
        } else {
            ++data;
        }

        pose->unk542 = i;
        pose->unk544 = data;
    }

    pose->unk548_16 = 0;
    pose->unk548 = actor->animationId;

    if (header[4] != 0) {
        key = &pose->unk298;
        data = anim->unk0;
        data += header[4];
        func_800ACFA0(key, data, 0xFF);
    }

    frame = ((u_char*)header)[2];

    if (frame != 255) {
        header = (u_short*)((u_char*)anim->unk8 + (actor->unk0.nBones * 4 + 10) * frame);
    }

    key = &pose->unk148;
    data = anim->unk0;
    data += header[3];
    func_800ACFA0(key, data, frame);

    for (i = 0; i < actor->unk0.nBones; ++i) {
        key = &pose->unk0[i];
        data = anim->unk0;
        data += header[5 + i];
        func_800ACFA0(key, data, frame);
    }

    if (((u_char*)header)[3] & 1) {
        for (i = 0; i < actor->unk0.nBones; ++i) {
            data = anim->unk0;
            data += header[actor->unk0.nBones + i + 5];

            if (data[0] == 254 && data[1] == 1) {
                data += 2;
                key = &pose->unk150[i];
                func_800ACFA0(key, data, frame);
                pose->unk150[i].pad = 0;
                pose->unk150[i].vx >>= 1;
                pose->unk150[i].vy >>= 1;
                pose->unk150[i].vz >>= 1;

                if (frame == 255) {
                    pose->unk150[i].pad = 8;
                }
            } else {
                pose->unk150[i].vx = data[0];
                pose->unk150[i].vy = data[1];
                pose->unk150[i].vz = data[2];
                pose->unk150[i].pad = 0;

                if (frame == 255) {
                    pose->unk150[i].pad = 3;
                }
            }

            pose->unk3F0[i].pad = 0;
        }
    } else {
        for (i = 0; i < actor->unk0.nBones; ++i) {
            *(int*)&pose->unk150[i].vx = 0x400040;
            *(int*)&pose->unk150[i].vz = 0x40;
            pose->unk150[i].pad = 0;
            pose->unk3F0[i].pad = 0;
        }
    }
}

void* func_800AD494(void* arg0, int arg1, u_short** arg2)
{
    vs_ShpModel* actor = arg0;
    func_800AD494_t* p;
    int idx;

    *arg2 = NULL;

    if (arg1 == 0) {
        p = actor->unk5D0;
        idx = 0;
    } else if (arg1 == 0xFF) {
        p = actor->unk5DC[3];
        if ((actor->unk0.unkF == 0) || (actor->unk6E6 == 2)) {
            idx = D_800F49E4;
        } else {
            if (actor->unk5B1 == 0) {
                return 0;
            }
            idx = actor->unk5B1 - 1;
            idx = idx * 3 + D_800F49E4;
        }
        if (idx >= actor->unk5B6) {
            return 0;
        }
    } else if (arg1 == 0xFE) {
        p = actor->unk5DC[3];
        if (actor->unk5B1 == 0) {
            return 0;
        }
        idx = actor->unk5B1 - 1;
        idx = idx * 3 + 31;
        if (idx >= actor->unk5B6) {
            return 0;
        }
    } else if (arg1 >= 0xDC) {
        p = actor->unk5DC[D_800E8F2C];
        idx = arg1 - 0xDC;
    } else if (arg1 >= 0xCA) {
        p = D_800F4768;
        idx = arg1 - 0xCA;
    } else if (arg1 >= 100) {
        p = actor->unk5D8;
        idx = arg1 - 100;
        if (idx >= actor->unk5B5) {
            return 0;
        }
    } else {
        p = actor->unk5D4;
        idx = arg1;
        if (idx >= actor->unk5B4) {
            return 0;
        }
    }

    if (p == NULL) {
        return 0;
    }

    idx = p->unk4[idx];
    D_800F49DC = idx;

    if (idx == 0xFF) {
        *arg2 = NULL;
    } else {
        *arg2 = &p->unk8[(((actor->unk0.nBones * 4) + 10) * idx) >> 1];
    }

    return p;
}

void getActorSfxPanVolume(int actorSlot, int* pan, int* volume, UNUSED int arg3)
{
    int temp_v0;
    vs_ShpModel* temp_s0 = vs_battle_shpModels[actorSlot];

    if (temp_s0->unk17E4.mode == sfxOverrideMute) {
        *pan = 0x80;

        if (volume != NULL) {
            *volume = 0;
        }
    } else {
        if (temp_s0->unk0.unk9_0 || temp_s0->unk0.unk9_4 || !temp_s0->unk0.unk9_7
            || temp_s0->unk0.unkA_0 || temp_s0->unk0.unkA_3 || temp_s0->unk0.unkA_5) {
            getActorScreenPoint(actorSlot, 0xFF, &temp_s0->unk6FC, 0);
        }

        temp_v0 = vs_main_computeSfxPan(*(int*)&temp_s0->unk6FC, temp_s0->unk6FC.vz);
        *pan = temp_v0 >> 0x10;

        if (temp_s0->unk17E4.pan != 0) {
            *pan = temp_s0->unk17E4.pan;
        }

        if (volume != NULL) {
            *volume = temp_v0 & 0xFFFF;
            if (temp_s0->unk17E4.volume != 0) {
                *volume = temp_s0->unk17E4.volume;
            }
        }
    }
}

VS_HIDDEN(getWalkableTileAtPosition);
VS_HIDDEN(func_800A8E84);
VS_HIDDEN(func_800A8FD4);
VS_HIDDEN(func_800A91DC);
VS_HIDDEN(func_800A92B8);
VS_HIDDEN(func_800A9378);
VS_HIDDEN(func_800A9530);
VS_HIDDEN(moveActorToTile);
VS_HIDDEN(moveActorToCoordinate);
VS_HIDDEN(slideActorToTile);
VS_HIDDEN(turnActorToFaceTile);
VS_HIDDEN(func_800A9D24);
VS_HIDDEN(slideActorToCoordinate);
VS_HIDDEN(turnActorToRelativeFacing);
VS_HIDDEN(turnActorToFacing);
VS_HIDDEN(func_800A9F64);
VS_HIDDEN(func_800A9FD0);
VS_HIDDEN(func_800AA454);
VS_HIDDEN(func_800AA600);
VS_HIDDEN(func_800AA620);
VS_HIDDEN(func_800AA698);
VS_HIDDEN(func_800AA850);
VS_HIDDEN(func_800AA8D0);
VS_HIDDEN(setActorScale);
VS_HIDDEN(func_800AACDC);
VS_HIDDEN(func_800AAD4C);
VS_HIDDEN(func_800AAE9C);
VS_HIDDEN(func_800AB098);
VS_HIDDEN(func_800AB2AC);
VS_HIDDEN(func_800AB358);
VS_HIDDEN(func_800AB788);
VS_HIDDEN(func_800AB9A4);
VS_HIDDEN(func_800AC0D4);
VS_HIDDEN(fadeActor);
VS_HIDDEN(func_800AC440);
VS_HIDDEN(func_800AC500);
VS_HIDDEN(processActorMove);
VS_HIDDEN(func_800AC690);
VS_HIDDEN(func_800ACF54);
VS_HIDDEN(getActorSfxPanVolume);

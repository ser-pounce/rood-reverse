#include "common.h"
#define VS_38C1C_INCLUDE
#include "38C1CPrivate.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "40564Private.h"
#include "44F14Private.h"
#include "4B16C.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "actor.h"
#include "battleUnk.h"
#include "entity.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/gameState.h"
#include "scratch.h"
#include "tilePosition.h"
#include "vs_inline_c.h"
#include <abs.h>
#include <inline_c.h>
#include <libgpu.h>
#undef VS_38C1C_INCLUDE

typedef struct {
    int words[2];
} func_800A6798_t;

static int func_800A3500(int, int);
static int func_800A17BC(int, int, void*, int*);
static int getBonePosition(int, int, SVECTOR*, enum BonePoint);
static MATRIX* getBoneWorldMatrix(int, int, MATRIX*);
static SVECTOR* func_800A4A24(int);
static vs_ShpModel* func_800A3C34(int, int, int, int);
static int func_800A3BC4(int, int);
static int func_800A76BC(vs_ShpModel*, SVECTOR*, int*, int);
static void func_800A2FBC(vs_ShpModel*);
static inline int func_800A3310(int, SVECTOR*);
static void func_800A3394(int, SVECTOR*);
static int func_800A46A4(vs_ShpModel*);
static inline SVECTOR* func_800A4A24(int);
static void func_800A4A88(vs_ShpModel*, int);
static int func_800A51A0(int, SVECTOR*);
static int func_800A5280(int, int, int, SVECTOR*);
static void func_800A6660(vs_ShpModel*, int, SVECTOR*);
static int func_800A6798(vs_ShpModel*, SVECTOR*, SVECTOR*);
static int func_800A69B4(vs_ShpModel*);
static int func_800A6AA0(vs_ShpModel*, int, UNUSED int);
static int func_800A8B34(SVECTOR*, int);

static int D_800E90A8 = 0xFFFFFFFF;
static u_char D_800E90AC[] = { 5, 5, 5, 10, 12, 12, 0, 0 };
static u_char D_800E90B4[] = { 0x3F, 0x3F, 0x3F, 0x1E, 0x2A, 0x2A, 0, 6 };
static int D_800E90BC = 0;
static UNUSED int _ = 0;
static u_char D_800E90C4[] = { 0xD, 0x24, 0x27, 0x29, 0xFF, 0xFF, 0xFF, 0xFF };
static u_char D_800E90CC[] = { 0x20, 0x16, 0x14, 0x15 };
static u_char D_800E90D0[] = { 0x29, 0x1A, 0x18, 0x19 };

int D_800F49E8;
UNUSED u_char D_800F49EC[4];
MpdTile* D_800F49F0;
int D_800F49F4;
u_char D_800F49F8;
u_char D_800F49F9;
UNUSED u_char D_800F4A00[0x100];
short D_800F4B00;
SVECTOR D_800F4B08;
UNUSED u_char D_800F4B10[8];
char D_800F4B18;
u_char D_800F4B19;
UNUSED u_char D_800F4B1C[4];

/**
 * Gets the position on the screen of a point along one of an actor's bones.
 * @param actorSlot Actor slot.
 * @param bone Bone index, see findBoneIndex.
 * @param screenXyz Receives the screen x and y as two shorts, then the depth.
 * @param point 0 for the start of the bone, 1 for its end, anything else for the middle.
 * @return 0, or -1 if there is no such actor.
 */
int getBoneScreenPosition(int actorSlot, int bone, int* screenXyz, int point)
{
    SVECTOR offset;
    MATRIX* matrix;
    D_800F4538_unk68* model;
    EntityBase* actor = getEntityBase(actorSlot);

    if (actor == NULL) {
        return -1;
    }

    matrix = &getEntityBones(actor)[bone];
    model = actor->unk68;

    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);

    if (point == 0) {
        offset.vx = 0;
    } else {
        if (point == 1) {
            offset.vx = -(u_short)model->skeleton[bone].length;
        } else {
            offset.vx = -model->skeleton[bone].length / 2;
        }
    }

    offset.vy = 0;
    offset.vz = 0;
    offset.pad = 0;

    gte_ldv0(&offset);
    gte_rtps2();
    gte_stsxy(screenXyz);
    gte_stsz(screenXyz + 1);

    return 0;
}

/**
 * Finds the bone of an actor's model that has a given id.
 * @param actorSlot Actor slot.
 * @param id Id to look for, 0xFF for the first bone.
 * @param lookup Which of the bone's ids to compare with: 0 for `unk6`, 1 for the high
 * nibble of `unk7`, 2 for its low nibble, 3 for `unk8`.
 * @return The bone index, -1 if there is no such actor, or -4 if no bone has the id.
 */
int findBoneIndex(int actorSlot, int id, int lookup)
{
    EntityBase* actor;
    D_800F4538_unk68* model;
    int i;
    int nBones;
    int matches;

    actor = getEntityBase(actorSlot);

    if (actor == NULL) {
        return -1;
    }

    nBones = actor->nBones;
    model = actor->unk68;

    do {
        if (id == 0xFF) {
            return 0;
        }
    } while (0);

    for (i = 0; i < nBones; ++i) {
        switch (lookup) {
        case 0:
            if (model->skeleton[i].unk6 == (id & 0xFF)) {
                return i;
            }
            break;

        case 1:
            matches = (model->skeleton[i].unk7 >> 4) == ((id & 0xFF) + 1);
            if (matches) {
                return i;
            }
            break;

        case 2:
            if ((model->skeleton[i].unk7 & 0xF) == ((id & 0xFF) + 1)) {
                return i;
            }
            break;

        case 3:
            if (model->skeleton[i].unk8 == (id & 0xFF)) {
                return i;
            }
            break;
        }
    }

    return -4;
}

int func_800A1648(int arg0, int arg1, int arg2)
{
    EntityBase* actor;
    D_800F4538_unk68* model;
    u_int v;

    actor = getEntityBase(arg0);
    if (actor == NULL) {
        return -1;
    }
    model = actor->unk68;
    switch (arg2) {
    case 0:
        v = model->skeleton[arg1].unk6;
        break;
    case 1:
        v = model->skeleton[arg1].unk7 >> 4;
        if (v == 0) {
            return -3;
        }
        break;
    case 2:
        v = model->skeleton[arg1].unk7 & 0xF;
        if (v == 0) {
            return -3;
        }
        break;
    }
    return v;
}

int func_800A1720(int arg0, int arg1, MATRIX* arg2, int* arg3)
{
    int var_v0 = arg1;

    if (arg1 == actorPointPosition) {
        var_v0 = 0;
    }

    var_v0 = func_800A17BC(arg0, var_v0, arg2, arg3);

    if (var_v0 < 0) {
        return var_v0;
    }

    if (arg1 == actorPointPosition) {
        arg2->t[1] = vs_battle_shpModels[arg0]->unk0.position.vy;
    }

    return 0;
}

static int func_800A17BC(int arg0, int arg1, void* arg2, int* arg3)
{
    vs_ShpModel* actor;
    Cube* obj;
    vs_WepModel* model;
    UNUSED int _[22];

    *(MATRIX*)arg2 = *getBoneWorldMatrix(arg0, arg1, &D_800F49B8);

    actor = vs_battle_shpModels[arg0];
    if (actor == NULL) {
        obj = vs_battle_cubes[arg0];
        if (obj == NULL) {
            return 0;
        }
        *arg3 = obj->unk0.unk68->skeleton[arg1].length;
    } else if (arg1 == 0xFF) {
        *arg3 = 0;
    } else if ((arg1 & 0xF0) == 0x40) {
        model = vs_battle_wepModels[arg0 * 2];
        if (model == NULL) {
            return 0;
        }
        *arg3 = ((D_800F4538_unk68*)model->offsets)->skeleton[arg1 - 0x3F].length;
    } else {
        *arg3 = actor->unk0.unk68->skeleton[arg1].length;
    }
    return 0;
}

/**
 * Gets the position of a point on an actor.
 * @param actorSlot Actor slot.
 * @param point An ActorPoint, or the id of a bone, see findBoneIndex.
 * @param position Receives the position.
 * @return 0, or a negative value if the actor or bone isn't found.
 */
int getActorPoint(int actorSlot, int point, SVECTOR* position, int mode)
{
    vs_ShpModel* var_a2;
    Cube* object;
    int var_v0;

    if (point == actorPointAboveHead) {
        var_a2 = vs_battle_shpModels[actorSlot];

        if (var_a2 == NULL) {
            object = vs_battle_cubes[actorSlot];
            if (object == NULL) {
                return -1;
            }

            *position = object->unk0.position;
            position->vy -= 0xC0;
        } else {
            *position = var_a2->unk0.position;
            position->vy -= var_a2->unk646;
        }

        return 0;
    }

    if (point == actorPointPosition) {
        *position = vs_battle_shpModels[actorSlot]->unk0.position;
        return 0;
    }

    if ((point & 0xF0) == 0x40) {
        var_v0 = point;
    } else if (point == actorPointRaised) {
        var_a2 = vs_battle_shpModels[actorSlot];
        *position = var_a2->unk0.position;
        var_v0 = var_a2->unk65A * var_a2->unk183C / ONE;
        position->vy += var_v0;
        return 0;
    } else {
        var_v0 = findBoneIndex(actorSlot, point, 0);

        if (var_v0 < 0) {
            return var_v0;
        }
    }

    var_v0 = getBonePosition(actorSlot, var_v0, position, mode);

    if (var_v0 < 0) {
        return var_v0;
    }

    return 0;
}

int func_800A1AF8(int arg0, int arg1, SVECTOR* arg2, int arg3)
{
    int var_v0 = getBonePosition(arg0, arg1, arg2, arg3);

    if (var_v0 < 0) {
        return var_v0;
    }

    return 0;
}

static int func_800A1B28(int arg0, int arg1, SVECTOR* arg2, int arg3)
{
    int var_v0 = findBoneIndex(arg0, arg1, 1);

    if (var_v0 < 0) {
        return var_v0;
    }

    var_v0 = getBonePosition(arg0, var_v0, arg2, arg3);

    if (var_v0 < 0) {
        return var_v0;
    }

    return 0;
}

int getLimbPosition(int actorSlot, int limb, SVECTOR* position, enum BonePoint point)
{
    int result = findBoneIndex(actorSlot, limb, 2);

    if (result < 0) {
        return result;
    }

    result = getBonePosition(actorSlot, result, position, point);

    if (result < 0) {
        return result;
    }

    return 0;
}

static int getBonePosition(
    int actorSlot, int bone, SVECTOR* position, enum BonePoint point)
{
    SVECTOR local;
    VECTOR transformed;
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    D_800F4538_unk68* model = actor->unk0.unk68;
    MATRIX* matrix;

    if (actor == NULL) {
        Cube* object = vs_battle_cubes[actorSlot];

        if (object == NULL) {
            return -1;
        }

        model = object->unk0.unk68;
    }

    matrix = getBoneWorldMatrix(actorSlot, bone, &D_800F49B8);

    if (point == bonePointRoot) {
        setVector(position, matrix->t[0], matrix->t[1], matrix->t[2]);
        return 0;
    }

    local.vy = 0;
    local.vz = 0;

    if ((bone & 0xF0) == 0x40) {
        vs_WepModel* weapon = vs_battle_wepModels[actorSlot * 2];

        bone -= 0x3F;

        if (weapon == NULL) {
            return -1;
        }

        model = (D_800F4538_unk68*)weapon->offsets;
    }

    if (point == bonePointTip) {
        local.vx = -model->skeleton[bone].length;
    } else {
        local.vx = -model->skeleton[bone].length / 2;
    }

    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    gte_ldv0(&local);
    gte_rtv0tr2();
    gte_stlvnl(&transformed);
    setVector(position, transformed.vx, transformed.vy, transformed.vz);
    return 0;
}

static MATRIX* getBoneWorldMatrix(int actorSlot, int bone, MATRIX* unused)
{
    MATRIX zeroTranslation;
    long flag;
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

    if (actor == NULL) {
        Cube* object = vs_battle_cubes[actorSlot];

        if (object == NULL) {
            return NULL;
        }

        scratch->matrix = object->bones[bone];
    } else if ((bone & 0xF0) == 0x40) {
        vs_WepModel* weapon = vs_battle_wepModels[actorSlot * 2];

        if (weapon == NULL) {
            return NULL;
        }

        scratch->matrix = *(weapon->unk20 + bone - 0x3F);
    } else if (bone == 0xFF) {
        setVector(&scratch->offset, actor->unk704.unk148.vx >> 1,
            actor->unk704.unk148.vy >> 1, actor->unk704.unk148.vz >> 1);
        setVector(&scratch->offset, scratch->offset.vx * actor->unk183C / ONE,
            scratch->offset.vy * actor->unk183C / ONE,
            scratch->offset.vz * actor->unk183C / ONE);
        func_800B07DC(actor);
        scratch->matrix.t[0] = scratch->offset.vx;
        scratch->matrix.t[1] = scratch->offset.vy;
        scratch->matrix.t[2] = scratch->offset.vz;
        return &scratch->matrix;
    } else {
        scratch->matrix = actor->bones[bone];
    }

    func_80041C68(&D_800F49B8, &scratch->matrix);
    SetRotMatrix(&D_800F49B8);
    zeroTranslation.t[0] = 0;
    zeroTranslation.t[1] = 0;
    zeroTranslation.t[2] = 0;
    SetTransMatrix(&zeroTranslation);
    setVector(&scratch->position, scratch->matrix.t[0] - D_800F49B8.t[0],
        scratch->matrix.t[1] - D_800F49B8.t[1], scratch->matrix.t[2] - D_800F49B8.t[2]);
    RotTrans(&scratch->position, (VECTOR*)scratch->matrix.t, &flag);
    return &scratch->matrix;
}

void func_800A208C(vs_ShpModel* actor, vs_TilePosition* target, int speed, short facing)
{
    int x;
    int y;
    int z;
    int i;
    int dz;
    int minFrames;
    int accel;
    int animation;
    int hangFrames;
    int frames;
    int fall;
    int velocity;
    UNUSED int _[2];

    if (actor->unk0.unkA_0) {
        return;
    }

    actor->unk0.unk11 = 6;
    actor->unk5AC_26 = 0;

    if (speed >= actor->unk5B9) {
        actor->unk0.unk11 = 2;
    }

    if (speed < 18) {
        speed = 18;
        actor->unk5AC_26 = 1;
    }

    if (target->surface >= 2) {
        SVECTOR* anchor = func_800A4A24(target->surface);
        x = anchor->vx;
        y = anchor->vy;
        z = anchor->vz;
    } else {
        x = target->x * 128 + 64;
        z = target->z * 128 + 64;
        y = func_800A3500(x, z);
    }

    actor->unk5EC.tile = *target;
    actor->unk1814 = x;
    actor->unk1818 = z;
    x -= actor->unk0.position.vx;
    y -= actor->unk0.position.vy;
    z -= actor->unk0.position.vz;

    i = x;

    if (x < 0) {
        i = -x;
    }

    dz = z;

    if (z < 0) {
        dz = -z;
    }

    if (i < dz) {
        i = dz;
    }

    minFrames = i / speed;

    if (actor->unk0.unkA_6) {
        accel = 1;
        animation = 33;
    } else {
        accel = 6;
        animation = 47;
    }

    if (y <= 0) {
        if (actor->unk0.unkF != 0) {
            func_800AE4FC(actor, 12);
        }

        i = y >= -64;

        if (actor->unk0.unkA_6) {
            i += 3;
        }

        hangFrames = D_800E90AC[i];
        y -= D_800E90B4[i];
    retry:
        for (frames = 0, fall = 0, velocity = 0; y < fall; ++frames) {
            velocity += accel;
            fall -= velocity / 2;
        }

        frames += hangFrames;
        actor->unk0.unk34.vx = x / frames;
        actor->unk0.unk34.vz = z / frames;
        actor->unk0.unk34.vy = -velocity / 2;

        if (ABS(actor->unk0.unk34.vx) > speed || ABS(actor->unk0.unk34.vz) > speed) {
            ++hangFrames;
            y -= (hangFrames + 1) * accel / 2;
            goto retry;
        }
    } else {
        i = 2;

        if (actor->unk0.unkA_6) {
            i = 5;
        }

        hangFrames = D_800E90AC[i];
        y += D_800E90B4[i];

        if (actor->unk0.unkA_6 && y > 128) {
            y = 128;
        }

        for (frames = 0, fall = 0, velocity = 0; fall < y; ++frames) {
            velocity += accel;
            fall += velocity / 2;
        }

        frames += hangFrames;

        if (frames < minFrames) {
            hangFrames += (minFrames - frames) / 2 + 1;
            frames = minFrames;
        }

        setVector(
            &actor->unk0.unk34, x / frames, -(hangFrames + 1) * accel / 2, z / frames);

        if (actor->unk0.unkA_6) {
            animation = 35;
        }
    }

    actor->unk1816 = frames;
    actor->unk181A = 2;
    vs_battle_setActorAnimation(actor->unk0.unkF, animation, 0, 4);
    actor->unk0.unkA_0 = 2;
    turnActorToFacing(actor->unk0.unkF, facing, 8);
}

void func_800A249C(int arg0, int arg1)
{
    int var_a2;
    int var_a1;
    int v1;
    vs_ShpModel* temp_a3 = vs_battle_shpModels[arg0];

    if (temp_a3->unk0.unkA_5) {
        return;
    }

    var_a1 = arg1 - temp_a3->unk0.facing;

    if (var_a1 > 0x800) {
        var_a1 -= 0x1000;
    }

    if (var_a1 < -0x800) {
        var_a1 += 0x1000;
    }

    if (var_a1 == 0) {
        return;
    }

    temp_a3->unk1848.unk0 = 6;

    v1 = temp_a3->animationId;

    if ((v1 == 0x76) || (temp_a3->animationId == 0x75) || temp_a3->unk0.unkC_0) {
        return;
    }

    var_a2 = 0x1F;

    if (!(temp_a3->unk0.unkA_6)) {

        var_a2 = 0x11;

        if (var_a1 < 0) {
            var_a2 = 0x12;
        }
    }

    vs_battle_setActorAnimation(arg0, var_a2, 0, 0xA);
}

void func_800A2574(int arg0, short arg1)
{
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];
    turnActorToFacing(arg0, arg1, 8);
    func_8009DF3C(arg0, actorPoseRouse);
    temp_s1->unk0.unkB_4 = 6;
}

static void func_800A25EC(vs_ShpModel* actor)
{
    SVECTOR next;

    actor->unk0.unkA_5 = 0;
    setVector(&next, actor->unk1848.unk10.vx, 0, actor->unk1848.unk10.vz);
    next.vy = func_800A6EE8(&actor->unk0.position, next.vx, next.vz, 1);

    if (next.vy == -3000) {
        return;
    }

    next.vx += actor->unk0.position.vx;
    next.vz += actor->unk0.position.vz;

    if (getWalkableTileAtPosition(&next, 0) == NULL) {
        return;
    }

    actor->unk0.position.vx = next.vx;
    actor->unk0.position.vz = next.vz;

    if (actor->unk0.unkA_0) {
        func_800AC690(actor->unk0.unkF, actor);
    } else {
        short height = next.vy;

        if (height > actor->unk0.position.vy && height - actor->unk0.position.vy >= 64) {
            setVector(&actor->unk0.unk34, 0, 0, 0);
            vs_battle_setActorAnimation(actor->unk0.unkF, 47, 0, 4);
            actor->unk181A = 0;
            actor->unk0.unkA_3 = 0;
            actor->unk0.unk9_6 = 0;
            actor->unk0.unkA_0 = 3;
        } else {
            actor->unk0.position.vy = height;
        }
    }

    actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
    actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
    actor->unk0.currentTile.surface = 0;
}

static void func_800A2790(vs_ShpModel* actor)
{
    VECTOR delta;
    int speed = actor->unk1848.unk8;
    int animation;

    setVector(&delta, actor->unk1848.unk10.vx * speed / (ONE * ONE),
        actor->unk1848.unk10.vy * speed / (ONE * ONE),
        actor->unk1848.unk10.vz * speed / (ONE * ONE));
    addVector(&actor->unk0.position, &delta);
    actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
    actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
    actor->unk0.unkA_5 = 1;
    func_800AA850(actor->unk0.unkF, actor->unk1848.unk6, 12);
    animation = 1;

    if (speed > 0) {
        if (delta.vy < -2) {
            animation = 32;
        } else if (delta.vy >= 3) {
            animation = 34;
        } else {
            animation = 31;
        }

        if (speed >= 12) {
            animation += 6;
        }
    }

    if (actor->animationId != animation) {
        vs_battle_setActorAnimation(actor->unk0.unkF, animation, 0, 4);
    }
}

static void func_800A291C(vs_ShpModel* arg0)
{
    addVector(&arg0->unk0.position, &arg0->unk1848.unk10);

    arg0->unk0.currentTile.x = arg0->unk0.position.vx / 128;
    arg0->unk0.currentTile.z = arg0->unk0.position.vz / 128;

    func_800AA850(arg0->unk0.unkF, arg0->unk1848.unk6, 12);
}

static inline int vs_battleRelativeSampleHeight(
    D_1F8003BC_t* samples, int sector, int offset, int y)
{
    return samples->unk1C[(sector + offset) & 7] - y;
}

static void func_800A29A0(vs_ShpModel* arg0)
{
    int busy;

    switch (arg0->unk0.unkB_0) {
    case 1:
        arg0->unk0.unkA_5 = 0;
        vs_battle_setActorAnimation(arg0->unk0.unkF, 0x13, 0, 8);
        queueActorAnimation(arg0->unk0.unkF, 0x14, 8, 0);
        arg0->unk0.unk54.cd = 0;
        arg0->unk0.unkB_0 = 2;
        arg0->unk0.unk9_0 = 6;
        return;

    case 2:
        if (arg0->unk0.unk9_0 < 8) {
            return;
        }

        if (arg0->unk0.unk13 == 0xFC) {
            busy = vs_battle_shpModels[arg0->unk0.unk12]->unk0.unk9_0 < 9;
        } else if (arg0->unkC54.unk548_17) {
            busy = arg0->unk5CC;
        } else {
            return;
        }

        if (busy == 0) {
            arg0->unk0.unk9_0 = 9;
            slideActorToTile(arg0->unk0.unkF, &arg0->unk5EC.tile, 0);
            arg0->unk0.facing = arg0->unk5EC.vec.pad;
            vs_battle_setActorAnimation(arg0->unk0.unkF, 0x15, 0, 8);
            queueActorAnimation(arg0->unk0.unkF, 0x16, 8, 0);
            arg0->unk0.unkB_0 = 3;
        }

        return;

    case 3:
        if (arg0->unk0.unk9_0) {
            return;
        }

        if (arg0->unk0.unk13 == 0xFC ? vs_battle_shpModels[arg0->unk0.unk12]->unk0.unk9_0
                                     : arg0->unk5CC) {
            return;
        }

        vs_battle_setActorAnimation(arg0->unk0.unkF, 1, 0, 8);
        // fallthrough

    case 4:
        func_800ACF54(arg0);
        func_800E4C28(arg0->unk0.currentTile.x, arg0->unk0.currentTile.z);
        // fallthrough

    case 5:
        if (arg0->unk17FD >= 2 && vs_battle_shpModels[arg0->unk17FD]->unk0.unkB_0) {
            arg0->unk0.unkB_0 = 5;
            return;
        }

        arg0->unk0.unkB_0 = 0;
        return;
    }
}

void func_800A2C48(vs_ShpModel* arg0)
{
    slideActorToTile(arg0->unk0.unkF, &arg0->unk5EC.tile, 0);
    arg0->unk6E0 = 0;
    arg0->unk0.unkB_0 = 4;
    func_800A29A0(arg0);
    if (arg0->unk17FD >= 2) {
        func_800A2C48(vs_battle_shpModels[arg0->unk17FD]);
    }
}

static void func_800A2CD4(vs_ShpModel* arg0)
{
    switch (arg0->unk0.unkB_4) {
    case 1:
        vs_battle_setActorAnimation(arg0->unk0.unkF, 9, 0, 8);
        slideActorToTile(arg0->unk0.unkF, &arg0->unk5EC.tile, -1);
        turnActorToFacing(arg0->unk0.unkF, arg0->unk5EC.vec.pad, 8);
        arg0->unk5CA = arg0->unk0.unk1A;
        arg0->unk0.unk1A = 0;

        if (arg0->unk5CA != 0) {
            arg0->unk0.unkB_4 = 2;
            return;
        }

        goto land;

    case 2:
        func_800A2FBC(arg0);
        func_800A9378(
            arg0->unk0.position.vx, arg0->unk0.position.vy, arg0->unk0.position.vz, 2);

        if (D_800F49F4 != 0) {
            arg0->unk0.unkA_5 = 1;
            goto idle;
        }

        if (arg0->unk5CA == 0) {
            vs_battle_setActorAnimation(arg0->unk0.unkF, 10, 0, 8);
            arg0->unk0.unkA_5 = 0;
            arg0->unk0.unkB_4 = 3;
        }

        return;

    case 3:
        if (arg0->unk0.unk1A == 0u && arg0->unkC54.unk548_17) {
        land:
            arg0->unk0.unkA_5 = 0;
            func_800ACF54(arg0);
            func_800E4C28(arg0->unk0.currentTile.x, arg0->unk0.currentTile.z);
            vs_battle_setActorAnimation(arg0->unk0.unkF, 1, 0, 8);
            arg0->unk0.unkB_4 = 0;
        }

        return;

    case 4:
        vs_battle_setActorAnimation(arg0->unk0.unkF, 7, 0, 8);
        queueActorAnimation(arg0->unk0.unkF, 37, 8, 0);
        func_800AA620(arg0->unk0.unkF, &arg0->unk5EC.vec, -1);
        turnActorToFacing(arg0->unk0.unkF, arg0->unk5EC.vec.pad, 8);
        arg0->unk5CA = arg0->unk0.unk1A;
        arg0->unk0.unk1A = 0;
        arg0->unk0.unkA_5 = 1;

        if (arg0->unk5CA == 0) {
            arg0->unk6E0 = 0;
            goto idle;
        }

        arg0->unk0.unkB_4 = 5;
        return;

    case 5:
        func_800A2FBC(arg0);
        func_800A9378(
            arg0->unk0.position.vx, arg0->unk0.position.vy, arg0->unk0.position.vz, 3);

        if (D_800F49F4 != 0 || arg0->unk5CA == 0) {
        idle:
            vs_battle_setActorAnimation(arg0->unk0.unkF, 1, 0, 8);
            arg0->unk0.unkB_4 = 0;
        }

        return;

    case 6:
        if (arg0->animationId != 199 && arg0->animationId != 201 && arg0->unk5CC == 0) {
            arg0->unk0.unkB_4 = 0;
        }

        return;
    }
}

static void func_800A2FBC(vs_ShpModel* arg0)
{
    int temp_a1 = arg0->unk0.unk34.vx / arg0->unk5CA;
    arg0->unk0.unk34.vx -= temp_a1;
    arg0->unk0.position.vx += temp_a1;

    temp_a1 = arg0->unk0.unk34.vy / arg0->unk5CA;
    arg0->unk0.unk34.vy -= temp_a1;
    arg0->unk0.position.vy += temp_a1;

    temp_a1 = arg0->unk0.unk34.vz / arg0->unk5CA;
    arg0->unk0.unk34.vz -= temp_a1;
    arg0->unk0.position.vz += temp_a1;

    --arg0->unk5CA;
}

static void func_800A3054(vs_ShpModel* arg0, SVECTOR* arg1)
{
    int var_a2;
    int var_a3;

    var_a2 = 0x3F;
    var_a3 = 0x3F;
    if (arg1->vx < 0) {
        var_a2 = -0x3F;
    }
    if (arg1->vz < 0) {
        var_a3 = -0x3F;
    }
    arg0->unk181A = 1;
    arg0->unk1814 = (u_short)arg0->unk0.position.vx + var_a2;
    arg0->unk1818 = (u_short)arg0->unk0.position.vz + var_a3;
}

void func_800A30A0(int actorSlot, func_80089888_t* placement, int height, int mode)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    short z;
    int value;

    memcpy(&actor->unk0.currentTile, placement, sizeof(actor->unk0.currentTile));
    actor->unk0.position.vx = placement->unk0_0 * 128 + 64;
    z = placement->unk0_16 * 128 + 64;
    actor->unk0.position.vz = z;
    actor->unk0.position.vy = func_800A3500(actor->unk0.position.vx, z);

    if (mode == 16 || mode == 32) {
        int ceiling = func_800E75EC();
        SVECTOR* position;

        if (ceiling == 0) {
            value = -384;
        } else {
            value = ceiling - actor->unk0.position.vy;

            if (value > -128) {
                value = -128;
            }
        }

        position = &actor->unk0.position;
        actor->unk0.position.vy += value;

        if (func_800A3310(actorSlot, position) != 0) {
            func_800A3394(actorSlot, position);
        }

        actor->unk0.unkA_5 = 1;
        vs_battle_setActorAnimation(actorSlot, 8, 0, 0);
    } else {
        u_char tileType;

        if (mode == 64 || mode == 128) {
            actor->unk0.unkA_6 = 1;
        }

        tileType = placement->unk0_8;

        if (tileType == 7) {
            actor->unk0.currentTile.surface = 0;
            actor->unk0.position.vy = height;
            actor->unk0.unk34.vy = 0;
            actor->unk0.unkA_0 = 3;
        } else {
            if (tileType >= 2) {
                int* anchor = (int*)func_800A4A24(placement->unk0_8);
                *(int*)&actor->unk0.position.vx = anchor[0];
                *(int*)&actor->unk0.position.vz = anchor[1];
                *(int*)&actor->unk17EC.vx = anchor[0];
                *(int*)&actor->unk17EC.vz = anchor[1];
                actor->unk17EC.pad = placement->unk0_8;
                actor->unk0.unkC_0 = placement->unk0_8;
                actor->unk0.unkC_4 = placement->unk0_8;
            }

            vs_battle_setActorAnimation(actorSlot, 1, 0, 0);
        }
    }

    func_800ACF54(actor);
    actor->unk0.unk1A = 0;
    value = placement->unk0_24;
    actor->unk0.unk3E = 0;
    actor->unk0.unk18 = 0;
    actor->unk18D2 = 0;
    actor->unk18D4 = 0;
    actor->unk18D6 = 0;
    actor->unk18D8 = 0;
    value *= 16;
    actor->unk0.facing = value;
    func_800A0ABC(actorSlot);
    actor->unk6E4 = 0;
}

static inline int func_800A3310(int arg0, SVECTOR* arg1)
{
    int i;

    for (i = 2; i < arg0; ++i) {
        vs_ShpModel* temp_a2 = vs_battle_shpModels[i];
        if (temp_a2 != NULL && temp_a2->unk0.unkA_5
            && *(int*)&temp_a2->unk0.position == *(int*)arg1
            && temp_a2->unk0.position.vz == arg1->vz) {
            return i;
        }
    }
    return 0;
}

static void func_800A3394(int arg0, SVECTOR* arg1)
{
    SVECTOR pos;
    int floor;
    int retried;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    pos.vx = arg1->vx;
    pos.vz = arg1->vz;
    pos.vy = arg1->vy - 0xC0;
    floor = func_800E75EC();
    retried = 0;

    while (1) {
        if (func_800A3310(arg0, &pos) != 0) {
            pos.vy -= 0xC0;
        } else if (floor != 0 && pos.vy - actor->menuCameraHeightOffset < floor) {
            if (retried != 0) {
                return;
            }
            retried = 1;
            pos.vy = arg1->vy - 0x60;
        } else {
            arg1->vy = pos.vy;
            return;
        }
    }
}

static int func_800A3500(int arg0, int arg1)
{
    int h;
    int i;
    Cube* actor;

    h = func_8008DA24(arg0, arg1);
    h <<= 17;
    h >>= 17;

    for (i = 0; i < 16; ++i) {
        actor = vs_battle_cubes[i];
        if (actor != NULL && actor->unk0.position.vx == arg0
            && actor->unk0.position.vz == arg1 && actor->unk0.position.vy - 0x80 < h) {
            h = actor->unk0.position.vy - 0x80;
        }
    }
    return h;
}

void func_800A35A8(void)
{
    int i;
    int j;
    int h;
    int x;
    int z;
    vs_ShpModel* actor;
    Cube* obj;

    for (i = 2; i < 17; ++i) {
        actor = vs_battle_shpModels[i];

        if (actor != NULL && !actor->unk0.unkA_5 && actor->unk0.currentTile.surface < 2
            && !actor->unk0.unkA_0) {
            x = actor->unk0.position.vx;
            z = actor->unk0.position.vz;
            h = func_8008DA24(x, z);
            h <<= 17;
            h >>= 17;

            for (j = 0; j < 16; ++j) {
                obj = vs_battle_cubes[j];
                if (obj != NULL && obj->unk0.position.vx == x
                    && obj->unk0.position.vz == z && obj->unk0.position.vy - 0x80 < h) {
                    h = obj->unk0.position.vy - 0x80;
                }
            }

            actor->unk0.position.vy = h;
        }
    }
}

void func_800A36E0(int actorSlot, int arg1, vs_ActorPosition* arg2)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[actorSlot];
    if (temp_a0 != NULL) {
        arg2->tile = temp_a0->unk1868;
        if (temp_a0->unk0.unkA_5 && ((arg1 == 0x10) || (arg1 == 0x20))) {
            arg2->tile = temp_a0->unk0.currentTile;
        }
        arg2->tile.extra = temp_a0->unk0.facing / 16;
    }
}

int func_800A3760(int arg0, int arg1, int arg2)
{
    int i;
    int maxDist;
    int bestDist;
    int best = -1;
    vs_ShpModel* self = vs_battle_shpModels[arg0];

    if (self == NULL) {
        return -1;
    }

    maxDist = arg1 * arg1;

    for (i = 0; i < 17; ++i) {
        vs_ShpModel* actor;
        int dx;
        int dy;
        int dz;
        int dist;
        int angle;

        if (i == arg0) {
            continue;
        }
        actor = vs_battle_shpModels[i];
        if (actor == NULL || actor->unk0.disabled) {
            continue;
        }
        dy = actor->unk0.position.vy - self->unk0.position.vy;
        if (dy < -arg2 || dy > arg2) {
            continue;
        }
        dx = actor->unk0.position.vx - self->unk0.position.vx;
        dz = actor->unk0.position.vz - self->unk0.position.vz;
        dist = dx * dx;
        if (dist < 0) {
            dist = -dist;
        }
        dz = dz * dz;
        if (dz < 0) {
            dz = -dz;
        }
        dist += dz;
        if (dist > maxDist) {
            continue;
        }
        angle = getRelativeYawToTarget(self, &actor->unk0.position);
        if (angle < -ONE / 4 || angle > ONE / 4) {
            continue;
        }
        if (best == -1) {
            best = i;
            bestDist = dist;
        } else if (dist < bestDist) {
            best = i;
            bestDist = dist;
        }
    }
    return best;
}

int func_800A38E0(int actorSlot)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    Cube* object;
    int direction;
    int x;
    int z;
    int farX;
    int farZ;
    int objectSlot;
    int found;
    int oldX;
    int oldZ;

    if (actor == NULL) {
        return -1;
    }

    if (actor->unk5AC_0 != 0) {
        return -1;
    }

    if (actor->unk0.unkA_0 != 0) {
        return -1;
    }

    if (actor->unk0.unkA_3 != 0) {
        return -1;
    }

    direction = actor->unk0.facing + ONE / 8;
    direction &= 0xFFF;
    direction /= ONE / 4;
    D_800F49E8 = direction;
    oldX = farX = x = actor->unk0.currentTile.x;
    oldZ = farZ = z = actor->unk0.currentTile.z;
    found = direction < 2 ? -1 : 1;

    if (direction & 1) {
        x += found;
        farX = oldX + found * 2;
    } else {
        z += found;
        farZ = oldZ + found * 2;
    }

    if (x < 0 || z < 0) {
        return -1;
    }

    if (actor->unk5AC_3) {
        x = x * 128 + 64;
        objectSlot = actor->unk0.unk13;
        object = vs_battle_cubes[objectSlot];
        z = z * 128 + 64;

        if (object->unk0.unk1A != 0) {
            return -1;
        }

        if (!func_800A3DB4(x, z, actor->unk0.position.vy - 128)) {
            return -1;
        }

        direction = actor->unk0.position.vy - 384;

        if (direction < func_800A3BC4(actor->unk0.position.vx, actor->unk0.position.vz)) {
            return -1;
        }

        if (direction < func_800A3BC4(x, z)) {
            return -1;
        }

        return objectSlot;
    }

    found = func_800A91DC(x, z, 0);

    if (found == 0) {
        return -1;
    }

    object = vs_battle_cubes[found];
    objectSlot = found;

    if (object->cubeState.magnetState == 1) {
        return -1;
    }

    if (object->unk0.unk1A != 0) {
        return -1;
    }

    x = x * 128 + 64;
    z = z * 128 + 64;
    farX = farX * 128 + 64;
    farZ = farZ * 128 + 64;

    if (object->unk0.position.vy < actor->unk0.position.vy - 128) {
        return -1;
    }

    if (actor->unk0.position.vy + 64 < object->unk0.position.vy) {
        return -1;
    }

    if (object->cubeState.cubeType < cubeCarry) {
        if (!func_800A3DB4(farX, farZ, object->unk0.position.vy)) {
            return -1;
        }
    } else {
        direction = actor->unk0.position.vy - 384;

        if (direction < func_800A3BC4(actor->unk0.position.vx, actor->unk0.position.vz)) {
            return -1;
        }

        if (direction < func_800A3BC4(x, z)) {
            return -1;
        }
    }

    if (func_800A3C00(object, 1) == 0) {
        return objectSlot;
    }

    return -1;
}

static int func_800A3BC4(int arg0, int arg1)
{
    short temp_v0 = func_8008DD0C(arg0, arg1);
    if (temp_v0 == 0) {
        return 0;
    }
    return (temp_v0 << 0x11) >> 0x11;
}

vs_ShpModel* func_800A3C00(Cube* arg0, u_int arg1)
{
    return func_800A3C34(
        arg0->unk0.currentTile.x, arg0->unk0.currentTile.z, arg0->unk0.position.vy, arg1);
}

static vs_ShpModel* func_800A3C34(int arg0, int arg1, int arg2, int arg3)
{
    int i;

    arg2 -= 192;

    if (arg3 < 2) {
        i = 0;
    } else {
        i = arg3;
    }

    for (; i < 17; ++i) {
        vs_ShpModel* actor = vs_battle_shpModels[i];
        if ((actor == NULL) || actor->unk0.disabled || (actor->unk6E6 == 0x7F)) {
            continue;
        }
        if ((arg3 == 1)
            && (((actor->unk0.unkB_4 != 0) && (actor->unk0.unkB_4 < 3))
                || actor->unk0.unkA_0 || actor->unk0.unkB_0)) {
            SVECTOR* pos = &actor->unk5EC.vec;
            if (((pos->vx & 0xFF) == arg0) && (arg1 == (pos->vy & 0xFF))) {
                return actor;
            }
            continue;
        }
        if ((i == 0) && actor->unk5AC_28) {
            Cube* temp_v1 = vs_battle_cubes[actor->unk5AC_28];
            if (((u_int)arg0 == temp_v1->unk0.currentTile.x)
                && ((u_int)arg1 == temp_v1->unk0.currentTile.z)) {
                return actor;
            }
            continue;
        }
        if ((actor->unk0.unkA_3 != 2) && (actor->unk0.currentTile.x == (u_int)arg0)
            && (actor->unk0.currentTile.z == (u_int)arg1) && !actor->unk0.unkA_5
            && (actor->unk0.position.vy >= arg2)) {
            return actor;
        }
    }
    return NULL;
}

int func_800A3DB4(int x, int z, int minimumHeight)
{
    SVECTOR origin;
    int height;

    *(int*)&origin.vx = 0;
    *(int*)&origin.vz = 0;
    height = func_800A6EE8(&origin, x, z, 1);

    if (height < minimumHeight) {
        return 0;
    }

    if (D_800F49F0->unk0_20 & 1) {
        return 0;
    }

    return func_800A3C34(x / 128, z / 128, height, 1) == NULL;
}

int func_800A3E6C(int actorSlot)
{
    SVECTOR position;
    vs_TilePosition tile;
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    Cube* object;
    int objectSlot;
    int height;
    int step;
    int dx;
    int dz;

    if (actor->unk5AC_20) {
        return -1;
    }

    objectSlot = func_800A38E0(actorSlot);

    if (objectSlot == -1) {
        return -1;
    }

    object = vs_battle_cubes[objectSlot];
    object->unk0.unk34.pad = D_800F49E8;
    D_800E90A8 = objectSlot;
    height = actor->unk0.position.vy - object->unk0.position.vy;
    height /= 64;
    ++height;
    object->unk0.unk34.vx = 0;
    object->unk0.unk34.vz = 0;

    switch (object->cubeState.cubeType) {
    case cubeRolling:
    case cubeCounter:
        object->cubeState.orientation =
            D_800E8FD0[object->cubeState.orientation * 4 + D_800F49E8];
        // fallthrough
    case cubePush:
        step = D_800F49E8 < 2 ? -128 : 128;

        if (D_800F49E8 & 1) {
            object->unk0.unk34.vx = step;
        } else {
            object->unk0.unk34.vz = step;
        }

        goto move;

    case cubeFrictionless:
        object->unk0.unk34.vx = 0;
        object->unk0.unk34.vz = 0;
        step = D_800F49E8 < 2 ? -32 : 32;

        if (D_800F49E8 & 1) {
            object->unk0.unk34.vx = step;
        } else {
            object->unk0.unk34.vz = step;
        }

    move:
        object->unk0.unk34.vy = 0;
        func_800AE6C0(actor, 44, 45);
        vs_battle_setActorAnimation(actorSlot, height + 79, 0, 4);
        actor->unk5AC_20 = 1;
        func_800E4C1C((object->unk0.position.vx + object->unk0.unk34.vx) / 128,
            (object->unk0.position.vz + object->unk0.unk34.vz) / 128);
        break;

    case cubeCarry:
    case cubeMagnetBlue:
    case cubeMagnetRed:
        if (actor->unk5AC_3) {
            vs_battle_setActorAnimation(actorSlot, 76, 0, 4);
            func_800AE6C0(actor, 46, 47);
            actor->unk5AC_20 = 1;
        } else {
            vs_battle_setActorAnimation(actorSlot, height + 71, 0, 4);
            func_800AE6C0(actor, 44, 45);
            actor->unk5AC_20 = 1;
        }

        dx = 0;
        dz = 0;
        step = D_800F49E8 < 2 ? -1 : 1;

        if (D_800F49E8 & 1) {
            dx = step;
        } else {
            dz = step;
        }

        func_800E4C1C(actor->unk0.currentTile.x + dx, actor->unk0.currentTile.z + dz);
        break;
    }

    memcpy(&tile, &actor->unk0.currentTile, sizeof tile);
    step = D_800F49E8 < 2 ? -1 : 1;

    if (D_800F49E8 & 1) {
        tile.x += step;
    } else {
        tile.z += step;
    }

    func_800AA454(actorSlot, &tile, 4);
    position.vx = actor->unk0.currentTile.x * 128 + 64;
    position.vz = actor->unk0.currentTile.z * 128 + 64;
    position.vy = actor->unk0.position.vy;
    func_800AA620(actorSlot, &position, 4);
}

void func_800A41D0(vs_ShpModel* actor, int mode)
{
    Cube* object = vs_battle_cubes[D_800E90A8];
    int direction;
    int step;
    int facing;

    if (mode == 2) {
        switch (object->cubeState.cubeType) {
        case cubeRolling:
        case cubeCounter:
            object->unk0.unk1A = 0xF9;
            break;

        case cubePush:
            object->unk0.unk1A = 0xFF;
            break;

        case cubeFrictionless:
            object->unk0.unk1A = 0xFE;
            break;
        }

        object->cubeState.animFrame = 0;
        func_800E68A0(object);
        return;
    }

    if (mode == 1) {
        SVECTOR points[2];
        int x = actor->unk0.currentTile.x;
        int z = actor->unk0.currentTile.z;
        step = D_800F49E8 < 2 ? -1 : 1;

        if (D_800F49E8 & 1) {
            x += step;
        } else {
            z += step;
        }

        step = D_800F49E8;
        object->unk0.currentTile.x = x;
        object->unk0.currentTile.z = z;
        object->unk0.position.vx = x * 128 + 64;
        object->unk0.position.vz = z * 128 + 64;
        object->unk0.facing = (object->unk0.facing + step * (ONE / 4)) & 0xFFF;
        getActorPoint(object->unk0.unk12, 0xF0, &points[0], 1);
        getActorPoint(object->unk0.unk12, 0xF1, &points[1], 1);
        object->unk0.position.vy = (points[0].vy + points[1].vy) / 2 + 60;
        object->unk0.unk1A = 0xFC;
        object->unk0.unk34.vy = 24;
        object->unk0.unk12 = actorSlotNone;
        actor->unk5AC_3 = 0;
        return;
    }

    if (object == NULL || object->unk0.unk9_0) {
        vs_battle_setActorAnimation(actor->unk0.unkF, 1, 0, 8);
        return;
    }

    func_800E4C28(object->unk0.currentTile.x, object->unk0.currentTile.z);
    func_800E68A0(object);

    if (object->cubeState.magnetState == 2) {
        func_800E68A0(object);
    }

    step = D_800F49E8 < 2 ? 128 : -128;

    if (D_800F49E8 & 1) {
        object->unk0.unk34.vx += step;
    } else {
        object->unk0.unk34.vz += step;
    }

    facing = ((u_short)object->unk0.facing + (4 - D_800F49E8) * (ONE / 4)) & 0xFFF;
    direction = facing + ONE / 8;
    direction &= 0xFFF;
    object->unk0.facing = facing;
    direction /= ONE / 4;
    object->unk0.facing = direction * (ONE / 4);
    object->unk0.currentTile.x = -1;
    object->unk0.unk1A = 8;
    object->unk0.unk12 = actor->unk0.unkF;
    actor->unk0.unk13 = D_800E90A8;
    actor->unk5AC_3 = 1;
}

int func_800A4494(int contact, SVECTOR* point)
{
    int i;

    for (i = 0; i < 17; ++i) {
        vs_ShpModel* actor = vs_battle_shpModels[i];

        if (actor == NULL || actor->unk0.disabled) {
            continue;
        }

        if (actor->unk0.unkC_0 == contact) {
            int dx;
            int dz;
            int hit;

            if (actor->unk0.unkA_3 != 2) {
                continue;
            }

            dx = point->vx - actor->unk17EC.vx;
            dz = point->vz - actor->unk17EC.vz;
            actor->unk0.position.vx += dx;
            actor->unk0.position.vz += dz;
            hit = func_800A46A4(actor);
            actor->unk0.position.vx -= dx;
            actor->unk0.position.vz -= dz;

            if (!hit) {
                continue;
            }

        transition:
            setVector(&actor->unk0.unk34, 0, 3, 0);
            actor->unk6EE = 0;
            actor->unk6EF = 0;
            actor->unk0.unkA_0 = 3;
            actor->unk0.unkA_3 = 0;
            actor->unk0.unk9_6 = 0;
            actor->unk0.unkC_0 = 0;
            func_800A4A88(actor, 2);
            return 1;
        } else {
            int radius = actor->unk63C;

            if (point->vx + 64 < actor->unk0.position.vx - radius
                || point->vx - 64 > actor->unk0.position.vx + radius) {
                continue;
            }

            if (point->vz + 64 < actor->unk0.position.vz - radius
                || point->vz - 64 > actor->unk0.position.vz + radius) {
                continue;
            }

            if (point->vy < actor->unk0.position.vy - 288
                || point->vy >= actor->unk0.position.vy) {
                continue;
            }

            if (actor->unk0.unkA_3 == 2) {
                goto transition;
            }

            return 1;
        }
    }

    return 0;
}

static int func_800A46A4(vs_ShpModel* actor)
{
    D_1F8003BC_t* scratch = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    int saved = actor->unk0.unkC_0;
    int radius = actor->unk63C;
    int direction;

    actor->unk0.unkC_0 = 0;
    actor->unk0.unkA_3 = 0;
    actor->unk0.unk9_6 = 0;
    func_800A70DC(actor, rsin(ONE / 8) * radius / ONE);
    actor->unk0.unkC_0 = saved;
    actor->unk0.unkA_3 = 2;
    direction = actor->unk1800 >> 9;
    scratch->blocked[direction] = 0;
    scratch->blocked[direction + 1] = 0;
    --direction;
    direction &= 7;
    scratch->blocked[direction] = 0;

    for (direction = 0; direction < 8; ++direction) {
        if (scratch->blocked[direction]) {
            return 1;
        }
    }

    return 0;
}

int func_800A47C4(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        Cube* temp_v1 = vs_battle_cubes[i];
        if ((vs_battle_cubes[i] != NULL) && !vs_battle_cubes[i]->unk0.disabled
            && !temp_v1->unk0.unk9_0 && temp_v1->unk0.unk1A) {
            return 1;
        }
    }
    return 0;
}

void func_800A4828(int arg0, MATRIX* arg1)
{
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];
    int visible = temp_s1->unk0.visible;
    temp_s1->unk0.visible = 0;
    temp_s1->unk5B2 = 1;
    func_800AECA0(arg1);
    func_800AEAE8(temp_s1);
    func_800B28A8(temp_s1, arg1, 0);
    temp_s1->unk0.visible = visible;
}

void func_800A48CC(int index, int direction, int distance)
{
    vs_ShpModel* actor = vs_battle_shpModels[index];

    if (actor->unk5AC_0 != 0) {
        return;
    }

    if (actor->unk0.unkA_3 != 0) {
        return;
    }

    if (actor->unk0.unkA_0 != 0) {
        func_800B64A8(index, direction, distance);
        return;
    }

    if (distance == 0) {
        actor->unk5B0_2 = 0;
        actor->unk5B0_0 = 0;
        vs_battle_setActorAnimation(index, 0x2F, 0, 4);
        actor->unk0.unk11 = 6;
        actor->unk0.unkA_0 = 2;
    } else {
        actor->unk5B0_2 = 0;
        actor->unk5B0_0 = 1;

        if (distance / ONE >= actor->unk5B9) {
            actor->unk5B0_0 = 2;
            actor->unk5B0_2 = 1;
        }

        actor->unk0.unk11 = 0;
        actor->unk0.unkA_0 = 1;
    }

    actor->unk1848.unk0 = 7;
    actor->unk1848.unk4 = direction;
    actor->unk1848.unk8 = distance;
}

static inline SVECTOR* func_800A4A24(int arg0)
{
    SVECTOR sp10[4];
    SVECTOR* result;
    int temp_v0;
    int i;
    arg0 -= 2;

    temp_v0 = func_8008D2C0(sp10);

    for (i = 0; i < temp_v0; ++i) {
        if (sp10[i].pad == arg0) {
            // BUG: returns stack variable
            result = &sp10[i];
            return result;
        }
    }
    return NULL;
}

static void func_800A4A88(vs_ShpModel* actor, int mode)
{
    SVECTOR* contact;
    int contactId;
    int current;
    int previous;

    switch (mode) {
    case 0:
        if (actor->unk0.unkC_0 == 0) {
            return;
        }

        contact = func_800A4A24(actor->unk0.unkC_0);
        actor->unk6EE = contact->vx - actor->unk17EC.vx;
        actor->unk6EF = contact->vz - actor->unk17EC.vz;
        actor->unk0.position.vx += actor->unk6EE;
        actor->unk0.position.vz += actor->unk6EF;
        actor->unk0.position.vy += contact->vy - actor->unk17EC.vy;
        break;

    case 1:
        if (actor->unk0.unkA_0 == 2 || actor->unk0.unkA_0 == 3) {
            return;
        }

        if (actor->unk0.unkC_4 != (contactId = actor->unk0.unkC_0)) {
            if (actor->unk0.unkF == 0 && contactId != 0
                && contactId != actor->unk17EC.pad) {
                func_800E4BE0(contactId);
            }

            actor->unk6EE = 0;
            actor->unk6EF = 0;
        }

        if (actor->unk0.unkC_0 == 0) {
            return;
        }

        contact = func_800A4A24(actor->unk0.unkC_0);
        break;

    case 2:
        current = actor->unk0.unkC_0;
        previous = actor->unk0.unkC_4;

        if (current != previous) {
            if (actor->unk0.unkC_0 != 0) {
                actor->unk17EC.pad = current;
                func_8008C49C(actor->unk0.unkC_0 - 2, actor->unk0.unkF);
            } else {
                func_8008C49C(previous - 2, -1);

                if (!actor->unk0.unkA_0) {
                    actor->unk6EE = 0;
                    actor->unk6EF = 0;
                }
            }
        }

        if (actor->unk0.unkF == 0 && !actor->unk0.unkA_0
            && actor->unk0.unkC_0 != actor->unk17EC.pad) {
            func_800E4BD8(actor->unk17EC.pad);
            actor->unk17EC.pad = 0;
        }

        actor->unk0.currentTile.surface = actor->unk0.unkC_0;
        actor->unk0.unkC_4 = actor->unk0.unkC_0;
        return;
    }

    setVector(&actor->unk17EC, contact->vx, contact->vy, contact->vz);
}

void func_800A4D8C(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        if ((vs_battle_cubes[i] != NULL) && (vs_battle_cubes[i]->unk0.nBones != 0)) {
            func_800B0908(vs_battle_cubes[i], vs_gametime_vblanksPerFrame / 2);
        }
    }
    for (i = 0; i < 17; ++i) {
        if ((vs_battle_shpModels[i] != NULL)
            && (vs_battle_shpModels[i]->unk0.disabled == 0)) {
            func_800A4E68(i);
        }
    }
    D_800F4B18 = 1;
}

void func_800A4E68(int actorSlot)
{
    SVECTOR movement;
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

    if (actor->unk0.unk9_0 != 0 && actor->unk0.unk9_0 < 6) {
        return;
    }

    if (actorSlot == 0) {
        func_800A4A88(actor, 0);

        if (actor->unk0.unkA_0 && actor->unk181A != 0) {
            func_800AC690(0, actor);
        } else {
            switch (actor->unk1848.unk0) {
            case 7:
            case 0:
                movement.pad = 0;
                goto move;

            case 1:
                movement.pad = 1;
                movement.vx = actor->unk1848.unk6;
            move:
                func_800A5280(0, actor->unk1848.unk4, actor->unk1848.unk8, &movement);

                if (actor->unk0.unkA_0) {
                    func_800AC690(0, actor);
                }

                break;

            case 2:
                func_800A25EC(actor);
                break;
            }
        }

        func_800A4A88(actor, 1);
        func_800A4A88(actor, 2);
    } else {
        func_800A4A88(actor, 0);

        if (actor->unk1848.unk0 == 2) {
            func_800A25EC(actor);
        } else if (actor->unk0.unkA_0) {
            func_800AC690(actorSlot, actor);
        } else if (actor->unk0.unkB_0) {
            func_800A29A0(actor);
        } else if (actor->unk0.unkB_4) {
            func_800A2CD4(actor);
        } else {
            switch (actor->unk1848.unk0) {
            case 1:
                if (actor->unk0.unkB_7) {
                    break;
                }

                if (actor->unk0.unkA_5) {
                    break;
                }

                movement.pad = 1;
                movement.vx = actor->unk1848.unk6;
                func_800A5280(
                    actorSlot, actor->unk1848.unk4, actor->unk1848.unk8, &movement);

                if (actor->unk0.unkA_0) {
                    func_800AC690(actorSlot, actor);
                }

                break;

            case 3:
                func_800A2790(actor);
                break;

            case 4:
                func_800A291C(actor);
                break;
            }
        }

        if (actor->unk6E4 != 0) {
            if (actor->unk0.unkC_0 == actor->unk6E4) {
                actor->unk0.unkC_0 = 0;
            }

            if (func_800A51A0(actor->unk6E4, &actor->unk0.position) == 0) {
                actor->unk6E4 = 0;
                func_800E6B24(actor->unk0.unkF);
            }

            if (actor->unk181A == 1) {
                actor->unk1814 = actor->unk0.position.vx;
                actor->unk1818 = actor->unk0.position.vz;
            }
        }

        func_800A4A88(actor, 1);
        func_800A4A88(actor, 2);
        actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
        actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
    }

    func_800A525C(actor);
}

static int func_800A51A0(int arg0, SVECTOR* arg1)
{
    SVECTOR sp10[4];
    SVECTOR* p;
    int n;
    int i;

    arg0 -= 2;
    n = func_8008D2C0(sp10);
    for (i = 0; i < n; i++) {
        if (sp10[i].pad == arg0) {
            p = &sp10[i];
            goto found;
        }
    }
    p = NULL;
found:
    if (p->vx + 0x40 < arg1->vx) {
        return 0;
    }
    if (arg1->vx < p->vx - 0x40) {
        return 0;
    }
    if (p->vz + 0x40 < arg1->vz) {
        return 0;
    }
    return !(arg1->vz < p->vz - 0x40);
}

void func_800A525C(vs_ShpModel* arg0)
{
    arg0->unk1848.unk0 = 1;
    if (arg0->unk0.unkF == 0) {
        arg0->unk1848.unk0 = 0;
    }
    arg0->unk1848.unk4 = 0;
    arg0->unk1848.unk8 = 0;
    arg0->unk1848.unk6 = 0;
}

static int func_800A5280(int actorSlot, int angle, int speed, SVECTOR* movement)
{
    SVECTOR delta;
    SVECTOR savedDelta;
    int step;
    u_int prevUnk5AC_28;
    vs_ShpModel* actor;
    int result;
    int scaledSpeed;
    int facing;
    int flag = 0;
    int tmp;

    if (actorSlot >= 17) {
        return 3;
    }

    actor = vs_battle_shpModels[actorSlot];

    if ((actor == NULL) || (actor->unk5AC_0 != 0) || (actor->unk0.unkB_0 != 0)) {
        return 3;
    }

    if (actor->unk5AC_20 != 0) {
        return 3;
    }

    if (actor->unk0.unk11 > 0) {
        return 3;
    }

    if (actor->unk0.unkA_3 == 2) {
        if (actor->unk0.unkC_0 != 0) {
            func_800ACF54(actor);

            if ((D_800F1D70[actor->unk0.unkC_0 - 2] == 7)
                && (func_800A6EE8(&actor->unk0.position, 0, 0, 1)
                    <= actor->unk0.position.vy)) {
            drop:
                actor->unk0.unk34.vy = 3;
                actor->unk6E3 = 0xFF;
                actor->unk0.unkA_0 = 3;
                actor->unk0.unkA_3 = 0;
                actor->unk0.unk9_6 = 0;
                actor->unk0.unkC_0 = 0;
                actor->unk5AC_28 = 0;
                return 3;
            }
        }

        if (speed == 0) {
            return 3;
        }

        tmp = (angle - actor->unk1800) & 0xFFF;

        if ((tmp >= ONE / 4) && (tmp <= ONE * 3 / 4)) {
            goto drop;
        }

        if (actor->unk0.unk1A != 0u) {
            return 3;
        }

        angle = actor->unk1800;

        if (speed >= actor->unk5B9 * ONE) {
            speed = actor->unk5BA * ONE;
        }
    } else if (actor->unk0.unkA_3 != 0) {
        tmp = (angle - actor->unk1800) & 0xFFF;

        if (speed == 0) {
            return 3;
        }

        if (tmp <= ONE / 4) {
            return 3;
        }

        if (tmp >= ONE * 3 / 4) {
            return 3;
        }

        flag = 1;
        actor->unk0.unkA_3 = 0;
        actor->unk0.unk9_6 = 0;
        actor->unk0.unk1A = 0;
        setVector(&actor->unk0.unk34, 0, 0, 0);
        actor->unk6EC = 0;
        vs_battle_setActorAnimation(actorSlot, 1, 0, 10);
    }

    if (actor->unk0.unkA_0 != 0) {
        if (actorSlot != 0) {
            return 3;
        }

        if (speed / ONE >= actor->unk5B9) {
            if (actor->unk5B0_2 == 0) {
                speed = actor->unk5BA * ONE;
            }
        } else {
            actor->unk5B0_2 = 0;
        }

        switch (actor->unk0.unkA_0) {
        case 4:
            return 3;

        case 1:
        case 2:
        case 3:
            if (speed == 0) {
                actor->unk0.unk34.vx = 0;
                actor->unk0.unk34.vz = 0;
                delta.vx = 0;
                delta.vz = 0;
                goto check_move;
            }

            break;
        }
    }

    if (speed == -1) {
        if ((movement->vx == 0) && (movement->vz == 0)) {
            int anim = actor->animationId;

            if (anim >= 100) {
                anim -= 100;
            }

            if (anim == 1) {
                scaledSpeed = 0;
                actor->unk0.unk34.vx = 0;
                actor->unk0.unk34.vz = 0;
                delta.vx = 0;
                delta.vz = 0;
                goto check_move;
            }

            if ((anim < 13) || (anim > 26)) {
                return 3;
            }
        }

        delta.vx = movement->vx;
        delta.vz = movement->vz;
        scaledSpeed = actor->unk5BA * ONE;
    } else {
        int trigAngle;

        if (speed == 0) {
            if ((actor->unk5AC_15 != 0) && (movement->pad == 0)) {
            decel:
                speed = actor->unk1840;
                speed -= vs_gametime_vblanksPerFrame;
                angle = actor->unk1842;
                actor->unk1840 = speed;

                if (speed <= 0) {
                    actor->unk5AC_15 = 0;
                    speed = 0;
                }

                speed *= ONE;
            } else {
                if (actor->unk1840 >= actor->unk5B9) {
                    if ((actor->unk1846 >= 20) && (actor->unk1847 < 9)) {
                        actor->unk1846 = 0;
                        actor->unk5AC_15 = 1;

                        if (movement->pad == 0) {
                            goto decel;
                        }

                        if (actor->unk0.unkA_0 == 0) {
                            func_800A6AA0(actor, speed, angle);
                        }

                        return result;
                    }

                    actor->unk1846 = 0;
                }

                if (actor->unk6E4 == 0) {
                    if ((actor->unk1840 != 0) || (actor->unk0.unkC_0 != 0)) {
                        actor->unk1840 = 0;
                    } else if (actor->unk5AC_12 == 0) {
                        int anim = actor->animationId;

                        if (anim >= 100) {
                            anim -= 100;
                        }

                        if (anim != 84) {
                            if (anim == 1) {
                                return 3;
                            }

                            if ((anim < 13) || (anim > 26)) {
                                return 3;
                            }
                        }
                    }
                }

                scaledSpeed = 0;
                actor->unk0.unk34.vx = 0;
                actor->unk0.unk34.vz = 0;
                delta.vx = 0;
                delta.vz = 0;
                goto check_move;
            }
        } else {
            actor->unk5AC_15 = 0;
            actor->unk1840 = speed / ONE;

            if (speed >= actor->unk5B9 * ONE) {
                tmp = actor->unk1846;
                tmp += vs_gametime_vblanksPerFrame / 2;
                actor->unk1842 = angle;

                if (tmp >= 256) {
                    tmp = 255;
                }

                actor->unk1846 = tmp;
                actor->unk1847 = 0;
            } else {
                tmp = actor->unk1847;
                tmp += vs_gametime_vblanksPerFrame / 2;

                if (tmp >= 256) {
                    tmp = 255;
                }

                actor->unk1847 = tmp;
            }

            facing = (movement->pad == 1) ? movement->vx : angle;

            facing &= 0xFFF;

            if ((speed != 0) && (actor->unk0.unkA_3 == 0)) {
                func_800A6660(actor, facing, movement);
            }
        }

        scaledSpeed = speed;

        if (actor->unk5BE != 4) {
            scaledSpeed = speed * actor->unk5BE / 4;

            if ((movement->pad == 0) && (scaledSpeed >= 31 * ONE)) {
                scaledSpeed = 31 * ONE;
            }
        }

        if (scaledSpeed <= 0) {
            if (actor->unk0.unkA_0 == 0) {
                func_800A6AA0(actor, speed, angle);
            }

            return result;
        }

        trigAngle = ONE * 3 / 4 - angle;
        delta.vx = rcos(trigAngle) * scaledSpeed / (ONE * ONE);
        delta.vz = rsin(trigAngle) * scaledSpeed / (ONE * ONE);
    }

check_move:
    if (actor->unk0.unkA_0 == 3) {
        if (actor->unk0.position.vy > 0) {
            actor->unk6EE = 0;
            actor->unk6EF = 0;
        }

        delta.vx += actor->unk6EE;
        delta.vz += actor->unk6EF;
    }

    if (actor->unk5AC_12 != 0) {
        delta.vx /= 4;
        delta.vz /= 4;
    }

    D_800E90BC = 0;
    result = func_800A76BC(actor, &delta, &step, movement->pad);

    switch (result) {
    case 0:
        speed = scaledSpeed / ONE;
        break;

    case 1:
        speed = delta.vx;

        if (speed < 0) {
            speed = -speed;
        }

        break;

    case 2:
        speed = delta.vz;

        if (speed < 0) {
            speed = -speed;
        }

        break;

    case 3:
        speed = 0;

        if (actor->unk0.unkA_3 == 2) {
            return 3;
        }

        if (flag != 0) {
            actor->unk0.unkA_0 = 3;
        }

        if (actor->unk0.unkA_0 != 0) {
            actor->unk0.unk34.vx = 0;
            actor->unk0.unk34.vz = 0;

            if (actor->unk0.unkA_0 == 1) {
                vs_battle_setActorAnimation(actorSlot, 48, 0, 2);
                actor->unk0.unkA_0 = 2;
            }

            return 3;
        }

        delta.vx = 0;
        delta.vz = 0;
        break;
    }

    delta.vy = func_800A6EE8(&actor->unk0.position, delta.vx, delta.vz, 1);
    delta.vy -= actor->unk0.position.vy;

    if ((actor->unk0.unkA_0 == 0) && (actor->unk0.unkA_3 == 0)) {
        prevUnk5AC_28 = actor->unk5AC_28;
        actor->unk5AC_28 = D_800F49F8;
        actor->unk0.unkC_0 = D_800F49F4;
    }

    if (movement->pad == 0) {
        if ((delta.vy < -32) || (result == 3)) {
            tmp = -(delta.vy / 64);

            if (delta.vy & 0x3F) {
                ++tmp;
            }

            if (step < tmp) {
                step = tmp;
            }
        } else if (step == 4) {
            delta.vy += actor->unk0.position.vy;
            delta.vy = D_800F4B08.vy - delta.vy;

            if (delta.vy >= -236) {
                step = 3;
            }
        } else if ((D_800F4B08.vy - actor->unk0.position.vy < -95)
                   && (actor->unk0.position.vy < 0)) {
            step = 2;
        }

        if ((result == 3) && (step >= 0)) {
            step = 5;
        }
    }

    if ((actor->unk5AC_12 != 0) && (scaledSpeed == 0)) {
        if ((actor->unk18D6 == actor->unk0.position.vx + delta.vx)
            && (actor->unk18D8 == actor->unk0.position.vz + delta.vz)) {
            speed = 0;
            goto finish_anim;
        }

        actor->unk18D6 = actor->unk18D2;
        actor->unk18D8 = actor->unk18D4;
        actor->unk18D2 = actor->unk0.position.vx + delta.vx;
        actor->unk18D4 = actor->unk0.position.vz + delta.vz;
    } else {
        actor->unk18D6 = actor->unk18D2;
        actor->unk18D8 = actor->unk18D4;
        actor->unk18D2 = 0;
        actor->unk18D4 = 0;
    }

    actor->unk5BE = 4;

    if (actor->unk0.unkA_0 != 0) {
        if (actor->unk0.unkA_0 == 1) {
            actor->unk0.unk34.vx = delta.vx;
            actor->unk0.unk34.vz = delta.vz;
            vs_battle_setActorAnimation(actorSlot, 48, 0, 4);
            actor->unk0.unkA_0 = 2;
            return 3;
        }

        if (step < 2) {
            if (delta.vy > 0) {
                actor->unk0.unk34.vx = delta.vx;
                actor->unk0.unk34.vz = delta.vz;
                return 3;
            }

            actor->unk0.unk34.vx = 0;
            actor->unk0.unk34.vz = 0;
            return 3;
        }

        if (step != 2) {
            if (step != 3) {
                if (step != 4) {
                    actor->unk0.unk34.vx = 0;
                    actor->unk0.unk34.vz = 0;
                    return 3;
                }
            }
        }
    }

    if (step > 0) {
        if ((D_800F49F0->unk0_5 != 0) && (step == 1)) {
            actor->unk5BE = 2;
            func_800AA698(actorSlot, &delta, 0);
            goto finish_anim;
        }

        if (step >= 5) {
            actor->unk17FF = 0;
        blocked:
            if (actor->unk0.unkA_3 != 0) {
                return 3;
            }

        blocked_air:
            actor->unk0.unk34.vx = 0;
            actor->unk0.unk34.vz = 0;

            if (flag != 0) {
                actor->unk0.unk34.vy = 0;
                actor->unk0.unkA_0 = 3;
                return 3;
            }

            actor->unk0.unkC_0 = actor->unk0.unkC_4;
            actor->unk5AC_28 = prevUnk5AC_28;
            speed = 0;
            result = 3;
            goto finish_anim;
        }

        if ((step >= 2) && ((actor->unk0.weaponDrawn != 0) || (actor->unk5AC_3 != 0))) {
            goto blocked;
        }

        if ((actor->unk0.unkA_0 == 0) && (movement->pad == 0) && (step != 1)
            && (actor->unk17FF < 8)) {
            ++actor->unk17FF;

            if (actor->unk0.unkA_3 == 2) {
                return 3;
            }

            goto blocked;
        }

        memcpy(&savedDelta, &delta, sizeof savedDelta);
        setVector(&delta, D_800F4B08.vx - actor->unk0.position.vx,
            D_800F4B08.vy - actor->unk0.position.vy,
            D_800F4B08.vz - actor->unk0.position.vz);
        actor->unk0.unkC_0 = D_800F4B08.pad;

        if ((step == 4) && (actor->unk0.unkA_3 != 2)) {
            if (func_800A6798(actor, &delta, &savedDelta) == 0) {
                goto blocked_air;
            }

            actor->unk5AC_28 = D_800F4B08.pad >> 8;
            actor->unk6EC = D_800F4B08.vy;

            if ((actor->unk5AC_28 != 0)
                && (vs_battle_cubes[actor->unk5AC_28]->unk0.unk1A == 253)) {
                for (tmp = vs_battle_cubes[actor->unk5AC_28]->cubeState.animFrame;
                    tmp < 15; ++tmp) {
                    delta.vy += D_800E91AC[tmp];
                    actor->unk6EC += D_800E91AC[tmp];
                }
            }

            if (func_800A9530(actor, &delta) == 0) {
                goto blocked_air;
            }

            func_800AA600(actorSlot, &delta, 4);
            func_800AA850(actorSlot, D_800F49F9 * (ONE / 8), 4);
            actor->unk17FF = 0;
            actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
            actor->unk0.currentTile.z = actor->unk0.position.vz / 128;

            if ((actor->unk0.lastTouchedTile.x != actor->unk0.currentTile.x)
                || (actor->unk0.lastTouchedTile.z != actor->unk0.currentTile.z)
                || (actor->unk0.lastTouchedTile.surface != actor->unk0.unkC_0)) {
                actor->unk0.lastTouchedTile.x = D_800F4B08.vx / 128;
                actor->unk0.lastTouchedTile.z = D_800F4B08.vz / 128;
                actor->unk0.lastTouchedTile.surface = actor->unk0.unkC_0;
            }
        } else if (actor->unk0.unkA_3 == 2) {
            if (actor->unk5AC_12 != 0) {
                delta.vx = 0;
                delta.vz = 0;
            }

            func_800AA600(actorSlot, &delta, 24);
            actor->unk6EC = 0;
        } else {
            if ((movement->pad == 0)
                && ((delta.vy < -255) || (delta.vy > 0) || (speed == 0))) {
                goto blocked;
            }

            if ((step >= 2)
                && (((actor->unk0.unkA_0 != 0) && (actor->unk5AC_12 != 0))
                    || (func_800A69B4(actor) == 0))) {
                goto blocked_air;
            }

            func_800AA600(actorSlot, &delta, step * 8);
        }

        if (step == 1) {
            int anim = actor->animationId;

            if (anim >= 100) {
                anim -= 100;
            }

            if ((anim != 13) && (anim != 14) && (anim != 19) && (anim != 20)
                && (anim != 84)) {
                vs_battle_setActorAnimation(actorSlot, D_800E90C4[0], 0, 4);
            }

            actor->unk0.unkA_3 = 1;
            actor->unk1800 = (actor->unk0.facing + actor->unk0.unk3E) & 0xFFF;
            actor->unk0.unk9_6 = 1;
        } else if (actor->unk0.unkA_3 == 2) {
            vs_battle_setActorAnimation(actorSlot, D_800E90C4[2], 0, 4);

            if (actorSlot == 0) {
                func_800AE6C0(actor, 42, 43);
            } else {
                func_800AE4FC(actor, 12);
            }

            func_800A6660(actor, facing, movement);
        } else {
            if (step == 4) {
                actor->unk0.unkA_3 = 2;
            }

            vs_battle_setActorAnimation(actorSlot, D_800E90C4[step - 1], 0, 4);
            actor->unk1800 = (actor->unk0.facing + actor->unk0.unk3E) & 0xFFF;

            if (actorSlot == 0) {
                func_800AE6C0(actor, 41, 0);
            } else {
                func_800AE4FC(actor, 12);
            }
        }

        actor->unk0.unk11 = 0;
        actor->unk6EE = 0;
        actor->unk6EF = 0;
        actor->unk0.unkA_0 = 0;
        return 3;
    }

    if (delta.vy > 0) {
        if (actor->unk0.unkA_3 == 2) {
            delta.vx = 0;
            delta.vz = 0;
            goto drop;
        }

        if (actor->unk0.unkC_0 != 0) {
            func_800A9378(actor->unk0.position.vx, actor->unk0.position.vy,
                actor->unk0.position.vz, 0);
            actor->unk0.unkC_0 = D_800F49F4;
        }

        if (delta.vy >= 64) {
            if (movement->pad == 0) {
                if (delta.vy >= 256) {
                    if ((actor->unk0.unkA_3 != 2) && (actor->unk17FF < 8)) {
                        ++actor->unk17FF;
                        goto blocked;
                    }

                    actor->unk0.unk11 = 0;
                }
            } else {
                func_800A3054(actor, &delta);
            }

            actor->unk0.unk34.vx = delta.vx;
            actor->unk0.unk34.vz = delta.vz;
            actor->unk0.unk34.vy = 0;
            vs_battle_setActorAnimation(actorSlot, 47, 0, 4);
            actor->unk0.unkA_0 = 3;
            actor->unk5B0_2 = 0;
            actor->unk5B0_0 = 1;

            if (speed >= actor->unk5B9) {
                actor->unk5B0_0 = 2;
                actor->unk5B0_2 = 1;
            }

            actor->unk0.unkC_0 = 0;
            return 3;
        }

        actor->unk17FF = 0;

        if (D_800F49F0->unk0_5 == 0) {
            actor->unk5BE = 5;
        }
    } else {
        actor->unk6EC = 0;
        actor->unk0.unkA_3 = 0;
        actor->unk0.unk9_6 = 0;

        if (delta.vy < -2) {
            actor->unk5BE = 2;
        }

        actor->unk17FF = 0;
    }

    func_800AA698(actorSlot, &delta, 0);

finish_anim:
    if (actor->unk0.unkA_0 == 0) {
        func_800A6AA0(actor, speed, angle);
    }

    return result;
}

static void func_800A6660(vs_ShpModel* arg0, int arg1, SVECTOR* arg2)
{
    int delta;

    if (arg1 == arg0->unk0.facing) {
        return;
    }
    if (arg0->unk0.unk18 != 0) {
        if (arg2->pad == 0) {
            delta = arg1 - ((arg0->unk0.facing + arg0->unk0.unk3E) & 0xFFF);
            if (delta >= ONE / 2) {
                delta -= ONE;
            } else if (delta < -ONE / 2) {
                delta += ONE;
            }
            arg0->unk0.unk3E += delta;
        } else {
            delta = arg1 - arg0->unk0.facing;
            if (delta >= ONE / 2) {
                delta -= ONE;
            } else if (delta < -ONE / 2) {
                delta += ONE;
            }
            arg0->unk0.unk3E = delta;
            arg0->unk0.unk18 = 12;
        }
    } else {
        func_800AA850(arg0->unk0.unkF, arg1, 12);
    }
    if (arg0->unk63C > 0x80) {
        delta = arg0->unk0.unk3E / 32;
        if (delta < 0) {
            delta = -delta;
        }
        if (arg0->unk0.unk18 < delta) {
            arg0->unk0.unk18 = delta;
        }
    }
}

static int func_800A6798(vs_ShpModel* actor, SVECTOR* offset, SVECTOR* motion)
{
    func_800A6798_t saved;
    int height;
    int valid = 0;

    if (actor->unk6EC <= D_800F4B08.vy) {
        return 0;
    }

    offset->vx = 0;
    offset->vz = 0;
    offset->vy += 236;
    saved = *(func_800A6798_t*)&actor->unk0.position;
    addVector(&actor->unk0.position, offset);
    actor->unk0.unkA_3 = 2;

    if (func_800A76BC(actor, motion, &height, 0) != 3 && !actor->unk5AC_13
        && height < 5) {
        height = rsin(ONE / 8);
        height = height * actor->unk63C / ONE;

        if ((D_800F49F9 >> 1) & 1) {
            offset->vz = height;
        } else {
            offset->vx = height;
        }

        height = func_800A6EE8(&D_800F4B08, offset->vx, offset->vz, 1);
        height -= D_800F4B08.vy;

        if (height > -64) {
            height = func_800A6EE8(&D_800F4B08, -offset->vx, -offset->vz, 1);
            height -= D_800F4B08.vy;
        }

        if (height > -64) {
            valid = 1;
        }
    }

    actor->unk0.unkA_3 = 0;
    actor->unk0.unk9_6 = 0;
    offset->vx = 0;
    offset->vz = 0;
    *(func_800A6798_t*)&actor->unk0.position = saved;
    return valid;
}

static int func_800A69B4(vs_ShpModel* arg0)
{
    SVECTOR v;
    int ret = 0;
    int h = rsin(ONE / 8) * arg0->unk63C / ONE;

    v.vx = 0;
    v.vz = 0;
    if ((D_800F49F9 >> 1) & 1) {
        v.vz = h;
    } else {
        v.vx = h;
    }
    h = func_800A6EE8(&D_800F4B08, v.vx, v.vz, 1) - D_800F4B08.vy;
    if (h > -64) {
        h = func_800A6EE8(&D_800F4B08, -v.vx, -v.vz, 1) - D_800F4B08.vy;
        if (h > -64) {
            ret = 1;
        }
    }
    return ret;
}

static int func_800A6AA0(vs_ShpModel* actor, int speed, UNUSED int arg2)
{
    int next;
    int frames;
    int quadrant;
    int animation = actor->animationId;

    if (animation >= 100) {
        animation -= 100;
    }

    quadrant = 0;

    if (actor->unk1848.unk0 == 1) {
        quadrant = actor->unk1848.unk6 - actor->unk1848.unk4 + ONE / 8;
        quadrant &= 0xFFF;
        quadrant /= ONE / 4;
    }

    if (actor->unk5AC_3) {
        next = 84;

        if (speed > 0) {
            frames = 4;
        } else {
            next = 75;
            frames = 10;
        }

        if (animation == 95) {
            return;
        }

        vs_battle_setActorAnimation(actor->unk0.unkF, next, 0, frames);
        return;
    }

    if (actor->unk0.unkA_6) {
        if (speed >= actor->unk5B9) {
            next = D_800E90D0[quadrant];
            frames = 20;
        } else if (speed > 0) {
            next = D_800E90CC[quadrant];
            frames = 20;
        } else {
            next = 1;
            frames = 10;
        }

        vs_battle_setActorAnimation(actor->unk0.unkF, next, 0, frames);
        return;
    }

    if (actor->unk5AC_15) {
        u_short* entry;

        if (animation >= 25 && animation <= 26) {
            return;
        }

        next = 26;

        if (animation < 18 || animation > 19) {
            if (animation == 20 || animation == 17) {
                next = 25;
            } else {
                actor->unk5AC_15 = 0;
                return;
            }
        }

        func_800AD494(actor, next, &entry);

        if (entry == NULL) {
            next = 6;
        }

        vs_battle_setActorAnimation(actor->unk0.unkF, next, 0, 8);
    } else if (speed >= actor->unk5B9 - 1) {
        if (animation >= 19 && animation <= 20) {
            return;
        }

        if ((animation >= 15 && animation <= 18) || (animation >= 46 && animation <= 56)
            || (animation >= 9 && animation <= 12) || animation == 1 || animation == 6) {
            u_int state = actor->unk5AC_25;
            actor->unk5AC_25 ^= 1;
            vs_battle_setActorAnimation(actor->unk0.unkF, state + 19, 0, 6);
            return;
        }

        next = 19;

        if (animation == 13 || animation == 15) {
            next = 20;
        }

        queueActorAnimation(actor->unk0.unkF, next, 4, 0);
        return;
    } else if (speed > 0) {
        int step;

        if ((animation < 46 || animation > 56) && (animation < 9 || animation > 12)) {
            if (animation >= 13 && animation <= 14) {
                if (quadrant != 2) {
                    return;
                }
            } else if (animation >= 15 && animation <= 16) {
                if (quadrant == 2) {
                    return;
                }
            } else if (animation != 1 && animation != 6 && animation != 17
                       && animation != 18) {
                goto walk_start;
            }
        }

        step = actor->unk5AC_25;
        next = step + 13;
        actor->unk5AC_25 ^= 1;

        if (quadrant == 2) {
            next = step + 15;
        }

        vs_battle_setActorAnimation(actor->unk0.unkF, next, 0, 6);
        return;

    walk_start:
        next = 13;

        if (animation == 19 || animation == 15 || animation == 13) {
            ++next;
        }

        if (quadrant == 2) {
            next += 2;
        }

        queueActorAnimation(actor->unk0.unkF, next, 4, 0);
        return;
    } else {
        if (animation >= 13 && animation <= 16) {
            vs_battle_setActorAnimation(actor->unk0.unkF, 6, 0, 10);
            queueActorAnimation(actor->unk0.unkF, 1, 10, 0);
            return;
        }

        if (animation != 1 && actor->unk1848.unk0 != 6) {
            vs_battle_setActorAnimation(actor->unk0.unkF, 1, 0, 10);
            actor->unk5B3 = 0;
        }

        actor->unk5B3 += vs_gametime_vblanksPerFrame / 2;

        if (actor->unk5B3 >= 250) {
            actor->unk5B3 = 250;
        }
    }
}

int func_800A6EE8(SVECTOR* arg0, int arg1, int arg2, int arg3)
{
    SVECTOR sp;
    MpdTile* ent;
    int h;
    int r;
    int los;

    int x = arg1 + arg0->vx;
    int z = arg2 + arg0->vz;

    sp.vx = x;
    sp.vz = z;

    ent = getWalkableTileAtPosition(&sp, 0);

    if (ent != NULL) {

        D_800F49F0 = ent;

        if (arg3 == 0) {
            h = getTerrainHeight(x, z);
        } else {
            h = func_8008DA24(x, z);
        }

        if (h >= 0) {

            h <<= 17;
            h >>= 17;

            if (arg3 == 2) {
                r = func_800B13CC(x / 128, z / 128, arg0->vy);
            } else {
                r = func_800A92B8(x / 128, z / 128);
            }

            if (r != 0) {
                h = r;
            }

            if (ent->unk0_17 && (h >= 0)) {

                h = 3000;

                if (arg3 == 3) {

                    los = D_800E9278[ent->unk0_0];

                    if (los == 0x14) {
                        h = 0;
                    }
                }
            }

            if (arg3 != 2 && arg3 != 4) {

                los = func_800A9378(x, arg0->vy, z, 0);

                r = h;

                if ((los != 0) && (los < h)) {
                    h = los;
                }

                if (arg3 == 3 && h < arg0->vy - 64) {
                    h = r;
                }
            }

            return h;
        }
    }

    if (arg3 == 3) {
        return arg0->vy;
    }

    return -3000;
}

void func_800A70DC(vs_ShpModel* actor, int diagonal)
{
    D_1F8003BC_t* samples = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    int i;
    int j;
    int delta;

    actor->unk5AC_12 = 0;

    for (i = 0; i < 8; ++i) {
        samples->blocked[i] = 0;
    }

    if (actor->unk5AC_9 || actor->unk5AC_10) {
        for (i = 0; i < 8; ++i) {
            samples->unk1C[i] = 0;
        }

        return;
    }

    if (actor->unk0.unkA_3 == 2) {
        for (i = 0; i < 8; ++i) {
            samples->unk1C[i] = actor->unk0.position.vy;
        }

        return;
    }

    i = actor->unk63C;
    samples->centerAttribute =
        getWalkableTileAtPosition(&actor->unk0.position, 0)->unk0_5;
    samples->unk1C[0] = func_800A6EE8(&actor->unk0.position, 0, -i, 0);
    samples->attributes[0] = D_800F49F0->unk0_5;
    samples->unk1C[6] = func_800A6EE8(&actor->unk0.position, i, 0, 0);
    samples->attributes[6] = D_800F49F0->unk0_5;
    samples->unk1C[2] = func_800A6EE8(&actor->unk0.position, -i, 0, 0);
    samples->attributes[2] = D_800F49F0->unk0_5;
    samples->unk1C[7] = func_800A6EE8(&actor->unk0.position, diagonal, -diagonal, 0);
    samples->attributes[7] = D_800F49F0->unk0_5;
    samples->unk1C[1] = func_800A6EE8(&actor->unk0.position, -diagonal, -diagonal, 0);
    samples->attributes[1] = D_800F49F0->unk0_5;
    samples->unk1C[3] = func_800A6EE8(&actor->unk0.position, -diagonal, diagonal, 0);
    samples->attributes[3] = D_800F49F0->unk0_5;
    samples->unk1C[5] = func_800A6EE8(&actor->unk0.position, diagonal, diagonal, 0);
    samples->attributes[5] = D_800F49F0->unk0_5;
    samples->unk1C[4] = func_800A6EE8(&actor->unk0.position, 0, i, 0);
    samples->attributes[4] = D_800F49F0->unk0_5;

    if (actor->unk0.unkA_0 == 3 && actor->unk0.unk34.vy > 0) {
        j = actor->unk0.position.vy - 32;
    } else if (actor->unk1848.unk8 == 0) {
        j = actor->unk0.position.vy - 64;
    } else {
        j = actor->unk0.position.vy - 96;
    }

    for (i = 0; i < 8; ++i) {
        if (samples->unk1C[i] > actor->unk0.position.vy) {
            samples->unk1C[i] = actor->unk0.position.vy;
        }

        if ((!samples->attributes[i] || !samples->centerAttribute)
            && j >= samples->unk1C[i]) {
            samples->blocked[i] = 1;
            actor->unk5AC_12 = 1;
        }
    }

    if (!actor->unk0.unkA_0) {
        return;
    }

    i = actor->unk1848.unk4 + ONE / 16;
    i /= ONE / 8;

    for (j = 0; j < 3; ++j) {
        delta = vs_battleRelativeSampleHeight(samples, i, j - 1, actor->unk0.position.vy);

        if (delta < -255) {
            return;
        }

        if (delta >= -192) {
            return;
        }
    }

    for (j = 0; j < 5; ++j) {
        delta = vs_battleRelativeSampleHeight(samples, i, j + 2, actor->unk0.position.vy);

        if (delta < -192) {
            return;
        }
    }

    samples->unk1C[i] = actor->unk0.position.vy;
    actor->unk5AC_12 = 0;
}

void func_800A7524(vs_ShpModel* actor, SVECTOR* motion)
{
    D_1F8003BC_t* scratch;
    int x;
    int z;

    if (!actor->unk5AC_12) {
        return;
    }

    scratch = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    x = 0;
    z = (scratch->blocked[0] != 0) * 16;

    if (scratch->blocked[1]) {
        x = 8;
        z += 8;
    }

    if (scratch->blocked[2]) {
        x += 16;
    }

    if (scratch->blocked[3]) {
        x += 8;
        z -= 8;
    }

    if (scratch->blocked[4]) {
        z -= 16;
    }

    if (scratch->blocked[5]) {
        x -= 8;
        z -= 8;
    }

    if (scratch->blocked[6]) {
        x -= 16;
    }

    if (scratch->blocked[7]) {
        x -= 8;
        z += 8;
    }

    if (x > 16) {
        x = 16;
    }

    if (x < -16) {
        x = -16;
    }

    if (z > 16) {
        z = 16;
    }

    if (z < -16) {
        z = -16;
    }

    if (x != 0) {
        if (x < 0) {
            if (motion->vx > 0) {
                motion->vx = 0;
            }
        } else if (motion->vx < 0) {
            motion->vx = 0;
        }
    }

    if (z != 0) {
        if (z < 0) {
            if (motion->vz > 0) {
                motion->vz = 0;
            }
        } else if (motion->vz < 0) {
            motion->vz = 0;
        }
    }

    motion->vx += x;
    motion->vz += z;
    actor->unk6EE = 0;
    actor->unk6EF = 0;
}

static int func_800A76BC(vs_ShpModel* actor, SVECTOR* motion, int* step, int mode)
{
    int xSteps[5];
    int zSteps[5];
    int savedSectors[2];
    SVECTOR probe;
    SVECTOR probe2;
    SVECTOR savedX;
    SVECTOR savedZ;
    MpdTile* savedTiles[2];
    int sideOffset;
    int sectorTurn;
    int diag;
    int radius;
    D_1F8003BC_t* scratch = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    int sector;
    int axisOffset;
    int axisDiag;
    int offsetZ;
    int diagZ;
    int sideMove;
    int sideDiag;

    scratch->unk18 = actor;
    actor->unk5AC_14 = actor->unk5AC_13;
    actor->unk5AC_13 = 0;
    radius = actor->unk63C;
    diag = rsin(ONE / 8) * radius / ONE;
    scratch->unk0 = -192;

    if (actor->unk0.weaponDrawn != 0) {
        scratch->unk40 = -64;
    } else if (actor->unk5AC_3 != 0) {
        scratch->unk0 = -320;
        scratch->unk40 = -64;
    } else {
        scratch->unk40 = -256;
    }

    if (mode != 0) {
        scratch->unk40 = -256;
        actor->unk5AC_10 = 0;
        actor->unk5AC_12 = 0;

        if (actor->unk0.unkC_0 == 0) {
            savedTiles[0] = getWalkableTileAtPosition(
                &actor->unk0.position, actor->unk0.currentTile.surface);

            if (savedTiles[0] == NULL) {
                actor->unk5AC_10 = 1;
            }
        }

        probe.vx = actor->unk0.position.vx + motion->vx;
        probe.vz = actor->unk0.position.vz + motion->vz;
        scratch->unk1C[0] = actor->unk0.position.vy;
        scratch->unk0 = 0;
        xSteps[0] = func_800A8B34(&probe, 0);
        D_800F4B08 = probe;

        if (xSteps[0] == 255) {
            *step = 0;
            return 3;
        }

        D_800F49F0 = savedTiles[0];
        *step = xSteps[0];

        if (*step >= 2) {
            *step = 1;
        }

        return 0;
    }

    if (func_800A8FD4(actor, motion) == 0) {
        return 3;
    }

    func_800A70DC(actor, diag);
    func_800A7524(actor, motion);
    actor->unk5AC_10 = 0;

    if (actor->unk0.unkC_0 == 0) {
        savedTiles[0] = getWalkableTileAtPosition(
            &actor->unk0.position, actor->unk0.currentTile.surface);

        if (savedTiles[0] == NULL) {
            actor->unk5AC_10 = 1;
        } else {
            actor->unk5AC_10 = 0;
        }
    }

    if (motion->vx == 0) {
        xSteps[0] = 255;
        goto probe_z;
    }

    if (motion->vz == 0) {
        zSteps[0] = 255;
        goto probe_x;
    }

    if (motion->vx < 0) {
        axisOffset = -radius;
        axisDiag = -diag;
        sector = 2;
    } else {
        axisOffset = radius;
        axisDiag = diag;
        sector = 6;
    }

    if (motion->vz < 0) {
        offsetZ = -radius;
        diagZ = -diag;

        if (sector == 2) {
            sector = 1;
        } else {
            sector = 7;
        }
    } else {
        offsetZ = radius;
        diagZ = diag;

        if (sector == 2) {
            sector = 3;
        } else {
            sector = 5;
        }
    }

    probe.vx = actor->unk0.position.vx + motion->vx + axisDiag;
    probe.vz = actor->unk0.position.vz + motion->vz + diagZ;
    xSteps[0] = func_800A8B34(&probe, sector);
    D_800F4B08 = probe;
    savedTiles[0] = D_800F49F0;

    sector -= 2;
    probe.vx -= axisDiag * 2;
    xSteps[1] = func_800A8B34(&probe, sector);

    sector += 4;
    probe.vx += axisDiag * 2;
    probe.vz -= diagZ * 2;
    xSteps[2] = func_800A8B34(&probe, sector);

    sector -= 3;
    probe.vx -= axisDiag;
    probe.vz += diagZ + offsetZ;
    xSteps[3] = func_800A8B34(&probe, sector);

    sector += 2;
    probe.vx += axisOffset;
    probe.vz -= offsetZ;
    xSteps[4] = func_800A8B34(&probe, sector);

    axisOffset = D_800F4B08.vy - actor->unk0.position.vy;
    axisDiag = axisOffset / 64;

    if ((axisOffset & 0x3F) != 0) {
        --axisDiag;
    }

    axisDiag = -axisDiag;

    if (axisDiag <= 0) {
        axisDiag = 1;
    }

    if ((xSteps[0] != 255) && (xSteps[1] <= axisDiag) && (xSteps[2] <= axisDiag)
        && (xSteps[3] <= axisDiag) && (xSteps[4] <= axisDiag)
        && ((xSteps[0] < 4) || ((sector & 1) != 0))) {
        D_800F49F9 = (sector - 1) & 7;
        D_800F49F0 = savedTiles[0];
        *step = xSteps[0];
        return 0;
    }

    if (motion->vx != 0) {
    probe_x:
        if (motion->vx < 0) {
            axisOffset = -radius;
            axisDiag = -diag;
            sector = 2;
        } else {
            axisOffset = radius;
            axisDiag = diag;
            sector = 6;
        }

        probe.vx = actor->unk0.position.vx + motion->vx + axisOffset;
        probe.vz = actor->unk0.position.vz;
        xSteps[0] = func_800A8B34(&probe, sector);
        memcpy(&savedX, &probe, sizeof savedX);
        savedSectors[0] = sector;
        savedTiles[0] = D_800F49F0;

        sector -= 2;
        probe.vx -= axisOffset;
        probe.vz += axisOffset;
        xSteps[1] = func_800A8B34(&probe, sector);

        sector += 4;
        probe.vz -= axisOffset * 2;
        xSteps[2] = func_800A8B34(&probe, sector);

        sector -= 3;
        probe.vx += axisDiag;
        probe.vz += axisOffset + axisDiag;
        xSteps[3] = func_800A8B34(&probe, sector);

        sector += 2;
        probe.vz -= axisDiag * 2;
        xSteps[4] = func_800A8B34(&probe, sector);
    } else {
        xSteps[0] = 255;
    }

    if (motion->vz != 0) {
    probe_z:
        if (motion->vz < 0) {
            axisOffset = -radius;
            axisDiag = -diag;
            sector = 0;
        } else {
            axisOffset = radius;
            axisDiag = diag;
            sector = 4;
        }

        probe.vx = actor->unk0.position.vx;
        probe.vz = actor->unk0.position.vz + motion->vz + axisOffset;
        zSteps[0] = func_800A8B34(&probe, sector);
        memcpy(&savedZ, &probe, sizeof savedZ);
        savedSectors[1] = sector;
        savedTiles[1] = D_800F49F0;

        sector -= 2;
        probe.vx -= axisOffset;
        probe.vz -= axisOffset;
        zSteps[1] = func_800A8B34(&probe, sector);

        sector += 4;
        probe.vx += axisOffset * 2;
        zSteps[2] = func_800A8B34(&probe, sector);

        sector -= 3;
        probe.vx -= axisOffset + axisDiag;
        probe.vz += axisDiag;
        zSteps[3] = func_800A8B34(&probe, sector);

        sector += 2;
        probe.vx += axisDiag * 2;
        zSteps[4] = func_800A8B34(&probe, sector);
    } else {
        zSteps[0] = 255;
    }

    if ((ABS(motion->vx) == ABS(motion->vz)) || (ABS(motion->vx) >= ABS(motion->vz))) {
        axisOffset = savedX.vy - actor->unk0.position.vy;
        axisDiag = axisOffset / 64;

        if ((axisOffset & 0x3F) != 0) {
            --axisDiag;
        }

        axisDiag = -axisDiag;

        if (axisDiag <= 0) {
            axisDiag = 1;
        }

        if ((xSteps[0] != 255) && (xSteps[1] <= axisDiag) && (xSteps[2] <= axisDiag)
            && (xSteps[3] <= axisDiag) && (xSteps[4] <= axisDiag)) {
            if ((actor->unk5AC_14 == 0)
                || !(((motion->vx < 0) && (actor->unk17FE == 6))
                     || ((motion->vx >= 0) && (actor->unk17FE == 2)))) {
                motion->vz = 0;
                *step = xSteps[0];
                D_800F4B08 = savedX;
                D_800F49F0 = savedTiles[0];
                D_800F49F9 = savedSectors[0];
                return 1;
            }
        } else if ((zSteps[0] != 255) && (zSteps[1] < 2) && (zSteps[2] < 2)
                   && (zSteps[3] < 2) && (zSteps[4] < 2)) {
            if ((actor->unk5AC_14 == 0)
                || !(((motion->vz < 0) && (actor->unk17FE == 4))
                     || ((motion->vz >= 0) && (actor->unk17FE == 0)))) {
                motion->vx = 0;
                *step = zSteps[0];
                D_800F4B08 = savedZ;
                D_800F49F0 = savedTiles[1];
                D_800F49F9 = savedSectors[1];
                return 2;
            }
        }

        if (actor->unk0.unkA_0 != 0) {
            return 3;
        }

        if (motion->vx < 0) {
            axisOffset = -radius;
            axisDiag = -diag;
            sector = 2;
        } else {
            axisOffset = radius;
            axisDiag = diag;
            sector = 6;
        }

        --sector;
        probe.vx = actor->unk0.position.vx + motion->vx + axisOffset;
        probe.vz = actor->unk0.position.vz + axisOffset;
        zSteps[0] = func_800A8B34(&probe, sector);

        sector += 2;
        probe2.vx = probe.vx;
        probe2.vz = actor->unk0.position.vz - axisOffset;
        zSteps[1] = func_800A8B34(&probe2, sector);

        if ((zSteps[0] == 255) && (zSteps[1] == 255)) {
            return 3;
        }

        offsetZ = motion->vx / 2;

        if (zSteps[0] < 2) {
            if (zSteps[1] < 2) {
                sector -= 2;
                probe.vx = actor->unk0.position.vx + motion->vx;
                probe.vz = actor->unk0.position.vz + axisOffset;
                zSteps[2] = func_800A8B34(&probe, sector);

                sector += 2;
                probe2.vx = probe.vx;
                probe2.vz = actor->unk0.position.vz - axisOffset;
                zSteps[3] = func_800A8B34(&probe2, sector);

                if ((zSteps[2] == 255) && (zSteps[3] == 255)) {
                    return 3;
                }

                if ((zSteps[2] > 0)
                    || ((zSteps[3] <= 0) && ((zSteps[0] != 0) || (zSteps[1] != 1))
                        && (((zSteps[0] == 1) && (zSteps[1] == 1))
                            || (probe.vy <= probe2.vy)))) {
                    goto x_slide_neg;
                }
            }

            sideOffset = axisOffset;
            sideDiag = -axisDiag;
            sideMove = offsetZ;
            diagZ = 1;
            sectorTurn = -3;

        x_slide_common:
            sector -= diagZ;
            probe.vx = actor->unk0.position.vx + offsetZ + axisOffset;
            probe.vz = actor->unk0.position.vz + sideMove;
            zSteps[1] = func_800A8B34(&probe, sector);

            if (zSteps[1] < scratch->unk40) {
                zSteps[1] = 255;
            }

            sector += diagZ;
            probe.vx = actor->unk0.position.vx + offsetZ + axisDiag;
            probe.vz = actor->unk0.position.vz + sideMove + sideDiag;
            zSteps[2] = func_800A8B34(&probe, sector);

            if (zSteps[2] < scratch->unk40) {
                zSteps[2] = 255;
            }

            sector += sectorTurn;
            probe.vx = actor->unk0.position.vx;
            probe.vz = actor->unk0.position.vz + offsetZ + sideOffset;
            zSteps[3] = func_800A8B34(&probe, sector);

            if (zSteps[3] < scratch->unk40) {
                zSteps[3] = 255;
            }

            D_800F4B08 = probe;

            if ((zSteps[1] < 2) && (zSteps[2] < 2)) {
                if (zSteps[3] < 2) {
                    probe.vx = actor->unk0.position.vx + offsetZ;
                    probe.vz = actor->unk0.position.vz + sideMove + sideOffset;
                    zSteps[0] = func_800A8B34(&probe, sector);

                    if (zSteps[0] < 2) {
                        sector += diagZ;
                        axisOffset = 0;
                    x_slide_done:
                        motion->vx = offsetZ;
                        motion->vz = sideMove;
                        *step = zSteps[3];
                        actor->unk17FE = sector & 7;
                        actor->unk5AC_13 = 1;
                        return axisOffset;
                    }
                }
            } else if (zSteps[3] < 2) {
                offsetZ = 0;
                axisOffset = 2;
                goto x_slide_done;
            }
        } else if (zSteps[1] < 2) {
        x_slide_neg:
            sector -= 2;
            sideOffset = -axisOffset;
            sideDiag = axisDiag;
            sideMove = -offsetZ;
            diagZ = -1;
            sectorTurn = 3;
            goto x_slide_common;
        }
    } else {
        axisOffset = savedZ.vy - actor->unk0.position.vy;
        axisDiag = axisOffset / 64;

        if ((axisOffset & 0x3F) != 0) {
            --axisDiag;
        }

        axisDiag = -axisDiag;

        if (axisDiag <= 0) {
            axisDiag = 1;
        }

        if ((zSteps[0] != 255) && (zSteps[1] <= axisDiag) && (zSteps[2] <= axisDiag)
            && (zSteps[3] <= axisDiag) && (zSteps[4] <= axisDiag)) {
            if ((actor->unk5AC_14 == 0)
                || !(((motion->vz < 0) && (actor->unk17FE == 4))
                     || ((motion->vz >= 0) && (actor->unk17FE == 0)))) {
                motion->vx = 0;
                *step = zSteps[0];
                D_800F4B08 = savedZ;
                D_800F49F0 = savedTiles[1];
                D_800F49F9 = savedSectors[1];
                return 2;
            }
        } else if ((xSteps[0] != 255) && (xSteps[1] < 2) && (xSteps[2] < 2)
                   && (xSteps[3] < 2) && (xSteps[4] < 2)) {
            if ((actor->unk5AC_14 == 0)
                || !(((motion->vx < 0) && (actor->unk17FE == 6))
                     || ((motion->vx >= 0) && (actor->unk17FE == 2)))) {
                motion->vz = 0;
                *step = xSteps[0];
                D_800F4B08 = savedX;
                D_800F49F0 = savedTiles[0];
                D_800F49F9 = savedSectors[0];
                return 1;
            }
        }

        if (actor->unk0.unkA_0 != 0) {
            return 3;
        }

        if (motion->vz < 0) {
            axisOffset = -radius;
            axisDiag = -diag;
            sector = 0;
        } else {
            axisOffset = radius;
            axisDiag = diag;
            sector = 4;
        }

        --sector;
        probe.vz = actor->unk0.position.vz + motion->vz + axisOffset;
        probe.vx = actor->unk0.position.vx - axisOffset;
        zSteps[0] = func_800A8B34(&probe, sector);

        sector += 2;
        probe2.vz = probe.vz;
        probe2.vx = actor->unk0.position.vx + axisOffset;
        zSteps[1] = func_800A8B34(&probe2, sector);

        if ((zSteps[0] == 255) && (zSteps[1] == 255)) {
            return 3;
        }

        offsetZ = motion->vz / 2;

        if (zSteps[0] < 2) {
            if (zSteps[1] < 2) {
                sector -= 2;
                probe.vz = actor->unk0.position.vz + motion->vz;
                probe.vx = actor->unk0.position.vx - axisOffset;
                zSteps[2] = func_800A8B34(&probe, sector);

                sector += 2;
                probe2.vz = probe.vz;
                probe2.vx = actor->unk0.position.vx + axisOffset;
                zSteps[3] = func_800A8B34(&probe2, sector);

                if ((zSteps[2] == 255) && (zSteps[3] == 255)) {
                    return 3;
                }

                if ((zSteps[2] > 0)
                    || ((zSteps[3] <= 0) && ((zSteps[0] != 0) || (zSteps[1] != 1))
                        && (((zSteps[0] == 1) && (zSteps[1] == 1))
                            || (probe.vy <= probe2.vy)))) {
                    goto z_slide_pos;
                }
            }

            sideOffset = -axisOffset;
            sideDiag = axisDiag;
            sideMove = -offsetZ;
            diagZ = 1;
            sectorTurn = -3;

        z_slide_common:
            sector -= diagZ;
            probe.vz = actor->unk0.position.vz + offsetZ + axisOffset;
            probe.vx = actor->unk0.position.vx + sideMove;
            zSteps[1] = func_800A8B34(&probe, sector);

            if (zSteps[1] < scratch->unk40) {
                zSteps[1] = 255;
            }

            sector += diagZ;
            probe.vz = actor->unk0.position.vz + offsetZ + axisDiag;
            probe.vx = actor->unk0.position.vx + sideMove + sideDiag;
            zSteps[2] = func_800A8B34(&probe, sector);

            if (zSteps[2] < scratch->unk40) {
                zSteps[2] = 255;
            }

            sector += sectorTurn;
            probe.vz = actor->unk0.position.vz;
            probe.vx = actor->unk0.position.vx + sideMove + sideOffset;
            zSteps[3] = func_800A8B34(&probe, sector);

            if (zSteps[3] < scratch->unk40) {
                zSteps[3] = 255;
            }

            D_800F4B08 = probe;

            if ((zSteps[1] < 2) && (zSteps[2] < 2)) {
                if (zSteps[3] < 2) {
                    probe.vx = actor->unk0.position.vx + sideMove + sideOffset;
                    probe.vz = actor->unk0.position.vz + offsetZ;
                    zSteps[0] = func_800A8B34(&probe, sector);

                    if (zSteps[0] < 2) {
                        sector += diagZ;
                        axisOffset = 0;
                    z_slide_done:
                        motion->vz = offsetZ;
                        motion->vx = sideMove;
                        *step = zSteps[3];
                        actor->unk17FE = sector & 7;
                        actor->unk5AC_13 = 1;
                        return axisOffset;
                    }
                }
            } else if (zSteps[3] < 2) {
                offsetZ = 0;
                axisOffset = 1;
                goto z_slide_done;
            }
        } else if (zSteps[1] < 2) {
        z_slide_pos:
            sector -= 2;
            sideOffset = axisOffset;
            sideDiag = -axisDiag;
            sideMove = offsetZ;
            diagZ = -1;
            sectorTurn = 3;
            goto z_slide_common;
        }
    }

    return 3;
}

static int func_800A8B34(SVECTOR* arg0, int arg1)
{
    MpdTile* ent;
    int h;
    int elev2;
    int gx;
    int gz;
    int r;
    int los;
    int diff;
    int q;
    D_1F8003BC_t* sb = VS_SCRATCH_AT(D_1F8003BC_t*, 0x3BC);
    vs_ShpModel* actor = sb->unk18;
    int limit = sb->unk1C[arg1 & 7];

    if (actor->unk5AC_9 || actor->unk5AC_10) {
        return 0;
    }

    gx = arg0->vx / 128;
    gz = arg0->vz / 128;
    elev2 = func_8008DD0C(arg0->vx, arg0->vz);
    elev2 <<= 17;
    elev2 >>= 17;

    if (limit + sb->unk0 < elev2) {
        return 0xFF;
    }

    ent = getWalkableTileAtPosition(arg0, 0);

    if (ent == NULL) {
        return 0xFF;
    }

    h = getTerrainHeight(arg0->vx, arg0->vz);

    if (h < 0) {
        return 0xFF;
    }

    h <<= 17;
    h >>= 17;

    r = func_800A92B8(gx, gz);

    if (r != 0) {
        h = r;
    }

    if (ent->unk0_17) {
        if (h >= 0) {
            h = 0xBB8;
        }
    }

    if (h - actor->unk0.position.vy < -0x17F) {
        return 0xFF;
    }

    los = func_800A9378(arg0->vx, limit, arg0->vz, 0);

    if (los == 0) {
        arg0->pad = 0;
    } else {
        arg0->pad = D_800F49F4;
        h = los;
    }

    arg0->pad |= D_800F49F8 << 8;

    if (sb->unk0 < elev2 - h) {
        return 0xFF;
    }

    if (h < sb->unk40 + limit) {
        return 0xFF;
    }

    if (func_800A8E84(actor, arg0) == 0) {
        return 0xFF;
    }

    arg0->vy = h;
    diff = h - limit;
    q = diff / 64;

    if (q >= 0) {
        return 0;
    }

    if (diff & 0x3F) {
        --q;
    }

    return -q;
}

VS_HIDDEN(getBoneScreenPosition);
VS_HIDDEN(findBoneIndex);
VS_HIDDEN(func_800A1648);
VS_HIDDEN(func_800A1720);
VS_HIDDEN(func_800A1AF8);
VS_HIDDEN(getActorPoint);
VS_HIDDEN(getLimbPosition);
VS_HIDDEN(func_800A2574);
VS_HIDDEN(func_800A2C48);
VS_HIDDEN(func_800A36E0);
VS_HIDDEN(func_800A3DB4);
VS_HIDDEN(func_800A41D0);
VS_HIDDEN(func_800A4494);
VS_HIDDEN(func_800A48CC);
VS_HIDDEN(func_800A4D8C);
VS_HIDDEN(func_800A30A0);
VS_HIDDEN(func_800A35A8);
VS_HIDDEN(func_800A3C00);
VS_HIDDEN(func_800A4828);
VS_HIDDEN(func_800A525C);
VS_HIDDEN(func_800A6EE8);
VS_HIDDEN(func_800A70DC);
VS_HIDDEN(func_800A7524);
VS_HIDDEN(func_800A3760);
VS_HIDDEN(func_800A38E0);
VS_HIDDEN(func_800A3E6C);
VS_HIDDEN(func_800A47C4);
VS_HIDDEN(func_800A4E68);
VS_HIDDEN(D_800F49F0);
VS_HIDDEN(D_800F49F4);
VS_HIDDEN(D_800F49F8);
VS_HIDDEN(D_800F49F9);
VS_HIDDEN(D_800F4B00);
VS_HIDDEN(func_800A208C);
VS_HIDDEN(func_800A249C);

VS_HIDDEN(D_800F49E8);
VS_HIDDEN(D_800F49EC);
VS_HIDDEN(D_800F4A00);
VS_HIDDEN(D_800F4B08);
VS_HIDDEN(D_800F4B10);
VS_HIDDEN(D_800F4B1C);

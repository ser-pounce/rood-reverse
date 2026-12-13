/* Types and code blocks shared by the effect headers. */

#ifndef VS_EFFECT_COMMON_H
#define VS_EFFECT_COMMON_H

#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "gpu.h"
#include <inline_c.h>

typedef struct {
    int tag;
    POLY_GT4 poly;
    int drawMode;
} vs_Gt4Prim;

typedef struct {
    u_char u;
    u_char v;
} vs_Uv;

/* State of the ring-like effects, which grow a radius and a height every frame. */
typedef struct {
    u_char lifetime;
    u_char effect;
    short pad;
    int radius;
    int radiusSpeed;
    int height;
    int heightSpeed;
    int angle;
    int age;
    TextureScriptState texture;
} vs_RingState;

/* Defines the table of the eight standard effect colors. */
#define VS_STANDARD_COLORS(name)                                                         \
    static CVECTOR name[] = { { 255, 255, 255 }, { 128, 128, 128 }, { 255, 128, 0 },     \
        { 0, 128, 255 }, { 0, 255, 0 }, { 255, 0, 255 }, { 0, 128, 0 },                  \
        { 128, 0, 128 } }

/* Offsets the effect position in `scratch` by the effect's anchor: nothing, the fixed
 * point D_800F5230.position, or the translation of `matrix`. */
#define VS_APPLY_ANCHOR(scratch, matrix)                                                 \
    switch ((scratch)->flags & 7) {                                                      \
    case 0:                                                                              \
        break;                                                                           \
                                                                                         \
    case 1:                                                                              \
        vs_battle_addVecToSvec(&(scratch)->unk98, &D_800F5230.position, &(scratch)->unk98);        \
        break;                                                                           \
                                                                                         \
    case 2:                                                                              \
        applyVector(&(scratch)->unk98, (matrix)->t[0], (matrix)->t[1], (matrix)->t[2],   \
            +=);                                                                         \
        break;                                                                           \
    }

/* Spawns the effect's secondary particles, positioned at the effect position in
 * `scratch`. */
#define VS_SPAWN_ATTACHED_PARTICLES(effect, scratch, instance, actorMatrix, anchor)      \
    if ((effect)->tickEffect) {                                                          \
        (anchor).scale = 0;                                                              \
        if ((effect)->flags & 0x20000) {                                                 \
            SetRotMatrix(actorMatrix);                                                   \
            SetTransMatrix(actorMatrix);                                                 \
            copyVector(&(scratch)->unk2C, &(scratch)->unk98);                            \
            gte_ldv0(&(scratch)->unk2C);                                                 \
            gte_rtv0tr2();                                                               \
            gte_stlvnl(&(scratch)->unk34);                                               \
            setVector(                                                                   \
                &(anchor).motion.position, (scratch)->unk34.vx * ONE,                    \
                (scratch)->unk34.vy * ONE, (scratch)->unk34.vz * ONE);                   \
        } else {                                                                         \
            setVector(                                                                   \
                &(anchor).motion.position, (scratch)->unk98.vx * ONE,                    \
                (scratch)->unk98.vy * ONE, (scratch)->unk98.vz * ONE);                   \
        }                                                                                \
        spawnParticles(instance, (effect)->tickEffect - 1, 0, 0, &(anchor));             \
    }

#endif

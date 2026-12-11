/* Shared animated nine-by-nine textured grid effect. The entry point is named by
 * entry.h. */

#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "scratch.h"
#define VS_GRID_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>
#include "effectCommon.h"

typedef struct {
    u_char lifetime;
    u_char effect;
    u_char u;
    u_char v;
    u_char uScroll;
    u_char vScroll;
    short tpage;
    short clut;
    short xSpacing;
    short xSpeed;
    short zSpacing;
    short zSpeed;
    short xPhase;
    short zPhase;
    int age;
} vs_GridState;
typedef struct {
    int tag;
    POLY_FT4 poly;
    int drawMode;
    int pad[3];
} vs_GridPrim;

int VS_GRID_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    int x[9];
    int z[9];
    SVECTOR vertices[9][9];
    int screen[9][9];
    int depths[9][9];
    CVECTOR color;
    u_char u[9];
    u_char v[9];
    EffectInstance* instance = D_800F53BC;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    int alive = 1;
    int depthMode;
    int xPhase;
    int zPhase;
    int row;
    int column;
    int xSpacing;
    int zSpacing;
    int acceleration;
    int zAcceleration;
    int uvBase;
    int sample;
    vs_GridState* state = arg0->unk8;
    EffectDefinition* effect;
    MATRIX* matrix;

    switch (arg1) {
    case 1:
        state = vs_main_allocHeapR(sizeof *state);
        arg0->unk8 = state;
        state->effect = arg2 >> 8;
        state->lifetime = arg2;
        state->age = 0;
        state->xSpacing = state->xSpeed = 0;
        state->zSpacing = state->zSpeed = 0;
        state->xPhase = state->zPhase = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        state->tpage =
            ((effect->extra.page.tpage & 7) | ((effect->style & 7) << 5)) + 0x18;
        state->clut = ((effect->extra.page.clut & 7) << 6) | 0x3C30;
        /* homing[0] and homing[2] hold the texture origin, not a homing range. */
        state->u = effect->homing[0];
        state->v = effect->homing[2];
        state->uScroll = state->vScroll = 0;
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        scratch->flags = effect->flags;
        matrix = &instance->unk1C[effect->anchorSlot].world;
        vs_battle_lerpVector(
            effect->center, vs_battle_sampleCurve(effect->centerCurve, state->age),
            &scratch->unk98);

        VS_APPLY_ANCHOR(scratch, matrix)

        vs_battle_lerpVector(
            effect->extent, vs_battle_sampleCurve(effect->extentCurve, state->age),
            &scratch->unkA8);
        sample = vs_battle_sampleCurve(effect->forceCurve, state->age);
        vs_battle_lerpSvector(effect->forceMin, sample, &scratch->unkF8);
        vs_battle_lerpSvector(effect->forceMax, sample, &scratch->unk100);
        sample = vs_battle_sampleCurve(effect->forceRateCurve, state->age);
        vs_battle_lerpSvector(effect->forceRateMin, sample, &scratch->unk108);
        vs_battle_lerpSvector(effect->forceRateMax, sample, &scratch->unk110);
        vs_battle_lerpVector(
            effect->direction, vs_battle_sampleCurve(effect->directionCurve, state->age),
            &scratch->unkE8);
        vs_battle_lerpVector(
            effect->directionSpread,
            vs_battle_sampleCurve(effect->directionSpreadCurve, state->age),
            &scratch->unkC8);
        vs_battle_lerp2DVector(
            effect->speed, vs_battle_sampleCurve(effect->speedCurve, state->age),
            scratch->unk118);
        vs_battle_lerp2DVector(
            effect->mass, vs_battle_sampleCurve(effect->massCurve, state->age),
            scratch->unk124);
        vs_battle_lerp2DVector(
            effect->gravity, vs_battle_sampleCurve(effect->gravityCurve, state->age),
            scratch->unk12C);
        depthMode = func_800CFE1C(
            effect->radius, vs_battle_sampleCurve(effect->radiusCurve, state->age));
        state->xSpeed += scratch->unk108.vx;
        state->xSpacing += scratch->unkF8.vx + state->xSpeed;
        xSpacing = scratch->unkA8.vx + state->xSpacing;
        state->zSpeed += scratch->unk108.vy;
        state->zSpacing += scratch->unkF8.vy + state->zSpeed;
        zSpacing = scratch->unkA8.vy + state->zSpacing;
        state->xPhase += scratch->unkC8.vx;
        xPhase = state->xPhase;
        state->zPhase += scratch->unkC8.vy;
        zPhase = state->zPhase;
        column = acceleration = 0;

        for (sample = 0; sample < 5; ++sample) {
            x[4 - sample] = scratch->unk98.vx - column;
            x[4 + sample] = column + scratch->unk98.vx;
            column += xSpacing;
            xSpacing += acceleration + scratch->unk100.vx;
            acceleration += scratch->unk110.vx;
        }

        row = zAcceleration = 0;

        for (sample = 0; sample < 5; ++sample) {
            z[4 - sample] = scratch->unk98.vz - row;
            z[4 + sample] = row + scratch->unk98.vz;
            row += zSpacing;
            zSpacing += zAcceleration + scratch->unk100.vy;
            zAcceleration += scratch->unk110.vy;
        }

        for (row = 0; row < 9; ++row) {
            int angleX = xPhase;
            int angleZ = zPhase;

            xPhase += scratch->unk118[0];
            zPhase += scratch->unk118[1];

            for (column = 0; column < 9; ++column) {
                vertices[row][column].vx =
                    x[column] + ((rsin(angleX) * scratch->unkE8.vx) >> 12);
                vertices[row][column].vz =
                    z[row] + ((rcos(angleZ) * scratch->unkE8.vy) >> 12);
                vertices[row][column].vy = scratch->unk98.vy;
                angleX += scratch->unkC8.vx;
                angleZ += scratch->unkC8.vy;
            }
        }

        if (effect->rCurve) {
            sample = vs_battle_sampleCurve(effect->rCurve, state->age) * 2;
            color.r = sample >= 256 ? 255 : sample;
        } else {
            color.r = 128;
        }

        if (effect->gCurve) {
            sample = vs_battle_sampleCurve(effect->gCurve, state->age) * 2;
            color.g = sample >= 256 ? 255 : sample;
        } else {
            color.g = 128;
        }

        if (effect->bCurve) {
            sample = vs_battle_sampleCurve(effect->bCurve, state->age) * 2;
            color.b = sample >= 256 ? 255 : sample;
        } else {
            color.b = 128;
        }

        color.cd = primPolyFT4 | primSemiTrans;
        uvBase = state->u + state->uScroll;
        state->uScroll = (state->uScroll + scratch->unk12C[0]) % effect->mass[0];

        for (sample = 0; sample < 9; ++sample) {
            u[sample] = uvBase + effect->mass[0] * sample / 8;
        }

        uvBase = state->v + state->vScroll;
        state->vScroll = (state->vScroll + scratch->unk12C[1]) % effect->mass[2];

        for (sample = 0; sample < 9; ++sample) {
            v[sample] = uvBase + effect->mass[2] * sample / 8;
        }

        if (scratch->flags & 0x20000) {
            SetRotMatrix(&instance->unk1C[effect->anchorSlot].view);
            SetTransMatrix(&instance->unk1C[effect->anchorSlot].view);
        } else {
            SetRotMatrix(&vs_scratch.viewMatrix);
            SetTransMatrix(&vs_scratch.viewMatrix);
        }

        for (row = 0; row < 9; ++row) {
            for (column = 0; column < 9; ++column) {
                gte_ldv0(&vertices[row][column]);
                gte_rtps2();
                gte_stsxy(&screen[row][column]);
                gte_stszotz(&depths[row][column]);
            }
        }

        for (row = 0; row < 8; ++row) {
            for (column = 0; column < 8; ++column) {
                vs_GridPrim* prim;
                int depth = (depths[row][column] + depths[row][column + 1]
                                + depths[row + 1][column] + depths[row + 1][column + 1])
                              / 4
                          + scratch->unkA8.vz;

                if ((depth >= ONE / 2) || (depth <= vs_main_nearClip)) {
                    continue;
                }

                switch (depthMode) {
                case 0:
                    break;

                case 1:
                    depth = 0x7FE;
                    break;

                case 2:
                    depth = -15;
                    break;

                case 3:
                    depth = -13;
                    break;

                case 4:
                    depth = -11;
                    break;

                case 5:
                    if (depth - 16 > vs_main_nearClip) {
                        depth -= 16;
                    }
                    break;
                }

                prim = vs_scratch.nextPrim;
                vs_scratch.nextPrim = prim + 1;
                prim->poly.tag = _get_mode(0, 0, 0);
                prim->drawMode = _get_mode(0, 1, 0);
                *(int*)&prim->poly.x0 = screen[row][column];
                *(int*)&prim->poly.x1 = screen[row][column + 1];
                *(int*)&prim->poly.x2 = screen[row + 1][column];
                *(int*)&prim->poly.x3 = screen[row + 1][column + 1];
                *(int*)&prim->poly.r0 = *(int*)&color;
                prim->poly.u0 = prim->poly.u2 = u[column];
                prim->poly.u1 = prim->poly.u3 = u[column + 1];
                prim->poly.v0 = prim->poly.v1 = v[row];
                prim->poly.v2 = prim->poly.v3 = v[row + 1];
                prim->poly.tpage = state->tpage;
                prim->poly.clut = state->clut;
                prim->tag =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFFFFFF) | 0x0B000000;
                ((u_long*)vs_scratch.depthOt)[depth] =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                    | ((u_long)prim & 0xFFFFFF);
            }
        }

        ++state->age;

        if (state->lifetime) {
            --state->lifetime;

            if (!state->lifetime) {
                alive = 0;
            }
        }
        break;

    case 3:
        state->lifetime = 1;
        break;

    case 4:
        alive = 0;
        break;
    }

    return alive;
}
#undef VS_GRID_FUNCTION

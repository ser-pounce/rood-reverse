/* Shared five-row, sixteen-column radial surface effect with per-row color factors, or
 * the nine-row surface mirrored about its middle row if VS_SURFACE_MIRRORED is defined
 * (see mirroredSurfaces.h). The texture spans the whole surface once unless the overlay
 * defines VS_SURFACE_TEXTURE_COLUMNS, in which case it repeats every that many columns.
 * The entry point is named by entry.h. */

#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "scratch.h"
#define VS_SURFACE_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "src/SLUS_010.40/32154.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>

#ifdef VS_SURFACE_TEXTURE_COLUMNS
#define VS_SURFACE_TEXTURE_COLUMN(column) ((column) & (VS_SURFACE_TEXTURE_COLUMNS - 1))
#else
#define VS_SURFACE_TEXTURE_COLUMNS 16
#define VS_SURFACE_TEXTURE_COLUMN(column) (column)
#endif

#ifndef VS_SURFACE_TYPES
#define VS_SURFACE_TYPES

/* Declares the surface effect state type `name` with a color factor for each of `rows`.
 */
#define VS_SURFACE_STATE_TYPE(name, rows)                                                \
    typedef struct {                                                                     \
        u_char lifetime;                                                                 \
        u_char effect;                                                                   \
        short pad;                                                                       \
        int radius;                                                                      \
        int radiusSpeed;                                                                 \
        int height;                                                                      \
        int heightSpeed;                                                                 \
        int age;                                                                         \
        int factors[rows];                                                               \
        TextureScriptState texture;                                                      \
    } name;

VS_SURFACE_STATE_TYPE(vs_SurfaceState, 5)
VS_SURFACE_STATE_TYPE(vs_MirrorSurfaceState, 9)

#undef VS_SURFACE_STATE_TYPE
#endif

#ifdef VS_SURFACE_MIRRORED
#define VS_SURFACE_ROWS 9
#define VS_SURFACE_STATE vs_MirrorSurfaceState
#else
#define VS_SURFACE_ROWS 5
#define VS_SURFACE_STATE vs_SurfaceState
#endif

#include "sphericalSurfaceVertices.h"
#include "effectCommon.h"

int VS_SURFACE_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    SVECTOR vertices[VS_SURFACE_ROWS][16];
    int screen[VS_SURFACE_ROWS][16];
    int depths[VS_SURFACE_ROWS][16];
    CVECTOR colors[VS_SURFACE_ROWS];
    u_char u[VS_SURFACE_TEXTURE_COLUMNS + 1];
    u_char v[VS_SURFACE_ROWS];
    EffectInstance* instance;
    int alive;
    int heightStep;
    int row;
    int column;
    int radiusStep;
    int radiusValue;
    int heightValue;
    int sample;
#ifdef VS_SURFACE_MIRRORED
    int curveIndex;
#endif
    int initIndex;
    VS_SURFACE_STATE* state;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    EffectDefinition* effect;
    MATRIX* actorMatrix;
    vs_PFileTextureRect* texture;

    alive = 1;
    state = arg0->unk8;
    instance = D_800F53BC;

    switch (arg1) {
    case 1:
        state = vs_main_allocHeapR(sizeof *state);
        arg0->unk8 = state;
        state->effect = arg2 >> 8;
        state->lifetime = arg2;
        state->radiusSpeed = 0;
        state->radius = 0;
        state->heightSpeed = 0;
        state->height = 0;
        state->age = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];

#ifdef VS_SURFACE_MIRRORED
        curveIndex = effect->style;

        if (curveIndex) {
            sample = D_800F569C->curveBlock->curveSizes[curveIndex];
#else
        if (effect->style) {
            sample = D_800F569C->curveBlock->curveSizes[effect->style];
#endif

            if (sample >= 2) {
                --sample;
            }

            for (initIndex = 0; initIndex < VS_SURFACE_ROWS; ++initIndex) {
                state->factors[initIndex] =
                    D_800F569C->curves[effect->style]
                                      [sample * initIndex / (VS_SURFACE_ROWS - 1)] *
                    2;

                if (state->factors[initIndex] == 256) {
                    state->factors[initIndex] = 255;
                }
            }
        } else {
            int maxFactor = 255;

            for (initIndex = VS_SURFACE_ROWS - 1; initIndex >= 0; --initIndex) {
                state->factors[initIndex] = maxFactor;
            }
        }

        func_800D6CCC((int*)&state->texture);
        initTextureScript(
            &state->texture, effect->extra.texture.index, effect->extra.texture.script);
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        scratch->flags = effect->flags;
        actorMatrix = &instance->unk1C[effect->anchorSlot].world;
        vs_battle_lerpVector(
            effect->center, vs_battle_sampleCurve(effect->centerCurve, state->age),
            &scratch->unk98);

        VS_APPLY_ANCHOR(scratch, actorMatrix)

#ifndef VS_SURFACE_MIRRORED
        heightStep = 0;
#endif
        vs_battle_lerpVector(
            effect->extent, vs_battle_sampleCurve(effect->extentCurve, state->age),
            &scratch->unkA8);
#ifndef VS_SURFACE_MIRRORED
        radiusStep = 0;
#endif
        sample = vs_battle_sampleCurve(effect->forceCurve, state->age);
        vs_battle_lerpSvector(effect->forceMin, sample, &scratch->unkF8);
        vs_battle_lerpSvector(effect->forceMax, sample, &scratch->unk100);
        sample = vs_battle_sampleCurve(effect->forceRateCurve, state->age);
        vs_battle_lerpSvector(effect->forceRateMin, sample, &scratch->unk108);
        vs_battle_lerpSvector(effect->forceRateMax, sample, &scratch->unk110);
        vs_battle_lerpVector(
            effect->directionSpread,
            vs_battle_sampleCurve(effect->directionSpreadCurve, state->age),
            &scratch->unkC8);
        vs_battle_lerp2DVector(
            effect->speed, vs_battle_sampleCurve(effect->speedCurve, state->age),
            scratch->unk118);
        state->heightSpeed += scratch->unk108.vy;
        state->height += scratch->unkF8.vy + state->heightSpeed;
        heightValue = state->height + scratch->unkA8.vy;
        state->radiusSpeed += scratch->unk108.vx;
        state->radius += scratch->unkF8.vx + state->radiusSpeed;
        radiusValue = state->radius + scratch->unkA8.vx;
#ifdef VS_SURFACE_MIRRORED
        heightStep = 0;
        radiusStep = 0;
#endif

        for (row = 0; row < VS_SURFACE_ROWS; ++row) {
#ifdef VS_SURFACE_MIRRORED
            if (row < 5) {
                for (column = 0; column < 16; ++column) {
                    vertices[row][column].vx =
                        scratch->unk98.vx
                        + ((VS_SURFACE_VERTICES[4 - row][column].vx * radiusValue) >> 12);
                    vertices[row][column].vz =
                        scratch->unk98.vz
                        + ((VS_SURFACE_VERTICES[4 - row][column].vz * radiusValue) >> 12);
                    vertices[row][column].vy =
                        scratch->unk98.vy
                        + ((VS_SURFACE_VERTICES[4 - row][column].vy * heightValue) >> 12);
                }
            } else {
                for (column = 0; column < 16; ++column) {
                    vertices[row][column].vx =
                        scratch->unk98.vx
                        + ((VS_SURFACE_VERTICES[row - 4][column].vx * radiusValue) >> 12);
                    vertices[row][column].vz =
                        scratch->unk98.vz
                        + ((VS_SURFACE_VERTICES[row - 4][column].vz * radiusValue) >> 12);
                    vertices[row][column].vy =
                        scratch->unk98.vy
                        + ((-VS_SURFACE_VERTICES[row - 4][column].vy * heightValue)
                            >> 12);
                }
            }
#else
            for (column = 0; column < 16; ++column) {
                vertices[row][column].vx =
                    scratch->unk98.vx
                    + ((VS_SURFACE_VERTICES[row][column].vx * radiusValue) >> 12);
                vertices[row][column].vz =
                    scratch->unk98.vz
                    + ((VS_SURFACE_VERTICES[row][column].vz * radiusValue) >> 12);
                vertices[row][column].vy =
                    scratch->unk98.vy
                    + ((VS_SURFACE_VERTICES[row][column].vy * heightValue) >> 12);
            }
#endif

            radiusStep += scratch->unk110.vx;
            radiusValue += radiusStep + scratch->unk100.vx;
            heightStep += scratch->unk110.vy;
            heightValue += heightStep + scratch->unk100.vy;

            if (effect->rCurve) {
                colors[row].r = state->factors[row]
                              * vs_battle_sampleCurve(effect->rCurve, state->age) / 128;
            } else {
                colors[row].r = state->factors[row];
            }

            if (effect->gCurve) {
                colors[row].g = state->factors[row]
                              * vs_battle_sampleCurve(effect->gCurve, state->age) / 128;
            } else {
                colors[row].g = state->factors[row];
            }

            if (effect->bCurve) {
                colors[row].b = state->factors[row]
                              * vs_battle_sampleCurve(effect->bCurve, state->age) / 128;
            } else {
                colors[row].b = state->factors[row];
            }

            colors[row].cd = primPolyGT4SemiTrans;
        }

        if (scratch->flags & 0x20000) {
            SetRotMatrix(&instance->unk1C[effect->anchorSlot].view);
            SetTransMatrix(&instance->unk1C[effect->anchorSlot].view);
        } else {
            SetRotMatrix(&vs_scratch.viewMatrix);
            SetTransMatrix(&vs_scratch.viewMatrix);
        }

        for (row = 0; row < VS_SURFACE_ROWS; ++row) {
            for (column = 0; column < 16; ++column) {
                gte_ldv0(&vertices[row][column]);
                gte_rtps2();
                gte_stsxy(&screen[row][column]);
                gte_stszotz(&depths[row][column]);
            }
        }

        stepTextureScript(&state->texture);
        texture = &D_800F569C->textureRects[state->texture.textureFrame->firstRect];

        for (sample = 0; sample < VS_SURFACE_TEXTURE_COLUMNS + 1; ++sample) {
            u[sample] = texture->u + texture->w * sample / VS_SURFACE_TEXTURE_COLUMNS;
        }

        for (sample = 0; sample < VS_SURFACE_ROWS; ++sample) {
            v[sample] = texture->v + texture->h * sample / (VS_SURFACE_ROWS - 1);
        }

        for (row = 0; row < VS_SURFACE_ROWS - 1; ++row) {
            int depth;
            vs_Gt4Prim* prim;

            for (column = 0; column < 15; ++column) {
                depth = (depths[row][column] + depths[row][column + 1]
                            + depths[row + 1][column] + depths[row + 1][column + 1])
                      / 4;

                if ((depth >= ONE / 2) || (depth <= vs_main_nearClip)) {
                    continue;
                }

                prim = vs_scratch.nextPrim;
                vs_scratch.nextPrim = prim + 1;
                prim->poly.tag = _get_mode(0, 0, 0);
                prim->drawMode = _get_mode(0, 1, 0);
                *(int*)&prim->poly.x0 = screen[row][column];
                *(int*)&prim->poly.x1 = screen[row][column + 1];
                *(int*)&prim->poly.x2 = screen[row + 1][column];
                *(int*)&prim->poly.x3 = screen[row + 1][column + 1];
                *(int*)&prim->poly.r0 = *(int*)&prim->poly.r1 = *(int*)&colors[row];
                *(int*)&prim->poly.r2 = *(int*)&prim->poly.r3 = *(int*)&colors[row + 1];
                prim->poly.u0 = prim->poly.u2 = u[VS_SURFACE_TEXTURE_COLUMN(column)];
                prim->poly.u1 = prim->poly.u3 = u[VS_SURFACE_TEXTURE_COLUMN(column) + 1];
                prim->poly.v0 = prim->poly.v1 = v[row];
                prim->poly.v2 = prim->poly.v3 = v[row + 1];
                prim->poly.tpage = texture->tpage;
                prim->poly.clut = texture->clut;
                prim->tag =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFFFFFF) | 0x0E000000;
                ((u_long*)vs_scratch.depthOt)[depth] =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                    | ((u_long)prim & 0xFFFFFF);
            }

            depth = (depths[row][15] + depths[row][0] + depths[row + 1][15]
                        + depths[row + 1][0])
                  / 4;

            if ((depth >= ONE / 2) || (depth <= vs_main_nearClip)) {
                continue;
            }

            prim = vs_scratch.nextPrim;
            vs_scratch.nextPrim = prim + 1;
            prim->poly.tag = _get_mode(0, 0, 0);
            prim->drawMode = _get_mode(0, 1, 0);
            *(int*)&prim->poly.x0 = screen[row][15];
            *(int*)&prim->poly.x1 = screen[row][0];
            *(int*)&prim->poly.x2 = screen[row + 1][15];
            *(int*)&prim->poly.x3 = screen[row + 1][0];
            *(int*)&prim->poly.r0 = *(int*)&prim->poly.r1 = *(int*)&colors[row];
            *(int*)&prim->poly.r2 = *(int*)&prim->poly.r3 = *(int*)&colors[row + 1];
            prim->poly.u0 = prim->poly.u2 = u[VS_SURFACE_TEXTURE_COLUMN(column)];
            prim->poly.u1 = prim->poly.u3 = u[VS_SURFACE_TEXTURE_COLUMN(column) + 1];
            prim->poly.v0 = prim->poly.v1 = v[row];
            prim->poly.v2 = prim->poly.v3 = v[row + 1];
            prim->poly.tpage = texture->tpage;
            prim->poly.clut = texture->clut;
            prim->tag = (((u_long*)vs_scratch.depthOt)[depth] & 0xFFFFFF) | 0x0E000000;
            ((u_long*)vs_scratch.depthOt)[depth] =
                (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                | ((u_long)prim & 0xFFFFFF);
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
#undef VS_SURFACE_FUNCTION
#undef VS_SURFACE_MIRRORED
#undef VS_SURFACE_ROWS
#undef VS_SURFACE_STATE
#undef VS_SURFACE_VERTICES
#undef VS_SURFACE_TEXTURE_COLUMNS
#undef VS_SURFACE_TEXTURE_COLUMN

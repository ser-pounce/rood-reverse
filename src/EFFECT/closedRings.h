/* Shared three-row, sixteen-column closed ring effect. The texture spans the whole
 * ring once unless the overlay defines VS_CLOSED_RING_TEXTURE_COLUMNS, in which case
 * it repeats every that many columns, or runs along the rows instead of the columns if
 * VS_CLOSED_RING_TRANSPOSED is defined, or is tiled over the quads two rows at a time if
 * VS_CLOSED_RING_TILED is defined (see tiledRings.h). VS_CLOSED_RING_OT_SLOT overrides
 * the ordering table slot that the quads are linked into, which is their depth by
 * default.
 * The entry point is named by entry.h. */

#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "scratch.h"
#define VS_CLOSED_RING_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "src/SLUS_010.40/32154.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>
#include <rand.h>
#include "effectCommon.h"

#ifndef VS_CLOSED_RING_OT_SLOT
#define VS_CLOSED_RING_OT_SLOT depth
#endif

/* Writes the texture coordinates of the quad at (row, column) into `prim`. */
#if defined(VS_CLOSED_RING_TILED)
#define VS_CLOSED_RING_UV(row, column)                                                   \
    *(u_short*)&prim->poly.u0 = *(u_short*)&uv[row][0];                                  \
    *(u_short*)&prim->poly.u1 = *(u_short*)&uv[row][1];                                  \
    *(u_short*)&prim->poly.u2 = *(u_short*)&uv[row][2];                                  \
    *(u_short*)&prim->poly.u3 = *(u_short*)&uv[row][3];
#elif defined(VS_CLOSED_RING_TRANSPOSED)
#define VS_CLOSED_RING_UV(row, column)                                                   \
    prim->poly.u0 = prim->poly.u2 = u[row];                                              \
    prim->poly.u1 = prim->poly.u3 = u[(row) + 1];                                        \
    prim->poly.v0 = prim->poly.v1 = v[column];                                           \
    prim->poly.v2 = prim->poly.v3 = v[(column) + 1];
#else
#define VS_CLOSED_RING_UV(row, column)                                                   \
    prim->poly.u0 = prim->poly.u2 = u[VS_CLOSED_RING_TEXTURE_COLUMN(column)];            \
    prim->poly.u1 = prim->poly.u3 = u[VS_CLOSED_RING_TEXTURE_COLUMN(column) + 1];        \
    prim->poly.v0 = prim->poly.v1 = v[row];                                              \
    prim->poly.v2 = prim->poly.v3 = v[(row) + 1];
#endif

#ifdef VS_CLOSED_RING_TEXTURE_COLUMNS
#define VS_CLOSED_RING_TEXTURE_COLUMN(column)                                            \
    ((column) & (VS_CLOSED_RING_TEXTURE_COLUMNS - 1))
#else
#define VS_CLOSED_RING_TEXTURE_COLUMNS 16
#define VS_CLOSED_RING_TEXTURE_COLUMN(column) (column)
#endif

#define VS_CLOSED_RING_COLORS VS_CAT(VS_CLOSED_RING_FUNCTION, _colors)
VS_STANDARD_COLORS(VS_CLOSED_RING_COLORS);

int VS_CLOSED_RING_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    int radius[3];
    int height[3];
    SVECTOR vertices[3][16];
    int screen[3][16];
    int depths[3][16];
    int factors[3];
    CVECTOR colors[3];
#if defined(VS_CLOSED_RING_TILED)
    vs_Uv uv[2][4];
#elif defined(VS_CLOSED_RING_TRANSPOSED)
    u_char u[3];
    u_char v[17];
#else
    u_char u[VS_CLOSED_RING_TEXTURE_COLUMNS + 1];
    u_char v[3];
#endif
    MATRIX _;
    func_800D2904_t anchor;
    vs_RingState* state = arg0->unk8;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    EffectDefinition* effect;
    EffectInstance* instance = D_800F53BC;
    int alive = 1;
    MATRIX* actorMatrix;
    int fraction;
    int radiusValue;
    int baseAngle;
    CVECTOR* factorBytes;
    int speed;
    int maxSpeed;
    int row;
    int oldAngle;
    int column;
    int drawRow;
    int drawColumn;
    vs_PFileTextureRect* texture;

    switch (arg1) {
    case 1:
        state = vs_main_allocHeapR(sizeof *state);
        arg0->unk8 = state;
        state->lifetime = arg2;
        state->effect = arg2 >> 8;
        state->radiusSpeed = 0;
        state->radius = 0;
        state->heightSpeed = 0;
        state->height = 0;
        state->angle = 0;
        state->age = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        func_800D6CCC((int*)&state->texture);
        initTextureScript(
            &state->texture, effect->extra.texture.index, effect->extra.texture.script);
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        scratch->flags = effect->flags;
        actorMatrix = &instance->unk1C[effect->anchorSlot].world;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        column = vs_battle_sampleCurve(effect->radiusCurve, state->age);
        fraction = func_800CFE1C(effect->radius, column);
        column = effect->style & 0x7;
        factorBytes = &VS_CLOSED_RING_COLORS[column];
        factors[0] = factorBytes->r;
        factors[1] = factorBytes->g;
        factors[2] = factorBytes->b;
        vs_battle_lerpVector(
            effect->center, vs_battle_sampleCurve(effect->centerCurve, state->age),
            &scratch->unk98);

        VS_APPLY_ANCHOR(scratch, actorMatrix)

        vs_battle_lerpVector(
            effect->extent, vs_battle_sampleCurve(effect->extentCurve, state->age),
            &scratch->unkA8);
        column = vs_battle_sampleCurve(effect->forceCurve, state->age);
        vs_battle_lerpSvector(effect->forceMin, column, &scratch->unkF8);
        vs_battle_lerpSvector(effect->forceMax, column, &scratch->unk100);
        column = vs_battle_sampleCurve(effect->forceRateCurve, state->age);
        vs_battle_lerpSvector(effect->forceRateMin, column, &scratch->unk108);
        vs_battle_lerpSvector(effect->forceRateMax, column, &scratch->unk110);
        vs_battle_lerpVector(
            effect->direction, vs_battle_sampleCurve(effect->directionCurve, state->age),
            &scratch->unkE8);
        vs_battle_lerp2DVector(
            effect->speed, vs_battle_sampleCurve(effect->speedCurve, state->age),
            scratch->unk118);
        state->radiusSpeed += scratch->unk108.vx;

        radiusValue = state->radius += scratch->unkF8.vx + state->radiusSpeed;
        height[0] = 0;
        radius[0] = radiusValue + scratch->unkA8.vx;
        state->heightSpeed += scratch->unk108.vy;
        state->height += scratch->unkF8.vy + state->heightSpeed;
        radius[2] = state->height + scratch->unkA8.vy;

        column = rsin(scratch->unkE8.vx);
        height[2] = (radius[2] * column) >> 12;
        radius[1] = (radius[2] * fraction) >> 12;
        height[1] = (radius[1] * column) >> 12;
        row = rcos(scratch->unkE8.vx);
        radius[1] = ((radius[1] * row) >> 12) + radius[0];
        radius[2] = ((radius[2] * row) >> 12) + radius[0];
        oldAngle = state->angle;

        if (scratch->unk118[0] != scratch->unk118[1]) {
            if (scratch->unk118[1] < scratch->unk118[0]) {
                speed = (rand() % ((scratch->unk118[0] - scratch->unk118[1]) + 1))
                      + scratch->unk118[1];
            } else {
                speed = (rand() % ((scratch->unk118[1] - scratch->unk118[0]) + 1))
                      + scratch->unk118[0];
            }
        } else {
            speed = scratch->unk118[0];
        }

        maxSpeed = oldAngle + speed;
        baseAngle = state->angle = maxSpeed;

        for (column = 0; column < 4; ++column) {
            for (row = 0; row < 3; ++row) {
                int cosAngle = (radius[row] * rcos(baseAngle + (column * 256))) >> 12;
                int sinAngle;

                vertices[row][column + 12].vz = vertices[row][column + 8].vx =
                    -(vertices[row][column + 4].vz = vertices[row][column].vx = cosAngle);
                sinAngle = (radius[row] * rsin(baseAngle + (column * 256))) >> 12;
                vertices[row][column].vz = sinAngle;
                vertices[row][column + 12].vx = sinAngle;
                vertices[row][column + 8].vz = -sinAngle;
                vertices[row][column + 4].vx = -sinAngle;
                vertices[row][column].vy = height[row];
                vertices[row][column + 4].vy = height[row];
                vertices[row][column + 8].vy = height[row];
                vertices[row][column + 12].vy = height[row];
            }
        }

        for (drawRow = 0; drawRow < 3; ++drawRow) {
            for (drawColumn = 0; drawColumn < 16; ++drawColumn) {
                vertices[drawRow][drawColumn].vx += scratch->unk98.vx;
                vertices[drawRow][drawColumn].vy += scratch->unk98.vy;
                vertices[drawRow][drawColumn].vz += scratch->unk98.vz;
            }

            if (effect->rCurve) {
                colors[drawRow].r =
                    (factors[drawRow] * vs_battle_sampleCurve(effect->rCurve, state->age))
                    / 128;
            } else {
                colors[drawRow].r = factors[drawRow];
            }
            if (effect->gCurve) {
                colors[drawRow].g =
                    (factors[drawRow] * vs_battle_sampleCurve(effect->gCurve, state->age))
                    / 128;
            } else {
                colors[drawRow].g = factors[drawRow];
            }
            if (effect->bCurve) {
                colors[drawRow].b =
                    (factors[drawRow] * vs_battle_sampleCurve(effect->bCurve, state->age))
                    / 128;
            } else {
                colors[drawRow].b = factors[drawRow];
            }

            colors[drawRow].cd = primPolyGT4SemiTrans;
        }

        if (scratch->flags & 0x20000) {
            SetRotMatrix(&instance->unk1C[effect->anchorSlot].view);
            SetTransMatrix(&instance->unk1C[effect->anchorSlot].view);
        } else {
            SetRotMatrix(&vs_scratch.viewMatrix);
            SetTransMatrix(&vs_scratch.viewMatrix);
        }
        for (drawRow = 0; drawRow < 3; ++drawRow) {
            for (drawColumn = 0; drawColumn < 16; ++drawColumn) {
                gte_ldv0(&vertices[drawRow][drawColumn]);
                gte_rtps2();
                gte_stsxy(&screen[drawRow][drawColumn]);
                gte_stszotz(&depths[drawRow][drawColumn]);
            }
        }

        stepTextureScript(&state->texture);
        texture = &D_800F569C->textureRects[state->texture.textureFrame->firstRect];

#if defined(VS_CLOSED_RING_TILED)
        uv[0][0].u = uv[0][2].u = uv[1][0].u = uv[1][2].u = texture->u;
        uv[0][1].u = uv[0][3].u = uv[1][1].u = uv[1][3].u = uv[0][0].u + texture->w;
        uv[0][0].v = uv[0][1].v = texture->v;
        uv[0][2].v = uv[0][3].v = uv[1][0].v = uv[1][1].v =
            uv[0][0].v + ((texture->h * fraction) >> 12);
        uv[1][2].v = uv[1][3].v = texture->v + texture->h;
#elif defined(VS_CLOSED_RING_TRANSPOSED)
        for (column = 0; column < 17; ++column) {
            v[column] = texture->v + ((texture->h * column) / 16);
        }

        u[0] = texture->u;
        u[2] = u[0] + texture->w;
        u[1] = texture->u + ((texture->w * fraction) >> 12);
#else
        for (column = 0; column < VS_CLOSED_RING_TEXTURE_COLUMNS + 1; ++column) {
            u[column] =
                texture->u + ((texture->w * column) / VS_CLOSED_RING_TEXTURE_COLUMNS);
        }

        v[0] = texture->v;
        v[2] = v[0] + texture->h;
        v[1] = texture->v + ((texture->h * fraction) >> 12);
#endif

        for (drawRow = 0; drawRow < 2; ++drawRow) {
            int depth;
            vs_Gt4Prim* prim;

            for (drawColumn = 0; drawColumn < 15; ++drawColumn) {
                depth = (depths[drawRow][drawColumn] + depths[drawRow][drawColumn + 1]
                            + depths[drawRow + 1][drawColumn]
                            + depths[drawRow + 1][drawColumn + 1])
                      / 4;

                if (depth >= 0x800 || depth <= vs_main_nearClip) {
                    continue;
                }

                prim = vs_scratch.nextPrim;
                vs_scratch.nextPrim = prim + 1;
                prim->poly.tag = _get_mode(0, 0, 0);
                prim->drawMode = _get_mode(0, 1, 0);
                *(int*)&prim->poly.x0 = screen[drawRow][drawColumn];
#ifdef VS_CLOSED_RING_TRANSPOSED
                *(int*)&prim->poly.x2 = screen[drawRow][drawColumn + 1];
                *(int*)&prim->poly.x1 = screen[drawRow + 1][drawColumn];
                *(int*)&prim->poly.x3 = screen[drawRow + 1][drawColumn + 1];
                *(int*)&prim->poly.r0 = *(int*)&prim->poly.r2 = *(int*)&colors[drawRow];
                *(int*)&prim->poly.r1 = *(int*)&prim->poly.r3 =
                    *(int*)&colors[drawRow + 1];
#else
                *(int*)&prim->poly.x1 = screen[drawRow][drawColumn + 1];
                *(int*)&prim->poly.x2 = screen[drawRow + 1][drawColumn];
                *(int*)&prim->poly.x3 = screen[drawRow + 1][drawColumn + 1];
                *(int*)&prim->poly.r0 = *(int*)&prim->poly.r1 = *(int*)&colors[drawRow];
                *(int*)&prim->poly.r2 = *(int*)&prim->poly.r3 =
                    *(int*)&colors[drawRow + 1];
#endif
                VS_CLOSED_RING_UV(drawRow, drawColumn)
                prim->poly.tpage = texture->tpage;
                prim->poly.clut = texture->clut;
                prim->tag =
                    (((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] & 0xFFFFFF)
                    | 0x0E000000;
                ((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] =
                    (((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] & 0xFF000000)
                    | (((u_long)prim) & 0xFFFFFF);
            }

            depth = (depths[drawRow][15] + depths[drawRow][0] + depths[drawRow + 1][15]
                        + depths[drawRow + 1][0])
                  / 4;

            if (depth >= 0x800 || depth <= vs_main_nearClip) {
                continue;
            }

            prim = vs_scratch.nextPrim;
            vs_scratch.nextPrim = prim + 1;
            prim->poly.tag = _get_mode(0, 0, 0);
            prim->drawMode = _get_mode(0, 1, 0);
            *(int*)&prim->poly.x0 = screen[drawRow][15];
#ifdef VS_CLOSED_RING_TRANSPOSED
            *(int*)&prim->poly.x2 = screen[drawRow][0];
            *(int*)&prim->poly.x1 = screen[drawRow + 1][15];
            *(int*)&prim->poly.x3 = screen[drawRow + 1][0];
            *(int*)&prim->poly.r0 = *(int*)&prim->poly.r2 = *(int*)&colors[drawRow];
            *(int*)&prim->poly.r1 = *(int*)&prim->poly.r3 = *(int*)&colors[drawRow + 1];
#else
            *(int*)&prim->poly.x1 = screen[drawRow][0];
            *(int*)&prim->poly.x2 = screen[drawRow + 1][15];
            *(int*)&prim->poly.x3 = screen[drawRow + 1][0];
            *(int*)&prim->poly.r0 = *(int*)&prim->poly.r1 = *(int*)&colors[drawRow];
            *(int*)&prim->poly.r2 = *(int*)&prim->poly.r3 = *(int*)&colors[drawRow + 1];
#endif
            VS_CLOSED_RING_UV(drawRow, drawColumn)
            prim->poly.tpage = texture->tpage;
            prim->poly.clut = texture->clut;
            prim->tag = (((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] & 0xFFFFFF)
                      | 0x0E000000;
            ((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] =
                (((u_long*)vs_scratch.depthOt)[VS_CLOSED_RING_OT_SLOT] & 0xFF000000)
                | (((u_long)prim) & 0xFFFFFF);
        }

        VS_SPAWN_ATTACHED_PARTICLES(effect, scratch, instance, actorMatrix, anchor)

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
#undef VS_CLOSED_RING_FUNCTION
#undef VS_CLOSED_RING_COLORS
#undef VS_CLOSED_RING_TRANSPOSED
#undef VS_CLOSED_RING_TILED
#undef VS_CLOSED_RING_UV
#undef VS_CLOSED_RING_OT_SLOT
#undef VS_CLOSED_RING_TEXTURE_COLUMNS
#undef VS_CLOSED_RING_TEXTURE_COLUMN

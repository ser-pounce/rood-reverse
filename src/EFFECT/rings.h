/* Shared three-row, nine-column textured ring effect. The entry point is named by
 * entry.h. The overlay defines VS_RING_TRANSPOSED when its texture runs along the rows
 * instead of the columns. */

#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "scratch.h"
#define VS_RING_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "src/SLUS_010.40/32154.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>
#include <rand.h>
#include "effectCommon.h"

#define VS_RING_COLORS VS_CAT(VS_RING_FUNCTION, _colors)
VS_STANDARD_COLORS(VS_RING_COLORS);

int VS_RING_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    int radius[3];
    int height[3];
    SVECTOR vertices[3][9];
    int screen[3][9];
    int depths[3][9];
    int factors[3];
    CVECTOR colors[3];
    u_char columnUV[9];
    u_char rowUV[3];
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
    int column;
    int drawRow;
    int drawColumn;
    vs_PFileTextureRect* texture;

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
        state->angle = 0;
        state->age = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        func_800D6CCC((int*)&state->texture);
        initTextureScript(
            &state->texture, effect->textureAnimation, effect->textureScript);
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        scratch->flags = effect->flags;
        actorMatrix = &instance->unk1C[effect->anchorSlot].world;
        effect = &D_800F569C->effectDefinitions->definitions[state->effect];
        fraction = func_800CFE1C(
            effect->radius, vs_battle_sampleCurve(effect->radiusCurve, state->age));
        column = effect->style & 0x7;
        factorBytes = &VS_RING_COLORS[column];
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

        do {
            speed = scratch->unk118[0];
            maxSpeed = scratch->unk118[1];
        } while (0);

        row = state->angle;

        if (speed != maxSpeed) {
            if (maxSpeed < speed) {
                speed = rand() % (scratch->unk118[0] - scratch->unk118[1] + 1)
                      + scratch->unk118[1];
            } else {
                speed = rand() % (scratch->unk118[1] - scratch->unk118[0] + 1)
                      + scratch->unk118[0];
            }
        }

        maxSpeed = row + speed;
        baseAngle = state->angle = maxSpeed;
        vs_battle_lerpVector(
            effect->directionSpread,
            vs_battle_sampleCurve(effect->directionSpreadCurve, state->age),
            &scratch->unkC8);

        for (column = 0; column < 9; ++column) {
            int angle;
            int angleA = baseAngle + (scratch->unkC8.vx * column) / 8;
            int angleB =
                -scratch->unkC8.vy / 2 + ((angle = scratch->unkC8.vy) * column) / 8;
            int cosAngle;
            int sinAngle;

            angle = angleA + angleB;
            cosAngle = rcos(angle);
            sinAngle = rsin(angle);

            for (row = 0; row < 3; ++row) {
                vertices[row][column].vx =
                    scratch->unk98.vx + ((radius[row] * cosAngle) >> 12);
                vertices[row][column].vz =
                    scratch->unk98.vz + ((radius[row] * sinAngle) >> 12);
                vertices[row][column].vy = height[row] + scratch->unk98.vy;
            }
        }

        for (row = 0; row < 3; ++row) {
            if (effect->rCurve) {
                colors[row].r =
                    (factors[row] * vs_battle_sampleCurve(effect->rCurve, state->age))
                    / 128;
            } else {
                colors[row].r = factors[row];
            }

            if (effect->gCurve) {
                colors[row].g =
                    (factors[row] * vs_battle_sampleCurve(effect->gCurve, state->age))
                    / 128;
            } else {
                colors[row].g = factors[row];
            }

            if (effect->bCurve) {
                colors[row].b =
                    (factors[row] * vs_battle_sampleCurve(effect->bCurve, state->age))
                    / 128;
            } else {
                colors[row].b = factors[row];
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

        for (drawRow = 0; drawRow < 3; ++drawRow) {
            for (drawColumn = 0; drawColumn < 9; ++drawColumn) {
                gte_ldv0(&vertices[drawRow][drawColumn]);
                gte_rtps2();
                gte_stsxy(&screen[drawRow][drawColumn]);
                gte_stszotz(&depths[drawRow][drawColumn]);
            }
        }

        stepTextureScript(&state->texture);
        texture = &D_800F569C->textureRects[state->texture.textureFrame->firstRect];

#ifdef VS_RING_TRANSPOSED
        for (column = 0; column < 9; ++column) {
            columnUV[column] = texture->v + texture->h * column / 8;
        }

        rowUV[0] = texture->u;
        rowUV[2] = rowUV[0] + texture->w;
        rowUV[1] = texture->u + ((texture->w * fraction) >> 12);
#else
        for (column = 0; column < 9; ++column) {
            columnUV[column] = texture->u + texture->w * column / 8;
        }

        rowUV[0] = texture->v;
        rowUV[2] = rowUV[0] + texture->h;
        rowUV[1] = texture->v + ((texture->h * fraction) >> 12);
#endif

        for (drawRow = 0; drawRow < 2; ++drawRow) {
            for (drawColumn = 0; drawColumn < 8; ++drawColumn) {
                int depth = (depths[drawRow][drawColumn] + depths[drawRow][drawColumn + 1]
                                + depths[drawRow + 1][drawColumn]
                                + depths[drawRow + 1][drawColumn + 1])
                          / 4;
                vs_Gt4Prim* prim;

                if (depth >= 0x800 || depth <= vs_main_nearClip) {
                    continue;
                }

                prim = vs_scratch.nextPrim;
                vs_scratch.nextPrim = prim + 1;
                prim->poly.tag = _get_mode(0, 0, 0);
                prim->drawMode = _get_mode(0, 1, 0);
                *(int*)&prim->poly.x0 = screen[drawRow][drawColumn];
#ifdef VS_RING_TRANSPOSED
                *(int*)&prim->poly.x2 = screen[drawRow][drawColumn + 1];
                *(int*)&prim->poly.x1 = screen[drawRow + 1][drawColumn];
                *(int*)&prim->poly.x3 = screen[drawRow + 1][drawColumn + 1];
                *(int*)&prim->poly.r0 = *(int*)&prim->poly.r2 = *(int*)&colors[drawRow];
                *(int*)&prim->poly.r1 = *(int*)&prim->poly.r3 =
                    *(int*)&colors[drawRow + 1];
                prim->poly.u0 = prim->poly.u2 = rowUV[drawRow];
                prim->poly.u1 = prim->poly.u3 = rowUV[drawRow + 1];
                prim->poly.v0 = prim->poly.v1 = columnUV[drawColumn];
                prim->poly.v2 = prim->poly.v3 = columnUV[drawColumn + 1];
#else
                *(int*)&prim->poly.x1 = screen[drawRow][drawColumn + 1];
                *(int*)&prim->poly.x2 = screen[drawRow + 1][drawColumn];
                *(int*)&prim->poly.x3 = screen[drawRow + 1][drawColumn + 1];
                *(int*)&prim->poly.r0 = *(int*)&prim->poly.r1 = *(int*)&colors[drawRow];
                *(int*)&prim->poly.r2 = *(int*)&prim->poly.r3 =
                    *(int*)&colors[drawRow + 1];
                prim->poly.u0 = prim->poly.u2 = columnUV[drawColumn];
                prim->poly.u1 = prim->poly.u3 = columnUV[drawColumn + 1];
                prim->poly.v0 = prim->poly.v1 = rowUV[drawRow];
                prim->poly.v2 = prim->poly.v3 = rowUV[drawRow + 1];
#endif
                prim->poly.tpage = texture->tpage;
                prim->poly.clut = texture->clut;
                prim->tag =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFFFFFF) | 0x0E000000;
                ((u_long*)vs_scratch.depthOt)[depth] =
                    (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                    | (((u_long)prim) & 0xFFFFFF);
            }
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
#undef VS_RING_FUNCTION
#undef VS_RING_COLORS
#undef VS_RING_TRANSPOSED

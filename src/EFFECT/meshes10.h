/* Shared ten-vertex, sixteen-face textured mesh effect. The first four vertices and the
 * other six are scaled separately before the mesh is rotated into place. The entry
 * point is named by entry.h. */

#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "scratch.h"
#define VS_MESH10_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "src/SLUS_010.40/32154.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>
#include "effectCommon.h"

typedef struct {
    u_char lifetime;
    u_char effect;
    short pad;
    int age;
    TextureScriptState texture;
    SVECTOR rotation;
} vs_Mesh10State;
typedef struct {
    int tag;
    POLY_GT3 poly;
    int drawMode;
} vs_Mesh10Prim;

#define VS_MESH10_VERTICES VS_CAT(VS_MESH10_FUNCTION, _vertices)
#define VS_MESH10_FACES VS_CAT(VS_MESH10_FUNCTION, _faces)

// Unused copy of the standard effect color table
VS_STANDARD_COLORS(VS_CAT(VS_MESH10_FUNCTION, _colors));

static SVECTOR VS_MESH10_VERTICES[] = { { 0, -ONE, 0, 0 },
    { ONE * 0.7698, ONE / 3, 0, 0 }, { -ONE * 0.3846, ONE / 3, ONE * 0.6668, 0 },
    { -ONE * 0.3858, ONE / 3, -ONE * 0.6663, 0 }, { ONE * 0.3848, -ONE / 3, 0, 1 },
    { ONE * 0.1927, ONE / 3, ONE / 3, 1 }, { -ONE * 0.1922, -ONE / 3, ONE / 3, 1 },
    { -ONE * 0.1929, -ONE / 3, -ONE * 0.3331, 1 },
    { ONE * 0.1920, ONE / 3, -ONE * 0.3331, 1 }, { -ONE * 0.3851, ONE / 3, 0, 1 } };

static u_char VS_MESH10_FACES[][6] = { { 0, 4, 6, 0, 2, 4 }, { 4, 5, 6, 2, 8, 4 },
    { 4, 1, 5, 2, 6, 8 }, { 6, 5, 2, 4, 8, 10 }, { 0, 6, 7, 0, 2, 4 },
    { 6, 9, 7, 2, 8, 4 }, { 6, 2, 9, 2, 6, 8 }, { 7, 9, 3, 4, 8, 10 },
    { 0, 7, 4, 0, 2, 4 }, { 7, 8, 4, 2, 8, 4 }, { 7, 3, 8, 2, 6, 8 },
    { 4, 8, 1, 4, 8, 10 }, { 1, 8, 5, 0, 2, 4 }, { 8, 9, 5, 2, 8, 4 },
    { 8, 3, 9, 2, 6, 8 }, { 5, 9, 2, 4, 8, 10 } };

int VS_MESH10_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    SVECTOR vertices[10];
    int screen[10];
    int depths[10];
    CVECTOR colors[2];
    vs_Uv uv[6];
    func_800D2904_t anchor;
    vs_Mesh10State* state = arg0->unk8;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    EffectDefinition* effect;
    EffectInstance* instance = D_800F53BC;
    int alive = 1;
    MATRIX* actorMatrix;
    int i;
    vs_PFileTextureRect* texture;

    switch (arg1) {
    case 1:
        state = vs_main_allocHeapR(sizeof *state);
        arg0->unk8 = state;
        state->effect = arg2 >> 8;
        state->lifetime = arg2;
        *(int*)&state->rotation.vx = 0;
        *(int*)&state->rotation.vz = 0;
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
        vs_battle_lerpVector(
            effect->center, vs_battle_sampleCurve(effect->centerCurve, state->age),
            &scratch->unk98);

        VS_APPLY_ANCHOR(scratch, actorMatrix)

        vs_battle_lerpVector(
            effect->extent, vs_battle_sampleCurve(effect->extentCurve, state->age),
            &scratch->unkA8);
        vs_battle_lerpSvector(
            effect->targetSpread,
            vs_battle_sampleCurve(effect->targetSpreadCurve, state->age),
            &scratch->unk144);

        if (effect->rCurve) {
            i = vs_battle_sampleCurve(effect->rCurve, state->age) * 2;
            colors[0].r = i < 256 ? i : 255;
        } else {
            colors[0].r = 128;
        }
        if (effect->gCurve) {
            i = vs_battle_sampleCurve(effect->gCurve, state->age) * 2;
            colors[0].g = i < 256 ? i : 255;
        } else {
            colors[0].g = 128;
        }
        if (effect->bCurve) {
            i = vs_battle_sampleCurve(effect->bCurve, state->age) * 2;
            colors[0].b = i < 256 ? i : 255;
        } else {
            colors[0].b = 128;
        }
        /* forceMin[0, 2, 4] hold the end colour curve ids, not a force. */
        if (effect->forceMin[0]) {
            i = vs_battle_sampleCurve(effect->forceMin[0], state->age) * 2;
            colors[1].r = i < 256 ? i : 255;
        } else {
            colors[1].r = 128;
        }
        if (effect->forceMin[2]) {
            i = vs_battle_sampleCurve(effect->forceMin[2], state->age) * 2;
            colors[1].g = i < 256 ? i : 255;
        } else {
            colors[1].g = 128;
        }
        if (effect->forceMin[4]) {
            i = vs_battle_sampleCurve(effect->forceMin[4], state->age) * 2;
            colors[1].b = i < 256 ? i : 255;
        } else {
            colors[1].b = 128;
        }

        colors[0].cd = primPolyGT3SemiTrans;
        colors[1].cd = primPolyGT3SemiTrans;

        for (i = 0; i < 4; ++i) {
            setVector(&vertices[i], (VS_MESH10_VERTICES[i].vx * scratch->unkA8.vx) >> 12,
                (VS_MESH10_VERTICES[i].vy * scratch->unkA8.vy) >> 12,
                (VS_MESH10_VERTICES[i].vz * scratch->unkA8.vz) >> 12);
        }
        for (i = 4; i < 10; ++i) {
            setVector(&vertices[i], (VS_MESH10_VERTICES[i].vx * scratch->unk144.vx) >> 12,
                (VS_MESH10_VERTICES[i].vy * scratch->unk144.vy) >> 12,
                (VS_MESH10_VERTICES[i].vz * scratch->unk144.vz) >> 12);
        }

        vs_battle_lerpVector(
            effect->direction, vs_battle_sampleCurve(effect->directionCurve, state->age),
            &scratch->unkE8);
        vs_battle_lerpVector(
            effect->directionSpread,
            vs_battle_sampleCurve(effect->directionSpreadCurve, state->age),
            &scratch->unkC8);
        state->rotation.vx += scratch->unkC8.vx;
        scratch->unk2C.vx = state->rotation.vx + scratch->unkE8.vx;
        state->rotation.vy += scratch->unkC8.vy;
        scratch->unk2C.vy = state->rotation.vy + scratch->unkE8.vy;
        state->rotation.vz += scratch->unkC8.vz;
        scratch->unk2C.vz = state->rotation.vz + scratch->unkE8.vz;
        RotMatrix_gte(&scratch->unk2C, &scratch->unk64);
        scratch->unk64.t[0] = scratch->unk98.vx;
        scratch->unk64.t[1] = scratch->unk98.vy;
        scratch->unk64.t[2] = scratch->unk98.vz;
        SetRotMatrix(&scratch->unk64);
        SetTransMatrix(&scratch->unk64);

        do {
            for (i = 0; i < 10; ++i) {
                gte_ldv0(&vertices[i]);
                gte_rtv0tr2();
                gte_stsv(&vertices[i]);
            }
        } while (0);

        if (scratch->flags & 0x20000) {
            SetRotMatrix(&instance->unk1C[effect->anchorSlot].view);
            SetTransMatrix(&instance->unk1C[effect->anchorSlot].view);
        } else {
            SetRotMatrix(&vs_scratch.viewMatrix);
            SetTransMatrix(&vs_scratch.viewMatrix);
        }
        for (i = 0; i < 10; ++i) {
            gte_ldv0(&vertices[i]);
            gte_rtps2();
            gte_stsxy(&screen[i]);
            gte_stszotz(&depths[i]);
        }

        stepTextureScript(&state->texture);
        texture = &D_800F569C->textureRects[state->texture.textureFrame->firstRect];
        uv[1].u = texture->u + texture->w / 4;
        uv[2].u = texture->u + texture->w * 3 / 4;
        uv[0].u = uv[4].u = texture->u + texture->w / 2;
        uv[3].u = texture->u;
        uv[5].u = uv[3].u + texture->w;
        uv[1].v = uv[2].v = texture->v + texture->h / 2;
        uv[0].v = texture->v;
        uv[3].v = uv[4].v = uv[5].v = uv[0].v + texture->h;

        for (i = 0; i < 16; ++i) {
            int depth = (depths[VS_MESH10_FACES[i][0]] + depths[VS_MESH10_FACES[i][1]]
                            + depths[VS_MESH10_FACES[i][2]])
                      / 3;

            vs_Mesh10Prim* prim;

            if (depth >= ONE / 2 || depth <= vs_main_nearClip) {
                continue;
            }

            prim = vs_scratch.nextPrim;
            vs_scratch.nextPrim = prim + 1;
            prim->poly.tag = _get_mode(0, 0, 0);
            prim->drawMode = _get_mode(0, 1, 0);
            *(int*)&prim->poly.x0 = screen[VS_MESH10_FACES[i][0]];
            *(int*)&prim->poly.x1 = screen[VS_MESH10_FACES[i][1]];
            *(int*)&prim->poly.x2 = screen[VS_MESH10_FACES[i][2]];
            *(int*)&prim->poly.r0 =
                *(int*)&colors[VS_MESH10_VERTICES[VS_MESH10_FACES[i][0]].pad];
            *(int*)&prim->poly.r1 =
                *(int*)&colors[VS_MESH10_VERTICES[VS_MESH10_FACES[i][1]].pad];
            *(int*)&prim->poly.r2 =
                *(int*)&colors[VS_MESH10_VERTICES[VS_MESH10_FACES[i][2]].pad];
            *(u_short*)&prim->poly.u0 = *(u_short*)((u_char*)uv + VS_MESH10_FACES[i][3]);
            *(u_short*)&prim->poly.u1 = *(u_short*)((u_char*)uv + VS_MESH10_FACES[i][4]);
            *(u_short*)&prim->poly.u2 = *(u_short*)((u_char*)uv + VS_MESH10_FACES[i][5]);
            prim->poly.tpage = texture->tpage;
            prim->poly.clut = texture->clut;
            prim->tag = (((u_long*)vs_scratch.depthOt)[depth] & 0xFFFFFF) | 0x0B000000;
            ((u_long*)vs_scratch.depthOt)[depth] =
                (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                | ((u_long)prim & 0xFFFFFF);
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
#undef VS_MESH10_FUNCTION
#undef VS_MESH10_VERTICES
#undef VS_MESH10_FACES

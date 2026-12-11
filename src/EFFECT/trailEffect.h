/* Shared spline trail effect, with TRAIL_SAMPLE_COUNT samples per trail and at most
 * TRAIL_MAX_COUNT trails. The entry point is named by entry.h
 * (VS_TRAIL_DISPATCH_FUNCTION) and the helper stages are named after it. */

#include "common.h"
#include "entry.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/BATTLE/BATTLE.PRG/camera.h"
#include "scratch.h"
#define VS_TRAIL_DISPATCH_FUNCTION VS_ENTRY_FUNCTION

#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "src/SLUS_010.40/32154.h"
#include "vs_inline_c.h"
#include "gpu.h"
#include <inline_c.h>
#include <rand.h>
#include "effectCommon.h"
#include <stddef.h>
#include <libgte.h>

#ifndef VS_TRAIL_TYPES_DECLARED
#define VS_TRAIL_TYPES_DECLARED

/* Declares the trail type and the trail effect state type, vs_Trail<n> and
 * vs_Trail<n>State, for trails with n spline samples. */
#define VS_TRAIL_TYPES(n)                                                                \
    typedef struct {                                                                     \
        SVECTOR splinePoints[4];                                                         \
        u_char stepCount;                                                                \
        u_char splineSampleCount;                                                        \
        u_char trailCollapseCounter;                                                     \
        u_char currentSplineSample;                                                      \
        SVECTOR splineSamples[n];                                                        \
        int splineProgress;                                                              \
        int speed;                                                                       \
        int unk;                                                                         \
    } vs_Trail##n;                                                                       \
                                                                                         \
    typedef struct {                                                                     \
        u_char unk0;                                                                     \
        u_char unk1;                                                                     \
        u_char trailcount;                                                               \
        u_char unk3;                                                                     \
        vs_Trail##n* trails;                                                             \
        int curveSampleDistance;                                                         \
        TextureScriptState unkC;                                                         \
        u_char sampledTransparencyCurve[0];                                              \
    } vs_Trail##n##State;

VS_TRAIL_TYPES(5)
VS_TRAIL_TYPES(9)

#undef VS_TRAIL_TYPES

#endif

#define VS_TRAIL_T VS_CAT(vs_Trail, TRAIL_SAMPLE_COUNT)
#define VS_TRAIL_STATE VS_CAT(VS_TRAIL_T, State)

#define VS_TRAIL_ORIGIN_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _origin)
#define VS_TRAIL_TARGET_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _target)
#define VS_TRAIL_CONTROL_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _control)
#define VS_TRAIL_INIT_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _init)
#define VS_TRAIL_UPDATE_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _update)
#define VS_TRAIL_RENDER_FUNCTION VS_CAT(VS_TRAIL_DISPATCH_FUNCTION, _render)

#define VS_TRAIL_CORNER_STATE VS_CAT(VS_TRAIL_ORIGIN_FUNCTION, _state)
static int VS_TRAIL_CORNER_STATE = 0;

static void VS_TRAIL_ORIGIN_FUNCTION(EffectDefinition* arg0, func_800FA098_arg1* arg1,
    EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    int startX;
    int startZ;
    MATRIX* matrix;
    SVECTOR* splinePoint;
    int corner;
    int step;
    int angle;
    int i;
    u_short cornerX;
    u_short cornerY;
    u_short cornerZ;

    vs_battle_lerpVector(
        arg0->center, vs_battle_sampleCurve(arg0->centerCurve, arg3->curveSampleDistance),
        &arg1->unk98);

    matrix = &arg2->unk1C[arg0->anchorSlot].world;

    VS_APPLY_ANCHOR(arg1, matrix)

    vs_battle_lerpVector(
        arg0->extent, vs_battle_sampleCurve(arg0->extentCurve, arg3->curveSampleDistance),
        &arg1->unkA8);
    SetRotMatrix(matrix);
    gte_zrtr();

    switch (arg1->flags & 0x38) {
    case 0:
        for (i = 0; i < arg3->trailcount; ++i) {
            int random;

            splinePoint = &arg3->trails[i].splinePoints[0];

            random = rand();
            arg1->unk170 = rsin(random);
            arg1->unk178 = rcos(random);

            random = rand();
            arg1->unk174 = rsin(random);
            arg1->unk17C = rcos(random);

            setVector(splinePoint,
                ((((arg1->unkA8.vx * arg1->unk178) >> 0xC) * arg1->unk17C) >> 0xC),
                ((((arg1->unkA8.vy * arg1->unk178) >> 0xC) * arg1->unk174) >> 0xC),
                ((arg1->unkA8.vz * arg1->unk170) >> 0xC));

            if (arg1->flags & 0x40000) {
                ApplyRotMatrix(splinePoint, &arg1->unk34);
                copyVector(splinePoint, &arg1->unk34);
            }

            addVector(splinePoint, &arg1->unk98);
        }

        return;

    case 8:
        for (i = 0; i < arg3->trailcount; ++i) {
            splinePoint = &arg3->trails[i].splinePoints[0];

            switch (arg1->flags & 0x1800) {
            case 0x0:
            case 0x800:
                switch (rand() % 6) {
                case 0:
                    splinePoint->vx = arg1->unkA8.vx;

                    if (0) {
                    case 1:
                        splinePoint->vx = -arg1->unkA8.vx;
                    }

                    splinePoint->vy =
                        vs_battle_randUniformInt(arg1->unkA8.vy, -arg1->unkA8.vy);
                    splinePoint->vz =
                        vs_battle_randUniformInt(arg1->unkA8.vz, -arg1->unkA8.vz);
                    break;

                case 2:
                    splinePoint->vy = arg1->unkA8.vy;

                    if (0) {
                    case 3:
                        splinePoint->vy = -arg1->unkA8.vy;
                    }

                    splinePoint->vx =
                        vs_battle_randUniformInt(arg1->unkA8.vx, -arg1->unkA8.vx);
                    splinePoint->vz =
                        vs_battle_randUniformInt(arg1->unkA8.vz, -arg1->unkA8.vz);
                    break;

                case 4:
                    splinePoint->vz = arg1->unkA8.vz;

                    if (0) {
                    case 5:
                        splinePoint->vz = -arg1->unkA8.vz;
                    }

                    splinePoint->vx =
                        vs_battle_randUniformInt(arg1->unkA8.vx, -arg1->unkA8.vx);
                    splinePoint->vy =
                        vs_battle_randUniformInt(arg1->unkA8.vy, -arg1->unkA8.vy);
                    break;
                }

                break;

            case 0x1000:
                corner = VS_TRAIL_CORNER_STATE + 1;
                VS_TRAIL_CORNER_STATE = corner & 7;

                cornerX = arg1->unkA8.vx;

                if (!(corner & 1)) {
                    cornerX = -cornerX;
                }

                splinePoint->vx = cornerX;

                cornerY = arg1->unkA8.vy;

                if (!(corner & 2)) {
                    cornerY = -cornerY;
                }

                splinePoint->vy = cornerY;

                cornerZ = arg1->unkA8.vz;

                if (!(corner & 4)) {
                    cornerZ = -cornerZ;
                }

                splinePoint->vz = cornerZ;
                break;
            }

            if (arg1->flags & 0x40000) {
                ApplyRotMatrix(splinePoint, &arg1->unk34);
                copyVector(splinePoint, &arg1->unk34);
            }

            addVector(splinePoint, &arg1->unk98);
        }

        return;

    case 16:
    case 24:
    case 32:
    case 40:
        arg1->unk184 = 4;
        arg1->unk188 = 4;
        break;

    case 48:
        arg1->unk184 = arg0->extra.polygon.sides;

        if (arg1->unk184 == 0) {
            arg1->unk184 = 1;
        }

        arg1->unk188 = arg0->extra.polygon.cycle;

        if (arg1->unk188 == 0) {
            arg1->unk188 = arg1->unk184;
        }
        break;

    default:
        return;
    }

    step = ONE / arg1->unk184;

    if ((arg1->flags & 0x1800) != 0x1000) {
        VS_TRAIL_CORNER_STATE %= arg1->unk188;
        angle = (VS_TRAIL_CORNER_STATE * step) + ONE / 8;
        startX = (rcos(angle) * arg1->unkA8.vx) >> 0xC;
        startZ = (rsin(angle) * arg1->unkA8.vz) >> 0xC;
    }

    for (i = 0; i < arg3->trailcount; ++i) {
        int x;
        int z;

        splinePoint = &arg3->trails[i].splinePoints[0];
        VS_TRAIL_CORNER_STATE = (VS_TRAIL_CORNER_STATE + 1) % arg1->unk188;
        angle = (VS_TRAIL_CORNER_STATE * step) + ONE / 8;
        x = (rcos(angle) * arg1->unkA8.vx) >> 0xC;
        z = (rsin(angle) * arg1->unkA8.vz) >> 0xC;

        if ((arg1->flags & 0x1800) == 0x1000) {
            splinePoint->vx = x;
            splinePoint->vz = z;
        } else {
            int blend = rand() >> 3;

            splinePoint->vx = (((x - startX) * blend) >> 0xC) + startX;
            splinePoint->vz = (((z - startZ) * blend) >> 0xC) + startZ;
        }

        splinePoint->vy = 0;

        if (arg1->flags & 0x40000) {
            ApplyRotMatrix(splinePoint, &arg1->unk34);
            copyVector(splinePoint, &arg1->unk34);
        }

        addVector(splinePoint, &arg1->unk98);
    }
}

static void VS_TRAIL_TARGET_FUNCTION(EffectDefinition* arg0, func_800FA098_arg1* arg1,
    EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    int i;

    vs_battle_lerpSvector(
        arg0->target,
        vs_battle_sampleCurve(arg0->targetCurve, arg3->curveSampleDistance),
        &arg1->unk13C);
    vs_battle_lerpSvector(
        arg0->targetSpread,
        vs_battle_sampleCurve(arg0->targetSpreadCurve, arg3->curveSampleDistance),
        &arg1->unk144);

    switch (arg1->flags & 0x1C0) {
    case 0:
        break;

    case 0xC0:
        applyVector(
            &arg1->unk13C, arg2->unk1C[arg0->targetSlot].world.t[0],
            arg2->unk1C[arg0->targetSlot].world.t[1],
            arg2->unk1C[arg0->targetSlot].world.t[2], +=);
        break;

    case 0x80:
        applyVector(&arg1->unk13C, D_800F5230.position.vx, D_800F5230.position.vy,
            D_800F5230.position.vz, +=);
        break;
    }

    for (i = 0; i < arg3->trailcount; ++i) {
        SVECTOR* target = &arg3->trails[i].splinePoints[3];

        setVector(target,
            arg1->unk13C.vx + vs_battle_randUniformInt(arg1->unk144.vx, -arg1->unk144.vx),
            arg1->unk13C.vy + vs_battle_randUniformInt(arg1->unk144.vy, -arg1->unk144.vy),
            arg1->unk13C.vz
                + vs_battle_randUniformInt(arg1->unk144.vz, -arg1->unk144.vz));
    }
}

static void VS_TRAIL_CONTROL_FUNCTION(EffectDefinition* arg0, func_800FA098_arg1* arg1,
    UNUSED EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    SVECTOR control0;
    SVECTOR control1;
    int i;
    int length;
    int angle0;
    int angle1;
    int radius0;
    int radius1;

    for (i = 0; i < arg3->trailcount; ++i) {
        SVECTOR* points = arg3->trails[i].splinePoints;

        setVector(&arg1->unk34, points[3].vx - points[0].vx, points[3].vy - points[0].vy,
            points[3].vz - points[0].vz);

        length = SquareRoot0((arg1->unk34.vx * arg1->unk34.vx)
                             + (arg1->unk34.vy * arg1->unk34.vy)
                             + (arg1->unk34.vz * arg1->unk34.vz));

        vs_battle_lerp2DVector(
            arg0->mass, vs_battle_sampleCurve(arg0->massCurve, arg3->curveSampleDistance),
            arg1->unk124);
        vs_battle_lerp2DVector(
            arg0->gravity,
            vs_battle_sampleCurve(arg0->gravityCurve, arg3->curveSampleDistance),
            arg1->unk12C);
        vs_battle_lerp2DVector(
            arg0->speed,
            vs_battle_sampleCurve(arg0->speedCurve, arg3->curveSampleDistance),
            arg1->unk118);
        vs_battle_lerpVector(
            arg0->directionSpread,
            vs_battle_sampleCurve(arg0->directionSpreadCurve, arg3->curveSampleDistance),
            &arg1->unkC8);
        vs_battle_lerpVector(
            arg0->direction,
            vs_battle_sampleCurve(arg0->directionCurve, arg3->curveSampleDistance),
            &arg1->unkE8);
        vs_battle_lerpSvector(
            arg0->forceMin,
            vs_battle_sampleCurve(arg0->forceCurve, arg3->curveSampleDistance),
            &arg1->unkF8);

        if (arg1->unkF8.vx != 0) {
            int offset =
                (arg1->unk118[0] + (rand() % arg1->unkF8.vx)) - (arg1->unkF8.vx / 2);
            if (&arg1->unk34) {
                control0.vz = (length * offset) / 256;
            } else {
                control0.vz = (length * offset) / 256;
            }
        } else {
            control0.vz = (length * arg1->unk118[0]) / 256;
        }

        if (arg1->unkF8.vy != 0) {
            int offset =
                (arg1->unk118[1] + (rand() % arg1->unkF8.vy)) - (arg1->unkF8.vy / 2);
            control1.vz = length + ((length * offset) / 256);
        } else {
            control1.vz = length + ((length * arg1->unk118[1]) / 256);
        }

        radius0 = arg1->unk124[0];

        if (arg1->unk124[1] != 0) {
            radius0 += rand() % arg1->unk124[1];
        }

        radius1 = arg1->unk12C[0];

        if (arg1->unk12C[1] != 0) {
            radius1 += rand() % arg1->unk12C[1];
        }

        angle0 = arg1->unkE8.vx;

        if (arg1->unkC8.vx != 0) {
            angle0 += (rand() % (arg1->unkC8.vx * 2)) - arg1->unkC8.vx;
        }

        angle1 = arg1->unkE8.vy;

        if (arg1->unkC8.vy != 0) {
            angle1 += (rand() % (arg1->unkC8.vy * 2)) - arg1->unkC8.vy;
        }

        control0.vx = (rcos(angle0) * radius0) >> 0xC;
        control0.vy = (rsin(angle0) * radius0) >> 0xC;
        control1.vx = (rcos(angle1) * radius1) >> 0xC;
        control1.vy = (rsin(angle1) * radius1) >> 0xC;

        vs_battle_svecToVec(points, &arg1->unk34);
        vs_battle_svecToVec(points + 3, &arg1->unk44);
        vs_battle_lookAt(&arg1->unk34, &arg1->unk44, &arg1->unk64);
        gte_SetRotMatrix(&arg1->unk64);
        gte_SetTransVector2(&arg1->unk34);
        gte_ldv0(&control0);
        gte_rtv0tr2();
        gte_stlvnl(&arg1->unk34);
        vs_battle_vecToSvec(&arg1->unk34, points + 1);
        gte_ldv0(&control1);
        gte_rtv0tr2();
        gte_stlvnl(&arg1->unk44);
        vs_battle_vecToSvec(&arg1->unk44, points + 2);
    }
}

static void VS_TRAIL_INIT_FUNCTION(EffectDefinition* arg0, func_800FA098_arg1* arg1,
    UNUSED EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    int speed;
    int i;

    vs_battle_lerp2DVector(arg0->lifetime, 0, arg1->unk134);

    speed = func_800CFE1C(arg0->radius, 0) * ONE;

    for (i = 0; i < arg3->trailcount; ++i) {
        int stepCount = vs_battle_randUniformInt(arg1->unk134[0], arg1->unk134[1]);

        if (stepCount == 0) {
            stepCount = 1;
        }

        arg3->trails[i].stepCount = stepCount;
        arg3->trails[i].splineSampleCount = 1;
        arg3->trails[i].trailCollapseCounter = TRAIL_SAMPLE_COUNT - 1;
        arg3->trails[i].currentSplineSample = 0;
        arg3->trails[i].splineSamples[0] = arg3->trails[i].splinePoints[0];
        arg3->trails[i].splineProgress = 0;
        arg3->trails[i].speed = speed;
        arg3->trails[i].unk =
            ((6 * ONE * ONE / (stepCount * stepCount)) - ((speed * 2) / stepCount));
    }
}

static void VS_TRAIL_UPDATE_FUNCTION(UNUSED EffectDefinition* arg0,
    UNUSED func_800FA098_arg1* arg1, UNUSED EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    int i;

    for (i = 0; i < arg3->trailcount; ++i) {
        VS_TRAIL_T* trail = &arg3->trails[i];

        if (trail->trailCollapseCounter == 0) {
            continue;
        }

        if (arg3->curveSampleDistance >= trail->stepCount) {
            --trail->trailCollapseCounter;

            if (trail->trailCollapseCounter < trail->stepCount) {
                --trail->splineSampleCount;
            }
        } else {
            int currentStep = trail->stepCount - arg3->curveSampleDistance;
            int speed = trail->speed;

            speed += ((6 * ONE * ONE - (trail->splineProgress * 2))
                         / (currentStep * currentStep))
                   - ((speed * 2) / currentStep);
            trail->speed = speed;
            trail->splineProgress += speed;
            trail->currentSplineSample =
                (trail->currentSplineSample + 1) % TRAIL_SAMPLE_COUNT;

            vs_battle_splineInterpolate(&trail->splinePoints[0], &trail->splinePoints[1],
                &trail->splinePoints[2], &trail->splinePoints[3],
                (trail->splineProgress >> 0xC) - ONE,
                &trail->splineSamples[trail->currentSplineSample]);

            if (trail->splineSampleCount < TRAIL_SAMPLE_COUNT) {
                ++trail->splineSampleCount;
            }
        }
    }
}

static void VS_TRAIL_RENDER_FUNCTION(EffectDefinition* arg0, func_800FA098_arg1* arg1,
    EffectInstance* arg2, VS_TRAIL_STATE* arg3)
{
    vs_Gt4Prim quad;
    DVECTOR screen[TRAIL_SAMPLE_COUNT + 1];
    int depths[TRAIL_SAMPLE_COUNT + 1];
    int angles[TRAIL_SAMPLE_COUNT - 1];
    CVECTOR color;
    UNUSED int _[TRAIL_SAMPLE_COUNT + 1];
    DVECTOR* points;
    int i;
    int j;
    vs_PFileTextureRect* texture;

    vs_battle_lerpSvector(
        arg0->forceRateMin,
        vs_battle_sampleCurve(arg0->forceRateCurve, arg3->curveSampleDistance),
        &arg1->unk108);

    if (arg0->rCurve != 0) {
        j = vs_battle_sampleCurve(arg0->rCurve, arg3->curveSampleDistance) * 2;
        color.r = j <= 255 ? j : 255;
    } else {
        color.r = 128;
    }

    if (arg0->gCurve != 0) {
        j = vs_battle_sampleCurve(arg0->gCurve, arg3->curveSampleDistance) * 2;
        color.g = j <= 255 ? j : 255;
    } else {
        color.g = 128;
    }

    if (arg0->bCurve != 0) {
        j = vs_battle_sampleCurve(arg0->bCurve, arg3->curveSampleDistance) * 2;
        color.b = j <= 255 ? j : 255;
    } else {
        color.b = 128;
    }

    color.cd = primPolyGT4SemiTrans;

    if (arg1->flags & 0x20000) {
        SetRotMatrix(&arg2->unk1C[arg0->anchorSlot].view);
        SetTransMatrix(&arg2->unk1C[arg0->anchorSlot].view);
    } else {
        SetRotMatrix(&vs_scratch.viewMatrix);
        SetTransMatrix(&vs_scratch.viewMatrix);
    }

    stepTextureScript(&arg3->unkC);

    texture = &D_800F569C->textureRects[arg3->unkC.textureFrame->firstRect];

    for (i = 0; i < arg3->trailcount; ++i) {
        VS_TRAIL_T* trail = &arg3->trails[i];
        SVECTOR* samples = trail->splineSamples;
        vs_Gt4Prim* prim;
        int dx;
        int dy;
        int sample;
        int top;
        int bottom;

        if (trail->splineSampleCount < 2) {
            continue;
        }

        sample = trail->currentSplineSample;

        for (j = 0; j < trail->splineSampleCount; ++j) {
            gte_ldv0(&samples[sample]);
            gte_rtps2();
            gte_stsxy(&screen[j]);
            gte_stszotz(&depths[j]);
            sample = (sample + TRAIL_SAMPLE_COUNT - 1) % TRAIL_SAMPLE_COUNT;
        }

        for (j = 0; j < trail->splineSampleCount - 1; ++j) {
            DVECTOR* p = &screen[j];
            angles[j] = ratan2(p[1].vy - p[0].vy, p[1].vx - p[0].vx) - ONE / 4;
        }

        sample = arg1->unk108.vx / 2;
        dx = (rcos(angles[0]) * sample) >> 0xC;
        dy = (rsin(angles[0]) * sample) >> 0xC;
        points = screen;
        quad.poly.x0 = points[0].vx + dx;
        quad.poly.y0 = points[0].vy + dy;
        quad.poly.x2 = points[0].vx - dx;
        quad.poly.y2 = points[0].vy - dy;

        quad.poly.u0 = quad.poly.u2 =
            texture->u
            + ((texture->w * trail->trailCollapseCounter) / (TRAIL_SAMPLE_COUNT - 1));
        top = texture->v;
        bottom = texture->v + texture->h;
        quad.poly.v0 = top;
        quad.poly.v2 = bottom;
        setRGB0(&quad.poly,
            (color.r * arg3->sampledTransparencyCurve[trail->trailCollapseCounter]) >> 7,
            (color.g * arg3->sampledTransparencyCurve[trail->trailCollapseCounter]) >> 7,
            (color.b * arg3->sampledTransparencyCurve[trail->trailCollapseCounter]) >> 7);
        quad.poly.code = color.cd;

        for (j = 0; j < trail->splineSampleCount - 2; ++j) {
            DVECTOR* point;
            int angle = (angles[j] + angles[j + 1]) / 2;

            if (((angles[j + 1] - angles[j]) + (ONE / 2 - 1)) >= (ONE - 1u)) {
                angle += ONE / 2;
            }

            dx = (rcos(angle) * sample) >> 0xC;
            dy = (rsin(angle) * sample) >> 0xC;
            point = &points[j];
            quad.poly.x1 = point[1].vx + dx;
            quad.poly.y1 = point[1].vy + dy;
            quad.poly.x3 = point[1].vx - dx;
            quad.poly.y3 = point[1].vy - dy;

            quad.poly.u1 = quad.poly.u3 =
                texture->u
                + ((texture->w * ((trail->trailCollapseCounter - j) - 1))
                    / (TRAIL_SAMPLE_COUNT - 1));
            quad.poly.v1 = top;
            quad.poly.v3 = bottom;
            setRGB1(&quad.poly,
                (color.r
                    * arg3->sampledTransparencyCurve[trail->trailCollapseCounter - j - 1])
                    >> 7,
                (color.g
                    * arg3->sampledTransparencyCurve[trail->trailCollapseCounter - j - 1])
                    >> 7,
                (color.b
                    * arg3->sampledTransparencyCurve[trail->trailCollapseCounter - j - 1])
                    >> 7);
            quad.poly.p1 = color.cd;

            dx = (depths[j] + depths[j + 1]) / 2;

            if ((dx < ONE / 2) && (dx > vs_main_nearClip)) {
                prim = vs_scratch.nextPrim;
                vs_scratch.nextPrim = prim + 1;
                setlen(prim, 14);
                setcode(&prim->poly, primPolyGT4SemiTrans);
                prim->poly.tag = _get_mode(0, 0, 0);
                prim->drawMode = _get_mode(0, 1, 0);
                prim->tag = (((u_long*)vs_scratch.depthOt)[dx] & 0xFFFFFF) | 0x0E000000;
                ((u_long*)vs_scratch.depthOt)[dx] =
                    (((u_long*)vs_scratch.depthOt)[dx] & 0xFF000000)
                    | ((u_long)prim & 0xFFFFFF);
                memcpy(&prim->poly.r0, &quad.poly.r0, 4);
                memcpy(&prim->poly.r1, &quad.poly.r1, 4);
                memcpy(&prim->poly.r2, &quad.poly.r0, 4);
                memcpy(&prim->poly.r3, &quad.poly.r1, 4);
                memcpy(&prim->poly.x0, &quad.poly.x0, 4);
                memcpy(&prim->poly.x1, &quad.poly.x1, 4);
                memcpy(&prim->poly.x2, &quad.poly.x2, 4);
                memcpy(&prim->poly.x3, &quad.poly.x3, 4);
                memcpy(&prim->poly.u0, &quad.poly.u0, 2);
                memcpy(&prim->poly.u1, &quad.poly.u1, 2);
                memcpy(&prim->poly.u2, &quad.poly.u2, 2);
                memcpy(&prim->poly.u3, &quad.poly.u3, 2);
                prim->poly.tpage = texture->tpage;
                prim->poly.clut = texture->clut;
            }

            memcpy(&quad.poly.x0, &quad.poly.x1, 4);
            memcpy(&quad.poly.x2, &quad.poly.x3, 4);
            memcpy(&quad.poly.u0, &quad.poly.u1, 2);
            memcpy(&quad.poly.u2, &quad.poly.u3, 2);
            memcpy(&quad.poly.r0, &quad.poly.r1, 4);
        }

        dx = (rcos(angles[j]) * sample) >> 0xC;
        dy = (rsin(angles[j]) * sample) >> 0xC;
        quad.poly.x1 = ((u_short*)points)[j * 2 + 2] + dx;
        quad.poly.y1 = ((u_short*)points)[j * 2 + 3] + dy;
        quad.poly.x3 = ((u_short*)points)[j * 2 + 2] - dx;
        quad.poly.y3 = ((u_short*)points)[j * 2 + 3] - dy;
        quad.poly.u1 = quad.poly.u3 = texture->u;
        quad.poly.v1 = top;
        quad.poly.v3 = bottom;
        setRGB1(&quad.poly, (color.r * arg3->sampledTransparencyCurve[0]) >> 7,
            (color.g * arg3->sampledTransparencyCurve[0]) >> 7,
            (color.b * arg3->sampledTransparencyCurve[0]) >> 7);

        dx = (depths[j] + depths[j + 1]) / 2;

        if ((dx >= ONE / 2) || (dx <= vs_main_nearClip)) {
            continue;
        }

        prim = vs_scratch.nextPrim;
        vs_scratch.nextPrim = prim + 1;
        setlen(prim, 14);
        setcode(&prim->poly, primPolyGT4SemiTrans);
        prim->poly.tag = _get_mode(0, 0, 0);
        prim->drawMode = _get_mode(0, 1, 0);
        prim->tag = (((u_long*)vs_scratch.depthOt)[dx] & 0xFFFFFF) | 0x0E000000;
        ((u_long*)vs_scratch.depthOt)[dx] =
            (((u_long*)vs_scratch.depthOt)[dx] & 0xFF000000) | ((u_long)prim & 0xFFFFFF);
        memcpy(&prim->poly.r0, &quad.poly.r0, 4);
        memcpy(&prim->poly.r1, &quad.poly.r1, 4);
        memcpy(&prim->poly.r2, &quad.poly.r0, 4);
        memcpy(&prim->poly.r3, &quad.poly.r1, 4);
        memcpy(&prim->poly.x0, &quad.poly.x0, 4);
        memcpy(&prim->poly.x1, &quad.poly.x1, 4);
        memcpy(&prim->poly.x2, &quad.poly.x2, 4);
        memcpy(&prim->poly.x3, &quad.poly.x3, 4);
        memcpy(&prim->poly.u0, &quad.poly.u0, 2);
        memcpy(&prim->poly.u1, &quad.poly.u1, 2);
        memcpy(&prim->poly.u2, &quad.poly.u2, 2);
        memcpy(&prim->poly.u3, &quad.poly.u3, 2);
        prim->poly.tpage = texture->tpage;
        prim->poly.clut = texture->clut;
    }
}

int VS_TRAIL_DISPATCH_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    func_800D2904_t anchor;
    EffectDefinition* effect;
    int trail;
    int j;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    VS_TRAIL_STATE* state = arg0->unk8;
    EffectInstance* instance = D_800F53BC;
    int alive = 1;

    switch (arg1) {
    case 1:
        state = vs_main_allocHeapR(sizeof *state + ((TRAIL_SAMPLE_COUNT + 3) & ~3));
        arg0->unk8 = state;
        state->unk1 = arg2 >> 8;
        state->unk0 = arg2;
        state->curveSampleDistance = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->unk1];
        trail = effect->interval[0];

        if (trail > TRAIL_MAX_COUNT) {
            trail = TRAIL_MAX_COUNT;
        }

        state->trails = vs_main_allocHeapR(sizeof *state->trails * trail);
        state->trailcount = trail;
        state->unk3 = 0;

        if (effect->style != 0) {
            trail = D_800F569C->curveBlock->curveSizes[effect->style];

            if (trail > 1) {
                --trail;
            }

            for (j = 0; j < TRAIL_SAMPLE_COUNT; ++j) {
                state->sampledTransparencyCurve[j] =
                    D_800F569C
                        ->curves[effect->style][(j * trail) / (TRAIL_SAMPLE_COUNT - 1)];
            }
        } else {
            for (j = 0; j < TRAIL_SAMPLE_COUNT; ++j) {
                state->sampledTransparencyCurve[j] = 128;
            }
        }

        func_800D6CCC((int*)&state->unkC);
        initTextureScript(&state->unkC, effect->textureAnimation, effect->textureScript);
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->unk1];
        scratch->flags = effect->flags;

        if (state->unk3 == 0) {
            VS_TRAIL_ORIGIN_FUNCTION(effect, scratch, instance, state);
            VS_TRAIL_TARGET_FUNCTION(effect, scratch, instance, state);
            VS_TRAIL_CONTROL_FUNCTION(effect, scratch, instance, state);
            VS_TRAIL_INIT_FUNCTION(effect, scratch, instance, state);
            state->unk3 = 1;
        }

        VS_TRAIL_UPDATE_FUNCTION(effect, scratch, instance, state);
        VS_TRAIL_RENDER_FUNCTION(effect, scratch, instance, state);

        if (effect->tickEffect != 0) {
            for (trail = 0; trail < state->trailcount; ++trail) {
                anchor.scale = 0;

                if (effect->flags & 0x20000) {
                    SetRotMatrix(&instance->unk1C[effect->anchorSlot].world);
                    SetTransMatrix(&instance->unk1C[effect->anchorSlot].world);
                    setVector(&scratch->unk2C,
                        state->trails[trail]
                            .splineSamples[state->trails[trail].currentSplineSample]
                            .vx,
                        state->trails[trail]
                            .splineSamples[state->trails[trail].currentSplineSample]
                            .vy,
                        state->trails[trail]
                            .splineSamples[state->trails[trail].currentSplineSample]
                            .vz);

                    gte_ldv0(&scratch->unk2C);
                    gte_rtv0tr2();
                    gte_stlvnl(&scratch->unk34);

                    setVector(&anchor.motion.position, scratch->unk34.vx * ONE,
                        scratch->unk34.vy * ONE, scratch->unk34.vz * ONE);
                } else {
                    setVector(&anchor.motion.position,
                        state->trails[trail]
                                .splineSamples[state->trails[trail].currentSplineSample]
                                .vx
                            * ONE,
                        state->trails[trail]
                                .splineSamples[state->trails[trail].currentSplineSample]
                                .vy
                            * ONE,
                        state->trails[trail]
                                .splineSamples[state->trails[trail].currentSplineSample]
                                .vz
                            * ONE);
                }

                spawnParticles(instance, effect->tickEffect - 1, 0, 0, &anchor);
            }
        }

        ++state->curveSampleDistance;

        if (state->unk0 != 0) {
            --state->unk0;

            if (!state->unk0) {
                alive = 0;
                vs_main_freeHeapR(state->trails);
            }
        }
        break;

    case 3:
        state->unk0 = 1;
        break;

    case 4:
        alive = 0;
        vs_main_freeHeapR(state->trails);
        break;
    }

    return alive;
}

#undef VS_TRAIL_ORIGIN_FUNCTION
#undef VS_TRAIL_TARGET_FUNCTION
#undef VS_TRAIL_CONTROL_FUNCTION
#undef VS_TRAIL_INIT_FUNCTION
#undef VS_TRAIL_UPDATE_FUNCTION
#undef VS_TRAIL_RENDER_FUNCTION
#undef VS_TRAIL_DISPATCH_FUNCTION
#undef VS_TRAIL_CORNER_STATE
#undef VS_TRAIL_STATE
#undef VS_TRAIL_T
#undef TRAIL_MAX_COUNT
#undef TRAIL_SAMPLE_COUNT

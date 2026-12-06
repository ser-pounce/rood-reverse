#include "common.h"
#include "4B16C.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "40564Private.h"
#include "48C7C.h"
#include "actor.h"
#include "gpu.h"
#include "scratch.h"
#include "vs_inline_c.h"
#include <abs.h>
#include <inline_c.h>
#include <libgpu.h>
#include <libgte.h>
#include <memory.h>

#ifdef NON_MATCHING

#define MAX_OTZ 1984
#define OVERLAY_CLUT_OFFSET (18 << 6)
#define SHADOW_VERTEX_COUNT 18
#define SHADOW_TRI_COUNT 24
#define SHADOW_TILT_LIMIT 640
#define SHADOW_POLY_CODE (0x30 | primSemiTrans)

typedef struct {
    u_short boneIndex;
    u_short endVertex;
} VertexGroup;

typedef struct {
    u_char code;
    u_char size;
    u_char flags;
    u_char pad;
    u_short v0;
    u_short v1;
    u_short v2;
    u_short uv2;
    u_short uv0;
    u_short uv1;
} FlatTri;

typedef struct {
    u_char code;
    u_char size;
    u_char flags;
    u_char pad;
    u_short v0;
    u_short v1;
    u_short v2;
    u_short v3;
    u_short uv0;
    u_short uv1;
    u_short uv2;
    u_short uv3;
} FlatQuad;

typedef struct {
    u_short v0;
    u_short v1;
    u_short v2;
    u_short uv2;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    u_short uv0;
    u_short uv1;
} GouraudTri;

typedef struct {
    u_short v0;
    u_short v1;
    u_short v2;
    u_short v3;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u_short uv0;
    u_short uv1;
    u_short uv2;
    u_short uv3;
} GouraudQuad;

typedef struct {
    short x;
    short z;
} ShadowVertex;

typedef struct {
    u_char v0;
    u_char v1;
    u_char v2;
    u_char pad;
} ShadowTri;

typedef struct {
    u_long tpage;
    u_char r0;
    u_char g0;
    u_char b0;
    u_char code;
    short x0;
    short y0;
    u_char r1;
    u_char g1;
    u_char b1;
    u_char pad1;
    short x1;
    short y1;
    u_char r2;
    u_char g2;
    u_char b2;
    u_char pad2;
    short x2;
    short y2;
} ShadowPrimBody;

typedef struct {
    u_long tag;
    ShadowPrimBody body;
} ShadowPrim;

extern ShadowVertex D_800E9A68[];
extern ShadowTri D_800E9AD4[];

static u_int averageZ3(u_long sz0, u_long sz1, u_long sz2)
{
    u_int otz;

    gte_ldsz3(sz0, sz1, sz2);
    gte_avsz3_2();
    gte_stotz(&otz);
    return otz;
}

static u_short getBlendBits(u_int mode)
{
    if (mode == 0) {
        return 0;
    }

    if (mode < 7) {
        return semiTransparencySubtract << 5;
    }

    return semiTransparencyFull << 5;
}

static u_char* emitFlatTri(POLY_FT3* poly, u_long* ot, u_int otz, u_char code,
    CVECTOR color, u_long sxy0, u_long sxy1, u_long sxy2, u_short uv0, u_short uv1,
    u_short uv2, u_short pad1, u_short clut, u_short tpage)
{
    setPolyFT3(poly);
    poly->code = code;
    setRGB0(poly, color.r, color.g, color.b);
    setXY3(poly, sxy0, sxy0 >> 16, sxy1, sxy1 >> 16, sxy2, sxy2 >> 16);
    setUV3(poly, uv0, uv0 >> 8, uv1, uv1 >> 8, uv2, uv2 >> 8);
    poly->clut = clut;
    poly->tpage = tpage;
    poly->pad1 = pad1;
    addPrim(&ot[otz], poly);
    return (u_char*)(poly + 1);
}

static u_char* emitFlatQuad(POLY_FT4* poly, u_long* ot, u_int otz, u_char code,
    CVECTOR color, u_long sxy0, u_long sxy1, u_long sxy2, u_long sxy3, u_short uv0,
    u_short uv1, u_short uv2, u_short uv3, u_short clut, u_short tpage)
{
    setPolyFT4(poly);
    poly->code = code;
    setRGB0(poly, color.r, color.g, color.b);
    setXY4(poly, sxy0, sxy0 >> 16, sxy1, sxy1 >> 16, sxy2, sxy2 >> 16, sxy3, sxy3 >> 16);
    setUV4(poly, uv0, uv0 >> 8, uv1, uv1 >> 8, uv2, uv2 >> 8, uv3, uv3 >> 8);
    poly->clut = clut;
    poly->tpage = tpage;
    poly->pad1 = uv3;
    poly->pad2 = 0;
    addPrim(&ot[otz], poly);
    return (u_char*)(poly + 1);
}

static u_char* emitGouraudTri(POLY_GT3* poly, u_long* ot, u_int otz, CVECTOR c0,
    CVECTOR c1, CVECTOR c2, u_long sxy0, u_long sxy1, u_long sxy2, u_short uv0,
    u_short uv1, u_short uv2, u_short clut, u_short tpage)
{
    setPolyGT3(poly);
    setRGB0(poly, c0.r, c0.g, c0.b);
    poly->code = c0.cd;
    setRGB1(poly, c1.r, c1.g, c1.b);
    poly->p1 = c1.cd;
    setRGB2(poly, c2.r, c2.g, c2.b);
    poly->p2 = c2.cd;
    setXY3(poly, sxy0, sxy0 >> 16, sxy1, sxy1 >> 16, sxy2, sxy2 >> 16);
    setUV3(poly, uv0, uv0 >> 8, uv1, uv1 >> 8, uv2, uv2 >> 8);
    poly->clut = clut;
    poly->tpage = tpage;
    poly->pad2 = 0;
    addPrim(&ot[otz], poly);
    return (u_char*)(poly + 1);
}

static u_char* emitGouraudQuad(POLY_GT4* poly, u_long* ot, u_int otz, CVECTOR c0,
    CVECTOR c1, CVECTOR c2, CVECTOR c3, u_long sxy0, u_long sxy1, u_long sxy2,
    u_long sxy3, u_short uv0, u_short uv1, u_short uv2, u_short uv3, u_short clut,
    u_short tpage)
{
    setPolyGT4(poly);
    setRGB0(poly, c0.r, c0.g, c0.b);
    poly->code = c0.cd;
    setRGB1(poly, c1.r, c1.g, c1.b);
    poly->p1 = c1.cd;
    setRGB2(poly, c2.r, c2.g, c2.b);
    poly->p2 = c2.cd;
    setRGB3(poly, c3.r, c3.g, c3.b);
    poly->p3 = c3.cd;
    setXY4(poly, sxy0, sxy0 >> 16, sxy1, sxy1 >> 16, sxy2, sxy2 >> 16, sxy3, sxy3 >> 16);
    setUV4(poly, uv0, uv0 >> 8, uv1, uv1 >> 8, uv2, uv2 >> 8, uv3, uv3 >> 8);
    poly->clut = clut;
    poly->tpage = tpage;
    poly->pad2 = uv3;
    poly->pad3 = 0;
    addPrim(&ot[otz], poly);
    return (u_char*)(poly + 1);
}

static int splitQuadUsesDiagonal12(u_long sxy0, u_long sxy1, u_long sxy2, u_long sxy3,
    u_long sz0, u_long sz1, u_long sz2, u_long sz3)
{
    short x0 = sxy0;
    short y0 = sxy0 >> 16;
    short x1 = sxy1;
    short y1 = sxy1 >> 16;
    short x2 = sxy2;
    short y2 = sxy2 >> 16;
    short x3 = sxy3;
    short y3 = sxy3 >> 16;
    short dx2 = x2 - x0;
    short dy2 = y2 - y0;
    short dz2 = sz2 - sz0;
    short dx1 = x1 - x0;
    short dy1 = y1 - y0;
    short dz1 = sz1 - sz0;
    u_int crossX = dy2 * dz1 - dz2 * dy1;
    u_int crossY = dz2 * dx1 - dx2 * dz1;
    u_int crossZ = dx2 * dy1 - dy2 * dx1;
    u_int dx3 = x3 - x0;
    u_int dy3 = y3 - y0;
    u_int dz3 = sz3 - sz0;
    int negDot = -(dx3 * crossX + dy3 * crossY + dz3 * crossZ);

    return negDot > 0;
}

static int isOtzInRange(u_int otz, u_int offset, int checkBeforeOffset)
{
    if (checkBeforeOffset != 0) {
        return otz < MAX_OTZ;
    }

    return otz + offset < MAX_OTZ;
}

static u_char* emitSplitFlatTri(u_char* nextPrim, u_long* ot, u_int otz,
    int checkBeforeOffset, u_char code, CVECTOR color, u_long sxy0, u_long sxy1,
    u_long sxy2, u_short uv0, u_short uv1, u_short uv2, u_short pad1, u_short clut,
    u_short tpage)
{
    if (isOtzInRange(otz, 4, checkBeforeOffset) != 0) {
        nextPrim = emitFlatTri((POLY_FT3*)nextPrim, ot, otz + 4, code, color, sxy0, sxy1,
            sxy2, uv0, uv1, uv2, pad1, clut, tpage);
    }

    return nextPrim;
}

static u_char* emitSplitFlatQuad(u_char* nextPrim, u_long* ot, FlatQuad* quad,
    u_long sxy0, u_long sxy1, u_long sxy2, u_long sxy3, u_long sz0, u_long sz1,
    u_long sz2, u_long sz3, u_char code, CVECTOR color, u_short clut, u_short tpage,
    int checkBeforeOffset)
{
    u_int otz;

    if (splitQuadUsesDiagonal12(sxy0, sxy1, sxy2, sxy3, sz0, sz1, sz2, sz3) != 0) {
        if (NormalClip(sxy0, sxy1, sxy2) > 0) {
            otz = averageZ3(sz0, sz1, sz2);
            nextPrim =
                emitSplitFlatTri(nextPrim, ot, otz, checkBeforeOffset, code, color, sxy0,
                    sxy1, sxy2, quad->uv0, quad->uv1, quad->uv2, quad->uv3, clut, tpage);
        }

        if (NormalClip(sxy1, sxy3, sxy2) > 0) {
            otz = averageZ3(sz3, sz1, sz2);
            nextPrim =
                emitSplitFlatTri(nextPrim, ot, otz, checkBeforeOffset, code, color, sxy1,
                    sxy3, sxy2, quad->uv1, quad->uv3, quad->uv2, quad->uv3, clut, tpage);
        }
    } else {
        if (NormalClip(sxy0, sxy1, sxy3) > 0) {
            otz = averageZ3(sz0, sz1, sz3);
            nextPrim = emitSplitFlatTri(nextPrim, ot, otz, checkBeforeOffset, code, color,
                sxy0, sxy1, sxy3, quad->uv0, quad->uv1, quad->uv3, 0, clut, tpage);
        }

        if (NormalClip(sxy0, sxy3, sxy2) > 0) {
            otz = averageZ3(sz0, sz2, sz3);
            nextPrim =
                emitSplitFlatTri(nextPrim, ot, otz, checkBeforeOffset, code, color, sxy0,
                    sxy3, sxy2, quad->uv0, quad->uv3, quad->uv2, quad->uv3, clut, tpage);
        } else {
            // Potential bug in the original, needs investigating.
            // When this second sub-triangle is back-face culled, nextPrim still
            // advances past an unlinked POLY_FT3 slot (partially written in the
            // original).
            nextPrim += sizeof(POLY_FT3);
        }
    }

    return nextPrim;
}

static u_char* renderFlatTriBatch(D_800F2458_t* vertices, u_char** polyPtr, u_int count,
    u_char* nextPrim, u_long* ot, u_char code, CVECTOR color, u_short clut, u_short tpage)
{
    FlatTri* tri = (FlatTri*)*polyPtr;

    do {
        u_int i0 = tri->v0 >> 2;
        u_int i1 = tri->v1 >> 2;
        u_int i2 = tri->v2 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if (NormalClip(sxy0, sxy1, sxy2) > 0) {
            u_int otz = averageZ3(
                vertices->vertexSz[i0], vertices->vertexSz[i1], vertices->vertexSz[i2]);

            if (otz < MAX_OTZ) {
                nextPrim = emitFlatTri((POLY_FT3*)nextPrim, ot, otz, code, color, sxy0,
                    sxy1, sxy2, tri->uv0, tri->uv1, tri->uv2, 0, clut, tpage);
            }
        }

        ++tri;
    } while (--count != 0);

    *polyPtr = (u_char*)tri;
    return nextPrim;
}

static u_char* renderFlatQuadBatch(D_800F2458_t* vertices, u_char** polyPtr, u_int count,
    u_char* nextPrim, u_long* ot, u_char code, CVECTOR color, u_short clut, u_short tpage)
{
    FlatQuad* quad = (FlatQuad*)*polyPtr;

    do {
        u_int i0 = quad->v0 >> 2;
        u_int i1 = quad->v1 >> 2;
        u_int i2 = quad->v2 >> 2;
        u_int i3 = quad->v3 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if (NormalClip(sxy0, sxy1, sxy2) > 0) {
            u_int otz = (vertices->vertexSz[i0] + vertices->vertexSz[i1]
                            + vertices->vertexSz[i2] + vertices->vertexSz[i3])
                     >> 4;

            if (otz < MAX_OTZ) {
                nextPrim = emitFlatQuad((POLY_FT4*)nextPrim, ot, otz, code, color, sxy0,
                    sxy1, sxy2, vertices->vertexSxy[i3], quad->uv0, quad->uv1, quad->uv2,
                    quad->uv3, clut, tpage);
            }
        }

        ++quad;
    } while (--count != 0);

    *polyPtr = (u_char*)quad;
    return nextPrim;
}

static u_char* renderFlatOtherBatch(D_800F2458_t* vertices, u_char** polyPtr, u_int count,
    u_char* nextPrim, u_long* ot, CVECTOR color, u_short clut, u_short tpage,
    u_short blendBits, int checkBeforeOffset)
{
    u_char* poly = *polyPtr;

    do {
        FlatQuad* quad = (FlatQuad*)poly;
        u_char flags = quad->flags;
        u_int i0 = quad->v0 >> 2;
        u_int i1 = quad->v1 >> 2;
        u_int i2 = quad->v2 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if (!(flags & 1)) {
            if (NormalClip(sxy0, sxy1, sxy2) <= 0) {
                poly += quad->size;
                continue;
            }
        } else if (flags & 2) {
            u_int i3 = quad->v3 >> 2;
            u_char splitCode =
                (blendBits != 0) ? (primPolyFT3 | primSemiTrans) : primPolyFT3;

            nextPrim = emitSplitFlatQuad(nextPrim, ot, quad, sxy0, sxy1, sxy2,
                vertices->vertexSxy[i3], vertices->vertexSz[i0], vertices->vertexSz[i1],
                vertices->vertexSz[i2], vertices->vertexSz[i3], splitCode, color, clut,
                tpage | blendBits, checkBeforeOffset);
            poly += sizeof(FlatQuad);
            continue;
        }

        if (blendBits != 0) {
            flags = (flags & 0x0F) | 0x10 | blendBits;
        }

        if (quad->code != primPolyFT4) {
            FlatTri* tri = (FlatTri*)poly;
            u_int otz = averageZ3(
                vertices->vertexSz[i0], vertices->vertexSz[i1], vertices->vertexSz[i2]);
            u_int otOffset = ((flags >> 2) & 3) * 4;
            u_char polyCode = primPolyFT3 | (((flags >> 4) & 1) << 1);
            u_short polyTpage = tpage | (flags & 0x60);

            if (isOtzInRange(otz, otOffset, checkBeforeOffset) != 0) {
                nextPrim = emitFlatTri((POLY_FT3*)nextPrim, ot, otz + otOffset, polyCode,
                    color, sxy0, sxy1, sxy2, tri->uv0, tri->uv1, tri->uv2, 0, clut,
                    polyTpage);
            }

            poly += sizeof(FlatTri);
        } else {
            u_int i3 = quad->v3 >> 2;
            u_int otz = (vertices->vertexSz[i0] + vertices->vertexSz[i1]
                            + vertices->vertexSz[i2] + vertices->vertexSz[i3])
                     >> 4;
            u_int otOffset = ((flags >> 2) & 3) * 4;
            u_char polyCode = primPolyFT4 | (((flags >> 4) & 1) << 1);
            u_short polyTpage = tpage | (flags & 0x60);

            if (isOtzInRange(otz, otOffset, checkBeforeOffset) != 0) {
                nextPrim = emitFlatQuad((POLY_FT4*)nextPrim, ot, otz + otOffset, polyCode,
                    color, sxy0, sxy1, sxy2, vertices->vertexSxy[i3], quad->uv0,
                    quad->uv1, quad->uv2, quad->uv3, clut, polyTpage);
            }

            poly += sizeof(FlatQuad);
        }
    } while (--count != 0);

    *polyPtr = poly;
    return nextPrim;
}

static u_char* renderGouraudTriBatch(D_800F2458_t* vertices, u_char** polyPtr,
    u_int count, u_char* nextPrim, u_long* ot, CVECTOR color, u_short clut, u_short tpage,
    u_short blendBits)
{
    GouraudTri* tri = (GouraudTri*)*polyPtr;

    do {
        u_int i0 = tri->v0 >> 2;
        u_int i1 = tri->v1 >> 2;
        u_int i2 = tri->v2 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if (NormalClip(sxy0, sxy1, sxy2) > 0) {
            u_int otz = averageZ3(
                vertices->vertexSz[i0], vertices->vertexSz[i1], vertices->vertexSz[i2]);

            if (otz < MAX_OTZ) {
                CVECTOR c0;
                CVECTOR c1;
                CVECTOR c2;

                if (blendBits != 0) {
                    c0 = color;
                    c0.cd = primPolyGT3SemiTrans;
                    c1 = color;
                    c1.cd = 0;
                    c2 = color;
                    c2.cd = 0;
                } else {
                    c0 = tri->c0;
                    c1 = tri->c1;
                    c2 = tri->c2;
                }

                nextPrim = emitGouraudTri((POLY_GT3*)nextPrim, ot, otz, c0, c1, c2, sxy0,
                    sxy1, sxy2, tri->uv0, tri->uv1, tri->uv2, clut, tpage | blendBits);
            }
        }

        ++tri;
    } while (--count != 0);

    *polyPtr = (u_char*)tri;
    return nextPrim;
}

static u_char* renderGouraudQuadBatch(D_800F2458_t* vertices, u_char** polyPtr,
    u_int count, u_char* nextPrim, u_long* ot, CVECTOR color, u_short clut, u_short tpage,
    u_short blendBits)
{
    GouraudQuad* quad = (GouraudQuad*)*polyPtr;

    do {
        u_int i0 = quad->v0 >> 2;
        u_int i1 = quad->v1 >> 2;
        u_int i2 = quad->v2 >> 2;
        u_int i3 = quad->v3 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if (NormalClip(sxy0, sxy1, sxy2) > 0) {
            u_int otz = (vertices->vertexSz[i0] + vertices->vertexSz[i1]
                            + vertices->vertexSz[i2] + vertices->vertexSz[i3])
                     >> 4;

            if (otz < MAX_OTZ) {
                CVECTOR c0;
                CVECTOR c1;
                CVECTOR c2;
                CVECTOR c3;

                if (blendBits != 0) {
                    c0 = color;
                    c0.cd = primPolyGT4SemiTrans;
                    c1 = color;
                    c1.cd = 0;
                    c2 = color;
                    c2.cd = 0;
                    c3 = color;
                    c3.cd = 0;
                } else {
                    c0 = quad->c0;
                    c1 = quad->c1;
                    c2 = quad->c2;
                    c3 = quad->c3;
                }

                nextPrim = emitGouraudQuad((POLY_GT4*)nextPrim, ot, otz, c0, c1, c2, c3,
                    sxy0, sxy1, sxy2, vertices->vertexSxy[i3], quad->uv0, quad->uv1,
                    quad->uv2, quad->uv3, clut, tpage | blendBits);
            }
        }

        ++quad;
    } while (--count != 0);

    *polyPtr = (u_char*)quad;
    return nextPrim;
}

static u_char* renderGouraudOtherBatch(D_800F2458_t* vertices, u_char** polyPtr,
    u_int count, u_char* nextPrim, u_long* ot, CVECTOR color, u_short clut, u_short tpage,
    u_short blendBits, int overlayMode)
{
    u_char* poly = *polyPtr;
    u_char flags = poly[19];

    do {
        GouraudQuad* quad = (GouraudQuad*)poly;
        u_int i0 = quad->v0 >> 2;
        u_int i1 = quad->v1 >> 2;
        u_int i2 = quad->v2 >> 2;
        u_long sxy0 = vertices->vertexSxy[i0];
        u_long sxy1 = vertices->vertexSxy[i1];
        u_long sxy2 = vertices->vertexSxy[i2];

        if ((!(flags & 1)) && (NormalClip(sxy0, sxy1, sxy2) <= 0)) {
            poly += quad->c1.cd;

            // Potential bug in the original, needs investigating.
            // After back-face culling, flags for the next polygon in the same batch is
            // reloaded from the high byte of v1 (offset 3) instead of c2.cd (offset 19).
            if (count > 1) {
                flags = poly[3];
            }

            continue;
        }

        if (quad->c0.cd != primPolyGT4) {
            GouraudTri* tri = (GouraudTri*)poly;
            u_int otz = averageZ3(
                vertices->vertexSz[i0], vertices->vertexSz[i1], vertices->vertexSz[i2]);
            u_int otOffset = ((tri->c2.cd >> 2) & 3) * 4;
            CVECTOR c0 = tri->c0;
            CVECTOR c1 = tri->c1;
            CVECTOR c2 = tri->c2;

            if (overlayMode != 0) {
                if (blendBits != 0) {
                    c0 = color;
                    c0.cd = primPolyGT3SemiTrans;
                    c1 = color;
                    c1.cd = 0;
                    c2 = color;
                    c2.cd = tri->c2.cd;
                }

                if (otz < MAX_OTZ) {
                    nextPrim = emitGouraudTri((POLY_GT3*)nextPrim, ot, otz + otOffset, c0,
                        c1, c2, sxy0, sxy1, sxy2, tri->uv0, tri->uv1, tri->uv2, clut,
                        tpage | blendBits);
                }
            } else {
                if (flags & 0x10) {
                    c0.cd |= primSemiTrans;
                }

                if (otz + otOffset < MAX_OTZ) {
                    nextPrim = emitGouraudTri((POLY_GT3*)nextPrim, ot, otz + otOffset, c0,
                        c1, c2, sxy0, sxy1, sxy2, tri->uv0, tri->uv1, tri->uv2, clut,
                        tpage | (flags & 0x60));
                }
            }

            poly += sizeof(GouraudTri);
        } else {
            u_int i3 = quad->v3 >> 2;
            u_int otz = (vertices->vertexSz[i0] + vertices->vertexSz[i1]
                            + vertices->vertexSz[i2] + vertices->vertexSz[i3])
                     >> 4;
            u_int otOffset = ((quad->c2.cd >> 2) & 3) * 4;
            CVECTOR c0 = quad->c0;
            CVECTOR c1 = quad->c1;
            CVECTOR c2 = quad->c2;
            CVECTOR c3 = quad->c3;

            if (overlayMode != 0) {
                if (blendBits != 0) {
                    c0 = color;
                    c0.cd = primPolyGT4SemiTrans;
                    c1 = color;
                    c1.cd = 0;
                    c2 = color;
                    c2.cd = quad->c2.cd;
                    c3 = color;
                    c3.cd = 0;
                }

                if (otz < MAX_OTZ) {
                    nextPrim =
                        emitGouraudQuad((POLY_GT4*)nextPrim, ot, otz + otOffset, c0, c1,
                            c2, c3, sxy0, sxy1, sxy2, vertices->vertexSxy[i3], quad->uv0,
                            quad->uv1, quad->uv2, quad->uv3, clut, tpage | blendBits);
                }
            } else {
                if (flags & 0x10) {
                    c0.cd |= primSemiTrans;
                }

                if (otz + otOffset < MAX_OTZ) {
                    nextPrim = emitGouraudQuad((POLY_GT4*)nextPrim, ot, otz + otOffset,
                        c0, c1, c2, c3, sxy0, sxy1, sxy2, vertices->vertexSxy[i3],
                        quad->uv0, quad->uv1, quad->uv2, quad->uv3, clut,
                        tpage | (flags & 0x60));
                }
            }

            poly += sizeof(GouraudQuad);
        }

        if (count > 1) {
            flags = poly[19];
        }
    } while (--count != 0);

    *polyPtr = poly;
    return nextPrim;
}

static int getOverlayBatch(u_short** counts, int step, int isSigned, u_int totalCount,
    u_short* sum, u_char overlayMask, u_short baseClut, u_short* outClut)
{
    if (step > 0) {
        int groupCount = **counts;

        if ((isSigned != 0) && (groupCount >= 32768)) {
            groupCount -= 65536;
        }

        ++(*counts);
        *sum += groupCount;

        if (groupCount == 0) {
            return 0;
        }

        if ((overlayMask >> (step - 1)) & 1) {
            *outClut = baseClut + OVERLAY_CLUT_OFFSET;
        } else {
            *outClut = baseClut;
        }

        return groupCount;
    }

    *outClut = baseClut;
    return totalCount - *sum;
}

static u_int logicalHalfOfSigned16(u_short value)
{
    if (value & 0x8000) {
        return (value | 0xFFFF0000) >> 1;
    }

    return value >> 1;
}

static int getShadowTiltAngle(
    SVECTOR* position, int groundY, int radius, int dx, int dz, short* outAngle)
{
    int yFirst = func_800A6EE8(position, dx, dz, 3);
    int ySecond;
    int dFirst;
    int dSecond;
    int diff;
    int angle;

    if ((signed char)D_800F49F4 > 0) {
        return 0;
    }

    ySecond = func_800A6EE8(position, -dx, -dz, 3);

    if ((signed char)D_800F49F4 > 0) {
        return 0;
    }

    if (ySecond == yFirst) {
        *outAngle = 0;
        return 1;
    }

    dSecond = groundY - ySecond;
    dFirst = yFirst - groundY;
    diff = (ABS(dSecond) > ABS(dFirst)) ? dFirst : dSecond;
    angle = ratan2(diff, radius);

    if ((angle < -SHADOW_TILT_LIMIT) || (angle >= SHADOW_TILT_LIMIT)) {
        angle = 0;
    }

    *outAngle = angle;
    return 1;
}

static void computeShadowScale(D_800F4538_t* actor, u_int baseScale, VECTOR* scale)
{
    // The original sign-extends unkC and unkE before a logical right shift by 1.
    u_int scaleZFactor = logicalHalfOfSigned16(actor->unk1864.unkC);
    u_int scaleXFactor = logicalHalfOfSigned16(actor->unk1864.unkE);
    u_int rawX = actor->unk0.unk2C & 0xFFFF;
    u_int rawY = actor->unk0.unk2E & 0xFFFF;
    u_int rawZ = actor->unk0.unk30 & 0xFFFF;
    u_int rawPad = actor->unk0.unk32 & 0xFFFF;

    setVector(scale, (((baseScale * rawY) >> 12) * scaleXFactor) >> 12,
        rawZ | (rawPad << 16), (((baseScale * rawX) >> 12) * scaleZFactor) >> 12);
}

static void setMotionMode(D_800F4538_t* actor, u_char mode)
{
    actor->unk1848.unk0 = mode;
    actor->unk1848.unk1 = 0;
    actor->unk1848.unk2 = 0;
    actor->unk1848.unk3 = 0;
}

static void setActorOffsetMove(
    int actorId, SVECTOR* offset, int speed, int facing, u_char mode)
{
    D_800F4538_t* actor = D_800F4538[actorId];
    SVECTOR value = *offset;

    actor->unk1848.unk8 = speed;
    actor->unk1848.unk6 = facing;
    actor->unk1848.unk10 = value;
    actor->unk0.unkA_5 = 1;
    setMotionMode(actor, mode);
}

static void setActorTargetVec(int actorId, int* target, int facing, u_char modeBits)
{
    D_800F4538_t* actor = D_800F4538[actorId];

    memcpy(&actor->unk5EC.vec, target, sizeof actor->unk5EC.vec);
    actor->unk5EC.vec.pad = facing;
    actor->unk0.unkB_4 = modeBits;
}

MATRIX* func_800B396C(MATRIX* m, VECTOR* v)
{
    // The original is a byte-identical copy of ScaleMatrix in SLUS_010.40.
    return ScaleMatrix(m, v);
}

int func_800B3A68(void* entity, MATRIX* bones, UNUSED int nearClip, void* model)
{
    EntityBase* base = entity;
    D_800F4538_unk68* header = model;
    u_int groupCount = base->nVertexGroups;
    VertexGroup* groups = header->groupOffset;
    SVECTOR* verts = header->vertexOffset;
    int vertexIndex = 0;
    u_long visibleMask = 0;

    do {
        MATRIX* bone = &bones[groups->boneIndex];
        int endVertex = groups->endVertex;

        gte_SetRotMatrix(bone);
        gte_SetTransMatrix(bone);

        // The original prefetches 3 vertices ahead and uses rtpt on a 2-vertex tail;
        // each group also transforms at least one vertex even if endVertex <= index.
        for (;;) {
            int remaining = endVertex - vertexIndex;

            if (remaining >= 3) {
                u_long sxy0;
                u_long sxy1;
                u_long sxy2;
                u_long sz0;
                u_long sz1;
                u_long sz2;

                gte_ldv3(&verts[0], &verts[1], &verts[2]);
                gte_rtpt2();
                gte_stsxy3(&sxy0, &sxy1, &sxy2);
                gte_stsz3(&sz0, &sz1, &sz2);
                D_800F2458.vertexSxy[vertexIndex] = sxy0;
                D_800F2458.vertexSxy[vertexIndex + 1] = sxy1;
                D_800F2458.vertexSxy[vertexIndex + 2] = sxy2;
                D_800F2458.vertexSz[vertexIndex] = sz0;
                D_800F2458.vertexSz[vertexIndex + 1] = sz1;
                D_800F2458.vertexSz[vertexIndex + 2] = sz2;
                visibleMask |= sz0 | sz1 | sz2;
                verts += 3;
                vertexIndex += 3;
            } else if (remaining == 2) {
                u_long sxy0;
                u_long sxy1;
                u_long sz0;
                u_long sz1;

                gte_ldv0(&verts[0]);
                gte_rtps2();
                gte_stsxy(&sxy0);
                gte_stsz(&sz0);
                gte_ldv0(&verts[1]);
                gte_rtps2();
                gte_stsxy(&sxy1);
                gte_stsz(&sz1);
                D_800F2458.vertexSxy[vertexIndex] = sxy0;
                D_800F2458.vertexSxy[vertexIndex + 1] = sxy1;
                D_800F2458.vertexSz[vertexIndex] = sz0;
                D_800F2458.vertexSz[vertexIndex + 1] = sz1;
                visibleMask |= sz0 | sz1;
                verts += 2;
                vertexIndex += 2;
            } else {
                u_long sxy0;
                u_long sz0;

                gte_ldv0(&verts[0]);
                gte_rtps2();
                gte_stsxy(&sxy0);
                gte_stsz(&sz0);
                D_800F2458.vertexSxy[vertexIndex] = sxy0;
                D_800F2458.vertexSz[vertexIndex] = sz0;
                visibleMask |= sz0;
                ++verts;
                ++vertexIndex;
            }

            if (vertexIndex >= endVertex) {
                break;
            }
        }

        ++groups;
    } while (--groupCount != 0);

    return visibleMask;
}

void func_800B3CF0(
    D_800F2458_t* vertices, void* entity, CVECTOR* color, D_800F4538_unk68* model)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    EntityBase* base = entity;
    u_short tpage = scratch->tpage;
    u_short clut = scratch->clut;
    u_char* nextPrim = VS_SCRATCH->nextPrim;
    u_long* ot = (u_long*)VS_SCRATCH->depthOt - 1;
    u_char* poly = model->polyOffset;
    CVECTOR shade = *color;

    if (base->nTriangles != 0) {
        nextPrim = renderFlatTriBatch(vertices, &poly, base->nTriangles, nextPrim, ot,
            primPolyFT3, shade, clut, tpage);
    }

    if (base->nQuads != 0) {
        nextPrim = renderFlatQuadBatch(
            vertices, &poly, base->nQuads, nextPrim, ot, primPolyFT4, shade, clut, tpage);
    }

    ot -= 4;

    if (base->nOther != 0) {
        nextPrim = renderFlatOtherBatch(
            vertices, &poly, base->nOther, nextPrim, ot, shade, clut, tpage, 0, 0);
    }

    VS_SCRATCH->nextPrim = nextPrim;
}

void func_800B4594(
    D_800F2458_t* vertices, void* entity, UNUSED CVECTOR* color, D_800F4538_unk68* model)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    EntityBase* base = entity;
    u_short tpage = scratch->tpage;
    u_short clut = scratch->clut;
    u_char* nextPrim = VS_SCRATCH->nextPrim;
    u_long* ot = (u_long*)VS_SCRATCH->depthOt - 1;
    u_char* poly = model->polyOffset;
    CVECTOR unusedColor;

    unusedColor.r = 0;
    unusedColor.g = 0;
    unusedColor.b = 0;
    unusedColor.cd = 0;

    if (base->nTriangles != 0) {
        nextPrim = renderGouraudTriBatch(
            vertices, &poly, base->nTriangles, nextPrim, ot, unusedColor, clut, tpage, 0);
    }

    if (base->nQuads != 0) {
        nextPrim = renderGouraudQuadBatch(
            vertices, &poly, base->nQuads, nextPrim, ot, unusedColor, clut, tpage, 0);
    }

    ot -= 4;

    if (base->nOther != 0) {
        nextPrim = renderGouraudOtherBatch(
            vertices, &poly, base->nOther, nextPrim, ot, unusedColor, clut, tpage, 0, 0);
    }

    VS_SCRATCH->nextPrim = nextPrim;
}

void func_800B4B14(D_800F4538_t* actor)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    int groundY = func_800A6EE8(&actor->unk0.position, 0, 0, 3);
    int radius = actor->shadowRadius;
    int size;
    u_int baseScale;
    SVECTOR rotation;
    MATRIX slopeMatrix;
    MATRIX shadowMatrix;
    VECTOR scale;
    SVECTOR center;
    VECTOR trans;
    u_long sxy[SHADOW_VERTEX_COUNT];
    u_long sz[SHADOW_VERTEX_COUNT];
    u_int light;
    int shade;
    u_char half;
    CVECTOR color0;
    CVECTOR color1;
    u_char* nextPrim = VS_SCRATCH->nextPrim;
    u_long* ot = VS_SCRATCH->depthOt;
    int i;

    if (actor->unk0.position.vy > groundY) {
        groundY = actor->unk0.position.vy;
    }

    size = ((scratch->offset.vy - groundY) >> 3) + radius;

    if (size < 20) {
        size = 20;
    }

    baseScale = size * 128;

    if (((signed char)D_800F49F4 <= 0)
        && (getShadowTiltAngle(
                &actor->unk0.position, groundY, radius, radius, 0, &rotation.vz)
            != 0)
        && (getShadowTiltAngle(
                &actor->unk0.position, groundY, radius, 0, -radius, &rotation.vx)
            != 0)) {
        rotation.vy = 0;
        rotation.pad = 0;
        RotMatrixYXZ_gte(&rotation, &slopeMatrix);
    } else {
        memset(slopeMatrix.m, 0, sizeof slopeMatrix.m);
        slopeMatrix.m[0][0] = ONE;
        slopeMatrix.m[1][1] = ONE;
        slopeMatrix.m[2][2] = ONE;
    }

    func_800B196C(&VS_SCRATCH->viewMatrix, &slopeMatrix);
    setVector(&rotation, actor->unk0.unk24,
        actor->unk0.facing + (short)actor->unk1864.unk8, actor->unk0.unk28);
    rotation.pad = actor->unk0.unk2A;
    RotMatrixYXZ_gte(&rotation, &shadowMatrix);
    func_800B196C(&slopeMatrix, &shadowMatrix);
    computeShadowScale(actor, baseScale, &scale);
    func_800B396C(&shadowMatrix, &scale);

    gte_SetRotMatrix(&VS_SCRATCH->viewMatrix);
    gte_SetTransMatrix(&VS_SCRATCH->viewMatrix);
    setVector(&center, scratch->offset.vx, groundY, scratch->offset.vz);
    gte_ldv0(&center);
    gte_rtv0tr2();
    gte_stlvnl(&trans);

    gte_SetRotMatrix(&shadowMatrix);
    gte_SetTransVector(&trans);

    for (i = 0; i < SHADOW_VERTEX_COUNT; i += 3) {
        SVECTOR v0;
        SVECTOR v1;
        SVECTOR v2;

        setVector(&v0, D_800E9A68[i].x, 0, D_800E9A68[i].z);
        setVector(&v1, D_800E9A68[i + 1].x, 0, D_800E9A68[i + 1].z);
        setVector(&v2, D_800E9A68[i + 2].x, 0, D_800E9A68[i + 2].z);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt2();
        gte_stsxy3(&sxy[i], &sxy[i + 1], &sxy[i + 2]);
        gte_stsz3(&sz[i], &sz[i + 1], &sz[i + 2]);
    }

    // The original shifts unk1864.unk0 right by 16 without masking off the top byte.
    light = actor->unk1864.unk0;
    shade = ((((light & 0xFF) + (((light >> 8) & 0xFF) * 2) + (light >> 16)) >> 2) + 64)
          - (actor->unk6F2 * 4);

    if (shade <= 0) {
        shade = 0;
    } else if (shade >= 255) {
        shade = 255;
    }

    color0.r = shade;
    color0.g = shade;
    color0.b = shade;
    color0.cd = SHADOW_POLY_CODE;
    half = shade >> 1;
    color1.r = half;
    color1.g = half;
    color1.b = half;
    color1.cd = 0;

    setVector(&actor->unk6FC, sxy[0], sxy[0] >> 16, sz[0]);
    actor->unk6FC.pad = sz[0] >> 16;

    for (i = 0; i < SHADOW_TRI_COUNT; ++i) {
        u_int i0 = D_800E9AD4[i].v0 >> 2;
        u_int i1 = D_800E9AD4[i].v1 >> 2;
        u_int i2 = D_800E9AD4[i].v2 >> 2;
        u_long sxy0 = sxy[i0];
        u_long sxy1 = sxy[i1];
        u_long sxy2 = sxy[i2];
        int minZ = sz[i0];
        int z1 = sz[i1];
        int z2 = sz[i2];

        if (minZ >= z1) {
            minZ = z1;
        }

        if (minZ >= z2) {
            minZ = z2;
        }

        if (NormalClip(sxy0, sxy1, sxy2) <= 0) {
            u_int otz = ((minZ >> 2) & 0x3FFFFFFF) - 2;

            if (otz < MAX_OTZ) {
                ShadowPrim* prim = (ShadowPrim*)nextPrim;

                prim->tag = vs_getTag(prim->body, ot[otz]);
                prim->body.tpage =
                    _get_mode(1, 1, getTPage(clut4Bit, semiTransparencySubtract, 0, 0));
                setRGB0(&prim->body, color0.r, color0.g, color0.b);
                prim->body.code = color0.cd;
                setRGB1(&prim->body, color1.r, color1.g, color1.b);
                prim->body.pad1 = color1.cd;
                setRGB2(&prim->body, color1.r, color1.g, color1.b);
                prim->body.pad2 = color1.cd;
                setXY3(&prim->body, sxy0, sxy0 >> 16, sxy1, sxy1 >> 16, sxy2, sxy2 >> 16);
                setaddr(&ot[otz], prim);
                nextPrim += sizeof(ShadowPrim);
            }
        }

        if (i == 7) {
            color0 = color1;
            color0.cd = SHADOW_POLY_CODE;
            color1.r = 0;
            color1.g = 0;
            color1.b = 0;
            color1.cd = 0;
        } else if (i == 15) {
            color1 = color0;
            color0.r = 0;
            color0.g = 0;
            color0.b = 0;
            color0.cd = SHADOW_POLY_CODE;
        }
    }

    VS_SCRATCH->nextPrim = nextPrim;
}

void func_800B516C(
    D_800F2458_t* vertices, void* entity, CVECTOR* color, D_800F4538_unk68* model)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    EntityBase* base = entity;
    u_short tpage = scratch->tpage;
    u_short baseClut = scratch->clut;
    u_char* nextPrim = VS_SCRATCH->nextPrim;
    u_long* ot = (u_long*)VS_SCRATCH->depthOt - 1;
    u_char* poly = model->polyOffset;
    u_short* counts = (u_short*)model->unk0;
    u_char overlayMask = base->unk64.unk0;
    u_short blendBits = getBlendBits(base->unk9_0);
    CVECTOR shade = *color;
    int step;

    if (base->nTriangles != 0) {
        u_short sum = 0;
        u_char code = (blendBits != 0) ? (primPolyFT3 | primSemiTrans) : primPolyFT3;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 1, base->nTriangles, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                nextPrim = renderFlatTriBatch(vertices, &poly, groupCount, nextPrim, ot,
                    code, shade, clut, tpage | blendBits);
            }
        }
    } else {
        counts += 8;
    }

    if (base->nQuads != 0) {
        u_short sum = 0;
        u_char code = (blendBits != 0) ? (primPolyFT4 | primSemiTrans) : primPolyFT4;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 1, base->nQuads, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                nextPrim = renderFlatQuadBatch(vertices, &poly, groupCount, nextPrim, ot,
                    code, shade, clut, tpage | blendBits);
            }
        }
    } else {
        counts += 8;
    }

    ot -= 4;

    if (base->nOther != 0) {
        u_short sum = 0;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 0, base->nOther, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                // Potential bug in the original, needs investigating.
                // Each nOther polygon checks otz < 1984 before adding its depth offset.
                nextPrim = renderFlatOtherBatch(vertices, &poly, groupCount, nextPrim, ot,
                    shade, clut, tpage, blendBits, 1);
            }
        }
    }

    VS_SCRATCH->nextPrim = nextPrim;
}

void func_800B5C30(
    D_800F2458_t* vertices, void* entity, CVECTOR* color, D_800F4538_unk68* model)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    EntityBase* base = entity;
    u_short tpage = scratch->tpage;
    u_short baseClut = scratch->clut;
    u_char* nextPrim = VS_SCRATCH->nextPrim;
    u_long* ot = (u_long*)VS_SCRATCH->depthOt - 1;
    u_char* poly = model->polyOffset;
    u_short* counts = (u_short*)model->unk0;
    u_char overlayMask = base->unk64.unk0;
    u_short blendBits = getBlendBits(base->unk9_0);
    CVECTOR shade = *color;
    int step;

    // Potential bug in the original, needs investigating.
    // Skipping the triangle or quad pass when its count is zero does not advance counts
    // by 8 entries, so later passes read an earlier section's overlay counts.
    if (base->nTriangles != 0) {
        u_short sum = 0;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 1, base->nTriangles, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                nextPrim = renderGouraudTriBatch(vertices, &poly, groupCount, nextPrim,
                    ot, shade, clut, tpage, blendBits);
            }
        }
    }

    if (base->nQuads != 0) {
        u_short sum = 0;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 1, base->nQuads, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                nextPrim = renderGouraudQuadBatch(vertices, &poly, groupCount, nextPrim,
                    ot, shade, clut, tpage, blendBits);
            }
        }
    }

    ot -= 4;

    if (base->nOther != 0) {
        u_short sum = 0;

        for (step = 8; step >= 0; --step) {
            u_short clut;
            int groupCount = getOverlayBatch(
                &counts, step, 0, base->nOther, &sum, overlayMask, baseClut, &clut);

            if (groupCount != 0) {
                // Potential bug in the original, needs investigating.
                // Each nOther polygon checks otz < 1984 before adding its depth offset
                // and ignores the per-polygon semi-transparency and blend flag bits.
                nextPrim = renderGouraudOtherBatch(vertices, &poly, groupCount, nextPrim,
                    ot, shade, clut, tpage, blendBits, 1);
            }
        }
    }

    VS_SCRATCH->nextPrim = nextPrim;
}

void func_800B63AC(int actorId, int* target, int speed, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];

    if (actor->unk0.unkA_6 != 0) {
        actor->unk0.unkA_5 = 0;
        actor->unk0.unkA_6 = 1;
        func_800A208C(actor, (vs_TilePosition*)target, speed, facing);
        return;
    }

    if (actor->unk0.unkA_5 != 0) {
        actor->unk0.unkA_5 = 1;
        actor->unk0.unkA_6 = 1;
        vs_battle_setActorAnimation(actorId, 31, 0, 8);
        func_800A208C(actor, (vs_TilePosition*)target, speed, facing);
        return;
    }

    actor->unk5B0_0 = 1;
    func_800A208C(actor, (vs_TilePosition*)target, speed, facing);
}

void func_800B6404(int actorId, int* target, int speed, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];

    actor->unk0.unkA_5 = 0;
    actor->unk0.unkA_6 = 1;
    func_800A208C(actor, (vs_TilePosition*)target, speed, facing);
}

void func_800B6438(int actorId, int* target, int speed, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];

    actor->unk0.unkA_5 = 1;
    actor->unk0.unkA_6 = 1;
    vs_battle_setActorAnimation(actorId, 31, 0, 8);
    func_800A208C(actor, (vs_TilePosition*)target, speed, facing);
}

void func_800B64A8(int actorId, int direction, int speed)
{
    func_800B64CC(actorId, direction, speed, direction);
    D_800F4538[actorId]->unk1848.unk0 = 0;
}

void func_800B64CC(int actorId, int direction, int speed, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];
    u_int rawDirection = direction;

    actor->unk1848.unk4 = direction;
    // The original ORs direction into facing << 16 without masking, so its upper
    // 16 bits bleed into unk6 when direction is negative or exceeds 0xFFFF.
    actor->unk1848.unk6 = facing | (rawDirection >> 16);
    actor->unk1848.unk8 = speed;
    setMotionMode(actor, 1);
}

void func_800B6500(int actorId, SVECTOR* offset)
{
    D_800F4538_t* actor = D_800F4538[actorId];

    actor->unk1848.unk10 = *offset;
    setMotionMode(actor, 2);
}

void func_800B6530(int actorId, SVECTOR* offset, int facing)
{
    // The original shares the body of func_800B653C with speed left equal to facing.
    setActorOffsetMove(actorId, offset, facing, facing, 4);
}

void func_800B653C(int actorId, SVECTOR* offset, int speed, int facing)
{
    setActorOffsetMove(actorId, offset, speed, facing, 3);
}

void func_800B6580(int actorId, int* target, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];
    u_char childId;

    if (actor->unk0.unkB_0 != 0) {
        return;
    }

    childId = actor->unk17FD;
    actor->unk0.unk1A = 0;
    memcpy(&actor->unk5EC.tile, target, sizeof actor->unk5EC.tile);
    actor->unk5EC.vec.vz = 0;
    actor->unk5EC.vec.pad = facing;
    actor->unk0.unkB_0 = 1;
    // Potential bug in the original, needs investigating.
    // The original masks byte 0xB to its low nibble before storing 1 back,
    // clearing unkB_4 and unkB_7 instead of preserving them.
    actor->unk0.unkB_4 = 0;
    actor->unk0.unkB_7 = 0;

    if (childId >= 2) {
        func_800B6580(childId, target, facing);
    }
}

void func_800B65E8(int actorId, int* target, int facing)
{
    setActorTargetVec(actorId, target, facing, 1);
}

void func_800B65F4(int actorId, int* target, int facing)
{
    setActorTargetVec(actorId, target, facing, 4);
}

void func_800B6634(int actorId, int facing)
{
    D_800F4538_t* actor = D_800F4538[actorId];
    int speed = (actor->unk63C < 128) ? 32 : 128;

    turnActorToFacing(actorId, facing, speed);
    func_800A249C(actorId, facing);
}

void func_800B668C(int actorId, short facing, int arg2)
{
    func_800AA8D0(actorId, facing, arg2);
    func_800A249C(actorId, facing);
}

#endif

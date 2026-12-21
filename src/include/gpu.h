#pragma once
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

enum vs_texMode { clut4Bit = 0, clut8Bit = 1, direct16Bit = 2 };

enum vs_semiTransparencyRate {
    semiTransparencyHalf = 0,
    semiTransparencyFull = 1,
    semiTransparencySubtract = 2,
    semiTransparencyQuarterFront = 3
};

enum vs_dithering { ditheringOff = 0, ditheringOn = 1 };

enum vs_primTerminator {
    primAddrNull = 0,
    primAddrEnd = 0xFFFFFF,
    primPolylineEnd = 0x55555555
};

enum vs_primType {
    primShadeTex = 1,
    primSemiTrans = 2,
    primRectFill = 0x02,
    primPolyFT3 = 0x24,
    primPolyFT4 = 0x2C,
    primPolyFT4ShadeTex = primPolyFT4 | primShadeTex,
    primPolyFT4SemiTrans = primPolyFT4 | primSemiTrans,
    primPolyGT3 = 0x34,
    primPolyGT3SemiTrans = primPolyGT3 | primSemiTrans,
    primPolyG4 = 0x38,
    primPolyG4SemiTrans = primPolyG4 | primSemiTrans,
    primPolyGT4 = 0x3C,
    primPolyGT4SemiTrans = primPolyGT4 | primSemiTrans,
    primLineF2 = 0x40,
    primLineF2SemiTrans = primLineF2 | primSemiTrans,
    primLineF3 = 0x48,
    primLineG2 = 0x50,
    primLineG2SemiTrans = primLineG2 | primSemiTrans,
    primTile = 0x60,
    primTileSemiTrans = primTile | primSemiTrans,
    primSprt = 0x64,
    primSprtSemtTrans = primSprt | primSemiTrans,
    primMask = 0xE6
};

typedef struct {
    u_long tpage;
    u_long r0g0b0code;
    u_long x0y0;
    u_long wh;
} VS_TILE_TPAGE;

typedef struct {
    u_long r0g0b0code;
    u_long x0y0;
    u_long wh;
} VS_TILE;

typedef struct {
    u_long tpage;
    u_long r0g0b0code;
    u_long x0y0;
    u_long u0v0clut;
    u_long wh;
} VS_SPRT;

typedef struct {
    u_long tpage;
    u_long r0g0b0code;
    u_long x0y0;
    u_long r1g1b1;
    u_long x1y1;
    u_long r2g2b2;
    u_long x2y2;
    u_long r3g3b3;
    u_long x3y3;
} VS_POLY_G4_TPAGE;

typedef struct {
    u_long r0g0b0code;
    u_long x0y0;
    u_long r1g1b1;
    u_long x1y1;
    u_long r2g2b2;
    u_long x2y2;
    u_long r3g3b3;
    u_long x3y3;
} VS_POLY_G4;

typedef struct {
    u_long r0g0b0code;
    u_long x0y0;
    u_long u0v0clut;
    u_long x1y1;
    u_long u1v1tpage;
    u_long x2y2;
    u_long u2v2;
    u_long x3y3;
    u_long u3v3;
} VS_POLY_FT4;

#define vs_getXY(x, y) (((y) << 16) | ((x) & 0xFFFF))
#define vs_getXY_2(x, y) (((x) & 0xFFFF) | ((y) << 16))
#define vs_getWH(w, h) vs_getXY((w), (h))
#define vs_getTag(type, addr) (((sizeof(type) / 4) << 24) | ((addr) & 0xFFFFFF))
#define vs_getTagAddr(prim) ((((u_long)(prim)) << 8) >> 8)
#define vs_getTpage(x, y, tp, abr, dtd)                                                  \
    ((0xE1 << 24) | (((dtd) & 1) << 9) | getTPage((tp), (abr), (x), (y)))
#define vs_getTpageRaw(tpageVal) ((0xE1 << 24) | ((tpageVal) & 0xFFFF))
#define vs_getTexWindow(x, y, w, h)                                                      \
    ((0xE2 << 24) | ((((y) & 0xFF) >> 3) << 15) | ((((x) & 0xFF) >> 3) << 10)            \
        | (((~((h) - 1) & 0xFF) >> 3) << 5) | ((~((w) - 1) & 0xFF) >> 3))
#define vs_getRGB(r, g, b) vs_getRGB0(0, (r), (g), (b))
#define vs_getRGB0(code, r, g, b)                                                        \
    (((code) << 24) | (((b) & 0xFF) << 16) | (((g) & 0xFF) << 8) | ((r) & 0xFF))
#define vs_getRGB0Raw(code, rgb0) (((code) << 24) | (rgb0))
#define vs_getRGB5551(r, g, b, a)                                                        \
    (((r) & 0x1F) | (((g) & 0x1F) << 5) | (((b) & 0x1F) << 10) | (((a) & 0x1) << 15))
#define vs_getRGB888(r, g, b) (((r) & 0xFF) | (((g) & 0xFF) << 8) | (((b) & 0xFF) << 16))
#define vs_getUV0Clut(u, v, x, y) (((u) | ((v) << 8)) | (getClut((x), (y)) << 16))
#define vs_getUV1Tpage(u, v, x, y, tp, abr)                                              \
    (((u) | ((v) << 8)) | (getTPage((tp), (abr), (x), (y)) << 16))
#define vs_getUV(u, v) ((u) | ((v) << 8))

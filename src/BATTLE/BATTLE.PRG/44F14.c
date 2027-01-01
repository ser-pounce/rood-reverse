#include "common.h"
#include "mpdPrivate.h"
#include "44F14Private.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "40564Private.h"
#include "4B16C.h"
#include "48C7C.h"
#include "49268Private.h"
#include "4DEA8Private.h"
#include "5BF94Private.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "battleUnk.h"
#include "gpu.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/sound.h"
#include "scratch.h"
#include "vs_inline_c.h"
#include <rand.h>
#include <abs.h>
#include <inline_c.h>

typedef struct {
    u_char unk0[8];
    int first;
    int last;
    u_char** data;
} D_1F8003EC_t;

void func_800AE46C(u_char*);
void func_800AE474(u_char*);
static void alignBoneRotations(SVECTOR*, SVECTOR*, int);
static void advanceAnimationTrack(int, SVECTOR*, int);
int func_800B101C(Cube*);

extern MATRIX D_800F4910;

#define MODEL_OFFSET(type, member) \
    ((void*)((int)&((type*)0)->member - sizeof(ModelBlobHeader)))

u_char D_800E919C[] = { 0, 0, 1, 2, 1, 2, 2, 0 };
static u_char D_800E91A4[] = { 13, 13, 14, 13, 14, 13, 13, 0 };
signed char D_800E91AC[] = { 0x00, 0x03, 0xF2, 0xAC, 0xE6, 0xF4, 0xFD, 0x01, 0x05, 0x05,
    0x03, 0xFF, 0xFE, 0xFE, 0xFF, 0x00 };
static signed char D_800E91BC[] = { 0x00, 0x00, 0x00, 0x1C, 0x1C, 0xEC, 0xD8, 0xE7, 0x0D,
    0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static signed char D_800E91CC[] = { 0x00, 0x00, 0x00, 0x05, 0x01, 0xF0, 0xEC, 0xF6, 0x14,
    0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static signed char D_800E91DC[] = { 0x00, 0x00, 0x00, 0x09, 0x0F, 0x09, 0xFB, 0xF5, 0xF4,
    0xFB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static signed char D_800E91EC[] = { 0x00, 0x06, 0xF6, 0x04 };
static signed char D_800E91F0[] = { 0x00, 0x03, 0x02, 0xFD, 0xFC, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00 };
static signed char D_800E91FC[] = { 0x00, 0xE2, 0xE3, 0x2A, 0x2A, 0xE7, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00 };
static signed char D_800E9208[] = { 0x00, 0xFC, 0xFB, 0xFE, 0xFF, 0x01, 0x00, 0x00, 0xFF,
    0x00, 0x00, 0x00, 0x01, 0x00, 0x0B, 0x00 };
static signed char D_800E9218[] = { 0x00, 0xF9, 0xF5, 0xF3, 0xF3, 0xF4, 0xF8, 0xFA, 0xFB,
    0xFA, 0xF9, 0xF7, 0xF7, 0xF6, 0xF4, 0x00 };
static u_char D_800E9228[] = { 0x00, 0x50, 0x5F, 0x63, 0x60, 0x52, 0x3C, 0x2C, 0x29, 0x2C,
    0x31, 0x3C, 0x48, 0x5B, 0x6F, 0x00 };
static signed char D_800E9238[] = { 0x00, 0xF4, 0x18, 0xFC, 0x03, 0xFD, 0x05, 0x00, 0x08,
    0x0B, 0x00, 0x0C, 0x00, 0x01, 0x00, 0x00 };
static signed char D_800E9248[] = { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x4C,
    0x49, 0x43, 0x40, 0x32, 0x23, 0xFA, 0x00 };
static signed char D_800E9258[] = { 0x40, 0x4C, 0x33, 0x32, 0x32, 0x30, 0x2F, 0x2E, 0x27,
    0x1C, 0x0F, 0x09, 0x0D, 0x10, 0x00, 0x00 };
static signed char D_800E9268[] = { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x56, 0x1D, 0x00, 0x00 };
u_char D_800E9278[] = { 0x0D, 0x0E, 0x0F, 0x10, 0x10, 0x12, 0x11, 0x12, 0x14, 0x14, 0x13,
    0x0D, 0x12, 0x0E, 0x10, 0x14, 0x14, 0x14, 0x14, 0x0D, 0x0E, 0x0D, 0x0E, 0x0E, 0x0D,
    0x0E, 0x0F, 0x12, 0x0F, 0x0E, 0x0D, 0x0D };
static u_char D_800E9298[] = { 0x01, 0x01, 0x01, 0x01, 0x02, 0x03, 0x02, 0x02, 0x03, 0x02,
    0x02, 0x01, 0x02, 0x01, 0x02, 0x02, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x03, 0x01,
    0x01, 0x01, 0x02, 0x02, 0x02, 0x01, 0x05, 0x05, 0x01, 0x01, 0x01, 0x01, 0x03, 0x03,
    0x03, 0x05, 0x04, 0x05, 0x05, 0x00, 0x04, 0x00, 0x00, 0x03, 0x03, 0x03, 0x05, 0x04,
    0x04, 0x06, 0x04, 0x02, 0x02, 0x02, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x01, 0x00,
    0x00, 0x00 };
static u_char D_800E92DC[] = { 0x5A, 0x58, 0x59, 0x59, 0x5A, 0x5A, 0x5A, 0x5A, 0x58, 0x56,
    0x5A, 0x5A };
u_char D_800E92E8[] = { 0x2C, 0x30, 0x35, 0x00, 0x23, 0x20, 0x5C, 0x00 };
u_char D_800E92F0[] = { 0x31, 0x31, 0x36, 0x00, 0x24, 0x21, 0x5C, 0x00 };
u_char D_800E92F8[] = { 0x2D, 0x32, 0x37, 0x00, 0x26, 0x22, 0x5C, 0x00 };
u_char D_800E9300[] = { 0x2E, 0x33, 0x38, 0x00, 0x1F, 0x24, 0x5D, 0x00 };
static int D_800E9308 = 0;

// Cube data
D_800E930C_t D_800E930C = { .header = { .counts = { .nBones = 2,
                                            .nVertexGroups = 1,
                                            .nTriangles = 0,
                                            .nQuads = 0,
                                            .nOther = 26 },
                                .polyCount = 26,
                                .size = sizeof(D_800E930C_t) - sizeof(ModelBlobHeader) },
    .model = { .akaoOffset = (void*)(sizeof(D_800E930C_t) - sizeof(ModelBlobHeader)),
        .groupOffset = MODEL_OFFSET(D_800E930C_t, groups),
        .vertexOffset = MODEL_OFFSET(D_800E930C_t, vertices),
        .polyOffset = MODEL_OFFSET(D_800E930C_t, triangles) },
    .skeleton = { { .parent = 0x2F, .unk5 = 0xFF, .unk6 = 0x10, .unk7 = 0x01 },
        { .length = -137 } },
    .groups = { { .boneIndex = 1, .endVertex = 24 } },
    .vertices = { { -132, 88, -88 }, { -132, -88, -88 }, { -132, 88, 88 },
        { -132, -88, 88 }, { -88, 88, -132 }, { -88, -88, 132 }, { -88, -88, -132 },
        { -88, 88, 132 }, { -88, -132, -88 }, { -88, 132, 88 }, { -88, -132, 88 },
        { -88, 132, -88 }, { 88, 88, -132 }, { 88, -88, 132 }, { 88, -88, -132 },
        { 88, 88, 132 }, { 88, -132, -88 }, { 88, 132, 88 }, { 88, -132, 88 },
        { 88, 132, -88 }, { 132, 88, -88 }, { 132, -88, -88 }, { 132, 88, 88 },
        { 132, -88, 88 } },
    .triangles = { { 0x10, 0x2C, 0x00, 0x1701, { 0x75, 0x78, 0x80, primPolyGT3 },
                       { 0x3E, 0x43, 0x4C, sizeof(GouraudTri) },
                       { 0x29, 0x27, 0x24, 0x08 }, 0x1708, 0x1E08 },
        { 0x20, 0x18, 0x04, 0x801, { 0x69, 0x69, 0x69, primPolyGT3 },
            { 0x87, 0x86, 0x86, sizeof(GouraudTri) }, { 0x40, 0x3E, 0x37, 0x08 }, 0x0108,
            0x0808 },
        { 0x14, 0x28, 0x0C, 0x81F, { 0x67, 0x6C, 0x75, primPolyGT3 },
            { 0x4F, 0x53, 0x59, sizeof(GouraudTri) }, { 0x45, 0x45, 0x45, 0x08 }, 0x0818,
            0x0118 },
        { 0x24, 0x1C, 0x08, 0x171F, { 0x56, 0x54, 0x53, primPolyGT3 },
            { 0x57, 0x53, 0x4F, sizeof(GouraudTri) }, { 0x5B, 0x57, 0x55, 0x08 }, 0x1E18,
            0x1718 },
        { 0x54, 0x38, 0x40, 0x118, { 0x58, 0x58, 0x58, primPolyGT3 },
            { 0x8C, 0x87, 0x77, sizeof(GouraudTri) }, { 0x68, 0x68, 0x68, 0x08 }, 0x081F,
            0x0818 },
        { 0x30, 0x50, 0x4C, 0x1E18, { 0x50, 0x54, 0x5B, primPolyGT3 },
            { 0x35, 0x36, 0x40, sizeof(GouraudTri) }, { 0x43, 0x45, 0x52, 0x08 }, 0x1718,
            0x171F },
        { 0x44, 0x58, 0x3C, 0x1708, { 0x4D, 0x4D, 0x4D, primPolyGT3 },
            { 0x34, 0x36, 0x40, sizeof(GouraudTri) }, { 0x5C, 0x59, 0x54, 0x08 }, 0x1E08,
            0x1701 },
        { 0x34, 0x5C, 0x48, 0x108, { 0x91, 0x94, 0x93, primPolyGT3 },
            { 0x27, 0x29, 0x1D, sizeof(GouraudTri) }, { 0x63, 0x63, 0x63, 0x08 }, 0x0808,
            0x0801 } },
    .quads = { { 0x2C, 0x24, 0x00, 0x08, { 0x44, 0x48, 0x52, primPolyGT4 },
                   { 0x5C, 0x5C, 0x5C, sizeof(GouraudQuad) }, { 0x29, 0x27, 0x24, 0x08 },
                   { 0x3B, 0x38, 0x33, 0x00 }, 0x1E2F, 0x1E1F, 0x172F, 0x171F },
        { 0x04, 0x00, 0x0C, 0x08, { 0x3D, 0x3B, 0x35, primPolyGT4 },
            { 0x29, 0x27, 0x24, sizeof(GouraudQuad) }, { 0x2B, 0x2B, 0x2B, 0x0C },
            { 0x3B, 0x38, 0x33, 0x00 }, 0x082F, 0x172F, 0x081F, 0x171F },
        { 0x10, 0x00, 0x18, 0x04, { 0x75, 0x78, 0x80, primPolyGT4 },
            { 0x3D, 0x3A, 0x36, sizeof(GouraudQuad) }, { 0x85, 0x83, 0x82, 0x08 },
            { 0x40, 0x3E, 0x37, 0x00 }, 0x1708, 0x1701, 0x0808, 0x0801 },
        { 0x20, 0x04, 0x28, 0x0C, { 0x5C, 0x5C, 0x5C, primPolyGT4 },
            { 0x40, 0x3E, 0x37, sizeof(GouraudQuad) }, { 0x67, 0x6C, 0x75, 0x08 },
            { 0x33, 0x33, 0x33, 0x00 }, 0x012F, 0x082F, 0x011F, 0x081F },
        { 0x0C, 0x08, 0x14, 0x1C, { 0x3B, 0x3B, 0x3B, primPolyGT4 },
            { 0x42, 0x3F, 0x3A, sizeof(GouraudQuad) }, { 0x78, 0x74, 0x6F, 0x08 },
            { 0x5E, 0x5E, 0x5E, 0x00 }, 0x081F, 0x171F, 0x0818, 0x1718 },
        { 0x48, 0x40, 0x28, 0x20, { 0x59, 0x59, 0x59, primPolyGT4 },
            { 0x61, 0x5B, 0x50, sizeof(GouraudQuad) }, { 0x5A, 0x5E, 0x66, 0x0C },
            { 0x53, 0x53, 0x53, 0x00 }, 0x0808, 0x0818, 0x1708, 0x1718 },
        { 0x2C, 0x4C, 0x24, 0x44, { 0x37, 0x3B, 0x43, primPolyGT4 },
            { 0x5C, 0x59, 0x4F, sizeof(GouraudQuad) }, { 0x4D, 0x4D, 0x4D, 0x0C },
            { 0x4D, 0x4D, 0x4D, 0x00 }, 0x0818, 0x1718, 0x0808, 0x1708 },
        { 0x38, 0x30, 0x18, 0x10, { 0x7A, 0x7B, 0x7D, primPolyGT4 },
            { 0x5D, 0x62, 0x6B, sizeof(GouraudQuad) }, { 0x80, 0x7E, 0x7D, 0x0C },
            { 0x6E, 0x71, 0x78, 0x00 }, 0x0818, 0x1718, 0x0808, 0x1708 },
        { 0x14, 0x1C, 0x34, 0x3C, { 0x7A, 0x76, 0x72, primPolyGT4 },
            { 0x5E, 0x5E, 0x5E, sizeof(GouraudQuad) }, { 0x75, 0x78, 0x77, 0x0C },
            { 0x63, 0x60, 0x5B, 0x00 }, 0x0818, 0x1718, 0x0808, 0x1708 },
        { 0x18, 0x20, 0x38, 0x40, { 0x87, 0x86, 0x86, primPolyGT4 },
            { 0x87, 0x86, 0x86, sizeof(GouraudQuad) }, { 0x9C, 0x96, 0x84, 0x08 },
            { 0x66, 0x60, 0x55, 0x00 }, 0x0808, 0x0108, 0x0818, 0x0118 },
        { 0x34, 0x48, 0x14, 0x28, { 0x90, 0x94, 0x8F, primPolyGT4 },
            { 0x5E, 0x5E, 0x5E, sizeof(GouraudQuad) }, { 0x87, 0x83, 0x7E, 0x08 },
            { 0x5E, 0x63, 0x6B, 0x00 }, 0x0808, 0x0108, 0x0818, 0x0118 },
        { 0x3C, 0x1C, 0x44, 0x24, { 0x57, 0x57, 0x57, primPolyGT4 },
            { 0x61, 0x5E, 0x53, sizeof(GouraudQuad) }, { 0x57, 0x57, 0x57, 0x08 },
            { 0x5C, 0x5C, 0x5C, 0x00 }, 0x1708, 0x1718, 0x1E08, 0x1E18 },
        { 0x2C, 0x10, 0x4C, 0x30, { 0x3E, 0x43, 0x4C, primPolyGT4 },
            { 0x75, 0x78, 0x80, sizeof(GouraudQuad) }, { 0x41, 0x45, 0x4F, 0x08 },
            { 0x64, 0x69, 0x73, 0x00 }, 0x1E08, 0x1708, 0x1E18, 0x1718 },
        { 0x4C, 0x50, 0x44, 0x58, { 0x61, 0x5E, 0x53, primPolyGT4 },
            { 0x35, 0x36, 0x40, sizeof(GouraudQuad) }, { 0x5C, 0x5C, 0x5C, 0x08 },
            { 0x3F, 0x41, 0x4D, 0x00 }, 0x1E1F, 0x171F, 0x1E2F, 0x172F },
        { 0x50, 0x30, 0x54, 0x38, { 0x33, 0x34, 0x3D, primPolyGT4 },
            { 0x64, 0x69, 0x73, sizeof(GouraudQuad) }, { 0x3E, 0x3F, 0x42, 0x08 },
            { 0x7F, 0x80, 0x82, 0x00 }, 0x171F, 0x1718, 0x081F, 0x0818 },
        { 0x40, 0x48, 0x54, 0x5C, { 0x6B, 0x64, 0x59, primPolyGT4 },
            { 0x61, 0x61, 0x61, sizeof(GouraudQuad) }, { 0x41, 0x42, 0x45, 0x08 },
            { 0x29, 0x2B, 0x1F, 0x00 }, 0x011F, 0x012F, 0x081F, 0x082F },
        { 0x5C, 0x58, 0x54, 0x50, { 0x24, 0x26, 0x27, primPolyGT4 },
            { 0x34, 0x36, 0x40, sizeof(GouraudQuad) }, { 0x37, 0x38, 0x3B, 0x0C },
            { 0x26, 0x27, 0x2E, 0x00 }, 0x082F, 0x172F, 0x081F, 0x171F },
        { 0x34, 0x3C, 0x5C, 0x58, { 0x75, 0x78, 0x77, primPolyGT4 },
            { 0x69, 0x65, 0x60, sizeof(GouraudQuad) }, { 0x24, 0x26, 0x1B, 0x08 },
            { 0x3B, 0x3D, 0x47, 0x00 }, 0x0808, 0x1708, 0x0801, 0x1701 } } };

D_800E9740_t D_800E9740 = { .header = { .counts = { .nBones = 2,
                                            .nVertexGroups = 1,
                                            .nTriangles = 0,
                                            .nQuads = 0,
                                            .nOther = 6 },
                                .polyCount = 6,
                                .size = sizeof(D_800E9740_t) - sizeof(ModelBlobHeader) },
    .model = { .akaoOffset = (void*)(sizeof(D_800E9740_t) - sizeof(ModelBlobHeader)),
        .groupOffset = MODEL_OFFSET(D_800E9740_t, groups),
        .vertexOffset = MODEL_OFFSET(D_800E9740_t, vertices),
        .polyOffset = MODEL_OFFSET(D_800E9740_t, quads) },
    .skeleton = { { .parent = 0x2F, .unk5 = 0xFF, .unk6 = 0x10, .unk7 = 0x01 },
        { .length = -137 } },
    .groups = { { .boneIndex = 1, .endVertex = 8 } },
    .vertices = { { -132, 132, -132 }, { -132, -132, 132 }, { -132, -132, -132 },
        { -132, 132, 132 }, { 132, 132, -132 }, { 132, -132, 132 }, { 132, -132, -132 },
        { 132, 132, 132 } },
    .quads = { { 0x04, 0x08, 0x0C, 0x00, { 0x45, 0x3D, 0x1F, primPolyGT4 },
                   { 0x3C, 0x40, 0x36, sizeof(GouraudQuad) }, { 0x2C, 0x2C, 0x20, 0x0C },
                   { 0x36, 0x2F, 0x1C, 0x00 }, 0x001F, 0x0000, 0x1F1F, 0x1F00 },
        { 0x00, 0x08, 0x10, 0x18, { 0x69, 0x5D, 0x48, primPolyGT4 },
            { 0x59, 0x50, 0x3C, sizeof(GouraudQuad) }, { 0x47, 0x44, 0x2E, 0x0C },
            { 0x73, 0x65, 0x4E, 0x00 }, 0x1F00, 0x0000, 0x1F1F, 0x001F },
        { 0x04, 0x14, 0x08, 0x18, { 0x52, 0x48, 0x2D, primPolyGT4 },
            { 0x75, 0x67, 0x41, sizeof(GouraudQuad) }, { 0x80, 0x70, 0x46, 0x08 },
            { 0x67, 0x61, 0x3B, 0x00 }, 0x0020, 0x1F20, 0x003F, 0x1F3F },
        { 0x04, 0x0C, 0x14, 0x1C, { 0x73, 0x6A, 0x3E, primPolyGT4 },
            { 0x54, 0x42, 0x38, sizeof(GouraudQuad) }, { 0x66, 0x5E, 0x46, 0x0C },
            { 0x52, 0x50, 0x2F, 0x00 }, 0x001F, 0x1F1F, 0x0000, 0x1F00 },
        { 0x00, 0x10, 0x0C, 0x1C, { 0x67, 0x61, 0x3B, primPolyGT4 },
            { 0x73, 0x6A, 0x41, sizeof(GouraudQuad) }, { 0x75, 0x61, 0x3A, 0x0C },
            { 0x54, 0x50, 0x37, 0x00 }, 0x0020, 0x003F, 0x1F20, 0x1F3F },
        { 0x18, 0x14, 0x10, 0x1C, { 0x47, 0x4A, 0x43, primPolyGT4 },
            { 0x37, 0x40, 0x39, sizeof(GouraudQuad) }, { 0x1F, 0x1B, 0x17, 0x0C },
            { 0x3D, 0x3B, 0x39, 0x00 }, 0x001F, 0x0000, 0x1F1F, 0x1F00 } } };

D_800E9740_t D_800E98B4 = { .header = { .counts = { .nBones = 2,
                                            .nVertexGroups = 1,
                                            .nTriangles = 0,
                                            .nQuads = 0,
                                            .nOther = 6 },
                                .polyCount = 6,
                                .size = sizeof(D_800E9740_t) - sizeof(ModelBlobHeader) },
    .model = { .akaoOffset = (void*)(sizeof(D_800E9740_t) - sizeof(ModelBlobHeader)),
        .groupOffset = MODEL_OFFSET(D_800E9740_t, groups),
        .vertexOffset = MODEL_OFFSET(D_800E9740_t, vertices),
        .polyOffset = MODEL_OFFSET(D_800E9740_t, quads) },
    .skeleton = { { .parent = 0x2F, .unk5 = 0xFF, .unk6 = 0x10, .unk7 = 0x01 },
        { .length = -137 } },
    .groups = { { .boneIndex = 1, .endVertex = 8 } },
    .vertices = { { -132, 132, -132 }, { -132, -132, 132 }, { -132, -132, -132 },
        { -132, 132, 132 }, { 132, 132, -132 }, { 132, -132, 132 }, { 132, -132, -132 },
        { 132, 132, 132 } },
    .quads = { { 0x04, 0x08, 0x0C, 0x00, { 0x44, 0x49, 0x4D, primPolyGT4 },
                   { 0x49, 0x4D, 0x44, sizeof(GouraudQuad) }, { 0x49, 0x4D, 0x44, 0x0C },
                   { 0x44, 0x49, 0x4D, 0x00 }, 0x001F, 0x0000, 0x1F1F, 0x1F00 },
        { 0x00, 0x08, 0x10, 0x18, { 0x86, 0x90, 0x96, primPolyGT4 },
            { 0x80, 0x94, 0x79, sizeof(GouraudQuad) }, { 0x80, 0x94, 0x79, 0x0C },
            { 0x86, 0x90, 0x96, 0x00 }, 0x1F00, 0x0000, 0x1F1F, 0x001F },
        { 0x04, 0x14, 0x08, 0x18, { 0xB3, 0xA2, 0x78, primPolyGT4 },
            { 0xD4, 0xD2, 0x8C, sizeof(GouraudQuad) }, { 0xA3, 0xAF, 0xB8, 0x08 },
            { 0x98, 0xB3, 0x7D, 0x00 }, 0x0020, 0x1F20, 0x003F, 0x1F3F },
        { 0x04, 0x0C, 0x14, 0x1C, { 0x80, 0x80, 0x80, primPolyGT4 },
            { 0x57, 0x6E, 0x5A, sizeof(GouraudQuad) }, { 0x57, 0x6E, 0x5A, 0x0C },
            { 0x80, 0x80, 0x80, 0x00 }, 0x001F, 0x1F1F, 0x0000, 0x1F00 },
        { 0x00, 0x10, 0x0C, 0x1C, { 0x80, 0x80, 0x80, primPolyGT4 },
            { 0x80, 0x80, 0x80, sizeof(GouraudQuad) }, { 0x80, 0x80, 0x80, 0x0C },
            { 0x80, 0x80, 0x80, 0x00 }, 0x0020, 0x003F, 0x1F20, 0x1F3F },
        { 0x18, 0x14, 0x10, 0x1C, { 0x44, 0x49, 0x4D, primPolyGT4 },
            { 0x4A, 0x4D, 0x44, sizeof(GouraudQuad) }, { 0x4A, 0x4D, 0x44, 0x0C },
            { 0x44, 0x49, 0x4D, 0x00 }, 0x001F, 0x0000, 0x1F1F, 0x1F00 } } };

static u_short D_800E9A28[][4] = { { 0x0B33, 0x1800, 0x02C8, 0x0000 },
    { 0x0CCC, 0x1333, 0x0140, 0x0000 }, { 0x0B33, 0x1800, 0x0258, 0x0000 },
    { 0x0000, 0x0000, 0x0064, 0x0000 }, { 0x004C, 0x0040, 0x0012, 0x0062 },
    { 0xFFCE, 0x0056, 0xFFA2, 0x0022 }, { 0xFFA2, 0xFFDE, 0xFFCE, 0xFFAA },
    { 0x0012, 0xFF9E, 0x004C, 0xFFC0 } };

ShadowVertex D_800E9A68[18] = { { 0, 0 }, { 50, 0 }, { 100, 0 }, { 35, 35 }, { 71, 71 },
    { 0, 50 }, { 0, 100 }, { -35, 35 }, { -71, 71 }, { -50, 0 }, { -100, 0 },
    { -35, -35 }, { -71, -71 }, { 0, -50 }, { 0, -100 }, { 35, -35 }, { 71, -71 },
    { 0, 0 } };

// Nine triangles fanned around the first vertex, never read
static UNUSED ShadowTri D_800E9AB0[9] = { { 0x00, 0x04, 0x08 }, { 0x00, 0x08, 0x0C },
    { 0x00, 0x0C, 0x10 }, { 0x00, 0x10, 0x14 }, { 0x00, 0x14, 0x18 },
    { 0x00, 0x18, 0x1C }, { 0x00, 0x1C, 0x20 }, { 0x00, 0x20, 0x24 },
    { 0x00, 0x24, 0x04 } };

ShadowTri D_800E9AD4[24] = { { 0x00, 0x04, 0x0C }, { 0x00, 0x0C, 0x14 },
    { 0x00, 0x14, 0x1C }, { 0x00, 0x1C, 0x24 }, { 0x00, 0x24, 0x2C },
    { 0x00, 0x2C, 0x34 }, { 0x00, 0x34, 0x3C }, { 0x00, 0x3C, 0x04 },
    { 0x04, 0x08, 0x10 }, { 0x0C, 0x10, 0x18 }, { 0x14, 0x18, 0x20 },
    { 0x1C, 0x20, 0x28 }, { 0x24, 0x28, 0x30 }, { 0x2C, 0x30, 0x38 },
    { 0x34, 0x38, 0x40 }, { 0x3C, 0x40, 0x08 }, { 0x10, 0x0C, 0x04 },
    { 0x18, 0x14, 0x0C }, { 0x20, 0x1C, 0x14 }, { 0x28, 0x24, 0x1C },
    { 0x30, 0x2C, 0x24 }, { 0x38, 0x34, 0x2C }, { 0x40, 0x3C, 0x34 },
    { 0x08, 0x04, 0x3C } };

int func_800AD714(vs_ShpModel* actor, D_800F4538_unkC54* state, int mode)
{
    u_char op;
    u_short* point;
    int arg;
    int sfx[2];
    int drawOp;
    short delta;
    short packed;
    vs_ShpModel* target5;
    vs_ShpModel* target7;
    vs_ShpModel* target8;
    int lo51;
    int lo52;
    int lo53a;
    int lo53b;
    int lo54;
    D_800F4538_unk1864* motion = &actor->unk1864;
    int actorSlot = actor->unk0.unkF;
    u_char* script = state->unk544;

loop:
    op = *script;

    switch (mode) {
    case 0:
        break;

    case 1:
        if (op == 44 || op == 25 || (op >= 29 && op < 47) || (op >= 16 && op < 19)
            || (op >= 51 && op < 55) || (op >= 56 && op < 58) || (op >= 32 && op < 40)) {
            break;
        }

        goto next;

    case 2:
        if (op < 36 || op >= 40) {
            goto next;
        }
        break;

    case 3:
        if (op != 2) {
            goto next;
        }

        return state->unk542;
    }

    switch (op) {
    case 14:
        startActorTrail(actorSlot, script[1]);
        break;

    case 15:
        stopActorTrails(actorSlot, script[1]);
        break;

    case 29:
        actor->unk5AC_21 = 1;
        actor->unk1802[0] = 0;
        actor->unk5AC_22 = 0;
        actor->unk1802[1] = 0x20;
        break;

    case 44:
        func_800AB358(actorSlot, script);
        break;

    case 28:
        func_800A41D0(actor, script[1]);
        break;

    case 23:
        arg = actor->animationId - 1;
    playAnimation:
        if (arg >= 100) {
            arg -= 100;
        }

        vs_battle_setActorAnimation(actorSlot, arg, 0, 0);
        goto reload;

    case 24:
        arg = actor->animationId + 1;
        goto playAnimation;

    case 19:
        arg = script[1];
        sfx[0] = 13;
        goto setAnimation;

    case 55:
        if (state->unk549 == 0) {
            state->unk549 = script[1];
        } else if (--state->unk549 == 0) {
            break;
        }

        --state->unk540;
        return 0;

    case 20:
        arg = script[1];
        sfx[0] = 1;
    setAnimation:
        vs_battle_setActorAnimation(actorSlot, sfx[0], 0, arg);
        goto reload;

    case 26:
    case 27:
        arg = 0;
        drawOp = op;
        sfx[0] = script[1];

        for (; arg < 20; ++arg) {
            vs_WepModel* weapon = vs_battle_wepModels[arg];

            if (weapon == NULL || weapon->nBones == 0 || weapon->unkD == 0
                || weapon->actorSlot != actorSlot) {
                continue;
            }

            if (drawOp == 26) {
                if (getEventState() != eventRunning && !actor->unk0.weaponDrawn) {
                    break;
                }

                weapon->unk8_4 = 1;
                weapon->unk11 = 0;
                weapon->unk12 = 0x40;
            } else {
                weapon->unk11 = 0x40;
                weapon->unk12 = 0;
            }

            weapon->unk13 = sfx[0];
        }
        break;

    case 21:
        vs_battle_setActorAnimation(actorSlot, script[1], 0, 0);
        actor->unk5AC_16 = 0;
        goto reload;

    case 22:
        arg = script[1];
        sfx[0] = script[2];
        vs_battle_setActorAnimation(actorSlot, arg, 0, sfx[0]);
        actor->unk5AC_16 = 0;
        goto reload;

    case 4:
        arg = script[1];

        if (arg == 88) {
            if (actor->unk5B1 == 0 || !actor->unk0.weaponDrawn) {
                arg = D_800E92DC[0];
            } else {
                arg = D_800E92DC[actor->unk5B1];
            }
        }

        if (actor->unk0.position.vy < 3000) {
            func_800AE6C0(actor, arg, 0);
        }
        break;

    case 5:
        arg = script[1];
        target5 = vs_battle_shpModels[actorSlot];
        sfx[1] = script[2];

        if (target5->unk17E4.mode == sfxOverrideMute) {
            sfx[0] = 0x80;
        } else {
            if (target5->unk0.unk9_0 || target5->unk0.unk9_4 || !target5->unk0.unk9_7
                || target5->unk0.unkA_0 || target5->unk0.unkA_3 || target5->unk0.unkA_5) {
                getActorScreenPoint(actorSlot, 0xFF, &target5->unk6FC, 0);
            }

            sfx[0] =
                vs_main_computeSfxPan(*(int*)&target5->unk6FC, target5->unk6FC.vz) >> 16;

            if (target5->unk17E4.pan != 0) {
                sfx[0] = target5->unk17E4.pan;
            }
        }

        if (sfx[1] != 0) {
            vs_main_playSfx(0x7E, arg, sfx[0], sfx[1]);
        }
        break;

    case 7:
        arg = script[1];
        target7 = vs_battle_shpModels[actorSlot];

        if (target7->unk17E4.mode == sfxOverrideMute) {
            sfx[0] = 0x80;
            sfx[1] = 0;
        } else {
            int value;

            if (target7->unk0.unk9_0 || target7->unk0.unk9_4 || !target7->unk0.unk9_7
                || target7->unk0.unkA_0 || target7->unk0.unkA_3 || target7->unk0.unkA_5) {
                getActorScreenPoint(actorSlot, 0xFF, &target7->unk6FC, 0);
            }

            value = vs_main_computeSfxPan(*(int*)&target7->unk6FC, target7->unk6FC.vz);
            sfx[0] = value >> 16;

            if (target7->unk17E4.pan != 0) {
                sfx[0] = target7->unk17E4.pan;
            }

            sfx[1] = value & 0xFFFF;

            if (target7->unk17E4.volume != 0) {
                sfx[1] = target7->unk17E4.volume;
            }
        }

        if (sfx[1] != 0) {
            vs_main_playSfx(0xFF000, arg, sfx[0], sfx[1]);
        }
        break;

    case 8:
        arg = script[1];
        target8 = vs_battle_shpModels[actorSlot];
        sfx[1] = script[2];

        if (target8->unk17E4.mode == sfxOverrideMute) {
            sfx[0] = 0x80;
        } else {
            if (target8->unk0.unk9_0 || target8->unk0.unk9_4 || !target8->unk0.unk9_7
                || target8->unk0.unkA_0 || target8->unk0.unkA_3 || target8->unk0.unkA_5) {
                getActorScreenPoint(actorSlot, 0xFF, &target8->unk6FC, 0);
            }

            sfx[0] =
                vs_main_computeSfxPan(*(int*)&target8->unk6FC, target8->unk6FC.vz) >> 16;

            if (target8->unk17E4.pan != 0) {
                sfx[0] = target8->unk17E4.pan;
            }
        }

        if (sfx[1] != 0) {
            vs_main_playSfx(0xFF000, arg, sfx[0], sfx[1]);
        }
        break;

    case 6:
        vs_main_stopSfx(0x7E, script[1]);
        break;

    case 9:
        vs_main_stopSfx(0xFF000, script[1]);
        break;

    case 11:
        func_800AE828(actorSlot, actor, op);
        break;

    case 1:
        func_800AD008(actor, state);
        actor->unk5AC_16 = 1;
    reload:
        arg = state->unk542;
        script = state->unk544;
        state->unk540 = 0;
        goto check;

    case 12:
        if (!actor->unk5AC_16) {
            func_800CEF74(script[1]);
        }
        break;

    case 13:
        if (D_800F1868 == 1 && !actor->unk5AC_18) {
            func_800AD008(actor, state);
            actor->unk5AC_16 = 1;
            goto reload;
        }

        actor->unk5AC_18 = 0;
        break;

    case 2:
        if (func_8006C84C(actorSlot) == 0) {
            sfx[0] = 1;
            goto setAnimation;
        }
        break;

    case 36:
    case 37:
    case 38:
        delta = script[1];
        packed = delta << 8;
        packed |= script[2];
        arg = packed & 0x1FF;
        packed >>= 9;
        delta = packed;

        if (mode == 2) {
            delta = -packed;
        }

        (&((SVECTOR*)actor->unk0.unk68->vertexOffset)[arg].vx)[op - 36] += delta;
        actor->unk5AC_23 = 1;
        break;

    case 39:
        delta = script[1];
        packed = delta << 8;
        packed |= script[2];
        arg = packed & 0x1FF;
        packed >>= 9;

        if (mode == 2) {
            applyVector(&((SVECTOR*)actor->unk0.unk68->vertexOffset)[arg], packed,
                (signed char)script[3], (signed char)script[4], -=);
        } else {
            applyVector(&((SVECTOR*)actor->unk0.unk68->vertexOffset)[arg], packed,
                (signed char)script[3], (signed char)script[4], +=);
        }

        actor->unk5AC_23 = 1;
        break;

    case 30:
    case 31:
        arg = op - 30;
        actor->unk1804[arg].overlay = script[1];
        actor->unk1804[arg].x = script[2];
        actor->unk1804[arg].y = script[3];
        actor->unk1804[arg].columns = script[4];
        break;

    case 32:
        func_800AAD4C(actorSlot, 1, 1, 1);
        break;

    case 33:
        func_800AAD4C(actorSlot, 1, 1, 0);
        break;

    case 34:
        func_800AAD4C(actorSlot, 1, 0, 1);
        break;

    case 35:
        func_800AAD4C(actorSlot, 1, 0, 0);
        break;

    case 40:
        func_800AE46C(script);
        break;

    case 41:
        func_800AE474(script);
        script += 5;
        break;

    case 10:
        func_800AE4FC(actor, script[1]);
        break;

    case 25:
        actor->unk5AC_20 = 1;
        break;

    case 51:
        delta = script[1];
        lo51 = script[2];
        motion->unk10 = ((delta << 8) | lo51) - motion->unkC;

    setFrames:
        arg = script[3];
    translate:
        if (arg == 0) {
            motion->unkC += motion->unk10;
            motion->unkE += motion->unk12;
        }

        motion->unk5 = arg;
        break;

    case 52:
        delta = script[1];
        lo52 = script[2];
        motion->unk12 = ((delta << 8) | lo52) - motion->unkE;

        goto setFrames;

    case 53:
        delta = script[1];
        lo53a = script[2];
        motion->unk10 = ((delta << 8) | lo53a) - motion->unkC;

        delta = script[3];
        lo53b = script[4];
        motion->unk12 = ((delta << 8) | lo53b) - motion->unkE;

        arg = script[5];
        goto translate;

    case 54:
        delta = script[1];
        lo54 = script[2];
        motion->unkA = ((delta << 8) | lo54) - motion->unk8;

        if (motion->unkA < -ONE / 2) {
            motion->unkA += ONE;
        }

        if (motion->unkA > ONE / 2) {
            motion->unkA -= ONE;
        }

        arg = script[3];

        if (arg == 0) {
            motion->unk8 = (motion->unk8 + motion->unkA) & 0xFFF;
        }

        motion->unk4 = arg;
        break;

    case 56:
    case 57:
        func_800AC440(actor, script[1], op - 56);
        break;

    case 58:
        actor->unk0.unk9_0 = 2;

        if (actor->unk17FD >= 2) {
            vs_battle_shpModels[actor->unk17FD]->unk0.unk9_0 = 2;
        }
        break;

    case 59:
        actor->unk0.unk34.vy = 3;
        actor->unk0.unkA_0 = 3;
        actor->unk0.unkA_3 = 0;
        actor->unk0.unk9_6 = 0;
        break;

    case 61:
        actor->unk5B0_3 = 0;
        break;

    case 62:
        actor->unk5B0_3 = 1;
        break;

    case 60:
        arg = script[1];
        point = D_800E9A28[0];
        point += arg * 4;
        motion->unk10 = point[0] - motion->unkC;
        motion->unk12 = point[1] - motion->unkE;

        if (motion->unk5 == 0) {
            motion->unkC += motion->unk10;
            motion->unkE += motion->unk12;
        }

        delta = point[2];
        motion->unkA = delta - motion->unk8;

        if (motion->unkA < -ONE / 2) {
            motion->unkA += ONE;
        }

        if (motion->unkA > ONE / 2) {
            motion->unkA -= ONE;
        }

        if (motion->unk4 == 0) {
            motion->unk8 = (motion->unk8 + motion->unkA) & 0xFFF;
        }
        break;

    case 63:
        if (!actor->unk5AC_16) {
            func_800CF8BC();
        }
        break;

    case 64:
        actor->unk5AC_20 = 0;
        break;

    case 0:
    default:
        state->unk542 = 0xFFFF;
        return 0;
    }

next:
    script += D_800E9298[op];
    arg = *script;

    if (arg == 255) {
        arg = script[1] + 0xFF;
        script += 2;
    } else {
        ++script;
    }

    state->unk542 = arg;
    state->unk544 = script;
check:
    if ((mode >= 2 ? actor->unk5BC : state->unk540) >= arg) {
        goto loop;
    }

    return 0;
}

void func_800AE46C(UNUSED u_char* script) { }

void func_800AE474(UNUSED u_char* script) { }

void func_800AE47C(vs_ShpModel* arg0)
{
    u_short* sp10;
    int var_v1;

    u_char** v0 = func_800AD494(arg0, arg0->animationId, &sp10);
    u_char* temp_a3 = *v0;
    temp_a3 += sp10[2];

    var_v1 = temp_a3[0];

    if (var_v1 == 0xFF) {
        var_v1 = temp_a3[1] + 0xFF;
        temp_a3 = temp_a3 + 2;
    } else {
        temp_a3 = temp_a3 + 1;
    }

    arg0->unk704.unk542 = var_v1;
    arg0->unk704.unk544 = temp_a3;

    func_800AD714(arg0, &arg0->unk704, 2);
}

void func_800AE4FC(vs_ShpModel* arg0, int arg1)
{
    vs_ShpModel* actor;
    int temp;
    int sp[2];
    int type = arg1;

    if (arg0->unk0.position.vy >= 0xBB8) {
        return;
    }

    actor = vs_battle_shpModels[arg0->unk0.unkF];

    if (actor->unk17E4.mode == sfxOverrideMute) {
        sp[0] = 0x80;
        sp[1] = 0;
    } else {
        if ((*((int*)&actor->unk0.nQuads + 1) & 0x3F9F00) != 0x8000) {
            getActorScreenPoint(arg0->unk0.unkF, 0xFF, &actor->unk6FC, 0);
        }

        temp = vs_main_computeSfxPan(*(int*)&actor->unk6FC, actor->unk6FC.vz);
        sp[0] = temp >> 0x10;

        if (actor->unk17E4.pan != 0) {
            sp[0] = actor->unk17E4.pan;
        }

        sp[1] = temp & 0xFFFF;

        if (actor->unk17E4.volume != 0) {
            sp[1] = actor->unk17E4.volume;
        }
    }

    if (sp[1] == 0) {
        return;
    }

    if (type == 8) {
        func_8006CD60(arg0->unk0.unk68->akaoOffset, sp[0], sp[1]);
    } else if (type == 4) {
        vs_main_playBankSfx(
            0x7E, arg0->unk0.unk68->akaoOffset, rand() % 4 + 4, sp[0], sp[1]);
    } else {
        vs_main_playBankSfx(0x180, arg0->unk0.unk68->akaoOffset, type, sp[0], sp[1]);
    }
}

void func_800AE68C(int arg0, int arg1)
{
    func_800AE4FC(vs_battle_shpModels[arg0], arg1 + 4);
}

void func_800AE6C0(vs_ShpModel* arg0, int arg1, int arg2)
{
    int sp10[2];
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0->unk0.unkF];

    if (temp_s0->unk17E4.mode == sfxOverrideMute) {
        sp10[0] = 0x80;
        sp10[1] = 0;
    } else {
        int temp_v0;

        if (temp_s0->unk0.unk9_0 || temp_s0->unk0.unk9_4 || !temp_s0->unk0.unk9_7
            || temp_s0->unk0.unkA_0 || temp_s0->unk0.unkA_3 || temp_s0->unk0.unkA_5) {
            getActorScreenPoint(arg0->unk0.unkF, 0xFF, &temp_s0->unk6FC, 0);
        }

        temp_v0 = vs_main_computeSfxPan(*(int*)&temp_s0->unk6FC, temp_s0->unk6FC.vz);
        sp10[0] = temp_v0 >> 0x10;

        if (temp_s0->unk17E4.pan != 0) {
            sp10[0] = temp_s0->unk17E4.pan;
        }

        sp10[1] = temp_v0 & 0xFFFF;

        if (temp_s0->unk17E4.volume != 0) {
            sp10[1] = temp_s0->unk17E4.volume;
        }
    }

    if (sp10[1] != 0) {
        vs_main_playSfx(0x7E, arg1, sp10[0], sp10[1]);
        if (arg2 != 0) {
            vs_main_playSfx(0x7E, arg2, sp10[0], sp10[1]);
        }
    }
}

void func_800AE7D8(void* arg0, int arg1, int arg2)
{
    SVECTOR* temp_s0;

    temp_s0 = arg0 + 0x1C;
    vs_main_panSfx(0x7E, arg1, temp_s0);
    if (arg2 != 0) {
        vs_main_panSfx(0x7E, arg2, temp_s0);
    }
}

void func_800AE828(int arg0, vs_ShpModel* arg1, int arg2)
{
    int sp10;
    int sp14;
    int id;
    int floor;
    MpdTile* room;

    if ((u_char)(arg1->animationId - 0xCA) < 18) {
        return;
    }
    if (arg0 == 1) {
        return;
    }
    if (arg1->unk5AC_28) {
        id = D_800E91A4[vs_battle_cubes[func_800A91DC(arg1->unk0.currentTile.x,
                                            arg1->unk0.currentTile.z, 1)]
                ->cubeState.cubeType];
    } else {
        floor = arg1->unk0.currentTile.surface;
        id = 0xD;
        if (arg1->unk6E4 != 0) {
            floor = arg1->unk6E4;
        }
        room = getRoomTile(arg1->unk0.currentTile.x, arg1->unk0.currentTile.z, floor);
        if (room != NULL) {
            id = D_800E9278[room->unk0_0];
        }
    }
    if (arg2 == 0x41) {
        id += 0x10;
    } else if (arg2 == 0x42) {
        id += 0x18;
    } else {
        func_8008EB04(&sp10, &sp14);
        if (sp14 >= 6 && sp10 > 0 && sp10 < 3) {
            id += 8;
        }
    }
    func_800AE4FC(arg1, id);
}

void func_800AE980(D_800F4538_unkC54* dst, D_800F4538_unkC54* src, int count)
{
    int i;

    dst->unk148.vx = (dst->unk148.vx + src->unk148.vx) >> 1;
    dst->unk148.vy = (dst->unk148.vy + src->unk148.vy) >> 1;
    dst->unk148.vz = (dst->unk148.vz + src->unk148.vz) >> 1;

    for (i = 0; i < count; ++i) {
        int x = src->unk0[i].vx - dst->unk0[i].vx;
        int y;
        int z;

        if (x >= ONE) {
            x -= ONE * 2;
        } else if (x < -ONE) {
            x += ONE * 2;
        }

        dst->unk0[i].vx += x >> 1;
        y = src->unk0[i].vy - dst->unk0[i].vy;

        if (y >= ONE) {
            y -= ONE * 2;
        } else if (y < -ONE) {
            y += ONE * 2;
        }

        dst->unk0[i].vy += y >> 1;
        z = src->unk0[i].vz - dst->unk0[i].vz;

        if (z >= ONE) {
            z -= ONE * 2;
        } else if (z < -ONE) {
            z += ONE * 2;
        }

        dst->unk0[i].vz += z >> 1;

        dst->unk150[i].vx = (dst->unk150[i].vx + src->unk150[i].vx) >> 1;
        dst->unk150[i].vy = (dst->unk150[i].vy + src->unk150[i].vy) >> 1;
        dst->unk150[i].vz = (dst->unk150[i].vz + src->unk150[i].vz) >> 1;
    }
}

void func_800AEAE8(vs_ShpModel* actor)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);

    D_800F2458.boneScale[41].vx = 64;
    D_800F2458.boneScale[41].vy = 64;
    D_800F2458.boneScale[41].vz = 64;

    if (actor->unk0.unk2C == ONE && actor->unk0.unk2E == ONE
        && actor->unk0.unk30 == ONE) {
        setVector(&scratch->offset, actor->unk704.unk148.vx >> 1,
            actor->unk704.unk148.vy >> 1, actor->unk704.unk148.vz >> 1);
    } else {
        setVector(&scratch->offset,
            actor->unk704.unk148.vx * actor->unk0.unk2C / (ONE * 2),
            actor->unk704.unk148.vy * actor->unk0.unk2E / (ONE * 2),
            actor->unk704.unk148.vz * actor->unk0.unk30 / (ONE * 2));
    }

    setVector(&scratch->offset, scratch->offset.vx * actor->unk183C / ONE,
        scratch->offset.vy * actor->unk183C / ONE,
        scratch->offset.vz * actor->unk183C / ONE);
    func_800B07DC(actor);
    scratch->unk3A = actor->unk0.unk14;
    scratch->unk3C = actor->unk0.unk16;
}

void func_800AECA0(MATRIX* source)
{
    MATRIX roll;
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    vs_Scratch* view = VS_SCRATCH;
    int i;

    for (i = 0; i < 3; ++i) {
        scratch->matrix.m[0][i] = vs_main_cameraBasis.m[i][0];
        scratch->matrix.m[1][i] = vs_main_cameraBasis.m[i][1];
        scratch->matrix.m[2][i] = vs_main_cameraBasis.m[i][2];
    }

    roll.m[1][1] = roll.m[0][0] = rcos(-view->camera.angles.vz);
    roll.m[1][0] = rsin(-view->camera.angles.vz);
    roll.m[0][1] = -roll.m[1][0];
    roll.m[2][2] = ONE;
    roll.m[0][2] = roll.m[1][2] = roll.m[2][0] = roll.m[2][1] = 0;
    setVector(&scratch->scale, 3640, ONE, ONE);
    ScaleMatrix(&scratch->matrix, &scratch->scale);
    func_80041C68(&scratch->matrix, &roll);
    scratch->matrix = roll;
    i = ONE * ONE / view->camera.farClip;
    setVector(&scratch->scale, i, i, i);
    ScaleMatrix(&scratch->matrix, &scratch->scale);
    // BUG: copies from the stack slot of the pointer, not from the matrix it points to
    D_800F4910 = *(MATRIX*)&source;
    D_800F49B8 = scratch->matrix;
    D_800F49B8.t[0] = source->t[0];
    D_800F49B8.t[1] = source->t[1];
    D_800F49B8.t[2] = source->t[2];
}

inline void updateActorSfxOverride(vs_ShpModel* actor)
{
    UNUSED int _[2];
    int step;
    int delta;

    if (actor->unk17E4.mode != sfxOverrideSet || actor->unk17E4.duration == 0) {
        return;
    }

    step = vs_gametime_vblanksPerFrame / 2;

    if (actor->unk17E4.duration < step) {
        step = actor->unk17E4.duration;
    }

    delta = actor->unk17E8.volume - actor->unk17E4.volume;

    if (delta != 0) {
        delta *= step;
        delta /= actor->unk17E4.duration;
        actor->unk17E4.volume += delta;
    }

    delta = actor->unk17E8.pan - actor->unk17E4.pan;

    if (delta != 0) {
        delta *= step;
        delta /= actor->unk17E4.duration;
        actor->unk17E4.pan += delta;
    }

    actor->unk17E4.duration -= step;
}

void func_800AEF94(MATRIX* camera)
{
    D_1F80035C_t* scratch;
    vs_ShpModel* actor;
    vs_Scratch* view;
    int i;
    int j;
    UNUSED int _[10];

    func_800AECA0(camera);

    for (i = 0; i < 17; ++i) {
        actor = vs_battle_shpModels[i];

        if (actor == NULL || actor->unk0.nBones == 0 || actor->unk0.disabled
            || actor->unk0.unk13 == 252) {
            continue;
        }

        func_800AAE9C(actor);

        if (actor->unk0.unk64.unk0 != 0) {
            func_800AB788(actor, NULL, 0);
        }

        if (actor->unk0.unk9_0) {
            func_800AB9A4(actor);
        }

        actor->unk0.unkB_7 = 0;

        if (actor->unk0.animated) {
            updateActorSfxOverride(actor);

            for (j = 0; j < i; ++j) {
                if (vs_battle_shpModels[j]->unk6E6 == actor->unk6E6) {
                    goto loaded;
                }
            }

            func_800AB4F0(actor);
        loaded:
            if (actor->unk5AC_0) {
                processActorMove(i, actor);
            }

            if (vs_gametime_vblanksPerFrame == 4) {
                actor->unk5B2 *= 2;
            }

            func_800AF6E8(actor);
            actor->unk5B2 = 1;
            actor->unk5B2 = actor->unk5B0_3 + 1;
        } else {
            func_800AEAE8(actor);
        }

        if (actor->unk0.unk9_5) {
            func_800B28A8(actor,
                &vs_battle_shpModels[actor->unk0.unk12]->bones[actor->unk0.unk13], 0);
        } else {
            func_800B28A8(actor, camera, 0);

            if (actor->unk17FD != 0) {
                if (actor->unk17FD >= 2) {
                    vs_ShpModel* attached = vs_battle_shpModels[actor->unk17FD];

                    func_800AAE9C(attached);

                    if (attached->unk0.unk64.unk0 != 0) {
                        func_800AB788(attached, NULL, 0);
                    }

                    if (attached->unk0.unk9_0) {
                        func_800AB9A4(attached);
                    }

                    if (actor->unk0.animated) {
                        updateActorSfxOverride(attached);

                        for (j = 0; j < i; ++j) {
                            if (vs_battle_shpModels[j]->unk6E6 == attached->unk6E6) {
                                goto attachedLoaded;
                            }
                        }

                        func_800AB4F0(attached);
                    attachedLoaded:;
                    }
                }

                view = VS_SCRATCH;
                view->depthOt += actor->unk6F4.otDepth;
                applyVector(&actor->unk0.position, actor->unk6F4.x, actor->unk6F4.y,
                    actor->unk6F4.z, +=);
                func_800B002C(actor, actor->unk17FD);
                func_800B28A8(actor, camera, actor->unk17FD);
                view->depthOt -= actor->unk6F4.otDepth;
                applyVector(&actor->unk0.position, actor->unk6F4.x, actor->unk6F4.y,
                    actor->unk6F4.z, -=);
            }
        }

        if (actor->unk63C >= 128 && actor->unk5CC != 0) {
            actor->unk0.unkB_7 = 1;
        }
    }

    for (i = 0; i < 20; ++i) {
        vs_WepModel* weapon = vs_battle_wepModels[i];

        if (weapon == NULL || !weapon->unk8_4 || weapon->unkD == 0) {
            continue;
        }

        actor = vs_battle_shpModels[weapon->actorSlot];

        if (actor == NULL || actor->unk0.disabled) {
            continue;
        }

        if (!actor->unk0.visible) {
            continue;
        }

        if (actor->unk0.unk9_4) {
            continue;
        }

        func_800B217C(weapon, &actor->bones[weapon->unkD]);
    }

    scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    view = VS_SCRATCH;
    view->depthOt += 4;

    for (i = 0; i < 16; ++i) {
        Cube* object = vs_battle_cubes[i];
        int position;
        int height;

        if (object == NULL || object->unk0.nBones == 0) {
            continue;
        }

        if ((i == D_800F4B19 && D_800F4B18 == 0) || object->unk0.unk1A == 247) {
            func_800B0908(object, vs_gametime_vblanksPerFrame / 2);
        }

        position = *(int*)&object->unk0.position.vx;
        scratch->offset.vz = object->unk0.position.vz;
        height = object->unk0.unk68->skeleton[1].length;
        *(int*)&scratch->offset = position;
        scratch->offset.vy += height / 2;

        if (object->unk0.unk64.unk0 != 0) {
            func_800AB788(NULL, object, 0);
        }

        if (object->unk0.unk9_0) {
            func_800AB9A4(object);
        }

        func_800B1A68(object, camera);
    }

    D_800F4B18 = 0;
    view->depthOt -= 4;
    ++D_800E9308;
}

void func_800AF6E8(vs_ShpModel* arg0)
{
    func_800AFA28(arg0, &arg0->unkC54, 0);

    if (arg0->unk5CC != 0) {
        int v5b2;

        if (arg0->unk5CC == 1) {
            alignBoneRotations(arg0->unk704.unk0, arg0->unkC54.unk0, arg0->unk0.nBones);
        }

        v5b2 = arg0->unk5B2;

        if (v5b2 != 1) {
            int next = arg0->unk5CC + 0xFF;
            arg0->unk5CC = v5b2 + next;

            if (arg0->unk5CC >= arg0->unk5CD) {
                arg0->unk5CC = 0;
                arg0->unk5CD = 0;
                goto tail;
            }
        }

        func_800B147C(
            &arg0->unk704, &arg0->unkC54, arg0->unk0.nBones, arg0->unk5CC, arg0->unk5CD);

        arg0->unk704.unk548_16 = arg0->unkC54.unk548_16;
        arg0->unk704.unk548_17 = arg0->unkC54.unk548_17;

        func_800B002C(arg0, 0);

        ++arg0->unk5CC;

        if (arg0->unk5CC >= arg0->unk5CD) {
            arg0->unk5CC = 0;
            arg0->unk5CD = 0;
        }
        return;
    }

tail:
    vs_main_memcpy(&arg0->unk704, &arg0->unkC54, sizeof(arg0->unk704));
    func_800B002C(arg0, 0);
}

static void alignBoneRotations(SVECTOR* dst, SVECTOR* src, int count)
{
    int i;

    for (i = 0; i < count; ++i) {
        int x = src[i].vx - dst[i].vx;
        int z;

        if (x >= ONE) {
            x -= ONE * 2;
        } else if (x < -ONE) {
            x += ONE * 2;
        }

        x = ABS(x);
        z = src[i].vz - dst[i].vz;

        if (z >= ONE) {
            z -= ONE * 2;
        } else if (z < -ONE) {
            z += ONE * 2;
        }

        z = ABS(z);

        if (x + z >= ONE) {
            dst[i].vx = (dst[i].vx + ONE) % (ONE * 2);
            dst[i].vz = (dst[i].vz + ONE) % (ONE * 2);
            dst[i].vy = (ONE - dst[i].vy) % (ONE * 2);
        }
    }
}

inline void func_800AF960(vs_ShpModel* arg0)
{
    int temp_lo;

    D_800F4538_unk1864* a2 = &arg0->unk1864;

    if (a2->unk4 != 0) {
        temp_lo = a2->unkA / a2->unk4;
        a2->unkA -= temp_lo;
        a2->unk8 += temp_lo;
        --a2->unk4;
    }

    a2->unk8 &= 0xFFF;

    if (a2->unk5 != 0) {
        temp_lo = a2->unk10 / a2->unk5;
        a2->unk10 -= temp_lo;
        a2->unkC += temp_lo;
        temp_lo = a2->unk12 / a2->unk5;
        a2->unk12 -= temp_lo;
        a2->unkE += temp_lo;
        --a2->unk5;
    }
}

void func_800AFA28(vs_ShpModel* actor, D_800F4538_unkC54* state, int mode)
{
    u_short* header;
    D_1F8003EC_t* scratch = VS_SCRATCH_AT(void*, 0x3EC);
    int first;
    int last;
    int i;
    u_short track;
    u_char** data;

    state->unk548_17 = 0;
    first = state->unk540;

    for (i = 0; i < actor->unk5B2; ++i) {
        func_800AF960(actor);

        if (state->unk540 >= actor->unk5BC) {
            state->unk548_17 = 1;

            if (actor->unk6E0 != 0) {
                setActorAnimationFromFrame(
                    actor->unk0.unkF, actor->unk6E0, actor->unk6E1, actor->unk6E2);
                actor->unk6E0 = 0;
                return;
            }
        }

        if (actor->unk0.animated && state->unk542 == state->unk540) {
            func_800AD714(actor, state, mode);
        }

        if (state->unk540 >= actor->unk5BC) {
            --state->unk540;
            state->unk548_16 = 1;
        }

        ++state->unk540;
    }

    if (state->unk540 == 1 || state->unk548_16) {
        return;
    }

    if (state->unk549 != 0) {
        return;
    }

    last = state->unk540 - 1;

    if (last < first) {
        first = 1;
    }

    if (first == 0) {
        first = 1;
    }

    data = func_800AD494(actor, actor->animationId, &header);

    if (data == NULL) {
        return;
    }

    scratch->first = first;
    scratch->last = last;
    scratch->data = data;

    track = header[4];

    if (track != 0) {
        advanceAnimationTrack(track, &state->unk298, 0);
        applyVector(&actor->unk0.position, state->unk298.vx / 4, state->unk298.vy / 4,
            state->unk298.vz / 4, +=);
    }

    advanceAnimationTrack(header[3], &state->unk148, 0);

    for (i = 0; i < actor->unk0.nBones; ++i) {
        advanceAnimationTrack(header[i + 5], &state->unk0[i], 1);

        if (((u_char*)header)[3] & 2) {
            advanceAnimationTrack(
                header[i + actor->unk0.nBones + 5], &state->unk150[i], 0);
        }
    }
}

static void advanceAnimationTrack(int offset, SVECTOR* value, int rotation)
{
    D_1F8003EC_t* scratch = VS_SCRATCH_AT(void*, 0x3EC);
    SVECTOR* delta = &value[84];
    u_char* data = (u_char*)(u_int)(u_short)value->pad;
    int nextFrame = (u_short)delta->pad;
    int frame;

    data += offset + (int)*scratch->data;

    for (frame = scratch->first; frame <= scratch->last; ++frame) {
        while (1) {
            int flags;
            int count;

            if (nextFrame >= frame) {
                addVector(value, delta);

                if (rotation) {
                    *(int*)value &= 0x1FFF1FFF;
                    value->vz &= 0x1FFF;
                }
                break;
            }

            flags = *data;

            if (flags == 0) {
                return;
            }

            if (flags & 0xE0) {
                count = flags & 0x1F;

                if (count == 0x1F) {
                    nextFrame += 32;
                    nextFrame += data[1];
                    data += 2;
                } else {
                    nextFrame += count + 1;
                    ++data;
                }
            } else {
                int packed;

                count = flags & 3;

                if (count == 3) {
                    nextFrame += 4;
                    nextFrame += data[1];
                    data += 2;
                } else {
                    nextFrame += count + 1;
                    ++data;
                }

                flags <<= 3;
                count = (signed char)data[0];
                count <<= 8;
                count |= data[1];
                data += 2;
                packed = count;
                count >>= 3;

                if (packed & 4) {
                    delta->vx = count;
                    flags &= 0x60;

                    if (packed & 3) {
                        count = (signed char)data[0];
                        count <<= 8;
                        count |= data[1];
                        data += 2;
                    }
                }

                if (packed & 2) {
                    delta->vy = count;
                    flags &= 0xA0;

                    if (packed & 1) {
                        count = (signed char)data[0];
                        count <<= 8;
                        count |= data[1];
                        data += 2;
                    }
                }

                if (packed & 1) {
                    delta->vz = count;
                    flags &= 0xC0;
                }
            }

            if (flags & 0x80) {
                delta->vx = (signed char)*data++;
            }

            if (flags & 0x40) {
                delta->vy = (signed char)*data++;
            }

            if (flags & 0x20) {
                delta->vz = (signed char)*data++;
            }
        }
    }

    data -= offset + (int)*scratch->data;
    value->pad = (int)data;
    delta->pad = nextFrame;
}

void func_800B002C(vs_ShpModel* actor, int arg1)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    int dx;
    int yaw;
    int pitch;
    int limit;

    if (actor->unk0.unk2C == ONE && actor->unk0.unk2E == ONE
        && actor->unk0.unk30 == ONE) {
        setVector(&scratch->offset, actor->unk704.unk148.vx >> 1,
            actor->unk704.unk148.vy >> 1, actor->unk704.unk148.vz >> 1);
    } else {
        setVector(&scratch->offset,
            actor->unk704.unk148.vx * actor->unk0.unk2E / (ONE * 2),
            actor->unk704.unk148.vy * actor->unk0.unk30 / (ONE * 2),
            actor->unk704.unk148.vz * actor->unk0.unk2C / (ONE * 2));
    }

    setVector(&scratch->offset, scratch->offset.vx * actor->unk183C / ONE,
        scratch->offset.vy * actor->unk183C / ONE,
        scratch->offset.vz * actor->unk183C / ONE);

    if (arg1 == 0) {
        if (actor->unk5C8 != 0) {
            dx = actor->unk0.unk44.vx / actor->unk5C8;
            actor->unk0.unk44.vx -= dx;
            actor->unk0.unk2C += dx;
            dx = actor->unk0.unk44.vy / actor->unk5C8;
            actor->unk0.unk44.vy -= dx;
            actor->unk0.unk2E += dx;
            dx = actor->unk0.unk44.vz / actor->unk5C8;
            actor->unk0.unk44.vz -= dx;
            actor->unk0.unk30 += dx;
            --actor->unk5C8;
        }

        if (actor->unk0.unk18 != 0) {
            dx = actor->unk0.unk3C / actor->unk0.unk18;
            actor->unk0.unk3C -= dx;
            actor->unk0.unk24 = (actor->unk0.unk24 + dx) & 0xFFF;
            dx = actor->unk0.unk3E / actor->unk0.unk18;
            actor->unk0.unk3E -= dx;
            actor->unk0.facing = (actor->unk0.facing + dx) & 0xFFF;
            dx = actor->unk0.unk40 / actor->unk0.unk18;
            actor->unk0.unk40 -= dx;
            actor->unk0.unk28 = (actor->unk0.unk28 + dx) & 0xFFF;
            --actor->unk0.unk18;
        }

        if (actor->unk5B0_4) {
            actor->unk704.unk0[0].vx = ONE / 2;
            actor->unkC54.unk0[0].vx = ONE / 2;
        }

        if (actor->unk0.unk1A != 0u) {
            dx = actor->unk0.unk34.vx / (u_short)actor->unk0.unk1A;
            actor->unk0.unk34.vx -= dx;
            actor->unk0.position.vx += dx;
            dx = actor->unk0.unk34.vy / (u_short)actor->unk0.unk1A;
            actor->unk0.unk34.vy -= dx;
            actor->unk0.position.vy += dx;
            dx = actor->unk0.unk34.vz / (u_short)actor->unk0.unk1A;
            actor->unk0.unk34.vz -= dx;
            actor->unk0.position.vz += dx;

            --actor->unk0.unk1A;

            if (actor->unk0.unk1A == 0u) {
                if (actor->unk0.unkA_3 == 1) {
                    actor->unk0.unkA_3 = 0;
                    actor->unk0.unk9_6 = 0;
                    actor->unk6E3 = 0xFF;
                }

                if (actor->unk0.unkA_3 != 2) {
                    actor->unk0.currentTile.x = actor->unk0.position.vx / 128;
                    actor->unk0.currentTile.z = actor->unk0.position.vz / 128;
                    func_800A92B8(actor->unk0.currentTile.x, actor->unk0.currentTile.z);
                    actor->unk5AC_28 = D_800F49F8;
                }
            }
        }
    }

    func_800B07DC(actor);

    if (!actor->unk0.unkA_0 && !actor->unk0.unkA_3 && !actor->unk0.unkA_5) {
        actor->unk0.lastTouchedTile = actor->unk0.currentTile;
        memcpy(&actor->unk0.lastPosition, &actor->unk0.position, sizeof(SVECTOR));

        if (actor->unk0.unkC_0 == 0) {
            actor->unk1868 = actor->unk0.currentTile;
        }

        actor->unk0.lastPosition.pad = actor->unk0.facing;
    }

    if (actor->unk17FC != -2) {
        int track = 0;

        if (getEventState() != eventRunning) {
            if (actor->unk0.unkB_7) {
                return;
            }

            dx = actor->animationId;

            if (dx >= 100) {
                dx -= 100;
            }

            if (actor->unk0.unkA_6) {
                if (dx >= 31 && dx < 39) {
                    track = 1;
                }
            } else if (actor->unk0.unkA_5) {
                if (dx >= 8 && dx < 35) {
                    track = 1;
                }
            } else if (dx == 0) {
                goto track;
            } else if (dx == 1 || dx == 6 || dx == 13 || dx == 14 || dx == 17
                       || dx == 18) {
                goto track;
            }

            if (track == 0) {
            reset:
                yaw = 0;
                pitch = yaw;
                goto apply;
            }
        }

    track:
        if (actor->unk17FC == -4) {
            pitch = actor->unk17F4.vx;
            yaw = actor->unk17F4.vy;
        } else if (actor->unk17FC == -3) {
            pitch = actor->unk17F4.vx - actor->unk0.unk24;
            yaw = actor->unk17F4.vy - actor->unk0.facing;
        } else {
            int dz;

            if (actor->unk17FC == -1) {
                dx = actor->unk17F4.vx - actor->unk0.position.vx;
                dz = actor->unk17F4.vz - actor->unk0.position.vz;
            } else {
                dx = vs_battle_shpModels[actor->unk17FC]->unk0.position.vx
                   - actor->unk0.position.vx;
                dz = vs_battle_shpModels[actor->unk17FC]->unk0.position.vz
                   - actor->unk0.position.vz;
            }

            yaw = ONE * 3 / 4 - ratan2(dz, dx);
            yaw &= 0xFFF;
            yaw -= actor->unk0.facing;
            dx *= dx;

            if (dx < 0) {
                dx = -dx;
            }

            dz *= dz;

            if (dz < 0) {
                dz = -dz;
            }

            dx = SquareRoot0(dx + dz);

            if (actor->unk17FC == -1) {
                dz = actor->unk17F4.vy - actor->unk0.position.vy;
            } else {
                dz = vs_battle_shpModels[actor->unk17FC]->unk0.position.vy
                   - actor->unk0.position.vy;
            }

            pitch = ratan2(dx, dz);
            pitch -= ONE / 4;
            pitch &= 0xFFF;
        }

        if (yaw >= ONE / 2) {
            yaw -= ONE;
        }

        if (yaw < -ONE / 2) {
            yaw += ONE;
        }

        if (yaw > 800) {
            yaw = 800;
        }

        if (yaw < -800) {
            yaw = -800;
        }

        if (pitch >= ONE / 2) {
            pitch -= ONE;
        }

        if (pitch < -ONE / 2) {
            pitch += ONE;
        }

        if (pitch > 800) {
            pitch = 800;
        }

        if (pitch < -800) {
            pitch = -800;
        }

    apply:
        limit = actor->unk17F4.pad;
        yaw -= (short)actor->unk0.unk14;

        if (yaw > limit) {
            yaw = limit;
        }

        if (yaw < -limit) {
            yaw = -limit;
        }

        pitch -= (short)actor->unk0.unk16;

        if (pitch > limit) {
            pitch = limit;
        }

        if (pitch < -limit) {
            pitch = -limit;
        }

        scratch->unk3A = actor->unk0.unk14 + yaw;
        scratch->unk3C = actor->unk0.unk16 + pitch;
        actor->unk0.unk14 = scratch->unk3A;
        actor->unk0.unk16 = scratch->unk3C;
    } else if (actor->unk0.unk14 != 0 || actor->unk0.unk16 != 0) {
        goto reset;
    } else {
        scratch->unk3A = 0;
        scratch->unk3C = 0;
    }
}

void func_800B07DC(vs_ShpModel* actor)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);

    setVector(
        &scratch->rotation, actor->unk0.unk24, actor->unk0.facing, actor->unk0.unk28);
    RotMatrixYXZ_gte(&scratch->rotation, &scratch->matrix);
    scratch->matrix.t[0] = 0;
    scratch->matrix.t[1] = 0;
    scratch->matrix.t[2] = 0;
    gte_SetRotMatrix(&scratch->matrix);
    gte_SetTransMatrix(&scratch->matrix);
    gte_ldv0(&scratch->offset);
    gte_rtv0tr2();
    gte_stlvnl(scratch->matrix.t);
    setVector(&scratch->offset, scratch->matrix.t[0], scratch->matrix.t[1],
        scratch->matrix.t[2]);
    scratch->offset.vx += actor->unk0.position.vx;
    scratch->offset.vz += actor->unk0.position.vz;
    scratch->offset.vy += actor->unk0.position.vy;
}

void func_800B0908(Cube* object, UNUSED int arg1)
{
    D_1F80035C_t* scratch = VS_SCRATCH_AT(D_1F80035C_t*, 0x35C);
    int step;
    int mode;
    int other;
    if (object->unk0.unk11) {
        --object->unk0.unk11;
        return;
    }

    if ((short)object->unk0.unk18 != 0) {
        step = object->unk0.unk3C / (short)object->unk0.unk18;
        object->unk0.unk3C -= step;
        object->unk0.unk24 = (object->unk0.unk24 + step) & 0xFFF;
        step = object->unk0.unk3E / (short)object->unk0.unk18;
        object->unk0.unk3E -= step;
        object->unk0.facing = (object->unk0.facing + step) & 0xFFF;
        step = object->unk0.unk40 / (short)object->unk0.unk18;
        object->unk0.unk40 -= step;
        object->unk0.unk28 = (object->unk0.unk28 + step) & 0xFFF;
        --object->unk0.unk18;
    }

    mode = object->unk0.unk1A;
    if (mode == 0) {
        return;
    }

    if (mode == 255) {
        if (object->unk0.unk34.vx == 0 && object->unk0.unk34.vz == 0) {
            object->cubeState.animFrame = 0;
            goto fall;
        }

        object->cubeState.animFrame = 1;
        step = object->unk0.unk34.vx / 2;
        object->unk0.unk34.vx -= step;
        object->unk0.position.vx += step;
        if (object->unk0.unk34.vx < 0) {
            if (object->unk0.unk34.vx >= -1) {
                object->unk0.position.vx += object->unk0.unk34.vx;
                object->unk0.unk34.vx = 0;
            }
        } else if (object->unk0.unk34.vx < 2) {
            object->unk0.position.vx += object->unk0.unk34.vx;
            object->unk0.unk34.vx = 0;
        }

        step = object->unk0.unk34.vz / 2;
        object->unk0.unk34.vz -= step;
        object->unk0.position.vz += step;
        if (object->unk0.unk34.vz < 0) {
            if (object->unk0.unk34.vz >= -1) {
                object->unk0.position.vz += object->unk0.unk34.vz;
                object->unk0.unk34.vz = 0;
            }
        } else if (object->unk0.unk34.vz < 2) {
            object->unk0.position.vz += object->unk0.unk34.vz;
            object->unk0.unk34.vz = 0;
        }

        return;
    } else if (mode == 254) {
        if ((object->unk0.position.vx & 0x7F) == 64
            && (object->unk0.position.vz & 0x7F) == 64) {
            scratch->rotation.vx = object->unk0.position.vx;
            scratch->rotation.vz = object->unk0.position.vz;
            step = object->unk0.unk34.pad;
            other = 128;
            if (step < 2) {
                other = -128;
            }

            if (step & 1) {
                scratch->rotation.vx += other;
            } else {
                scratch->rotation.vz += other;
            }

            if (func_800A3DB4(
                    scratch->rotation.vx, scratch->rotation.vz, object->unk0.position.vy)
                && func_800A6EE8(&object->unk0.position, 0, 0, 1)
                       == object->unk0.position.vy) {
                object->unk0.currentTile.x = 0xFF;
                object->unk0.currentTile.z = 0xFF;
            } else {
                goto fall;
            }
        }

        object->unk0.position.vx += object->unk0.unk34.vx;
        object->unk0.position.vz += object->unk0.unk34.vz;
        return;
    } else if (mode == 253) {
        if (!func_800B101C(object)) {
            func_800E6898(object);
            func_800E6898(object);
            func_800E4C28(object->unk0.currentTile.x, object->unk0.currentTile.z);
        }

        return;
    } else if (mode == 252) {
        u_short y;

    fall:
        object->unk0.currentTile.x = object->unk0.position.vx / 128;
        object->unk0.currentTile.z = object->unk0.position.vz / 128;
        step = func_800A6EE8(&object->unk0.position, 0, 0, 2);
        if (object->unk0.position.vy < step) {
            object->unk0.unk34.vy += 3;
            object->unk0.position.vy += object->unk0.unk34.vy;
            if (object->unk0.position.vy < step) {
                object->unk0.unk1A = 0xFC;
                goto children;
            }
        }

        y = object->unk0.position.vy;
        object->unk0.position.vy = step;
        object->unk0.unk34.vy += step - y;
        other = object->cubeState.cubeType;
        if (other >= cubeMagnetBlue) {
            object->cubeState.magnetState = 0;
            other =
                func_800A91DC(object->unk0.currentTile.x, object->unk0.currentTile.z, 1);
            if (other) {
                other = vs_battle_cubes[other]->cubeState.cubeType;
                if (other >= cubeMagnetBlue) {
                    if (other == object->cubeState.cubeType) {
                        object->unk0.unk1A = 0xFD;
                        object->cubeState.animFrame = 0;
                        object->cubeState.magnetState = 2;
                        vs_main_panSfx(0x7E, 0x30, &object->unk0.position);
                    } else {
                        object->cubeState.magnetState = 1;
                        vs_main_panSfx(0x7E, 0x31, &object->unk0.position);
                        object->unk0.unk1A = 0;
                        func_800E6898(object);
                        func_800E4C28(
                            object->unk0.currentTile.x, object->unk0.currentTile.z);
                    }

                    goto children;
                }
            }
        }

        object->unk0.currentTile.x = object->unk0.position.vx / 128;
        object->unk0.currentTile.z = object->unk0.position.vz / 128;
        func_800E6898(object);
        func_800E4C28(object->unk0.currentTile.x, object->unk0.currentTile.z);
        if (object->cubeState.cubeType == cubeCounter) {
            if (--object->cubeState.pushesRemaining == 0) {
                object->unk0.unk1A = 0xF8;
                object->cubeState.animFrame = 0;
                return;
            }
        }

        step = object->unk0.unk1A;
        if (step == 254) {
            vs_main_panSfx(0x7E, 0x30, &object->unk0.position);
            object->unk0.unk1A = 0xFB;
            object->cubeState.animFrame = 0;
        } else if (step == 255 || step == 249) {
            object->unk0.unk1A = 0;
        } else {
            vs_main_panSfx(0x7E, 0x30, &object->unk0.position);
            object->unk0.unk1A = 0xFA;
            object->cubeState.animFrame = 0;
        }
    children:
        for (step = 0; step < 16; ++step) {
            Cube* child = vs_battle_cubes[step];

            if (child != NULL && !child->unk0.disabled
                && child->cubeState.carrierActorSlot == object->unk0.unkF) {
                child->unk0.position.vy += object->unk0.unk34.vy;
                if (object->unk0.unk1A == 0) {
                    child->cubeState.carrierActorSlot = actorSlotNone;
                }
            }
        }

        return;
    } else if (mode == 251) {
        func_800B101C(object);
        return;
    } else if (mode == 250) {
        func_800B101C(object);
        goto children;
    } else if (mode == 249) {
        if (func_800B101C(object)) {
            return;
        }

        goto fall;
    } else if (mode == 247) {
        func_800B101C(object);
        return;
    } else if (mode == 248) {
        func_800B101C(object);
        return;
    }

    step = object->unk0.unk34.vx / object->unk0.unk1A;
    object->unk0.unk34.vx -= step;
    object->unk0.position.vx += step;
    step = object->unk0.unk34.vy / object->unk0.unk1A;
    object->unk0.unk34.vy -= step;
    object->unk0.position.vy += step;
    step = object->unk0.unk34.vz / object->unk0.unk1A;
    object->unk0.unk34.vz -= step;
    object->unk0.position.vz += step;
    if (--object->unk0.unk1A == 0 && object->unk0.unk12 == actorSlotNone) {
        goto fall;
    }
}

int func_800B101C(Cube* object)
{
    int frame = object->cubeState.animFrame;
    int value;
    int delta;

    if (frame == 0) {
        frame = 1;
    }

    value = object->unk0.unk1A;

    if (value == 253) {
        object->unk0.position.vy += D_800E91AC[frame];
        object->unk0.unk24 += D_800E91BC[frame];
        object->unk0.facing += D_800E91CC[frame];
        object->unk0.unk28 += D_800E91DC[frame];

        if (frame == 14) {
            goto complete;
        }
    } else if (value == 251) {
        value = object->unk0.unk34.pad;
        object->unk0.position.vz += D_800E91F0[frame];
        delta = D_800E91FC[frame];

        if (value == 0 || value == 3) {
            delta = -delta;
        }

        if (value & 1) {
            object->unk0.unk28 += delta;
        } else {
            object->unk0.unk24 += delta;
        }

        if (frame == 9) {
            goto complete;
        }
    } else if (value == 250) {
        object->unk0.position.vy += D_800E91EC[frame];
        object->unk0.unk34.vy = D_800E91EC[frame];

        if (frame == 3) {
            goto complete;
        }
    } else if (value == 249) {
        int orientation;

        object->unk0.position.vy += D_800E9208[frame];
        value = D_800E9218[frame];
        orientation = object->unk0.unk34.pad;
        delta = D_800E9228[frame];

        if (orientation >= 2) {
            value = -value;
        }

        if (orientation == 1 || orientation == 2) {
            delta = -delta;
        }

        if (orientation & 1) {
            object->unk0.position.vx += value;
            object->unk0.unk28 += delta;
        } else {
            object->unk0.position.vz += value;
            object->unk0.unk24 += delta;
        }

        if (frame == 14) {
            setCubeOrientation(object->unk0.unkF, object->cubeState.orientation);
            goto complete;
        }
    } else if (value == 248) {
        if (frame >= 9) {
            object->unk0.position.vy += 3;

            if (frame == 9) {
                vs_main_memcpy(object->unk14C, object->unk12C, sizeof object->unk14C);
                object->unk0.unk9_0 = 0xC;
            }

            if (frame == 40) {
                func_80099D6C(object->unk0.unkF);
                goto complete;
            }
        }
    } else if (value == 247) {
        object->unk0.position.vy += D_800E9238[frame];
        object->unk0.unk2C = D_800E9248[frame];
        object->unk0.unk2E = D_800E9258[frame];
        object->unk0.unk30 = D_800E9268[frame];

        if (frame == 14) {
            goto complete;
        }
    }

    object->cubeState.animFrame = frame + 1;
    return 1;

complete:
    object->unk0.unk1A = 0;
    return 0;
}

int func_800B13CC(u_int arg0, u_int arg1, int arg2)
{
    int i;
    int var_a3 = 0xBB8;

    for (i = 0; i < 16; ++i) {

        Cube* temp_v1 = vs_battle_cubes[i];

        if ((temp_v1 != NULL) && !(temp_v1->unk0.disabled)
            && !(temp_v1->cubeState.isDestroyed) && (temp_v1->unk0.currentTile.x == arg0)
            && (temp_v1->unk0.currentTile.z == arg1)) {

            int temp_v1_2 = temp_v1->unk0.position.vy;

            if ((arg2 < temp_v1_2) && (temp_v1_2 < var_a3)) {
                var_a3 = temp_v1_2;
            }
        }
    }

    var_a3 -= 128;

    if (var_a3 > 0) {
        var_a3 = 0;
    }

    return var_a3;
}

VS_HIDDEN(func_800AD714);
VS_HIDDEN(func_800AE47C);
VS_HIDDEN(func_800AE828);
VS_HIDDEN(func_800AE4FC);
VS_HIDDEN(func_800AE68C);
VS_HIDDEN(func_800AE6C0);
VS_HIDDEN(func_800AE7D8);
VS_HIDDEN(func_800B07DC);
VS_HIDDEN(func_800B0908);
VS_HIDDEN(func_800B13CC);
VS_HIDDEN(updateActorSfxOverride);
VS_HIDDEN(func_800AEF94);
VS_HIDDEN(D_800E930C);
VS_HIDDEN(D_800E9740);
VS_HIDDEN(D_800E98B4);
VS_HIDDEN(D_800E919C);
VS_HIDDEN(D_800E91AC);
VS_HIDDEN(D_800E9278);
VS_HIDDEN(D_800E92E8);
VS_HIDDEN(D_800E92F0);
VS_HIDDEN(D_800E92F8);
VS_HIDDEN(D_800E9300);

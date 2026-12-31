#include "common.h"
#include "2842CPrivate.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "battleUi.h"
#include "mpd.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/sound.h"
#include "gpu.h"
#include "scratch.h"
#include <abs.h>
#include "src/include/uiTexture.h"
#include <memory.h>
#include <rand.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int* unk0;
    void* unk4;
    short unk8;
    short unkA;
    VECTOR unkC;
    SVECTOR unk1C;
    SVECTOR unk24;
    SVECTOR unk2C;
} func_80092F74_t;

typedef struct {
    int* unk0;
    union {
        u_short u16[2];
        short s16[2];
        int s32;
    } unk4[4];
    int unk14;
    int unk18;
} func_80092F74_t2;

typedef struct {
    int unk0;
    char unk4;
    char unk5;
    u_char unk6;
    char unk7;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
} D_800F1DD8_t2;

typedef struct {
    char unk0;
    u_char unk1;
    char unk2;
    char unk3;
    D_800F1DD8_t2* unk4;
    D_800F1DD8_t2* unk8;
} D_800F1DD8_t;

typedef struct {
    short unk0;
    short unk2;
} func_80092B04_t2;

typedef struct {
    int unk0;
    void* unk4;
    char unk8[0x2C];
} func_80092B04_t;

typedef struct {
    u_short unk0;
    u_short unk2;
    u_short unk4;
    u_short unk6;
    char unk8;
    char unk9;
    char unkA;
    char unkB;
    short unkC;
    char unkE;
    char unkF;
} func_800962E4_t;

typedef struct {
    u_char unk0[0xC];
    u_char unkC;
    u_char unkD;
    u_char unkE;
    u_char unkF;
    u_char unk10;
    u_char unk11;
    u_char unk12;
    u_char unk13;
    u_char unk14;
    u_char unk15;
    u_char unk16[0xA];
} func_80093914_t;

typedef struct {
    u_char unk0[0xC];
    u_char unkC;
    u_char unkD;
    u_char unkE;
    u_char unkF;
    u_char unk10;
    u_char unk11;
    u_char unk12;
    u_char unk13;
    u_char unk14;
    u_char unk15;
    u_char unk16[0xE];
    u_char unk24;
    u_char unk25;
    u_char unk26;
    u_char unk27;
} func_80093914_t2;

typedef struct {
    int geometryOffset;
    char unk4[3];
    u_char delay;
    u_char baseU;
    u_char baseV;
    u_char frameCount;
    u_char columns;
    u_char frameWidth;
    u_char frameHeight;
    u_char tick;
    u_char frame;
    u_char u[4];
    u_char v[4];
} func_80091C6C_t;

typedef struct {
    char unk0[0xF];
    u_char type;
    char unk10[3];
    u_char u2;
    char unk14[3];
    u_char v2;
    u_char u0;
    u_char v0;
    char unk1A[2];
    u_char u1;
    u_char v1;
    char unk1E[5];
    u_char u3;
    char unk24[3];
    u_char v3;
} func_80091C6C_t2;

typedef struct {
    int geometryOffset;
    char unk4[3];
    u_char delay;
    u_char baseU;
    u_char baseV;
    u_char width;
    u_char height;
    u_char currentU;
    u_char currentV;
    u_char windowWidth;
    u_char windowHeight;
    signed char stepU;
    signed char stepV;
    u_char tick;
    char unk13;
    u_char u[4];
    u_char v[4];
} func_80091E10_t;

typedef struct {
    u_char tick;
    u_char frame;
    u_char frameCount;
    u_char columns;
    char unk4[3];
    u_char delay;
    int scrollStep;
    RECT rect;
} func_80091FE8_t;

typedef struct {
    u_char count;
    u_char unk1;
    u_char active;
    u_char unk3;
} func_80092548_t;

typedef struct {
    short size;
    short type;
} func_80092548_t2;

void func_8009121C(void);
void func_800927AC(D_800F1DD8_t*);
int func_80092B04(func_80092B04_t*, int, D_800F1DD8_t*);
void func_80092EDC(func_80092F74_t* arg0);
int func_8009306C(func_80092F74_t* arg0);
int func_80093364(func_80092F74_t* arg0);
int func_8009406C(int, int, int, int);
void func_80094844(short*, D_800F1BAC_t*);
void func_80094AF8(D_800F1BAC_t*);
static void renderActorStatChangeLabel(int, int, D_800F1BAC_t*);
static int renderActorStatChangePrefix(int, int, D_800F1BAC_t*);
static void renderMissLabel(int, int, D_800F1BAC_t*);
static void renderStatusLabel(int, int, D_800F1BAC_t*);
static void renderStatusTextStrike(int, int, int);
static void renderBattleAbilityTimingLabel(int, int, D_800F1BAC_t*);
static void renderChainCountLabel(int, int, D_800F1BAC_t*);
void func_80095C18(int, int);
int func_80096254(int, int);
void* func_800962E4();
void func_8009639C(int);
static void removeLabel(int);
static void renderOffscreenPointer(SVECTOR*, int);
static void renderEquipmentStatChangeLabel(int, int, D_800F1BAC_t*);
static void renderBattleAbilityTimingCue(void);

extern int (*D_800E85CC[])(void*);
extern int (*D_800E85E8[])(func_80092F74_t*, func_80092F74_t2*);
extern int D_800E861C[];
extern short D_800E8634[];
extern RECT D_800E8640[];
D_800F1DD8_t D_800F1DD8[96];
short D_800F2258;
char D_800F225A;
char D_800F225B;
char D_800F2260[16];
short D_800F2270;
short D_800F2272;
int D_800F2274;
short D_800F2278;
short D_800F227A;
short D_800F227C;
short D_800F227E;
SVECTOR D_800F2280;

static char const D_80068EB4[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0x5E,
    0x67, 0x6E, 0x74, 0x79, 0x7C, 0x7E, 0x7F };

void setParticleEffect(int arg0)
{
    MpdRoomSectionB* room = vs_battle_roomData.sectionB;

    if (room != NULL) {
        int sound = -2;

        D_800F1D98[7] = 1;
        D_800F1D98[9] = 1;
        D_800F1D98[8] = 1;
        D_800F1D98[4] = room->unk42;
        D_800F1D98[5] = room->unk36;
        D_800F1DCA = arg0;
        D_800F1DC4 = room->unk3C;
        func_8009121C();
        func_80090B28();

        switch (arg0) {
        case 0:
            break;
        case 1:
            func_8008F29C(
                clamp((room->unk48[1].s16[0] / 128) * (room->unk48[1].s16[1] / 128) / 4,
                    4, 128),
                arg0);
            sound = 21;
            break;
        case 2:
            func_8008F29C(
                clamp((room->unk48[1].s16[0] / 128) * (room->unk48[1].s16[1] / 128) / 4,
                    4, 128),
                arg0);
            break;
        case 3:
            func_8008F30C(
                clamp((room->unk48[1].s16[0] / 128) * (room->unk48[1].s16[1] / 128) / 4,
                    4, 128),
                arg0);
            break;
        case 4:
            func_8008F9A4(
                clamp((room->unk48[1].s16[0] / 128) * (room->unk48[1].s16[1] / 128) / 2,
                    4, 128),
                arg0);
            break;
        }

        if (particleEffectSound != -1) {
            if ((particleEffectSound >= 0) && (particleEffectSound != sound)) {
                vs_main_stopSfx(0x200, particleEffectSound);
            }
            if (sound >= 0) {
                vs_main_playSfxDefault(0x200, sound);
            }

            particleEffectSound = sound;
        }
    } else if (particleEffectSound >= 0) {
        vs_main_stopSfx(0x200, particleEffectSound);
        particleEffectSound = -2;
    }
}

void func_80090EEC(void)
{
    int masks[] = { 0xF, 0x1F, 0x3F, 0x7F };
    MpdRoomSectionB* room = vs_battle_roomData.sectionB;

    if ((room == NULL) || (D_800F1DCA == 0)) {
        return;
    }

    if ((D_800F1BA4 == 0) && (particleEffectDrift != 0)) {
        int changed = 0;

        if ((D_800F1CDC & masks[room->unk3A]) == 0) {
            if ((rand() & 7) < 3) {
                D_800F1D98[7] *= -1;
            }

            D_800F1D98[5] += D_800F1D98[7];
            D_800F1D98[5] &= 0xFFF;
            D_800F1D98[5] = clamp(D_800F1D98[5], room->unk36, room->unk38);
            changed = 1;
        }
        if (((D_800F1CDC + 30) & masks[room->unk46]) == 0) {
            if ((rand() & 7) < 3) {
                D_800F1D98[9] *= -1;
            }

            D_800F1D98[4] += D_800F1D98[9];
            D_800F1D98[4] = clamp(D_800F1D98[4], room->unk42, room->unk44);
            changed = 1;
        }
        if (((D_800F1CDC + 60) & masks[room->unk40]) == 0) {
            if ((rand() & 7) < 3) {
                D_800F1D98[8] *= -1;
            }

            D_800F1DC4 += D_800F1D98[8];
            D_800F1DC4 = clamp(D_800F1DC4, room->unk3C, room->unk3E);
            func_8009121C();
            changed = 1;
        }
        if (changed != 0) {
            func_80090B28();
        }
    }
    switch (D_800F1DCA) {
    case 1:
        func_8008F440();
        break;
    case 2:
        func_8008FDC4();
        break;
    case 3:
        func_80090434();
        break;
    case 4:
        func_8008FAC8();
        break;
    }
}

short clamp(short arg0, int arg1, int arg2)
{
    short var_t0;
    short var_v1;

    if ((arg1 << 0x10) < (arg2 << 0x10)) {
        var_t0 = arg1;
        var_v1 = arg2;
    } else {
        var_t0 = arg2;
        var_v1 = arg1;
    }
    if (arg0 < var_t0) {
        return var_t0;
    }
    if (var_v1 < arg0) {
        return var_v1;
    }
    return arg0;
}

void func_8009121C(void)
{
    short scale;

    D_800F1DC0 = clamp(D_800F1DC4 * 8, 4, D_800F1DC2);
    if (particleEffectSound >= 0) {
        if (D_80068EB4[D_800F1DC4] != 0) {
            vs_main_playSfxDefault(0x200, particleEffectSound);
            vs_main_fadeSfxVolume(0x200, particleEffectSound, D_80068EB4[D_800F1DC4], 8);
        } else {
            vs_main_stopSfx(0x200, particleEffectSound);
        }
    }
    scale = clamp((D_800F1DC4 * 4) + (D_800F1DC4 * 2), 12, 90);
    D_800F1D98[6] = scale + (scale >> 1) + (scale >> 2);
}

void setParticleEffectDrift(int enabled) { particleEffectDrift = enabled; }

void setParticleEffectIntensity(int arg0)
{
    D_800F1DC4 = arg0;
    func_8009121C();
    func_80090B28();
}

void setParticleEffectDirection(int arg0, int arg1)
{
    D_800F1D98[5] = arg0;
    D_800F1D98[4] = arg1;
    func_80090B28();
}

void func_80091378(void)
{
    D_800F1DC0 = 0;
    D_800F1DC2 = 0;
    if (D_800F1DD4 != NULL) {
        vs_main_freeHeap(D_800F1DD4);
    }
    D_800F1DD4 = NULL;
}

int setParticleEffectSound(int arg0)
{
    int temp_s3;

    temp_s3 = particleEffectSound;
    particleEffectSound = arg0;

    if (arg0 >= 0) {
        if (D_80068EB4[D_800F1DC4] != 0) {
            vs_main_playSfxDefault(0x200, (short)arg0);
            vs_main_fadeSfxVolume(0x200, particleEffectSound, D_80068EB4[D_800F1DC4], 8);
        } else {
            vs_main_stopSfx(0x200, (short)arg0);
        }
    }
    return temp_s3;
}

void setBackgroundOffset(int arg0, int arg1)
{
    backgroundOffsetX = arg0;
    backgroundOffsetY = arg1;
}

void renderBackground(BackgroundLayout* arg0, int arg1, int arg2, int arg3)
{
    void* buffer = VS_SCRATCH->nextPrim;
    BackgroundTile* tiles = arg0->tiles;
    int cosStep = rcos(VS_SCRATCH->camera.angles.vz) * 32;
    int sinStep = rsin(VS_SCRATCH->camera.angles.vz) * 32;
    int row;
    int col;
    TILE* background;

    for (row = 0; row < arg0->height * 32; row += 32) {
        int y = row - arg2;
        POLY_GT4* prim = buffer;

        for (col = 0; col < 1024; col += 32) {
            int x = ((col + arg1) & 1023) - 512;
            int screenX = rcos(VS_SCRATCH->camera.angles.vz) * x
                        - rsin(VS_SCRATCH->camera.angles.vz) * y;
            int screenY = rsin(VS_SCRATCH->camera.angles.vz) * x
                        + rcos(VS_SCRATCH->camera.angles.vz) * y;
            BackgroundTile* tile;

            if ((screenX < -64 * ONE) || (screenX > 384 * ONE) || (screenY < -64 * ONE)
                || (screenY > 304 * ONE)) {
                continue;
            }

            tile = &tiles[(row / 32) * arg0->width + (col / 32) % arg0->width];

            if ((tile->uv.w == 0) && (tile->uv.h == 0)) {
                continue;
            }

            setPolyGT4(prim);
            setXY4(prim, screenX / ONE, screenY / ONE, (screenX + cosStep) / ONE,
                (screenY + sinStep) / ONE, (screenX - sinStep) / ONE,
                (screenY + cosStep) / ONE, (screenX + cosStep - sinStep) / ONE,
                (screenY + sinStep + cosStep) / ONE);
            setRGB0(prim, tile->colors[0].r, tile->colors[0].g, tile->colors[0].b);
            setRGB1(prim, tile->colors[1].r, tile->colors[1].g, tile->colors[1].b);
            setRGB2(prim, tile->colors[2].r, tile->colors[2].g, tile->colors[2].b);
            setRGB3(prim, tile->colors[3].r, tile->colors[3].g, tile->colors[3].b);
            setUV4(prim, tile->uv.x, tile->uv.y, tile->uv.x + tile->uv.w, tile->uv.y,
                tile->uv.x, tile->uv.y + tile->uv.h, tile->uv.x + tile->uv.w,
                tile->uv.y + tile->uv.h);
            prim->tpage = arg3 | (tile->colors[1].cd << 7);
            prim->clut = getClut(768, 238);
            buffer += sizeof(POLY_GT4);
            AddPrim(VS_SCRATCH->depthOt + 0x7FF, prim++);
        }
    }

    background = buffer;
    setTile(background);
    setRGB0(background, 0, 0, 0);
    setXY0(background, 0, 0);
    setWH(background, 320, 240);
    AddPrim(VS_SCRATCH->depthOt + 0x7FF, background);
    VS_SCRATCH->nextPrim = background + 1;
}

void func_800918E8(int arg0)
{
    if (particleEffectSound >= 0) {
        if (arg0 != 0) {
            vs_main_fadeSfxVolume(
                0x200, particleEffectSound, D_80068EB4[D_800F1DC4] >> 2, 8);
        } else {
            vs_main_fadeSfxVolume(0x200, particleEffectSound, D_80068EB4[D_800F1DC4], 8);
        }
    }
}

void* func_8009195C(int arg0)
{
    if (vs_battle_roomData.geometrySection != NULL) {
        int v1 = *vs_battle_roomData.geometrySection;
        int* a1 = vs_battle_roomData.geometrySection + 1;
        if ((arg0 >= 0) && (arg0 < v1)) {
            return a1 + (arg0 * 16);
        }
    }
    return NULL;
}

int showGeometryObject(int arg0)
{
    int* temp_v0 = func_8009195C(arg0);
    if (temp_v0 != NULL) {
        *temp_v0 &= ~0x100;
        return 1;
    }
    return 0;
}

int hideGeometryObject(int arg0)
{
    int* temp_v0 = func_8009195C(arg0);
    if (temp_v0 != NULL) {
        *temp_v0 |= 0x100;
        return 1;
    }
    return 0;
}

int swapGeometryFlags(int arg0, int arg1)
{
    int* temp_s0 = func_8009195C(arg0);
    int* temp_a1 = func_8009195C(arg1);

    if ((temp_s0 != NULL) && (temp_a1 != NULL)) {
        int temp_a0 = *temp_s0;
        *temp_s0 = *temp_a1;
        *temp_a1 = temp_a0;
        return 1;
    }
    return 0;
}

int adjustGeometryObjectDepth(int index, int amount)
{
    u_short* object = func_8009195C(index);

    if (object != NULL) {
        object[1] += amount;

        return 1;
    }

    return 0;
}

/**
 * Hides a geometry object from the current view. Cleared by clearCulledGeometry.
 * @param id Geometry object index.
 * @return 1 if the object exists.
 */
int cullGeometryObject(int id)
{
    int* temp_v0 = func_8009195C(id);
    if (temp_v0 != NULL) {
        *temp_v0 |= 0x1000;
        return 1;
    }
    return 0;
}

void func_80091B04(void)
{
    int i;

    for (i = 0; i < D_800F225A; ++i) {
        if ((D_800F1DD8[i].unk0 != 0) && (D_800F1DD8[i].unk1 < 7)
            && (D_800F1DD8[i].unk2 != 0)) {
            D_800F1DD8[i].unk0 = D_800E85CC[D_800F1DD8[i].unk1](D_800F1DD8[i].unk4);
        }
    }

    for (i = 0; i < D_800F225B; ++i) {
        if ((D_800F1DD8[i + 64].unk0 != 0) && (D_800F1DD8[i + 64].unk2 != 0)) {
            D_800F1DD8[i + 64].unk0 =
                func_80092B04((func_80092B04_t*)D_800F1DD8[i + 64].unk4,
                    D_800F1DD8[i + 64].unk1, &D_800F1DD8[i + 64]);
            if (D_800F1DD8[i + 64].unk0 == 0) {
                vs_main_freeHeap(D_800F1DD8[i + 64].unk4);
                D_800F1DD8[i + 64].unk4 = D_800F1DD8[i + 64].unk8;
            }
        }
    }
}

int func_80091C6C(void* data)
{
    func_80091C6C_t* arg0 = data;
    func_80091C6C_t* quad = arg0;
    void* base = vs_battle_roomData.geometrySection;

    if (++arg0->tick > arg0->delay) {
        int u;
        int v;
        func_80091C6C_t2* polygon;

        arg0->tick = 0;

        if (++arg0->frame >= arg0->frameCount) {
            arg0->frame = 0;
        }

        u = arg0->baseU + arg0->frameWidth * (arg0->frame % arg0->columns);
        v = arg0->baseV + arg0->frameHeight * (arg0->frame / arg0->columns);
        polygon = base + arg0->geometryOffset;

        if ((polygon->type & 0x3C) == 0x34) {
            polygon->u0 = arg0->u[0] + u;
            polygon->u1 = arg0->u[1] + u;
            polygon->u2 = arg0->u[2] + u;
            polygon->v0 = arg0->v[0] + v;
            polygon->v1 = arg0->v[1] + v;
            polygon->v2 = arg0->v[2] + v;
        } else {
            polygon->u0 = quad->u[0] + u;
            polygon->u1 = quad->u[1] + u;
            polygon->u2 = quad->u[2] + u;
            polygon->u3 = quad->u[3] + u;
            polygon->v0 = quad->v[0] + v;
            polygon->v1 = quad->v[1] + v;
            polygon->v2 = quad->v[2] + v;
            polygon->v3 = quad->v[3] + v;
        }
    }

    return 1;
}

int func_80091E10(void* data)
{
    func_80091E10_t* arg0 = data;
    func_80091E10_t* quad = arg0;
    void* base = vs_battle_roomData.geometrySection;

    if (++arg0->tick > arg0->delay) {
        int u = arg0->currentU;
        int v = arg0->currentV;
        func_80091C6C_t2* polygon;

        u += arg0->stepU;
        v += arg0->stepV;
        arg0->tick = 0;

        if (u < arg0->baseU) {
            u = arg0->baseU + arg0->width - arg0->windowWidth;
        }

        if (v < arg0->baseV) {
            v = arg0->baseV + arg0->height - arg0->windowHeight;
        }

        if (arg0->baseU + arg0->width < u + arg0->windowWidth) {
            u = arg0->baseU;
        }

        if (arg0->baseV + arg0->height < v + arg0->windowHeight) {
            v = arg0->baseV;
        }

        arg0->currentU = u;
        arg0->currentV = v;
        polygon = base + arg0->geometryOffset;

        if ((polygon->type & 0x3C) == 0x34) {
            polygon->u0 = arg0->u[0] + u;
            polygon->u1 = arg0->u[1] + u;
            polygon->u2 = arg0->u[2] + u;
            polygon->v0 = arg0->v[0] + v;
            polygon->v1 = arg0->v[1] + v;
            polygon->v2 = arg0->v[2] + v;
        } else {
            polygon->u0 = quad->u[0] + u;
            polygon->u1 = quad->u[1] + u;
            polygon->u2 = quad->u[2] + u;
            polygon->u3 = quad->u[3] + u;
            polygon->v0 = quad->v[0] + v;
            polygon->v1 = quad->v[1] + v;
            polygon->v2 = quad->v[2] + v;
            polygon->v3 = quad->v[3] + v;
        }
    }

    return 1;
}

int func_80091FE8(void* data)
{
    func_80091FE8_t* arg0 = data;
    RECT source;
    RECT halfSource;

    if (++arg0->tick > arg0->delay) {
        int destX;
        int destY;
        int halfDestX;
        int halfSourceX;

        arg0->rect.x -= 320;
        arg0->rect.y += 256;
        arg0->tick = 0;

        if (arg0->scrollStep == 0) {
            if (++arg0->frame > arg0->frameCount) {
                arg0->frame = 1;
            }

            setRECT(&source, arg0->rect.x + arg0->rect.w * (arg0->frame % arg0->columns),
                arg0->rect.y + arg0->rect.h * (arg0->frame / arg0->columns), arg0->rect.w,
                arg0->rect.h);
        } else {
            arg0->frame += arg0->scrollStep;

            if (arg0->frame >= arg0->rect.h) {
                arg0->frame = 0;
            }

            setRECT(&source, arg0->rect.x + arg0->rect.w / 2, arg0->rect.y + arg0->frame,
                arg0->rect.w / 2, arg0->rect.h - arg0->frame);
        }

        halfDestX = (arg0->rect.x % 64) / 2 - 64;
        destX = halfDestX + (arg0->rect.x & 0x3C0);
        destY = (arg0->rect.y % 256) / 2 + (arg0->rect.y & 0x100);
        halfSourceX = (source.x % 64) / 2 - 64;
        setRECT(&halfSource, halfSourceX + (source.x & 0x3C0),
            (source.y % 256) / 2 + (source.y & 0x100), source.w / 2, source.h / 2);
        MoveImage(&source, arg0->rect.x, arg0->rect.y);
        MoveImage(&halfSource, destX, destY);

        if (arg0->scrollStep != 0 && arg0->frame != 0) {
            int wrapY;

            source.y = arg0->rect.y;
            source.h = arg0->frame;
            wrapY = arg0->rect.y + arg0->rect.h - arg0->frame;
            destY = (wrapY % 256) / 2 + (wrapY & 0x100);
            halfSource.y = (source.y % 256) / 2 + (source.y & 0x100);
            halfSource.h = source.h / 2;
            MoveImage(&source, arg0->rect.x, wrapY);
            MoveImage(&halfSource, destX, destY);
        }

        arg0->rect.x += 320;
        arg0->rect.y -= 256;
    }

    return 1;
}

int func_800923F8(void* data)
{
    D_800F1DD8_t2* arg0 = data;
    int* base = vs_battle_roomData.geometrySection;
    int* p;
    int delta;
    int ret = 1;

    if (arg0->unk4 != 0) {
        arg0->unk4 = 0;
        arg0->unk14 = arg0->unk1C;
        arg0->unk8 = arg0->unk20;
    }

    arg0->unk14 += arg0->unk8;
    arg0->unk8 += arg0->unkC * 8;
    delta = (arg0->unk14 - arg0->unk18) & 0xFFF;

    if (delta > ONE / 2) {
        delta = ONE - delta;
    }

    if (delta < ABS(arg0->unk8)) {
        arg0->unk8 = -(arg0->unk8 >> arg0->unk10);

        if (ABS(arg0->unk8) < 0x21) {
            arg0->unk14 = arg0->unk18;
            ret = 0;
        }
    }

    p = (void*)base + arg0->unk0;

    if (arg0->unk7 == 1) {
        p[5] = arg0->unk14;
        p[0] |= 0x6000;
    } else if (arg0->unk7 == 2) {
        p[4] = arg0->unk14;
    } else {
        p[6] = arg0->unk14;
    }

    if (ret != 0) {
        return 1;
    }

    delta = arg0->unk1C;
    arg0->unk20 = -arg0->unk20;
    arg0->unk8 = arg0->unk20;
    arg0->unk1C = arg0->unk18;
    arg0->unk18 = delta;
    arg0->unkC = -arg0->unkC;
    return 0;
}

int func_80092540(UNUSED void* arg0) { return 0; }

void func_80092548(void)
{
    int sizes[] = { 24, 20, 32, 0, 0, 0, 36 };
    void* data;
    int count;
    int length;
    int index;
    int consumed;

    D_800F2258 = -1;
    D_800F1D00 = 0;
    D_800F225A = 0;

    if ((int)vs_battle_roomData.header.textureEffectsSectionLen > 0) {
        data = vs_battle_roomData.textureEffectsSection;
        length = vs_battle_roomData.header.textureEffectsSectionLen;
        consumed = 0;
        count = 0;

        while (consumed < length) {
            D_800F1DD8_t2* effect = data;

            if (effect->unk6 < 7 && sizes[effect->unk6] != 0) {
                D_800F1DD8[count].unk4 = effect;
                D_800F1DD8[count].unk0 = effect->unk5 == 0;
                D_800F1DD8[count].unk2 = 1;
                D_800F1DD8[count].unk3 = 0;
                D_800F1DD8[count].unk1 = effect->unk6;
                effect->unk4 = 1;
                consumed += sizes[effect->unk6];
                data += sizes[effect->unk6];
                ++count;
            } else {
                consumed = length;
            }
        }

        D_800F225A = count;
    }

    D_800F225B = 0;

    if ((int)vs_battle_roomData.header.sectionDLen <= 0) {
        return;
    }

    data = vs_battle_roomData.sectionD;
    count = vs_battle_roomData.header.sectionDLen;
    length = 0;

    for (index = 64; length < count; ++index) {
        func_80092548_t* script = data;
        D_800F1DD8_t* entry = &D_800F1DD8[index];
        func_80092548_t2* chunk;
        int size;

        entry->unk0 = script->active;
        entry->unk1 = script->count;
        entry->unk2 = 1;
        entry->unk3 = 0;
        entry->unk4 = data;
        entry->unk8 = data;

        if (entry->unk0 != 0) {
            func_800927AC(entry);
        }

        size = entry->unk1 + 4;

        if ((entry->unk1 & 3) != 0) {
            int alignedSize = entry->unk1 + 8;

            size = alignedSize - (entry->unk1 & 3);
        }

        data += size;
        length += size;

        chunk = data;
        size = chunk->type == 11 ? 4 : chunk->size;

        while (size != 0) {
            data += size;
            length += size;
            chunk = data;
            size = chunk->type == 11 ? 4 : chunk->size;
        }

        length += 4;
        data += 4;
        ++D_800F225B;
    }
}

void func_800927AC(D_800F1DD8_t* arg0)
{
    UNUSED int _[32];
    int i;
    signed char* script;
    func_80092F74_t* elem = vs_main_allocHeap(sizeof *elem * arg0->unk1);
    signed char* ids = (signed char*)arg0->unk4;

    arg0->unk4 = (D_800F1DD8_t2*)elem;
    ids += 4;
    script = ids + arg0->unk1;

    if (arg0->unk1 % 4) {
        script = &script[4 - arg0->unk1 % 4];
    }

    for (i = 0; i < arg0->unk1; ++i, ++elem, ++ids) {
        elem->unk8 = *ids;
        elem->unk4 = script;
        if (elem->unk8 >= 0) {
            int* entry = func_8009195C(elem->unk8);
            elem->unk0 = entry;
            if (entry != NULL) {
                setVector(&elem->unkC, entry[1] * 16, entry[2] * 16, entry[3] * 16);
                setVector(&elem->unk1C, entry[4], entry[5], entry[6]);
            }
        } else {
            elem->unk0 = NULL;
        }
        elem->unkC.pad = 0;
        elem->unk1C.pad = 0;
        if (elem->unk0 == NULL) {
            elem->unk8 = -1;
        }
    }
}

void func_80092914(void) { }

int startRoomTask(int arg0)
{
    if (arg0 < D_800F225A) {
        D_800F1DD8[arg0].unk0 = 1;
        return 1;
    }
    if (arg0 < 0x40) {
        return 0;
    }
    if (arg0 < D_800F225B + 0x40) {
        if ((D_800F1DD8[arg0].unk0 != 0)
            || (D_800F1DD8[arg0].unk4 != D_800F1DD8[arg0].unk8)) {
            vs_main_freeHeap(D_800F1DD8[arg0].unk4);
        }
        D_800F1DD8[arg0].unk0 = 1;
        D_800F1DD8[arg0].unk4 = D_800F1DD8[arg0].unk8;
        func_800927AC(&D_800F1DD8[arg0]);
        return 1;
    }
    return 0;
}

int func_80092A18(void)
{
    int i;

    if (D_800F225B == 0) {
        return 0;
    }

    for (i = 0; i < D_800F225B; ++i) {
        if ((D_800F1DD8[i + 64].unk0 != 0)
            || (D_800F1DD8[i + 64].unk4 != D_800F1DD8[i + 64].unk8)) {
            D_800F1DD8[i + 64].unk0 = 0;
            vs_main_freeHeap(D_800F1DD8[i + 64].unk4);
        }
    }

    if (D_800F2258 != -1) {
        if (vs_battle_roomData.section14 != NULL) {
            vs_main_evictBankSfx(0x200, vs_battle_roomData.section14, D_800F2258);
            D_800F2258 = -1;
        }
    }
    D_800F225B = 0;
    return 1;
}

int func_80092B04(func_80092B04_t* arg0, int arg1, D_800F1DD8_t* arg2)
{
    int i;
    int idle = 0;

    for (i = 0; i < arg1; ++i, ++arg0) {
        if (arg0->unk4 != NULL) {
            while (1) {
                func_80092B04_t2* temp_s0 = arg0->unk4;

                if ((temp_s0->unk0 != 0) && (temp_s0->unk2 < 0xD)) {
                    if (vs_main_stateFlags.unkA8 != 0) {
                        if (temp_s0->unk2 == 0xB) {
                            break;
                        }
                        while (D_800E85E8[temp_s0->unk2](
                                   (func_80092F74_t*)arg0, (func_80092F74_t2*)temp_s0)
                               != 0) { }
                    } else if (D_800E85E8[temp_s0->unk2](
                                   (func_80092F74_t*)arg0, (func_80092F74_t2*)temp_s0)
                               != 0) {
                        break;
                    }
                    arg0->unk4 = (char*)arg0->unk4 + temp_s0->unk0;
                } else {
                    arg0->unk4 = NULL;
                    break;
                }
            }
        } else {
            ++idle;
        }
    }
    return idle != arg1;
}

int func_80092C68(func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    int x = arg0->unkC.vx / 16 - arg1->unk4[0].s16[0];
    int y;
    int z;
    int d;

    arg0->unk24.vx = arg1->unk4[1].u16[1] - ABS(x);
    y = arg0->unkC.vy / 16 - arg1->unk4[0].s16[1];
    arg0->unk24.vy = arg1->unk4[1].u16[1] - ABS(y);
    z = arg0->unkC.vz / 16;
    z -= arg1->unk4[1].s16[0];
    arg0->unk24.vz = arg1->unk4[1].u16[1] - ABS(z);

    d = arg0->unk24.vx;

    if (d > 0) {
        z = arg0->unkC.vx - (arg1->unk4[0].s16[0] << 4);
        if (z < 0) {
            arg0->unk24.vx = -d;
        }
    } else {
        arg0->unk24.vx = 0;
    }

    d = arg0->unk24.vy;

    if (d > 0) {
        if (arg0->unkC.vy - (arg1->unk4[0].s16[1] << 4) < 0) {
            arg0->unk24.vy = -d;
        }
    } else {
        arg0->unk24.vy = 0;
    }

    d = arg0->unk24.vz;

    if (d > 0) {
        if (arg0->unkC.vz - (arg1->unk4[1].s16[0] << 4) < 0) {
            arg0->unk24.vz = -d;
        }
    } else {
        arg0->unk24.vz = 0;
    }

    applyVector(&arg0->unk24, 4, 4, 4, /=);
    arg0->unk24.pad = arg1->unk4[2].u16[0] + 1;
    setVector(
        &arg0->unk2C, (arg0->unk24.vx & 0x1F) - 16, (arg0->unk24.vy & 0x3F) - 32, 0);
    arg0->unk2C.pad = 0;
    return 0;
}

int func_80092E14(func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    setVector(
        &arg0->unk24, arg1->unk4[0].u16[0], arg1->unk4[0].u16[1], arg1->unk4[1].u16[0]);
    arg0->unk24.pad = arg1->unk4[1].u16[1];
    setVector(
        &arg0->unk2C, arg1->unk4[2].u16[0], arg1->unk4[2].u16[1], arg1->unk4[3].u16[0]);
    arg0->unk2C.pad = arg1->unk4[3].u16[1];
    return 0;
}

int func_80092E7C(func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    setVector(&arg0->unkC, arg1->unk4[0].s32, arg1->unk4[1].s32, arg1->unk4[2].s32);
    setVector(&arg0->unk1C, arg1->unk4[3].s32, arg1->unk14, arg1->unk18);
    func_80092EDC(arg0);
    return 0;
}

void func_80092EDC(func_80092F74_t* arg0)
{
    if (arg0->unk8 >= 0) {
        int* temp_v1 = arg0->unk0;
        temp_v1[1] = arg0->unkC.vx / 16;
        temp_v1[2] = arg0->unkC.vy / 16;
        temp_v1[3] = arg0->unkC.vz / 16;

        temp_v1[4] = arg0->unk1C.vx;
        temp_v1[5] = arg0->unk1C.vy;
        temp_v1[6] = arg0->unk1C.vz;
    }
}

int func_80092F6C(UNUSED func_80092F74_t* arg0, UNUSED func_80092F74_t2* arg1)
{
    return 0;
}

int func_80092F74(func_80092F74_t* arg0, UNUSED func_80092F74_t2* arg1)
{
    if (arg0->unk8 >= 0) {
        *arg0->unk0 = 0x100;
    }
    return 0;
}

int func_80092F98(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    showGeometryObject(arg1->unk4[0].s32);
    return 0;
}

int func_80092FBC(func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    int var_a0 = 0;
    func_80092F74_t2* new_var = arg1;

    if (new_var->unk4[0].u16[1] == 1) {
        var_a0 = func_8009306C(arg0);
    } else if (new_var->unk4[0].u16[1] == 2) {
        var_a0 = func_80093364(arg0);
    }

    if (new_var->unk4[0].u16[0] == 0x8000) {
        if (var_a0 == 0) {
            return 0;
        }
    } else {
        ++arg0->unkC.pad;
        if (arg0->unkC.pad >= new_var->unk4[0].u16[0]) {
            arg0->unkC.pad = 0;
            return 0;
        }
    }
    return 1;
}

int func_8009306C(func_80092F74_t* arg0)
{
    int height;

    addVector(&arg0->unkC, &arg0->unk24);
    addVector(&arg0->unk1C, &arg0->unk2C);
    applyVector(&arg0->unk1C, 0xFFF, 0xFFF, 0xFFF, &=);

    height = getTerrainHeight(arg0->unkC.vx / 16, arg0->unkC.vz / 16) << 17;
    height >>= 17;

    if (height < arg0->unkC.vy / 16) {
        ++arg0->unk1C.pad;

        if ((arg0->unk1C.pad < 3) && (arg0->unk24.pad > 0)) {
            int velocity;

            arg0->unkC.vy = height * 16;
            velocity = arg0->unk24.vy / -(ABS(arg0->unk24.pad) + 2);
            arg0->unk24.vx /= 2;
            arg0->unk24.vz /= 2;
            applyVector(&arg0->unk2C, 2, 2, 2, /=);
            arg0->unk24.vy = velocity;
        } else {
            arg0->unk1C.pad = 0;
            return 0;
        }
    }

    if (arg0->unk24.pad != 0) {
        arg0->unk24.vx -= (arg0->unk24.vx * arg0->unk24.pad) / 16;
        arg0->unk24.vz -= (arg0->unk24.vz * arg0->unk24.pad) / 16;
    }

    arg0->unk24.vy += 16;

    if (arg0->unk2C.pad != 0) {
        applyVector(&arg0->unk2C, (arg0->unk2C.vx * arg0->unk2C.pad) / 16,
            (arg0->unk2C.vy * arg0->unk2C.pad) / 16,
            (arg0->unk2C.vz * arg0->unk2C.pad) / 16, -=);
    }

    func_80092EDC(arg0);
    return 1;
}

int func_80093364(func_80092F74_t* arg0)
{
    addVector(&arg0->unkC, &arg0->unk24);
    addVector(&arg0->unk1C, &arg0->unk2C);
    applyVector(&arg0->unk1C, 0xFFF, 0xFFF, 0xFFF, &=);

    if (arg0->unk24.pad != 0) {
        applyVector(&arg0->unk24, (arg0->unk24.vx * arg0->unk24.pad) / 16,
            (arg0->unk24.vy * arg0->unk24.pad) / 16,
            (arg0->unk24.vz * arg0->unk24.pad) / 16, -=);
    }

    if (arg0->unk2C.pad != 0) {
        applyVector(&arg0->unk2C, (arg0->unk2C.vx * arg0->unk2C.pad) / 16,
            (arg0->unk2C.vy * arg0->unk2C.pad) / 16,
            (arg0->unk2C.vz * arg0->unk2C.pad) / 16, -=);
    }

    func_80092EDC(arg0);
    return 0;
}

int func_8009352C(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    if (vs_battle_roomData.section14 != NULL) {
        if ((arg1->unk4[0].u16[0] == 0) || (D_800F1D00 != 0)) {
            vs_main_playBankSfxDefault(
                0x200, vs_battle_roomData.section14, arg1->unk4[0].u16[1]);
        } else {
            vs_main_playBankSfx(
                0x200, vs_battle_roomData.section14, arg1->unk4[0].u16[1], 0x80, 0);
        }
        D_800F2258 = arg1->unk4[0].u16[1];
    }
    return 0;
}

int func_800935B8(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    if (vs_battle_roomData.section14 != NULL) {
        vs_main_evictBankSfx(0x200, vs_battle_roomData.section14, arg1->unk4[0].u16[1]);
        D_800F2258 = -1;
    }
    return 0;
}

int func_800935F8(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    startRoomTask(arg1->unk4[0].s32);
    return 0;
}

int func_8009361C(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    hideGeometryObject(arg1->unk4[0].s32);
    return 0;
}

int func_80093640(UNUSED func_80092F74_t* arg0, func_80092F74_t2* arg1)
{
    if (D_800F1DD8[arg1->unk4[0].s32 + 0x40].unk0 != 0) {
        vs_main_freeHeap(D_800F1DD8[arg1->unk4[0].s32 + 0x40].unk4);
        D_800F1DD8[arg1->unk4[0].s32 + 0x40].unk4 =
            D_800F1DD8[arg1->unk4[0].s32 + 0x40].unk8;
        D_800F1DD8[arg1->unk4[0].s32 + 0x40].unk0 = 0;
    }
    return 0;
}

int func_800936F0(UNUSED func_80092F74_t* arg0, UNUSED func_80092F74_t2* arg1)
{
    return 0;
}

int toggleRoomTaskPaused(int arg0)
{
    if (arg0 < D_800F225A) {
        D_800F1DD8[arg0].unk2 = D_800F1DD8[arg0].unk2 < 1U;
        return 1;
    }
    if ((arg0 >= 0x40) && (arg0 < (D_800F225B + 0x40))) {
        D_800F1DD8[arg0].unk2 = D_800F1DD8[arg0].unk2 < 1U;
        return 1;
    }
    return 0;
}

int isRoomTaskRunning(int arg0) { return D_800F1DD8[arg0].unk0; }

void finishRoomTask(int arg0)
{
    D_800F1DD8_t2* temp_a2;
    int temp_a1;
    int temp_v0;
    int* temp_v1;

    if (arg0 < 0x40) {
        void* a0;
        if (D_800F1DD8[arg0].unk1 == 6) {
            temp_a2 = D_800F1DD8[arg0].unk4;
            a0 = (void*)vs_battle_roomData.geometrySection;
            if (D_800F1DD8[arg0].unk0 != 0) {
                temp_v1 = a0 + temp_a2->unk0;
                temp_v1[5] = temp_a2->unk18;
                temp_v1[0] = (temp_v1[0] | 0x6000);
                temp_v0 = -temp_a2->unk20;
                temp_a1 = temp_a2->unk1C;
                temp_a2->unk20 = temp_v0;
                temp_a2->unk8 = temp_v0;
                temp_a2->unk1C = temp_a2->unk18;
                temp_a2->unk18 = temp_a1;
                temp_a2->unkC = -temp_a2->unkC;
                D_800F1DD8[arg0].unk0 = 0;
            }
        }
    }
}

void func_80093824(int arg0)
{
    int temp_a1;
    D_800F1DD8_t2* temp_a2;
    int temp_v0;
    int* temp_a0;

    temp_a2 = (D_800F1DD8_t2*)D_800F1DD8[arg0].unk4;
    temp_a0 = (void*)vs_battle_roomData.geometrySection + temp_a2->unk0;

    if (temp_a2->unk7 == 2) {
        temp_a0[4] = temp_a2->unk18;
    } else {
        temp_a0[6] = temp_a2->unk18;
    }
    temp_v0 = -temp_a2->unk20;
    temp_a1 = temp_a2->unk1C;
    temp_a2->unk20 = temp_v0;
    temp_a2->unk8 = temp_v0;
    temp_a2->unk1C = temp_a2->unk18;
    temp_a2->unk18 = temp_a1;
    temp_a2->unkC = -temp_a2->unkC;
}

void func_800938AC(int arg0)
{
    if ((D_800F2258 != -1) && (vs_battle_roomData.section14 != NULL)) {
        if (arg0 != 0) {
            vs_main_fadeBankSfxVolume(
                0x200, vs_battle_roomData.section14, D_800F2258, 0x20, 8);
        } else {
            vs_main_fadeBankSfxVolume(
                0x200, vs_battle_roomData.section14, D_800F2258, 0x7F, 8);
        }
    }
}

void func_80093914(int arg0)
{
    int* base = vs_battle_roomData.geometrySection;
    int* entry = func_8009195C(arg0);
    int* block;
    int n0;
    int n1;
    func_80093914_t* t;
    func_80093914_t2* q;
    int i;
    u_char tmp;

    if (entry == NULL) {
        return;
    }
    block = (int*)((u_char*)base + entry[7]);
    n0 = block[0];
    n1 = block[1];
    block += 2;
    t = (func_80093914_t*)block;
    for (i = 0; i < n0; ++i, ++t) {
        tmp = t->unkC;
        t->unkC = t->unkD;
        t->unkD = tmp;
        tmp = t->unk10;
        t->unk10 = t->unk11;
        t->unk11 = tmp;
        tmp = t->unk14;
        t->unk14 = t->unk15;
        t->unk15 = tmp;
    }
    q = (func_80093914_t2*)t;
    for (i = 0; i < n1; ++i, ++q) {
        tmp = q->unkC;
        q->unkC = q->unkD;
        q->unkD = tmp;
        tmp = q->unk10;
        q->unk10 = q->unk11;
        q->unk11 = tmp;
        tmp = q->unk14;
        q->unk14 = q->unk15;
        q->unk15 = tmp;
        tmp = q->unk24;
        q->unk24 = q->unk25;
        q->unk25 = tmp;
    }
}

void func_80093A14(void)
{
    D_800F1D00 = 1;
    if ((D_800F2258 != -1) && (vs_battle_roomData.section14 != NULL)) {
        vs_main_fadeBankSfxVolume(
            0x200, vs_battle_roomData.section14, D_800F2258, 0x7F, 0);
    }
}

void func_80093A70(void)
{
    if (D_800F2258 != -1) {
        if (vs_battle_roomData.section14 != 0) {
            vs_main_playBankSfxDefault(0x200, vs_battle_roomData.section14, D_800F2258);
        }
    }
}

void func_80093AB4(void)
{
    D_800F2270 = 0;
    D_800F2272 = 0;
    D_800F227E = 0;
    D_800F2278 = 0;
    D_800F227A = 0;
    vs_main_bzero(D_800F1BAC, sizeof *D_800F1BAC);
}

int func_80093B04(SVECTOR* arg0)
{
    func_800962E4_t* temp_v0;

    temp_v0 = func_800962E4();
    temp_v0->unkB = 0;
    temp_v0->unk8 = 3;
    temp_v0->unk0 = arg0->vx;
    temp_v0->unk2 = arg0->vy;
    temp_v0->unk4 = arg0->vz;
    ++D_800F227E;
    return 0;
}

#include "battleUiTables.h"

int func_80093B68(int arg0, int arg1, u_int arg2, int arg3)
{
    SVECTOR position;
    int limb;
    int i;
    int count;
    int frame;
    int flags;
    int result;
    int amount;
    D_800F1BAC_t* p;

    if (arg1 != -1) {
        limb = findBoneIndex(arg0, arg1, 2);

        if (limb < 0) {
            return -2;
        }
    } else {
        limb = 255;
    }

    i = 0;
    count = 0;
    frame = 0;

    for (p = *D_800F1BAC; i < D_800F227E; ++i, ++p) {
        if ((p->unk8.u8[0] == 1) && (p->unk8.u8[1] == arg0) && (p->unk0.pad >= 0)) {
            frame = p->unkB;
            ++count;
        }
    }

    i = 0;
    flags = 0;

    for (p = *D_800F1BAC; i < D_800F227E; ++i, ++p) {
        if ((p->unk8.u8[0] == 1) && (p->unk8.u8[1] == arg0) && (p->unkA == limb)
            && (p->unk0.pad == count - 1)) {
            flags = 128;
            break;
        }
    }

    p = func_800962E4();

    if (limb != 255) {
        result = func_800A1AF8(arg0, limb, &p->unk0, 2);
    } else {
        result = getActorPoint(arg0, 255, &p->unk0, 2);
    }

    if (result != 0) {
        return -2;
    }

    if (arg3 & 128) {
        if (getActorScreenPoint(arg0, 251, &position, 0) != 0) {
            return 0;
        }

        if (position.vx > 320u) {
            return 0;
        }

        if (position.vy > 240u) {
            return 0;
        }
    }

    arg3 &= 127;

    if (getActorPoint(arg0, 251, &position, 0) != 0) {
        return -2;
    }

    p->unk10 = ONE;
    p->unk12 = ONE;
    applyVector(&p->unk0, position.vx, position.vy, position.vz, -=);
    p->unk8.u8[0] = 1;
    p->unk0.pad = count;
    p->unkB = frame;
    p->unk8.u8[1] = arg0;
    p->unkA = limb;
    p->unkE = arg3 | flags;
    amount = arg2 & 0x7FFF;

    if (amount > 999) {
        p->unkC = 999 | ((arg2 >> 16) & 0x8000);
    } else {
        p->unkC = amount | ((arg2 >> 16) & 0x8000);
    }

    sprintf(p->displayText, "%d", p->unkC & 0x7FFF);
    p->displayTextLen = strlen(p->displayText);
    ++D_800F227E;
    return 0;
}

int renderBattleAbilityTimingResult(int arg0)
{
    UNUSED int _[2];
    D_800F1BAC_t* p = *D_800F1BAC;
    int i;

    for (i = 0; i < D_800F227E; ++i, ++p) {
        if (p->unk8.u16 == 4) {
            removeLabel(i);
            break;
        }
    }

    p = func_800962E4();
    p->unkB = 0;
    p->unk8.u8[0] = 4;
    p->unk8.u8[1] = 0;
    p->unkC = arg0;
    p->displayTextLen = rand() & 7;
    ++D_800F227E;
    return 0;
}

int func_80093F24(int arg0)
{
    D_800F1BAC_t* p = *D_800F1BAC;
    D_800F1BAC_t* q;
    int i;

    for (i = 0; i < D_800F227E; ++i, ++p) {
        if (p->unk8.u16 == 5) {
            removeLabel(i);
            break;
        }
    }

    if (arg0 == 0) {
        return 0;
    }

    q = func_800962E4();
    q->unk8.u8[0] = 5;
    q->unkB = 0;
    q->unk8.u8[1] = 0;
    q->unkC = arg0;
    if (q->unkC >= 1000) {
        q->unkC = 999;
    }
    ++D_800F227E;
    return 0;
}

int func_80093FEC(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    int var_s1;

    for (i = 0, var_s1 = 1; i < 29; ++i, var_s1 <<= 1) {
        if (arg2 & var_s1) {
            func_8009406C(arg0, 0xFB, i, arg3);
        }
    }
    return 0;
}

int func_8009406C(int arg0, int arg1, int arg2, int arg3)
{
    SVECTOR sp10;
    int i = 0;
    int found = 0;
    int frame = 0;
    int kind = 0;
    D_800F1BAC_t* p = *D_800F1BAC;

    for (; i < D_800F227E; ++i, ++p) {
        if ((p->unk8.u8[0] == 2) && (p->unk8.u8[1] == arg0)) {
            frame = p->displayTextLen + 0xC;
            if (p->unk0.pad >= 0) {
                kind = p->unkB;
                ++found;
            }
        }
    }

    p = func_800962E4();
    if (arg3 & 0x80) {
        if (getActorScreenPoint(arg0, actorPointAboveHead, &sp10, 0) != 0) {
            return 0;
        }
        if ((u_short)sp10.vx >= 0x141) {
            return 0;
        }
        if ((u_short)sp10.vy >= 0xF1) {
            return 0;
        }
    }
    arg3 &= 0x7F;
    p->unk8.u8[0] = 2;
    setVector(&p->unk0, 0, 0, 0);
    p->unk0.pad = found;
    if (frame < 0x25) {
        p->displayTextLen = frame;
    } else {
        p->displayTextLen = 0;
    }
    p->unkB = kind;
    p->unk8.u8[1] = arg0;
    p->unkA = arg1;
    p->unkE = arg3;
    p->unkC = arg2;
    ++D_800F227E;
    return 0;
}

void func_800941FC(void)
{
    long p;
    D_800F1BAC_t* label;
    int removed;
    int i;

    if (D_800F2272 > 0) {
        --D_800F2272;
        renderBattleAbilityTimingCue();
    }

    if (D_800F1BA4 == 0) {
        D_800F2278 += vs_gametime_vblanksPerFrame / 2;
    }

    if (D_800F2278 > 20) {
        label = *D_800F1BAC;
        D_800F2278 = 0;

        for (i = 0; i < D_800F227E; ++i, ++label) {
            if (label->unk8.u8[0] == 6 && --label->unk0.pad == -1) {
                for (p = 0; p < i; ++p) {
                    if ((*D_800F1BAC)[p].unk8.u8[0] == 6) {
                        (*D_800F1BAC)[p].unk12 += 10;
                    }
                }
            }
        }
    }

    removed = 0;
    label = *D_800F1BAC;
    D_800F227C = 0;

    for (i = 0; i < D_800F227E; ++i, ++label) {
        SVECTOR position;
        short screen[2];
        long flag;
        int visible;

        if (label->unk8.u8[0] == 0) {
            continue;
        }

        if (label->unk8.u8[0] < 3) {
            if (getActorPoint(label->unk8.u8[1], 251, &position, 0) != 0) {
                label->unk8.u8[0] = 0;
                ++removed;
                continue;
            }

            if (position.vy > 0) {
                position.vy = 0;
            }

            addVector(&position, &label->unk0);
            visible = RotTransPers(&position, (long*)screen, &p, &flag);

            if (screen[0] < 32) {
                screen[0] = 32;
            }

            if (screen[0] > 288) {
                screen[0] = 288;
            }

            if (screen[1] < 40) {
                screen[1] = 40;
            }

            if (screen[1] > 200) {
                screen[1] = 200;
            }
        } else if (label->unk8.u8[0] == 3) {
            visible = RotTransPers(&label->unk0, (long*)screen, &p, &flag);
        } else {
            visible = 1;
        }

        if (visible <= 0) {
            label->unk8.u8[0] = 0;
            ++removed;
            continue;
        }

        switch (label->unk8.u8[0]) {
        case 1:
            if (label->unk0.pad <= 0) {
                label->unkE &= 0x7F;
                screen[1] += 8;
                func_80094844(screen, label);

                if (label->unkE == 2) {
                    renderMissLabel(screen[0], screen[1], label);
                } else {
                    renderActorStatChangeLabel(screen[0], screen[1], label);
                }

                label->unkB += vs_gametime_vblanksPerFrame / 2;

                if (label->unkB >= 10) {
                    label->unk0.pad = -1;
                }

                if (label->unkB >= 31) {
                    label->unk8.u8[0] = 0;
                    ++removed;
                }
                break;
            }

            screen[1] += 8;
            func_80094844(screen, label);

            if (label->unkE & 0x80) {
                label->unkE &= 0x7F;
                func_80094AF8(label);
                break;
            }

            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 10) {
                func_80094AF8(label);
            }
            break;
        case 2:
            if (label->unk0.pad <= 0) {
                screen[1] -= label->displayTextLen;

                if (label->unk8.u8[1] != 0 || D_800F227A == 0) {
                    if (label->unkE == 2) {
                        renderMissLabel(screen[0], screen[1], label);
                    } else {
                        renderStatusLabel(screen[0], screen[1], label);
                    }
                }

                label->unkB += vs_gametime_vblanksPerFrame / 2;

                if (label->unkB >= 10) {
                    label->unk0.pad = -1;
                }

                if (label->unkB >= 31) {
                    label->unk8.u8[0] = 0;
                    ++removed;
                }
                break;
            }

            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 10) {
                func_80094AF8(label);
            }
            break;
        case 3:
            renderMissLabel(screen[0], screen[1], label);
            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 31) {
                label->unk8.u8[0] = 0;
                ++removed;
            }
            break;
        case 4:
            renderBattleAbilityTimingLabel(44, 48, label);
            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 46) {
                label->unk8.u8[0] = 0;
                ++removed;
            }
            break;
        case 5:
            renderChainCountLabel(44, 64, label);
            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 91) {
                label->unk8.u8[0] = 0;
                ++removed;
            }
            break;
        case 6:
            if (label->unk0.pad >= 0) {
                break;
            }

            renderEquipmentStatChangeLabel(8, 172, label);

            if (D_800F1BA4 != 0) {
                break;
            }

            label->unkB += vs_gametime_vblanksPerFrame / 2;

            if (label->unkB >= 61) {
                label->unk8.u8[0] = 0;
                ++removed;
            }
            break;
        case 0:
        case 7:
            break;
        }
    }

    if (removed > 0) {
        func_8009639C(removed);
    }
}

void func_80094844(short* pos, D_800F1BAC_t* label)
{
    int i;

    if (label->unk10 == ONE && label->unk12 == ONE) {
        label->unk10 = 0;
        label->unk12 = 0;

        if (D_800F227C > 0) {
            int x;
            int y;

            for (i = 0; i < D_800F227C; ++i) {
                x = pos[0] - D_800F1CBC[i].vx;
                y = pos[1] - D_800F1CBC[i].vy;

                if (ABS(x) < 24 && ABS(y) < 10) {
                    break;
                }
            }

            if (i != D_800F227C) {
                int j;
                int dx;
                int dy;

                i = 0;

                for (dy = 0; dy < 48; dy += 8) {
                    for (dx = 0; dx < 32; dx += 8) {
                        for (j = 0; j < D_800F227C; ++j) {
                            y = pos[1] + dy - D_800F1CBC[j].vy;

                            if (ABS(y) < 10) {
                                x = pos[0] + dx - D_800F1CBC[j].vx;

                                if (ABS(x) < 24) {
                                    break;
                                }
                            }
                        }

                        if (j == D_800F227C) {
                            i = 1;
                            goto done;
                        }

                        for (j = 0; j < D_800F227C; ++j) {
                            y = pos[1] + dy - D_800F1CBC[j].vy;

                            if (ABS(y) < 10) {
                                x = pos[0] - dx - D_800F1CBC[j].vx;

                                if (ABS(x) < 24) {
                                    break;
                                }
                            }
                        }

                        if (j == D_800F227C) {
                            i = 1;
                            dx = -dx;
                            goto done;
                        }
                    }
                }

            done:
                if (i) {
                    label->unk10 = dx;
                    label->unk12 = dy;
                }
            }
        }
    }

    pos[0] += label->unk10;
    pos[1] += label->unk12;
    D_800F1CBC[D_800F227C].vx = pos[0];
    D_800F1CBC[D_800F227C].vy = pos[1];

    if (pos[0] < 32) {
        pos[0] = 32;
    }

    if (pos[0] > 288) {
        pos[0] = 288;
    }

    if (pos[1] > 200) {
        pos[1] = 200;
    }

    ++D_800F227C;
}

void func_80094AF8(D_800F1BAC_t* arg0)
{
    arg0->unkB = 0;
    --arg0->unk0.pad;
}

static void renderActorStatChangeLabel(int x, int y, D_800F1BAC_t* label)
{
    CVECTOR colors[] = { { 128, 128, 128, 0 }, { 0, 128, 0, 0 }, { 128, 0, 128, 0 },
        { 0, 128, 128, 0 } };
    signed char bounce[] = { 0, -6, -12, -14, -16, -10, -5, -1, 0, -3, -6, -7, -8, -5, -3,
        -1, 0, -2, -1, 0 };
    int frame = 15;
    int color;
    int offset;
    int i;
    POLY_FT4* prim;

    if (label->unkE >= 3) {
        if (!(label->unkC & 0x8000)) {
            y -= label->unkB >> 1;
        } else {
            y += label->unkB >> 1;
        }

        i = renderActorStatChangePrefix(x, y, label);
        color = 0;
        offset = 0;
    } else {
        if (label->unkB < 16) {
            frame = label->unkB;
        }

        color = (label->unkE & 1) << 1;
        i = label->displayTextLen * 3;

        if (!(label->unkC & 0x8000)) {
            offset = bounce[frame];
            ++color;
        } else {
            offset = bounce[frame + 4];
        }
    }

    x += i - 6;
    prim = VS_SCRATCH->nextPrim;

    for (i = label->displayTextLen - 1; i >= 0; --i, x -= 6) {
        int digitY = y + offset;

        offset /= 2;

        if (x + 8 >= 328u) {
            continue;
        }

        setPolyFT4(prim);
        setXY4(prim, x, digitY - 6, x + 8, digitY - 6, x, digitY + 6, x + 8, digitY + 6);
        setShadeTex(prim, 0);
        setRGB0(prim, colors[color].r, colors[color].g, colors[color].b);
        setUV4(prim, (label->displayText[i] - '0') * 8 + vs_uiU(digitLarge),
            vs_uiV(digitLarge),
            (label->displayText[i] - '0') * 8 + vs_uiU(digitLarge) + 8,
            vs_uiV(digitLarge), (label->displayText[i] - '0') * 8 + vs_uiU(digitLarge),
            vs_uiV2(digitLarge),
            (label->displayText[i] - '0') * 8 + vs_uiU(digitLarge) + 8,
            vs_uiV2(digitLarge));
        vs_uiSetTPage(prim, 0, tex0);
        vs_uiSetClut(prim, digitLarge);
        AddPrim(VS_SCRATCH->depthOt - 5, prim++);
    }

    VS_SCRATCH->nextPrim = prim;
}

static int renderActorStatChangePrefix(int x, int y, D_800F1BAC_t* label)
{
    RECT const* rect = &D_80068FAC[D_800E861C[label->unkE - 3]];
    POLY_FT4* prim = VS_SCRATCH->nextPrim;
    int sign = label->unkC;
    int halfWidth = (label->displayTextLen * 6 + rect->w + 12) / 2;

    x -= halfWidth;
    setPolyFT4(prim);
    setXY4(prim, x, y - 6, x + rect->w, y - 6, x, y + 6, x + rect->w, y + 6);
    setShadeTex(prim, 1);
    setUV4(prim, rect->x, rect->y, rect->x + rect->w, rect->y, rect->x, rect->y + 12,
        rect->x + rect->w, rect->y + 12);
    vs_uiSetTPage(prim, 0, tex1);
    vs_uiSetClutAt(prim, VS_UI_CLUT_11);
    sign = (sign & 0x8000) ? 0 : 8;
    AddPrim(VS_SCRATCH->depthOt - 5, prim++);
    x += rect->w + 4;
    setPolyFT4(prim);
    setXY4(prim, x, y - vs_uiH(fontMinus) / 2, x + vs_uiW(fontMinus),
        y - vs_uiH(fontMinus) / 2, x, y + vs_uiH(fontMinus) / 2, x + vs_uiW(fontMinus),
        y + vs_uiH(fontMinus) / 2);
    setUV4(prim, sign + vs_uiU(fontMinus), vs_uiV(fontMinus), sign + vs_uiU2(fontMinus),
        vs_uiV(fontMinus), sign + vs_uiU(fontMinus), vs_uiV2(fontMinus),
        sign + vs_uiU2(fontMinus), vs_uiV2(fontMinus));
    vs_uiSetTPage(prim, 0, tex0);
    vs_uiSetClut(prim, fontMinus);
    setShadeTex(prim, 1);
    AddPrim(VS_SCRATCH->depthOt - 5, prim++);
    VS_SCRATCH->nextPrim = prim;
    return halfWidth;
}

static void renderMissLabel(int x, int y, D_800F1BAC_t* label)
{
    POLY_FT4* prim;
    int step;
    int y0;
    int y1;
    int i;

    if (label->unkB < 4) {
        step = label->unkB;
    } else if (label->unkB >= 27) {
        step = 30 - label->unkB;
    } else {
        step = 4;
    }

    x -= 16;
    y0 = y - D_800E8634[step];
    y1 = y + D_800E8634[step];
    prim = VS_SCRATCH->nextPrim;

    for (i = 0; i < 4; ++i) {
        if ((x < 320) && ((x + D_800E8640[i].w) >= 0)) {
            setPolyFT4(prim);
            setXY4(prim, x, y0, x + D_800E8640[i].w, y0, x, y1, x + D_800E8640[i].w, y1);
            setShadeTex(prim, 1);
            setUV4(prim, D_800E8640[i].x, D_800E8640[i].y,
                D_800E8640[i].x + D_800E8640[i].w, D_800E8640[i].y, D_800E8640[i].x,
                D_800E8640[i].y + 10, D_800E8640[i].x + D_800E8640[i].w,
                D_800E8640[i].y + 10);
            setSemiTrans(prim, 1);
            vs_uiSetTPage(prim, 0, tex0);
            vs_uiSetClutAt(prim, VS_UI_CLUT_2);
            AddPrim(VS_SCRATCH->depthOt - 5, prim++);
        }

        x += D_800E8640[i].w;
    }

    VS_SCRATCH->nextPrim = prim;
}

static void renderStatusLabel(int x, int y, D_800F1BAC_t* label)
{
    short slide[] = { 32, 14, 6, 2 };
    short fade[] = { 5, 9, 13, 15 };
    RECT const* rects[2];
    int step;
    int width;
    int i;
    POLY_FT4* prim;

    if (D_800690B4[label->unkC].count == 0) {
        return;
    }

    if (label->unkB < 4) {
        step = label->unkB;

        if (!(label->unkE & 1)) {
            x += slide[step];
        }
    } else if (label->unkB < 6) {
        step = 5;
    } else if (label->unkB >= 27) {
        step = 30 - label->unkB;

        if (!(label->unkE & 1)) {
            x -= slide[step];
        }
    } else {
        step = 4;

        if (label->unkB >= 25) {
            step = 5;
        }
    }

    if ((label->unkE & 1) && (label->unkB >= 15)) {
        width = label->unkB - 15;

        if (width > 4) {
            width = 4;
        }

        renderStatusTextStrike(x, y, width);
    }

    width = 0;

    for (i = 0; i < D_800690B4[label->unkC].count; ++i) {
        rects[i] = &D_80068FAC[D_800690B4[label->unkC].labels[i]];
        width += rects[i]->w;
    }

    x -= width / 2;

    if (label->unkE & 1) {
        width = 0;
    } else {
        width = D_800690B4[label->unkC].color;
    }

    prim = VS_SCRATCH->nextPrim;

    for (i = 0; i < D_800690B4[label->unkC].count; ++i) {
        if (x < 320 && x + rects[i]->w >= 0) {
            setPolyFT4(prim);
            setXY4(
                prim, x, y - 6, x + rects[i]->w, y - 6, x, y + 6, x + rects[i]->w, y + 6);
            setShadeTex(prim, 0);

            if (step == 5) {
                setRGB0(prim, D_80069134[width].r / 2 + 96, D_80069134[width].g / 2 + 96,
                    D_80069134[width].b / 2 + 96);
            } else if (step == 4) {
                setRGB0(prim, D_80069134[width].r / 2, D_80069134[width].g / 2,
                    D_80069134[width].b / 2);
            } else {
                setRGB0(prim, D_80069134[width].r * fade[step] / 32,
                    D_80069134[width].g * fade[step] / 32,
                    D_80069134[width].b * fade[step] / 32);
            }

            setUV4(prim, rects[i]->x, rects[i]->y, rects[i]->x + rects[i]->w, rects[i]->y,
                rects[i]->x, rects[i]->y + 12, rects[i]->x + rects[i]->w,
                rects[i]->y + 12);
            setSemiTrans(prim, 1);

            if (step != 4) {
                vs_uiSetTPage(prim, 1, tex1);
                vs_uiSetClutAt(prim, VS_UI_CLUT_8);
            } else {
                vs_uiSetTPage(prim, 0, tex1);
                vs_uiSetClutAt(prim, VS_UI_CLUT_11);
            }

            AddPrim(VS_SCRATCH->depthOt - 5, prim++);
        }

        x += rects[i]->w;
    }

    VS_SCRATCH->nextPrim = prim;
}

static void renderStatusTextStrike(int x, int y, int frame)
{
    vs_Scratch* p = VS_SCRATCH;
    POLY_FT4* prim = (POLY_FT4*)p->nextPrim;

    setlen(prim, 9);
    setcode(prim, 0x2C);
    x -= 8;
    frame <<= 4;
    setXY4(prim, x, y - 5, x + 16, y - 5, x, y + 5, x + 16, y + 5);
    setUV4(prim, frame + vs_uiU(statusTextStrike), vs_uiV(statusTextStrike),
        frame + vs_uiU2(statusTextStrike), vs_uiV(statusTextStrike),
        frame + vs_uiU(statusTextStrike), vs_uiV2(statusTextStrike),
        frame + vs_uiU2(statusTextStrike), vs_uiV2(statusTextStrike));
    prim->tpage = 0x17;
    prim->clut = 0x373E;
    setShadeTex(prim, 1);
    AddPrim(p->depthOt - 5, prim++);
    p->nextPrim = prim;
}

static void renderBattleAbilityTimingLabel(int x, int y, D_800F1BAC_t* label)
{
    char* timing[] = { "$TOO   FAST!", "$FAST!", "", "$SLOW!", "$TOO   SLOW!" };
    char* success[] = { "$COOL!", "$GOOD!", "$EXCELLENT!", "$RIGHT   ON!", "$PERFECT!",
        "$WELL   TIMED!", "$NICE!", "$GREAT!" };
    short offsets[] = { 64, 16, 4, 1 };
    int colors[] = { vs_getRGB888(0, 128, 128), vs_getRGB888(32, 128, 96),
        vs_getRGB888(64, 128, 64), vs_getRGB888(96, 128, 32), vs_getRGB888(128, 128, 0) };
    int step;

    if (label->unkB < 4) {
        step = label->unkB;
        x -= offsets[step];
    } else if (label->unkB >= 42) {
        step = 45 - label->unkB;
        x -= offsets[step];
    }

    if (label->unkC != 2) {
        vs_battle_renderTextRawColor(timing[label->unkC], vs_getXY_2(x, y),
            colors[label->unkC], VS_SCRATCH->depthOt - 4);
    } else {
        vs_battle_renderTextRawColor(success[label->displayTextLen], vs_getXY_2(x, y),
            vs_getRGB888(64, 128, 64), VS_SCRATCH->depthOt - 4);
    }
}

static void renderChainCountLabel(int x, int y, D_800F1BAC_t* label)
{
    char text[16];
    short offsets[] = { 64, 16, 4, 1 };

    if ((label->unkB < 4) && (label->unkC == 1)) {
        x -= offsets[label->unkB];
    } else if (label->unkB >= 87) {
        x -= offsets[90 - label->unkB];
    }

    if (label->unkC == 1) {
        sprintf(text, "$1 CHAIN");
    } else {
        sprintf(text, "$%d CHAINS", label->unkC);
    }

    vs_battle_renderTextRawColor(
        text, vs_getXY_2(x, y), vs_getRGB888(160, 64, 16), VS_SCRATCH->depthOt - 4);
}

void func_80095B70(int arg0) { D_800F2270 = arg0; }

void func_80095B7C(int arg0, int arg1)
{
    if (arg0 != 0) {
        if (arg1 & 0x80) {
            D_800F2260[arg0] |= 0x80;
            return;
        }
        if (arg1 & 0x40) {
            D_800F2260[arg0] &= 0x7F;
            return;
        }
        D_800F2260[arg0] &= 0x80;
        D_800F2260[arg0] |= arg1 & 0x7F;
        return;
    }
    memset(D_800F2260, arg1, 0x10);
}

void func_80095C18(int actor, int kind)
{
    SVECTOR position;
    SVECTOR other;
    UNUSED int _[2];
    long side;
    int xy;
    u_long* prim;
    u_long* ot;

    if (!(kind & 8)) {
        int flags;
        int z;
        int const* corners;
        u_short const* uv;

        if (kind & 0x80) {
            kind &= 7;

            if (kind < 1 || kind > 4) {
                kind = 5;
            }
        }
        if (getActorScreenPoint(actor, 251, &position, 0)) {
            return;
        }
        if (getActorScreenPoint(0, 251, &other, 0)) {
            return;
        }

        z = position.vz - 16;
        xy = *(int*)&position;

        if (other.vx + 32 < position.vx) {
            D_800F2274 &= ~(1 << actor);
        }
        if (position.vx < other.vx - 32) {
            D_800F2274 |= 1 << actor;
        }
        if (z < 64) {
            z = 64;
        } else if (z >= 2048) {
            z = 2047;
        }

        ot = VS_SCRATCH->depthOt + z;
        side = (D_800F2274 >> actor) & 1;

        switch (kind) {
        case 0:
            return;
        case 1:
        case 2:
        case 3:
            while (kind) {
                --kind;
                vs_battle_setSprite(128, xy + kind * 6 + D_80068F94[side],
                    vs_uiWH(emotePip), ot)[4] = vs_uiUV0Clut(emotePip);
            }
            break;
        case 4:
            flags = 0;

            if (position.vx < 16) {
                position.vx = 16;
                flags = 1;
            }
            if (position.vx > 304) {
                position.vx = 304;
                flags |= 2;
            }
            if (flags) {
                if (position.vy < 40) {
                    position.vy = 40;
                    flags |= 4;
                }
            } else if (position.vy < 8) {
                position.vy = 40;
                flags = 4;
            }
            if (position.vy > 208) {
                position.vy = 208;
                flags |= 8;
            }
            if (flags) {
                renderOffscreenPointer(&position, flags);
                return;
            }

            side += 2;
            vs_battle_setSprite(128, xy + D_80068F94[side], vs_uiWH(emoteAlert), ot)[4] =
                vs_uiUV0Clut(emoteAlert);
            break;
        case 5:
            vs_battle_setSprite(128, xy + D_80068F94[side] + vs_getXY(2, -3),
                vs_uiWH(emoteHeart), ot)[4] = vs_uiUV0Clut(emoteHeart);
            break;
        case 6:
            side += 4;
            break;
        case 7:
            prim = vs_battle_setSprite(
                128, xy + vs_getXY(0, -22), vs_uiWH(emoteQuestionMark), ot);
            prim[1] = _get_mode(0, 0, vs_uiGetTPage(0, 0, tex1));
            prim[4] = vs_uiUV0Clut(emoteQuestionMark);
            return;
        }

        prim = VS_SCRATCH->nextPrim;
        corners = D_80068F04[side];
        uv = D_80068F64[side];
        prim[0] = vs_getTag(VS_POLY_FT4, *ot);
        prim[1] = vs_getRGB0(primPolyFT4, 128, 128, 128);
        prim[2] = func_80096254(xy, corners[0]);
        prim[3] = uv[0] | (vs_uiGetClutAt(VS_UI_CLUT_14) << 16);
        prim[4] = func_80096254(xy, corners[1]);
        prim[5] = uv[1] | (vs_uiGetTPage(0, 0, tex1) << 16);
        prim[6] = func_80096254(xy, corners[2]);
        prim[7] = uv[2];
        prim[8] = func_80096254(xy, corners[3]);
        prim[9] = uv[3];
        *ot = vs_getTagAddr(prim);
        VS_SCRATCH->nextPrim = prim + 10;
    } else {
        long depth;

        if (getActorPoint(actor, 255, &other, 0) == 0) {
            if (getActorPoint(0, 255, &position, 0)) {
                return;
            }

            position.vx -= other.vx;
            position.vz -= other.vz;
            side = ABS(position.vx) + ABS(position.vz);

            if (side < 352) {
                D_800F2274 &= ~(1 << actor);
            }
            if (side > 416) {
                D_800F2274 |= 1 << actor;
            }

            side = (D_800F2274 >> actor) & 1;

            if (side) {
                return;
            }

            SetRotMatrix(&VS_SCRATCH->viewMatrix);
            SetTransMatrix(&VS_SCRATCH->viewMatrix);
            other.vy -= 64;
            RotTransPers(&other, (long*)&position, &depth, &side);
            ot = VS_SCRATCH->depthOt;
            position.vx -= 8;
            position.vy -= 8;
            xy = *(int*)&position;
            depth = func_8009F858(actor);

            if (depth >= 0) {
                if (depth == 0) {
                    ++D_800F2260[actor];

                    if (!(D_800F2260[actor] & 7)) {
                        D_800F2260[actor] = 0;
                    }
                }

                prim = vs_battle_setSprite(128, xy, vs_getWH(16, 16), ot);
                prim[1] = _get_mode(0, 0, vs_uiGetTPage(0, 0, tex0));
                prim[4] = ((depth << 4) + vs_uiU(cubeUseCount))
                        | vs_uiGetUV0Clut(0, vs_uiV(cubeUseCount), cubeUseCount);
                return;
            }
        }

        D_800F2260[actor] = 0;
    }
}

int func_80096254(int arg0, int arg1)
{
    return (((arg0 & 0xFFFF) + (arg1 & 0xFFFF)) & 0xFFFF)
         | (((arg0 >> 0x10) + (arg1 >> 0x10)) << 0x10);
}

void func_8009627C(void)
{
    int i;

    if (D_800F2270 == 0) {
        for (i = 1; i < 16; ++i) {
            if (D_800F2260[i] != 0) {
                func_80095C18(i, D_800F2260[i]);
            }
        }
    }
}

void* func_800962E4(void)
{
    D_800F1BAC_t* p;
    int i;

    if (D_800F227E < 32) {
        p = &(*D_800F1BAC)[D_800F227E];
    } else {
        for (i = 0; i < 31; ++i) {
            vs_main_memcpy(
                &(*D_800F1BAC)[i], &(*D_800F1BAC)[i + 1], sizeof(*D_800F1BAC)[i]);
        }
        vs_main_bzero(&(*D_800F1BAC)[31], sizeof(*D_800F1BAC)[31]);
        p = &(*D_800F1BAC)[31];
    }
    return p;
}

void func_8009639C(int arg0)
{
    int j;
    int i;

    for (i = 0; i < arg0; ++i) {
        for (j = 0; j < D_800F227E; ++j) {
            if ((*D_800F1BAC)[j].unk8.u8[0] == 0) {
                removeLabel(j);
                break;
            }
        }
    }
}

static void removeLabel(int index)
{
    int i;

    --D_800F227E;

    if (index != D_800F227E) {
        for (i = index; i < D_800F227E; ++i) {
            vs_main_memcpy(
                &(*D_800F1BAC)[i], &(*D_800F1BAC)[i + 1], sizeof(*D_800F1BAC)[i]);
        }
    }

    vs_main_bzero(&(*D_800F1BAC)[D_800F227E], sizeof(*D_800F1BAC)[D_800F227E]);
}

static void renderOffscreenPointer(SVECTOR* position, int direction)
{
    int dx[] = { -8, 0, 7, 10, 7, 0, -8, -11 };
    int dy[] = { -8, -11, -8, 0, 7, 10, 7, 0 };
    int x = position->vx;
    int y = position->vy;
    int index;
    POLY_FT4* prim;

    if (direction == 4) {
        index = 0;
    } else if (direction == 6) {
        index = 1;
    } else if (direction == 2) {
        index = 2;
    } else if (direction == 10) {
        index = 3;
    } else if (direction == 8) {
        index = 4;
    } else if (direction == 9) {
        index = 5;
    } else if (direction == 1) {
        index = 6;
    } else if (direction == 5) {
        index = 7;
    } else {
        return;
    }

    prim = VS_SCRATCH->nextPrim;
    setPolyFT4(prim);
    setShadeTex(prim, 1);
    setXY0(prim, dx[index] + x, dy[index] + y);
    index += 2;
    index &= 7;
    prim->x1 = dx[index] + x;
    prim->y1 = dy[index] + y;
    index += 2;
    index &= 7;
    prim->x3 = dx[index] + x;
    prim->y3 = dy[index] + y;
    index += 2;
    index &= 7;
    prim->x2 = dx[index] + x;
    prim->y2 = dy[index] + y;
    setUV4(prim, vs_uiU(offscreenPointer), vs_uiV(offscreenPointer),
        vs_uiU2(offscreenPointer) - 1, vs_uiV(offscreenPointer), vs_uiU(offscreenPointer),
        vs_uiV2(offscreenPointer) - 1, vs_uiU2(offscreenPointer) - 1,
        vs_uiV2(offscreenPointer) - 1);
    vs_uiSetTPage(prim, 0, tex0);
    vs_uiSetClutAt(prim, VS_UI_CLUT_13);
    AddPrim(VS_SCRATCH->depthOt - 4, prim++);
    VS_SCRATCH->nextPrim = prim;
}

int func_80096768(int arg0, int arg1, int arg2)
{
    UNUSED int _[2];
    int i;
    int count;
    D_800F1BAC_t* p;

    if ((vs_main_settings.weaponStatChange && (arg0 == 240))
        || (vs_main_settings.armorStatChange && (arg0 != 240))) {
        switch (arg0) {
        case 1:
            arg0 = 4;
            break;

        case 2:
            arg0 = 2;
            break;

        case 3:
            arg0 = 3;
            break;

        case 4:
            arg0 = 6;
            break;

        case 6:
            arg0 = 5;
            break;

        case 241:
            arg0 = 1;
            break;

        case 240:
            arg0 = 0;
            break;
        }

        p = *D_800F1BAC;
        count = 0;

        for (i = 0; i < D_800F227E; ++i, ++p) {
            if ((p->unk8.u8[0] == 6) || (p->unk8.u8[0] == 7)) {
                ++count;
            }
        }

        p = func_800962E4();
        p->unk8.u8[0] = 7;
        p->unk8.u8[1] = 0x7F;
        p->unk0.pad = count;
        p->unk12 = 0;
        p->unkB = 0;
        p->unkE = arg0;
        p->unkA = arg1;

        if ((arg2 & 0x7FFF) >= 1000) {
            p->unkC = 999 | ((arg2 & 0x80000000) >> 16);
        } else {
            p->unkC = (arg2 & 0x7FFF) | ((arg2 & 0x80000000) >> 16);
        }

        sprintf(p->displayText, "%d", p->unkC & 0x7FFF);
        p->displayTextLen = strlen(p->displayText);
        ++D_800F227E;
    }

    return 0;
}

static void renderEquipmentStatChangeLabel(int x, int y, D_800F1BAC_t* label)
{
    CVECTOR colors[] = { { 128, 64, 0, 0 }, { 0, 64, 128, 0 } };
    int negative;
    int positive;
    int i;
    POLY_FT4* prim = VS_SCRATCH->nextPrim;

    y -= label->unk12;
    negative = label->unkC & 0x8000;
    positive = !negative;

    setPolyFT4(prim);
    setRGB0(prim, colors[positive].r, colors[positive].g, colors[positive].b);
    setXY4(prim, x, y, x + D_80069144[label->unkE].w, y, x, y + D_80069144[label->unkE].h,
        x + D_80069144[label->unkE].w, y + D_80069144[label->unkE].h);
    setUV4(prim, D_80069144[label->unkE].x, D_80069144[label->unkE].y,
        D_80069144[label->unkE].x + D_80069144[label->unkE].w, D_80069144[label->unkE].y,
        D_80069144[label->unkE].x, D_80069144[label->unkE].y + D_80069144[label->unkE].h,
        D_80069144[label->unkE].x + D_80069144[label->unkE].w,
        D_80069144[label->unkE].y + D_80069144[label->unkE].h);
    vs_uiSetTPage(prim, 0, tex0);
    vs_uiSetClutAt(prim, VS_UI_CLUT_1);
    AddPrim(VS_SCRATCH->depthOt + 2, prim++);

    x += D_80069144[label->unkE].w + 2;
    setPolyFT4(prim);
    setRGB0(prim, colors[positive].r, colors[positive].g, colors[positive].b);
    setXY4(prim, x, y, x + D_8006917C[label->unkA].w, y, x, y + D_8006917C[label->unkA].h,
        x + D_8006917C[label->unkA].w, y + D_8006917C[label->unkA].h);
    setUV4(prim, D_8006917C[label->unkA].x, D_8006917C[label->unkA].y,
        D_8006917C[label->unkA].x + D_8006917C[label->unkA].w, D_8006917C[label->unkA].y,
        D_8006917C[label->unkA].x, D_8006917C[label->unkA].y + D_8006917C[label->unkA].h,
        D_8006917C[label->unkA].x + D_8006917C[label->unkA].w,
        D_8006917C[label->unkA].y + D_8006917C[label->unkA].h);
    vs_uiSetTPage(prim, 0, tex0);
    vs_uiSetClutAt(prim, VS_UI_CLUT_1);
    AddPrim(VS_SCRATCH->depthOt + 2, prim++);

    x += D_8006917C[label->unkA].w + 2;
    setPolyFT4(prim);
    setRGB0(prim, colors[positive].r, colors[positive].g, colors[positive].b);
    setXY4(prim, x, y - 1, x + 8, y - 1, x, y + 7, x + 8, y + 7);
    setUV4(prim, positive * 8 + vs_uiU(signMinus), vs_uiV(signMinus),
        positive * 8 + vs_uiU2(signMinus), vs_uiV(signMinus),
        positive * 8 + vs_uiU(signMinus), vs_uiV2(signMinus),
        positive * 8 + vs_uiU2(signMinus), vs_uiV2(signMinus));
    vs_uiSetTPage(prim, 0, tex0);
    vs_uiSetClutAt(prim, VS_UI_CLUT_1);
    AddPrim(VS_SCRATCH->depthOt + 2, prim++);

    x += 2;
    x += label->displayTextLen * 5;

    for (i = label->displayTextLen - 1; i >= 0; --i, x -= 5) {
        setPolyFT4(prim);
        setRGB0(prim, colors[positive].r, colors[positive].g, colors[positive].b);
        prim->x0 = x;
        prim->x1 = x + 6;
        prim->y0 = y - 1;
        prim->y1 = y - 1;
        prim->x2 = x;
        prim->y2 = y + 9;
        prim->x3 = x + 6;
        prim->y3 = y + 9;
        setUV4(prim, (label->displayText[i] - '0') * 6 + vs_uiU(digitSmall),
            vs_uiV(digitSmall), (label->displayText[i] - '0') * 6 + vs_uiU2(digitSmall),
            vs_uiV(digitSmall), (label->displayText[i] - '0') * 6 + vs_uiU(digitSmall),
            vs_uiV2(digitSmall), (label->displayText[i] - '0') * 6 + vs_uiU2(digitSmall),
            vs_uiV2(digitSmall));
        vs_uiSetTPage(prim, 0, tex0);
        vs_uiSetClut(prim, digitSmall);
        AddPrim(VS_SCRATCH->depthOt + 2, prim++);
    }

    VS_SCRATCH->nextPrim = prim;
}

void func_80096FF0(int arg0)
{
    int d;

    if (!vs_main_settings.abilityTimingDisplay) {
        return;
    }

    if (getActorScreenPoint(0, actorPointAboveHead, &D_800F2280, 0) != 0) {
        return;
    }

    if (D_800F2280.vy < 40) {
        d = 40 - D_800F2280.vy;
        D_800F2280.vy = 40;
        if (D_800F2280.vx + d < 288) {
            D_800F2280.vx += d;
        } else {
            D_800F2280.vx -= d;
        }
        D_800F2280.vy += d;
    }

    D_800F2272 += arg0;
}

static void renderBattleAbilityTimingCue(void)
{
    vs_Scratch* p = VS_SCRATCH;
    POLY_FT4* prim = (POLY_FT4*)p->nextPrim;

    setPolyFT4(prim);
    setXY4(prim, D_800F2280.vx - 11, D_800F2280.vy - 32, D_800F2280.vx + 11,
        D_800F2280.vy - 32, D_800F2280.vx - 11, D_800F2280.vy, D_800F2280.vx + 11,
        D_800F2280.vy);
    setUV4(prim, vs_uiU(abilityTimingCue), vs_uiV(abilityTimingCue),
        vs_uiU2(abilityTimingCue), vs_uiV(abilityTimingCue), vs_uiU(abilityTimingCue),
        vs_uiV2(abilityTimingCue), vs_uiU2(abilityTimingCue), vs_uiV2(abilityTimingCue));
    setRGB0(prim, 0xF0, 0x40, 0x20);
    vs_uiSetTPage(prim, 0, tex1);
    vs_uiSetClutAt(prim, VS_UI_CLUT_9);
    AddPrim(p->depthOt - 5, prim++);
    p->nextPrim = prim;
}

void func_800971D4(void)
{
    int i;
    D_800F1BAC_t* p = *D_800F1BAC;

    for (i = 0; i < D_800F227E; ++i, ++p) {
        if (p->unk8.u8[0] == 7) {
            p->unk8.u8[0] = 6;
        }
    }
}

void func_8009722C(void) { D_800F227A = 1; }

int (*D_800E85CC[])(void*) = {
    func_80091C6C,
    func_80091FE8,
    func_80091E10,
    func_80092540,
    func_80092540,
    func_80092540,
    func_800923F8,
};
int (*D_800E85E8[])(func_80092F74_t*, func_80092F74_t2*) = {
    func_80092C68,
    func_80092E14,
    func_80092F6C,
    func_80092F74,
    func_80092F98,
    func_80092FBC,
    func_8009352C,
    func_800935B8,
    func_80092E7C,
    func_800935F8,
    func_8009361C,
    func_800936F0,
    func_80093640,
};
int D_800E861C[] = { 0x17, 0x18, 1, 2, 3, 0x19 };
short D_800E8634[] = { 1, 2, 4, 5, 5, 0 };
RECT D_800E8640[] = {
    { 100, 86, 11, 10 },
    { 70, 86, 4, 10 },
    { 160, 86, 9, 10 },
    { 160, 86, 9, 10 },
};

VS_HIDDEN(clamp);
VS_HIDDEN(setParticleEffect);
VS_HIDDEN(func_80090EEC);
VS_HIDDEN(setParticleEffectDrift);
VS_HIDDEN(setParticleEffectIntensity);
VS_HIDDEN(setParticleEffectDirection);
VS_HIDDEN(func_80091378);
VS_HIDDEN(setParticleEffectSound);
VS_HIDDEN(setBackgroundOffset);
VS_HIDDEN(renderBackground);
VS_HIDDEN(func_800918E8);
VS_HIDDEN(func_8009195C);
VS_HIDDEN(showGeometryObject);
VS_HIDDEN(hideGeometryObject);
VS_HIDDEN(swapGeometryFlags);
VS_HIDDEN(adjustGeometryObjectDepth);
VS_HIDDEN(cullGeometryObject);
VS_HIDDEN(func_80091B04);
VS_HIDDEN(func_80092548);
VS_HIDDEN(startRoomTask);
VS_HIDDEN(func_80092A18);
VS_HIDDEN(toggleRoomTaskPaused);
VS_HIDDEN(isRoomTaskRunning);
VS_HIDDEN(finishRoomTask);
VS_HIDDEN(func_80093824);
VS_HIDDEN(func_800938AC);
VS_HIDDEN(func_80093914);
VS_HIDDEN(func_80093A14);
VS_HIDDEN(func_80093A70);
VS_HIDDEN(func_80093AB4);
VS_HIDDEN(func_80093B04);
VS_HIDDEN(func_80093B68);
VS_HIDDEN(func_80093F24);
VS_HIDDEN(func_80093FEC);
VS_HIDDEN(func_80095B70);
VS_HIDDEN(func_80095B7C);
VS_HIDDEN(func_8009627C);
VS_HIDDEN(func_80096768);
VS_HIDDEN(func_80096FF0);
VS_HIDDEN(func_800971D4);
VS_HIDDEN(func_8009722C);
VS_HIDDEN(func_800941FC);
VS_HIDDEN(renderBattleAbilityTimingResult);

VS_HIDDEN(D_800F1DD8);
VS_HIDDEN(D_800F2258);
VS_HIDDEN(D_800F225A);
VS_HIDDEN(D_800F225B);
VS_HIDDEN(D_800F2260);
VS_HIDDEN(D_800F2270);
VS_HIDDEN(D_800F2272);
VS_HIDDEN(D_800F2274);
VS_HIDDEN(D_800F2278);
VS_HIDDEN(D_800F227A);
VS_HIDDEN(D_800F227C);
VS_HIDDEN(D_800F227E);
VS_HIDDEN(D_800F2280);

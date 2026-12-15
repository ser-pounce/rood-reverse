#include "common.h"
#define VS_6E4CC_INCLUDE
#include "5BF94Private.h"
#include "6E4CCPrivate.h"
#undef VS_6E4CC_INCLUDE
#include "146CPrivate.h"
#include "4DEA8.h"
#include "battleUnk.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/overlay.h"
#include "src/SLUS_010.40/sound.h"
#include "build/src/include/lbas.h"
#include <abs.h>
#include <rand.h>
#include "src/SLUS_010.40/graphics.h"
#include "gpu.h"
#include "scratch.h"
#include "src/SLUS_010.40/31724.h"
#include "vs_inline_c.h"
#include <inline_c.h>

typedef struct {
    int unk0;
    vs_LoadFileContext loadContexts[8];
    u_short slots[8];
    u_short isClut[8];
} D_800F5638_t;

int D_800F5630;
D_800F5638_t D_800F5638;

void* pfileBuf;
u_int D_800F5680;

int D_800F5684;
vs_LoadFileContext vs_battle_pFileLoadContext;
vs_CdQueueSlot* D_800F568C;
u_int plgLoadState;
vs_LoadFileContext plgLoadContext;
D_800F569C_t* D_800F5698;
D_800F569C_t* D_800F569C;
u_long* D_800F56A0;
int plgEntryPointCount;

effectExec effectRenderers[8];
D_800F569C_t D_800F56C8;
D_800F569C_t D_800F57A0;
int D_800F5874;

void func_800D6CCC(int* arg0)
{
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0;
    arg0[4] = 0;
    arg0[5] = 0;
    arg0[6] = 0;
    arg0[7] = 0;
}

void initTextureScript(TextureScriptState* state, int textureIndex, int scriptIndex)
{
    state->textureIndex = textureIndex;
    state->script = (u_char*)D_800F569C->scripts + D_800F569C->scripts[scriptIndex + 2];
    state->commandOffset = 0;
    state->duration = 0;
}

void stepTextureScript(TextureScriptState* state)
{
    if (state->duration != 0) {
        state->duration -= 2;
        if (state->duration != 0) {
            return;
        }
    }

    while (1) {
        int w = *(int*)(state->script + state->commandOffset);

        switch (w & 0xF0000000) {
        case 0:
            state->textureFrame =
                D_800F569C->textureAnimations[state->textureIndex] + (w & 0xFFFF);
            *(short*)&state->duration = (w >> 16) & 0x3FFF;
            state->commandOffset += 4;
            return;
        case 0x10000000:
            state->offsetX = (w << 18) >> 18;
            state->offsetY = (w << 4) >> 18;
            state->commandOffset += 4;
            break;
        case 0x20000000:
            state->commandOffset = 0;
            break;
        case 0x30000000:
            return;
        }
    }
}

void func_800D6E24(func_800D2904_t* node, void* arg1) { func_800D6E44(node); }

void func_800D6E44(func_800D2904_t* node)
{
    u_char* curveSizes = D_800F569C->curveBlock->curveSizes;
    int projection = vs_main_projectionDistance << 10;
    EffectInstance* effect = D_800F53BC;

    gte_ldcr(0, 11);
    gte_ldcr(ONE, 12);

    for (; node != NULL; node = node->next) {
        int x;
        int y;
        int z;
        int xy;
        int sz;
        int depth;
        int mode;
        u_int flags;
        int cos;
        int sin;
        int color;
        int i;
        int c;
        PFileTextureFrame* info;
        vs_PFileTextureRect* texture;
        DR_MODE* prim;

        if (node->unk3C.duration != 0) {
            node->unk3C.duration -= 2;
        }

        if (node->unk3C.duration == 0) {
            while (1) {
                c = *(int*)(node->unk3C.script + node->unk3C.commandOffset);

                switch (c & 0xF0000000) {
                case 0:
                    node->unk3C.textureFrame =
                        D_800F569C->textureAnimations[node->unk3C.textureIndex]
                        + (c & 0xFFFF);
                    *(short*)&node->unk3C.duration = (c >> 16) & 0x3FFF;
                    node->unk3C.commandOffset += 4;
                    break;

                case 0x10000000:
                    node->unk3C.offsetX = (c << 18) >> 18;
                    node->unk3C.offsetY = (c << 4) >> 18;
                    node->unk3C.commandOffset += 4;
                    continue;

                case 0x20000000:
                    node->unk3C.commandOffset = 0;
                    continue;

                case 0x30000000:
                    break;

                default:
                    continue;
                }

                break;
            }
        }

        x = (node->motion.position.vx >> 12) + node->unk3C.offsetX;
        y = (node->motion.position.vy >> 12) + node->unk3C.offsetY;
        z = node->motion.position.vz >> 12;
        xy = (x & 0xFFFF) + (y << 16);

        if (node->flags & 0x20000) {
            if (node->flags & 0x80000) {
                gte_SetRotMatrix(&effect->unk1C[node->unk6A[0]].world);
                gte_SetTransMatrix(&effect->unk1C[node->unk6A[0]].world);

                cos = z;

                gte_ldv0reg(xy, cos);
                gte_rtv0tr2();
                gte_stmac2reg(cos);

                if (cos > 0) {
                    continue;
                }
            }

            gte_SetRotMatrix(&effect->unk1C[node->unk6A[0]].view);
            gte_SetTransMatrix(&effect->unk1C[node->unk6A[0]].view);

        } else {
            if ((node->flags & 0x80000) && (y > 0)) {
                continue;
            }

            gte_SetRotMatrix(&vs_scratch.viewMatrix);
            gte_SetTransMatrix(&vs_scratch.viewMatrix);
        }

        cos = z;

        gte_ldv0reg(xy, cos);
        gte_rtps2();
        gte_stsxy2reg(xy);
        gte_stsz3reg(sz);

        flags = *(u_int*)&node->scale;
        sz >>= 2;

        if (flags & 0xF00) {
            mode = (flags >> 8) & 0xF;
        } else {
            mode = node->unk3C.drawMode;
        }

        depth = sz;

        switch (mode) {
        case 0:
            break;
        case 3:
            depth -= 8;
            break;
        case 4:
            depth -= 16;
            break;
        case 1:
            depth += 8;
            break;
        case 2:
            depth += 16;
            break;
        }

        if (depth >= 0x800 || depth <= vs_main_nearClip) {
            continue;
        }

        switch (mode) {
        case 5:
            depth = 0x7FE;
            break;
        case 6:
            depth = -15;
            break;
        case 7:
            depth = -13;
            break;
        case 8:
            depth = -11;
            break;
        }

        prim = vs_scratch.nextPrim;
        vs_scratch.nextPrim = prim + 1;

        prim->tag = vs_getTag(prim->code[0], ((u_long*)vs_scratch.depthOt)[depth]);
        ((u_long*)vs_scratch.depthOt)[depth] =
            (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
            | ((u_long)prim & 0xFFFFFF);

        prim->code[0] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOn);
        prim->code[1] = 0;

        if (node->flags & 0x10000) {
            int angle;
            int shift;

            x = ((x + (node->motion.velocity.vx >> 5)) & 0xFFFF)
              + ((y + (node->motion.velocity.vy >> 5)) << 16);
            z += node->motion.velocity.vz >> 5;

            gte_ldv0reg(x, z);
            gte_rtps2();
            gte_stsxy2reg(x);

            y = (short)xy - (short)x;
            z = (xy >> 16) - (x >> 16);
            angle = 0;
            shift = z | y;

            if (shift) {
                int ax = y;
                int ay;

                if (ax < 0) {
                    ax = -ax;
                }

                ay = z;

                if (ay < 0) {
                    ay = -ay;
                }

                shift = ONE / 8;

                if (ax < ay) {
                    angle = ax << 9;
                    angle /= ay;
                    angle = D_80040A14[angle];
                    angle = shift - angle;
                } else {
                    angle = ay << 9;
                    angle /= ax;
                    angle = D_80040A14[angle];
                }

                shift = ONE / 4;

                if (ax != y) {
                    angle = shift - angle;
                }

                angle *= 2;

                if (ay != z) {
                    angle = -angle;
                }
            }

            node->unk3C.angle = angle;
        }

        // Hella cursed block: this is the only div outside of the sound library
        // and it looks hand-scheduled. It's possible to express more of this block as
        // C but some asm will always necessarily remain, and this is the most legible
        // variant of that.

        __asm__ volatile("div $zero,%1,%2;"
                         "sll $2,%0,16;"
                         "sra $3,$2,16;"
                         "ctc2 $3,$13;"
                         "sra %0,%0,16;"
                         "ctc2 %0,$14;"
                         "ctc2 $0,$15"
            : "+r"(xy)
            : "r"(projection), "r"(sz)
            : "$2", "$3");

        info = node->unk3C.textureFrame;
        texture = &D_800F569C->textureRects[info->firstRect];

        __asm__ volatile("mflo %0" : "=r"(xy));

        cos = rcos(node->unk3C.angle) * node->scale / 4;

        __asm__ volatile("mult %1,%2;"
                         "mflo %0"
            : "=r"(cos)
            : "r"(xy), "r"(cos));

        sin = rsin(node->unk3C.angle) * node->scale / 4;

        __asm__ volatile("sra %1,%1,12;"
                         "mult %2,%3;"
                         "andi %1,%1,0xFFFF;"
                         "mflo %0;"
                         "sra %0,%0,12"
            : "=r"(sin), "+r"(cos)
            : "r"(xy), "r"(sin));

        xy = cos | (-sin << 16);

        gte_ldcr(xy, 8);

        sin <<= 16;

        gte_ldcr(sin, 9);
        gte_ldcr(cos, 10);

        color = 0;
        i = (u_char)(node->unk77 + 1);

        if (node->unk74[0] != 0) {

            c = node->unk74[0] - 1;
            c = D_800F569C->curves[c][i % curveSizes[c]];

            if (c != 0) {
                color = c * 2 - 1;
            }
        } else {
            color = 0x80;
        }

        if (node->unk74[1] != 0) {

            c = node->unk74[1] - 1;
            c = D_800F569C->curves[c][i % curveSizes[c]];

            if (c != 0) {
                color |= (c << 9) - 0x100;
            }
        } else {
            color |= 0x8000;
        }

        if (node->unk74[2] != 0) {

            c = node->unk74[2] - 1;
            c = D_800F569C->curves[c][i % curveSizes[c]];

            if (c != 0) {
                color |= (c * 2 - 1) << 16;
            }
        } else {
            color |= 0x800000;
        }

        for (c = 0; c < info->rectCount; ++c) {
            u_long* poly = vs_scratch.nextPrim;
            int wh;

            gte_ldvxy0(&texture->x0);
            gte_ldvxy1(&texture->x1);
            gte_ldvxy2(&texture->x2);

            i = *(int*)texture;
            z = *(u_short*)&texture->u;
            wh = *(u_short*)&texture->w;

            gte_llv0bk_b2();
            // Pointless load delay, probably due to ASPSX
            __asm__ volatile("nop");

            poly[5] = (z + (wh & 0xFF)) | ((i >> 16) << 16);
            ((u_short*)poly)[14] = z + (wh & 0xFF00);

            gte_stir1ir2reg(xy, cos);

            poly[2] = (xy & 0xFFFF) + (cos << 16);

            gte_llv1bk_b2();

            if (i & 0x8000) {
                poly[1] = vs_getRGB0Raw(primPolyFT4SemiTrans, color);
            } else {
                poly[1] = vs_getRGB0Raw(primPolyFT4, color);
            }

            ((u_short*)poly)[18] = z + wh;

            gte_stir1ir2reg(xy, cos);

            poly[4] = (xy & 0xFFFF) + (cos << 16);

            gte_llv2bk_b2();

            vs_scratch.nextPrim = (u_long*)vs_scratch.nextPrim + 10;
            poly[0] = vs_getTag(VS_POLY_FT4, ((u_long*)vs_scratch.depthOt)[depth]);

            gte_stir1ir2reg(xy, cos);

            poly[6] = (xy & 0xFFFF) + (cos << 16);

            gte_ldvxy0(&texture->x3);

            poly[3] = (z & 0xFFFF) | (i << 16);

            gte_llv0bk_b2();

            ++texture;
            ((u_long*)vs_scratch.depthOt)[depth] =
                (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
                | ((u_long)poly & 0xFFFFFF);

            gte_stir1ir2reg(xy, cos);

            poly[8] = (xy & 0xFFFF) + (cos << 16);
        }

        prim = vs_scratch.nextPrim;
        vs_scratch.nextPrim = prim + 1;

        prim->tag = vs_getTag(prim->code[0], ((u_long*)vs_scratch.depthOt)[depth]);

        ((u_long*)vs_scratch.depthOt)[depth] =
            (((u_long*)vs_scratch.depthOt)[depth] & 0xFF000000)
            | ((u_long)prim & 0xFFFFFF);

        prim->code[0] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);
        prim->code[1] = 0;
    }
}

// The resident effect file, identical to data/EFFECT/E000.P
static u_char residentEffect[] = {
#embed "build/data/EFFECT/E000.P"
};

void func_800D7814(void)
{
    D_800F568C = NULL;
    pfileBuf = NULL;
    D_800F56A0 = NULL;
    D_800F5874 = 0;
    D_800F5684 = 0;
    D_800F57A0.curveBlock = NULL;
    D_800F57A0.unkD0 = &D_800F53C0;
    D_800F56C8.unkD0 = &D_800F5230;
    func_800D7890(0);
    func_800D8060((PFile*)residentEffect);
}

void func_800D7890(int arg0)
{
    if (arg0 == 0) {
        D_800F569C = &D_800F57A0;
    } else {
        D_800F569C = &D_800F56C8;
    }
}

void func_800D78B8(void) { D_800F5698 = D_800F569C; }

void func_800D78CC(void) { D_800F569C = D_800F5698; }

void parsePfileEffectDefinitions(PFileEffectDefinitions* block)
{
    D_800F569C->effectDefinitions = block;
}

void func_800D78F0(void)
{
    VECTOR sp10;
    int sp20;

    vs_battle_lerpVector(D_800F569C->effectSettings->gravity,
        D_800F5330[D_800F569C->effectSettings->gravityCurve], &sp10);
    sp20 = func_800CFE1C(D_800F569C->effectSettings->drag,
        D_800F5330[D_800F569C->effectSettings->dragCurve]);
    func_800D5260(&sp10);
    func_800D5294(&sp20);
}

void parsePfileBlock3(void* block) { D_800F569C->block3Data = block; }

void parsePfileCurveBlock(PFileCurveBlock* block)
{
    u_char* p;
    int i;

    D_800F569C->curveBlock = block;
    p = (u_char*)block + block->dataOffset;

    for (i = 0; i < block->count; i++) {
        D_800F569C->curves[i] = p;
        p += block->curveSizes[i];
    }
}

void parsePfileBlock8(void* block) { D_800F569C->block8Data = block; }

void parsePfileEffectSettings(PFileEffectSettings* block)
{
    D_800F569C->effectSettings = block;
}

void parsePfileLocators(void* arg0) { D_800F569C->locators = arg0; }

void parsePfileBlock1(PFileBlock1* block)
{
    int i;

    D_800F569C->textureAnimationCount = block->animationCount;
    D_800F569C->textureRects = (void*)block + block->dataOffset;

    for (i = 0; i < D_800F569C->textureAnimationCount; ++i) {
        D_800F569C->textureAnimations[i] = (void*)block + block->animationOffsets[i];
    }
}

void parsePfileBlock2(PFileBlock2* block)
{
    D_800F569C->scriptCount = block->scriptCount;
    D_800F569C->scripts = (void*)block;
}

void* getTextureScript(int scriptIndex)
{
    return (u_char*)D_800F569C->scripts + D_800F569C->scripts[scriptIndex + 2];
}

void parsePfileVibrationPatterns(u_char* arg0) { D_800F569C->vibrationPatterns = arg0; }

void parsePfileSfxBank(void* arg0)
{
    D_800F569C->sfxBank = arg0;
    vs_main_setSfxSlot3Data(arg0);
}

void parsePfileSampleStream(void* arg0)
{
    D_800F569C->sampleStream = arg0;
    D_800F569C->sampleStreamSlot = vs_main_setSampleStreamSlot3(arg0);
}

static int loadfile(int lba, int size, void* buf)
{
    vs_CdFile cdFile;

    if (D_800F568C == NULL) {
        cdFile.lba = lba;
        cdFile.size = size;
        D_800F568C = vs_main_allocateCdQueueSlot(&cdFile);
        vs_main_cdEnqueue(D_800F568C, buf);
        return 1;
    }

    if (D_800F568C->state == CdQueueStateLoaded) {
        vs_main_freeCdQueueSlot(D_800F568C);
        D_800F568C = NULL;
        return 0;
    }

    return 1;
}

int loadEffPurge(void)
{
    if (D_800F5684 == 0) {
        claimOverlayBuffer(2);
        D_800F5684 = 1;
    }

    return loadfile(VS_EFFPURGE_BIN_LBA, VS_EFFPURGE_BIN_SIZE, vs_overlay_slots[3]);
}

int func_800D7BF8(void)
{
    int _[16];

    if (pfileBuf == NULL) {
        pfileBuf = vs_main_allocHeapR(vs_battle_pFileLoadContext.size);
    }

    return loadfile(vs_battle_pFileLoadContext.lba + VS_E000_P_LBA,
        vs_battle_pFileLoadContext.size, pfileBuf);
}

void func_800D7C5C(void)
{
    int i;
    int bit;
    int flags;

    for (i = 24; i < 32; i++) {
        flags = D_800F5874;
        bit = 1 << i;
        if (flags & bit) {
            func_8007E0A8(i, 1, 2);
            D_800F5874 &= ~bit;
        }
    }
    if (pfileBuf != NULL) {
        vs_main_freeHeapR(pfileBuf);
        pfileBuf = NULL;
    }
}

int func_800D7CFC(void)
{
    UNUSED int _[16];
    RECT sp50;
    u_int temp_s1;
    int var_s0;

    if ((D_800F5680 == 0) && (D_800F5638.unk0 != 0)) {
        D_800F5630 = 0;
        func_800D8038(1);
    }

    temp_s1 = D_800F5680;

    switch (temp_s1) {
    case 1:
        if (D_800F56A0 == NULL) {
            // FBT sizes are all equal
            D_800F56A0 = vs_main_allocHeapR(VS_E000_0_FBT_SIZE);
        }

        var_s0 = loadfile(D_800F5638.loadContexts[D_800F5630].lba + VS_E000_P_LBA,
            D_800F5638.loadContexts[D_800F5630].size, D_800F56A0);

        if (var_s0 == 0) {
            void* temp_v0_3 = (D_800F5630 * 2) + &D_800F5638;
            int slot = D_800F5638.slots[D_800F5630];

            if (D_800F5638.isClut[D_800F5630] == 0) {
                slot += 24;
                func_8007DFF0(slot, 1, 2);
                D_800F5874 |= temp_s1 << slot;
                sp50.x = (slot - (slot / 16 * 16)) << 6;
                sp50.y = slot / 16 << 8;
                sp50.w = 64;
                sp50.h = 256;
                LoadImage(&sp50, D_800F56A0);
            } else {
                sp50.x = 768;
                sp50.y = slot + 240;
                sp50.w = 256;
                sp50.h = 5 - slot;
                LoadImage(&sp50, D_800F56A0);
            }

            ++D_800F5630;

            if (D_800F5638.unk0 == D_800F5630) {
                func_800D8038(2);
            }

            var_s0 = 1;
        }
        break;

    case 2:
        if (D_800F56A0 != NULL) {
            vs_main_freeHeapR(D_800F56A0);
            D_800F56A0 = NULL;
        }
        /* fallthrough */

    case 0:
        var_s0 = 0;
        break;
    }
    return var_s0;
}

int func_800D7EF4(void)
{
    int _[16];
    int ret;
    u_int state = plgLoadState;

    switch (state) {
    case 1:
        if (D_800F5684 == 0) {
            claimOverlayBuffer(2);
            D_800F5684 = state;
        }
        // Fallthrough

    case 2:
        ret = loadfile(
            plgLoadContext.lba + VS_E000_P_LBA, plgLoadContext.size, vs_overlay_slots[3]);
        if (ret == 0) {
            vs_battle_setPlgLoadState(3);
        }
        break;
    case 0:
    case 3:
        ret = 0;
        break;
    }

    return ret;
}

static UNUSED void func_800D7FB4(int arg0, int arg1);
static void func_800D7FB4(int lba, int size)
{
    vs_battle_pFileLoadContext.lba = lba;
    vs_battle_pFileLoadContext.size = size;
}

void vs_battle_configurePlg(int lba, int size, int entryPointCount)
{
    plgLoadContext.lba = lba;
    plgLoadContext.size = size;
    plgEntryPointCount = entryPointCount;
}

void vs_battle_setEffectExec(effectExec func, int index)
{
    effectRenderers[index] = func;
}

void func_800D7FFC(int arg0) { D_800F5638.unk0 = arg0; }

void vs_battle_configureEffectFbLoad(int lba, int size, int slot, int isClut, int index)
{
    D_800F5638.loadContexts[index].lba = lba;
    D_800F5638.loadContexts[index].size = size;
    D_800F5638.slots[index] = slot;
    D_800F5638.isClut[index] = isClut;
}

void func_800D8038(int arg0) { D_800F5680 = arg0; }

u_int func_800D8044(void) { return D_800F5680; }

void vs_battle_setPlgLoadState(int arg0) { plgLoadState = arg0; }

void func_800D8060(PFile* arg0)
{
    while (1) {
        int meta = arg0->meta;

        switch (meta & 0xFFFF0000) {
        case 0:
            return;

        case 0x10000:
            parsePfileBlock1((PFileBlock1*)arg0->data);
            break;

        case 0x20000:
            parsePfileBlock2((PFileBlock2*)arg0->data);
            break;

        case 0x30000:
            parsePfileBlock3(arg0->data);
            break;

        case 0x40000:
            parsePfileCurveBlock((PFileCurveBlock*)arg0->data);
            break;

        case 0x50000:
            parsePfileEffectDefinitions((PFileEffectDefinitions*)arg0->data);
            break;

        case 0x80000:
            parsePfileBlock8(arg0->data);
            break;

        case 0x90000:
            parsePfileEffectSettings((PFileEffectSettings*)arg0->data);
            break;

        case 0xA0000:
            parsePfileLocators(arg0->data);
            break;

        case 0xB0000:
            parsePfileVibrationPatterns(arg0->data);
            break;

        case 0xC0000:
            parsePfileSfxBank(arg0->data);
            break;

        case 0xD0000:
            parsePfileSampleStream(arg0->data);
            break;
        }

        arg0 = (void*)arg0 + (meta & 0xFFFF);
    }
}

int getMainMenuLba(void) { return VS_MAINMENU_PRG_LBA; }

VS_HIDDEN(func_800D7890);
VS_HIDDEN(func_800D78B8);
VS_HIDDEN(func_800D78CC);
VS_HIDDEN(func_800D7BF8);
VS_HIDDEN(func_800D7C5C);
VS_HIDDEN(func_800D7CFC);
VS_HIDDEN(func_800D7EF4);
VS_HIDDEN(func_800D8060);
VS_HIDDEN(func_800D7814);
VS_HIDDEN(func_800D78F0);
VS_HIDDEN(getMainMenuLba);
VS_HIDDEN(loadEffPurge);
VS_HIDDEN(func_800D6E24);
VS_HIDDEN(func_800D6E44);
VS_HIDDEN(parsePfileBlock1);
VS_HIDDEN(parsePfileSfxBank);
VS_HIDDEN(parsePfileSampleStream);
VS_HIDDEN(pfileBuf);
VS_HIDDEN(D_800F5684);
VS_HIDDEN(effectRenderers);
VS_HIDDEN(D_800F5630);
VS_HIDDEN(D_800F5638);
VS_HIDDEN(D_800F5680);
VS_HIDDEN(D_800F568C);
VS_HIDDEN(plgLoadState);
VS_HIDDEN(plgLoadContext);
VS_HIDDEN(D_800F5698);
VS_HIDDEN(D_800F56A0);
VS_HIDDEN(plgEntryPointCount);
VS_HIDDEN(D_800F57A0);
VS_HIDDEN(D_800F5874);

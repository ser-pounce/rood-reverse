#include "common.h"
#define VS_5BF94_INCLUDE
#include "5BF94Private.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "40564Private.h"
#include "44F14Private.h"
#include "4DEA8Private.h"
#include "579C0Private.h"
#include "57B1C.h"
#include "58578Private.h"
#include "6E4CCPrivate.h"
#include "battleEffect.h"
#include "battleUiPrivate.h"
#include "battleUnk.h"
#include "cameraPrivate.h"
#include "gim.h"
#include "src/include/uiTexture.h"
#include "src/SLUS_010.40/main.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/overlay.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "src/GIM/SCREFF2.PRG/0.h"
#include "build/assets/BATTLE/BATTLE.PRG/menuStrings.h"
#include "build/assets/BATTLE/BATTLE.PRG/statusStrings.h"
#include "build/src/include/lbas.h"
#include "gimLbas.h"
#include "gpu.h"
#include "menuLbas.h"
#include "scratch.h"
#include "vs_inline_c.h"
#include "vs_string.h"
#include <inline_c.h>
#include <memory.h>
#include <libetc.h>
#include <libgte.h>
#include <rand.h>
#include <abs.h>
#undef VS_5BF94_INCLUDE

typedef struct {
    short unk0;
    short unk2;
} func_800CFE1C_t;

enum limbStatus {
    limbStatusCritical,
    limbStatusDamaged,
    limbStatusWounded,
    limbStatusGood,
    limbStatusExcellent
};

typedef struct {
    u_int frame : 8;
    u_int duration : 8;
    u_int depthMode : 4;
    u_int particleIndex : 6;
    u_int scale : 6;
} PFileParticleEvent;

typedef struct {
    unsigned channels : 4;
    unsigned pattern : 5;
} PFileCameraShakeParams;

typedef struct {
    func_800D5780_t2 unk0;
    u_short unk2;
} func_800D55A4_t2;

typedef struct {
    int count;
    func_800D55A4_t2 unk4[0];
} func_800D55A4_t;

typedef struct {
    u_short frame : 9;
    u_short command : 7;
    u_char arg0;
    u_char arg1;
} PFileActorCommandEvent;

typedef struct {
    VisualEffectTarget* unk0;
    VisualEffectTarget* unk4;
    VisualEffectTarget* unk8;
    VisualEffectTarget* unkC;
    int unk10;
    char* unk14;
    int unk18;
    EffectInstance* unk1C;
    u_char unk20;
    u_char unk21;
    u_char unk22;
    u_char unk23;
    int unk24;
} D_800F53B8_t2;

typedef struct {
    char unk0[0x22];
    u_short unk22_0 : 2;
    u_short unk22_2 : 1;
    u_short unk22_3 : 13;
    char unk24[0xAC];
} func_800D6508_t;

typedef struct {
    u_int actor : 8;
    u_int bone : 8;
    u_int color : 4;
    u_int texture : 4;
    u_int life : 8;
} EffectTrailConfig;

typedef struct {
    EffectTrailConfig config;
    int index;
    int age;
    SVECTOR first[8];
    SVECTOR second[8];
    SVECTOR previousFirst;
    SVECTOR currentFirst;
    SVECTOR previousSecond;
    SVECTOR currentSecond;
    long projectionDepth;
    long projectionFlags;
} EffectTrailState;

typedef struct {
    u_long tag;
    u_long mode;
    u_char r0;
    u_char g0;
    u_char b0;
    u_char code;
    long xy0;
    u_short uv0;
    u_short clut;
    u_char r1;
    u_char g1;
    u_char b1;
    u_char pad1;
    long xy1;
    u_short uv1;
    u_short tpage;
    u_char r2;
    u_char g2;
    u_char b2;
    u_char pad2;
    long xy2;
    u_short uv2;
    u_short pad3;
    u_char r3;
    u_char g3;
    u_char b3;
    u_char pad4;
    long xy3;
    u_short uv3;
    u_short pad5;
    u_long endMode;
} TrailPacket;

typedef struct {
    u_char order[8];
    u_char unk8;
    u_char unk9;
    u_char selectedIndex;
    u_char count;
    u_char unkC;
} TextBoxSelector;

typedef struct {
    int unk0;
    int unk4;
    SVECTOR unk8;
    VECTOR unk10;
    VECTOR unk20;
    int unk30[2];
    VECTOR target;
    MATRIX unk48;
    int unk5C;
    int unk60;
    int unk64;
} func_800D0B30_t2;

typedef struct {
    short frame;
    short duration;
    unsigned char rOffset;
    unsigned char gOffset;
    unsigned char bOffset;
    unsigned char mode;
} PFileColorEvent;

typedef struct {
    u_int frame : 9;
    u_int lifetime : 9;
    u_int renderer : 3;
    u_int definition : 6;
    u_int unk27 : 5;
    u_short param;
} PFileRenderEvent;

typedef struct {
    u_short frame : 9;
    u_short reserved0 : 7;
    u_short reserved1;
    u_int channels : 4;
    u_int pattern : 5;
    u_int amplitude : 7;
    u_int frequencyIsCurve : 1;
    u_int frequency : 7;
    u_int jitterIsCurve : 1;
    u_int jitter : 7;
} PFileCameraShakeEvent;

typedef struct {
    u_char time;
    u_char pattern : 5;
    u_char frequencyIsCurve : 1;
    u_char jitterIsCurve : 1;
    u_char frequency;
    u_char jitter;
    u_char amplitude;
    u_char phase;
} ShakeChannel;

typedef struct {
    int count;
    short offsets[0];
} PFileVibrationPatterns;

typedef struct {
    u_char scripts[7];
    u_char frame;
    u_char delay;
} PFileImpactEvent;

typedef struct {
    PFileImpactEvent* event;
    func_800D5780_t2 unk4;
    short unk6;
    short unk8;
    short unkA;
    short delay;
    short index;
} ImpactTrackState;

void renderDigit(int, int, int, u_long*);
void func_800C51B4(int);
void resetScreenEffects(void);
int func_800CABE0(int);
void func_800CCA90(int);
void func_800CBBCC(Gim* arg0, int arg1, u_long* arg2);
void func_800CD158(int);
void drawTextBoxShape(int);
int breakArtsUnlocked(void);
extern int func_800CE174(func_800D4910_t*, u_int, int);
void func_800CE67C(void);
EffectInstance* func_800CE83C(D_800F53B8_t2*);
int func_800CE9B0(void);
char func_800CF218(VisualEffectRequest* arg0, int arg1, int arg2);
void func_800CF478(int arg0);
void func_800CF484(int arg0, EffectInstance* arg1);
int func_800CF49C();
void func_800CF514(int arg0);
EffectInstance* func_800CF55C(D_800F53B8_t2*);
void func_800CF614(EffectInstance*);
func_800D4910_t* func_800CF694(EffectInstance*, effectExec, int);
void func_800CF70C(EffectInstance*, func_800D4910_t*);
void func_800CF988(TrailPacket*, int, int, int);
void func_800CFEF0(EffectInstance*);
void func_800CFE98(SVECTOR* arg0, MATRIX* arg1);
void func_800D0984(EffectInstance*, func_800D0548_arg1*, int);
void func_800D0D08(EffectInstance*);
void func_800D1104(int);
void func_800D1718(SVECTOR*, SVECTOR*, int, int, SVECTOR*);
void func_800D1778(SVECTOR*, SVECTOR*, int, int, SVECTOR*);
int getPatternDuration(int);
void func_800D169C(SVECTOR*, SVECTOR*, int, SVECTOR*);
void func_800D17A8(VECTOR*, VECTOR*, int, VECTOR*);
void func_800D1930(void);
void func_800D1B80(D_800F54D8_t*);
void updateCameraShake(void);
void func_800D21C0(void);
void func_800D236C(void);
void func_800D2560(void);
void func_800D268C(void);
void func_800D278C(void);
void func_800D2904(EffectInstance*);
void func_800D46DC(int, EffectInstance*);
u_char func_800D5170(EffectInstance*);
u_short func_800D5198(EffectInstance*);
int func_800D51D8(EffectInstance* arg0);
void func_800D52A4(func_800D2904_t*);
void func_800D55A4(EffectInstance*, int, int);
void func_800D5700(func_800D5780_t*);
void initCameraShakeTrack(func_800D5780_t*);
int func_800D5780(func_800D5780_t*);
int updateParticleTrack(EffectInstance*, func_800D5780_t*);
int updateSfxTrack(EffectInstance*, func_800D5780_t*);
int updateImpactTrack(EffectInstance*, ImpactTrackState*, int);
int updateRenderTrack(EffectInstance*, func_800D5780_t*);
int updateVibrationTrack(EffectInstance*, func_800D5780_t*);
int updateSourceActorColorTrack(EffectInstance*, func_800D5780_t*);
int updateTargetActorColorTrack(EffectInstance*, func_800D5780_t*, int);
int updateOtherActorColorTrack(EffectInstance*, func_800D5780_t*);
int updateSceneColorTrack(EffectInstance*, func_800D5780_t*);
void effectCommandStartTrail(EffectInstance*, u_char, u_char);
void effectCommandSetWeaponGlow(EffectInstance*, u_char);
void effectCommandPlayActorAnimation(EffectInstance*, u_char);
void effectCommandCameraLookAtLocator(EffectInstance*, u_char, u_char);
void effectCommandCameraReset(EffectInstance*, u_char);
int updateCameraShakeTrack(EffectInstance*, func_800D5780_t*);
void startCameraShake(int, int, int, int, int, int, int);
void func_800D6AEC(EffectInstance*, int);
void vs_effpurge_exec(void);

extern u_char D_800EABAA;
static void (*D_800EC25C[])(Gim*, int, u_long*);
static u_int randState;
static int D_800EC280;
static TextOffset D_800EC284[][2];
static int D_800EC2CC[];
static int D_800EC2D8[];
static u_char D_800EC2E4;
static CVECTOR D_800EC2E8[];
static CVECTOR D_800EC308[];
static effectExec D_800EC324[];
static int D_800EC328;
static char D_800EC32C[];
static u_char D_800EC330[][2][4];
static u_char D_800EC368[][5][4];
static int (*D_800EC3F4[])(EffectInstance*);
static u_char D_800EC4B8;

u_char D_800F4C70[2][16];
u_char D_800F4C90[8];
u_char D_800F4C98[8];
u_char D_800F4CA0[8];
u_char D_800F4CA8[8];
u_char D_800F4CB0;
u_char D_800F4CB1;
u_char D_800F4CB2;
u_char D_800F4CB3;
u_char D_800F4CB4;
UNUSED u_char D_800F4CB6[2];
char D_800F4CB8;
char fontTable;
int fontBrightness;
int D_800F4CC0;
UNUSED u_char D_800F4CC8[8];
u_long D_800F4CD0[3][34];
char D_800F4E68;
char D_800F4E69;
char vs_battle_shortcutInvoked;
char D_800F4E6B;
char vs_battle_submenuStates[16];
u_char D_800F4E80;
int* vs_battle_rowTypeBuf;
char vs_battle_unlockedBreakArt;
char* vs_battle_stringBuf;
char vs_battle_lowerScreenUiState;
vs_MenuResult vs_battle_menuResult;
enum vsMenuLock vs_battle_menuLockFlags;
TextBoxSelector textBoxSelector;
UNUSED u_char D_800F4EB8[0x1c];
int D_800F4ED4;
ScreenEffects screenEffectsData;
D_800F4EE8_t D_800F4EE8;
char vs_battle_unlockedBattleAbility;
char D_800F4FDB;
vs_TextBox vs_battle_textBoxes[8];
short D_800F5160;
PrintfArgs vs_battle_printfArgs;
u_long* D_800F51B8;
vs_MenuState vs_battle_menuState;
char D_800F51C8;
RECT D_800F51D0[8];
u_char vs_battle_miscItemInvoked;
UNUSED u_char D_800F5214[4];
vs_CdQueueSlot* D_800F5218;
u_int D_800F521C;
UNUSED u_char D_800F5220[4];
int D_800F5224;
int D_800F5228;
u_char D_800F522C;
VisualEffectRequest D_800F5230;
char D_800F5318;
u_int D_800F531C;
int D_800F5320[4];
int D_800F5330[33];
int D_800F53B4;
EffectInstance* D_800F53B8;
EffectInstance* D_800F53BC;
VisualEffectRequest D_800F53C0;
char D_800F54A8;
char D_800F54A9;
UNUSED u_char D_800F54AC[4];
EffectInstance* D_800F54B0;
ShakeChannel D_800F54B8[4];
short D_800F54D0;
D_800F54D8_t D_800F54D8;
char D_800F5518;
D_800F54D8_t D_800F5520[2];
short D_800F55A0;
D_800F54D8_t D_800F55A8;
u_int D_800F55E8;
UNUSED u_char D_800F55EC[4];
int D_800F55F0;
func_800D2904_t* D_800F55F4;
int D_800F55F8;
func_800D2904_t* D_800F55FC;
int D_800F5600;
UNUSED u_char D_800F5608[8];
int D_800F5610;
UNUSED u_char D_800F5614[4];
int D_800F5618;
VECTOR D_800F5620;

int func_800C4794(SVECTOR* arg0)
{
    D_800EB9B8_t* state = D_800EB9B8;
    SVECTOR offset;
    int stickX = ((VECTOR*)&state->unk38)->vx;
    int stickY = ((VECTOR*)&state->unk38)->vy;
    func_800C1564_flags flags = state->unk0[0].unk4.flags;
    int result;
    int adjustingPlane;
    int scale;
    int value;
    MATRIX* m;

    ((VECTOR*)&offset)->vx = stickX;
    ((VECTOR*)&offset)->vy = stickY;
    arg0->pad = 0;
    result = 0;

    if (state->unk24.pad != 0) {
        setVector(arg0, state->unk0[0].unk8.vec.vx, state->unk0[0].unk8.vec.vy,
            state->unk0[0].unk8.vec.vz);
        func_800C2B0C(&state->unk0[0].unk8.vec, state->unk24.pad - 1);
        return 0;
    }

    func_800C282C();
    adjustingPlane = 0;
    stickX = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickX);
    stickY = vs_battle_mapStickDeadZone(vs_main_stickPosBuf.rStickY);
    arg0->pad = 0;

    if ((offset.pad == 0) || (vs_main_buttonsState & PADRleft)) {
        adjustingPlane = 1;
    }

    if (adjustingPlane) {
        stickX = stickY >> 3;

        if (stickX == 0) {
            if (vs_main_buttonsState & PADLup) {
                stickX = -8;
            }
            if (vs_main_buttonsState & PADLdown) {
                stickX += 8;
            }
        }

        stickX += offset.vy;
        stickY = D_800EB9B8->unk0[0].unk0 & 0x7F;

        if (stickY - 1 < 2u) {
            stickY = flags.unk1 * 32;
        } else {
            stickY = 0;
        }
        if (stickX < -flags.unk1 * 32) {
            stickX = -flags.unk1 * 32;
        }
        if (stickY < stickX) {
            stickX = stickY;
        }

        D_800EB9B8->unk38.vy = stickX;
    } else {
        int oldX = offset.vx;
        int oldZ = offset.vz;
        int angle = -D_800EB9B8->unk0[0].unk2 - D_800EB9B8->unk22;

        if ((stickX == 0) && (stickY == 0)) {
            if (vs_main_buttonsState & PADLup) {
                stickY = -64;
            }
            if (vs_main_buttonsState & PADLdown) {
                stickY = 64;
            }
            if (vs_main_buttonsState & PADLleft) {
                stickX = -64;
            }
            if (vs_main_buttonsState & PADLright) {
                stickX = 64;
            }
        }

        offset.vx += (-stickX * rcos(angle) - stickY * rsin(angle) + ONE / 8) >> 10;
        offset.vz += (-stickX * rsin(angle) + stickY * rcos(angle) + ONE / 8) >> 10;
        scale = SquareRoot0(offset.vx * offset.vx + offset.vz * offset.vz);

        if (scale > ONE) {
            stickX = offset.vx - oldX;
            stickY = offset.vz - oldZ;
            offset.vx = offset.vx * ONE / scale;
            offset.vz = offset.vz * ONE / scale;
            scale = (ratan2(offset.vx, offset.vz) - ratan2(stickX, stickY)) & 0xFFF;

            if (scale < 8 || scale > 4087) {
                offset.vx = oldX;
                offset.vz = oldZ;
            }
        }

        D_800EB9B8->unk38.vx = offset.vx;
        D_800EB9B8->unk38.vz = offset.vz;
    }

    if (offset.pad != 0) {
        func_800C4650(D_800EB9B8->unk44, D_800EB9B8->unk2E);
    }

    if (offset.pad == 0) {
        if (vs_main_buttonsPressed.all & PADRdown) {
            vs_battle_playMenuLeaveSfx();
            arg0->pad = 1;
            return 1;
        }
        if (vs_main_buttonsPressed.all & PADRright) {
            vs_battle_playMenuSelectSfx();
            D_800EB9B8->unk38.pad = 1;
            D_800EB9B8->unk0[0].unk0 |= 0x80;
            D_800EB9B8->unk0[1].unk0 &= 0x7F;
        }
    } else if (vs_main_buttonsPressed.all & PADRdown) {
        vs_battle_playMenuLeaveSfx();
        D_800EB9B8->unk0[0].unk0 &= 0x7F;
        D_800EB9B8->unk0[1].unk0 |= 0x80;
        D_800EB9B8->unk38.pad = 0;

        for (stickX = 0; stickX < D_800EB9B8->unk2E; ++stickX) {
            D_800F19CC_t5* trigger = &D_800EB9B8->unk44[stickX];

            if ((trigger->unk9 >> 4) == 0) {
                func_8009FE74(trigger->unk9, trigger->unkA);
            }
        }
    } else if (vs_main_buttonsPressed.all & PADRright) {
        vs_battle_playMenuSelectSfx();
        result = 1;
    }

    m = func_800C085C(D_800EB9B8->unk0[0].unk4.values, D_800EB9B8->unk0[0].unk2);
    setViewMatrix();

    for (;;) {
        switch (D_800EB9B8->unk0[0].unk0 & 0x7F) {
        case 1:
            scale = (D_800EB9B8->unk38.vy * 2) / flags.unk1;
            scale = SquareRoot12(ONE - scale * scale);
            break;
        case 2:
        case 3:
            scale = ONE;
            break;
        case 4:
            scale = (flags.unk1 * 32 + D_800EB9B8->unk38.vy) * 128 / flags.unk1;
            break;
        case 5:
            scale = -D_800EB9B8->unk38.vy * 128 / flags.unk1;
            break;
        }

        setVector(arg0, D_800EB9B8->unk0[0].unk8.vec.vx,
            D_800EB9B8->unk0[0].unk8.vec.vy + D_800EB9B8->unk38.vy,
            D_800EB9B8->unk0[0].unk8.vec.vz);

        if (arg0->vy < -1) {
            break;
        }

        D_800EB9B8->unk38.vy = -D_800EB9B8->unk0[0].unk8.vec.vy - 2;
    }

    func_800C2E24(arg0, m, scale);
    stickX = (D_800EB9B8->unk38.vx * scale + ONE / 2) >> 12;
    stickY = (D_800EB9B8->unk38.vz * scale + ONE / 2) >> 12;
    arg0->vx += (stickX * m->m[0][0] + stickY * m->m[2][0] + ONE / 2) >> 12;
    arg0->vz += (stickX * m->m[0][2] + stickY * m->m[2][2] + ONE / 2) >> 12;

    value = getCollisionMapDimensions(0);

    if (((u_int)arg0->vx >= (value & 0xFFFF) * 8)
        || ((u_int)arg0->vz >= (value >> 16) * 8)) {
        if (arg0->vx < 0) {
            arg0->vx = 0;
        }
        if (arg0->vx >= (value & 0xFFFF) * 8) {
            arg0->vx = (value & 0xFFFF) * 8 - 1;
        }
        if (arg0->vz < 0) {
            arg0->vz = 0;
        }
        if (arg0->vz >= (value >> 16) * 8) {
            arg0->vz = (value >> 16) * 8 - 1;
        }

        stickX = arg0->vx - D_800EB9B8->unk0[0].unk8.vec.vx;
        stickY = arg0->vz - D_800EB9B8->unk0[0].unk8.vec.vz;
        value = (m->m[0][0] * m->m[2][2] - m->m[0][2] * m->m[2][0] + ONE - 1) / ONE;

        if ((scale != 0) && (value != 0)) {
            D_800EB9B8->unk38.vx =
                (stickX * m->m[2][2] - stickY * m->m[2][0]) / value * ONE / scale;
            D_800EB9B8->unk38.vz =
                (-stickX * m->m[0][2] + stickY * m->m[0][0]) / value * ONE / scale;
        }

        stickX = (D_800EB9B8->unk38.vx * scale + ONE / 2) >> 12;
        stickY = (D_800EB9B8->unk38.vz * scale + ONE / 2) >> 12;
        arg0->vx = D_800EB9B8->unk0[0].unk8.vec.vx
                 + ((stickX * m->m[0][0] + stickY * m->m[2][0] + ONE / 2) >> 12);
        arg0->vz = D_800EB9B8->unk0[0].unk8.vec.vz
                 + ((stickX * m->m[0][2] + stickY * m->m[2][2] + ONE / 2) >> 12);
    }

    renderAoeCursor(arg0, adjustingPlane);

    if (!(D_800EB9B8->unk0[1].unk0 & 0x80)) {
        D_800EB9B8->unk0[1].unk1 = 0;
        stickX = ((VECTOR*)arg0)->vx;
        stickY = ((VECTOR*)arg0)->vy;
        ((VECTOR*)&D_800EB9B8->unk0[1].unk8)->vx = stickX;
        ((VECTOR*)&D_800EB9B8->unk0[1].unk8)->vy = stickY;
    }

    if (result) {
        func_800C4650(D_800EB9B8->unk44, D_800EB9B8->unk2E);
    }

    return result;
}

void func_800C513C(int arg0, int arg1)
{
    if (!(arg0 & 0xF0)) {
        func_8009FE74(arg0, arg1);
    }
}

void func_800C5164(int arg0, int arg1, int arg2)
{
    if (!(arg0 & 0xF0)) {
        func_8009FD5C(arg0, arg1, arg2);
    }
}

void func_800C518C(int arg0, void* arg1)
{
    if (!(arg0 & 0xF0)) {
        setActorLightColor(arg0, arg1);
    }
}

void func_800C51B4(int mode)
{
    D_800F19CC_t5* entries = D_800EB9B8->unk40;
    int i;
    int group;
    if (D_800EB9B8->unk31) {
        if (mode == 3) {
            return;
        }
        for (i = 0; i < D_800EB9B8->unk2C; ++i) {
            void* data;
            group = entries[i].unk9;
            if (group >> 4) {
                continue;
            }
            if (mode == 1) {
                func_800C513C(group, entries[i].unkA);
                data = NULL;
            } else {
                func_800C5164(group, 0, entries[i].unkA);
                data = &D_800EB9B8->unk34;
            }
            func_800C518C(group, data);
        }
        return;
    }
    i = D_800EB9B8->unk2D;
    if (i == 255) {
        return;
    }
    if (mode & 1) {
        group = D_800EB9B8->unk2F;
        if (!(group >> 4)) {
            func_800C513C(group, D_800EB9B8->unk30);
            func_800C518C(group, NULL);
        }
    }
    if (mode & 2) {
        D_800EB9B8->unk2F = entries[i].unk9;
        D_800EB9B8->unk30 = entries[i].unkA;
        group = D_800EB9B8->unk2F;
        if (group >> 4) {
            return;
        }
        func_800C5164(group, 0, D_800EB9B8->unk30);
        func_800C518C(group, &D_800EB9B8->unk34);
    }
}

void func_800C5360(int group)
{
    int first = 0;
    int i;
    if (D_800F4CB1 > D_800F4CB0) {
        for (i = 0; i < D_800EB9B8->unk2C; ++i) {
            if (D_800EB9B8->unk40[i].unk9 != group) {
                continue;
            }
            if (!first) {
                first = i + 1;
            }
            D_800F4C70[1][D_800F4CB0++] = i;
        }
        D_800F4CA0[D_800F4CB2] = first - 1;
        D_800F4C90[D_800F4CB2++] = group;
        return;
    }
    for (i = 0; i < D_800EB9B8->unk2C; ++i) {
        if (D_800EB9B8->unk40[i].unk9 != group) {
            continue;
        }
        if (!first) {
            first = i + 1;
        }
        D_800F4C70[0][D_800F4CB1++] = i;
    }
    D_800F4CA8[D_800F4CB3] = first - 1;
    D_800F4C98[D_800F4CB3++] = group;
}

void func_800C553C(void)
{
    int size;
    int group;
    int i;
    int count;
    D_800F4CB0 = 0;
    D_800F4CB1 = 0;
    D_800F4CB2 = 0;
    D_800F4CB3 = 0;
    for (size = 6; size > 0; --size) {
        for (group = 0; group < 16; ++group) {
            count = 0;
            for (i = 0; i < D_800EB9B8->unk2C; ++i) {
                if (D_800EB9B8->unk40[i].unk9 == group) {
                    ++count;
                }
            }
            if (count == size) {
                func_800C5360(group);
            }
        }
    }
    for (i = 0; i < D_800EB9B8->unk2C; ++i) {
        group = D_800EB9B8->unk40[i].unk9;
        if (group >> 4) {
            func_800C5360(group);
        }
    }
    i = D_800F4CB1;
    if (i < D_800F4CB0) {
        i = D_800F4CB0;
    }
    D_800F4CB4 = ((16 - i) * 11) >> 1;
}

void func_800C56C0(void)
{
    int i;

    func_800C51B4(1);

    for (i = 0; i < D_800F4CB1; ++i) {
        D_800EB9B8->unk990[D_800F4C70[0][i]].unk0 = 3;
    }

    for (i = 0; i < D_800F4CB0; ++i) {
        D_800EB9B8->unk990[D_800F4C70[1][i]].unk0 = 2;
    }
}

D_800EB9B8_unk990* func_800C5798(int arg0, int arg1, int arg2)
{
    int temp_v1;
    D_800EB9B8_unk990* item = &D_800EB9B8->unk990[arg0];
    D_800F19CC_t5* src = &D_800EB9B8->unk40[arg0];

    vs_battle_rMemzero(item, sizeof *item);
    item->unk0 = arg1;
    item->unk6 = arg2 * 11 + 32;
    temp_v1 = *(int*)&src->unk0.vz;
    item->unk8 = *(int*)&src->unk0;
    item->unkC = temp_v1;

    if (arg1 == 2) {
        item->unk4 = 320;
        item->limbName = vs_battle_limbNames[src->unk8] + 1;
    } else {
        item->unk4 = -72;
        item->limbName = vs_battle_limbNames[src->unk8];
        item->unk7 = 1;
    }
    return item;
}

char* getStatusString(uint arg0)
{
    int i;
    arg0 >>= 5;
    for (i = 0; i < 24; i++) {
        if ((arg0 >> i) & 1) {
            return (char*)&vs_battle_statusStrings
                [vs_battle_statusStrings[VS_statusStrings_INDEX_strDown + i]];
        }
    }
    return (char*)&vs_battle_statusStrings[VS_statusStrings_OFFSET_empty];
}

int func_800C58F8(u_char* selection)
{
    D_800F19CC_t5* entry;
    D_800EB9B8_unk990* item;
    int i;
    int limb;
    int kind;

    if (selection == NULL) {
        D_800EABAA = 0;

        return 0;
    }

    if (D_800EABAA == 0) {

        D_800EB9B8->unk34 = 0x808080;

        vs_battle_initInformationTextBox(0);
        func_800C51B4(2);
        func_800C553C();

        if (D_800EB9B8->unk2C == 0) {
            D_800EABAA = 16;
        }
    }

    *selection = 0xFF;

    if (D_800EABAA < 16) {
        if ((D_800EABAA >= D_800F4CB1) && (D_800EABAA >= D_800F4CB0)) {
            D_800EABAA = 18;

            return 0;
        }

        if (D_800EABAA < D_800F4CB1) {

            i = D_800F4C70[0][D_800EABAA];
            item = func_800C5798(i, 2, D_800EABAA);

            if (D_800EABAA != 0) {

                kind = D_800F4C70[0][D_800EABAA - 1];

                if (D_800EB9B8->unk40[i].unk9 != D_800EB9B8->unk40[kind].unk9) {
                    item->unk7 = 1 - D_800EB9B8->unk990[kind].unk7;
                } else {
                    item->unk7 = D_800EB9B8->unk990[kind].unk7;
                }
            }
        }

        if (D_800EABAA < D_800F4CB0) {

            i = D_800F4C70[1][D_800EABAA];
            item = func_800C5798(i, 3, D_800EABAA);

            if (D_800EABAA != 0) {

                kind = D_800F4C70[1][D_800EABAA - 1];

                if (D_800EB9B8->unk40[i].unk9 != D_800EB9B8->unk40[kind].unk9) {
                    item->unk7 = 1 - D_800EB9B8->unk990[kind].unk7;
                } else {
                    item->unk7 = D_800EB9B8->unk990[kind].unk7;
                }
            }
        }

    next:
        ++D_800EABAA;

    } else {

        switch (D_800EABAA) {
        case 16:

            vs_battle_textBoxes[7].unk0.shape = 1;

            vs_battle_setTextBox(
                7, (char*)&vs_battle_doorStrings[vs_battle_doorStrings[0]]);

            if (vs_main_buttonsPressed.all & (PADRdown | PADRright)) {
                vs_battle_playMenuLeaveSfx();
                D_800EABAA = 17;
            }

            break;

        case 17:
            D_800EB9AC = D_800EB9B8->unk0[0].unk1 == 2;
            D_800EABAA = 21;

            break;

        case 18:
            if (func_800C1D84() == 0) {
                break;
            }

            goto next;

        case 19:
            if (++D_800EB9B8->unk990[D_800EB9B8->unk2D].unk3 == 34) {
                D_800EB9B8->unk990[D_800EB9B8->unk2D].unk3 = 18;
            }

            D_800EB9B8->unk990[D_800EB9B8->unk2D].unk1 = 0;

            if (vs_main_buttonsPressed.all & PADRdown) {

                vs_battle_playMenuLeaveSfx();
                func_800C56C0();

                D_800EB9AC = D_800EB9B8->unk0[0].unk1 == 2;
                D_800EABAA = 21;

                break;
            }

            *selection = D_800EB9B8->unk2D;

            if (vs_main_buttonsPressed.all & PADRright) {
                func_800C56C0();
                D_800EABAA = 20;

                break;
            }

            kind = D_800EB9B8->unk2D;

            if (vs_main_buttonRepeat & PADL2) {

                for (i = 0; i < D_800F4CB3; ++i) {
                    if (D_800F4C98[i] == D_800EB9B8->unk40[kind].unk9) {
                        break;
                    }
                }

                if (i != D_800F4CB3) {

                    if (++i == D_800F4CB3) {
                        if (D_800F4CB2 != 0) {
                            D_800EB9B8->unk2D = D_800F4C70[1][0];
                        }
                    } else {
                        D_800EB9B8->unk2D = D_800F4CA8[i];
                    }

                } else {

                    for (i = 0; i < D_800F4CB2; ++i) {
                        if (D_800F4C90[i] == D_800EB9B8->unk40[kind].unk9) {
                            break;
                        }
                    }

                    if (++i == D_800F4CB2) {
                        D_800EB9B8->unk2D = D_800F4C70[0][0];
                    } else {
                        D_800EB9B8->unk2D = D_800F4CA0[i];
                    }
                }
            } else {

                for (i = 0; i < D_800F4CB1; ++i) {
                    if (D_800F4C70[0][i] == kind) {
                        break;
                    }
                }

                if (i != D_800F4CB1) {

                    if ((vs_main_buttonsPressed.all & PADLleft) && (D_800F4CB0 != 0)) {

                        if (i >= D_800F4CB0) {
                            i = D_800F4CB0 - 1;
                        }

                        D_800EB9B8->unk2D = D_800F4C70[1][i];

                    } else {
                        do {

                            if (vs_main_buttonRepeat & PADLup) {
                                if (i == 0) {

                                    if (D_800F4CB0 != 0) {
                                        D_800EB9B8->unk2D = D_800F4C70[1][D_800F4CB0 - 1];
                                        goto changed;
                                    }

                                    i = D_800F4CB1 - 1;

                                } else {
                                    --i;
                                }
                            }

                            if (vs_main_buttonRepeat & PADLdown) {
                                if (i == D_800F4CB1 - 1) {

                                    if (D_800F4CB0 != 0) {
                                        D_800EB9B8->unk2D = D_800F4C70[1][0];
                                        goto changed;
                                    }

                                    i = 0;

                                } else {
                                    ++i;
                                }
                            }

                            D_800EB9B8->unk2D = D_800F4C70[0][i];

                        } while (0);
                    }

                } else {
                    do {

                        for (i = 0; i < D_800F4CB0; ++i) {
                            if (D_800F4C70[1][i] == kind) {
                                break;
                            }
                        }

                        if (vs_main_buttonsPressed.all & PADLright) {

                            if (i >= D_800F4CB1) {
                                i = D_800F4CB1 - 1;
                            }

                            D_800EB9B8->unk2D = D_800F4C70[0][i];

                        } else {

                            if (vs_main_buttonRepeat & PADLup) {

                                if (i == 0) {
                                    D_800EB9B8->unk2D = D_800F4C70[0][D_800F4CB1 - 1];
                                    goto changed;
                                }

                                --i;
                            }

                            if (vs_main_buttonRepeat & PADLdown) {

                                if (i == D_800F4CB0 - 1) {
                                    D_800EB9B8->unk2D = D_800F4C70[0][0];
                                    goto changed;
                                }

                                ++i;
                            }

                            D_800EB9B8->unk2D = D_800F4C70[1][i];
                        }

                    } while (0);
                }
            }

        changed:
            D_800EB9B8->unk990[D_800EB9B8->unk2D].unk1 = 1;

            if (kind != D_800EB9B8->unk2D) {

                D_800EB9B8->unk990[D_800EB9B8->unk2D].unk3 = 0;

                vs_battle_playMenuChangeSfx();
                func_800C51B4(3);
            }

            entry = &D_800EB9B8->unk40[D_800EB9B8->unk2D];
            i = entry->unk9;
            limb = entry->unk8;

            if (i >> 4) {
                vs_battle_printfArgs.strings[0] = (char*)&vs_battle_statusStrings
                    [vs_battle_statusStrings[VS_statusStrings_INDEX_blocker + (i >> 5)]];
            } else if (limb == 16) {
                vs_battle_printfArgs.strings[0] = vs_battle_actors[i]->stats->name;
            } else {
                vs_battle_printfArgs.strings[0] =
                    (char*)&vs_battle_statusStrings[vs_battle_statusStrings[limb]];
            }

            for (kind = 1; kind < 6; ++kind) {
                vs_battle_printfArgs.strings[kind] =
                    (char*)&vs_battle_statusStrings[VS_statusStrings_OFFSET_empty];
            }

            kind = entry->effect;

            if ((limb == 16) && !(i >> 4)
                && (vs_battle_actors[i]->role & actorRoleModelOnly)) {
                kind = 5;
                vs_battle_printfArgs.strings[1] =
                    (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                            [entry->unkE == 0 ? VS_statusStrings_INDEX_indestructable
                                              : VS_statusStrings_INDEX__3]];
            } else if (kind == 0x3A) {
                kind = 1;
            } else if (kind == 0x3B) {
                kind = 2;
            } else if (kind == 0x3E) {
                kind = 3;
            } else if (kind == 0x3F) {
                kind = 4;
            } else {
                vs_battle_printfArgs.strings[1] =
                    (char*)&vs_battle_statusStrings[VS_statusStrings_OFFSET_line23];
                vs_battle_printfArgs.strings[6] = getStatusString(entry->unk10);
                kind = 0;
            }

            vs_battle_printfArgs.strings[2] =
                (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                        [entry->unk14 + VS_statusStrings_INDEX_indestructable]];

            if (kind != 0) {
                if (kind < 5) {
                    vs_battle_printfArgs.strings[1] =
                        (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                                [VS_statusStrings_INDEX_mpTemplate - (kind & 1)]];
                    vs_battle_printfArgs.strings[5] =
                        (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                                [entry->enemyClass + VS_statusStrings_INDEX_human]];
                }

                vs_battle_printfArgs.strings[3] =
                    (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                            [entry->unk15 + VS_statusStrings_INDEX_empty]];
                vs_battle_printfArgs.strings[4] =
                    (char*)&vs_battle_statusStrings[vs_battle_statusStrings
                            [entry->unk16 + VS_statusStrings_INDEX_physical]];
            }

            vs_battle_printfArgs.integers[0] = entry->unkC;
            vs_battle_printfArgs.integers[1] = entry->unkE;

            vs_battle_printf(D_800EB9B8->text,
                (char*)&vs_battle_statusStrings[VS_statusStrings_OFFSET_targetTemplate]);
            vs_battle_setTextBox(7, D_800EB9B8->text);

            break;

        case 20:
            *selection = D_800EB9B8->unk2D;

            // fallthrough
        case 21:
            vs_battle_dismissTextBox(7);
            func_800C06E0();

            return 1;
        }
    }

    return 0;
}

void func_800C64D0(u_long* arg0, int* arg1)
{
    int a3 = 0xFFFFFF;
    int temp_t0 = ((u_long)(arg0 - 1) & a3);

    while ((*arg0 & a3) != temp_t0) {
        arg0 = (u_long*)((*arg0 & a3) | 0x80000000);
    }

    *arg0 = (*arg0 & 0xFF000000) | ((u_long)arg1 & a3);
    *arg1 = (int)((*arg1 & 0xFF000000) | temp_t0);
}

void vs_battle_renderTextRawColor(char const* text, int x, int color, u_long* nextPrim)
{
    u_long* prim = vs_scratch.nextPrim;
    int y = x >> 16;
    u_char c;

    x = (short)x;

    if (nextPrim == NULL) {
        nextPrim = vs_scratch.frontOt;
    }

    prim[0] = vs_getTagAddr(prim + 2) | 0x01000000;
    prim[1] = _get_mode(0, 0, vs_uiGetTPage(0, 0, tex0));
    prim += 2;

    while ((c = *text++) != 0) {
        u_int width;
        u_int index;

        c -= ' ';

        if (c >= '[' - ' ') {
            if (c == rawTextKern - ' ') {
                --x;
            }
        } else if (c - (rawTextAlignRight - ' ') < 2u) {
            u_char const* scan;
            u_char ch;

            for (width = 0, scan = text; (ch = *scan++) != 0;) {
                ch -= ' ';

                if (ch > '[' - ' ') {
                    continue;
                }

                width += (D_800EB7B4[ch >> 1] >> ((ch << 2) & 4)) & 0xF;
                ch -= 'A' - ' ';

                if (ch <= 'Z' - 'A') {
                    index = *scan - 'A';

                    if (index <= 'Z' - 'A') {
                        index += ch * 26;
                        width -= (D_800EB708[index >> 2] >> ((index & 3) * 2)) & 3;
                    }
                }
            }

            x -= width >> (c - (rawTextAlignRight - ' '));
        } else {
            width = (D_800EB7B4[c >> 1] >> ((c << 2) & 4)) & 0xF;

            if (width == 0) {
                continue;
            }

            index = D_800EB7D4[c];
            prim[0] = vs_getTagAddr(prim + 5) | 0x04000000;
            prim[1] = vs_getRGB0Raw(primSprt, color);
            prim[2] = vs_getXY_2(x, y);
            prim[3] = vs_uiGetUV0ClutAt((index & 0xFE) + vs_uiU(font),
                (index & 1) * 10 + vs_uiV(font), VS_UI_CLUT_2);
            prim[4] = vs_getWH(width, 10);

            if (c == '*' - ' ') {
                prim[2] = vs_getXY_2(x - 1, y - 1);
                prim[3] = vs_uiUV0Clut(fontAsterisk);
                prim[4] = vs_getWH(width, 11);
            }

            prim += 5;
            x += width;
            c -= 'A' - ' ';

            if (c <= 'Z' - 'A') {
                index = *text - 'A';

                if (index <= 'Z' - 'A') {
                    index += c * 26;
                    x -= (D_800EB708[index >> 2] >> ((index & 3) * 2)) & 3;
                }
            }
        }
    }

    *prim = *nextPrim & 0xFFFFFF;
    *nextPrim = vs_getTagAddr(vs_scratch.nextPrim);
    vs_scratch.nextPrim = prim + 1;
}

void vs_battle_renderTextRaw(char const* text, int xy, void* nextPrim)
{
    vs_battle_renderTextRawColor(text, xy, vs_getRGB(128, 128, 128), nextPrim);
}

#pragma vsstring(start)

void writeStringTerminator(char* str) { *str = '\0'; }

char* vs_battle_printf(char* dest, char* src)
{
    int divisor;
    int integer;
    int c;

    c = *src++;

    while (c != '\0') {
        if (c >= vs_char_control) {
            switch (c) {
            case vs_char_printHex:
                c = *src++;
                integer = vs_battle_printfArgs.integers[c % 10];
                if (integer < 0) {
                    integer = -integer;
                    *dest++ = '-';
                }
                if (c < 10) {
                    if (integer == 0) {
                        *dest++ = '0';
                    } else {
                        for (divisor = 0x10000000; (integer / divisor) == 0;
                            divisor >>= 4)
                            ;
                        while (divisor != 0) {
                            *dest++ = (integer / divisor) & 0xF;
                            divisor >>= 4;
                        }
                    }
                } else {
                    c = (c / 10) - 1;
                    divisor = 1;
                    while (c != 0) {
                        --c;
                        divisor *= 16;
                    }
                    while (divisor != 0) {
                        *dest++ = (integer / divisor) & 0xF;
                        divisor >>= 4;
                    }
                }
                break;
            case vs_char_printDecimal:
                c = *src++;
                integer = vs_battle_printfArgs.integers[c % 10];
                if (integer < 0) {
                    integer = -integer;
                    *dest++ = '-';
                }
                if (c < 10) {
                    if (integer == 0) {
                        *dest++ = 0;
                    } else {
                        for (divisor = 1000000000; (integer / divisor) == 0;
                            divisor /= 10)
                            ;
                        while (divisor != 0) {
                            *dest++ = (integer / divisor) % 10;
                            divisor /= 10;
                        }
                    }
                } else {
                    c = (c / 10) - 1;
                    for (divisor = 1; c != 0; --c) {
                        divisor *= 10;
                    }
                    while (divisor != 0) {
                        *dest++ = (integer / divisor) % 10;
                        divisor /= 10;
                    }
                }
                break;
            case vs_char_printString:
                dest =
                    vs_battle_printf(dest, vs_battle_printfArgs.strings[(u_char)*src++]);
                break;
            default:
                *dest++ = c;
                *dest++ = *src++;
            }
        } else {
            *dest++ = c;
        }
        c = *src++;
    }
    *dest = c;
    return dest;
}
#pragma vsstring(end)

int vs_battle_setTextBox(int boxId, char* str)
{
    vs_TextBox* box = &vs_battle_textBoxes[boxId];

    if (str != NULL) {
        box->string = str;
        box->speed = 1;
        box->unk4 = 0;
        box->prevChunksPrinted = 0;
        if (!(box->unk0.speakerActor & 0x20)) {
            func_800AAD4C(box->unk0.speakerActor, 0, box->speakerAnimation + 1, 1);
            box->unk2C = 1;
        }
        return 0;
    }

    if ((box->speed != 0xFFFF) && (box->speed != 0)) {
        return -1;
    }

    return 0;
}

int selectTextBox(u_char boxMask)
{
    vs_TextBox tempBox;
    short yPositions[8];
    int i;
    int j;
    int tempOrder;
    int selectedIndex;
    u_int count = 0;

    if (textBoxSelector.count == 0) {

        for (i = 0; i < 8; ++i) {
            yPositions[i] = 0x7FFF;
            if ((boxMask >> i) & 1) {
                ++count;
                yPositions[i] = vs_battle_textBoxes[i].y;
            }
        }

        for (i = 0; i < count; ++i) {
            int sortedIndex = 0;
            for (j = 0; j < 8; ++j) {
                if (yPositions[sortedIndex] > yPositions[j]) {
                    sortedIndex = j;
                }
            }
            textBoxSelector.order[i] = sortedIndex;
            yPositions[sortedIndex] = 0x7FFF;
        }

        // The second scratch flag is the script's preselected choice (1-based)
        selectedIndex = vs_main_stateFlags.scriptScratch[1] - 1;

        if (selectedIndex >= count) {
            selectedIndex = 0;
        }

        textBoxSelector.selectedIndex = 0;
        textBoxSelector.count = count;
    } else {
        selectedIndex = textBoxSelector.selectedIndex;
        count = textBoxSelector.count;

        if (vs_main_buttonsPressed.all
            & (PADL2 | PADR2 | PADL1 | PADR1 | PADRup | PADRright | PADRdown
                | PADRleft)) {
            vs_battle_playMenuSelectSfx();
            textBoxSelector.count = 0;
            return selectedIndex + 1;
        }

        if (vs_main_buttonsPressed.all & PADLup) {
            int v0 = selectedIndex - 1;
            selectedIndex = v0 + count;
        }

        if (vs_main_buttonsPressed.all & PADLdown) {
            ++selectedIndex;
        }

        selectedIndex %= count;
    }

    if (selectedIndex != textBoxSelector.selectedIndex) {
        vs_battle_playMenuChangeSfx();
        textBoxSelector.selectedIndex = selectedIndex;
    }

    j = selectedIndex;

    for (i = 0; i < count; ++i) {
        if (textBoxSelector.order[j] < textBoxSelector.order[i]) {
            j = i;
        }
    }

    tempOrder = textBoxSelector.order[selectedIndex];
    textBoxSelector.order[selectedIndex] = textBoxSelector.order[j];
    textBoxSelector.order[j] = tempOrder;

    tempBox = vs_battle_textBoxes[tempOrder];
    vs_battle_textBoxes[tempOrder] =
        vs_battle_textBoxes[textBoxSelector.order[selectedIndex]];
    vs_battle_textBoxes[textBoxSelector.order[selectedIndex]] = tempBox;

    for (i = 0; i < count; ++i) {
        vs_battle_textBoxes[textBoxSelector.order[i]].brightness =
            i == selectedIndex ? 0x80 : 0x40;
    }

    return 0;
}

#pragma vsstring(start)

int vs_battle_getTextLineLength(char* str)
{
    int length = 0;

    while (1) {
        u_char c = *str++;
        if (c < '\f') {
            length += vs_battle_characterWidths[c];
            continue;
        } else if ((c == '\f') || (c == '\0') || (c == '\n')) {
            return length / 6;
        } else if (c == vs_char_spacing) {
            length += *str++;
        } else if (c == vs_char_printDecimal) {
            c = *str++;
            if (c > '9') {
                length += (c / 10) * 6;
            }
        } else if (c >= vs_char_chunkSize) {
            ++str;
        }
    }
}

int vs_battle_printVariableWidthFontChar(u_int glyphId, int x, int y, u_long* ot)
{
    int glyphRow;
    u_int glyphCol;
    u_long* sprite;

    if (glyphId == ' ') {
        return x + 6;
    }

    glyphId += fontTable * 0xBD;
    sprite =
        vs_battle_setSprite(fontBrightness, (x & 0xFFFF) | (y << 0x10), 0xC000C, ot + 3);
    sprite[1] = 0xE100002D;
    glyphRow = glyphId / 21;
    glyphCol = glyphId % 21;
    sprite[4] = ((glyphCol * 0xC) | (glyphRow * 0xC00)
                 | ((((((D_800F4CB8 * 0x10) + 0x340) >> 4) & 0x3F) | 0x3780) << 0x10));
    return x + vs_battle_characterWidths[glyphId];
}

void vs_battle_setFontStyle(int arg0)
{
    fontTable = 0;
    fontBrightness = 384;
    D_800F4CB8 = arg0;
}

void printVariableWidthFont(vs_TextBox* arg0)
{
    char intBuf[16];
    u_long* sp20 = D_800F51B8 + D_800F4E80 * 4;
    int done = 0;
    int sfx = 0;
    int chunksPrinted = 0;
    char* savedString;
    int speed = 1;
    int justify = 0;
    int inInlineString = 0;
    int postContinuation = 0;
    int charsRemaining = arg0->speed;

    int printX;
    int printY;
    int temp_v0;
    int var_a0;
    int var_a2;
    int hexBufPos;
    int decInt;
    int decBufPos;
    char* currentString;
    u_short temp_v1;
    u_int currentChar;
    u_int opcodeParam;

    if (charsRemaining != 0) {

        fontTable = arg0->unk0.unk0_0 != 4;
        fontBrightness = arg0->brightness;
        D_800F4CB8 = (1 - (*((char*)arg0) & 1)) * 4;

        if (arg0->unk0.unk0_0 == 2) {
            fontTable = 0;
            D_800F4CB8 = 0;
        }
        currentString = arg0->string;
        printX = arg0->xIndent;
        printY = arg0->yIndent;

        arg0->unk0.done = 0;

        while (charsRemaining > 0) {
            if (postContinuation != 0) {
                --postContinuation;
            }
            currentChar = *currentString;
            ++currentString;
            if (currentChar < 0xEC) {
                if (currentChar < '\f') {
                    printX = vs_battle_printVariableWidthFontChar(
                        currentChar, printX, printY, sp20);
                    charsRemaining -= speed;
                    ++chunksPrinted;
                    continue;
                }

                switch (currentChar - 0xE5) {
                case 0: // 0xE5 New page
                    arg0->string = currentString;
                    done = (arg0->speed = 1);
                    arg0->prevChunksPrinted = 0;
                    break;
                case 1: // 0xE6 Continuation arrow
                    if (charsRemaining == 1) {
                        if ((*(&vs_main_buttonsPressed.pad[0].low)) != 0) {
                            charsRemaining = 0;
                        } else {
                            done =
                                (arg0->unk0.arrowAnimFrame + vs_gametime_vblanksPerFrame)
                                % 24;
                            printX = vs_battle_printVariableWidthFontChar(
                                0xBC - (done >> 3), printX, printY, sp20);
                            arg0->unk0.arrowAnimFrame = done;
                        }
                        done = 1;
                    } else {
                        --charsRemaining;
                        postContinuation = 2;
                    }
                    break;
                case 2: // 0xE7 Termination
                    if (inInlineString != 0) {
                        currentString = savedString;
                        inInlineString = 0;
                    } else {
                        temp_v1 = arg0->unk2C;
                        temp_v0 = temp_v1 << 0x10;
                        if (temp_v0 > 0) {
                            arg0->unk2C = ((temp_v0 >> 0x12) - temp_v1);
                        }
                        arg0->unk0.done = 1;
                        if (((*(&vs_main_buttonsPressed.pad[0].low)) != 0)
                            || (postContinuation != 0)) {
                            arg0->speed = 0xFFFF;
                        }
                        done = 1;
                    }
                    break;
                case 3: // 0xE8 New line
                    printX = arg0->xIndent;
                    if (justify != 0) {
                        printX += ((arg0->charsPerLine * 2)
                                      - vs_battle_getTextLineLength(currentString))
                                * 3;
                    }
                    printY += 13;
                    break;
                }
                if (done != 0) {
                    break;
                }
            } else {
                opcodeParam = *currentString;
                ++currentString;

                switch (currentChar) {
                case 0xF8: // Character buffer chunking size
                    speed = opcodeParam;
                    break;
                case 0xF9: // Play sfx
                    sfx = opcodeParam;
                    break;
                case 0xFA: // Offset x
                    currentChar = 256;
                    if (opcodeParam >= 240) {
                        printX = printX - currentChar + opcodeParam;
                    } else {
                        printX += opcodeParam;
                    }
                    break;
                case 0xFB: // Manipulate font
                    if (opcodeParam & 0xF8) { // Offset y
                        printY += opcodeParam >> 3;
                    } else {
                        if (opcodeParam == 6) { // Font table 0
                            fontTable = 0;
                        } else if (opcodeParam == 5) { // Font table 1
                            fontTable = 1;
                        } else if (opcodeParam == 4) { // Justify
                            justify ^= 1;
                            if (justify != 0) {
                                printX =
                                    (((arg0->charsPerLine * 2)
                                         - vs_battle_getTextLineLength(currentString))
                                        * 3)
                                    + arg0->xIndent;
                            }
                        } else { // Color
                            D_800F4CB8 = (D_800F4CB8 & 4) | opcodeParam;
                        }
                    }
                    break;
                case 0xFC:
                    if (arg0->unk2C > 0) {
                        arg0->unk2C = -opcodeParam;
                    }
                    break;
                case 0xFD: // Print hex
                    hexBufPos = 0;
                    var_a2 = vs_battle_printfArgs.integers[opcodeParam % 10];
                    var_a0 = 0x10000000;
                    if (var_a2 < 0) {
                        var_a2 = -var_a2;
                        intBuf[0] = 0xA7;
                        hexBufPos = 1;
                    }
                    if (opcodeParam < 10) {
                        if (var_a2 == 0) {
                            intBuf[hexBufPos++] = 0;
                        } else {

                            while ((var_a2 / var_a0) == 0) {
                                var_a0 >>= 4;
                            }

                            while (var_a0 != 0) {
                                intBuf[hexBufPos++] = (var_a2 / var_a0) & 0xF;
                                var_a0 >>= 4;
                            }
                        }
                    } else {
                        opcodeParam = (opcodeParam / 10) - 1;
                        var_a0 = 1;
                        while (opcodeParam != 0) {
                            --opcodeParam;
                            var_a0 *= 16;
                        }
                        while (var_a0 != 0) {
                            intBuf[hexBufPos++] = (var_a2 / var_a0) & 0xF;
                            var_a0 >>= 4;
                        }
                    }
                    intBuf[hexBufPos] = 0xE7;
                    savedString = currentString;
                    currentString = intBuf;
                    inInlineString = 1;
                    break;
                case 0xFE: // Print decimal
                    decBufPos = 0;
                    decInt = vs_battle_printfArgs.integers[opcodeParam % 10];
                    var_a2 = 1000000000;
                    if (decInt < 0) {
                        decInt = -decInt;
                        intBuf[0] = 0xA7; // -
                        decBufPos = 1;
                    }
                    if (opcodeParam < 10) {
                        if (decInt == 0) {
                            intBuf[decBufPos] = 0;
                            ++decBufPos;
                        } else {

                            while ((decInt / var_a2) == 0) {
                                var_a2 /= 10;
                            }

                            while (var_a2 != 0) {
                                intBuf[decBufPos++] = (decInt / var_a2) % 10;
                                var_a2 /= 10;
                            }
                        }
                    } else {
                        opcodeParam = (opcodeParam / 10) - 1;
                        var_a2 = 1;
                        while (opcodeParam != 0) {
                            var_a2 *= 10;
                            --opcodeParam;
                        }
                        while (var_a2 != 0) {
                            intBuf[decBufPos++] = (decInt / var_a2) % 10;
                            var_a2 /= 10;
                        }
                    }
                    intBuf[decBufPos] = 0xE7;
                    savedString = currentString;
                    currentString = intBuf;
                    inInlineString = 1;
                    break;
                case 0xFF: // Print string reference
                    savedString = currentString;
                    currentString = (char*)vs_battle_printfArgs.strings[opcodeParam];
                    inInlineString = 1;
                    break;
                }
            }
        }

        if (charsRemaining <= 0) {
            arg0->speed += vs_gametime_vblanksPerFrame >> 1;
        }

        if ((arg0->prevChunksPrinted != chunksPrinted) && (sfx != 0)) {
            vs_main_playSfxDefault(0x7E, sfx);
        }

        if (!(arg0->unk0.speakerActor & 0x20)) {
            if (arg0->unk2C != 0) {
                ++arg0->unk2C;
            } else {
                func_800AAD4C(arg0->unk0.speakerActor, 0, 0, 0);
            }
        }
        arg0->prevChunksPrinted = chunksPrinted;
    }
}

#pragma vsstring(end)

// Looks like some unholy union of hasm and compiled code, leaving as raw asm
int printFixedWidthFontChar(int charId, int x, int y, int width, int height, int scale);
__asm__("glabel printFixedWidthFontChar;"
        "addu       $sp, -8;"
        "addu       $t7, $a0, $zero;"
        "addu       $t3, $a1, $zero;"
        "addu       $t0, $a2, $zero;"
        "addu       $t5, $a3, $zero;"
        "lui        $t9, (0x1F800000 >> 16);"
        "lw         $t6, 0x18($sp);"
        "lw         $t8, 0x1C($sp);"
        "lw         $t4, (0x1F800000 & 0xFFFF)($t9);"
        "li         $v0, 0x8F;"
        "beq        $t7, $v0, 0f;"
        "sw         $s0, 0x0($sp);"
        "addu       $t5, $t3;"
        "addu       $t6, $t0;"
        "srl        $t5, 16;"
        "sra        $v0, $t0, 16;"
        "sll        $t0, $v0, 16;"
        "sra        $v0, $t6, 16;"
        "sll        $t6, $v0, 16;"
        "lui        $a1, 0xFF;"
        "lui        $v0, %hi(fontTable);"
        "or         $a1, 0xFFFF;"
        "lui        $t2, %hi(D_800F51B8);"
        "lui        $a0, %hi(D_800F4CB8);"
        "lbu        $v0, %lo(fontTable)($v0);"
        "lbu        $a2, %lo(D_800F4CB8)($a0);"
        "sll        $v1, $v0, 1;"
        "addu       $v1, $v0;"
        "sll        $v0, $v1, 6;"
        "subu       $v0, $v1;"
        "addu       $t7, $v0;"
        "la         $v0, vs_battle_characterWidths;"
        "addu       $v0, $t7, $v0;"
        "lui        $v1, %hi(D_800F4E80);"
        "sll        $a2, 4;"
        "addu       $a2, 0x340;"
        "srl        $a2, 4;"
        "and        $a2, 0x3F;"
        "or         $a2, 0x3780;"
        "lbu        $v0, 0x0($v0);"
        "lbu        $a3, %lo(D_800F4E80)($v1);"
        "mult       $v0, $t8;"
        "sll        $a2, 16;"
        "sll        $a3, 4;"
        "lw         $v0, %lo(D_800F51B8)($t2);"
        "or         $a3, 0xC;"
        "addu       $v0, $a3, $v0;"
        "lw         $v1, 0x0($v0);"
        "or         $v0, $t5, $t0;"
        "sw         $v0, 0x10($t4);"
        "lui        $v0, 0x900;"
        "and        $v1, $a1;"
        "li         $a1, 0x86186187;"
        "mflo       $t1;"
        "or         $v1, $v0;"
        "lui        $v0, %hi(fontBrightness);"
        "multu      $t7, $a1;"
        "sw         $v1, 0x0($t4);"
        "lw         $v1, %lo(fontBrightness)($v0);"
        "or         $v0, $t5, $t6;"
        "sw         $v0, 0x20($t4);"
        "sw         $v1, 0x4($t4);"
        "addu       $t8, $t3, $t1;"
        "srl        $t3, 16;"
        "or         $t0, $t3, $t0;"
        "or         $t1, $t3, $t6;"
        "sw         $t0, 0x8($t4);"
        "sw         $t1, 0x18($t4);"
        "mfhi       $a1;"
        "subu       $v0, $t7, $a1;"
        "srl        $v0, 1;"
        "addu       $a1, $v0;"
        "srl        $a1, 4;"
        "sll        $v0, $a1, 2;"
        "addu       $v0, $a1;"
        "sll        $v0, 2;"
        "addu       $v0, $a1;"
        "subu       $v0, $t7, $v0;"
        "sll        $v1, $v0, 1;"
        "addu       $v1, $v0;"
        "sll        $t3, $v1, 2;"
        "addiu      $t5, $t3, 0xC;"
        "sll        $a0, $a1, 1;"
        "addu       $a0, $a1;"
        "sll        $a0, 10;"
        "addiu      $t6, $a0, 0xC00;"
        "addu       $v0, $t8, $zero;"
        "or         $v1, $t3, $a0;"
        "or         $v1, $a2;"
        "or         $a0, $t5, $a0;"
        "sw         $v1, 0xC($t4);"
        "lui        $v1, 0xD;"
        "or         $a0, $v1;"
        "or         $v1, $t3, $t6;"
        "sw         $v1, 0x1C($t4);"
        "or         $v1, $t5, $t6;"
        "sw         $v1, 0x24($t4);"
        "sll        $v1, $t4, 8;"
        "sw         $a0, 0x14($t4);"
        "lw         $a0, %lo(D_800F51B8)($t2);"
        "srl        $v1, 8;"
        "addu       $a3, $a0;"
        "sw         $v1, 0x0($a3);"
        "addiu      $v1, $t4, 0x28;"
        "j          1f;"
        "sw         $v1, 0($t9);"
        "0:;"
        "sll        $v0, $t8, 1;"
        "addu       $v0, $t8;"
        "sll        $v0, 1;"
        "addu       $v0, $t3, $v0;"
        "1:;"
        "lw         $s0, 0x0($sp);"
        "j          $ra;"
        "addiu      $sp, 0x8;"
        "endlabel printFixedWidthFontChar;");

#pragma vsstring(start)
void printFixedWidthFont(vs_TextBox* ctx, int scale)
{
    int justify = 0;
    char* str = ctx->string;
    int charWidth = scale * 12;
    int charHeight = charWidth;
    int lineHeight = scale * 13;

    if (ctx->speed != 0) {
        int temp_s6;
        int done;
        int printX = (ctx->unk24 << 0x10) + ((ctx->xIndent - ctx->x) * scale);
        int printY = (ctx->unk26 << 0x10) + ((ctx->yIndent - ctx->y) * scale);

        D_800F4CB8 = (1 - (*((char*)ctx) & 1)) * 4;
        fontTable = ctx->unk0.unk0_0 != 4;
        fontBrightness = ctx->brightness;

        temp_s6 = printX;

        if (ctx->unk0.unk0_0 == 2) {
            fontTable = 0;
            D_800F4CB8 = 0;
        }

        done = ctx->brightness;
        fontBrightness = done | (done << 8) | (done << 0x10) | 0x2C000000;
        done = 0;

        while (1) {
            u_int currentChar = *str++;

            if (currentChar < 0xEC) {
                if (currentChar < '\f') {
                    printX = printFixedWidthFontChar(
                        currentChar, printX, printY, charWidth, charHeight, scale);
                    continue;
                }

                switch (currentChar - '\f') {
                case 2: // 0xE7 Termination
                    done = 1;
                    break;
                case 3: // 0xE8 New line
                    printX = temp_s6;
                    if (justify != 0) {
                        printX = temp_s6
                               + (((ctx->charsPerLine * 2)
                                      - vs_battle_getTextLineLength(str))
                                   * (charWidth >> 2));
                    }
                    printY += lineHeight;
                    break;
                }
                if (done != 0) {
                    break;
                }
            } else {
                u_int opcodeParam = *str++;

                switch (currentChar - 0xF8) {
                case 2: // Offset x
                    if (opcodeParam >= 0xF0) {
                        printX -= ((256 - opcodeParam) * charWidth) / 12;
                    } else {
                        printX += (opcodeParam * charWidth) / 12;
                    }
                    break;
                case 3: // Manipulate font
                    if (opcodeParam & 0xF8) { // Offset y
                        printY += (opcodeParam >> 3) * scale;
                    } else {
                        if (opcodeParam == 6) { // Font table 0
                            fontTable = 0;
                        } else if (opcodeParam == 5) { // Font table 1
                            fontTable = 1;
                        } else if (opcodeParam == 4) { // Justify
                            justify ^= 1;
                            if (justify != 0) {
                                printX = temp_s6
                                       + (((ctx->charsPerLine * 2)
                                              - vs_battle_getTextLineLength(str))
                                           * (charWidth >> 2));
                            }
                        } else { // Color
                            D_800F4CB8 = (D_800F4CB8 & 4) | opcodeParam;
                        }
                    }
                    break;
                }
            }
        }
    }
}
#pragma vsstring(end)

static void blendGlyph(u_short* destination, u_int glyph, int stride, u_int alpha)
{
    RECT rect;
    u_short pixels[36];
    u_short packed;
    int row;
    int column;
    u_short* output;
    u_int inverse = 0x10000 - alpha;

    setRECT(&rect, (glyph % 21) * 3 + 832, (glyph / 21) * 12, 3, 12);
    StoreImage(&rect, (u_long*)pixels);
    DrawSync(0);

    for (row = 0; row < 12; ++row, destination += stride) {
        for (column = 0, output = destination; column < 12; ++column, ++output) {
            u_short source;
            u_int index;

            if (column & 3) {
                packed >>= 4;
            } else {
                packed = pixels[(column >> 2) + row * 3];
            }

            index = packed & 15;
            source = index;

            if (index == 0) {
                continue;
            }

            source = glyphPalette[source];
            *output =
                (((((*output & 31) * inverse) + ((source & 31) * alpha)) >> 16) & 31)
                | (((((*output & 0x3E0) * inverse) + ((source & 0x3E0) * alpha)) >> 16)
                    & 0x3E0)
                | (((((*output & 0x7C00) * inverse) + ((source & 0x7C00) * alpha)) >> 16)
                    & 0x7C00);
        }
    }
}

#pragma vsstring(start)
void renderTextImmediate(vs_TextBox* arg0, int arg1)
{
    RECT rect;
    int height;
    int _y;
    int done = 0;
    u_short* buf;
    int width;
    int x = arg0->x;
    int y = arg0->y;
    int justify = 0;
    char* str = arg0->string;
    u_int printX = arg0->xIndent - x;
    u_int printY;

    _y = y;
    printY = arg0->yIndent - y;
    width = arg0->charsPerLine * 12 + 10;
    height = arg0->lineCount * 13 + 4;

    if ((x < 0) || (y < 0) || ((x + width) >= 320) || ((y + height) >= 224)) {
        return;
    }

    buf = vs_main_allocHeapR(width * height * 2);

    if ((arg1 >> 0x10) != 0) {
        arg1 = 0x10000;
    }

    setRECT(&rect, x + vs_main_frameBuf * 320, y, width, height);
    StoreImage(&rect, (void*)buf);

    fontTable = 1;

    while (1) {
        u_int currentChar = *str++;

        if (currentChar < 0xEC) {
            if (currentChar < '\f') {
                if (currentChar != ' ') {
                    currentChar += fontTable * 21 * 9;
                    if (((width - 12) >= printX) && ((height - 12) >= printY)) {
                        blendGlyph(
                            buf + (printX + printY * width), currentChar, width, arg1);
                    }
                }
                printX += vs_battle_characterWidths[currentChar];
            } else {
                switch (currentChar - '\f') {
                case 2:
                    if (vs_main_buttonsPressed.all & PADRright) {
                        arg0->speed = 0xFFFF;
                    }
                    done = 1;
                    break;
                case 3:
                    printX = arg0->xIndent - x;
                    if (justify != 0) {
                        printX +=
                            ((arg0->charsPerLine * 2) - vs_battle_getTextLineLength(str))
                            * 3;
                    }
                    printY += 13;
                    break;
                }
                if (done != 0) {
                    break;
                }
            }
        } else {
            u_int opcodeParam = *str++;
            switch (currentChar - 0xF8) {
            case 2:
                currentChar = 256;
                if (opcodeParam >= 0xF0) {
                    printX = printX - currentChar + opcodeParam;
                } else {
                    printX += opcodeParam;
                }
                break;
            case 3:
                if (opcodeParam & 0xF8) {
                    printY += opcodeParam >> 3;
                } else {
                    if (opcodeParam == 6) {
                        fontTable = 0;
                    } else if (opcodeParam == 5) {
                        fontTable = 1;
                    } else if (opcodeParam == 4) {
                        justify ^= 1;
                        if (justify != 0) {
                            printX = ((((arg0->charsPerLine * 2)
                                           - vs_battle_getTextLineLength(str))
                                          * 3)
                                         + arg0->xIndent)
                                   - x;
                        }
                    }
                }
                break;
            }
        }
    }
    vs_battle_renderImage(
        (x + (vs_main_frameBuf * 320)) | (_y << 0x10), buf, width | (height << 0x10));
    DrawSync(0);
    vs_main_freeHeapR(buf);
}
#pragma vsstring(end)

void loadGim(int id, int vramSlot)
{
    vs_CdFile file;
    Gim* var_s0;
    int i;

    if (gims == NULL) {
        var_s0 = vs_main_allocHeapR(sizeof *var_s0 * 3);
        gims = var_s0;
        var_s0->data = vs_main_allocHeapR((char)gimLbas[id] << 0xB);

        for (i = 0; i < 3; ++i) {
            *(u_short*)var_s0 = 0;
            var_s0->loading = 1;
            var_s0->loadState = 1;
            var_s0->vramSlot = vramSlot;
            var_s0->brightness = 0x80;
            var_s0->id = id;
            var_s0->x = 0;
            var_s0->y = 0;
            var_s0->scale = 0x1000;
            ++var_s0;
        }
        file.lba = gimLbas[id] >> 8;
        file.size = (u_char)gimLbas[id] << 0xB;
        gims->cdQueueSlot = vs_main_allocateCdQueueSlot(&file);
        vs_main_cdEnqueue(gims->cdQueueSlot, gims->data);
    }
}

void activateGimImage(u_int image, UNUSED void* arg1, UNUSED u_char* arg2)
{
    Gim* gim = &gims[image];
    int step;
    int next;
    int i;

    gim->visible = 1;

    if (gim->drawMode == 2) {
        u_short* p = gim->widths;
        int angle = vs_battle_getRandBits(9);
        int target = vs_battle_getRandBits(10);

        for (i = 0; i < 240; ++i) {
            p[i] = (rsin(angle) >> 3) + 320;
            step = vs_battle_getRandBits(8) - 64;
            next = vs_battle_getRandBits(10);

            if (target < angle) {
                angle -= step;

                if (target >= angle) {
                    target = next;
                }
            } else {
                angle += step;

                if (angle >= target) {
                    target = next;
                }
            }

            if (angle < 0) {
                angle = 128;
                target = vs_battle_getRandBits(10);
            }
        }
    }

    if (gim->drawMode == 3) {
        func_8007DFF0(gims->vramSlot + gims->pageCount, 1, 6);
    }
}

void unloadGim(void)
{
    Gim* var_s0 = gims;

    if ((var_s0 != NULL) && (var_s0->loadState == 3)) {
        int i;

        func_8007E0A8(var_s0->vramSlot, var_s0->pageCount, 6);

        for (i = 0; i < 3; ++i) {
            if (var_s0->drawMode == 3) {
                func_8007E0A8(gims->vramSlot + gims->pageCount, 1, 6);
            }
            ++var_s0;
        }

        vs_main_freeHeapR(gims);

        gims = NULL;
    }
}

void func_800C8778(void)
{
    Gim* gim = gims;
    Gim* second = gim + 1;
    Gim* third = gim + 2;
    int i;
    int j;
    int count;
    int width;
    int height;
    UNUSED int _[2];

    if (gim == NULL) {
        return;
    }

    switch (gim->loadState) {
    case 0:
        break;
    case 1:
        if (gim->cdQueueSlot->state != 4) {
            return;
        }

        vs_main_freeCdQueueSlot(gim->cdQueueSlot);

        count = gim->data[0];
        width = count & 0xFF;
        j = count >> 8;
        count = width * j + 4;
        gim->columns = width;
        gim->rows = j;

        for (i = 0; i < count; ++i) {
            gim->imageTable[i] = gim->data[i];
        }

        if (gim->data[3] != 0) {
            int tiles;

            width = gim->data[count];
            tiles = width >> 8;
            second->columns = width;
            second->rows = tiles;
            width = (width & 0xFF) * tiles + 4;

            for (i = 0; i < width; ++i) {
                second->imageTable[i] = gim->data[i + count];
            }

            count += width;

            if (gim->data[3] == 2) {
                width = gim->data[count];
                tiles = width >> 8;
                third->columns = width;
                third->rows = tiles;
                width = (width & 0xFF) * tiles + 4;

                for (i = 0; i < width; ++i) {
                    third->imageTable[i] = gim->data[i + count];
                }

                count += width;
            }
        }

        count = (count + 1) & 0xFFFE;
        width = (gim->vramSlot - 24) * 64;
        vs_battle_renderImage((width + 512) | 0x1FF0000, gim->data + count, 0x10040);

        for (j = 0; j < 3; ++j) {
            Gim* current = &gim[j];

            switch (current->imageTable[2]) {
            case 0:
                current->is8Bit = 0;
                current->backdropColor = gim->data[count + j * 16];
                break;
            case 1:
                current->is8Bit = 1;
                current->backdropColor = gim->data[count + 64];
                break;
            case 2:
                current->is8Bit = 1;
                current->backdropColor = gim->data[count + 320];
                current->slotClut = 1;
                vs_battle_renderImage(
                    (width + 512) | 0x1FF0000, gim->data + (count + 320), 0x10100);
                break;
            }
        }

        vs_main_loadClut(gim->data + (count + 64), 3, 0, 256);

        i = gim->data[1];
        height = i >> 8;
        i &= 0xFF;
        j = (i + 16) / 17;
        gim->pageCount = j;
        second->pageCount = j;
        third->pageCount = j;
        height *= 16;
        count += height;
        func_8007DFF0(gim->vramSlot, gim->pageCount, 6);

        while (i > 0) {
            vs_battle_renderImage((width + 512) | 0x1000000, gim->data + count,
                i >= 17 ? 0xFF0040 : ((i * 15) << 16) | 64);
            i -= 17;
            count += 0x3FC0;
            width += 64;
        }

        gim->loadState = 2;
        break;
    case 2:
        vs_main_freeHeapR(gim->data);

        for (j = 0; j < 3; ++j) {
            gim[j].loading = 0;
        }

        gim->loadState = 3;
        break;
    case 3:
        for (j = 0; j < 3; ++j) {
            if (gim[j].visible) {
                func_800CCA90(j);
            }
        }

        break;
    }
}

int vs_battle_loadMenuPrg(int arg0)
{
    vs_MenuState* state = &vs_battle_menuState;
    int subMenu = arg0 & 0x1F;

    if (subMenu == vsMenuIdClosing) {
        return 1;
    }

    if (subMenu == vsMenuIdMain && loadedSubMenu > 0) {
        return 1;
    }

    if (loadedSubMenu != subMenu) {
        void* overlaySlot;
        vs_CdFile file;
        u_int fileData;

        loadedSubMenu = subMenu;
        state->loading = 1;

        if (vs_battle_shortcutInvoked != 5) {
            fileData = menuLbas[subMenu];
        } else {
            fileData = VS_MAINMENU_PRG_LBA << 8 | VS_MAINMENU_PRG_SIZE >> 11;
        }

        file.lba = fileData >> 8;
        file.size = (fileData & 0xFF) << 11;
        state->cdQueue = vs_main_allocateCdQueueSlot(&file);

        if (subMenu == 0) {
            overlaySlot = vs_overlay_slots[1];
        } else {
            overlaySlot = vs_overlay_slots[2];
        }

        vs_main_cdEnqueue(state->cdQueue, overlaySlot);
    }

    if (state->loading == 0) {
        if (menuBgUnpackedBuf != NULL) {

            vs_main_freeHeapR(menuBgUnpackedBuf);

            menuBgUnpackedBuf = NULL;

            vs_mainMenu_initInventory();
        }

        return 1;
    }

    if (state->cdQueue->state == CdQueueStateLoaded) {

        vs_main_freeCdQueueSlot(state->cdQueue);
        vs_main_wait();

        state->loading = 0;

        if (D_800F4FDB != 0) {
            if (vs_battle_shortcutInvoked == 5) {
                vs_mainMenu_miscItemsShortcutMenu(1);
                return 0;
            }
            return 1;
        }

        if (subMenu == 0) {
            menuBgUnpackedBuf = (u_int*)vs_main_allocHeapR(0xB400);
            vs_mainMenu_unpackMenubg(menuBgUnpackedBuf);
        }
    }

    return 0;
}

void vs_battle_initInformationTextBox(enum informationTextBoxHeader header)
{
    vs_battle_initTextBox(7, (header << 8) | 4, 0, 1, 0, 4, 0, 0);
}

vs_MenuItem* vs_battle_getMenuItem(int id) { return vs_battle_menuItems + id; }

vs_MenuItem* vs_battle_setMenuItem(
    int row, int x, int y, int w, int backgroundColor, char const* text)
{
    vs_MenuItem* menuItem;
    vs_MenuItem* var_a0;
    int i;
    u_int c;

    menuItem = &vs_battle_menuItems[row];
    menuItem->state = menuItemStateIdle;
    menuItem->w = w;
    menuItem->backgroundColor = backgroundColor;

    vs_battle_rMemzero(&menuItem->gradientState, 0x3C);

    var_a0 = menuItem;
    menuItem->x = x;
    menuItem->y = y;

    for (i = 0; i < 31;) {

        c = *text++;
        if (c == vs_char_spacing) {
            var_a0->text[i++] = c;
            c = *text++;
        } else if (c == vs_char_terminator) {
            var_a0->text[i] = 0xFF;
            break;
        } else if (c >= vs_char_nonPrinting) {
            continue;
        }

        var_a0->text[i++] = c;
    }

    return menuItem;
}

/**
 * Lerps between two colors.
 *
 * @param brightness Color multiplier
 * @param blendFactor Proportion of color0 to color1
 */
u_int lerpColor(u_int color0, u_int color1, int brightness, int blendFactor)
{
    u_int i;
    u_int ret = 0;

    for (i = 0; i < 3; ++i) {
        u_int temp_lo = ((((color0 >> 0x10) & 0xFF) * (8 - blendFactor))
                            + (((color1 >> 0x10) & 0xFF) * blendFactor))
                      * brightness;
        color0 <<= 8;
        ret = (ret << 8) + (temp_lo >> 0xA);
        color1 <<= 8;
    }

    return ret;
}

int vs_battle_uiGradientStop(u_int gradient, u_int colorIndex, int brightness)
{
    u_int color0;
    u_int color1;

    if (colorIndex < 9) {
        color0 = lerpColor(0x6B4100, 0x6C8219, 0x80, colorIndex);
        color1 = lerpColor(0x330500, 0x262801, 0x80, colorIndex);
    } else {
        color0 = D_800EBBB8[((colorIndex >> 3) - 2)];
        color1 = D_800EBBC0[((colorIndex >> 3) - 2)];
    }

    return lerpColor(color0, color1, brightness, gradient);
}

void vs_battle_renderMenuItem(vs_MenuItem* menuItem)
{

    int y = menuItem->gradientState;
    u_long* scratch = vs_scratch.frontOt + 2;
    int w = menuItem->w;
    int bgColor = menuItem->backgroundColor;
    char* text = menuItem->text;

    if (menuItem->state != menuItemStateInactive) {
        int temp_v1;
        int x;
        int c;
        int var_s2;
        char* pText;
        int color;
        u_long* prim;
        char** v;

        if ((menuItem->highlighted | menuItem->selected) && !menuItem->unselectable) {
            y = 8;
        }

        color = menuItem->fontColor;

        if (color == 0) {
            color = menuItem->unselectable * 3;
        }

        vs_battle_setFontStyle(color + 4);

        temp_v1 = menuItem->x;
        var_s2 = temp_v1 + 6;

        if ((menuItem->rowIcon - 1) < 23u) {
            var_s2 = temp_v1 + 22;
        }

        c = text[0];
        pText = text + 1;

        while (c != 0xFF) {
            if (c == vs_char_spacing) {
                var_s2 += *pText++;
            } else {
                var_s2 = vs_battle_printVariableWidthFontChar(
                    c, var_s2, menuItem->y, scratch - 3);
            }
            c = *pText++;
        }

        c = vs_battle_uiGradientStop(8 - y, bgColor, 128);
        var_s2 = vs_battle_uiGradientStop(y, bgColor, 128);

        if (bgColor & 7) {
            menuItem->backgroundColor = (bgColor + 1) & 0xF;
        }

        if (y != 0) {
            menuItem->gradientState = y - 1;
        }

        x = *(int*)&menuItem->x;
        y = x >> 0x10;
        x &= 0xFFFF;

        vs_battle_addTile(scratch + 1, 0x60000000, vs_getXY_2(x + 2, y + 2), w | 0xC0000);

        prim = vs_scratch.nextPrim;

        prim[0] = ((*scratch & 0xFFFFFF) | 0x0A000000);
        prim[1] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOn);
        prim[2] = vs_getRGB0Raw(primPolyG4, c);
        prim[3] = (x | (y << 0x10));
        prim[4] = var_s2;
        prim[5] = (((x + w) & 0xFFFF) | (y << 0x10));
        prim[6] = c;
        prim[7] = (x | ((y + 12) << 0x10));
        prim[8] = var_s2;
        prim[9] = (((x + w) & 0xFFFF) | ((y + 12) << 0x10));
        prim[10] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOff);

        *scratch = vs_getTagAddr(prim);
        vs_scratch.nextPrim = prim + 11;

        v = &menuItem->subText;
        if (*v != NULL) {
            vs_battle_renderTextRaw(*v, (x - 10) | ((y + 1) << 0x10), scratch);
        }
    }
}

int func_800C930C(int mode)
{
    u_int selected = vs_battle_submenuStates[0];
    vs_MenuItem* items = vs_battle_menuItems;
    u_int enabled = vs_main_settings.menuFlags;
    u_int mask;

    if (mode) {
        if (mode == 2 && !vs_main_settings.cursorMemory) {
            selected = 0;
        }

        while (!((enabled >> selected) & 1)) {
            selected = (selected + 1) % 10;
        }

        vs_battle_submenuStates[0] = selected;
        vs_battle_rMemzero(vs_battle_menuItems, 0xB24);
        mask = 9;

        for (mode = 0; mode < 10; ++mode) {
            if ((enabled >> mode) & 1) {
                items[mode].animationStep = mask++;
            }
        }

        D_800F4CC0 = -mask;
        return 0;
    }

    if (D_800F4CC0 < 0) {
        ++D_800F4CC0;

        for (selected = 0, mode = 0; mode < 10; ++mode) {
            u_char step;

            if (!((enabled >> mode) & 1)) {
                continue;
            }

            step = items[mode].animationStep;

            if (step != 0) {
                items[mode].animationStep = --step;
            }

            vs_battle_setMenuItem(mode, vs_battle_rowAnimationSteps[step] + 194,
                menuTopY + selected * menuRowHeight, menuRowWidth,
                mode == 10 ? menuItemBgOlive : menuItemBgBlue,
                (char*)&vs_battle_menuStrings[vs_battle_menuStrings[mode]]);
            ++selected;
            mask = vs_battle_menuLockFlags;
            items[0].unselectable = (mask & vsMenuLockMagic) != 0;
            items[1].unselectable = (mask & vsMenuLockBreakArts) != 0;
            items[3].unselectable = (mask & vsMenuLockItems) != 0;
            items[5].unselectable = vs_battle_getCurrentSceneId() == 0;
        }

        return 0;
    }

    if (vs_main_buttonsPressed.all & PADRright) {
        vs_battle_playMenuSelectSfx();
        items[selected].highlighted = 1;
        items[selected].backgroundColor = menuItemBgBlueTealBlend;
        vs_battle_textBoxes[7].state = 0;
        return selected + 1;
    }

    items[selected].highlighted = 0;

    if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {
        vs_battle_playMenuLeaveSfx();
        vs_battle_textBoxes[7].state = 0;
        return -1;
    }

    if (vs_main_buttonRepeat & PADLup) {
        do {
            selected = (selected + 9) % 10;
        } while (!((enabled >> selected) & 1));
    }

    if (vs_main_buttonRepeat & PADLdown) {
        selected = (selected + 1) % 10;
    }
    while (!((enabled >> selected) & 1)) {
        selected = (selected + 1) % 10;
    }

    if (selected != vs_battle_submenuStates[0]) {
        vs_battle_playMenuChangeSfx();
        vs_battle_submenuStates[0] = selected;
    }

    items[selected].highlighted = 1;
    D_800F4CC0 = vs_battle_drawCursor(D_800F4CC0, (items[selected].y >> 4) - 1);

    if (items[selected].unselectable) {
        u_int conditions;

        if (vs_main_buttonsState & (PADLup | PADLdown)) {
            return 0;
        }

        vs_battle_initInformationTextBox(1);
        vs_battle_textBoxes[7].state = 11;
        vs_battle_setTextBox(
            7, (char*)&vs_battle_menuStrings[VS_menuStrings_OFFSET_commandDisabled]);
        mask = 0;

        if (selected == 0) {
            mask = vsMenuLockMagic;
        }

        if (selected == 1) {
            mask = vsMenuLockBreakArts;
        }

        if (selected == 3) {
            mask = vsMenuLockItems;
        }

        conditions = vs_battle_menuLockFlags & mask;

        for (mode = 0; mode < 9; ++mode) {
            if (conditions & (1 << mode)) {
                break;
            }
        }

        vs_battle_printfArgs.strings[0] =
            (char*)&vs_battle_menuStrings[vs_battle_menuStrings[mode + 12]];
    } else {
        vs_battle_textBoxes[7].state = 0;
    }

    return 0;
}

void updateMenu(void)
{
    vs_MenuItem* var_s2;
    int temp_s1;
    int miscIndex;
    int i;
    int var_s0;

    var_s2 = vs_battle_menuItems;
    var_s0 = vs_battle_menuState.currentMenu;

    if (var_s0 == (vsMenuIdClosed | vsMenuIdFromMainMenu)) {
        vs_battle_menuResult.state = menuResultStateReady;
        vs_battle_menuState.currentMenu = vsMenuIdClosed;
    }

    temp_s1 = var_s0 & 0x3F;

    if (temp_s1 != vsMenuIdClosed) {
        if (vs_battle_loadMenuPrg(0) != 0) {

            if (vs_battle_shortcutInvoked == 5) {
                vs_mainMenu_miscItemsShortcutMenu(0);
                return;
            }

            vs_mainMenu_exec(var_s0);
            return;
        }

        if (temp_s1 == vsMenuIdMain) {

            miscIndex = func_800C930C(0);

            if (miscIndex != 0) {

                var_s0 = vsMenuIdClosing;

                if (miscIndex > 0) {
                    var_s0 = miscIndex | vsMenuIdFromMainMenu;
                }

                vs_battle_menuState.currentMenu = var_s0;
            }
        }

        if ((var_s0 >= vsMenuIdClosing) || (temp_s1 == vsMenuIdMain)) {
            for (i = 0; i < menuItemsPerLevel; ++i) {
                vs_battle_renderMenuItem(var_s2);
                ++var_s2;
            }
        }
    }
}

void renderDigit(int font, int xy, int digit, u_long* before)
{
    u_long* prim = vs_battle_setSpriteDefaultTexPage(
        128, xy + ((font & 2) << 0x10), (0x05CA0576 >> (font * 4)) & 0xF000F, before);

    prim[4] = vs_uiGetUV0ClutAt(32, 11, VS_UI_CLUT_0);

    if (font != 2) {
        ((short*)prim)[8] = ((((digit * 2) + 64) * (font + 3)) - 192);
    }
}

int vs_battle_renderValue(int font, int xy, int value, u_long* before)
{
    int new_var;

    if (before == NULL) {
        before = vs_scratch.depthOt - 4;
    }

    do {
        value = vs_battle_toBCD(value);

        renderDigit(font, xy, value & 0xF, before);

        new_var = xy - 5;
        xy = new_var - font;
        value >>= 4;
    } while (value != 0);

    return xy;
}

void vs_battle_renderStatBar(int colorIndex, int w, u_long* before, int xy)
{
    int rgb0;
    u_int rgb1;
    u_long* primBuf;

    rgb1 = D_800EBC04[colorIndex];
    primBuf = vs_scratch.nextPrim;

    rgb0 = (((w * 0xFF) + ((rgb1 & 0xFF) * (0x40 - w))) >> 6)
         | ((((w * 0xF0) + (((rgb1 >> 8) & 0xFF) * (0x40 - w))) >> 6) << 8)
         | ((((w * 0x9E) + ((rgb1 >> 16) * (0x40 - w))) >> 6) << 16);

    primBuf[0] = (*before & 0xFFFFFF) | (w == 0 ? 0x03000000 : 0x0D000000);
    primBuf[1] = vs_getRGB0(primTile, 0x00, 0x28, 0x40);
    primBuf[2] = xy;
    primBuf[3] = 0x50042;
    primBuf[4] = vs_getTpage(0, 0, clut4Bit, semiTransparencyHalf, ditheringOn);
    primBuf[5] = rgb0 | (primPolyG4 << 24);
    xy += vs_getXY(1, 1);
    primBuf[6] = xy;
    primBuf[7] = rgb1;
    primBuf[8] = xy + w;
    xy += vs_getXY(0, 3);
    primBuf[9] = rgb0;
    primBuf[10] = xy;
    primBuf[11] = rgb1;
    rgb1 = w;
    primBuf[12] = xy + rgb1;
    primBuf[13] = vs_getTpage(0, 0, 0, 0, 0);
    *before = vs_getTagAddr(primBuf);
    vs_scratch.nextPrim = primBuf + 14;
}

void renderStatBar(int colorIndex, int current, int max)
{
    u_long* prim = vs_scratch.depthOt - 3;
    int xy = D_800EBBDC[colorIndex] - D_800EB9B0;

    if (max != 0) {
        vs_battle_renderStatBar(colorIndex, (((current << 6) + max) - 1) / max, prim, xy);
        if (colorIndex & 2) {
            xy += 54 | (3 << 0x10);
            if (colorIndex == 3) {
                current = (current + 0xFF) >> 8;
            }
        } else {
            xy = vs_battle_renderValue(0, xy + (56 | ((u_short)-8 << 0x10)), max, NULL);
            renderDigit(2, xy, 0, prim);
            xy += (u_short)-7 | ((u_short)-2 << 0x10);
        }
        vs_battle_renderValue(1, xy, current, NULL);
        vs_battle_setSpriteDefaultTexPage(0x180, D_800EBBEC[colorIndex] - D_800EB9B0,
            D_800EBBFC[colorIndex] | 0x90000, prim)[4] =
            D_800EBC00[colorIndex] | 0x37F60000;
    }
}

static void renderStatusIcon(int arg0, int arg1, int arg2)
{
    int var_s1;
    int var_s2;
    u_long* temp_a0;

    if ((arg0 != 0xFF) && (D_800EB9B0 == 0)) {

        var_s2 = vs_battle_statusIconTexOffsets[arg0];
        arg2 = (arg2 * 0x10) + 0xA0;

        if (arg1 < 0) {
            var_s2 -= arg1;
            var_s1 = arg1 + 0x10;
        } else {
            arg2 += arg1;
            var_s1 = 0x10 - arg1;
        }

        temp_a0 = vs_battle_setSpriteDefaultTexPage(
            0x80, arg2 | 0x80000, var_s1 | 0x100000, vs_scratch.depthOt - 1);

        temp_a0[4] = (var_s2 | (((0x0F0F906A >> arg0) & 1) ? 0x37F90000 : 0x37F80000));

        if ((arg0 & 0x10) && !(arg2 & 8)) {
            var_s2 = (arg0 & 3) * 8 + vs_uiUV(elementAir);
            if (var_s1 >= 9) {
                if (arg2 & 7) {
                    arg2 += 8;
                    var_s1 -= 8;
                } else {
                    int v0 = arg2 - 8;
                    arg2 = v0 + var_s1;
                    var_s1 = 8;
                }
            } else {
                int v0 = (arg0 & 3) * 8 + 0x3070;
                var_s2 = v0 - var_s1;
            }

            vs_battle_setSpriteDefaultTexPage(0x80, arg2 | 0x80000, var_s1 | 0x80000,
                vs_scratch.depthOt - 1)[4] = var_s2 | 0x37FF0000;
        }
    }
}

int vs_battle_getStatusFlags(vs_ActorStats* stats)
{
    int i;
    int temp_v1 = (u_int)stats->statuses >> 5;
    int var_a2 = temp_v1 & 0xFFFF;
    temp_v1 >>= 16;

    for (i = 0; i < 8; ++i) {
        if ((temp_v1 >> i) & 1) {
            var_a2 |= D_800EBC68[i] << 16;
        }
    }

    return var_a2;
}

int vs_battle_getLimbStatus(vs_ActorLimb* limb)
{
    int maxHp = limb->maxHp;

    if (limb->currentHp < 2) {
        return limbStatusCritical;
    }

    if ((limb->currentHp * 4) < maxHp) {
        return limbStatusDamaged;
    }

    if ((limb->currentHp * 4) < (maxHp * 3)) {
        return limbStatusWounded;
    }

    if (limb->currentHp < maxHp) {
        return limbStatusGood;
    }

    return limbStatusExcellent;
}

int func_800C9EB8(int arg0)
{
    int temp_s0 = func_800CABE0(0);
    int var_s2 = 0x180;

    switch (arg0) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (vs_battle_isSpellClassUnlocked((0x3021 >> (arg0 * 4)) & 0xF) == 0) {
            return 0;
        }
        if (temp_s0 & vsMenuLockMagic) {
            var_s2 = 0x140;
        }
        break;
    case 4:
        if (temp_s0 & vsMenuLockItems) {
            var_s2 = 0x140;
        }
        break;
    case 5:
    case 6:
        if (vs_battle_chainAbilitiesUnlocked(6 - arg0) == 0) {
            return 0;
        }
        break;
    case 7:
        if (breakArtsUnlocked() == 0) {
            return 0;
        }
        if (temp_s0 & vsMenuLockBreakArts) {
            var_s2 = 0x140;
        }
        break;
    default:
        break;
    }
    return var_s2;
}

void func_800C9F88(void) { D_800EBC78 = 1; }

static void renderQuickMenuBullet(int xy, int brightnessTransparency)
{
    u_long* prim = vs_battle_setSpriteDefaultTexPage(
        brightnessTransparency, xy, vs_uiWH(quickMenuBullet), vs_scratch.frontOt);

    prim[1] = _get_mode(0, 0, vs_uiGetTPage(0, 0, tex1));
    prim[4] = vs_uiUV0Clut(quickMenuBullet);
}

static void renderQuickMenu(void)
{
    int temp_s3;
    int temp_v0;
    int i;
    u_long* temp_v0_2;

    if (D_800EBC78 != 0) {
        if (D_800EBCE8 != 0) {
            D_800EBCE8 -= 1;
        }
    } else {
        D_800EBCE8 = vs_battle_animationIndices[D_800EBCE8];
    }

    if (D_800EBCE8 != 10) {

        temp_s3 = -vs_battle_rowAnimationSteps[D_800EBCE8];

        for (i = 0; i < 4; ++i) {
            temp_v0 = func_800C9EB8(i + 4);
            if (temp_v0 != 0) {
                renderQuickMenuBullet(
                    ((temp_s3 + D_800EBC98[i]) & 0xFFFF) | (D_800EBC98[i + 4] << 0x10),
                    temp_v0);
                temp_v0_2 = vs_battle_setSpriteDefaultTexPage(temp_v0,
                    ((temp_s3 + D_800EBCA0[i]) & 0xFFFF) | (D_800EBCA0[i + 4] << 0x10),
                    D_800EBCA8[i], vs_scratch.frontOt);
                temp_v0_2[1] = 0xE1000017;
                temp_v0_2[4] = (*((i) + D_800EBCB8) | 0x373D0000);
            }
        }

        vs_battle_setSpriteDefaultTexPage(0x180, ((temp_s3 + 0x48) & 0xFFFF) | 0x660000,
            vs_uiWH(buttonDPad), vs_scratch.frontOt)[4] = vs_uiUV0Clut(buttonDPad);
        temp_s3 = (0xA0 - temp_s3);

        for (i = 0; i < 4; ++i) {
            temp_v0 = func_800C9EB8(i);
            if (temp_v0 != 0) {
                renderQuickMenuBullet(
                    ((temp_s3 + D_800EBCC0[i]) & 0xFFFF) | (D_800EBCC0[i + 4] << 0x10),
                    temp_v0);
                temp_v0_2 = vs_battle_setSpriteDefaultTexPage(temp_v0,
                    (((temp_s3 + D_800EBCC8[i]) - 2) & 0xFFFF)
                        | (D_800EBCC8[i + 4] << 0x10),
                    D_800EBCD0[i], vs_scratch.frontOt);
                temp_v0_2[1] = 0xE1000017;
                temp_v0_2[4] = D_800EBCE0[i] | 0x373D0000;
            }
            vs_battle_setSpriteDefaultTexPage(
                0x80, temp_s3 + D_800EBC88[3 - i], 0x100010, vs_scratch.frontOt)[4] =
                (((3 - i) * 16) + vs_uiU(buttonTriangle))
                | vs_uiGetUV0Clut(0, vs_uiV(buttonTriangle), buttonTriangle);
        }
    }
    D_800EBC78 = 0;
}

void func_800CA2DC(void)
{
    int i;
    int j;
    int k;
    int risk;
    int selected;
    u_int count;
    u_int flags;
    u_char icon;
    u_long* prim;
    vs_ActorStats* stats = vs_battle_player->stats;
    void* nextPrim = vs_scratch.depthOt - 1;

    renderQuickMenu();

    if (D_800EB9CC == 1) {
        if (D_800EB9CD < 4) {
            D_800EBD64 = 0;
            ++D_800EB9CD;
        }
    } else if (D_800EB9CD != 0) {
        --D_800EB9CD;
    }

    if (D_800EB9CD != 0) {
        prim = vs_battle_setSprite(0x140,
            ((((D_800EB9CD * 3) - 4) << 16) - D_800EB9B0) | 0xEC, vs_uiWH(textBattleMode),
            vs_scratch.depthOt - 3);
        prim[1] = 0xE1000017;
        prim[2] += rsin(D_800EBD64 & 0x7FF) >> 5;
        prim[4] = vs_uiUV0Clut(textBattleMode);
        D_800EBD64 += vs_gametime_vblanksPerFrame * 64;
    }

    if (D_800EB9AF != 0) {
        if (D_800EB9B0 == 2097152) {
            return;
        }

        D_800EB9B0 += 524288;
    } else {
        k = vs_battle_textBoxes[7].state;
        if (!(vs_battle_lowerScreenUiState & 2)
            && ((k == 0) || (k != (vs_battle_textBoxes[7].animationDuration + 1)))) {
            k = 0xB80008;

            for (i = 0; i < 5; ++i) {
                j = i + (D_800EB9CC & 1) * 5;
                prim = vs_battle_setSpriteDefaultTexPage(
                    0, k + D_800EBCEC[j], D_800EBD14[j], nextPrim);
                prim[2] = D_800EBC54[vs_battle_getLimbStatus(
                              &vs_battle_player->stats->limbs[i])]
                        | 0x64000000;
                prim[4] = D_800EBD3C[j];
            }
        }
        if (D_800EB9B0 != 0) {
            D_800EB9B0 -= 524288;
        }
    }

    renderStatBar(0, stats->currentHp, stats->maxHp);
    renderStatBar(1, stats->currentMp, stats->maxMp);

    risk = stats->risk;
    k = risk;

    if (k != 0) {
        renderStatBar(2, k, 100);
    }

    if (risk == 0) {
        vs_battle_renderTextRaw(
            "RISK  ZERO", 0x16000C - D_800EB9B0, vs_scratch.depthOt - 3);
    }

    if (D_800EB9AE != 0) {
        return;
    }

    flags = vs_battle_getStatusFlags(stats);
    count = 0;
    selected = 0xFF;

    for (j = 0; j < 32; ++j) {
        if ((flags >> j) & 1) {
            if (j == D_800EB9D0[1]) {
                selected = count;
            }

            ++count;
        }
    }

    for (j = 0; j < 3; ++j) {
        if (!((flags >> D_800EB9D0[j]) & 1)) {
            D_800EB9D0[j] = 0xFF;
        }
    }

    if (count == 0) {
        return;
    }

    j = D_800EB9D0[3];

    if (j == 12) {
        icon = D_800EB9D0[1];
        D_800EB9D0[1] = D_800EB9D0[2];
        D_800EB9D0[2] = 0xFF;
        D_800EB9D0[0] = icon;
        i = (D_800EB9D0[1] + 1) & 0xFF;

        for (k = 0; k < 32; ++k, ++i) {
            i %= 32;

            if (((flags >> i) & 1) && (i != D_800EB9D0[1])) {
                D_800EB9D0[2] = i;
                break;
            }
        }
    }

    k = 1;

    if ((D_800EB9D0[0] == D_800EB9D0[2]) && (D_800EB9D0[1] != 0xFF)) {
        if ((count == k) && (j < 3)) {
            j = 0;
        }
        if ((count == 2) && (D_800EB9D0[0] != 0xFF) && ((u_int)(j - 12) < 3)) {
            j = 12;
        }
    }

    k = -8;

    if (j >= 9) {
        k = (j < 12) ? 8 - j * 2 : 24 - j * 2;
    }

    ++j;

    if ((j != D_800EB9D0[3]) && (vs_gametime_vblanksPerFrame == 4)) {
        j = (j + 1) & 0xE;
    }

    D_800EB9D0[3] = j & 0xF;
    renderStatusIcon(D_800EB9D0[2], k + 16, 1);
    renderStatusIcon(D_800EB9D0[1], k, 1);
    renderStatusIcon(D_800EB9D0[1], k + 16, 0);
    renderStatusIcon(D_800EB9D0[0], k, 0);

    k = 0x80000 - D_800EB9B0;
    nextPrim -= 4;

    if (count < 3) {
        for (i = 0; i < count; ++i) {
            prim = vs_battle_setSpriteDefaultTexPage(
                0x80, (0x94 + i * 3) | k, vs_uiWH(statusPageMarker), nextPrim);
            prim[4] = vs_uiUV0Clut(statusPageMarker);
        }
        return;
    }

    j = k + 196608;

    if (selected != 0xFF) {
        prim = vs_battle_setSprite(0x80,
            ((selected & 7) * 3 + 0x94) | (!(selected & 8) ? k : j),
            vs_uiWH(statusPageMarker), nextPrim);
        prim[4] = vs_uiUV0Clut(statusPageMarker);
    }

    i = 25;

    if (count < 9) {
        i = count * 3 + 1;
    } else {
        vs_battle_setSprite(0x80, j | 0x94, ((count - 8) * 3 + 1) | 0x40000,
            nextPrim)[4] = vs_uiUV0Clut(statusPageBar);
    }

    vs_battle_setSpriteDefaultTexPage(0x80, k | 0x94, i | 0x40000, nextPrim)[4] =
        vs_uiUV0Clut(statusPageBar);
}

void resetScreenEffects(void)
{
    screenEffects = NULL;
    memset(&screenEffectsData, 0, sizeof screenEffectsData);
    screenEffectsData.lensZoom = 0x1000;
}

void vs_battle_initUi(void* fontData)
{
    D_800EB9AC = 0;
    loadedSubMenu = 0;
    D_800EB9AE = 0;
    D_800EB9B0 = 0;
    D_800F4ED4 = 0;
    screenEffects = NULL;
    D_800EB9B8 = NULL;
    gims = NULL;
    vs_battle_menuItems = 0;
    D_800EB9CE = 0;
    vs_battle_lowerScreenUiState = 0;
    D_800EB9AF = 0;
    D_800EB9CC = 0;
    D_800EB9CD = 0;
    *(int*)D_800EB9D0 = 0xFFFFFF;
    menuBgUnpackedBuf = NULL;
    D_800EB9D8 = 0;
    resetScreenEffects();
    vs_battle_rMemzero(&vs_battle_menuState, 8);
    vs_battle_menuState.currentMenu = vsMenuIdClosed;
    vs_battle_rMemzero(&vs_battle_menuResult, sizeof vs_battle_menuResult);
    vs_battle_rMemzero(&vs_battle_textBoxes[0], sizeof vs_battle_textBoxes[0]);
    vs_battle_rMemzero(vs_battle_submenuStates, sizeof vs_battle_submenuStates);
    D_800F4EE8 = (D_800F4EE8_t) { { 0 } };
    D_800F51B8 = D_800F4CD0[0];
    vs_battle_renderImage(vs_getXY(832, 0), fontData, vs_getWH(64, 224));
    vs_battle_renderImage(vs_getXY(896, 0), fontData + 0x7000, vs_getWH(64, 224));
    vs_battle_renderImage(vs_getXY(960, 66), fontData + 0xE000, vs_getWH(64, 158));
    DrawSync(0);
    ClearOTag(D_800F51B8, 0x22);
}

void func_800CAB40(void)
{
    vs_battle_menuResult.result = menuResultNone;
    vs_battle_menuResult.state = menuResultStateOpen;
    if (vs_battle_shortcutInvoked == 5) {
        vs_battle_menuState.currentMenu = vsMenuIdItems;
        vs_mainMenu_miscItemsShortcutMenu(2);
    } else {
        vs_battle_menuState.currentMenu = vs_battle_menuState.returnState;
        vs_battle_submenuStates[vs_battle_menuState.returnState & 0xF] =
            vs_battle_menuState.resumeState;
    }
    if (D_800F4FDB == 0) {
        func_8007DFF0(0x1A, 3, 6);
    }
}

int func_800CABE0(int arg0)
{
    int ret;
    vs_ActorStats* stats = vs_battle_player->stats;
    int temp_v0 = vs_battle_getActorFlags(0);
    int var_a0 = ((temp_v0 & 0x80000) != 0) * vsMenuLockCube;

    if ((temp_v0 & 0x40100000) == 0x100000) {
        var_a0 |= vsMenuLockHanging;
    }

    if (!(vs_battle_player->entity->weaponDrawn)) {
        var_a0 |= vsMenuLockWeaponSheathed;
    }

    ret = var_a0;

    if (stats->currentMp == 0) {
        ret |= vsMenuLockNoMp;
    }

    if (stats->currentHp == 0) {
        ret |= vsMenuLockNoHp;
    }

    if (stats->statuses & (vsBattleStatusSilent | vsBattleStatusHeadDown)) {
        ret |= vsMenuLockSilenced;
    }

    if (stats->statuses & vsBattleStatusParalysis) {
        ret |= vsMenuLockParalyzed;
    }

    if (arg0 == 2) {
        ret |= vsMenuLockScripted;
    }

    return ret;
}

int openMenu(int menuId, int mode)
{
    int i;
    u_short var_a1;
    int var_a0;
    void* miscIndex;

    if (vs_battle_menuState.currentMenu == vsMenuIdClosed) {
        vs_battle_shortcutInvoked = 0;
        D_800F4FDB = 0;
        vs_battle_menuLockFlags = func_800CABE0(mode);
        vs_battle_menuResult.result = menuResultNone;
        vs_battle_menuState.currentMenu = menuId;
        vs_battle_menuResult.state = menuResultStateOpen;

        if (mode == 0) {
            vs_battle_playSfx10();
        }

        if (vs_battle_menuItems == 0) {
            loadedSubMenu = -1;

            claimOverlayBuffer(6);

            miscIndex = vs_main_allocHeapR(0xB24);
            var_a1 = vs_main_settings.menuFlags;
            vs_battle_stringBuf = miscIndex + 0xA00;
            vs_battle_menuItems = miscIndex;
            vs_battle_rowTypeBuf = miscIndex + 0xA60;

            for (i = 0; i < 3; ++i) {
                for (var_a0 = D_800EBD68[i * 2]; var_a0 < D_800EBD68[i * 2 + 1];
                    ++var_a0) {
                    if (vs_main_actions[var_a0].unlocked) {
                        var_a1 |= 1 << i;
                        break;
                    }
                }
            }

            if (vs_main_stateFlags.teleportationState != teleportationNotLearned) {
                var_a1 |= 1;
            }
            if (vs_main_stateFlags.introState >= 3) {
                var_a1 |= 0x120;
            }
            vs_main_settings.menuFlags = var_a1;
            func_800C930C(2);
        }
        return 1;
    }

    vs_battle_playInvalidSfx();
    return 0;
}

int vs_battle_isSpellClassUnlocked(int spellClass)
{
    int i;

    for (i = 0; i < spellClassCounts[spellClass]; ++i) {
        if (vs_main_actions[spellIds[spellClass][i]].unlocked) {
            return 1;
        }
    }
    return 0;
}

int breakArtsUnlocked(void)
{
    int i;
    for (i = 0; i < 4; ++i) {
        if ((vs_main_actions[0xB8 + ((vs_battle_player->equippedWeaponCategory - 1) * 4)
                             + i]
                    .unlocked)) {
            return 1;
        }
    }
    return 0;
}

int vs_battle_chainAbilitiesUnlocked(int defense)
{
    int i;
    vs_Action* v0;

    for (i = 0; i < 14; ++i) {
        v0 = vs_main_actions;
        if (v0[defense == 0 ? vs_battle_chainAbilityOffsets[i]
                            : vs_battle_defenseAbilityOffsets[i]]
                .unlocked) {
            return 1;
        }
    }
    return 0;
}

int validateShortcutSelection(int shortcut)
{
    int noneUnlocked = 0;
    int menuState = 0;

    switch (shortcut) {
    case 1:
    case 2:
    case 3:
    case 4:
        noneUnlocked = vs_battle_isSpellClassUnlocked(shortcut - 1) == 0;
        menuState = vsMenuIdMagic;
        break;
    case 5:
        menuState = vsMenuIdItems;
        break;
    case 6:
        noneUnlocked = breakArtsUnlocked() == 0;
        menuState = vsMenuIdBreakArts;
        break;
    case 7:
    case 8:
        noneUnlocked = vs_battle_chainAbilitiesUnlocked(shortcut - 7) == 0;
        menuState = vsMenuIdBattleAbilities;
        break;
    }

    if (noneUnlocked) {
        vs_battle_playInvalidSfx();
        menuState = 0;
        vs_battle_menuResult.result = menuResultNone;
        vs_battle_menuResult.state = menuResultStateReady;
    } else {
        menuState = openMenu(menuState, 0);
        vs_battle_shortcutInvoked = shortcut;
        D_800F4FDB = 1;
    }

    return menuState;
}

void freeMenuItems(void)
{
    if (vs_battle_menuItems != 0) {
        freeOverlayBuffer(6);
        vs_main_freeHeapR(vs_battle_menuItems);
        vs_battle_menuItems = 0;
    }
}

void func_800CB158(vs_LootListNode* arg0)
{
    D_800EB9C4 = arg0;
    D_800EB9C8 = NULL;
    openMenu(vsMenuIdLoot, 2);
}

void func_800CB18C(vs_Loot* arg0)
{
    D_800EB9C8 = arg0;
    D_800EB9C4 = NULL;
    openMenu(vsMenuIdLoot, 2);
}

void func_800CB1C0(int arg0)
{
    openMenu(vsMenuIdData, 2);
    D_800F4E6B = arg0 + 0x40;
    vs_battle_menuLockFlags |= vsMenuLockContainerSave;
}

void setArtAndAbilityToUnlock(int art, int battleAbility)
{
    vs_battle_unlockedBreakArt = art;
    vs_battle_unlockedBattleAbility = battleAbility;
    openMenu(vsMenuIdBattleAbilities, 2);
}

void func_800CB23C(void)
{
    openMenu(vsMenuIdMenuF, 2);
    D_800F4FDB = 1;
}

int dismissAllTextBoxes(void)
{
    int i;
    int var_s1 = 1;

    for (i = 0; i < 8; ++i) {
        if (vs_battle_dismissTextBox(i) != 0) {
            var_s1 = 0;
        }
    }

    return var_s1;
}

void displaySceneMessage(int arg0, int arg1, int arg2)
{
    D_800EB9D8 = vs_main_allocHeapR(112);
    D_800F4E69 = arg2;
    if (D_800F4E69) {
        D_800F4E68 = 0x78;
    }

    vs_battle_initTextBox(7, 0x304, 0, 1, 0, 3, 0, 0);

    D_800EB9D8[0] = 0x00F8 | (0x04FB << 16);
    vs_battle_printfArgs.strings[0] = vs_main_actions[arg1].name;

    if (arg0 == 12) {
        vs_battle_printf((char*)&D_800EB9D8[1],
            (char*)&vs_battle_menuStrings[VS_menuStrings_OFFSET_spellMastered]);
    } else if (arg0 == 11) {
        vs_battle_textBoxes[7].unk0.shape = 0;
        vs_battle_printf((char*)&D_800EB9D8[1],
            (char*)&vs_battle_menuStrings[vs_battle_menuStrings[vs_main_actions[arg1].type
                                                                + 22]]);
    } else {
        if (arg1 != 0) {
            vs_battle_printfArgs.strings[0] = vs_battle_keyStrings[(u_int)(arg1 - 458)];
        }
        vs_battle_printf((char*)D_800EB9D8,
            (char*)&vs_battle_doorStrings[vs_battle_doorStrings[arg0]]);
    }

    vs_battle_setTextBox(7, (char*)D_800EB9D8);
}

int func_800CB45C(void)
{
    if (D_800EB9D8 != NULL) {

        if (!vs_battle_textBoxes[7].unk0.done) {
            return 1;
        }

        if (D_800F4E69 != 0) {

            if (D_800F4E68 < 4) {
                D_800F4E68 = 0;
            } else {
                D_800F4E68 -= vs_gametime_vblanksPerFrame;
            }

            if (D_800F4E68 != 0) {
                return -vs_battle_setTextBox(7, NULL);
            }

            return 0;
        }
        return -vs_battle_setTextBox(7, NULL);
    }
    return 0;
}

void func_800CB50C(void)
{
    if (D_800EB9D8 != NULL) {
        vs_battle_dismissTextBox(7);
        vs_main_freeHeapR(D_800EB9D8);
        D_800EB9D8 = NULL;
    }
}

void func_800CB550(void) { vs_battle_lowerScreenUiState = 1; }

void func_800CB560(void) { vs_battle_lowerScreenUiState = 0; }

void renderTimer(vs_Gametime* value)
{
    static char* timerText = "00:00:00";
    char sp10[4];
    int i;

    memcpy(sp10, value, sizeof sp10);
    sp10[0] = vs_main_stateFlags.puzzleTimerHundredths;

    if (sp10[3] != 0) {
        sp10[2] = 59;
        sp10[1] = 59;
        sp10[0] = 99;
    }

    for (i = 0; i < 3; ++i) {
        int bcd = vs_battle_toBCD(sp10[i]);
        // BUG: invalid write to .rodata
        timerText[6 - i * 3] = (bcd >> 4) + '0';
        timerText[7 - i * 3] = (bcd & 0xF) + '0';
    }

    vs_battle_renderTextRaw(timerText, vs_getXY(128, 200), vs_scratch.depthOt - 1);
}

void func_800CB654(int arg0) { D_800EB9AF = arg0; }

void func_800CB660(int arg0) { D_800EB9CC = arg0; }

vs_MenuResult* getMenuResult(void) { return &vs_battle_menuResult; }

void loadScreff2(int arg0)
{
    vs_CdFile file;
    ScreenEffects* p = screenEffects;
    void* const* new_var;

    if (arg0 != 0) {
        p->loading = 1;
        file.lba = VS_SCREFF2_PRG_LBA;
        file.size = VS_SCREFF2_PRG_SIZE;
        p->slot = vs_main_allocateCdQueueSlot(&file);
        new_var = &vs_overlay_slots[1];
        vs_main_cdEnqueue(p->slot, *new_var);
        return;
    }

    if (p->slot->state == 4) {
        vs_main_freeCdQueueSlot(p->slot);
        p->loading = 0;
        vs_main_wait();
    }
}

static void applyScreenEffects(void)
{
    ScreenEffects* temp_s0 = screenEffects;
    if (temp_s0 != NULL) {
        if (temp_s0->loading != 0) {
            loadScreff2(0);
            return;
        }
        if (temp_s0->lensZoom != ONE || temp_s0->lensDistortion != 0) {
            applyScreenLensDistortion();
        }
        if (temp_s0->blurDepth != 0) {
            drawScreenBlur();
        }
        if (temp_s0->edgeGlow != 0) {
            drawScreenEdgeGlow();
        }
    }
}

void loadScreenEffects(void)
{
    if (screenEffects == NULL) {
        screenEffects = &screenEffectsData;
        claimOverlayBuffer(6);
        loadScreff2(1);
    }
}

void unloadScreenEffects(void)
{
    if (screenEffects != NULL) {
        freeOverlayBuffer(6);
        if (screenEffects->blurActive == 1) {
            func_8007E0A8(0x1B, 5, 6);
        }
        resetScreenEffects();
    }
}

void func_800CB83C(void)
{
    int id;

    for (id = 7; id != -1; --id) {
        vs_TextBox* box = &vs_battle_textBoxes[id];
        int state = box->state;
        int duration;
        int scale;

        if (state == 0) {
            continue;
        }

        D_800F4E80 = id;

        if (box->unk0.unk0_31) {
            continue;
        }

        duration = box->animationDuration;
        scale = vs_gametime_vblanksPerFrame >> 1;

        if (state < 0) {
            state -= scale;

            if (state < -duration) {
                box->state = 0;
                continue;
            }

            scale = ((duration + state + 1) << 16) / duration;
        } else {
            state += scale;

            if (duration < state) {
                state = duration + 1;
            }

            scale = state - 1;

            switch (box->unk0.unk0_4) {
            case 0:
            case 1:
                scale = rsin(scale * (ONE / 4) / duration) * 16;
                break;
            case 2:
                if (scale < duration - 1) {
                    scale = (scale << 16) / (duration - 2);
                } else {
                    scale = scale == duration ? 0x10000 : 0x11000;
                }
                break;
            case 3:
                if (duration >= 3) {
                    if (scale < duration - 1) {
                        scale = (scale * 0xC000) / (duration - 2) + 0x6000;
                    } else {
                        scale = scale == duration ? 0x10000 : 0x11000;
                    }
                }
                break;
            }
        }

        box->state = state;
        box->unk24 = (box->x * scale + box->centerX * (0x10000 - scale)) >> 16;
        box->unk26 = (box->y * scale + box->centerY * (0x10000 - scale)) >> 16;
        box->unk28 = ((box->charsPerLine * 12 + 10) * scale) >> 16;
        box->unk2A = ((box->lineCount * 13 + 4) * scale) >> 16;

        switch (box->unk0.unk0_0) {
        case 0:
            if (state < 0) {
                renderTextImmediate(box, scale);
                break;
            }

            goto text;
        case 4:
            func_800CD158(id);

            if (state < 0) {
                break;
            }

            goto text;
        case 6:
            renderTextImmediate(box, scale);
            break;
        case 2:
        case 7:
            drawTextBoxShape(id);

        default:
        text:
            if (state == duration + 1) {
                printVariableWidthFont(box);
            } else if (state < 0) {
                printFixedWidthFont(box, scale);
            }
            break;
        case 3:
            break;
        }
    }

    AddPrims(vs_scratch.depthOt - 6, D_800F51B8, D_800F51B8 + 33);
    D_800EB9CE = D_800EB9CE == 2 ? 0 : D_800EB9CE + 1;
    D_800F51B8 = D_800F4CD0[(int)D_800EB9CE];
    ClearOTag(D_800F51B8, 34);

    if (vs_battle_lowerScreenUiState == 1) {
        renderTimer(&vs_main_battleTimer.time);
    }

    applyScreenEffects();
    vs_battle_getRandBits(0);
}

void func_800CBBCC(Gim* image, int clut, u_long* ot)
{
    int alpha = image->brightness;
    int background;
    int quadColor;
    u_short* tiles = &image->imageTable[4];
    int scale = image->scale & 0x3FFF;
    int columns = image->columns;
    int rows = image->rows;
    int color;
    short* columnX = (short*)(0x1F800400 - (columns + 1) * 2);
    short* rowY = columnX - (rows + 1);
    int i;
    int j = image->x + 160;

    for (i = 0; i <= columns; ++i) {
        columnX[i] = (((i * 2 - columns) * scale) >> 7) + j;
    }

    j = image->y + 120;

    for (i = 0; i <= rows; ++i) {
        rowY[i] = (((i * 2 - rows) * scale * 15) >> 13) + j;
    }

    color = image->backdropColor;

    if (color) {
        int r = ((color << 3) & 0xF8) * alpha;
        int g = ((color >> 2) & 0xF8) * alpha;
        int b = ((color >> 7) & 0xF8) * alpha;

        background =
            (r >> 7) | ((g >> 7) << 8) | ((b >> 7) << 16) | ((D_800F51C8 + 48) << 25);

        i = rowY[0];

        if (i > 0) {
            vs_battle_addTile(ot, background, 0, 320 | (i << 16));
        }

        i = rowY[rows];

        if (i < 240) {
            vs_battle_addTile(ot, background, i << 16, 320 | (0xF00000 - (i << 16)));
        }

        i = columnX[0];

        if (i > 0) {
            vs_battle_addTile(ot, background, 0, i | 0xF00000);
        }

        i = columnX[columns];

        if (i < 320) {
            vs_battle_addTile(ot, background, i & 0xFFFF, (320 - i) | 0xF00000);
        }
    }

    quadColor = alpha | (alpha << 8) | (alpha << 16) | ((D_800F51C8 + 22) << 25);
    alpha |= D_800F51C8 << 8;

    for (j = 0; j < rows; ++j) {
        int top = rowY[j];
        int bottom;

        if (top >= 240) {
            continue;
        }

        bottom = rowY[j + 1];

        if (bottom < 0) {
            continue;
        }

        for (i = 0; i < columns; ++i) {
            int left = columnX[i];
            int right;
            int tile;

            if (left >= 320) {
                continue;
            }

            right = columnX[i + 1];

            if (right < 0) {
                continue;
            }

            tile = tiles[i + j * columns];

            if (tile) {
                u_long* prim;
                int v = tile * 64;
                int u = v & 0xC0;
                int tpage;

                v = (v & 0x1F00) * 15;
                tpage = getTPage(image->is8Bit, 1,
                    ((image->vramSlot - 18) * 64) + ((tile >> 2) & 0x1C0), 256);

                if (scale == ONE) {
                    prim = vs_battle_setSprite(
                        alpha, left | (top << 16), vs_getWH(64, 15), ot);
                } else {
                    int x0 = left & 0xFFFF;
                    int u1 = u + 64;

                    u1 -= u1 >> 8;
                    prim = vs_scratch.nextPrim;
                    prim[0] = (*ot & 0xFFFFFF) | 0xA000000;
                    prim[2] = quadColor;
                    prim[3] = x0 | (top << 16);
                    prim[5] = right | (top << 16);
                    prim[6] = u1 | v | (tpage << 16);
                    prim[7] = x0 | (bottom << 16);
                    prim[8] = u | (v + 0xF00);
                    prim[9] = right | (bottom << 16);
                    prim[10] = u1 | (v + 0xF00);
                    *ot = vs_getTagAddr(prim);
                    vs_scratch.nextPrim = prim + 11;
                }

                prim[1] = tpage | _get_mode(0, 0, 0);
                prim[4] = u | v | clut;
            } else if (color && (color != 0x8000 || !D_800F51C8)) {
                vs_battle_addTile(ot, background, (left & 0xFFFF) | (top << 16),
                    (right - left) | ((bottom - top) << 16));
            }
        }
    }
}

void func_800CC128(Gim* arg0, int arg1, u_long* arg2)
{
    int var_s1;
    int new_var;

    int temp_s0 = arg0->brightness;

    if (temp_s0 == 0x80) {
        func_800CBBCC(arg0, arg1, arg2);
        return;
    }

    D_800F51C8 = 1;

    func_800CBBCC(arg0, arg1, arg2);
    var_s1 = 0;

    if (vs_main_frameBuf == 0) {
        var_s1 = 0x140;
    }

    new_var = 0x120;
    vs_battle_setSprite(0x80 - temp_s0, 0, 0xF00100, arg2)[1] =
        ((u_int)var_s1 >> 6) | new_var | 0xE1000000;
    vs_battle_setSprite(0x80 - temp_s0, 0x100, 0xF00040, arg2)[1] =
        ((var_s1 + 0x100) >> 6) | new_var | 0xE1000000;
}

void func_800CC204(Gim* image, int clut, u_long* ot)
{
    short left[240];
    short right[240];
    u_short* tiles = &image->imageTable[4];
    int mode = image->is8Bit;
    u_short* widths = image->widths;
    int page = image->vramSlot - 18;
    int color = image->backdropColor;
    int y;
    int column;
    int end = image->brightness;
    int x = image->scale & 0x3FFF;

    if (x == ONE) {
        image->brightness = 128;
        func_800CBBCC(image, clut, ot);
        image->brightness = end;
        return;
    }

    if (x < ONE) {
        for (y = 0; y < 240; ++y) {
            column = (widths[y] * x) >> 12;

            if (end) {
                left[y] = 320 - column;
                right[y] = 320;
            } else {
                left[y] = 0;
                right[y] = column;
            }
        }
    } else {
        for (y = 0; y < 240; ++y) {
            column = (widths[y] * (x - ONE)) >> 12;

            if (end) {
                left[y] = 0;
                right[y] = 320 - column;
            } else {
                left[y] = column;
                right[y] = 320;
            }
        }
    }

    for (y = 0; y < 240; ++y) {
        for (column = 0; column < 5; ++column) {
            int tile;

            x = left[y];

            if (x >= (column + 1) * 64) {
                continue;
            }

            end = right[y];

            if (end <= column * 64) {
                continue;
            }

            if (x < column * 64) {
                x = column * 64;
            }

            if (end > (column + 1) * 64) {
                end = (column + 1) * 64;
            }

            tile = tiles[(y / 15) * 5 + column];

            if (tile) {
                int tpage = getTPage(mode, 1, (page + (tile >> 8)) * 64, 256);

            draw:
                do {
                    u_long* prim = vs_battle_setSprite(128, x | (y << 16),
                        (x & 1) ? vs_getWH(1, 1) : ((end - x) | 0x10000), ot);

                    prim[1] = tpage | _get_mode(0, 0, 0);
                    prim[4] = (((tile & 3) * 64) + (x & 0x3F))
                            | ((((tile >> 2) & 0x1F) * 15 + (y % 15)) << 8) | clut;
                } while (0);
                if (x & 1) {
                    ++x;
                    goto draw;
                }
            } else if (color) {
                vs_battle_addTile(ot,
                    ((color & 0x1F) << 3) | ((color & 0x3E0) << 6)
                        | ((color & 0x7C00) << 9) | 0x40000000,
                    (x & 0xFFFF) | (y << 16), (end - 1) | (y << 16));
            }
        }
    }
}

void func_800CC580(u_long* arg0, int arg1)
{
    vs_battle_addTile(
        arg0, arg1 | 0xE3040000, (arg1 + 0x3F) | 0xE407FC00, arg1 | 0xE5080000);
}

void func_800CC5C0(u_long* arg0, int arg1)
{
    vs_battle_addTile(
        arg0, arg1 | 0xE3000000, (arg1 + 0x13F) | 0xE403BC00, arg1 | 0xE5000000);
}

void func_800CC600(Gim* image, int clut, u_long* ot)
{
    int alpha;
    int inverse;
    u_short* tiles = &image->imageTable[4];
    int mode = image->is8Bit;
    int columns;
    int column;
    int top;
    int fb = 0;
    int page;
    int height;
    int x;
    int y;

    if (vs_main_frameBuf == 0) {
        fb = 320;
    }

    alpha = image->brightness;
    page = (image->vramSlot + image->pageCount - 16) * 64;

    if (alpha == 128) {
        func_800CBBCC(image, clut, ot);
        return;
    }

    inverse = 128 - alpha;
    alpha |= 256;
    inverse += 7;
    alpha += 7;
    columns = image->columns;
    height = image->rows * 15;
    top = image->y + 120 - (height >> 1);

    for (column = 0; column < columns; ++column) {
        u_long* prim = vs_battle_setSprite(
            384, (column * 64) | (top << 16), 64 | (height << 16), ot);

        prim[1] = _get_mode(0, 0, getTPage(2, 1, page, 256));
        func_800CC5C0(ot, fb);

        for (y = height - 15; y >= 0; y -= 15) {
            for (x = 32; x >= 0; x -= 32) {
                prim = vs_battle_setSprite(384, x | (y << 16), vs_getWH(32, 15), ot);
                prim[1] = _get_mode(0, 0, getTPage(2, 2, page, 256));
                prim[4] = vs_getUV(x, y);
                func_800CC580(ot, page);
                prim = vs_battle_setSprite(
                    alpha, (x + column * 64) | ((top + y) << 16), vs_getWH(32, 15), ot);
                prim[1] = _get_mode(0, 0, getTPage(2, 1, page, 256));
                prim[4] = vs_getUV(x, y);
                func_800CC5C0(ot, fb);
            }
        }

        x = image->y + 120;

        for (y = 0; y < image->rows; ++y) {
            int tile = tiles[y * columns + column];
            int atlas;
            int uv;
            int tx;

            if (!tile) {
                continue;
            }

            atlas = tile >> 2;
            prim = vs_battle_setSprite(
                128, (((y * 30 - height) >> 1) + x - top) << 16, vs_getWH(64, 15), ot);
            uv = ((tile * 64) & 192) | ((atlas & 31) * 15 << 8) | clut;
            tx = ((image->vramSlot - 18) * 64) + (atlas & 448);
            prim[4] = uv;
            prim[1] = _get_mode(0, 0, getTPage(mode, 0, tx, 256));
        }

        func_800CC580(ot, page);

        for (y = 0; y < height; y += 15) {
            for (x = 0; x < 64; x += 32) {
                prim = vs_battle_setSprite(
                    inverse, (x + column * 64) | ((top + y) << 16), vs_getWH(32, 15), ot);
                prim[1] = _get_mode(0, 0, getTPage(2, 0, fb + column * 64, 0));
                prim[4] = vs_getUV(x, top + y);
                func_800CC5C0(ot, fb);
                prim = vs_battle_setSprite(128, x | (y << 16), vs_getWH(32, 15), ot);
                prim[1] = _get_mode(0, 0, getTPage(2, 0, fb + column * 64, 0));
                prim[4] = vs_getUV(x, top + y);
                func_800CC580(ot, page);
            }
        }

        vs_battle_addTile(ot, vs_getRGB0(primTile, 0, 0, 0), 0, 64 | (height << 16));
        func_800CC580(ot, page);
    }
}

void func_800CCA90(int arg0)
{
    Gim* gim = &gims[arg0];
    int clut = (gim->vramSlot - 16) << 6;

    if ((gim->brightness == 0) && (gim->drawMode != 2)) {
        return;
    }

    if (gim->is8Bit) {
        if (gim->slotClut) {
            clut = getClut(clut, 511);
        } else {
            clut = getClut(768, 227);
        }
    } else {
        clut = getClut(clut + arg0 * 16, 511);
    }

    D_800F51C8 = 0;
    D_800EC25C[gim->drawMode](gim, clut << 16,
        gim->scale & 0x4000 ? vs_scratch.depthOt + 0x7FE - arg0
                            : vs_scratch.frontOt + 6 - arg0 * 2);
}

/**
 * Removes one of a misc item from the inventory.
 * @return 1 if the item was found, 0 if not.
 */
int removeMiscItem(int miscId)
{
    int i;

    if (miscId < 0x143) {
        vs_battle_miscItemInvoked = 0;
    }

    for (i = 0; i < 64; ++i) {
        int miscIndex = (vs_battle_miscItemInvoked + i) & 0x3F;
        if (vs_main_inventory.misc[miscIndex].id == miscId) {
            int count = vs_main_inventory.misc[miscIndex].count - 1;
            vs_main_inventory.misc[miscIndex].count = count;
            if (count == 0) {
                vs_main_inventory.misc[miscIndex].id = 0;
            }
            return 1;
        }
    }
    return 0;
}

void vs_battle_rMemzero(void* arg0, int arg1)
{
    int* var_v0;

    var_v0 = arg0 + arg1;
    do {
        *(int*)--var_v0 = 0;
    } while (arg0 != var_v0);
}

void vs_battle_rMemcpy(void* dest, void const* src, int size)
{
    do {
        --size;
        ((char*)dest)[size] = ((char const*)src)[size];
    } while (size != 0);
}

int vs_battle_toBCD(int value) { return (value % 10) | ((value / 10) * 16); }

u_int vs_battle_getRandBits(int value)
{
    u_int temp_a1 = randState;
    randState = temp_a1 * 0x19660D;
    return temp_a1 >> (32 - value);
}

void vs_battle_addTile(u_long* before, int rgb0, int xy, int wh)
{
    u_long* prim = vs_scratch.nextPrim;
    prim[0] = (int)((*before & 0xFFFFFF) | 0x03000000);
    prim[1] = rgb0;
    prim[2] = xy;
    prim[3] = wh;
    *before = vs_getTagAddr(prim);
    vs_scratch.nextPrim = prim + 4;
}

void vs_battle_insertTpage(int tpage, u_long* before)
{
    u_long* prim = vs_scratch.nextPrim;
    prim[0] = vs_getTag(sizeof(int), *before);
    prim[1] = tpage;
    *before = vs_getTagAddr(prim);
    vs_scratch.nextPrim = prim + 2;
}

int vs_battle_drawCursor(int animStep, int position)
{
    vs_battle_setSpriteDefaultTexPage(vs_battle_cursorBrightnessAnimation[animStep],
        (((position * 0x10) + 0xA) << 0x10) | 0xB4, vs_uiWH(menuCursor),
        vs_scratch.frontOt)[4] = vs_uiUV0Clut(menuCursor);
    return (animStep + 1) & 0xF;
}

void vs_battle_renderImage(int xy, void* buffer, int wh)
{
    RECT* rect;

    rect = D_800EC280 + D_800F51D0;
    D_800EC280 = (D_800EC280 + 1) & 7;
    *(int*)&rect->x = xy;
    *(int*)&rect->w = wh;
    LoadImage(rect, buffer);
}

vs_TextBox* vs_battle_getTextBox(int id) { return &vs_battle_textBoxes[id]; }

TextOffset func_800CCE10(int arg0, int arg1, int arg2, int arg3)
{
    TextOffset ret;
    TextOffset* p = &D_800EC284[arg0][((arg1 >> 2) & 3) == 1 || ((arg1 >> 2) & 3) == 2];
    int offsetX = p->x;
    int offsetY = p->y;
    int flip = p->flip;

    if ((arg1 >> 2) & 1) {
        offsetX = -offsetX;
        flip ^= 2;
    }

    ret.x = offsetX - ((arg2 * 12 + 10) >> 1);
    ret.y = offsetY - ((arg3 * 13 + 4) >> 1);
    ret.flip = flip;
    ret.tail = p->tail;
    return ret;
}

void vs_battle_initTextBox(
    int id, int flags, int x, int y, int charsPerLine, int h, int centerX, int centerY)
{
    vs_TextBox* box = &vs_battle_textBoxes[id];

    *(int*)&box->unk0 = flags & 0xFFFF;
    box->unk0.speakerActor = 32;
    box->x = x;
    box->y = y;
    box->unk4 = 0;
    box->unk6 = 0;
    box->speed = 0;
    box->xIndent = x + 5;
    box->yIndent = y + 3;
    box->speakerAnimation = 0;
    box->brightness = 0x80;
    box->charsPerLine = charsPerLine;
    box->lineCount = h;
    box->centerX = centerX;
    box->centerY = centerY;
    // looks up { 10, 20, 10, 8 };
    box->animationDuration = ((0x45A5 >> ((box->unk0.unk0_4 * 4))) & 0xF) * 2;

    if (box->state <= 0) {
        box->state = 1;
    }

    switch (box->unk0.unk0_0) {
    case 1:
        box->unk0.unk0_0 = 7;
        box->unk0.shape = 0;
        return;
    case 4:
        box->charsPerLine = 0x18;
        box->centerX = 0xA0;
        box->centerY = 0xF0;
        box->xIndent = 0x10;
        box->yIndent = 0xF2 - (h * 0xD);
        return;
    case 5:
        box->unk0.unk0_0 = 7;
        box->unk0.shape = 2;
        return;
    }
}

int vs_battle_dismissTextBox(int id)
{
    vs_TextBox* box = &vs_battle_textBoxes[id];

    if (!(box->unk0.speakerActor & 0x20)) {
        func_800AAD4C(box->unk0.speakerActor, 0, 0, 0);
    }

    if (box->state != 0) {
        if (box->state > 0) {
            box->animationDuration = 8;
            box->state = -1;
            box->unk0.unk0_4 = 0;
        }
        return -1;
    }

    return 0;
}

void func_800CD0FC(int arg0, u_int arg1)
{
    if (arg1 < 3) {
        vs_battle_setSpriteDefault(D_800EC2CC[arg1], (arg0 << 0x10) | 0xA)[4] =
            D_800EC2D8[arg1];
    }
}

// https://decomp.me/scratch/qBmPY
void func_800CD158(int id)
{
    vs_TextBox* box = &vs_battle_textBoxes[id];
    int y = box->y;
    u_long* ot = D_800F51B8 + id * 4 + 1;
    int edge = box->unk2A;
    int offset = vs_main_frameBuf ? 0 : 320;
    u_int i;
    u_int count;

    if (y == 0) {
        y = edge;
    } else {
        y = 240 - edge;
    }
    count = box->lineCount * 13 + 4 - edge;
    if (count > 16) {
        count = 16;
    } else if (count < 4) {
        count = 4;
    }
    for (i = 0; i < count; ++i) {
        u_int brightness = ((count - i) * 128) / (count + 1);
        u_long* prim =
            vs_battle_setSprite(brightness, vs_getXY(256, y), vs_getWH(64, 1), ot);
        u_int page = ((u_int)(offset + 256) >> 6) | 0x100;
        prim[1] = _get_mode(0, 0, page);
        prim[4] = y << 8;
        prim = vs_battle_setSprite(brightness, vs_getXY(0, y), vs_getWH(256, 1), ot);
        brightness = ((u_int)offset >> 6) | 0x100;
        prim[1] = _get_mode(0, 0, brightness);
        prim[4] = y << 8;
        if (y < 128) {
            if (--y < 0) {
                break;
            }
        } else if (++y >= 240) {
            break;
        }
    }
    if (y < 128) {
        if (y >= 0) {
            vs_battle_addTile(ot, vs_getRGB0(primTile, 0, 0, 0), 0, vs_getWH(320, y + 1));
        }
        return;
    }
    if (y < 240) {
        vs_battle_addTile(ot, vs_getRGB0(primTile, 0, 0, 0), vs_getXY(0, y),
            (0xF00000 - (y << 16)) | 320);
    }
    if (box->state == box->animationDuration + 1) {
        func_800CD0FC(y - 7, box->unk0.shape - 1);
    }
}

/**
 * Mirrors a shape vertex.
 * @param arg0 Vertex, x in the low byte and y in the high byte.
 * @param arg1 Bit 0 flips y, bit 1 flips x.
 */
int flipShapeVertex(int arg0, int arg1)
{
    int var_v1 = arg0;

    if (arg1 & 1) {
        var_v1 = (var_v1 & 0xFF) | ((0xFF - (var_v1 >> 8)) << 8);
    }

    if (arg1 & 2) {
        var_v1 = (~var_v1 & 0xFF) | (var_v1 & 0xFF00);
    }

    return var_v1;
}

#define POINT_X(p) (((short*)&points[p])[0])
#define POINT_Y(p) (((short*)&points[p])[1])

/**
 * Draws a text box from its shape, see the format in EVT.
 * @param index Text box.
 */
void drawTextBoxShape(int index)
{
    u_long* ot = D_800F51B8 + index * 4;
    u_int tailInfo;
    vs_TextBox* box = &vs_battle_textBoxes[index];
    u_short* vertices = (u_short*)textBoxShapes[box->unk0.shape];
    u_char* shape;
    int header;
    int* points = VS_SCRATCH_AT(int*, 0x88);
    short* out;
    u_long* prim;
    int x = box->unk24;
    int y = box->unk26;
    int w = box->unk28;
    int h = box->unk2A;
    int flip;
    int i;
    int n;
    u_char outlineCount;
    int k;
    int v;

    if (vertices == NULL) {
        return;
    }

    out = VS_SCRATCH_AT(short*, 0x88);
    flip = box->unk0.flip;
    shape = (u_char*)vertices;
    tailInfo = ((int*)shape)[box->unk0.tail];
    vertices = (u_short*)(shape + (shape[1] + 1) * 4);
    outlineCount = shape[2];
    header = *(int*)shape;

    for (i = 0; i < outlineCount; ++i) {
        v = flipShapeVertex(vertices[i], flip);
        *out++ = x + (((v & 0xFF) * w) >> 8);
        *out++ = y + (((v >> 8) * h) >> 8);
    }
    if ((u_int)(box->unk0.tail - 1) < ((header >> 8) & 0xFF)) {
        v = flipShapeVertex(vertices[tailInfo & 0xFF], flip);

        for (; i < (header & 0xFF); ++i) {
            n = flipShapeVertex(vertices[i], flip);
            k = n >> 8;
            n &= 0xFF;

            if (n >= 128) {
                n -= 256;
            }
            if (k >= 128) {
                k -= 256;
            }

            *out++ = x + (((n + (v & 0xFF)) * w) >> 8);
            *out++ = y + (((k + (v >> 8)) * h) >> 8);
        }
    } else {
        tailInfo = 0xFFFF;
    }

    vertices += header & 0xFF;

    i = (header >> 16) & 0xFF;

    for (n = 0; n < i; ++n) {
        if (n == (tailInfo & 0xFF)) {
            v = 0;

            for (k = 0; k < box->unk0.tail; ++k) {
                v += shape[k * 4 + 2];
            }
            for (k = 0; k < shape[box->unk0.tail * 4 + 2]; ++k) {
                vs_battle_addTile(
                    ot + 2, vs_getRGB0(primLineF2, 48, 48, 48), points[n], points[v + k]);
                n = v + k;
            }

            v = n;
            n = (tailInfo >> 8) & 0xFF;
            vs_battle_addTile(
                ot + 2, vs_getRGB0(primLineF2, 48, 48, 48), points[n], points[v]);
        }

        v = (n + 1) % i;
        vs_battle_addTile(
            ot + 2, vs_getRGB0(primLineF2, 48, 48, 48), points[n], points[v]);
    }

    vs_battle_insertTpage(vs_getTexWindow(0, 0, 256, 256), ot + 2);

    prim = vs_scratch.nextPrim;
    flip = box->brightness;
    flip = flip | (flip << 8) | (flip << 16);

    for (n = 0; n <= shape[1]; ++n) {
        for (k = 0; k < shape[n * 4 + 3]; ++k) {
            int quad;

            if ((n != 0) && (n != box->unk0.tail)) {
                vertices += 2;
                continue;
            }

            v = ((u_char*)vertices)[0];
            i = ((u_char*)vertices)[1];
            w = ((u_char*)vertices)[2];
            h = ((u_char*)vertices)[3];
            vertices += 2;

            x = POINT_X(v);

            if (POINT_X(i) < x) {
                x = POINT_X(i);
            }
            if (POINT_X(w) < x) {
                x = POINT_X(w);
            }

            y = POINT_Y(v);

            if (POINT_Y(i) < y) {
                y = POINT_Y(i);
            }
            if (POINT_Y(w) < y) {
                y = POINT_Y(w);
            }

            quad = (h != 0xFF) * 2;

            if (quad) {
                if (POINT_X(h) < x) {
                    x = POINT_X(h);
                }
                if (POINT_Y(h) < y) {
                    y = POINT_Y(h);
                }
            } else {
                h = 0;
            }

            prim[0] = (ot[2] & 0xFFFFFF) | ((quad + 7) << 24);
            prim[1] = flip | ((quad + 9) << 26);
            x = (x >> 6) << 6;
            y = (y >> 6) << 6;
            prim[2] = points[v];
            prim[3] = ((POINT_X(v) - x) & 0xFF) | (((POINT_Y(v) - y) << 8) & 0xFF00)
                    | (vs_uiGetClutAt(VS_UI_CLUT_14) << 16);
            prim[4] = points[i];
            prim[5] = ((POINT_X(i) - x) & 0xFF) | (((POINT_Y(i) - y) << 8) & 0xFF00)
                    | (vs_uiGetTPage(0, 0, tex1) << 16);
            prim[6] = points[w];
            prim[7] = ((POINT_X(w) - x) & 0xFF) | (((POINT_Y(w) - y) << 8) & 0xFF00);
            prim[8] = points[h];
            prim[9] = ((POINT_X(h) - x) & 0xFF) | (((POINT_Y(h) - y) << 8) & 0xFF00);
            ot[2] = vs_getTagAddr(prim);
            prim += quad + 8;

            prim[0] = (ot[1] & 0xFFFFFF) | 0x0C000000;
            prim[1] = (quad + 8) << 26;
            prim[2] = vs_getXY_2(POINT_X(v) + 2, POINT_Y(v) + 2);
            prim[3] = vs_getXY_2(POINT_X(i) + 2, POINT_Y(i) + 2);
            prim[4] = vs_getXY_2(POINT_X(w) + 2, POINT_Y(w) + 2);
            prim[5] = quad ? vs_getXY_2(POINT_X(h) + 2, POINT_Y(h) + 2) : 0;
            prim[6] = vs_getRGB0(primLineF3, 0, 0, 0);
            prim[7] = prim[2];
            prim[8] = prim[3];
            prim[9] = prim[quad + 3];
            prim[10] = prim[4];
            prim[11] = prim[2];
            prim[12] = primPolylineEnd;
            ot[1] = vs_getTagAddr(prim);
            prim += 13;
        }
    }

    vs_scratch.nextPrim = prim;

    vs_battle_addTile(ot + 2, _get_mode(0, 0, vs_uiGetTPage(0, 0, tex1)),
        vs_getTexWindow(vs_uiU(textBoxBackground), vs_uiV(textBoxBackground),
            vs_uiW(textBoxBackground), vs_uiH(textBoxBackground)),
        0);
}

#undef POINT_X
#undef POINT_Y

void func_800CDCBC(EffectTrailState* t, int head, int tail)
{
    long xy[4];

    int depth = RotAverage4(&t->previousFirst, &t->currentFirst, &t->previousSecond,
        &t->currentSecond, &xy[0], &xy[1], &xy[2], &xy[3], &t->projectionDepth,
        &t->projectionFlags);
    TrailPacket* p;

    if (depth < 17 || depth >= 2048) {
        return;
    }

    p = vs_scratch.nextPrim;
    vs_scratch.nextPrim = p + 1;
    setlen(p, 14);
    p->code = primPolyGT4;
    p->mode = _get_mode(0, 0, 0);
    p->endMode = _get_mode(0, 1, 0);
    p->xy0 = xy[0];
    p->xy1 = xy[1];
    p->xy2 = xy[2];
    p->xy3 = xy[3];

    if ((*(u_int*)&t->config & 0xF00000) == 0x600000) {
        p->r0 = p->r1 = D_800EC308[t->config.color].r * head - 128;
        p->g0 = p->g1 = D_800EC308[t->config.color].g * head - 128;
        p->b0 = p->b1 = D_800EC308[t->config.color].b * head - 128;
        p->r2 = p->r3 = D_800EC308[t->config.color].r * tail - 128;
        p->g2 = p->g3 = D_800EC308[t->config.color].g * tail - 128;
        p->b2 = p->b3 = D_800EC308[t->config.color].b * tail - 128;
        func_800CF988(p, head, head, 0);
        addPrim(vs_scratch.depthOt + depth, p);
    } else {
        u_char column;
        u_char row;
        u_short uv;

        p->code = primPolyGT4SemiTrans;
        p->tpage = ((*(u_int*)&t->config & 0xF0000) != 0x70000)
                     ? getTPage(0, 1, 512, 256)
                     : getTPage(0, 2, 512, 256);
        p->clut = getClut(768, 240);
        column = t->config.texture % 3U;
        row = t->config.texture / 3U;
        uv = column * 2560 + row * 40;
        p->uv0 = uv + vs_getUV(104, 72);
        p->uv2 = uv + vs_getUV(135, 72);
        p->uv1 = uv + vs_getUV(104, 79);
        p->uv3 = uv + vs_getUV(135, 79);
        p->r0 = p->r1 = (D_800EC2E8[t->config.color].r * head) / 8;
        p->g0 = p->g1 = (D_800EC2E8[t->config.color].g * head) / 8;
        p->b0 = p->b1 = (D_800EC2E8[t->config.color].b * head) / 8;
        p->r2 = p->r3 = (D_800EC2E8[t->config.color].r * tail) / 8;
        p->g2 = p->g3 = (D_800EC2E8[t->config.color].g * tail) / 8;
        p->b2 = p->b3 = (D_800EC2E8[t->config.color].b * tail) / 8;
        addPrim(vs_scratch.depthOt + depth, p);
    }
}

int func_800CE174(func_800D4910_t* node, u_int mode, int config)
{
    EffectTrailState* t = node->unk8;
    int result = 1;

    switch (mode) {
    case 1:
        t = vs_main_allocHeapR(sizeof *t);
        node->unk8 = t;
        t->index = 0;
        t->age = 0;
        *(int*)&t->config = config;
        break;
    case 2:
        t->index = (t->index + 1) & 7;
        func_800A1AF8(t->config.actor, t->config.bone, &t->first[t->index], 0);
        func_800A1AF8(t->config.actor, t->config.bone, &t->second[t->index], 1);

        if (++t->age >= 4) {
            int segments = (t->age < 9) ? t->age - 3 : 5;
            int phase;
            int span;
            int weight;

            SetRotMatrix(&vs_scratch.viewMatrix);
            SetTransMatrix(&vs_scratch.viewMatrix);
            vs_battle_splineInterpolate(&t->first[t->index],
                &t->first[(t->index - 1) & 7], &t->first[(t->index - 2) & 7],
                &t->first[(t->index - 3) & 7], -ONE, &t->previousFirst);
            vs_battle_splineInterpolate(&t->second[t->index],
                &t->second[(t->index - 1) & 7], &t->second[(t->index - 2) & 7],
                &t->second[(t->index - 3) & 7], -ONE, &t->previousSecond);
            weight = (segments + 1) * 2;

            for (span = -ONE / 2; span < 0; span += ONE / 2) {
                vs_battle_splineInterpolate(&t->first[t->index],
                    &t->first[(t->index - 1) & 7], &t->first[(t->index - 2) & 7],
                    &t->first[(t->index - 3) & 7], span, &t->currentFirst);
                vs_battle_splineInterpolate(&t->second[t->index],
                    &t->second[(t->index - 1) & 7], &t->second[(t->index - 2) & 7],
                    &t->second[(t->index - 3) & 7], span, &t->currentSecond);
                func_800CDCBC(t, weight / 2, (weight - 1) / 2);
                --weight;
                t->previousFirst = t->currentFirst;
                t->previousSecond = t->currentSecond;
            }

            for (span = 0; span < segments; ++span) {
                for (phase = 0; phase < ONE; phase += ONE / 2) {
                    vs_battle_splineInterpolate(&t->first[(t->index - span) & 7],
                        &t->first[(t->index - span - 1) & 7],
                        &t->first[(t->index - span - 2) & 7],
                        &t->first[(t->index - span - 3) & 7], phase, &t->currentFirst);
                    vs_battle_splineInterpolate(&t->second[(t->index - span) & 7],
                        &t->second[(t->index - span - 1) & 7],
                        &t->second[(t->index - span - 2) & 7],
                        &t->second[(t->index - span - 3) & 7], phase, &t->currentSecond);
                    func_800CDCBC(t, weight / 2, (weight - 1) / 2);
                    --weight;
                    t->previousFirst = t->currentFirst;
                    t->previousSecond = t->currentSecond;
                }
            }
        }

        if (t->config.life != 255) {
            --t->config.life;
        }

        if (t->config.life == 0) {
            result = 0;
        }

        break;
    case 3:
        t->config.life = 8;
        break;
    case 4:
        vs_main_freeHeapR(t);
        node->unk8 = NULL;
        result = 0;
        break;
    }

    return result;
}

int func_800CE644(UNUSED int arg0) { }

void func_800CE64C(void)
{
    func_800CE67C();
    func_800D7814();
    func_800D268C();
}

void func_800CE67C(void)
{
    int i;
    func_800CF478(0);
    D_800F5228 = 0;
    D_800F5224 = 0;
    D_800F54A8 = 0;
    D_800F5318 = 0;
    D_800F54B0 = NULL;
    D_800F53BC = 0;
    D_800F53B4 = 0;
    D_800F53B8 = 0;
    D_800F5330[0] = 0;
    D_800F522C = 0;
    D_800F5218 = NULL;
    for (i = 0; i < 4; ++i) {
        D_800F5320[i] = 0;
    }
}

void func_800CE714(D_800F53B8_t2* arg0, EffectInstance* arg1)
{
    int i;

    arg1->previous = arg0->unk1C;
    arg1->unk8 = 0;
    arg1->unk9 = arg0->unk10;
    arg1->unkA = arg0->unk18;
    arg1->unkC = arg0->unk14;
    *(int*)&arg1->unk10 = 0;
    arg1->unk14_0 = arg0->unk20;
    arg1->unk18 = 0;
    arg1->unk14_11 = 0;
    arg1->unk14_16 = 0;

    for (i = 0; i < 16; ++i) {
        arg1->unk1C[i].flags = 0;
        *(int*)&arg1->unk1C[i].rotation[2] = 0;
        *(int*)&arg1->unk1C[i].rotation[0] = 0;
        *(int*)&arg1->unk1C[i].unkC = 0;
        arg1->unk1C[i].unk8 = 0;
        arg1->unk1C[i].unk10[2] = 0;
        arg1->unk1C[i].unk10[1] = 0;
        arg1->unk1C[i].unk10[0] = 0;
        arg1->unk1C[i].unk2C[1] = 0;
        arg1->unk1C[i].unk2C[0] = 0;
        arg1->unk1C[i].position.pad = 0;
        *(int*)&arg1->unk1C[i].actor = 0;
    }

    arg1->unkD1C.unk0 = *arg0->unk0;
    arg1->unkD1C.unkC = *arg0->unk4;
    arg1->unkD1C.unk18 = *arg0->unk8;
    arg1->unkD1C.unk24 = *arg0->unkC;

    arg1->unkD1C.unk30 = 0;
    arg1->unkD1C.unk34 = 0;
    arg1->unkD1C.unk3C = 0;
}

EffectInstance* func_800CE83C(D_800F53B8_t2* arg0)
{
    EffectInstance* currentNode;
    EffectInstance* newNode = vs_main_allocHeapR(sizeof *newNode);

    func_800CE714(arg0, newNode);

    currentNode = D_800F53B8;

    if ((currentNode == NULL) || (arg0->unk10 < currentNode->unk9)) {
        newNode->next = currentNode;
        D_800F53B8 = newNode;
    } else {
        while (1) {
            if ((currentNode->next == NULL) || (arg0->unk10 < currentNode->next->unk9)) {
                newNode->next = currentNode->next;
                currentNode->next = newNode;
                break;
            }
            currentNode = currentNode->next;
        }
    }
    return newNode;
}

void func_800CE8F4(EffectInstance* arg0)
{
    func_800D4910_t* var_s1;
    EffectInstance* var_v1 = D_800F53B8;

    if (var_v1 == arg0) {
        D_800F53B8 = arg0->next;
    } else {
        while (var_v1->next != NULL) {
            if (var_v1->next == arg0) {
                var_v1->next = arg0->next;
                break;
            }
            var_v1 = var_v1->next;
        }
    }

    func_800D2904(arg0);

    var_s1 = arg0->unkD1C.unk34;

    while (var_s1 != NULL) {
        func_800D4910_t* temp_s0 = var_s1->next;
        var_s1->renderer(var_s1, 4, 0);
        func_800CF70C(arg0, var_s1);
        var_s1 = temp_s0;
    }

    vs_main_freeHeapR(arg0);
}

int func_800CE9B0(void)
{
    UNUSED int _[10];
    vs_CdFile sp38;
    EffectInstance* temp_s1;
    EffectInstance* var_s0;
    int i;
    int var_s2;

    var_s0 = D_800F53B8;
    var_s2 = 1;

    switch (D_800F531C) {
    case 0:
        var_s2 = 0;
        break;

    case 6:
        if (loadEffPurge() == 0) {
            vs_main_wait();
            vs_effpurge_exec();
            if ((D_800F5230.effectId != 0) && (vs_battle_pFileLoadContext.lba == 0)) {
                func_800CF478(4);
                D_800F5224 = 0;
                D_800F5228 = 0;
            } else {
                func_800CF478(2);
            }
            if (D_800F5684 != 0) {
                freeOverlayBuffer(2);
                D_800F5684 = 0;
            }
        }
        break;

    case 2:
        if (func_800D7CFC() == 0) {
            func_800CF478(8);
        }
        break;

    case 8:
        if (func_800D7EF4() == 0) {
            func_800CF478(3);
            vs_main_wait();
        }
        break;

    case 3:
        if (func_800D7BF8() == 0) {
            func_800D8060(pfileBuf);
            func_800CF478(5);

            D_800F5224 = D_800F569C->effectSettings->stageCount;
            D_800F5228 = 0;

            for (i = 0; i < D_800F5224; ++i) {
                D_800F521C |= 1 << i;
            }

            D_800F54A8 = 1;
            sp38.lba = getMainMenuLba();
            sp38.size = 0;
            D_800F5218 = vs_main_allocateCdQueueSlot(&sp38);
            vs_main_cdEnqueue(D_800F5218, NULL);
        }
        break;

    case 4:
        while (var_s0 != NULL) {

            temp_s1 = var_s0->next;
            D_800F53BC = var_s0;

            if (D_800F569C->curveBlock != NULL) {
                func_800D1104(var_s0->unk14_16);
            }

            func_800D78F0();

            if (func_800D51D8(var_s0) == 0) {
                func_800CE8F4(var_s0);
            } else {
                ++var_s0->unk14_16;
            }

            var_s0 = temp_s1;
        }

        if (D_800F53B8 != NULL) {
            break;
        }

        if (D_800F5224 <= D_800F5228) {

            if (D_800F569C->sfxBank != 0) {
                vs_main_clearSfxSlot3();
                D_800F569C->sfxBank = NULL;
            }

            if (D_800F569C->sampleStream != NULL) {
                vs_main_clearSampleStreamSlot3();
                D_800F569C->sampleStream = NULL;
                D_800F569C->sampleStreamSlot = 0;
            }

            vs_main_stopVibration(0, 1);
            func_800D7C5C();
            func_800D278C();
            func_800CF514(D_800F5318);

            D_800F54A8 = 0;
            D_800F5318 = 0;

            if (D_800F5684 != 0) {
                freeOverlayBuffer(2);
                D_800F5684 = 0;
            }

            func_800D1930();
            func_800CF478(9);
        } else {
            func_800CF478(5);
        }

        var_s2 = 1;
        break;

    case 9:
        if (D_800F5218 != NULL) {
            if (D_800F5218->state != 4) {
                // Ugly match hack
                if (D_800F569C || var_s2) {
                    var_s2 = 1;
                    break;
                } else {
                    var_s2 = 1;
                    break;
                }
            }
            vs_main_freeCdQueueSlot(D_800F5218);
            D_800F5218 = NULL;
        }
        func_800CF478(0);
        var_s2 = 0;
        break;
    }

    return var_s2;
}

int func_800CED60(void)
{
    EffectInstance* temp_s4;
    EffectInstance* var_s1;
    func_800D4910_t* var_s0;
    int var_s3;

    var_s1 = D_800F54B0;
    var_s3 = 0;

    while (var_s1 != NULL) {

        D_800F53BC = var_s1;
        temp_s4 = var_s1->next;

        switch (var_s1->unkD1C.unk3A) {
        case 2:
            break;
        case 3:
            func_800D2698(0xFF);
            func_800CF484(4, var_s1);
            break;
        case 4:
            if (D_800F569C->curveBlock != NULL) {
                func_800D1104(var_s1->unk14_16);
            }

            func_800D78F0();

            var_s0 = var_s1->unkD1C.unk34;

            while (var_s0 != NULL) {
                func_800D4910_t* temp_s2 = var_s0->next;
                if (var_s0->renderer(var_s0, 2, 0) == 0) {
                    func_800CF70C(var_s1, var_s0);
                }
                var_s0 = temp_s2;
            }
            if (func_800D51D8(var_s1) == 0) {
                func_800CF614(var_s1);
                func_800D278C();
            } else {
                ++var_s1->unk14_16;
            }
            break;
        }
        var_s3 |= var_s1->unk14_8;
        var_s1 = temp_s4;
    }
    return var_s3;
}

int func_800CEEBC(void)
{
    int var_a1 = 0;
    if (((D_800F531C - 4) < 2) && (D_800F5224 > D_800F5228)) {
        var_a1 = D_800F521C > 0;
    }
    return var_a1;
}

int func_800CEF0C(void)
{
    int var_v1 = 0;
    if ((D_800F531C - 4) < 2) {
        var_v1 = D_800F5224;
    }
    return var_v1;
}

void rearmEffectStage(int arg0)
{
    D_800F5228 -= 1;
    D_800F521C |= 1 << arg0;
}

int func_800CEF64(void) { return D_800F54A8 != 0; }

int func_800CEF74(int arg0)
{
    D_800F53B8_t2 sp10;
    int v;

    func_800D7890(1);
    v = func_800CEEBC();
    if (v != 0) {
        if (D_800F521C & (1 << arg0)) {
            char* a1 = D_800F569C->block8Data;
            sp10.unk18 = arg0 * 3;
            sp10.unk0 = &D_800F5230.source;
            sp10.unk4 = &D_800F5230.source;
            sp10.unk10 = 0;
            sp10.unk8 = &D_800F5230.targets[0];
            sp10.unkC = &D_800F5230.targets[0];
            sp10.unk1C = 0;
            sp10.unk20 = D_800F5318;
            sp10.unk14 = a1;
            func_800CE83C(&sp10);
            func_800CF478(4);
            ++D_800F5228;
            D_800F521C &= ~(1 << arg0);
        }
    }
    return v;
}

int func_800CF060(void)
{
    int temp_s0;
    int temp_s1;

    D_800EC2E4 = 1 - D_800EC2E4;
    func_800D7890(1);
    temp_s1 = func_800CE9B0();
    func_800D7890(0);
    temp_s0 = func_800CED60();
    func_800D7890(1);
    if (D_800F531C == 4) {
        func_800D2560();
    }
    return temp_s1 | temp_s0;
}

int func_800CF0E8(VisualEffectRequest* arg0, int arg1, int arg2)
{
    D_800F5230 = *arg0;

    if ((arg1 != 0) && (arg0->source.type == 4)) {
        D_800F522C = arg1;
        D_800F54A9 = arg2;
    }

    D_800F5318 = func_800CF49C();
    func_800D7890(1);
    func_800D1B18(&D_800F55A8);
    func_800D1B18(&D_800F54D8);
    func_800CF478(6);

    return D_800F5318;
}

void cancelEffects(void)
{
    EffectInstance* var_s0 = D_800F53B8;

    vs_main_stopVibration(0U, 1);

    while (var_s0 != NULL) {
        EffectInstance* temp_s1 = var_s0->next;
        if (var_s0->unkD1C.unk30 != NULL) {
            vs_main_freeHeapR(var_s0->unkD1C.unk30);
            var_s0->unkD1C.unk30 = NULL;
        }
        func_800CE8F4(var_s0);
        var_s0 = temp_s1;
    }
}

char func_800CF218(VisualEffectRequest* arg0, int arg1, int arg2)
{
    D_800F53B8_t2 spawn;
    UNUSED int _[4];
    char token = func_800CF49C();
    int i;

    spawn.unk0 = &arg0->source;
    spawn.unk14 = D_800F569C->block8Data;
    spawn.unk18 = arg0->effectId * 3;
    spawn.unk1C = NULL;
    spawn.unk20 = token;
    D_800F53C0 = *arg0;

    for (i = 0; i < arg0->count; ++i) {
        EffectInstance* child;
        int id = arg0->effectId;

        if ((id >= 40 && id <= 41) || (id >= 44 && id <= 53)) {
            spawn.unk4 = &arg0->targets[i];
            spawn.unkC = &arg0->source;
        } else {
            switch ((u_short)id) {
            case 23:
            case 25:
                spawn.unk4 = &arg0->targets[i];
                spawn.unkC = &arg0->source;
                break;
            default:
                spawn.unk4 = &arg0->source;
                spawn.unkC = &arg0->targets[i];
                break;
            }
        }

        spawn.unk8 = &arg0->targets[i];
        spawn.unk10 = arg0->targets[i].type;
        child = func_800CF55C(&spawn);
        child->unkD1C.unk3C = arg2;
        child->unkD1C.unk38 = arg0->effectId;

        if (arg0->effectId == 54) {
            child->unk14_8 = 4;
        } else {
            child->unk14_8 = 2;
        }

        func_800CF484(3, child);
    }

    return token;
}

int func_800CF3F8(VisualEffectRequest* arg0, int arg1)
{
    UNUSED int _[4];
    func_800D7890(0);
    func_800D1B18(&D_800F55A8);
    func_800D1B18(&D_800F54D8);
    return func_800CF218(arg0, 0, arg1);
}

int func_800CF458(VisualEffectRequest* arg0, int arg1, int arg2)
{
    return func_800CF218(arg0, arg1, arg2);
}

void func_800CF478(int arg0) { D_800F531C = arg0; }

void func_800CF484(int arg0, EffectInstance* arg1) { arg1->unkD1C.unk3A = arg0; }

int func_800CF48C(void) { return D_800F531C; }

int func_800CF49C(void)
{
    int temp_a1;
    int j;
    int i;
    int var_t2;
    int* var_a2;

    var_t2 = 0;
    var_a2 = D_800F5320;

    for (i = 0; i < 4; ++i) {
        temp_a1 = D_800F5320[i];
        if (temp_a1 == -2) {
            continue;
        }

        for (j = 1; j < 32; ++j) {
            int v = 1 << j;
            if (!(temp_a1 & v)) {
                D_800F5320[i] = temp_a1 | v;
                var_t2 = (i << 5) + j;
                goto done;
            }
        }
    }
done:
    return var_t2;
}

void func_800CF514(int arg0)
{
    int* ptr = D_800F5320;
    int var_v1 = arg0;
    if (arg0 < 0) {
        var_v1 = arg0 + 0x1F;
    }
    var_v1 >>= 5;
    ptr[var_v1] &= ~(1 << (arg0 - (var_v1 << 5)));
}

EffectInstance* func_800CF55C(D_800F53B8_t2* arg0)
{
    EffectInstance* var_a1;
    EffectInstance* temp_v0 = vs_main_allocHeapR(sizeof *temp_v0);
    func_800CE714(arg0, temp_v0);
    var_a1 = D_800F54B0;

    if ((var_a1 == NULL) || (arg0->unk10 < var_a1->unk9)) {
        temp_v0->next = var_a1;
        D_800F54B0 = temp_v0;
    } else {
        while (1) {
            EffectInstance* temp_a0 = var_a1->next;
            if ((temp_a0 == NULL) || (arg0->unk10 < temp_a0->unk9)) {
                temp_v0->next = temp_a0;
                var_a1->next = temp_v0;
                break;
            }
            var_a1 = temp_a0;
        }
    }
    return temp_v0;
}

void func_800CF614(EffectInstance* arg0)
{
    EffectInstance* var_v1 = D_800F54B0;
    if (var_v1 == arg0) {
        D_800F54B0 = arg0->next;
    } else {
        while (var_v1->next != NULL) {
            if (var_v1->next == arg0) {
                var_v1->next = arg0->next;
                break;
            }
            var_v1 = var_v1->next;
        }
    }
    func_800D2904(arg0);
    func_800CF514(arg0->unk14_0);
    vs_main_freeHeapR(arg0);
}

func_800D4910_t* func_800CF694(EffectInstance* arg0, effectExec renderer, int arg2)
{
    func_800D4910_t* temp_v0 = vs_main_allocHeapR(sizeof *temp_v0);
    temp_v0->next = arg0->unkD1C.unk34;
    arg0->unkD1C.unk34 = temp_v0;
    temp_v0->renderer = renderer;
    temp_v0->unk8 = 0;
    temp_v0->renderer(temp_v0, 1, arg2);
    return temp_v0;
}

void func_800CF70C(EffectInstance* arg0, func_800D4910_t* arg1)
{
    if (arg1->unk8 != NULL) {
        vs_main_freeHeapR(arg1->unk8);
    }

    if (arg0->unkD1C.unk34 == arg1) {
        arg0->unkD1C.unk34 = arg1->next;
    } else {
        func_800D4910_t* var_v1 = arg0->unkD1C.unk34;
        while (var_v1->next != arg1) {
            var_v1 = var_v1->next;
        }
        var_v1->next = arg1->next;
    }

    vs_main_freeHeapR(arg1);
}

void startTrailEffect(int actor, int bone, int color, int texture)
{
    VisualEffectRequest request;

    request.effectId = 54;
    request.count = 1;
    request.source.type = 5;
    request.targets[0].type = 5;
    setVector(&request.source.value.position, 0, 0, 0);
    setVector(&request.targets[0].value.position, 0, 0, 0);
    request.otherCount = 0;
    func_800CF3F8(&request, (actor & 0xFF) | ((bone & 0xFF) << 8)
                                | ((color & 0xF) << 0x10) | ((texture & 0xF) << 0x14)
                                | 0xFF000000);
}

void fadeOutTrails(UNUSED int actor, UNUSED int bone)
{
    EffectInstance* var_s1 = D_800F54B0;

    while (var_s1 != NULL) {
        func_800D4910_t* var_s0 = var_s1->unkD1C.unk34;
        while (var_s0 != NULL) {
            if (var_s0->renderer == func_800CE174) {
                var_s0->renderer(var_s0, 3, 0);
            }
            var_s0 = var_s0->next;
        }
        var_s1 = var_s1->next;
    }
}

void func_800CF8BC(void)
{
    VisualEffectRequest request;

    request.effectId = 56;
    request.count = 1;
    request.source.type = 4;
    request.source.value.actor.part = 0;
    request.targets[0].type = 5;
    setVector(&request.targets[0].value.position, 0, 0, 0);
    request.otherCount = 0;
    request.source.value.actor.actor = D_800F5230.source.value.actor.actor;
    func_800CF3F8(&request, 0);
}

void func_800CF920(void) { D_800F522C = 0; }

void func_800CF92C(int arg0, int arg1, int arg2, u_short* arg3)
{
    int var_v1;
    int temp_a1;

    var_v1 = (short)arg2 + arg0;

    if (var_v1 <= 0) {
        var_v1 = 1;
    } else if (var_v1 >= 0xFF) {
        var_v1 = 0xFE;
    }

    temp_a1 = (arg2 >> 16) + arg1;

    if (temp_a1 <= 0) {
        temp_a1 = 1;
    } else if (temp_a1 >= 0xFF) {
        temp_a1 = 0xFE;
    }

    *arg3 = var_v1 | temp_a1 << 8;
}

void func_800CF988(TrailPacket* arg0, int arg1, int arg2, int arg3)
{
    int page;
    int offset;
    int left = 320;

    if ((short)arg0->xy0 < left) {
        left = (short)arg0->xy0;
    }

    if ((short)arg0->xy1 < left) {
        left = (short)arg0->xy1;
    }

    if ((short)arg0->xy2 < left) {
        left = (short)arg0->xy2;
    }

    if ((short)arg0->xy3 < left) {
        left = (short)arg0->xy3;
    }

    left &= ~0x3F;
    page = left / 64;
    arg0->tpage = ((vs_main_frameBuf & 1) ? page : page + 5) | arg3 | 0x100;
    offset = arg1 - left;
    func_800CF92C(offset, arg2, arg0->xy0, &arg0->uv0);
    func_800CF92C(offset, arg2, arg0->xy1, &arg0->uv1);
    func_800CF92C(offset, arg2, arg0->xy2, &arg0->uv2);
    func_800CF92C(offset, arg2, arg0->xy3, &arg0->uv3);
}

void func_800CFAAC(func_800CFAAC_t* arg0)
{
    int dx;
    int dy;
    int sx;
    int sy;

    if (arg0->line.x0 == arg0->line.x1 && arg0->line.y0 == arg0->line.y1) {
        return;
    }
    sx = -1;
    sy = -1;
    dx = arg0->line.x1 - arg0->line.x0;
    dy = arg0->line.y1 - arg0->line.y0;
    if (dx < 0) {
        dx = -dx;
        sx = 1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = 1;
    }
    if (dy < dx) {
        arg0->line.x1 += sx;
        if (dx < dy * 2) {
            arg0->line.y1 += sy;
        }
    } else {
        arg0->line.y1 += sy;
        if (dy < dx * 2) {
            arg0->line.x1 += sx;
        }
    }
}

int func_800CFB68(int arg0, int arg1, int arg2)
{
    return (((arg1 - arg0) * arg2) >> 7) + arg0;
}

int vs_battle_randUniformInt(int arg0, int arg1)
{
    if (arg0 != arg1) {
        int new_var;

        if (arg1 < arg0) {
            new_var = rand() % (arg0 - arg1);
            return new_var + arg1;
        }

        new_var = rand() % (arg1 - arg0);
        return new_var + arg0;
    }

    return arg0;
}

static UNUSED int absMax3(int arg0, int arg1, int arg2)
{
    int var_v0;
    int new_var = 0;
    int var_t0 = arg0 >= new_var ? arg0 : -arg0;
    int var_a3 = arg1 >= new_var ? arg1 : -arg1;
    int var_v1 = arg2 >= new_var ? arg2 : -arg2;

    if (var_t0 < var_a3) {
        var_v0 = var_a3 < var_v1;
        arg0 = arg1;
    } else {
        var_v0 = var_t0 < var_v1;
    }
    if (var_v0 != 0) {
        arg0 = arg2;
    }
    return arg0;
}

static UNUSED int absMax2(int arg0, int arg1)
{
    int abs0 = arg0 >= 0 ? arg0 : -arg0;

    if (abs0 < (arg1 < 0 ? -arg1 : arg1)) {
        return arg1;
    }
    return arg0;
}

int func_800CFC8C(int arg0, int arg1, int arg2, int arg3)
{
    return arg0
         + ((int)((arg1 - arg0) * (ONE - rcos((int)(arg3 * ONE / 2) / arg2)))
             / (ONE * 2));
}

void vs_battle_lerpVector(short* src, int t, VECTOR* vec)
{
    int start0 = src[0];
    int end0 = src[1];
    int start1 = src[2];
    int end1 = src[3];
    int start2 = src[4];
    int end2 = src[5];

    vec->vx = (((end0 - start0) * t) >> 7) + start0;
    vec->vy = (((end1 - start1) * t) >> 7) + start1;
    vec->vz = (((end2 - start2) * t) >> 7) + start2;
}

void vs_battle_lerpSvector(short* src, int t, SVECTOR* vec)
{
    int start0 = src[0];
    int end0 = src[1];
    int start1 = src[2];
    int end1 = src[3];
    int start2 = src[4];
    int end2 = src[5];

    vec->vx = (((end0 - start0) * t) >> 7) + start0;
    vec->vy = (((end1 - start1) * t) >> 7) + start1;
    vec->vz = (((end2 - start2) * t) >> 7) + start2;
}

void vs_battle_lerp2DVector(short* src, int t, int* vec)
{
    int start0 = src[0];
    int end0 = src[1];
    int start1 = src[2];
    int end1 = src[3];

    vec[0] = ((((end0 - start0) * t) >> 7) + start0);
    vec[1] = ((((end1 - start1) * t) >> 7) + start1);
}

int func_800CFE1C(short* arg0, int arg1)
{
    int new_var = arg0[0];
    return (((arg0[1] - new_var) * arg1) >> 7) + new_var;
}

static UNUSED void addSVectorToVector(SVECTOR* svec, VECTOR* vec, VECTOR* out)
{
    int v = svec->vy;
    out->vx = vec->vx + svec->vx;
    do {
        out->vy = vec->vy + v;
        out->vz = vec->vz + svec->vz;
    } while (0);
}

void func_800CFE7C(MATRIX* arg0)
{
    int* m = (int*)arg0->m;
    m[4] = ONE;
    m[2] = ONE;
    m[0] = ONE;
    m[3] = 0;
    m[1] = 0;
}

void func_800CFE98(SVECTOR* arg0, MATRIX* arg1)
{
    func_800CFE7C(arg1);
    arg1->t[0] = arg0->vx;
    arg1->t[1] = arg0->vy;
    arg1->t[2] = arg0->vz;
}

void func_800CFEF0(EffectInstance* arg0)
{
    int i;

    for (i = 0; i < D_800F569C->effectSettings->locatorCount; ++i) {
        PFileLocator* definition = &D_800F569C->locators[i];
        func_800D0548_arg1* state = &arg0->unk1C[i];

        state->rotation[0] = definition->rotationX;
        state->rotation[1] = definition->rotationY;
        state->rotation[2] = definition->rotationZ;
        setVector(&state->position, 0, 0, 0);
        func_800CFE7C(&state->facing);
        state->flags = 0;
        state->frame = 0;
        *(int*)&state->actor = 0;

        if (definition->flags & 2) {
            switch (definition->flags & 0x18) {
            case 0x10:
                if (arg0->unkD1C.unk24.type == 4) {
                    state->actor = arg0->unkD1C.unk24.value.actor.actor;
                    state->bone = arg0->unkD1C.unk24.value.actor.part;
                } else {
                    state->actor = 0xFF;
                    func_800CFE98(&arg0->unkD1C.unk24.value.position, &state->attachment);
                }
                break;

            case 8:
                if (arg0->unkD1C.unkC.type == 4) {
                    state->actor = arg0->unkD1C.unkC.value.actor.actor;
                    state->bone = arg0->unkD1C.unkC.value.actor.part;
                } else {
                    state->actor = 0xFF;
                    func_800CFE98(&arg0->unkD1C.unkC.value.position, &state->attachment);
                }
                break;

            case 0:
                state->actor = definition->anchorActor;
                state->bone = 0;
                break;
            }

            if (!(definition->flags & 4)) {
                state->bone = definition->anchorBone;
            }
        }

        if (definition->flags & 0x80) {
            switch (definition->flags & 0xC00) {
            case 0x800:
                if (arg0->unkD1C.unk24.type == 4) {
                    state->targetActor = arg0->unkD1C.unk24.value.actor.actor;
                    state->targetBone = arg0->unkD1C.unk24.value.actor.part;
                } else {
                    state->targetActor = 0xFF;
                    state->saved = arg0->unkD1C.unk24.value.position;
                }
                break;

            case 0x400:
                if (arg0->unkD1C.unkC.type == 4) {
                    state->targetActor = arg0->unkD1C.unkC.value.actor.actor;
                    state->targetBone = arg0->unkD1C.unkC.value.actor.part;
                } else {
                    state->targetActor = 0xFF;
                    state->saved = arg0->unkD1C.unkC.value.position;
                }
                break;

            case 0:
                state->targetActor = definition->targetActor;
                state->targetBone = 0;
                break;
            }

            if (!(definition->flags & 0x200)) {
                state->targetBone = definition->targetBone;
            }
        }
    }
}

void func_800D01E4(PFileLocator* arg0, func_800D0548_arg1* arg1)
{
    SVECTOR start;
    SVECTOR end;
    SVECTOR result;
    if (arg0->reverse) {
        start = arg1->saved;
        setVector(&end, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
    } else {
        end = arg1->saved;
        setVector(&start, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
    }
    switch (arg0->ease) {
    case 0:
        func_800D1778(&start, &end, arg0->lastFrame + 1, arg1->frame, &result);
        break;
    case 1:
        func_800D1718(&start, &end, arg0->lastFrame + 1, arg1->frame, &result);
        break;
    case 2:
        func_800D1778(&start, &end, 128,
            vs_battle_sampleCurve(arg0->motionCurve + 1, arg1->frame), &result);
        break;
    }
    setVector(&arg1->position, result.vx, result.vy, result.vz);
}

void func_800D037C(PFileLocator* arg0, func_800D0548_arg1* arg1)
{
    int t;
    SVECTOR start;
    SVECTOR end;
    SVECTOR result;
    if (arg0->reverse) {
        start = arg1->saved;
        setVector(&end, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
    } else {
        end = arg1->saved;
        setVector(&start, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
    }
    switch (arg0->ease) {
    case 0:
        t = (arg1->frame * 3 * ONE) / (arg0->lastFrame + 1) - ONE;
        break;
    case 1:
        t = (-rcos((arg1->frame * (ONE / 2)) / (arg0->lastFrame + 1)) * 3) / 2 + ONE / 2;
        break;
    case 2:
        t = vs_battle_sampleCurve(arg0->motionCurve + 1, arg1->frame) * 96 - ONE;
        break;
    }
    vs_battle_splineInterpolate(
        &start, &arg1->control0, &arg1->control1, &end, t, &result);
    setVector(&arg1->position, result.vx, result.vy, result.vz);
}

void func_800D0548(PFileLocator* arg0, func_800D0548_arg1* arg1)
{
    switch (arg0->flags & 0x3000) {
    case 0:
        break;
    case 0x1000:
        func_800D01E4(arg0, arg1);
        break;
    case 0x2000:
        func_800D037C(arg0, arg1);
        break;
    }
    if ((arg1->flags & 4) && arg0->lastFrame >= arg1->frame) {
        ++arg1->frame;
    }
}

void func_800D05F4(PFileLocator* arg0, func_800D0548_arg1* arg1)
{
    SVECTOR control0;
    SVECTOR control1;
    VECTOR delta;
    VECTOR start;
    VECTOR end;
    MATRIX transform;
    long distance;
    int radius0;
    int radius1;
    int angle0;
    int angle1;

    if (arg0->reverse) {
        setVector(&start, arg1->saved.vx, arg1->saved.vy, arg1->saved.vz);
        setVector(&end, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
    } else {
        setVector(&start, arg1->world.t[0], arg1->world.t[1], arg1->world.t[2]);
        setVector(&end, arg1->saved.vx, arg1->saved.vy, arg1->saved.vz);
    }

    setVector(&delta, end.vx - start.vx, end.vy - start.vy, end.vz - start.vz);
    distance =
        SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
    control0.vz = distance * (arg0->control0Along - 8) / 8;
    control1.vz = distance + distance * (arg0->control1Along - 8) / 8;
    radius1 = arg0->controlRadius * 32;
    radius0 = radius1;

    if (arg0->controlRadiusJitter) {
        radius0 = radius1 + rand() % (arg0->controlRadiusJitter * 32);
        radius1 += rand() % (arg0->controlRadiusJitter * 32);
    }

    angle1 = arg0->controlAngle << 8;
    angle0 = angle1;

    if (arg0->controlAngleJitter) {
        angle0 = angle1 + rand() % (arg0->controlAngleJitter << 8);
        angle1 += rand() % (arg0->controlAngleJitter << 8);
    }

    control0.vx = (rcos(angle0) * radius0) >> 12;
    control0.vy = (rsin(angle0) * radius0) >> 12;
    control1.vx = (rcos(angle1) * radius1) >> 12;
    control1.vy = (rsin(angle1) * radius1) >> 12;
    vs_battle_lookAt(&start, &end, &transform);
    transform.t[0] = start.vx;
    transform.t[1] = start.vy;
    transform.t[2] = start.vz;
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    RotTrans(&control0, &start, &distance);
    RotTrans(&control1, &end, &distance);
    setVector(&arg1->control0, start.vx, start.vy, start.vz);
    setVector(&arg1->control1, end.vx, end.vy, end.vz);
}

void func_800D0984(EffectInstance* arg0, func_800D0548_arg1* arg1, int arg2)
{
    VECTOR delta;
    VECTOR start;
    VECTOR end;
    SVECTOR offset;
    long distance;
    setVector(&start, vs_scratch.camera.lookAt.vx >> 12,
        vs_scratch.camera.lookAt.vy >> 12, vs_scratch.camera.lookAt.vz >> 12);
    setVector(&end, vs_scratch.camera.position.vx >> 12,
        vs_scratch.camera.position.vy >> 12, vs_scratch.camera.position.vz >> 12);
    vs_battle_lookAt(&start, &end, &arg1->attachment);
    arg1->attachment.t[0] = start.vx;
    arg1->attachment.t[1] = start.vy;
    arg1->attachment.t[2] = start.vz;
    if (arg2) {
        setVector(&delta, end.vx - start.vx, end.vy - start.vy, end.vz - start.vz);
        distance =
            SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
        offset.vx = offset.vy = 0;
        offset.vz = distance - 0x600;
        SetRotMatrix(&arg1->attachment);
        SetTransMatrix(&arg1->attachment);
        RotTrans(&offset, &start, &distance);
        arg1->attachment.t[0] = start.vx;
        arg1->attachment.t[1] = start.vy;
        arg1->attachment.t[2] = start.vz;
    }
}

void func_800D0B08(MATRIX* arg0) { func_800CFE98(&D_800F5230.position, arg0); }

void func_800D0B30(PFileLocator* arg0, SVECTOR* arg1, func_800D0B30_t2* arg2)
{
    if (arg0->flags & 1) {
        vs_battle_lerpSvector(
            arg0->rotationRate, D_800F5330[arg0->rotationCurve], &arg2->unk8);
        arg1->vx += arg2->unk8.vx;
        arg1->vy = arg1->vy + arg2->unk8.vy;
        arg1->vz += arg2->unk8.vz;
        RotMatrix_gte(arg1, &arg2->unk48);
        vs_battle_lerpVector(
            arg0->translation, D_800F5330[arg0->translationCurve], &arg2->unk10);
        TransMatrix(&arg2->unk48, &arg2->unk10);
        vs_battle_lerpVector(arg0->scale, D_800F5330[arg0->scaleCurve], &arg2->unk20);
        ScaleMatrix(&arg2->unk48, &arg2->unk20);
        return;
    }
    func_800CFE7C(&arg2->unk48);
    arg2->unk48.t[2] = 0;
    arg2->unk48.t[1] = 0;
    arg2->unk48.t[0] = 0;
}

void func_800D0C60(EffectInstance* arg0, func_800D0548_arg1* arg1)
{
    vs_ActorPosition sp10;
    int sp20[2];

    if (arg1->actor < 0x10U) {
        func_800A1720(arg1->actor, arg1->bone, &arg1->attachment, sp20);
        vs_battle_getActorPosition(arg1->actor, &sp10);
        arg1->saved.pad = sp10.position.pad;
        return;
    }

    switch (arg1->actor) {
    case 0x10:
    case 0x11:
        func_800D0984(arg0, arg1, arg1->actor != 0x10);
        break;
    case 0x12:
        func_800D0B08(&arg1->attachment);
        break;
    }
}

void func_800D0D08(EffectInstance* arg0)
{
    int i;
    func_800D0B30_t2* scratch = VS_SCRATCH_AT(func_800D0B30_t2*, 0x2C8);

    for (i = 0; i < D_800F569C->effectSettings->locatorCount; ++i) {
        PFileLocator* definition = &D_800F569C->locators[i];
        func_800D0548_arg1* state = &arg0->unk1C[i];

        func_800D0B30(definition, (SVECTOR*)state->rotation, scratch);

        if ((definition->flags & 0x80) && state->targetActor != 0xFF
            && ((definition->flags & 0x100) || !(state->flags & 2))) {
            if (state->targetActor == 0x12) {
                setVector(&state->saved, D_800F5230.position.vx, D_800F5230.position.vy,
                    D_800F5230.position.vz);
            } else {
                func_800A1AF8(state->targetActor, state->targetBone, &state->saved, 0);
            }

            state->flags |= 2;
        }

        if (state->actor != 0xFF && ((definition->flags & 0x20) || !(state->flags & 1))) {
            func_800D0C60(arg0, state);
            state->flags |= 1;
        }

        if (definition->flags & 2) {
            if ((definition->flags & 0xC000) == 0x4000) {
                ((int*)&state->attachment)[0] = ((int*)&state->attachment)[4] =
                    rcos(state->saved.pad);
                ((int*)&state->attachment)[1] = rsin(state->saved.pad);
                ((int*)&state->attachment)[3] = -((int*)&state->attachment)[1];
                ((int*)&state->attachment)[2] = ONE;
            }

            CompMatrix(&state->attachment, &scratch->unk48, &state->world);
        } else {
            state->world = scratch->unk48;
        }

        if ((definition->flags & 0x3000) == 0x2000 && !(state->flags & 8)) {
            func_800D05F4(definition, state);
            state->flags |= 8;
        }

        if (definition->flags & 0x80) {
            func_800D0548(definition, state);
        }

        if (definition->flags & 0x40) {
            state->world.t[0] = state->position.vx;
            state->world.t[1] = state->position.vy;
            state->world.t[2] = state->position.vz;
        } else {
            state->world.t[0] += state->position.vx;
            state->world.t[1] += state->position.vy;
            state->world.t[2] += state->position.vz;
        }

        if ((short)definition->flags & 0x8000) {
            if (definition->flags & 0x4000) {
                setVector(
                    &scratch->target, state->saved.vx, state->saved.vy, state->saved.vz);
            } else {
                setVector(&scratch->target, state->attachment.t[0],
                    state->attachment.t[1], state->attachment.t[2]);
            }

            if (scratch->target.vx != state->world.t[0]
                || scratch->target.vy != state->world.t[1]
                || scratch->target.vz != state->world.t[2]) {
                vs_battle_lookAt(
                    (VECTOR*)state->world.t, &scratch->target, &state->facing);
                state->facing.t[0] = state->world.t[0];
                state->facing.t[1] = state->world.t[1];
                state->facing.t[2] = state->world.t[2];
            }

            CompMatrix(&state->facing, &scratch->unk48, &state->world);
        }

        CompMatrix(&vs_scratch.viewMatrix, &state->world, &state->view);
    }
}

void func_800D1104(int arg0)
{
    int i;
    PFileCurveBlock* temp_a2 = D_800F569C->curveBlock;

    for (i = 0; i < temp_a2->count; ++i) {
        D_800F5330[i + 1] = D_800F569C->curves[i][arg0 % temp_a2->curveSizes[i]];
    }
}

int vs_battle_sampleCurve(int curveId, int distance)
{
    PFileCurveBlock* block = D_800F569C->curveBlock;

    if ((curveId != 0) && (block->count >= curveId)) {
        return D_800F569C->curves[curveId - 1][distance % block->curveSizes[curveId - 1]];
    }

    return 0;
}

int samplePattern(int arg0, int arg1)
{
    u_char* buf = D_800F569C->vibrationPatterns;
    PFileVibrationPatterns* table = (PFileVibrationPatterns*)buf;
    int offset;
    int v;

    if (arg0 < table->count) {
        offset = *(arg0 + table->offsets);
        offset += buf[offset];
        while (buf[offset] != 0) {
            v = arg1 - buf[offset];
            if (v < 0) {
                break;
            }
            offset += 2;
            arg1 = v;
        }
        if (buf[offset] != 0) {
            return (buf[offset + 3] - buf[offset + 1]) * arg1 / buf[offset]
                 + buf[offset + 1];
        }
        if (arg1 == 0) {
            return buf[offset + 1];
        }
        return -1;
    }
    return 0;
}

int getPatternDuration(int arg0)
{
    u_char* table = D_800F569C->vibrationPatterns;
    int sum = 0;

    if (arg0 < *(int*)table) {
        int off = ((short*)table)[arg0 + 2];
        off += table[off];
        while (table[off] != 0) {
            sum += table[off];
            off += 2;
        }
        sum += 1;
    }
    return sum;
}

static int lerpRatio(int arg0, int arg1, int arg2, int arg3)
{
    int var_v0 = (arg1 - arg0) * ((arg2 * ONE) / arg3);
    return arg0 + var_v0 / ONE;
}

void vs_battle_splineInterpolate(
    SVECTOR* p0, SVECTOR* p1, SVECTOR* p2, SVECTOR* p3, int t, SVECTOR* out)
{
    int temp_t3 = -t;
    int temp_t2 = t - ONE;
    int temp_t1 = t + ONE;

    int temp_t0 =
        (((((temp_t3 * temp_t2) >> 0xC) * (t - ONE * 2)) >> 0xC) * (ONE * 2 / 3)) >> 0xE;
    int temp_t3_2 = (((temp_t1 * temp_t2) >> 0xC) * (t - ONE * 2)) >> 0xD;
    int temp_t2_2 = (((temp_t1 * temp_t3) >> 0xC) * (t - ONE * 2)) >> 0xD;
    int temp_v1_2 = (((((temp_t1 * t) >> 0xC) * temp_t2) >> 0xC) * (ONE * 2 / 3)) >> 0xE;

    out->vx = ((p0->vx * temp_t0) + (p1->vx * temp_t3_2) + (p2->vx * temp_t2_2)
                  + (p3->vx * temp_v1_2))
           >> 0xC;
    out->vy = ((p0->vy * temp_t0) + (p1->vy * temp_t3_2) + (p2->vy * temp_t2_2)
                  + (p3->vy * temp_v1_2))
           >> 0xC;
    out->vz = ((p0->vz * temp_t0) + (p1->vz * temp_t3_2) + (p2->vz * temp_t2_2)
                  + (p3->vz * temp_v1_2))
           >> 0xC;
}

void func_800D155C(int arg0, int arg1, int arg2, int arg3, int arg4, int* arg5)
{
    int p0 = ((-arg4 * (arg4 - ONE)) >> 12) * (arg4 - (ONE * 2));
    int p1 = (((arg4 + ONE) * (arg4 - ONE)) >> 12) * (arg4 - (ONE * 2));
    int p2 = (((arg4 + ONE) * -arg4) >> 12) * (arg4 - (ONE * 2));
    int p3 = (((arg4 + ONE) * arg4) >> 12) * (arg4 - ONE);

    *arg5 = ((arg0 * (((p0 >> 12) * (ONE * 2 / 3)) >> 14)) + (arg1 * (p1 >> 13))
                + (arg2 * (p2 >> 13)) + (arg3 * (((p3 >> 12) * (ONE * 2 / 3)) >> 14)))
         >> 12;
}

static int lerp(int arg0, int arg1, int arg2)
{
    int var_v0 = (arg1 - arg0) * arg2;
    return arg0 + (var_v0 / (ONE * 2));
}

void func_800D169C(SVECTOR* arg0, SVECTOR* arg1, int arg2, SVECTOR* arg3)
{
    arg3->vx = lerp(arg0->vx, arg1->vx, arg2);
    arg3->vy = lerp(arg0->vy, arg1->vy, arg2);
    arg3->vz = lerp(arg0->vz, arg1->vz, arg2);
}

void func_800D1718(SVECTOR* arg0, SVECTOR* arg1, int arg2, int arg3, SVECTOR* arg4)
{
    func_800D169C(arg0, arg1, ONE - rcos((arg3 * ONE / 2) / arg2), arg4);
}

void func_800D1778(SVECTOR* arg0, SVECTOR* arg1, int arg2, int arg3, SVECTOR* arg4)
{
    func_800D169C(arg0, arg1, (arg3 * (ONE * 2)) / arg2, arg4);
}

void func_800D17A8(VECTOR* arg0, VECTOR* arg1, int arg2, VECTOR* arg3)
{
    arg3->vx = lerp(arg0->vx, arg1->vx, arg2);
    arg3->vy = lerp(arg0->vy, arg1->vy, arg2);
    arg3->vz = lerp(arg0->vz, arg1->vz, arg2);
}

void func_800D1824(VECTOR* arg0, VECTOR* arg1, int arg2, int arg3, VECTOR* arg4)
{
    func_800D17A8(arg0, arg1, ONE - rcos((arg3 * ONE / 2) / arg2), arg4);
}

void func_800D1884(VECTOR* arg0, VECTOR* arg1, int arg2, int arg3, VECTOR* arg4)
{
    func_800D17A8(arg0, arg1, (arg3 * (ONE * 2)) / arg2, arg4);
}

int func_800D18B4(int arg0, int arg1, int arg2, int arg3)
{
    return lerp(arg0, arg1, ONE - rcos((arg3 * ONE / 2) / arg2));
}

int func_800D1904(int arg0, int arg1, int arg2, int arg3)
{
    return lerp(arg0, arg1, (arg3 * (ONE * 2)) / arg2);
}

void func_800D1930(void)
{
    int i;
    D_800F5518 = 0;
    D_800F55E8 = 0;
    D_800F54D0 = 0;
    D_800F55A0 = 0;

    for (i = 0; i < 4; ++i) {
        D_800F54B8[i].time = 0xFF;
    }
}

void func_800D197C(VECTOR* position, VECTOR* target, MATRIX* view)
{
    static const VECTOR initialUp = { 0, -ONE, 0 };
    VECTOR up = initialUp;
    VECTOR right;
    VECTOR forward;
    VECTOR translation;
    setVector(&forward, target->vx - position->vx, target->vy - position->vy,
        target->vz - position->vz);
    VectorNormal(&forward, &forward);
    OuterProduct0(&up, &forward, &right);
    VectorNormal(&right, &right);
    OuterProduct0(&right, &forward, &up);
    VectorNormal(&up, &up);
    view->m[0][0] = -right.vx;
    view->m[0][1] = -right.vy;
    view->m[0][2] = -right.vz;
    view->m[1][0] = up.vx;
    view->m[1][1] = up.vy;
    view->m[1][2] = up.vz;
    view->m[2][0] = forward.vx;
    view->m[2][1] = forward.vy;
    view->m[2][2] = forward.vz;
    ApplyMatrixLV(view, position, &translation);
    view->t[0] = -translation.vx;
    view->t[1] = -translation.vy;
    view->t[2] = -translation.vz;
}

void func_800D1B18(D_800F54D8_t* arg0)
{
    getCameraPosition(&arg0->position);
    getCameraLookAt(&arg0->lookAt);
    arg0->roll = getCameraRoll() + ONE * 8;
    arg0->nearClip = vs_main_nearClip;
    arg0->projectionDistance = vs_main_projectionDistance;
    arg0->farClip = vs_scratch.camera.farClip;
}

void func_800D1B80(D_800F54D8_t* camera)
{
    VECTOR offset;
    VECTOR position;
    int _[10];
    int dx = (camera->position.vx - camera->lookAt.vx) >> 12;
    int dz = (camera->position.vz - camera->lookAt.vz) >> 12;
    int yaw = ratan2(dx, dz);
    int pitch;
    int horizontal;

    offset.vx = rcos(yaw) * (camera->unk20 >> 12);
    offset.vz = -rsin(yaw) * (camera->unk20 >> 12);
    pitch = ratan2(
        (camera->position.vy - camera->lookAt.vy) >> 12, SquareRoot0(dx * dx + dz * dz));
    offset.vy = -rsin(pitch) * (camera->unk28 >> 12);
    horizontal = -rcos(pitch) * (camera->unk28 >> 12);
    offset.vy += rcos(pitch) * (camera->unk24 >> 12);
    horizontal += -rsin(pitch) * (camera->unk24 >> 12);
    offset.vx += rsin(yaw) * (horizontal >> 12);
    offset.vz += rcos(yaw) * (horizontal >> 12);
    setVector(&position, camera->position.vx + offset.vx, camera->position.vy + offset.vy,
        camera->position.vz + offset.vz);
    setCameraPosition(&position);
    setVector(&position, camera->lookAt.vx + offset.vx, camera->lookAt.vy + offset.vy,
        camera->lookAt.vz + offset.vz);
    setCameraLookAt(&position);
    setCameraRoll(camera->roll - 32768 + camera->unk2C);
    setNearClip(camera->nearClip);
    vs_battle_setProjectionDistance(camera->projectionDistance);
    // BUG: arg1 is not passed, so it holds whatever $a1 was left with by the previous
    // call and whether the far clip reaches setFogDepth is unpredictable
    ((void (*)(int))setFarClip)(camera->farClip);
    vs_battle_updateViewMatrix();
}

void enableShakeChannels(int arg0) { D_800F5518 |= arg0; }

void disableShakeChannels(int arg0)
{
    if (arg0 != 0) {
        D_800F5518 &= ~arg0;
        return;
    }
    D_800F5518 = 0;
}

void func_800D1E20(int arg0) { D_800F55E8 = arg0; }

u_char getShakeFrequency(ShakeChannel* channel)
{
    int var_v0;

    if (channel->frequencyIsCurve) {
        var_v0 = vs_battle_sampleCurve(channel->frequency, channel->time);
    } else {
        var_v0 = channel->frequency;
    }
    return var_v0;
}

u_char rollShakeJitter(ShakeChannel* channel)
{
    int var_s0;

    if (channel->jitterIsCurve) {
        var_s0 = vs_battle_sampleCurve(channel->jitter, channel->time);
    } else {
        var_s0 = channel->jitter;
    }

    if (var_s0 == 0) {
        return 0;
    }

    return (rand() % var_s0);
}

void startCameraShake(int channels, int pattern, int amplitude, int frequencyIsCurve,
    int frequency, int jitterIsCurve, int jitter)
{
    int i;

    for (i = 0; i < 4; ++i) {
        if ((channels >> i) & 1) {
            ShakeChannel* channel = &D_800F54B8[i];
            channel->pattern = pattern;
            channel->amplitude = amplitude;
            channel->frequencyIsCurve = frequencyIsCurve;
            channel->frequency = frequency;
            channel->jitterIsCurve = jitterIsCurve;
            channel->jitter = jitter;
            channel->time = 0;
            channel->phase = rollShakeJitter(channel);
            enableShakeChannels(1 << i);
        }
    }
}

void stopCameraShake(int channels)
{
    int i;

    for (i = 0; i < 4; ++i) {
        if ((channels >> i) & 1) {
            D_800F54B8[i].time = 0xFF;
            disableShakeChannels(1 << i);
        }
    }
}

void updateCameraShake(void)
{
    int i;

    for (i = 0; i < 4; ++i) {
        int v;

        if (!((D_800F5518 >> i) & 1)) {
            continue;
        }

        v = samplePattern(D_800F54B8[i].pattern, D_800F54B8[i].time);

        if (v >= 0) {
            v = ((rsin(D_800F54B8[i].phase * 32) * v) * D_800F54B8[i].amplitude) >> 8;

            switch (i) {
            case 0:
                D_800F54D8.unk20 = v;
                break;

            case 1:
                D_800F54D8.unk24 = v;
                break;

            case 2:
                D_800F54D8.unk28 = v;
                break;

            case 3:
                D_800F54D8.unk2C = v >> 12;
                break;
            }

            D_800F54B8[i].phase +=
                getShakeFrequency(&D_800F54B8[i]) + rollShakeJitter(&D_800F54B8[i]);
            ++D_800F54B8[i].time;
        } else {
            stopCameraShake(1 << i);
        }
    }
}

void func_800D21C0(void)
{
    VECTOR start;
    VECTOR end;
    VECTOR result;
    setVector(&start, D_800F5520[0].position.vx >> 12, D_800F5520[0].position.vy >> 12,
        D_800F5520[0].position.vz >> 12);
    setVector(&end, D_800F5520[1].position.vx >> 12, D_800F5520[1].position.vy >> 12,
        D_800F5520[1].position.vz >> 12);
    func_800D1884(&start, &end, D_800F55A0, D_800F54D0, &result);
    setVector(&D_800F54D8.position, result.vx << 12, result.vy << 12, result.vz << 12);
    setVector(&start, D_800F5520[0].lookAt.vx >> 12, D_800F5520[0].lookAt.vy >> 12,
        D_800F5520[0].lookAt.vz >> 12);
    setVector(&end, D_800F5520[1].lookAt.vx >> 12, D_800F5520[1].lookAt.vy >> 12,
        D_800F5520[1].lookAt.vz >> 12);
    func_800D1884(&start, &end, D_800F55A0, D_800F54D0, &result);
    D_800F54D8.lookAt.vx = result.vx << 12;
    D_800F54D8.lookAt.vy = result.vy << 12;
    D_800F54D8.lookAt.vz = result.vz << 12;
    D_800F54D8.roll =
        func_800D1904(D_800F5520[0].roll, D_800F5520[1].roll, D_800F55A0, D_800F54D0);
    D_800F54D8.farClip = func_800D1904(
        D_800F5520[0].farClip, D_800F5520[1].farClip, D_800F55A0, D_800F54D0);
    D_800F54D8.nearClip = func_800D1904(
        D_800F5520[0].nearClip, D_800F5520[1].nearClip, D_800F55A0, D_800F54D0);
}

void func_800D236C(void)
{
    VECTOR start;
    VECTOR end;
    VECTOR result;
    setVector(&start, D_800F5520[0].position.vx >> 12, D_800F5520[0].position.vy >> 12,
        D_800F5520[0].position.vz >> 12);
    setVector(&end, D_800F5520[1].position.vx >> 12, D_800F5520[1].position.vy >> 12,
        D_800F5520[1].position.vz >> 12);
    func_800D1824(&start, &end, D_800F55A0, D_800F54D0, &result);
    setVector(&D_800F54D8.position, result.vx << 12, result.vy << 12, result.vz << 12);
    setVector(&start, D_800F5520[0].lookAt.vx >> 12, D_800F5520[0].lookAt.vy >> 12,
        D_800F5520[0].lookAt.vz >> 12);
    setVector(&end, D_800F5520[1].lookAt.vx >> 12, D_800F5520[1].lookAt.vy >> 12,
        D_800F5520[1].lookAt.vz >> 12);
    func_800D1824(&start, &end, D_800F55A0, D_800F54D0, &result);
    D_800F54D8.lookAt.vx = result.vx << 12;
    D_800F54D8.lookAt.vy = result.vy << 12;
    D_800F54D8.lookAt.vz = result.vz << 12;
    D_800F54D8.roll =
        func_800D18B4(D_800F5520[0].roll, D_800F5520[1].roll, D_800F55A0, D_800F54D0);
    D_800F54D8.farClip = func_800D18B4(
        D_800F5520[0].farClip, D_800F5520[1].farClip, D_800F55A0, D_800F54D0);
    D_800F54D8.nearClip = func_800D18B4(
        D_800F5520[0].nearClip, D_800F5520[1].nearClip, D_800F55A0, D_800F54D0);
}

void func_800D2518(void) { D_800F54D8 = D_800F5520[0]; }

void func_800D2560(void)
{
    int temp_s0 = D_800F55E8 != 0;

    if (D_800F55A0 != 0) {
        switch (D_800F55E8) {
        case 0:
            break;
        case 1:
            func_800D21C0();
            break;
        case 2:
            func_800D236C();
            break;
        case 3:
            func_800D2518();
            break;
        }
        if (D_800F54D0 <= D_800F55A0) {
            ++D_800F54D0;
            if (D_800F54D0 > D_800F55A0) {
                D_800F54D0 = 0;
                D_800F55A0 = 0;
                func_800D1E20(0);
            }
        }
    }
    if (D_800F5518 != 0) {
        updateCameraShake();
    } else {
        D_800F54D8.unk2C = 0;
        D_800F54D8.unk28 = 0;
        D_800F54D8.unk24 = 0;
        D_800F54D8.unk20 = 0;
    }
    if (D_800F5518 != 0 || temp_s0) {
        func_800D1B80(&D_800F54D8);
    }
}

void func_800D268C(void) { D_800F5600 = 0; }

void func_800D2698(int count)
{
    int i;

    if (D_800F5600 != 0) {
        ++D_800F5600;
        return;
    }

    D_800F55FC = vs_main_allocHeapR(sizeof *D_800F55FC * count);
    D_800F55FC[0].previous = NULL;
    D_800F55FC[0].next = &D_800F55FC[1];

    for (i = 1; i < count - 1; ++i) {
        D_800F55FC[i].previous = &D_800F55FC[i - 1];
        D_800F55FC[i].next = &D_800F55FC[i + 1];
    }

    D_800F55F8 = 0;
    D_800F55F0 = count;
    D_800F5600 = 1;
    D_800F55FC[i].previous = &D_800F55FC[i - 1];
    D_800F55FC[i].next = NULL;
    D_800F55F4 = D_800F55FC;
}

void func_800D278C(void)
{
    if (D_800F5600 == 1) {
        if (D_800F55FC != NULL) {
            vs_main_freeHeapR(D_800F55FC);
            D_800F55FC = NULL;
        }
        D_800F5600 = 0;
        return;
    }
    --D_800F5600;
}

func_800D2904_t* func_800D27F0(EffectInstance* arg0)
{
    func_800D2904_t* node = D_800F55F4;

    if (node == NULL) {
        func_800CE644(0x14);
    }

    func_800D6CCC((int*)&node->unk3C);

    node->unk77 = 0xFF;
    node->previous = NULL;
    ++D_800F55F8;
    D_800F55F4 = node->next;
    node->next = arg0->unk18;

    if (arg0->unk18 != NULL) {
        arg0->unk18->previous = node;
    }

    arg0->unk18 = node;
    ++arg0->unk8;

    do {
    } while (0);

    return node;
}

void func_800D2888(func_800D2904_t* arg0, EffectInstance* arg1)
{
    if (arg0->next != NULL) {
        arg0->next->previous = arg0->previous;
    }

    if (arg0->previous != NULL) {
        arg0->previous->next = arg0->next;
    } else {
        arg1->unk18 = arg0->next;
    }

    arg0->next = D_800F55F4;
    D_800F55F4 = arg0;
    --D_800F55F8;
    --arg1->unk8;
}

void func_800D2904(EffectInstance* arg0)
{
    func_800D2904_t* temp_a1;
    func_800D2904_t* var_a0;

    temp_a1 = arg0->unk18;
    var_a0 = temp_a1;

    if (temp_a1 == 0) {
        return;
    }

    while (var_a0->next != 0) {
        var_a0 = var_a0->next;
    }

    var_a0->next = D_800F55F4;
    D_800F55F4 = temp_a1;
    D_800F55F8 -= arg0->unk8;
    arg0->unk8 = 0;
}

static void addVectors(VECTOR* arg0, VECTOR* arg1, VECTOR* arg2)
{
    arg2->vx = arg0->vx + arg1->vx;
    arg2->vy = arg0->vy + arg1->vy;
    arg2->vz = arg0->vz + arg1->vz;
}

void vs_battle_addVecToSvec(VECTOR* arg0, SVECTOR* arg1, VECTOR* arg2)
{
    arg2->vx = arg0->vx + arg1->vx;
    arg2->vy = arg0->vy + arg1->vy;
    arg2->vz = arg0->vz + arg1->vz;
}

void vs_battle_svecToVec(SVECTOR* arg0, VECTOR* arg1)
{
    arg1->vx = arg0->vx;
    arg1->vy = arg0->vy;
    arg1->vz = arg0->vz;
}

void vs_battle_vecToSvec(VECTOR* arg0, SVECTOR* arg1)
{
    arg1->vx = arg0->vx;
    arg1->vy = arg0->vy;
    arg1->vz = arg0->vz;
}

void func_800D2A38(func_800FA098_arg1* arg0, func_800D2904_t* arg1)
{
    if (arg0->flags & 0x40000) {
        ApplyRotMatrix(&arg0->unk2C, &arg0->unk34);
    } else {
        arg0->unk34.vx = arg0->unk2C.vx;
        arg0->unk34.vy = arg0->unk2C.vy;
        arg0->unk34.vz = arg0->unk2C.vz;
    }

    setVector(&arg1->motion.position, arg0->unk98.vx + arg0->unk34.vx * ONE,
        arg0->unk98.vy + arg0->unk34.vy * ONE, arg0->unk98.vz + arg0->unk34.vz * ONE);
}

static inline void sampleSpherePoint(func_800FA098_arg1* scratch)
{
    int angle = rand();

    scratch->unk170 = rsin(angle);
    scratch->unk178 = rcos(angle);
    angle = rand();
    scratch->unk174 = rsin(angle);
    scratch->unk17C = rcos(angle);

    switch (scratch->flags & 0x1800) {
    case 0:
        setVector(&scratch->unk2C,
            vs_battle_randUniformInt(scratch->unkA8.vx, scratch->unkD8.vx),
            vs_battle_randUniformInt(scratch->unkA8.vy, scratch->unkD8.vy),
            vs_battle_randUniformInt(scratch->unkA8.vz, scratch->unkD8.vz));
        break;

    case 0x800:
    case 0x1000:
        vs_battle_vecToSvec(&scratch->unkA8, &scratch->unk2C);
        break;

    default:
        return;
    }

    setVector(&scratch->unk2C,
        (((scratch->unk2C.vx * scratch->unk178) >> 12) * scratch->unk17C) >> 12,
        (((scratch->unk2C.vy * scratch->unk178) >> 12) * scratch->unk174) >> 12,
        (scratch->unk2C.vz * scratch->unk170) >> 12);
}

#define RAND_UNIFORM_32(a, b)                                                            \
    ((a) == (b) ? (a)                                                                    \
                : ((b) < (a) ? (rand() + (rand() << 16)) % ((a) - (b) + 1) + (b)         \
                             : (rand() + (rand() << 16)) % ((b) - (a) + 1) + (a)))

static inline void sampleConePoint(func_800FA098_arg1* scratch)
{
    int angle = rand();

    scratch->unk170 = rsin(angle);
    scratch->unk178 = rcos(angle);

    switch (scratch->flags & 0x1800) {
    case 0:
        scratch->unk2C.vx =
            vs_battle_randUniformInt(scratch->unkA8.vx, scratch->unkD8.vx);
        scratch->unk2C.vz =
            vs_battle_randUniformInt(scratch->unkA8.vz, scratch->unkD8.vz);
        break;

    case 0x800:
    case 0x1000:
        scratch->unk2C.vx = scratch->unkA8.vx;
        scratch->unk2C.vz = scratch->unkA8.vz;
        break;

    default:
        return;
    }

    scratch->unk2C.vy =
        SquareRoot0(RAND_UNIFORM_32(scratch->unkA8.vy * scratch->unkA8.vy, 0));
    scratch->unk2C.vx =
        (((scratch->unk2C.vx * scratch->unk178) >> 12) * scratch->unk2C.vy)
        / scratch->unkA8.vy;
    scratch->unk2C.vz =
        (((scratch->unk2C.vz * scratch->unk170) >> 12) * scratch->unk2C.vy)
        / scratch->unkA8.vy;
}

static inline void sampleRadialPoint(func_800FA098_arg1* scratch, int randomY)
{
    int angle = rand();

    scratch->unk170 = rsin(angle);
    scratch->unk178 = rcos(angle);

    switch (scratch->flags & 0x1800) {
    case 0:
        scratch->unk2C.vx =
            SquareRoot0(RAND_UNIFORM_32(scratch->unkA8.vx * scratch->unkA8.vx,
                scratch->unkD8.vx * scratch->unkD8.vx));
        scratch->unk2C.vz =
            SquareRoot0(RAND_UNIFORM_32(scratch->unkA8.vz * scratch->unkA8.vz,
                scratch->unkD8.vz * scratch->unkD8.vz));
        break;

    case 0x800:
    case 0x1000:
        scratch->unk2C.vx = scratch->unkA8.vx;
        scratch->unk2C.vz = scratch->unkA8.vz;
        break;

    default:
        return;
    }

    setVector(&scratch->unk2C, (scratch->unk2C.vx * scratch->unk178) >> 12,
        (randomY != 0) ? vs_battle_randUniformInt(scratch->unkA8.vy, 0) : 0,
        (scratch->unk2C.vz * scratch->unk170) >> 12);
}

#undef RAND_UNIFORM_32

void spawnParticles(EffectInstance* instance, int particleIndex, int scale, int depthMode,
    func_800D2904_t* parent)
{
    UNUSED int _[4];
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    EffectDefinition* effect = &D_800F569C->effectDefinitions->definitions[particleIndex];
    func_800D2904_t* firstNode;
    func_800D2904_t* node;
    MATRIX* world;
    int count;
    int i;
    int curve;
    int angle;
    int sign;
    int step;
    int startX;
    int startZ;
    int frame;

    scratch->flags = effect->flags;
    scratch->unk28 = scratch->flags;
    scratch->unk168 = effect->anchorLocator;
    scratch->unk16C = effect->targetLocator;

    if (scale != 0) {
        scratch->unk180 = scale;
    } else if (effect->style != 0) {
        scratch->unk180 = effect->style;
    } else if (parent != NULL) {
        scratch->unk180 = parent->scale;
    } else {
        scratch->unk180 = 4;
    }

    if ((parent != NULL) && (depthMode == 0)) {
        int mode = parent->depthMode;

        depthMode = mode;
    }

    curve = effect->intervalCurve;
    frame = instance->unk14_16;

    if (frame % func_800CFE1C(effect->interval, D_800F5330[curve]) != 0) {
        return;
    }

    gte_zrtr();
    world = &instance->unk1C[scratch->unk168].world;
    curve = effect->countCurve;
    count = func_800CFE1C(effect->count, D_800F5330[curve]);

    if (count + D_800F55F8 >= D_800F55F0) {
        count = D_800F55F0 - D_800F55F8;
    }

    for (i = 0; i < count; ++i) {
        node = func_800D27F0(instance);
        node->unk6A[0] = scratch->unk168;
        node->unk6A[1] = scratch->unk16C;
        initTextureScript(&node->unk3C, effect->textureAnimation, effect->textureScript);
    }

    curve = effect->centerCurve;
    vs_battle_lerpVector(effect->center, D_800F5330[curve], &scratch->unk98);
    firstNode = node;

    switch (scratch->flags & 7) {
    case 0:
        break;

    case 1:
        vs_battle_addVecToSvec(&scratch->unk98, &D_800F5230.position, &scratch->unk98);
        break;

    case 2:
        applyVector(&scratch->unk98, world->t[0], world->t[1], world->t[2], +=);
        break;

    case 4:
        if (parent != NULL) {
            applyVector(&scratch->unk98, parent->motion.position.vx >> 12,
                parent->motion.position.vy >> 12, parent->motion.position.vz >> 12, +=);
        }
        break;
    }

    applyVector(&scratch->unk98, ONE, ONE, ONE, *=);

    curve = effect->extentCurve;
    vs_battle_lerpVector(effect->extent, D_800F5330[curve], &scratch->unkA8);
    curve = effect->radiusCurve;
    curve = func_800CFE1C(effect->radius, D_800F5330[curve]);
    node = firstNode;
    SetRotMatrix(world);
    gte_zrtr();

    switch (scratch->flags & 0x38) {
    case 0:
        setVector(&scratch->unkD8, (scratch->unkA8.vx * curve) >> 12,
            (scratch->unkA8.vy * curve) >> 12, (scratch->unkA8.vz * curve) >> 12);

        for (i = 0; i < count; ++i) {
            sampleSpherePoint(scratch);
            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;

    case 8:
        setVector(&scratch->unkD8, (scratch->unkA8.vx * curve) >> 12,
            (scratch->unkA8.vy * curve) >> 12, (scratch->unkA8.vz * curve) >> 12);

        for (i = 0; i < count; ++i) {
            switch (scratch->flags & 0x1800) {
            case 0:
                sign = rand();
                setVector(&scratch->unk2C,
                    (sign & 1)
                        ? vs_battle_randUniformInt(scratch->unkA8.vx, scratch->unkD8.vx)
                        : vs_battle_randUniformInt(
                              -scratch->unkA8.vx, -scratch->unkD8.vx),
                    (sign & 2)
                        ? vs_battle_randUniformInt(scratch->unkA8.vy, scratch->unkD8.vy)
                        : vs_battle_randUniformInt(
                              -scratch->unkA8.vy, -scratch->unkD8.vy),
                    (sign & 4)
                        ? vs_battle_randUniformInt(scratch->unkA8.vz, scratch->unkD8.vz)
                        : vs_battle_randUniformInt(
                              -scratch->unkA8.vz, -scratch->unkD8.vz));
                break;

            case 0x800:
                switch (rand() % 6) {
                case 0:
                    scratch->unk2C.vx = scratch->unkA8.vx;
                    goto randomYZ;

                case 1:
                    scratch->unk2C.vx = -scratch->unkA8.vx;
                randomYZ:
                    scratch->unk2C.vy =
                        vs_battle_randUniformInt(scratch->unkA8.vy, -scratch->unkA8.vy);
                    scratch->unk2C.vz =
                        vs_battle_randUniformInt(scratch->unkA8.vz, -scratch->unkA8.vz);
                    break;

                case 2:
                    scratch->unk2C.vy = scratch->unkA8.vy;
                    goto randomXZ;

                case 3:
                    scratch->unk2C.vy = -scratch->unkA8.vy;
                randomXZ:
                    scratch->unk2C.vx =
                        vs_battle_randUniformInt(scratch->unkA8.vx, -scratch->unkA8.vx);
                    scratch->unk2C.vz =
                        vs_battle_randUniformInt(scratch->unkA8.vz, -scratch->unkA8.vz);
                    break;

                case 4:
                    scratch->unk2C.vz = scratch->unkA8.vz;
                    goto randomXY;

                case 5:
                    scratch->unk2C.vz = -scratch->unkA8.vz;
                randomXY:
                    scratch->unk2C.vx =
                        vs_battle_randUniformInt(scratch->unkA8.vx, -scratch->unkA8.vx);
                    scratch->unk2C.vy =
                        vs_battle_randUniformInt(scratch->unkA8.vy, -scratch->unkA8.vy);
                    break;
                }
                break;

            case 0x1000:
                D_800EC328 = (D_800EC328 + 1) & 7;
                setVector(&scratch->unk2C,
                    (D_800EC328 & 1) ? scratch->unkA8.vx : -scratch->unkA8.vx,
                    (D_800EC328 & 2) ? scratch->unkA8.vy : -scratch->unkA8.vy,
                    (D_800EC328 & 4) ? scratch->unkA8.vz : -scratch->unkA8.vz);
                break;
            }

            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;

    case 16:
        setVector(&scratch->unkD8, (scratch->unkA8.vx * curve) >> 12, scratch->unkA8.vy,
            (scratch->unkA8.vz * curve) >> 12);

        for (i = 0; i < count; ++i) {
            sampleConePoint(scratch);
            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;

    case 24:
        scratch->unkD8.vx = (scratch->unkA8.vx * curve) >> 12;
        scratch->unkD8.vz = (scratch->unkA8.vz * curve) >> 12;

        for (i = 0; i < count; ++i) {
            sampleRadialPoint(scratch, 1);
            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;

    case 32:
        scratch->unkD8.vx = (scratch->unkA8.vx * curve) >> 12;
        scratch->unkD8.vz = (scratch->unkA8.vz * curve) >> 12;

        for (i = 0; i < count; ++i) {
            sampleRadialPoint(scratch, 0);
            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;

    case 40:
        scratch->unk184 = 4;
        scratch->unk188 = 4;
        goto polygon;

    case 48:
        scratch->unk184 = effect->extra.polygon.sides;

        if (scratch->unk184 == 0) {
            scratch->unk184 = 1;
        }

        scratch->unk188 = effect->extra.polygon.cycle;

        if (scratch->unk188 == 0) {
            scratch->unk188 = scratch->unk184;
        }

    polygon:
        step = ONE / scratch->unk184;

        if ((scratch->flags & 0x1800) != 0x1000) {
            D_800EC328 %= scratch->unk188;
            angle = D_800EC328 * step + ONE / 8;
            startX = (rcos(angle) * scratch->unkA8.vx) >> 12;
            startZ = (rsin(angle) * scratch->unkA8.vz) >> 12;
        }

        for (i = 0; i < count; ++i) {
            int vertexX;
            int vertexZ;

            D_800EC328 = (D_800EC328 + 1) % scratch->unk188;
            angle = D_800EC328 * step + ONE / 8;
            vertexX = (rcos(angle) * scratch->unkA8.vx) >> 12;
            vertexZ = (rsin(angle) * scratch->unkA8.vz) >> 12;

            if ((scratch->flags & 0x1800) == 0x1000) {
                scratch->unk2C.vx = vertexX;
                scratch->unk2C.vz = vertexZ;
            } else {
                int blend = rand() >> 3;

                scratch->unk2C.vx = (((vertexX - startX) * blend) >> 12) + startX;
                scratch->unk2C.vz = (((vertexZ - startZ) * blend) >> 12) + startZ;
                startX = vertexX;
                startZ = vertexZ;

                if ((scratch->flags & 0x1800) != 0x800) {
                    blend = SquareRoot12(((rand() * (4500 - curve)) >> 15) + curve);

                    if (blend > ONE) {
                        blend = ONE;
                    }

                    scratch->unk2C.vx = (scratch->unk2C.vx * blend) >> 12;
                    scratch->unk2C.vz = (scratch->unk2C.vz * blend) >> 12;
                }
            }

            scratch->unk2C.vy = 0;
            func_800D2A38(scratch, node);
            node = node->next;
        }
        break;
    }

    curve = effect->speedCurve;
    vs_battle_lerp2DVector(effect->speed, D_800F5330[curve], scratch->unk118);
    scratch->unk118[0] *= 32;
    scratch->unk118[1] *= 32;
    curve = effect->directionSpreadCurve;
    vs_battle_lerpVector(effect->directionSpread, D_800F5330[curve], &scratch->unkC8);
    curve = effect->directionCurve;
    vs_battle_lerpVector(effect->direction, D_800F5330[curve], &scratch->unkE8);
    node = firstNode;

    switch (scratch->flags & 0xE000) {
    case 0x4000:
    case 0x6000:
        if ((scratch->flags & 0xE000) == 0x4000) {
            if (instance->unkD1C.unkC.type == 4) {
                func_800A1AF8(instance->unkD1C.unkC.value.actor.actor,
                    instance->unkD1C.unkC.value.actor.part, &scratch->unk2C, 0);
            } else {
                scratch->unk2C = instance->unkD1C.unkC.value.position;
            }
        } else if (instance->unkD1C.unk24.type == 4) {
            func_800A1AF8(instance->unkD1C.unk24.value.actor.actor,
                instance->unkD1C.unk24.value.actor.part, &scratch->unk2C, 0);
        } else {
            scratch->unk2C = instance->unkD1C.unk24.value.position;
        }

        vs_battle_svecToVec(&scratch->unk2C, &scratch->unk34);
        setVector(&scratch->unk44, scratch->unk98.vx >> 12, scratch->unk98.vy >> 12,
            scratch->unk98.vz >> 12);
        vs_battle_lookAt(&scratch->unk44, &scratch->unk34, &scratch->unk64);
        world = &scratch->unk64;
        /* fallthrough */

    case 0:
        for (i = 0; i < count; ++i) {
            setVector(&scratch->unk2C,
                scratch->unkE8.vx
                    + vs_battle_randUniformInt(scratch->unkC8.vx, -scratch->unkC8.vx),
                scratch->unkE8.vy
                    + vs_battle_randUniformInt(scratch->unkC8.vy, -scratch->unkC8.vy),
                scratch->unkE8.vz
                    + vs_battle_randUniformInt(scratch->unkC8.vz, -scratch->unkC8.vz));
            RotMatrix_gte(&scratch->unk2C, &scratch->unk0);
            gte_SetRotMatrix(&scratch->unk0);
            *(int*)&scratch->unk2C.vx = 0;
            scratch->unk2C.vz = ONE;
            RotTrans(&scratch->unk2C, &scratch->unkB8, &scratch->unkB8.pad);

            if (scratch->flags & 0x40000) {
                vs_battle_vecToSvec(&scratch->unkB8, &scratch->unk2C);
                gte_SetRotMatrix(world);
                ApplyRotMatrix(&scratch->unk2C, &scratch->unkB8);
            }

            scratch->unk120 =
                vs_battle_randUniformInt(scratch->unk118[0], scratch->unk118[1]);
            setVector(&node->motion.velocity, (scratch->unkB8.vx * scratch->unk120) >> 12,
                (scratch->unkB8.vy * scratch->unk120) >> 12,
                (scratch->unkB8.vz * scratch->unk120) >> 12);
            node = node->next;
        }
        break;

    case 0x8000:
        for (i = 0; i < count; ++i) {
            setVector(&scratch->unk2C,
                scratch->unkE8.vx
                    + vs_battle_randUniformInt(scratch->unkC8.vx, -scratch->unkC8.vx),
                scratch->unkE8.vy
                    + vs_battle_randUniformInt(scratch->unkC8.vy, -scratch->unkC8.vy),
                scratch->unkE8.vz
                    + vs_battle_randUniformInt(scratch->unkC8.vz, -scratch->unkC8.vz));
            RotMatrix_gte(&scratch->unk2C, &scratch->unk0);
            gte_SetRotMatrix(&scratch->unk0);
            *(int*)&scratch->unk2C.vx = 0;
            scratch->unk2C.vz = ONE;
            RotTrans(&scratch->unk2C, &scratch->unkB8, &scratch->unkB8.pad);
            gte_SetRotMatrix(world);
            vs_battle_vecToSvec(&scratch->unkB8, &scratch->unk2C);
            RotTrans(&scratch->unk2C, &scratch->unkB8, &scratch->unkB8.pad);
            scratch->unk120 =
                vs_battle_randUniformInt(scratch->unk118[0], scratch->unk118[1]);
            setVector(&node->motion.velocity, (scratch->unkB8.vx * scratch->unk120) >> 12,
                (scratch->unkB8.vy * scratch->unk120) >> 12,
                (scratch->unkB8.vz * scratch->unk120) >> 12);
            node = node->next;
        }
        break;

    case 0x2000:
        for (i = 0; i < count; ++i) {
            setVector(&scratch->unkB8,
                (scratch->unk98.vx - node->motion.position.vx) >> 12,
                (scratch->unk98.vy - node->motion.position.vy) >> 12,
                (scratch->unk98.vz - node->motion.position.vz) >> 12);
            scratch->unk120 =
                vs_battle_randUniformInt(scratch->unk118[0], scratch->unk118[1]);

            if ((scratch->unkB8.vx != 0) || (scratch->unkB8.vy != 0)
                || (scratch->unkB8.vz != 0)) {
                VectorNormal(&scratch->unkB8, &scratch->unkB8);
                setVector(&node->motion.velocity,
                    (scratch->unkB8.vx * scratch->unk120) >> 12,
                    (scratch->unkB8.vy * scratch->unk120) >> 12,
                    (scratch->unkB8.vz * scratch->unk120) >> 12);
            } else {
                node->motion.velocity.vy = scratch->unk120;
                node->motion.velocity.vz = 0;
                node->motion.velocity.vx = 0;
            }

            node = node->next;
        }
        break;
    }

    curve = effect->forceCurve;
    vs_battle_lerpSvector(effect->forceMin, D_800F5330[curve], &scratch->unkF8);
    vs_battle_lerpSvector(effect->forceMax, D_800F5330[curve], &scratch->unk100);
    curve = effect->forceRateCurve;
    vs_battle_lerpSvector(effect->forceRateMin, D_800F5330[curve], &scratch->unk108);
    vs_battle_lerpSvector(effect->forceRateMax, D_800F5330[curve], &scratch->unk110);
    node = firstNode;

    for (i = 0; i < count; ++i) {
        setVector(&node->motion.force,
            vs_battle_randUniformInt(scratch->unkF8.vx, scratch->unk100.vx),
            vs_battle_randUniformInt(scratch->unkF8.vy, scratch->unk100.vy),
            vs_battle_randUniformInt(scratch->unkF8.vz, scratch->unk100.vz));
        setVector(&node->motion.forceRate,
            vs_battle_randUniformInt(scratch->unk108.vx, scratch->unk110.vx),
            vs_battle_randUniformInt(scratch->unk108.vy, scratch->unk110.vy),
            vs_battle_randUniformInt(scratch->unk108.vz, scratch->unk110.vz));
        node = node->next;
    }

    curve = effect->massCurve;
    vs_battle_lerp2DVector(effect->mass, D_800F5330[curve], scratch->unk124);
    curve = effect->gravityCurve;
    vs_battle_lerp2DVector(effect->gravity, D_800F5330[curve], scratch->unk12C);
    curve = effect->lifetimeCurve;
    vs_battle_lerp2DVector(effect->lifetime, D_800F5330[curve], scratch->unk134);
    node = firstNode;

    for (i = 0; i < count; ++i) {
        node->motion.mass =
            vs_battle_randUniformInt(scratch->unk124[0], scratch->unk124[1]);
        node->motion.gravityScale =
            vs_battle_randUniformInt(scratch->unk12C[0], scratch->unk12C[1]);
        node->lifetime = vs_battle_randUniformInt(scratch->unk134[0], scratch->unk134[1]);
        node = node->next;
    }

    curve = effect->targetCurve;
    vs_battle_lerpSvector(effect->target, D_800F5330[curve], &scratch->unk13C);
    curve = effect->targetSpreadCurve;
    vs_battle_lerpSvector(effect->targetSpread, D_800F5330[curve], &scratch->unk144);
    node = firstNode;

    switch (scratch->flags & 0x1C0) {
    case 0:
    case 0x40:
        for (i = 0; i < count; ++i) {
            node->unk62[0] = scratch->unk13C.vx;
            node->unk62[1] = scratch->unk13C.vy;
            node->unk62[2] = scratch->unk13C.vz;
            node = node->next;
        }
        break;

    case 0xC0:
        for (i = 0; i < count; ++i) {
            node->unk62[0] =
                instance->unk1C[scratch->unk16C].world.t[0] + scratch->unk13C.vx
                + vs_battle_randUniformInt(scratch->unk144.vx, -scratch->unk144.vy);
            node->unk62[1] =
                instance->unk1C[scratch->unk16C].world.t[1] + scratch->unk13C.vy
                + vs_battle_randUniformInt(scratch->unk144.vy, -scratch->unk144.vy);
            node->unk62[2] =
                instance->unk1C[scratch->unk16C].world.t[2] + scratch->unk13C.vz
                + vs_battle_randUniformInt(scratch->unk144.vz, -scratch->unk144.vz);
            node = node->next;
        }
        break;

    case 0x80:
    case 0x140:
        for (i = 0; i < count; ++i) {
            node->unk62[2] = 0;
            node->unk62[1] = 0;
            node->unk62[0] = 0;
            node = node->next;
        }
        break;
    }

    curve = effect->homingCurve;
    vs_battle_lerp2DVector(effect->homing, D_800F5330[curve], scratch->unk14C);
    node = firstNode;
    memcpy(scratch->unk154, &effect->rCurve, sizeof scratch->unk154);
    scratch->unk154[3] = node->unk77;

    for (i = 0; i < count; ++i) {
        node->flags = scratch->flags;
        node->unk70 = vs_battle_randUniformInt(scratch->unk14C[0], scratch->unk14C[1]);
        *(int*)node->unk74 = *(int*)scratch->unk154;
        memcpy(&node->endEvent, &effect->endEffect, sizeof(u_short));
        node->scale = scratch->unk180;
        node->depthMode = depthMode;
        node = node->next;
    }
}

void func_800D46DC(int arg0, EffectInstance* arg1)
{
    if (arg0) {
        arg1->unkA = func_800D5198(arg1);
    } else {
        arg1->unkA += 2;
    }
}

int func_800D4720(EffectInstance* arg0)
{
    arg0->unkA = func_800D5198(arg0);
    return 0;
}

int func_800D474C(EffectInstance* arg0)
{
    arg0->unkA = func_800D5198(arg0);
    return 1;
}

int func_800D4778(EffectInstance* arg0)
{
    D_800F53B8_t2 sp10;

    sp10.unk14 = arg0->unkC;
    sp10.unk18 = func_800D5198(arg0);
    sp10.unk0 = &arg0->unkD1C.unk0;
    func_800CE83C(&sp10);
    return 1;
}

int func_800D47C0(UNUSED EffectInstance* arg0) { return 2; }

int func_800D47C8(EffectInstance* arg0)
{
    D_800F5610 = func_800D5170(arg0);
    return 1;
}

int func_800D47F4(EffectInstance* arg0)
{
    int temp_s0;
    int temp_s2;

    temp_s2 = func_800D5170(arg0);
    temp_s0 = func_800D5198(arg0);
    temp_s0 = temp_s0 + (func_800D5198(arg0) << 0x10);

    if (arg0->unkD1C.unk3C != 0) {
        temp_s0 = arg0->unkD1C.unk3C;
    }

    func_800CF694(arg0, D_800EC324[temp_s2], temp_s0);
    return 1;
}

int func_800D487C(EffectInstance* arg0)
{
    func_800D46DC(arg0->unkD1C.unk34 == 0, arg0);
    return 1;
}

int func_800D48A4(EffectInstance* arg0)
{
    func_800D55A4(arg0, func_800D5170(arg0) & 0xFF, 0);
    arg0->unkA = 0xB7;
    return 1;
}

int func_800D48E4(EffectInstance* arg0)
{
    func_800D46DC(D_800F522C == 0, arg0);
    return 1;
}

int func_800D4910(EffectInstance* arg0)
{
    func_800D4910_t* var_s0 = arg0->unkD1C.unk34;

    while (var_s0 != 0) {
        func_800D4910_t* s1 = var_s0->next;
        if (var_s0->renderer(var_s0, 2, 0) == 0) {
            func_800CF70C(arg0, var_s0);
        }
        var_s0 = s1;
    }
    return 1;
}

int func_800D4984(EffectInstance* arg0)
{
    func_800D0D08(arg0);
    return 1;
}

int func_800D49A4(EffectInstance* arg0)
{
    int i;

    if (((u_short)(arg0->unkD1C.unk38 - 6) < 16) || (arg0->unkD1C.unk38 == 0x21)
        || (arg0->unkD1C.unk38 == 0x24)) {
        for (i = 0; i < D_800F569C->effectSettings->locatorCount; ++i) {
            arg0->unk1C[i].position.vy = -128;
        }
    } else if ((arg0->unkD1C.unk38 == 0x38) && (arg0->unk10[3] == 0x2B)) {
        for (i = 0; i < D_800F569C->effectSettings->locatorCount; ++i) {
            arg0->unk1C[i].position.vy = 128;
        }
    }
    return 1;
}

int func_800D4A94(EffectInstance* arg0)
{
    func_800CFEF0(arg0);
    return 1;
}

int func_800D4AB4(EffectInstance* arg0)
{
    if (D_800F522C < 4) {
        arg0->unk10[3] = D_800EC32C[D_800F522C];
    }
    return 1;
}

int func_800D4AEC(EffectInstance* arg0)
{
    arg0->unk10[func_800D5170(arg0)] = func_800D5198(arg0);
    return 1;
}

int func_800D4B34(EffectInstance* arg0)
{
    func_800D46DC(arg0->unk10[func_800D5170(arg0)] == (func_800D5198(arg0)), arg0);
    return 1;
}

int func_800D4B90(EffectInstance* arg0)
{
    func_800D46DC(arg0->unk8 == func_800D5170(arg0), arg0);
    return 1;
}

int func_800D4BD0(EffectInstance* arg0)
{
    spawnParticles(arg0, arg0->unk10[func_800D5170(arg0)], 0, 0, NULL);
    return 1;
}

int func_800D4C18(EffectInstance* arg0)
{
    func_800D2904_t* next = arg0->unk18;
    func_800D2904_t* node;

    func_800D52A4(next);
    func_800D6E24(arg0->unk18, VS_SCRATCH_AT(void*, 0x15C));

    for (node = next; next != NULL; node = next) {
        next = node->next;
        ++node->unk77;

        if (node->tickEvent != 0) {
            spawnParticles(arg0, node->tickEvent - 1, 0, 0, node);
        }

        if (node->lifetime == -1) {
            if (node->unk3C.duration == 0) {
                if (node->endEvent != 0) {
                    spawnParticles(arg0, node->endEvent - 1, 0, 0, node);
                }

                func_800D2888(node, arg0);
            }
        } else if (--node->lifetime == 0) {
            if (node->endEvent != 0) {
                spawnParticles(arg0, node->endEvent - 1, 0, 0, node);
            }

            func_800D2888(node, arg0);
        }
    }

    return 1;
}

int func_800D4D44(UNUSED EffectInstance* arg0)
{
    func_800D78F0();
    return 1;
}

int func_800D4D64(EffectInstance* arg0)
{
    if (arg0->unkD1C.unk0.type == 4) {
        func_8006CDB8(arg0->unkD1C.unk0.value.actor.actor);
    }
    return 1;
}

int func_800D4D98(UNUSED EffectInstance* arg0)
{
    D_800F522C = 0;
    return 1;
}

int func_800D4DA8(UNUSED EffectInstance* arg0) { return 1; }

int func_800D4DB0(EffectInstance* arg0)
{
    u_char index = arg0->unk10[func_800D5170(arg0)];

    if (arg0->previous == NULL && index < 4) {
        int id = D_800F569C->effectSettings->timelineIds[index];
        if (id != 0 && D_800F569C->block3Data != NULL
            && id < D_800F569C->block3Data->count) {
            index = id - 1;
        }
    }
    func_800D55A4(arg0, index, 0);
    return 1;
}

int func_800D4E5C(EffectInstance* arg0)
{
    func_800D6AEC(arg0, func_800D5198(arg0));
    return 1;
}

int func_800D4E90(EffectInstance* arg0)
{
    func_800D46DC(arg0->unkD1C.unk30->unk4 == 0, arg0);
    return 1;
}

int func_800D4EC0(EffectInstance* arg0)
{
    if (arg0->unkD1C.unk30 != NULL) {
        vs_main_freeHeapR(arg0->unkD1C.unk30);
        arg0->unkD1C.unk30 = NULL;
    }
    return 1;
}

int func_800D4F00(EffectInstance* arg0)
{
    u_char first = func_800D5170(arg0);
    u_char second = func_800D5170(arg0);
    u_char third = func_800D5170(arg0);
    EffectDefinition* dst = &D_800F569C->effectDefinitions->definitions[first & 0x3F];

    dst->rCurve = (first >> 6) + ((second & 0xF) << 2);
    dst->gCurve = (second >> 4) + ((third & 3) << 4);
    dst->bCurve = third >> 2;
    return 1;
}

int func_800D4FB4(EffectInstance* arg0)
{
    int i;

    for (i = 0; i < 2; ++i) {
        EffectDefinition* dst = &D_800F569C->effectDefinitions->definitions[i];
        dst->rCurve = D_800EC330[arg0->unkD1C.unk18.unk2][i][0];
        dst->gCurve = D_800EC330[arg0->unkD1C.unk18.unk2][i][1];
        dst->bCurve = D_800EC330[arg0->unkD1C.unk18.unk2][i][2];
    }

    return 1;
}

int func_800D5048(EffectInstance* arg0)
{
    if (arg0->previous != 0) {
        --arg0->previous->unk14_11;
    }
    return 1;
}

int func_800D5088(EffectInstance* arg0);
int func_800D5088(EffectInstance* arg0)
{
    int i;

    for (i = 0; i < 5; i++) {
        EffectDefinition* dst =
            &D_800F569C->effectDefinitions
                 ->definitions[D_800EC368[arg0->unkD1C.unk18.unk2][i][3]];
        dst->rCurve = D_800EC368[arg0->unkD1C.unk18.unk2][i][0];
        dst->gCurve = D_800EC368[arg0->unkD1C.unk18.unk2][i][1];
        dst->bCurve = D_800EC368[arg0->unkD1C.unk18.unk2][i][2];
    }
    return 1;
}

int func_800D5150(UNUSED EffectInstance* arg0) { return func_800CE644(0x1E); }

u_char func_800D5170(EffectInstance* arg0) { return arg0->unkC[arg0->unkA++]; }

u_short func_800D5198(EffectInstance* arg0)
{
    u_char lo = func_800D5170(arg0);
    u_char hi = func_800D5170(arg0);
    return lo | (hi << 8);
}

int func_800D51D8(EffectInstance* arg0)
{
    int miscIndex;

    do {
        miscIndex = D_800EC3F4[func_800D5170(arg0)](arg0);
        if (miscIndex == 2) {
            return 0;
        }
    } while (miscIndex == 1);
    return 1;
}

void func_800D5260(VECTOR* arg0) { D_800F5620 = *arg0; }

void func_800D5294(int* arg0) { D_800F5618 = *arg0; }

void func_800D52A4(func_800D2904_t* node)
{
    VECTOR direction;
    int drag = D_800F5618;
    int gravityX = D_800F5620.vx;
    int gravityY = D_800F5620.vy;
    int gravityZ = D_800F5620.vz;

    for (; node != NULL; node = node->next) {
        func_800D52A4_t* motion = &node->motion;
        int scale = motion->mass - drag;

        motion->velocity.vx =
            (motion->velocity.vx * scale + motion->force.vx * ONE) / motion->mass
            + ((gravityX * motion->gravityScale) >> 12);
        motion->position.vx += motion->velocity.vx;
        motion->velocity.vy =
            (motion->velocity.vy * scale + motion->force.vy * ONE) / motion->mass
            + ((gravityY * motion->gravityScale) >> 12);
        motion->position.vy += motion->velocity.vy;
        motion->velocity.vz =
            (motion->velocity.vz * scale + motion->force.vz * ONE) / motion->mass
            + ((gravityZ * motion->gravityScale) >> 12);
        motion->position.vz += motion->velocity.vz;
        scale = node->unk70;

        if (scale != 0) {
            setVector(&direction, node->unk62[0] - (motion->position.vx >> 12),
                node->unk62[1] - (motion->position.vy >> 12),
                node->unk62[2] - (motion->position.vz >> 12));

            if (direction.vx != 0 || direction.vy != 0 || direction.vz != 0) {
                VectorNormal(&direction, &direction);
                setVector(&direction, (direction.vx * scale) >> 12,
                    (direction.vy * scale) >> 12, (direction.vz * scale) >> 12);
            }

            applyVector(&motion->force, motion->forceRate.vx + direction.vx,
                motion->forceRate.vy + direction.vy, motion->forceRate.vz + direction.vz,
                +=);
        } else {
            addVector(&motion->force, &motion->forceRate);
        }
    }
}

void* getPFileBlock3section(PFileBlock3* arg0, int arg1)
{
    return (char*)arg0 + arg0->offsets[arg1];
}

void* func_800D5564(PFileBlock3* arg0, int arg1, int arg2)
{
    func_800D55A4_t* entry = getPFileBlock3section(arg0, arg1);
    return (char*)arg0 + entry->unk4[arg2].unk2;
}

void func_800D55A4(EffectInstance* arg0, int arg1, int arg2)
{
    func_800D55A4_t* entry = getPFileBlock3section(D_800F569C->block3Data, arg1);
    D_800F53B8_t4* p;
    int count = 0;
    int i;

    if (arg0->unkD1C.unk30 != NULL) {
        vs_main_freeHeapR(arg0->unkD1C.unk30);
    }

    arg0->unkD1C.unk30 = vs_main_allocHeapR(entry->count * 16 + 8);
    p = arg0->unkD1C.unk30;
    p->unk0 = entry->count;
    p->unk2 = 0;
    p->unk4 = 0;

    for (i = 0; i < p->unk0; ++i) {
        p->unk8[i].unk0 = func_800D5564(D_800F569C->block3Data, arg1, i);
        p->unk8[i].unk4 = entry->unk4[i].unk0;

        if (p->unk8[i].unk4.unk0_0 == 3) {
            ++count;
        }

        p->unk8[i].unk6 = -1;
        *(int*)&p->unk8[i].unk8 = 0;
        p->unk8[i].unkC = 0;
        func_800D5780(&p->unk8[i]);
        p->unk4 |= 1 << i;
    }

    p->unk1 = count ? 2 : 0;
}

void func_800D5700(func_800D5780_t* arg0)
{
    PFileParticleEvent* base = (PFileParticleEvent*)arg0->unk0;
    arg0->unkC = base[arg0->unk6].particleIndex;
    arg0->unkA = base[arg0->unk6].duration;
}

void initCameraShakeTrack(func_800D5780_t* arg0)
{
    arg0->unkA = getPatternDuration(
        (((PFileCameraShakeParams*)&arg0->unk0[arg0->unk6 * 2 + 1])->pattern));
}

int func_800D5780(func_800D5780_t* arg0)
{
    if (arg0->unk6 + 1 >= arg0->unk4.unk0_8) {
        return 0;
    }
    arg0->unk6++;
    switch (arg0->unk4.unk0_0) {
    case 1:
        func_800D5700(arg0);
        break;
    case 0xD:
        initCameraShakeTrack(arg0);
        break;
    }
    return 1;
}

int updateParticleTrack(EffectInstance* arg0, func_800D5780_t* arg1)
{
    PFileParticleEvent* e = (PFileParticleEvent*)arg1->unk0;
    int ret = 1;
    int key = e[arg1->unk6].frame;
    int cur = arg0->unkD1C.unk30->unk2;

    if (cur < key) {
        return ret;
    }
    func_800D1104(arg1->unk8);
    spawnParticles(arg0, e[arg1->unk6].particleIndex, e[arg1->unk6].scale,
        e[arg1->unk6].depthMode, NULL);
    ++arg1->unk8;
    if (!(arg0->unkD1C.unk30->unk1 & 1)) {
        --arg1->unkA;
    }
    if (arg1->unkA == 0) {
        ret = func_800D5780(arg1);
        arg1->unk8 = 0;
    }
    return ret;
}

int updateSfxTrack(EffectInstance* instance, func_800D5780_t* track)
{
    SVECTOR position;
    u_long* events = track->unk0;
    u_long event = events[track->unk6];

    if ((event & 0x1FF) != instance->unkD1C.unk30->unk2) {
        return 1;
    }

    if (((event >> 18) & 3) == 2) {
        if (D_800F569C->sampleStreamSlot != 0) {
            vs_main_startSampleStreamDefault(D_800F569C->sampleStreamSlot);
        }
    } else {
        int group = ((event >> 18) & 3) == 0 ? 0x7E : 0xF00000;

        if (((event >> 20) & 3) == 0) {
            vs_main_playSfxDefault(group, (event >> 9) & 0x1FF);
        } else {
            setVector(&position,
                instance->unk1C[(events[track->unk6] >> 22) & 63].world.t[0],
                instance->unk1C[(events[track->unk6] >> 22) & 63].world.t[1],
                instance->unk1C[(events[track->unk6] >> 22) & 63].world.t[2]);
            vs_main_panSfx(group, (events[track->unk6] >> 9) & 0x1FF, &position);
        }
    }

    return func_800D5780(track);
}

int updateImpactTrack(EffectInstance* instance, ImpactTrackState* track, int entryOffset)
{
    D_800F53B8_t2 spawn;
    PFileImpactEvent* event = track->event;
    EffectInstance* child;
    int result = 1;

    if (event->frame > instance->unkD1C.unk30->unk2) {
        return result;
    }

    if (track->index < D_800F569C->unkD0->count) {
        while (track->delay == 0) {
            spawn.unk14 = D_800F569C->block8Data;
            spawn.unk18 = entryOffset;
            spawn.unk10 = 0;
            spawn.unk0 = &D_800F569C->unkD0->source;
            spawn.unk4 = &D_800F569C->unkD0->source;
            spawn.unk8 = &D_800F569C->unkD0->targets[track->index];
            spawn.unkC = &D_800F569C->unkD0->targets[track->index];
            spawn.unk1C = instance;
            spawn.unk20 = instance->unk14_0;
            child = func_800CE83C(&spawn);
            ++instance->unk14_11;

            if (spawn.unk8->type == 4) {
                child->unk10[1] = event->scripts[spawn.unk8->value.actor.unk1];
            } else {
                child->unk10[1] = event->scripts[0];
            }

            if (++track->index == D_800F569C->unkD0->count) {
                break;
            }

            track->delay += event->delay;
        }

        if (track->delay != 0) {
            --track->delay;
        }
    } else if (track->index == D_800F569C->unkD0->count) {
        if ((*(u_int*)((char*)instance + 0x14) & 0xF800) == 0) {
            spawn.unk14 = D_800F569C->block8Data;
            spawn.unk18 = entryOffset;
            spawn.unk10 = 0;
            spawn.unk0 = &D_800F569C->unkD0->source;
            spawn.unk4 = &D_800F569C->unkD0->source;
            spawn.unk8 = &D_800F569C->unkD0->targets[0];
            spawn.unkC = &D_800F569C->unkD0->targets[0];
            spawn.unk1C = instance;
            spawn.unk20 = instance->unk14_0;
            child = func_800CE83C(&spawn);
            ++instance->unk14_11;
            child->unk10[1] = event->scripts[6];
            ++track->index;
        }
    } else {
        result = 0;
    }

    return result;
}

int updateRenderTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileRenderEvent* event = (PFileRenderEvent*)(track->unk6 * 8 + (u_int)track->unk0);

    if (event->frame == instance->unkD1C.unk30->unk2) {
        func_800CF694(instance, effectRenderers[event->renderer],
            (event->lifetime + event->definition * 256) | (event->param << 0x10));
        return func_800D5780(track);
    }
    return 1;
}

int updateVibrationTrack(EffectInstance* instance, func_800D5780_t* track)
{
    int result = 1;
    u_short* events = (u_short*)track->unk0;
    int play = 0;
    int i;

    if ((events[track->unk6] & 0x1FF) != instance->unkD1C.unk30->unk2) {
        return result;
    }

    switch (events[track->unk6] >> 14) {
    case 1:
        if (instance->unkD1C.unk0.type == 4
            && instance->unkD1C.unk0.value.actor.actor == 0) {
            play = 1;
        }
        break;
    case 2:
        if (instance->unkD1C.unk18.type == 4
            && instance->unkD1C.unk18.value.actor.actor == 0) {
            play = 1;
        }
        break;
    case 0:
        play = 1;
        break;
    case 3:
        for (i = 0; i < D_800F569C->unkD0->count; ++i) {
            if (D_800F569C->unkD0->targets[i].type == 4
                && D_800F569C->unkD0->targets[i].value.actor.actor == 0) {
                play = 1;
                break;
            }
        }
        break;
    }

    if (play) {
        u_char* patterns = D_800F569C->vibrationPatterns;
        vs_main_setVibrationBank(patterns
                                     + *(((events[track->unk6] >> 9) & 31)
                                         + ((PFileVibrationPatterns*)patterns)->offsets),
            255, 1);
    }

    result = func_800D5780(track);
    return result;
}

int updateSourceActorColorTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileColorEvent* event = (PFileColorEvent*)track->unk0 + track->unk6;

    if (event->frame == instance->unkD1C.unk30->unk2) {
        if ((instance->unkD1C.unkC.type == 4)
            && (vs_battle_getActorFlags(instance->unkD1C.unkC.value.actor.actor)
                & vsBattleActorFlagVisible)) {
            transformActorColors(event->mode, event->duration,
                instance->unkD1C.unkC.value.actor.actor, event->rOffset - 0x80,
                event->gOffset - 0x80, event->bOffset - 0x80);
        }
        return func_800D5780(track);
    }
    return 1;
}

int updateTargetActorColorTrack(
    EffectInstance* instance, func_800D5780_t* track, int allTargets)
{
    int i;
    PFileColorEvent* event = (PFileColorEvent*)track->unk0 + track->unk6;

    if (event->frame != instance->unkD1C.unk30->unk2) {
        return 1;
    }

    if (allTargets != 0) {
        VisualEffectRequest* effect = &D_800F5230;

        for (i = 0; i < D_800F5230.count; ++i) {
            if ((effect->targets[i].type == 4)
                && (vs_battle_getActorFlags(effect->targets[i].value.actor.actor)
                    & vsBattleActorFlagVisible)) {
                transformActorColors(event->mode, event->duration,
                    effect->targets[i].value.actor.actor, event->rOffset - 128,
                    event->gOffset - 128, event->bOffset - 128);
            }
        }
    } else if ((instance->unkD1C.unk24.type == 4)
               && (vs_battle_getActorFlags(instance->unkD1C.unk24.value.actor.actor)
                   & 2)) {
        transformActorColors(event->mode, event->duration,
            instance->unkD1C.unk24.value.actor.actor, event->rOffset - 128,
            event->gOffset - 128, event->bOffset - 128);
    }
    return func_800D5780(track);
}

int updateOtherActorColorTrack(EffectInstance* instance, func_800D5780_t* track)
{
    int i;
    PFileColorEvent* event = (PFileColorEvent*)(track->unk0 + (track->unk6 * 2));

    if (event->frame == instance->unkD1C.unk30->unk2) {
        for (i = 0; i < D_800F5230.otherCount; ++i) {
            if (vs_battle_getActorFlags(D_800F5230.others[i])
                & vsBattleActorFlagVisible) {
                transformActorColors(event->mode, event->duration, D_800F5230.others[i],
                    event->rOffset - 0x80, (event->gOffset - 0x80),
                    (event->bOffset - 0x80));
            }
        }
        return func_800D5780(track);
    }
    return 1;
}

int updateSceneColorTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileColorEvent* event = (PFileColorEvent*)track->unk0 + (track->unk6);

    if (event->frame == instance->unkD1C.unk30->unk2) {
        transformSceneColors(event->mode, event->duration, event->rOffset - 0x80,
            event->gOffset - 0x80, (event->bOffset - 0x80));
        return func_800D5780(track);
    }
    return 1;
}

int updateBackgroundColorTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileColorEvent* event = (PFileColorEvent*)(track->unk0 + track->unk6 * 2);

    if (event->frame == instance->unkD1C.unk30->unk2) {
        transformBackgroundColors(event->mode, event->duration, event->rOffset - 0x80,
            event->gOffset - 0x80, event->bOffset - 0x80);
        return func_800D5780(track);
    }
    return 1;
}

void effectCommandApplyTargetEffect(EffectInstance* instance)
{
    if (instance->unkD1C.unk18.type == 4) {
        func_8006CB04(instance->unkD1C.unk18.value.actor.actor, NULL);
    } else {
        func_8006CB04(instance->unkD1C.unk18.value.position.pad,
            &instance->unkD1C.unk18.value.position);
    }
}

void effectCommandApplySourceEffect(EffectInstance* instance)
{
    if (instance->unkD1C.unk0.type == 4) {
        func_8006CA20(instance->unkD1C.unk0.value.actor.actor, NULL);
    } else {
        func_8006CA20(instance->unkD1C.unk0.value.position.pad,
            &instance->unkD1C.unk0.value.position);
    }
}

void effectCommandActivateMapTile(EffectInstance* instance)
{
    if (instance->unkD1C.unk18.type == 5) {
        func_8006CDD8(&instance->unkD1C.unk18.value.position);
    }
}

void effectCommandStartTrail(EffectInstance* instance, u_char locator, u_char style)
{
    func_800D78B8();
    startTrailEffect(instance->unk1C[locator].actor, instance->unk1C[locator].bone,
        style % 10, style / 10);
    func_800D78CC();
}

void effectCommandStopTrails(void) { fadeOutTrails(0, 0); }

void effectCommandSetLocatorFlag(func_800D6508_t* instance, char locator)
{
    instance += locator;
    instance->unk22_2 = 1;
}

void effectCommandPauseScript(EffectInstance* instance)
{
    instance->unkD1C.unk30->unk1 |= 1;
}

void effectCommandFreezeCloudstone(void) { func_8006CE50(); }

void effectCommandEndSourceActorLoop(EffectInstance* instance)
{
    if (instance->unkD1C.unk0.type == 4) {
        func_8006CDB8(instance->unkD1C.unk0.value.actor.actor);
    }
}

void effectCommandReattachLocator(func_800D6508_t* instance, char locator)
{
    instance += locator;
    instance->unk22_0 = 0;
}

void effectCommandSetWeaponGlow(EffectInstance* instance, u_char brightness)
{

    if (instance->unkD1C.unkC.type == 4) {
        if (brightness != 0) {
            func_8009F898(instance->unkD1C.unkC.value.actor.actor, 1, brightness);

        } else {
            func_8009F898(instance->unkD1C.unkC.value.actor.actor, 0, 0);
        }
    }
}

void effectCommandPlayActorAnimation(EffectInstance* instance, u_char animation)
{
    int var;

    if (instance->unkD1C.unkC.type == 4) {
        if (animation < 4) {
            func_800AE68C(instance->unkD1C.unkC.value.actor.actor, animation);
        } else {
            do {
                var = rand() % 3;
            } while (var == D_800EC4B8);
            func_800AE68C(instance->unkD1C.unkC.value.actor.actor, D_800EC4B8 = var);
        }
    }
}

void effectCommandUnlockMapLock(EffectInstance* instance)
{
    if (instance->unkD1C.unk18.type == 5) {
        func_8006CE70(&instance->unkD1C.unk18.value.position);
    }
}

void effectCommandCameraLookAtLocator(
    EffectInstance* instance, u_char locator, u_char duration)
{
    func_800D1B18(D_800F5520);
    func_800D1B18(&D_800F5520[1]);
    D_800F5520[1].lookAt.vx = instance->unk1C[locator].world.t[0] * ONE;
    D_800F5520[1].lookAt.vy = instance->unk1C[locator].world.t[1] * ONE;
    D_800F5520[1].lookAt.vz = instance->unk1C[locator].world.t[2] * ONE;
    D_800F54D0 = 0;
    if (duration == 0) {
        duration = 1;
    }
    D_800F55A0 = duration;
    func_800D1E20(2);
}

void effectCommandCameraReset(EffectInstance* instance, u_char duration)
{
    func_800D1B18(D_800F5520);
    D_800F5520[1] = D_800F55A8;
    D_800F54D0 = 0;
    if (duration == 0) {
        duration = 1;
    }
    D_800F55A0 = duration;
    func_800D1E20(2);
}

void effectCommandOpenBattleAbilityWindow(EffectInstance* instance)
{
    if (instance->unkD1C.unk24.type == 4) {
        func_80069C6C(instance->unkD1C.unk24.value.actor.actor);
    }
}

int updateActorCommandTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileActorCommandEvent* event =
        (PFileActorCommandEvent*)(track->unk0 - (-track->unk6));

    if (event->frame == instance->unkD1C.unk30->unk2) {
        u_char arg0 = event->arg0;
        u_char arg1 = event->arg1;

        switch (event->command) {
        case 0:
            effectCommandApplyTargetEffect(instance);
            break;

        case 1:
            effectCommandApplySourceEffect(instance);
            break;

        case 2:
            effectCommandActivateMapTile(instance);
            break;

        case 3:
            effectCommandStartTrail(instance, arg0, arg1);
            break;

        case 4:
            effectCommandStopTrails();
            break;

        case 5:
            effectCommandSetLocatorFlag((func_800D6508_t*)instance, arg0);
            break;

        case 6:
            effectCommandPauseScript(instance);
            break;

        case 7:
            effectCommandFreezeCloudstone();
            break;

        case 8:
            effectCommandEndSourceActorLoop(instance);
            break;

        case 9:
            effectCommandReattachLocator((func_800D6508_t*)instance, arg0);
            break;

        case 10:
            effectCommandSetWeaponGlow(instance, arg0);
            break;

        case 11:
            effectCommandPlayActorAnimation(instance, arg0);
            break;

        case 12:
            effectCommandUnlockMapLock(instance);
            break;

        case 13:
            effectCommandCameraLookAtLocator(instance, arg0, arg1);
            break;

        case 14:
            effectCommandCameraReset(instance, arg0);
            break;

        case 15:
            effectCommandOpenBattleAbilityWindow(instance);
            break;
        }

        return func_800D5780(track);
    }

    return 1;
}

int updateCameraShakeTrack(EffectInstance* instance, func_800D5780_t* track)
{
    PFileCameraShakeEvent* events = (PFileCameraShakeEvent*)track->unk0;
    int ret = 1;
    int key = events[track->unk6].frame;
    int cur = instance->unkD1C.unk30->unk2;

    if (cur < key) {
        return ret;
    }
    if (key == cur) {
        startCameraShake(events->channels, events->pattern, events->amplitude,
            events->frequencyIsCurve, events->frequency, events->jitterIsCurve,
            events->jitter);
    }
    if (--track->unkA == 0) {
        ret = func_800D5780(track);
    }
    return ret;
}

void func_800D6AEC(EffectInstance* arg0, int arg1)
{
    D_800F53B8_t4* temp_a0;
    func_800D5780_t* temp_a1;
    int var_s1;

    for (var_s1 = 0; var_s1 < arg0->unkD1C.unk30->unk0; var_s1++) {
        if ((arg0->unkD1C.unk30->unk4 >> var_s1) & 1) {
            int temp;
            func_800D5780_t* temp_a1 =
                (func_800D5780_t*)&arg0->unkD1C.unk30[var_s1 * 2 + 1];
            switch (temp_a1->unk4.unk0_0) {
            case 1:
                temp = updateParticleTrack(arg0, temp_a1);
                break;
            case 2:
                temp = updateSfxTrack(arg0, temp_a1);
                break;
            case 3:
                temp = updateImpactTrack(arg0, (ImpactTrackState*)temp_a1, arg1);
                break;
            case 4:
                temp = updateRenderTrack(arg0, temp_a1);
                break;
            case 5:
                temp = updateVibrationTrack(arg0, temp_a1);
                break;
            case 6:
                temp = updateSourceActorColorTrack(arg0, temp_a1);
                break;
            case 7:
                temp = updateTargetActorColorTrack(
                    arg0, temp_a1, arg0->unkD1C.unk30->unk1 & 2);
                break;
            case 8:
                temp = updateOtherActorColorTrack(arg0, temp_a1);
                break;
            case 9:
                temp = updateSceneColorTrack(arg0, temp_a1);
                break;
            case 10:
                temp = updateBackgroundColorTrack(arg0, temp_a1);
                break;
            case 12:
                temp = updateActorCommandTrack(arg0, temp_a1);
                break;
            case 13:
                temp = updateCameraShakeTrack(arg0, temp_a1);
                break;
            }
            if (temp == 0) {
                arg0->unkD1C.unk30->unk4 &= ~(1 << var_s1);
            }
        }
    }
    if (!(arg0->unkD1C.unk30->unk1 & 1)) {
        arg0->unkD1C.unk30->unk2++;
    }
}

static void (*D_800EC25C[])(
    Gim*, int, u_long*) = { func_800CBBCC, func_800CC128, func_800CC204, func_800CC600 };

static u_int randState = 1;

char vs_battle_cursorBrightnessAnimation[] = { 0x80, 0xB8, 0xF0, 0xE8, 0xE0, 0xD8, 0xD0,
    0xC8, 0xC0, 0xB8, 0xB0, 0xA8, 0xA0, 0x98, 0x90, 0x88 };

static int D_800EC280 = 0;

static TextOffset D_800EC284[][2] = { { { 60, -40, 0, 0 }, { -40, 85, 3, 0 } },
    { { 65, -40, 0, 3 }, { -40, 85, 3, 1 } }, { { 40, -40, 0, 2 }, { -27, 80, 3, 2 } },
    { { 60, -35, 0, 2 }, { -40, 85, 3, 1 } }, { { 50, -40, 0, 2 }, { -45, 85, 3, 2 } },
    { { 70, -30, 0, 3 }, { -27, 80, 3, 2 } }, { { 45, -40, 0, 1 }, { -35, 80, 3, 1 } },
    { { 65, -35, 0, 3 }, { -22, 80, 3, 2 } }, { { 45, -40, 0, 1 }, { -40, 90, 3, 1 } } };

static int D_800EC2CC[] = { vs_uiWH(textCaution), vs_uiWH(textInformation),
    vs_uiWH(textCheck) };

static int D_800EC2D8[] = { vs_uiUV0Clut(textCaution), vs_uiUV0Clut(textInformation),
    vs_uiUV0Clut(textCheck) };

static u_char D_800EC2E4 = 1;

static CVECTOR D_800EC2E8[] = { { 144, 112, 96, 0 }, { 32, 128, 32, 0 },
    { 96, 16, 16, 0 }, { 128, 80, 0, 0 }, { 48, 48, 192, 0 }, { 0, 128, 128, 0 },
    { 96, 0, 160, 0 }, { 176, 176, 176, 0 } };

static CVECTOR D_800EC308[] = { { 10, 10, 10, 0 }, { 6, 18, 6, 0 }, { 18, 0, 0, 0 },
    { 12, 12, 0, 0 }, { 6, 6, 18, 0 }, { 6, 6, 18, 0 }, { 238, 238, 238, 0 } };

static effectExec D_800EC324[] = { func_800CE174 };

static int D_800EC328 = 0;

static char D_800EC32C[] = { 0, 0x2B, 0x2C, 0x2D };

static u_char D_800EC330[][2][4] = { { { 1, 2, 3, 0 }, { 4, 3, 3, 0 } },
    { { 3, 1, 2, 0 }, { 3, 4, 3, 0 } }, { { 6, 4, 3, 0 }, { 6, 4, 3, 0 } },
    { { 1, 1, 3, 0 }, { 4, 1, 3, 0 } }, { { 3, 2, 27, 0 }, { 3, 3, 4, 0 } },
    { { 2, 4, 4, 0 }, { 3, 1, 1, 0 } }, { { 4, 3, 6, 0 }, { 4, 3, 6, 0 } } };

static u_char D_800EC368[][5][4] = {
    { { 4, 2, 2, 1 }, { 1, 2, 3, 2 }, { 4, 4, 4, 3 }, { 1, 2, 3, 33 }, { 6, 4, 4, 36 } },
    { { 2, 4, 4, 1 }, { 2, 1, 3, 2 }, { 4, 4, 4, 3 }, { 2, 1, 3, 33 }, { 4, 6, 4, 36 } },
    { { 6, 4, 2, 1 }, { 27, 1, 3, 2 }, { 4, 4, 4, 3 }, { 27, 1, 3, 33 },
        { 6, 4, 2, 36 } },
    { { 4, 4, 2, 1 }, { 4, 4, 2, 2 }, { 4, 4, 4, 3 }, { 27, 27, 3, 33 },
        { 27, 27, 3, 36 } },
    { { 4, 4, 6, 1 }, { 4, 4, 6, 2 }, { 4, 4, 4, 3 }, { 3, 2, 1, 33 }, { 4, 4, 6, 36 } },
    { { 4, 6, 6, 1 }, { 3, 4, 4, 2 }, { 4, 4, 4, 3 }, { 3, 4, 4, 33 }, { 4, 6, 6, 36 } },
    { { 6, 3, 6, 1 }, { 4, 3, 6, 2 }, { 4, 4, 4, 3 }, { 4, 3, 27, 33 }, { 6, 3, 6, 36 } }
};

static int (*D_800EC3F4[])(EffectInstance*) = {
    func_800D4720,
    func_800D474C,
    func_800D4778,
    func_800D47C0,
    func_800D47C8,
    func_800D47F4,
    func_800D487C,
    func_800D48A4,
    func_800D48E4,
    func_800D5150,
    func_800D5150,
    func_800D4910,
    func_800D4984,
    func_800D49A4,
    func_800D4A94,
    func_800D4AB4,
    func_800D4AEC,
    func_800D4B34,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D4B90,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D4BD0,
    func_800D4C18,
    func_800D4D44,
    func_800D4D64,
    func_800D4D98,
    func_800D5150,
    func_800D5150,
    func_800D5150,
    func_800D4DA8,
    func_800D4DB0,
    func_800D4E5C,
    func_800D4E90,
    func_800D4EC0,
    func_800D4F00,
    func_800D4FB4,
    func_800D5048,
    func_800D5088,
};

static u_char D_800EC4B8 = 0;
static UNUSED u_char _0 = 0;
static UNUSED u_char _1 = 0;
static UNUSED u_char _2 = 0xE0;

VS_HIDDEN(func_800C4794);
VS_HIDDEN(func_800C58F8);
VS_HIDDEN(selectTextBox);
VS_HIDDEN(loadGim);
VS_HIDDEN(func_800C64D0);
VS_HIDDEN(activateGimImage);
VS_HIDDEN(unloadGim);
VS_HIDDEN(updateMenu);
VS_HIDDEN(func_800CAB40);
VS_HIDDEN(func_800CB23C);
VS_HIDDEN(getMenuResult);
VS_HIDDEN(freeMenuItems);
VS_HIDDEN(func_800CB158);
VS_HIDDEN(func_800CB18C);
VS_HIDDEN(func_800CB1C0);
VS_HIDDEN(setArtAndAbilityToUnlock);
VS_HIDDEN(displaySceneMessage);
VS_HIDDEN(func_800CB45C);
VS_HIDDEN(func_800CB50C);
VS_HIDDEN(func_800CB550);
VS_HIDDEN(func_800CB560);
VS_HIDDEN(loadScreenEffects);
VS_HIDDEN(unloadScreenEffects);
VS_HIDDEN(func_800CCE10);
VS_HIDDEN(removeMiscItem);
VS_HIDDEN(func_800CEEBC);
VS_HIDDEN(rearmEffectStage);
VS_HIDDEN(func_800CEF74);
VS_HIDDEN(func_800CF0E8);
VS_HIDDEN(cancelEffects);
VS_HIDDEN(func_800CF3F8);
VS_HIDDEN(func_800CF48C);
VS_HIDDEN(startTrailEffect);
VS_HIDDEN(fadeOutTrails);
VS_HIDDEN(func_800CF8BC);
VS_HIDDEN(func_800CF920);
VS_HIDDEN(validateShortcutSelection);
VS_HIDDEN(func_800C8778);
VS_HIDDEN(func_800C9F88);
VS_HIDDEN(func_800CA2DC);
VS_HIDDEN(openMenu);
VS_HIDDEN(func_800CB83C);
VS_HIDDEN(func_800CF060);
VS_HIDDEN(func_800D5260);
VS_HIDDEN(func_800D5294);
VS_HIDDEN(D_800F5330);
VS_HIDDEN(D_800F4CB4);
VS_HIDDEN(D_800F53C0);
VS_HIDDEN(D_800F5160);

VS_HIDDEN(randState);
VS_HIDDEN(D_800EC280);
VS_HIDDEN(D_800EC284);
VS_HIDDEN(D_800EC2CC);
VS_HIDDEN(D_800EC2D8);
VS_HIDDEN(D_800EC2E4);
VS_HIDDEN(D_800EC2E8);
VS_HIDDEN(D_800EC308);
VS_HIDDEN(D_800EC324);
VS_HIDDEN(D_800EC328);
VS_HIDDEN(D_800EC32C);
VS_HIDDEN(D_800EC330);
VS_HIDDEN(D_800EC368);
VS_HIDDEN(D_800EC4B8);
VS_HIDDEN(D_800F4C70);
VS_HIDDEN(D_800F4C90);
VS_HIDDEN(D_800F4C98);
VS_HIDDEN(D_800F4CA0);
VS_HIDDEN(D_800F4CA8);
VS_HIDDEN(D_800F4CB0);
VS_HIDDEN(D_800F4CB1);
VS_HIDDEN(D_800F4CB2);
VS_HIDDEN(D_800F4CB3);
VS_HIDDEN(D_800F4CB6);
VS_HIDDEN(D_800F4CB8);
VS_HIDDEN(fontTable);
VS_HIDDEN(fontBrightness);
VS_HIDDEN(D_800F4CC0);
VS_HIDDEN(D_800F4CC8);
VS_HIDDEN(D_800F4CD0);
VS_HIDDEN(D_800F4E68);
VS_HIDDEN(D_800F4E69);
VS_HIDDEN(D_800F4E80);
VS_HIDDEN(textBoxSelector);
VS_HIDDEN(D_800F4EB8);
VS_HIDDEN(D_800F4ED4);
VS_HIDDEN(screenEffectsData);
VS_HIDDEN(D_800F51B8);
VS_HIDDEN(D_800F51C8);
VS_HIDDEN(D_800F51D0);
VS_HIDDEN(D_800F5214);
VS_HIDDEN(D_800F5218);
VS_HIDDEN(D_800F521C);
VS_HIDDEN(D_800F5220);
VS_HIDDEN(D_800F5224);
VS_HIDDEN(D_800F5228);
VS_HIDDEN(D_800F522C);
VS_HIDDEN(D_800F5318);
VS_HIDDEN(D_800F531C);
VS_HIDDEN(D_800F5320);
VS_HIDDEN(D_800F53B4);
VS_HIDDEN(D_800F53B8);
VS_HIDDEN(D_800F54A8);
VS_HIDDEN(D_800F54A9);
VS_HIDDEN(D_800F54AC);
VS_HIDDEN(D_800F54B0);
VS_HIDDEN(D_800F54B8);
VS_HIDDEN(D_800F54D8);
VS_HIDDEN(D_800F5518);
VS_HIDDEN(D_800F55A8);
VS_HIDDEN(D_800F55E8);
VS_HIDDEN(D_800F55EC);
VS_HIDDEN(D_800F55F0);
VS_HIDDEN(D_800F55F4);
VS_HIDDEN(D_800F55F8);
VS_HIDDEN(D_800F55FC);
VS_HIDDEN(D_800F5600);
VS_HIDDEN(D_800F5608);
VS_HIDDEN(D_800F5610);
VS_HIDDEN(D_800F5614);
VS_HIDDEN(D_800F5618);
VS_HIDDEN(D_800F5620);

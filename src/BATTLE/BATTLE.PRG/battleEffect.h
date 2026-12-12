#pragma once
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    u_short lba;
    u_short size;
} vs_LoadFileContext;

typedef struct {
    u_short type;
    u_short unk2;
    union {
        struct {
            u_int actor : 8;
            u_int unk1 : 8;
            u_int part : 8;
            u_int unk3 : 8;
        } actor;
        SVECTOR position;
    } value;
} ActionEffectTarget;

typedef struct {
    u_short effectId;
    u_char count;
    u_char otherCount;
    ActionEffectTarget source;
    ActionEffectTarget targets[16];
    u_char others[16];
    SVECTOR position;
} ActionEffectRequest;

typedef struct func_800D4910_t func_800D4910_t;

typedef int (*effectExec)(func_800D4910_t*, u_int, int);

struct func_800D4910_t {
    struct func_800D4910_t* next;
    effectExec renderer;
    void* unk8;
};

typedef struct {
    short gravity[6];
    short drag[2];
    u_char definitionCount;
    u_char reserved;
    u_char gravityCurve;
    u_char dragCurve;
    u_char stageCount;
    u_char locatorCount;
    u_char timelineIds[4];
} PFileEffectSettings;

typedef struct {
    u_short flags;
    u_char anchorActor;
    u_char anchorBone;
    u_char translationCurve;
    u_char motionCurve;
    u_char rotationCurve;
    u_char scaleCurve;
    short rotationX;
    u_char targetActor : 5;
    u_char ease : 2;
    u_char reverse : 1;
    u_char targetBone;
    short rotationY;
    u_short lastFrame : 8;
    u_short controlRadius : 4;
    u_short controlRadiusJitter : 4;
    short rotationZ;
    u_char controlAngle : 4;
    u_char controlAngleJitter : 4;
    u_char control0Along : 4;
    u_char control1Along : 4;
    short rotationRate[6];
    short translation[6];
    short scale[6];
} PFileLocator;

typedef struct {
    u_short count;
    u_short dataOffset;
    u_char curveSizes[0];
} PFileCurveBlock;

typedef struct {
    u_short rectCount;
    u_short firstRect;
} PFileTextureFrame;

typedef struct {
    int unk0;
    short unk4;
    u_char duration;
    u_char drawMode;
    short offsetX;
    short offsetY;
    short unkC;
    u_short commandOffset;
    int unk10;
    short angle;
    u_char textureIndex;
    u_char unk17;
    u_char* script;
    PFileTextureFrame* textureFrame;
} TextureScriptState;

typedef struct {
    u_long tag;
    LINE_F2 line;
    u_long drawMode;
} func_800CFAAC_t;

typedef struct {
    u_char textureScript;
    u_char textureAnimation;
    u_char endEffect;
    u_char tickEffect;
    u_int flags : 26;
    u_int style : 6;
    u_char centerCurve;
    u_char extentCurve;
    u_char directionCurve;
    u_char directionSpreadCurve;
    u_char speedCurve;
    u_char forceCurve;
    u_char forceRateCurve;
    u_char targetCurve;
    u_char targetSpreadCurve;
    u_char homingCurve;
    u_char massCurve;
    u_char gravityCurve;
    u_char lifetimeCurve;
    u_char countCurve;
    u_char intervalCurve;
    u_char radiusCurve;
    short center[6];
    short extent[6];
    short radius[2];
    short direction[6];
    short directionSpread[6];
    short forceMin[6];
    short forceMax[6];
    short forceRateMin[6];
    short forceRateMax[6];
    short target[6];
    short targetSpread[6];
    short mass[4];
    short gravity[4];
    short speed[4];
    short homing[4];
    short lifetime[4];
    short count[2];
    short interval[2];
    u_char rCurve;
    u_char gCurve;
    u_char bCurve;
    u_char reserved;
    u_char anchorLocator;
    u_char targetLocator;
    union {
        struct {
            u_char sides;
            u_char cycle;
        } polygon;
        struct {
            u_char index;
            u_char script;
        } texture;
        struct {
            u_char tpage;
            u_char clut;
        } page;
    } extra;
} EffectDefinition;

typedef struct {
    MATRIX unk0;
    int unk20;
    u_int flags;
    u_short unk28;
    u_short unk2A;
    SVECTOR unk2C;
    VECTOR unk34;
    VECTOR unk44;
    u_char unk54[0x10];
    MATRIX unk64;
    u_char unk84[0x14];
    VECTOR unk98;
    VECTOR unkA8;
    VECTOR unkB8;
    VECTOR unkC8;
    VECTOR unkD8;
    VECTOR unkE8;
    SVECTOR unkF8;
    SVECTOR unk100;
    SVECTOR unk108;
    SVECTOR unk110;
    int unk118[2];
    int unk120;
    int unk124[2];
    int unk12C[2];
    int unk134[2];
    SVECTOR unk13C;
    SVECTOR unk144;
    int unk14C[2];
    u_char unk154[4];
    u_char unk158[0x10];
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    u_char unk180;
    u_char unk181[3];
    int unk184;
    int unk188;
} func_800FA098_arg1;

typedef struct {
    int numDefinitions;
    EffectDefinition definitions[0];
} PFileEffectDefinitions;

typedef struct {
    int count;
    u_short offsets[0];
} PFileBlock3;

typedef struct {
    short clut;
    short tpage;
    u_char u;
    u_char v;
    u_char w;
    u_char h;
    short x0;
    short y0;
    short x1;
    short y1;
    short x2;
    short y2;
    short x3;
    short y3;
} vs_PFileTextureRect;

typedef struct {
    int unk0;
    int unk4;
    PFileEffectDefinitions* effectDefinitions;
    u_char* curves[32];
    PFileCurveBlock* curveBlock;
    char* block8Data;
    int textureAnimationCount;
    PFileTextureFrame* textureAnimations[4];
    vs_PFileTextureRect* textureRects;
    int scriptCount;
    u_short* scripts;
    PFileEffectSettings* effectSettings;
    PFileLocator* locators;
    PFileBlock3* block3Data;
    u_char* vibrationPatterns;
    void* sfxBank;
    void* sampleStream;
    int sampleStreamSlot;
    ActionEffectRequest* unkD0;
} D_800F569C_t;

typedef struct {
    int vx;
    int vy;
    int vz;
} func_800D52A4_t2;

typedef struct {
    short mass;
    short gravityScale;
    func_800D52A4_t2 position;
    func_800D52A4_t2 velocity;
    func_800D52A4_t2 force;
    func_800D52A4_t2 forceRate;
} func_800D52A4_t;

typedef struct func_800D2904_t {
    struct func_800D2904_t* previous;
    struct func_800D2904_t* next;
    func_800D52A4_t motion;
    TextureScriptState unk3C;
    u_int flags;
    u_char scale;
    u_int depthMode : 4;
    u_int unk60_12 : 4;
    short unk62[3];
    short lifetime;
    u_char unk6A[2];
    u_char endEvent;
    u_char tickEvent;
    char unk6E[2];
    int unk70;
    u_char unk74[3];
    u_char unk77;
} func_800D2904_t;

typedef struct {
    short rotation[3];
    u_short flags;
    int unk8;
    short unkC;
    short frame;
    int unk10[3];
    VECTOR position;
    int unk2C[2];
    u_char actor;
    u_char bone;
    u_char targetActor;
    u_char targetBone;
    MATRIX world;
    MATRIX view;
    MATRIX attachment;
    MATRIX facing;
    SVECTOR saved;
    SVECTOR control0;
    SVECTOR control1;
} func_800D0548_arg1;

typedef struct {
    u_short unk0_0 : 8;
    u_short unk0_8 : 8;
} func_800D5780_t2;

typedef struct {
    /* 0x0 */ u_long* unk0;
    /* 0x4 */ func_800D5780_t2 unk4;
    /* 0x6 */ short unk6;
    /* 0x8 */ short unk8;
    /* 0xA */ short unkA;
    /* 0xC */ int unkC;
} func_800D5780_t;

typedef struct {
    char unk0;
    char unk1;
    short unk2;
    int unk4;
    func_800D5780_t unk8[0];
} D_800F53B8_t4;

typedef struct {
    ActionEffectTarget unk0;
    ActionEffectTarget unkC;
    ActionEffectTarget unk18;
    ActionEffectTarget unk24;
    D_800F53B8_t4* unk30;
    func_800D4910_t* unk34;
    short unk38;
    short unk3A;
    int unk3C;
} D_800F53B8_t3;

typedef struct EffectInstance {
    struct EffectInstance* next;
    struct EffectInstance* previous;
    char unk8;
    char unk9;
    u_short unkA;
    char* unkC;
    char unk10[4];
    u_int unk14_0 : 8;
    u_int unk14_8 : 3;
    u_int unk14_11 : 5;
    u_int unk14_16 : 16;
    func_800D2904_t* unk18;
    func_800D0548_arg1 unk1C[16];
    D_800F53B8_t3 unkD1C;
} EffectInstance;

void vs_battle_addVecToSvec(VECTOR* arg0, SVECTOR* arg1, VECTOR* arg2);
void vs_battle_lerp2DVector(short* src, int t, int* vec);
void vs_battle_lerpSvector(short* src, int t, SVECTOR* vec);
void vs_battle_lerpVector(short* src, int t, VECTOR* vec);
int vs_battle_randUniformInt(int, int);
void func_800CFAAC(func_800CFAAC_t* arg0);
int func_800CFE1C(short* arg0, int arg1);
void stepTextureScript(TextureScriptState* state);
/**
 * Samples a curve from the currently loaded .P file.
 *
 * @param curveId Curve to sample (1-indexed).
 * @param distance Point to sample, will wrap around if too long.
 * @return Sampled value; 0 if `curveId` is not a valid index.
 */
int vs_battle_sampleCurve(int curveId, int distance);
/**
 * Evaluates a point on a spline segment between p1 and p2.
 *
 * The curve passes through p1 at t = 0 and p2 at t = ONE;
 *
 * @param p0  Control point before segment.
 * @param p1  Segment start point.
 * @param p2  Segment end point.
 * @param p3  Control point afater segment.
 * @param t   Interpolation value ([0, ONE] ?).
 * @param out Output vector.
 */
void vs_battle_splineInterpolate(
    SVECTOR* p0, SVECTOR* p1, SVECTOR* p2, SVECTOR* p3, int t, SVECTOR* out);
void vs_battle_svecToVec(SVECTOR* arg0, VECTOR* arg1);
void vs_battle_vecToSvec(VECTOR* arg0, SVECTOR* arg1);
void spawnParticles(EffectInstance* instance, int particleIndex, int scale, int depthMode,
    func_800D2904_t* parent);
void func_800D6CCC(int* arg0);
void initTextureScript(TextureScriptState* state, int textureIndex, int scriptIndex);

typedef struct {
    VECTOR position;
    VECTOR lookAt;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int roll;
    int nearClip;
    int projectionDistance;
    int farClip;
} D_800F54D8_t;

void func_800D1B18(D_800F54D8_t*);
void func_800D1E20(int);
extern SVECTOR D_800F5310[];
extern EffectInstance* D_800F53BC;
extern short D_800F54D0;
extern D_800F54D8_t D_800F5520[2];
extern short D_800F55A0;

void func_800D8038(int);
void vs_battle_configurePlg(int, int, int);
void vs_battle_setEffectExec(effectExec arg0, int arg1);
void func_800D7FFC(int arg0);
void vs_battle_setPlgLoadState(int);
void vs_battle_configureEffectFbLoad(
    int lba, int size, int suffix, int isClut, int index);
extern ActionEffectRequest D_800F5230;

// Avoids breaking .bss order
#ifndef VS_6E4CC_INCLUDE
extern vs_LoadFileContext vs_battle_pFileLoadContext;
extern D_800F569C_t* D_800F569C;
extern D_800F569C_t D_800F56C8;
#endif

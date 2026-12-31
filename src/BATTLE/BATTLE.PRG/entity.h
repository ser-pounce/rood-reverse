#pragma once
#include "actorPosition.h"
#include "tilePosition.h"
#include <sys/types.h>
#include <libgte.h>

enum CubeType {
    cubeRolling,
    cubeCounter,
    cubePush,
    cubeFrictionless,
    cubeCarry,
    cubeMagnetBlue,
    cubeMagnetRed,
};

typedef struct {
    u_char cubeType : 3;
    u_char isDestroyed : 1;
    u_char magnetState : 2;
    u_char unk0_7 : 2;
    u_char pushesRemaining;
    u_char orientation;
    u_char carrierActorSlot;
    u_char animFrame;
    u_char unk5;
    u_char unk6;
    u_char unk7;
    int unk8;
} CubeState;

typedef struct {
    int x : 8;
    int y : 8;
    int z : 8;
    u_int otDepth : 8;
} EdgeHighlight;

typedef struct {
    int unk0;
    u_char unk4;
    u_char unk5;
    u_char unk6;
    u_char unk7;
    u_short unk8;
    short unkA;
    u_short unkC;
    u_short unkE;
    short unk10;
    short unk12;
} D_800F4538_unk1864;

typedef struct {
    SVECTOR unk0[41];
    SVECTOR unk148;
    SVECTOR unk150[41];
    SVECTOR unk298;
    SVECTOR unk2A0[42];
    SVECTOR unk3F0[41];
    SVECTOR unk538;
    short unk540;
    u_short unk542;
    u_char* unk544;
    u_char unk548;
    u_char unk549;
    int unk548_16 : 1;
    int unk548_17 : 1;
    int unk548_18 : 14;
    int unk54C;
} D_800F4538_unkC54;

typedef struct {
    int length;
    u_char parent;
    u_char unk5;
    u_char unk6;
    u_char unk7;
    u_char unk8;
    u_char unk9;
    u_short unkA;
    u_char unkC;
    u_char unkD;
    u_char unkE;
    u_char unkF;
} Bone;

typedef struct {
    u_char unk0[48];
    void* akaoOffset;
    void* groupOffset;
    void* vertexOffset;
    void* polyOffset;
    Bone skeleton[0];
} D_800F4538_unk68;

typedef struct {
    u_char nBones;
    u_char nVertexGroups;
    u_short nTriangles;
    u_short nQuads;
    u_short nOther;
} ModelCounts;

typedef struct {
    u_short boneIndex;
    u_short endVertex;
} VertexGroup;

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
    u_char unk0;
    u_char unk1;
    u_char unk2;
    u_char unk3;
} D_800F4538_unk64;

enum SfxOverrideMode {
    sfxOverrideOff, // sounds follow the actor's screen position
    sfxOverrideSet, // fixed pan and volume, ramped over duration frames
    sfxOverrideMute // centered and silent
};

typedef struct {
    u_char mode; // enum SfxOverrideMode
    u_char pan;
    u_char volume;
    u_char duration;
} SfxOverride;

typedef struct {
    u_char unk0;
    u_char unk1;
    u_char unk2;
    u_char unk3;
    short unk4;
    short unk6;
    u_int unk8;
    int unkC;
    SVECTOR unk10;
} D_800F4538_unk1848;

typedef struct {
    u_char unk0[0x30];
    int texturesOffset;
    int vertexGroupsOffset;
    int verticesOffset;
    int polygonsOffset;
    u_char unk40[0x7C0];
} WepModelOffsets;

/**
 * The start of an actor, D_800F4538_t. An object, D_800F45E0_t, starts with a copy of
 * this, and code that handles both kinds reads the object's through this type.
 */
typedef struct {
    u_char nBones;
    u_char nVertexGroups;
    u_short nTriangles;
    u_short nQuads;
    u_short nOther;
    char skip : 1;
    char visible : 1;
    char freeze : 1;
    char unk8_3 : 1;
    char unk8_4 : 3;
    char unk8_7 : 1;
    u_char unk9_0 : 4;
    u_char unk9_4 : 1;
    u_char unk9_5 : 1;
    u_char unk9_6 : 1;
    u_char unk9_7 : 1;
    u_char unkA_0 : 3;
    u_char unkA_3 : 2;
    u_char unkA_5 : 1;
    u_char unkA_6 : 1;
    u_char weaponDrawn : 1;
    u_char unkB_0 : 4;
    u_char unkB_4 : 3;
    u_char unkB_7 : 1;
    u_char unkC_0 : 4;
    u_char unkC_4 : 4;
    u_char unkD;
    u_char unkE;
    u_char unkF;
    u_char unk10;
    signed char unk11;
    u_char unk12;
    u_char unk13;
    short unk14;
    u_short unk16;
    u_short unk18;
    u_short unk1A;
    SVECTOR position;
    short unk24;
    short facing;
    short unk28;
    short unk2A;
    short unk2C;
    short unk2E;
    short unk30;
    short unk32;
    SVECTOR unk34;
    short unk3C;
    short unk3E;
    short unk40;
    u_short unk42;
    SVECTOR unk44;
    SVECTOR lastPosition;
    CVECTOR unk54;
    CVECTOR unk58;
    vs_TilePosition currentTile;
    vs_TilePosition lastTouchedTile;
    D_800F4538_unk64 unk64;
    D_800F4538_unk68* unk68;
} EntityBase;

typedef struct {
    u_char nBones;
    u_char nVertexGroups;
    u_short nTriangles;
    u_short nQuads;
    u_short nOther;
    char skip : 1;
    char visible : 1;
    char freeze : 1;
    char unk8_3 : 1;
    char unk8_4 : 3;
    char unk8_7 : 1;
    u_char unk9_0 : 4;
    u_char unk9_4 : 1;
    u_char unk9_5 : 1;
    u_char unk9_6 : 1;
    u_char unk9_7 : 1;
    u_char unkA_0 : 3;
    u_char unkA_3 : 2;
    u_char unkA_5 : 1;
    u_char unkA_6 : 1;
    u_char weaponDrawn : 1;
    u_char unkB_0 : 4;
    u_char unkB_4 : 3;
    u_char unkB_7 : 1;
    u_char unkC_0 : 4;
    u_char unkC_4 : 4;
    u_char unkD;
    u_char unkE;
    u_char unkF;
    u_char unk10;
    signed char unk11;
    u_char unk12;
    u_char unk13;
    short unk14;
    u_short unk16;
    short unk18;
    short unk1A;
    SVECTOR position;
    short unk24;
    u_short facing;
    short unk28;
    short unk2A;
    short unk2C;
    short unk2E;
    short unk30;
    short unk32;
    SVECTOR unk34;
    short unk3C;
    short unk3E;
    short unk40;
    u_short unk42;
    SVECTOR unk44;
    SVECTOR lastPosition;
    CVECTOR unk54;
    CVECTOR unk58;
    vs_TilePosition currentTile;
    vs_TilePosition lastTouchedTile;
    D_800F4538_unk64 unk64;
    D_800F4538_unk68* unk68;
} D_800F45E0_unk0;

typedef struct {
    u_char unk0_0 : 4;
    u_char unk0_4 : 4;
    u_char unk1;
    u_char unk2;
    u_char unk3;
} D_800F4538_unk180C;

typedef struct {
    u_char x;
    u_char y;
    u_char w;
    u_char h;
} TexMapOverlay;

typedef struct {
    u_char x;
    u_char y;
    u_char columns;
    u_char unk3;
} D_800F4538_unk614;

typedef struct {
    u_char overlay;
    u_char x;
    u_char y;
    u_char columns;
} TexMapAnimation;

typedef struct {
    u_char x;
    u_char y;
    u_char w;
    u_char h;
    u_char unk4;
    u_char unk5;
    u_char unk6_0 : 1;
    u_char unk6_1 : 7;
    u_char unk7;
} D_800F4538_unk61C;

typedef struct {
    u_char x;
    u_char y;
    signed char dx;
    signed char dy;
    u_char interval;
    u_char timer;
    u_char unk6;
    u_char unk7;
} D_800F4538_unk181C;

typedef struct {
    EntityBase unk0;
    MATRIX bones[42];
    u_char unk5AC_0 : 2;
    u_char unk5AC_2 : 1;
    u_char unk5AC_3 : 1;
    u_char unk5AC_4 : 2;
    u_char unk5AC_6 : 1;
    u_char momentumStop : 1;
    u_char unk5AC_8 : 1;
    u_char unk5AC_9 : 1;
    u_char unk5AC_10 : 1;
    u_char unk5AC_11 : 1;
    u_char unk5AC_12 : 1;
    u_char unk5AC_13 : 1;
    u_char unk5AC_14 : 1;
    u_char unk5AC_15 : 1;
    u_char unk5AC_16 : 1;
    u_char unk5AC_17 : 1;
    u_char unk5AC_18 : 1;
    u_char unk5AC_19 : 1;
    u_char unk5AC_20 : 1;
    u_char unk5AC_21 : 1;
    u_char unk5AC_22 : 1;
    u_char unk5AC_23 : 1;
    u_char inactive : 1;
    u_char unk5AC_25 : 1;
    u_char unk5AC_26 : 1;
    u_char unk5AC_27 : 1;
    u_char unk5AC_28 : 4;
    u_char unk5B0_0 : 2;
    u_char unk5B0_2 : 1;
    u_char unk5B0_3 : 1;
    u_char unk5B0_4 : 1;
    u_char unk5B0_5 : 1;
    u_char unk5B0_6 : 2;
    u_char unk5B1;
    u_char unk5B2;
    u_char unk5B3;
    u_char unk5B4;
    u_char unk5B5;
    u_char unk5B6;
    u_int unk5B7 : 8;
    u_char animationId;
    u_char unk5B9;
    u_char unk5BA;
    u_char unk5BB;
    u_short unk5BC;
    short unk5BE;
    u_short unk5C0;
    u_short unk5C2;
    u_short unk5C4;
    u_short unk5C6;
    u_short unk5C8;
    u_short unk5CA;
    char unk5CC;
    char unk5CD;
    short unk5CE;
    void* unk5D0;
    void* unk5D4;
    void* unk5D8;
    void* unk5DC[4];
    union {
        SVECTOR vec;
        vs_TilePosition tile;
    } unk5EC;
    TexMapOverlay texMapOverlays[8];
    D_800F4538_unk614 unk614[2];
    D_800F4538_unk61C unk61C[4];
    u_short unk63C;
    u_short menuCameraHeightOffset;
    u_short unk640;
    u_short unk642;
    u_short unk644;
    u_short unk646;
    u_int unk648_0 : 16;
    int unk648_16 : 1;
    u_int unk648_17 : 15;
    u_short shadowRadius;
    u_short shadowRadiusExpandRate;
    u_short shadowRadiusShrinkRate;
    u_short unk652;
    u_short unk654;
    u_short menuCameraDistance;
    u_short unk658;
    short unk65A;
    int unk65C;
    int unk660;
    u_int btSeqLbas[12];
    u_short chainAttackAnimationIds[12];
    u_int spSeqLbas[4];
    int unk6BC[4];
    u_short spSeqSizes[4];
    int unk6D4[2];
    int unk6DC;
    u_char unk6E0;
    u_char unk6E1;
    u_char unk6E2;
    u_char unk6E3;
    u_char unk6E4;
    u_char unk6E5;
    u_short unk6E6;
    short unk6E8;
    short unk6EA;
    short unk6EC;
    signed char unk6EE;
    signed char unk6EF;
    u_char unk6F0;
    signed char unk6F1;
    signed char unk6F2;
    u_char unk6F3;
    EdgeHighlight unk6F4;
    CVECTOR unk6F8;
    SVECTOR unk6FC;
    D_800F4538_unkC54 unk704;
    D_800F4538_unkC54 unkC54;
    u_short unk11A4[2][0xA0];
    u_short unk1424[0x140];
    u_short unk16A4[0xA0];
    SfxOverride unk17E4;
    SfxOverride unk17E8;
    SVECTOR unk17EC;
    SVECTOR unk17F4;
    signed char unk17FC;
    u_char unk17FD;
    u_char unk17FE;
    u_char unk17FF;
    u_short unk1800;
    u_char unk1802[2];
    TexMapAnimation unk1804[2];
    D_800F4538_unk180C unk180C[2];
    short unk1814;
    short unk1816;
    short unk1818;
    short unk181A;
    D_800F4538_unk181C unk181C[4];
    short unk183C;
    u_char unk183E[2];
    short unk1840;
    short unk1842;
    short unk1844;
    u_char unk1846;
    u_char unk1847;
    D_800F4538_unk1848 unk1848;
    u_char unk1860;
    u_char unk1861;
    u_char unk1862;
    u_char unk1863;
    D_800F4538_unk1864 unk1864;
    vs_TilePosition unk1868;
    void* unk187C;
    u_short unk1880[4][2];
    MATRIX unk1890[2];
    u_char unk18D0[2];
    u_short unk18D2;
    u_short unk18D4;
    u_short unk18D6;
    u_short unk18D8;
    char unk18DA[0x26];
} D_800F4538_t;

typedef struct {
    u_char nBones;
    u_char nVertexGroups;
    u_short nTriangles;
    u_short nQuads;
    u_short nOther;
    u_char actorSlot : 4;
    u_char unk8_4 : 1;
    u_char isWideTexture : 1;
    u_char unk8_6 : 1;
    u_char isDoubleClut : 1;
    u_char unk9_0 : 4;
    u_char material : 4;
    u_char unkA_0 : 7;
    u_char unkA_7 : 1;
    u_char nClutColors;
    u_char unkC;
    u_char unkD;
    u_char modelId;
    u_char texSlot;
    u_char clutSlotOffset;
    u_char unk11;
    u_char unk12;
    u_char unk13;
    int unk14;
    short unk18;
    short unk1A;
    WepModelOffsets* offsets;
    MATRIX unk20[4];
    SVECTOR unkBoneInfo[4];
    u_short palettes[7][64];
    u_short unk440[96];
    u_short unk500[96];
    u_char unk5C0;
    u_char unk5C1;
    u_short unk5C2;
    int unk5C4;
    int unk5C8;
    char unk5CC;
    char unk5CD;
    short unk5CE;
    int unk5D0;
    int unk5D4;
    void* unk5D8;
    int unk5DC;
    int unk5E0;
    int unk5E4;
} vs_WepModels;

typedef struct {
    D_800F45E0_unk0 unk0;
    MATRIX bones[5];
    SVECTOR unk10C;
    u_char unk114[0x18];
    u_short unk12C[16];
    u_short unk14C[16];
    CubeState cubeState;
} D_800F45E0_t;

/** Gets the start of the actor or object with the given id, or NULL if there is none. */
#define getEntityBase(actorSlot)                                                       \
    (D_800F4538[actorSlot] ? &D_800F4538[actorSlot]->unk0                              \
                         : (EntityBase*)&D_800F45E0[actorSlot]->unk0)

/** Gets the bones, which follow the start in both an actor and an object. */
#define getEntityBones(base) ((MATRIX*)((base) + 1))

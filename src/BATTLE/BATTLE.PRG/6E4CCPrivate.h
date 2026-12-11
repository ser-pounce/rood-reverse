#pragma once
#include "common.h"
#include "5BF94.h"
#include "6E4CC.h"
#include "hitEntity.h"
#include "src/SLUS_010.40/actions.h"
#include "tilePosition.h"

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

typedef struct {
    u_short unk0_0 : 5;
    u_short unk0_5 : 5;
    u_short unk0_10 : 6;
} D_800F5910_t;

typedef struct {
    u_int unk0_0 : 4;
    u_int unk0_4 : 28;
    short unk4;
    short unk6;
    short unk8;
    short unkA;
    u_int unkC;
    short unk10;
    short unk12;
    short unk14;
    short unk16;
} func_800DC888_t;

typedef struct {
    short animationCount;
    u_short dataOffset;
    int animationOffsets[0];
} PFileBlock1;

typedef struct {
    int scriptCount;
    u_short scriptOffsets[0];
} PFileBlock2;

typedef struct {
    u_char unk0;
    u_char unk1;
    u_char unk2;
    char unk3;
    u_char unk4[8];
} D_1F8003D0_t;

typedef struct {
    u_short unk0;
    u_short unk2;
    u_char unk4;
} D_80069C3C_t;

typedef struct {
    signed char dx : 2;
    signed char unk0_2 : 2;
    signed char dz : 2;
    signed char unk0_6 : 2;
} D_800F16EC_t;

typedef struct {
    u_int unk0 : 1;
    u_int unk1 : 1;
    u_int unk2 : 1;
    u_int unk3 : 1;
    u_int unk4 : 1;
    u_int unk5 : 1;
    u_int unk6 : 16;
    u_int unk22 : 10;
} func_800DCAA0_t2;

typedef struct {
    int unk0;
    u_int unk4_0 : 3;
    u_int unk4_3 : 2;
    u_int unk4_5 : 8;
    u_int unk4_13 : 16;
    u_int unk4_29 : 3;
    int unk8;
    u_int unkC_0 : 4;
    u_int unkC_4 : 3;
    u_int unkC_7 : 12;
    u_int unkC_19 : 8;
    u_int unkC_27 : 5;
    func_800DCAA0_t2 unk10;
} func_800DCAA0_t;

typedef struct {
    D_800F19CC_t2 unk0;
    char unk84C[0x180];
    func_800DCAA0_t unk9CC[3][16];
    u_char unkD8C[16][256];
    func_800DCAA0_t unk1D8C[16];
} func_800DEC88_t;

typedef struct {
    u_int unk0_0 : 1;
    u_int unk0_1 : 1;
    u_int unk0_2 : 1;
    u_int unk0_3 : 2;
    u_int unk0_5 : 1;
    u_int unk0_6 : 1;
    u_int unk0_7 : 1;
    u_int unk0_8 : 16;
    u_int unk0_24 : 8;
    u_int unk4;
} func_800DD604_t;

typedef struct {
    u_int unk0_0 : 1;
    u_int unk0_1 : 1;
    u_int unk0_2 : 1;
    u_int unk0_3 : 1;
    u_int unk0_4 : 1;
    u_int unk0_5 : 1;
    u_int unk0_6 : 2;
    u_int unk0_8 : 7;
    u_int unk0_15 : 5;
    u_int unk0_20 : 7;
    u_int unk0_27 : 1;
    u_int unk0_28 : 2;
    u_int unk0_30 : 1;
    u_int unk0_31 : 1;
} func_800DA1D4_t;

typedef struct {
    u_int unk0 : 1;
    u_int direction : 3;
    u_int clockwise : 1;
    u_int count : 7;
    u_int visited : 4;
    u_int stop : 1;
    u_int changed : 1;
    u_int cell : 4;
    u_int boundX : 5;
    u_int boundZ : 5;
} func_800E78F4_path_t;

typedef struct func_800E78F4_t {
    char unk0;
    u_char unk1;
    u_char unk2;
    u_char unk3;
    u_char unk4;
    u_char unk5;
    char unk6;
    u_char unk7;
    u_char unk8;
    u_char unk9;
    char unkA[3];
    u_char unkD;
    u_char unkE;
    u_char unkF;
    char unk10[3];
    u_char unk13;
    char unk14[2];
    int unk16 : 8;
    u_char unk17;
    u_char unk18;
    char unk19;
    u_char unk1A;
    u_char unk1B;
    u_char unk1C;
    char unk1D[3];
    u_char unk20;
    u_char unk21;
    u_char unk22;
    u_char unk23;
    u_char unk24;
    u_char unk25;
    u_char unk26;
    u_char unk27;
    char unk28;
    u_char unk29;
    char unk2A;
    u_char unk2B;
    u_char unk2C;
    u_char unk2D;
    char unk2E;
    u_char unk2F;
    u_char unk30;
    u_char unk31;
    u_char unk32;
    u_char unk33;
    vs_TilePosition unk34;
    vs_TilePosition unk38;
    vs_TilePosition unk3C;
    u_short unk40;
    short unk42;
    u_char unk44;
    u_char unk45;
    u_short unk46;
    vs_TilePosition unk48;
    SVECTOR unk4C;
    Actor* unk54;
    D_800F4538_t* unk58;
    vs_ActorStats* unk5C;
    SVECTOR* unk60;
    vs_TilePosition* unk64;
    int (*unk68)(struct func_800E78F4_t*);
    int (*unk6C)(struct func_800E78F4_t*);
    u_char unk70[8];
    u_char unk78[8];
    u_char unk80;
    u_char unk81;
    short unk82;
    char unk84[4];
    u_char unk88;
    u_char unk89;
    u_char unk8A;
    char unk8B;
    u_short unk8C;
    u_short unk8E;
    u_short unk90;
    u_short unk92;
    u_short unk94;
    char unk96[2];
    u_short unk98;
    u_short unk9A;
    int unk9C;
    char unkA0[4];
    u_int unkA4;
    int unkA8;
    u_int unkAC;
    u_short unkB0;
    u_char unkB2;
    u_char unkB3;
    int unkB4;
    short unkB8;
    u_short unkBA;
    short unkBC;
    short unkBE;
    u_short unkC0;
    u_short unkC2;
    int unkC4;
    u_int unkC8;
    vs_TilePosition unkCC;
    short unkD0;
    u_short unkD2;
    u_short unkD4;
    u_short unkD6;
    u_char unkD8;
    char unkD9[3];
    int unkDC;
    int unkE0;
    u_char unkE4;
    u_char unkE5;
    u_char unkE6;
    u_char unkE7;
    u_char unkE8;
    u_char unkE9;
    u_char unkEA;
    u_char unkEB;
    vs_TilePosition unkEC;
    char unkF0[4];
    u_char unkF4;
    char unkF5;
    u_char unkF6;
    char unkF7;
    u_short unkF8;
    u_char unkFA;
    u_char unkFB;
    char unkFC[4];
    u_char unk100;
    u_char unk101;
    u_char unk102;
    u_char unk103;
    u_char unk104;
    char unk105[3];
    vs_TilePosition unk108;
    u_char unk10C;
    char unk10D[3];
    vs_TilePosition unk110;
    u_short unk114;
    char unk116[2];
    u_char unk118[4];
    vs_TilePosition unk11C;
    u_int unk120;
    u_char unk124;
    char unk125;
    u_char unk126;
    char unk127;
    u_short unk128;
    u_char unk12A;
    u_char unk12B;
    char unk12C;
    u_char unk12D;
    u_char unk12E;
    signed char unk12F;
    signed char unk130;
    u_char unk131;
    char unk132[2];
    vs_TilePosition unk134;
    u_short unk138;
    u_short unk13A;
    u_short unk13C;
    char unk13E;
    u_char unk13F;
    func_800DCAA0_t unk140;
    char unk154[2];
    u_short unk156;
    short unk158;
    short unk15A;
    u_char unk15C;
    u_char unk15D;
    u_short unk15E;
    u_short unk160;
    u_short unk162;
    char unk164[4];
    vs_TilePosition unk168;
    char unk16C[4];
    vs_TilePosition unk170;
    SVECTOR unk174;
    int unk17C;
    int unk180;
    int unk184;
    short unk188;
    int unk18A : 16;
    struct func_800E78F4_t* unk18C;
    func_800E78F4_path_t unk190;
    int unk194;
    char unk198;
    u_char unk199;
    u_char unk19A;
    u_char unk19B;
    vs_TilePosition unk19C;
    struct func_800E78F4_t* unk1A0;
    func_800DA1D4_t unk1A4[16];
    u_int unk1E4[16];
    u_char unk224;
    u_char unk225;
    u_char unk226;
    u_char unk227;
    int unk228;
    func_800DCAA0_t* unk22C;
    func_800DD604_t unk230[6][4];
    func_800DCAA0_t unk2F0[16];
    func_800DCAA0_t* unk430[16];
    int unk470;
    char unk474[0xD];
    u_char unk481;
} func_800E78F4_t;

typedef int (*func_800E3D5C_t)(func_800E78F4_t*, int);

typedef struct {
    u_char unk0;
    u_char unk1;
    u_char unk2;
    u_char unk3;
    char unk4[4];
    u_char unk8;
    char unk9;
    u_char unkA;
    char unkB[2];
    u_char unkD;
    u_char unkE;
    char unkF;
    u_short unk10;
    u_char unk12;
    char unk13;
    int unk14;
    u_short unk18;
    char unk1A[2];
    func_800E78F4_t* unk1C;
    func_800E78F4_t* unk20;
    int unk24;
    Actor* unk28[4];
} D_800F58BC_t;

typedef struct {
    u_short unk0;
    u_char unk2;
    u_char unk3;
    int unk4;
    char unk8[2];
    u_char unkA;
    u_char unkB;
    short unkC;
    short unkE;
    short unk10;
    short unk12;
    u_char unk14;
    char unk15;
    u_char unk16;
    u_char unk17;
    short unk18;
    short unk1A;
    u_char unk1C;
} D_800F5920_t;

typedef struct {
    u_short x : 5;
    u_short z : 5;
    u_short unk0_10 : 5;
    u_short active : 1;
} D_800F58C8_t2;

typedef struct {
    D_800F58C8_t2 unk0[8];
} D_800F58C8_t;

void func_800D7890(int arg0);
VS_HIDDEN(func_800D7890);

void func_800D78B8(void);
VS_HIDDEN(func_800D78B8);

void func_800D78CC(void);
VS_HIDDEN(func_800D78CC);

int func_800D7BF8(void);
VS_HIDDEN(func_800D7BF8);

void func_800D7C5C(void);
VS_HIDDEN(func_800D7C5C);

int func_800D7CFC(void);
VS_HIDDEN(func_800D7CFC);

int func_800D7EF4(void);
VS_HIDDEN(func_800D7EF4);

void func_800D8060(PFile* arg0);
VS_HIDDEN(func_800D8060);

void func_800D7814(void);
VS_HIDDEN(func_800D7814);

void func_800D78F0(void);
VS_HIDDEN(func_800D78F0);

void func_800DC638(void);
VS_HIDDEN(func_800DC638);

void func_800E527C(int, int, int);
VS_HIDDEN(func_800E527C);

void func_800E4C1C(int, int);
VS_HIDDEN(func_800E4C1C);

void func_800E4C28(int, int);
VS_HIDDEN(func_800E4C28);

int func_800E5154(int);
VS_HIDDEN(func_800E5154);

void func_800E5998(void);
VS_HIDDEN(func_800E5998);

void func_800E6158(void);
VS_HIDDEN(func_800E6158);

int func_800E6178(Actor*, short);
VS_HIDDEN(func_800E6178);

short func_800E6694(int actorId);
VS_HIDDEN(func_800E6694);

void func_800E6700(int);
VS_HIDDEN(func_800E6700);

void func_800E68EC(int, int);
VS_HIDDEN(func_800E68EC);

void func_800E6B24(int);
VS_HIDDEN(func_800E6B24);

int func_800E6C34(SVECTOR*, SVECTOR*, SVECTOR*, int);
VS_HIDDEN(func_800E6C34);

void func_800E6F1C(void);
VS_HIDDEN(func_800E6F1C);

void func_800E7454(Actor*);
VS_HIDDEN(func_800E7454);

void func_800E7608(int);
VS_HIDDEN(func_800E7608);

int func_800E45B4(void);
VS_HIDDEN(func_800E45B4);

void func_800E511C(void);
VS_HIDDEN(func_800E511C);

void func_800E5308(void);
VS_HIDDEN(func_800E5308);

int getMainMenuLba(void);
VS_HIDDEN(getMainMenuLba);

int loadEffPurge(void);
VS_HIDDEN(loadEffPurge);

void func_800E685C(int, int, int);
VS_HIDDEN(func_800E685C);

void func_800E6898(D_800F45E0_t*);
VS_HIDDEN(func_800E6898);

void func_800E68A0(D_800F45E0_t*);
VS_HIDDEN(func_800E68A0);

void func_800E4BD8(int);
VS_HIDDEN(func_800E4BD8);

void func_800D6E24(func_800D2904_t*, void*);
VS_HIDDEN(func_800D6E24);

void func_800D6E44(func_800D2904_t*);
VS_HIDDEN(func_800D6E44);

void parsePfileBlock1(PFileBlock1*);
VS_HIDDEN(parsePfileBlock1);

void parsePfileSfxBank(void*);
VS_HIDDEN(parsePfileSfxBank);

void parsePfileSampleStream(void*);
VS_HIDDEN(parsePfileSampleStream);

void func_800D820C(int, int);
VS_HIDDEN(func_800D820C);

void func_800D821C(func_800E78F4_t*);
VS_HIDDEN(func_800D821C);

void func_800D8260(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800D8260);

int func_800D826C(func_800E78F4_t*);
VS_HIDDEN(func_800D826C);

void func_800D8280(func_800E78F4_t*);
VS_HIDDEN(func_800D8280);

void func_800D82A8(int);
VS_HIDDEN(func_800D82A8);

void func_800D82CC(func_800E78F4_t*);
VS_HIDDEN(func_800D82CC);

int func_800D836C(func_800E78F4_t*);
VS_HIDDEN(func_800D836C);

u_int func_800D8400(func_800E78F4_t*, int, int, int);
VS_HIDDEN(func_800D8400);

int func_800D85D8(func_800E78F4_t*);
VS_HIDDEN(func_800D85D8);

void func_800D8EF4(void);
VS_HIDDEN(func_800D8EF4);

void func_800D9538(void);
VS_HIDDEN(func_800D9538);

int func_800D954C(func_800E78F4_t*, vs_TilePosition);
VS_HIDDEN(func_800D954C);

int func_800D96C8(func_800E78F4_t*, vs_TilePosition, vs_TilePosition, int);
VS_HIDDEN(func_800D96C8);

int func_800D98E8(func_800E78F4_t*, int);
VS_HIDDEN(func_800D98E8);

int func_800D9B6C(func_800E78F4_t*, int);
VS_HIDDEN(func_800D9B6C);

void func_800D9DD8(func_800E78F4_t*);
VS_HIDDEN(func_800D9DD8);

int func_800D9E18(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800D9E18);

int func_800DA1D4(func_800E78F4_t*);
VS_HIDDEN(func_800DA1D4);

int func_800DA5CC(func_800E78F4_t*);
VS_HIDDEN(func_800DA5CC);

int func_800DA6A4(func_800E78F4_t*);
VS_HIDDEN(func_800DA6A4);

int func_800DA738(func_800E78F4_t*);
VS_HIDDEN(func_800DA738);

int func_800DAA6C(func_800E78F4_t*);
VS_HIDDEN(func_800DAA6C);

int func_800DAAD8(func_800E78F4_t*);
VS_HIDDEN(func_800DAAD8);

int func_800DAD9C(func_800E78F4_t*);
VS_HIDDEN(func_800DAD9C);

void func_800DAED0(void);
VS_HIDDEN(func_800DAED0);

int func_800DB0BC(func_800E78F4_t*);
VS_HIDDEN(func_800DB0BC);

int func_800DB370(func_800E78F4_t*, int, int, int);
VS_HIDDEN(func_800DB370);

int func_800DB4AC(func_800E78F4_t*, int);
VS_HIDDEN(func_800DB4AC);

void func_800DB5B0(func_800E78F4_t*);
VS_HIDDEN(func_800DB5B0);

void func_800DB5B8(func_800E78F4_t*, vs_TilePosition, int);
VS_HIDDEN(func_800DB5B8);

void func_800DB5DC(func_800E78F4_t*, vs_TilePosition, int);
VS_HIDDEN(func_800DB5DC);

void func_800DB5FC(func_800E78F4_t*);
VS_HIDDEN(func_800DB5FC);

int func_800DB61C(func_800E78F4_t*, int);
VS_HIDDEN(func_800DB61C);

int func_800DB74C(func_800E78F4_t*, int);
VS_HIDDEN(func_800DB74C);

void func_800DB7B4(func_800E78F4_t*);
VS_HIDDEN(func_800DB7B4);

void func_800DB820(func_800E78F4_t*);
VS_HIDDEN(func_800DB820);

int func_800DB8AC(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DB8AC);

u_int func_800DB93C(func_800E78F4_t*, vs_TilePosition, int, vs_TilePosition);
VS_HIDDEN(func_800DB93C);

int func_800DBA4C(func_800E78F4_t*);
VS_HIDDEN(func_800DBA4C);

int func_800DBA88(func_800E78F4_t*);
VS_HIDDEN(func_800DBA88);

int func_800DBB2C(func_800E78F4_t*, vs_TilePosition*, int);
VS_HIDDEN(func_800DBB2C);

int func_800DBB98(func_800E78F4_t*);
VS_HIDDEN(func_800DBB98);

int D_800DBC0C(func_800E78F4_t*);
VS_HIDDEN(D_800DBC0C);

int func_800DBC60(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DBC60);

int func_800DBCB4(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DBCB4);

int func_800DBD80(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DBD80);

void func_800DBF00(func_800E78F4_t*);
VS_HIDDEN(func_800DBF00);

void func_800DBFE4(func_800E78F4_t*);
VS_HIDDEN(func_800DBFE4);

void func_800DC0D0(void);
VS_HIDDEN(func_800DC0D0);

void func_800DC19C(func_800E78F4_t*);
VS_HIDDEN(func_800DC19C);

void func_800DC210(func_800E78F4_t*, int);
VS_HIDDEN(func_800DC210);

int func_800DC284(int, int, int, int);
VS_HIDDEN(func_800DC284);

void func_800DC2E0(func_800DCAA0_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DC2E0);

void func_800DC30C(short*, short*, int, int);
VS_HIDDEN(func_800DC30C);

void func_800DC344(func_800E78F4_t*, func_800DCAA0_t*);
VS_HIDDEN(func_800DC344);

void func_800DC3CC(func_800E78F4_t*);
VS_HIDDEN(func_800DC3CC);

void func_800DC3E8(vs_ActorStats*, vs_ActorStats*);
VS_HIDDEN(func_800DC3E8);

void func_800DC424(func_800DC888_t*);
VS_HIDDEN(func_800DC424);

int func_800DC484(int, int);
VS_HIDDEN(func_800DC484);

int func_800DC48C(int, int);
VS_HIDDEN(func_800DC48C);

void func_800DC4F0(func_800DCAA0_t*, vs_Action*);
VS_HIDDEN(func_800DC4F0);

void func_800DC574(func_800E78F4_t*, int);
VS_HIDDEN(func_800DC574);

void func_800DC784(func_800E78F4_t*, int);
VS_HIDDEN(func_800DC784);

void func_800DC810(D_800F19CC_t2*);
VS_HIDDEN(func_800DC810);

void func_800DEEFC(func_800E78F4_t*, int);
VS_HIDDEN(func_800DEEFC);

void func_800DFA54(int, int, int, vs_TilePosition*);
VS_HIDDEN(func_800DFA54);

int func_800DFBCC(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800DFBCC);

int func_800E0678(func_800E78F4_t*, int);
VS_HIDDEN(func_800E0678);

int func_800E0918(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800E0918);

void func_800E0A68(func_800E78F4_t*, int);
VS_HIDDEN(func_800E0A68);

void func_800E1238(func_800E78F4_t*, int);
VS_HIDDEN(func_800E1238);

void func_800E1388(func_800E78F4_t*, vs_TilePosition, int, u_int);
VS_HIDDEN(func_800E1388);

void func_800E153C(func_800E78F4_t*, int);
VS_HIDDEN(func_800E153C);

void func_800E1764(func_800E78F4_t*, int);
VS_HIDDEN(func_800E1764);

int func_800E1BB8(func_800E78F4_t*, vs_TilePosition, u_int, int);
VS_HIDDEN(func_800E1BB8);

void func_800E1EAC(func_800E78F4_t*, vs_TilePosition, u_int);
VS_HIDDEN(func_800E1EAC);

void func_800E23AC(func_800E78F4_t*);
VS_HIDDEN(func_800E23AC);

int func_800E24EC(func_800E78F4_t*, int);
VS_HIDDEN(func_800E24EC);

int func_800E2B2C(func_800E78F4_t*, int);
VS_HIDDEN(func_800E2B2C);

void func_800E2CCC(func_800E78F4_t*);
VS_HIDDEN(func_800E2CCC);

void func_800E3600(func_800E78F4_t*, u_int, int);
VS_HIDDEN(func_800E3600);

int func_800E3C30(func_800E78F4_t*, int, int, func_800E3D5C_t);
VS_HIDDEN(func_800E3C30);

int func_800E3C3C(func_800E78F4_t*, int, int, func_800E3D5C_t);
VS_HIDDEN(func_800E3C3C);

int func_800E3C48(func_800E78F4_t*, int, func_800E3D5C_t);
VS_HIDDEN(func_800E3C48);

int func_800E3D5C(func_800E78F4_t*, func_800E3D5C_t);
VS_HIDDEN(func_800E3D5C);

int func_800E3EAC(func_800E78F4_t*, int, int, func_800E3D5C_t);
VS_HIDDEN(func_800E3EAC);

int func_800E3FF4(func_800E78F4_t*, int, int, func_800E3D5C_t);
VS_HIDDEN(func_800E3FF4);

int func_800E40F0(func_800E78F4_t*, int, func_800E3D5C_t);
VS_HIDDEN(func_800E40F0);

int func_800E4180(func_800E78F4_t*, int, int, int);
VS_HIDDEN(func_800E4180);

void func_800E4288(void*, int);
VS_HIDDEN(func_800E4288);

int func_800E42D4(int, int);
VS_HIDDEN(func_800E42D4);

int func_800E42E0(vs_TilePosition);
VS_HIDDEN(func_800E42E0);

int func_800E42EC(int, int);
VS_HIDDEN(func_800E42EC);

int func_800E4318(int, int);
VS_HIDDEN(func_800E4318);

int func_800E4320(int, int);
VS_HIDDEN(func_800E4320);

void func_800E4358(func_800E78F4_t*);
VS_HIDDEN(func_800E4358);

int func_800E437C(SVECTOR*, SVECTOR*, int, u_int);
VS_HIDDEN(func_800E437C);

int func_800E44E8(SVECTOR*, SVECTOR*, int, int);
VS_HIDDEN(func_800E44E8);

int func_800E45D4(int);
VS_HIDDEN(func_800E45D4);

u_int func_800E45F4(vs_TilePosition, vs_TilePosition);
VS_HIDDEN(func_800E45F4);

int func_800E4624(SVECTOR*, SVECTOR*, int, int);
VS_HIDDEN(func_800E4624);

u_int func_800E4660(int, int, int);
VS_HIDDEN(func_800E4660);

int func_800E4690(vs_TilePosition, int);
VS_HIDDEN(func_800E4690);

int func_800E4764(func_800E78F4_t*, int*, int*);
VS_HIDDEN(func_800E4764);

int func_800E47E4(func_800E78F4_t*, u_int);
VS_HIDDEN(func_800E47E4);

void func_800E48A8(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800E48A8);

void func_800E48F8(func_800E78F4_t*);
VS_HIDDEN(func_800E48F8);

void func_800E4904(func_800E78F4_t*);
VS_HIDDEN(func_800E4904);

u_int func_800E49D8(func_800E78F4_t*, u_int, int, int);
VS_HIDDEN(func_800E49D8);

void func_800E4B10(func_800E78F4_t*);
VS_HIDDEN(func_800E4B10);

void func_800E4B18(func_800E78F4_t*);
VS_HIDDEN(func_800E4B18);

void func_800E4B2C(func_800E78F4_t*, int);
VS_HIDDEN(func_800E4B2C);

void func_800E4B70(func_800E78F4_t*, int);
VS_HIDDEN(func_800E4B70);

void func_800E4BB8(func_800E78F4_t*);
VS_HIDDEN(func_800E4BB8);

void func_800E4BE0(int);
VS_HIDDEN(func_800E4BE0);

void func_800E4C8C(func_800E78F4_t*);
VS_HIDDEN(func_800E4C8C);

void func_800E4CE8(func_800E78F4_t*);
VS_HIDDEN(func_800E4CE8);

int func_800E4CF4(func_800E78F4_t*, func_800DCAA0_t*, int);
VS_HIDDEN(func_800E4CF4);

int func_800E4DF8(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800E4DF8);

void func_800E4F14(func_800E78F4_t*);
VS_HIDDEN(func_800E4F14);

int func_800E4FB0(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800E4FB0);

void func_800E4FE0(func_800E78F4_t*, int);
VS_HIDDEN(func_800E4FE0);

void func_800E5030(func_800E78F4_t*, int);
VS_HIDDEN(func_800E5030);

void func_800E50A0(func_800E78F4_t*, int, int);
VS_HIDDEN(func_800E50A0);

void func_800E50C8(void);
VS_HIDDEN(func_800E50C8);

void func_800E5100(void);
VS_HIDDEN(func_800E5100);

void func_800E5110(void);
VS_HIDDEN(func_800E5110);

void func_800E5240(int);
VS_HIDDEN(func_800E5240);

void func_800E6098(void);
VS_HIDDEN(func_800E6098);

void func_800E65DC(void);
VS_HIDDEN(func_800E65DC);

void func_800E678C(func_800E78F4_t*);
VS_HIDDEN(func_800E678C);

void func_800E6828(func_800E78F4_t*);
VS_HIDDEN(func_800E6828);

void func_800E6958(func_800DCAA0_t**, int, int);
VS_HIDDEN(func_800E6958);

int func_800E6A6C(int, int, int, int);
VS_HIDDEN(func_800E6A6C);

void func_800E7370(func_800E78F4_t*);
VS_HIDDEN(func_800E7370);

extern PFile D_800EC4BC;
VS_HIDDEN(D_800EC4BC);

extern void (*D_800F16BC[])(void);
VS_HIDDEN(D_800F16BC);

extern signed char D_800F16E0[3][4];
VS_HIDDEN(D_800F16E0);

extern D_800F16EC_t D_800F16EC[8];
VS_HIDDEN(D_800F16EC);

extern int D_800F16F4;
VS_HIDDEN(D_800F16F4);

// Avoids breaking .bss order
#ifndef VS_6E4CC_INCLUDE
extern void* pfileBuf;
VS_HIDDEN(pfileBuf);

extern int D_800F5684;
VS_HIDDEN(D_800F5684);

extern effectExec effectRenderers[8];
VS_HIDDEN(effectRenderers);
#endif

extern func_800E78F4_t* D_800F5878[16];
VS_HIDDEN(D_800F5878);

extern u_short (*D_800F58B8)[32];
VS_HIDDEN(D_800F58B8);

extern D_800F58BC_t* D_800F58BC;
VS_HIDDEN(D_800F58BC);

extern u_int* D_800F58C0;
VS_HIDDEN(D_800F58C0);

extern int D_800F58C4;
VS_HIDDEN(D_800F58C4);

extern D_800F58C8_t* D_800F58C8;
VS_HIDDEN(D_800F58C8);

extern u_char* D_800F58CC;
VS_HIDDEN(D_800F58CC);

extern u_short (*D_800F58D0)[32];
VS_HIDDEN(D_800F58D0);

extern int D_800F58D4;
VS_HIDDEN(D_800F58D4);

extern D_800F58C8_t* D_800F58D8;
VS_HIDDEN(D_800F58D8);

extern int D_800F58E0;
VS_HIDDEN(D_800F58E0);

extern int D_800F590C;
VS_HIDDEN(D_800F590C);

extern D_800F5910_t* D_800F5910;
VS_HIDDEN(D_800F5910);

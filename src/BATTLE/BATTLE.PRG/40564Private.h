#pragma once
#include "common.h"
#include "40564.h"

MpdTile* func_800A8D64(SVECTOR* arg0, int arg1);
VS_HIDDEN(func_800A8D64);

int func_800A8E84(D_800F4538_t* actor, SVECTOR* position);
VS_HIDDEN(func_800A8E84);

int func_800A8FD4(D_800F4538_t*, SVECTOR*);
VS_HIDDEN(func_800A8FD4);

int func_800A91DC(u_int arg0, u_int arg1, int arg2);
VS_HIDDEN(func_800A91DC);

inline int func_800A92B8(u_int arg0, u_int arg1);
VS_HIDDEN(func_800A92B8);

int func_800A9378(int, int, int, int);
VS_HIDDEN(func_800A9378);

int func_800A9530(D_800F4538_t*, SVECTOR*);
VS_HIDDEN(func_800A9530);

void moveActorToTile(int, vs_TilePosition*, int, int);
VS_HIDDEN(moveActorToTile);

void moveActorToCoordinate(int, SVECTOR*, int, int);
VS_HIDDEN(moveActorToCoordinate);

void slideActorToTile(int, vs_TilePosition*, int);
VS_HIDDEN(slideActorToTile);

void turnActorToFaceTile(int, vs_TilePosition*, int);
VS_HIDDEN(turnActorToFaceTile);

void func_800A9D24(int, SVECTOR*, int);
VS_HIDDEN(func_800A9D24);

void slideActorToCoordinate(int, SVECTOR*, int);
VS_HIDDEN(slideActorToCoordinate);

void turnActorToRelativeFacing(int, short, int);
VS_HIDDEN(turnActorToRelativeFacing);

void turnActorToFacing(int, short, int);
VS_HIDDEN(turnActorToFacing);

void func_800A9F64(int, SVECTOR*, int);
VS_HIDDEN(func_800A9F64);

void func_800A9FD0(int, SVECTOR*, int);
VS_HIDDEN(func_800A9FD0);

void func_800AA454(int, vs_TilePosition*, int);
VS_HIDDEN(func_800AA454);

void func_800AA600(int, SVECTOR*, int);
VS_HIDDEN(func_800AA600);

void func_800AA620(int, SVECTOR*, int);
VS_HIDDEN(func_800AA620);

void func_800AA698(int, SVECTOR*, int);
VS_HIDDEN(func_800AA698);

void func_800AA850(int, short, int);
VS_HIDDEN(func_800AA850);

void func_800AA8D0(int, short, int);
VS_HIDDEN(func_800AA8D0);

void setActorScale(int, SVECTOR*, int);
VS_HIDDEN(setActorScale);

void func_800AACDC(void);
VS_HIDDEN(func_800AACDC);

int func_800AAD4C(int, int, int, int);
VS_HIDDEN(func_800AAD4C);

int func_800AAE9C(D_800F4538_t* actor);
VS_HIDDEN(func_800AAE9C);

void func_800AB098(D_800F4538_t* actor, int index, int frame);
VS_HIDDEN(func_800AB098);

void func_800AB2AC(int arg0);
VS_HIDDEN(func_800AB2AC);

void func_800AB358(int index, u_char* script);
VS_HIDDEN(func_800AB358);

void func_800AB788(D_800F4538_t* actor, D_800F45E0_t* object, int arg2);
VS_HIDDEN(func_800AB788);

void func_800AB9A4(void*);
VS_HIDDEN(func_800AB9A4);

int func_800AC0D4(u_char* arg0, u_char* arg1, int arg2);
VS_HIDDEN(func_800AC0D4);

int func_800AC168(u_short* colors, int count, int amount, int mode, u_short* reference);
VS_HIDDEN(func_800AC168);

void fadeActor(int, int);
VS_HIDDEN(fadeActor);

void func_800AC440(D_800F4538_t* arg0, int arg1, int arg2);
VS_HIDDEN(func_800AC440);

void func_800AC500(D_800F4538_t* arg0);
VS_HIDDEN(func_800AC500);

void processActorMove(int arg0, D_800F4538_t* arg1);
VS_HIDDEN(processActorMove);

void func_800AC690(int, D_800F4538_t*);
VS_HIDDEN(func_800AC690);

void func_800ACF54(D_800F4538_t*);
VS_HIDDEN(func_800ACF54);

void func_800AD62C(int actorId, int* pan, int* volume, UNUSED int arg3);
VS_HIDDEN(func_800AD62C);

typedef struct func_800AAE9C {
    u_char unk0;
    u_char unk1;
} func_800AAE9C_t;

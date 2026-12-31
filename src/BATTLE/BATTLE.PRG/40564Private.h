#pragma once
#include "common.h"
#include "40564.h"

MpdTile* getWalkableTileAtPosition(SVECTOR*, int);
int func_800A8E84(vs_ShpModel* actor, SVECTOR* position);
int func_800A8FD4(vs_ShpModel*, SVECTOR*);
int func_800A91DC(u_int arg0, u_int arg1, int arg2);
inline int func_800A92B8(u_int arg0, u_int arg1);
int func_800A9378(int, int, int, int);
int func_800A9530(vs_ShpModel*, SVECTOR*);
void moveActorToTile(int, vs_TilePosition*, int, int);
void moveActorToCoordinate(int, SVECTOR*, int, int);
void slideActorToTile(int, vs_TilePosition*, int);
void turnActorToFaceTile(int, vs_TilePosition*, int);
void func_800A9D24(int, SVECTOR*, int);
void slideActorToCoordinate(int, SVECTOR*, int);
void turnActorToRelativeFacing(int, short, int);
void turnActorToFacing(int, short, int);
void func_800A9F64(int, SVECTOR*, int);
void func_800A9FD0(int, SVECTOR*, int);
void func_800AA454(int, vs_TilePosition*, int);
void func_800AA600(int, SVECTOR*, int);
void func_800AA620(int, SVECTOR*, int);
void func_800AA698(int, SVECTOR*, int);
void func_800AA850(int, short, int);
void func_800AA8D0(int, short, int);
void setActorScale(int, SVECTOR*, int);
void func_800AACDC(void);
int func_800AAD4C(int, int, int, int);
int func_800AAE9C(vs_ShpModel* actor);
void func_800AB098(vs_ShpModel* actor, int index, int frame);
void func_800AB2AC(int arg0);
void func_800AB358(int index, u_char* script);
void func_800AB788(vs_ShpModel* actor, Cube* object, int arg2);
void func_800AB9A4(void*);
int func_800AC0D4(u_char* arg0, u_char* arg1, int arg2);
void fadeActor(int, int);
void func_800AC440(vs_ShpModel* arg0, int arg1, int arg2);
void func_800AC500(vs_ShpModel* arg0);
void processActorMove(int arg0, vs_ShpModel* arg1);
void func_800AC690(int, vs_ShpModel*);
void func_800ACF54(vs_ShpModel*);
void getActorSfxPanVolume(int, int*, int*, UNUSED int);

typedef struct func_800AAE9C {
    u_char unk0;
    u_char unk1;
} func_800AAE9C_t;

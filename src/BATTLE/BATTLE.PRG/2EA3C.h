#pragma once
#include "mpd.h"

typedef struct {
    signed char unk0;
    signed char unk1;
    signed char unk2;
    char unk3;
    short unk4;
    short unk6;
} D_800F1BB0_t;

typedef struct {
    int x;
    int y;
} vs_GeomOffset;

typedef struct {
    SVECTOR pos;
    CVECTOR color;
} SkyboxVertex;

typedef struct {
    u_char v0;
    u_char v1;
    u_char v2;
    u_char pad;
} SkyboxTri;

typedef struct {
    SkyboxVertex vertices[34];
    SkyboxTri tris[64];
} Skybox;

vs_RoomName* vs_battle_initSceneAndGetRoomNames(void*);
void vs_battle_getGeomOffset(vs_GeomOffset*);
void vs_battle_setGeomOffset(vs_GeomOffset*);

typedef struct {
    u_short flags;
    short depthOffset;
    int pos[3];
    int rot[3];
    u_int meshOffset;
    MATRIX matrix;
} GeometryObject;

typedef struct {
    int count;
    GeometryObject objects[0];
} GeometrySection;

typedef struct {
    u_int triCount;
    u_int quadCount;
} MeshHeader;

typedef struct {
    short x0;
    short y0;
    short z0;
    signed char dx1;
    signed char dy1;
    signed char dz1;
    signed char dx2;
    signed char dy2;
    signed char dz2;
    u_char r0;
    u_char g0;
    u_char b0;
    u_char code;
    u_char r1;
    u_char g1;
    u_char b1;
    u_char u2;
    u_char r2;
    u_char g2;
    u_char b2;
    u_char v2;
    u_char u0;
    u_char v0;
    u_short clut;
    u_char u1;
    u_char v1;
    u_short tpage;
} MpdTriangle;

typedef struct {
    short x0;
    short y0;
    short z0;
    signed char dx1;
    signed char dy1;
    signed char dz1;
    signed char dx2;
    signed char dy2;
    signed char dz2;
    u_char r0;
    u_char g0;
    u_char b0;
    u_char code;
    u_char r1;
    u_char g1;
    u_char b1;
    u_char u2;
    u_char r2;
    u_char g2;
    u_char b2;
    u_char v2;
    u_char u0;
    u_char v0;
    u_short clut;
    u_char u1;
    u_char v1;
    u_short tpage;
    signed char dx3;
    signed char dy3;
    signed char dz3;
    u_char u3;
    u_char r3;
    u_char g3;
    u_char b3;
    u_char v3;
} MpdQuad;

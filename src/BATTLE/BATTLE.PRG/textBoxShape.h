#pragma once
#include "common.h"

typedef struct {
    u_char vertexCount;
    u_char tailCount;
    u_char outlineCount;
    u_char quadCount;
} TextBoxShape;

typedef struct {
    u_char from;
    u_char to;
    u_char vertexCount;
    u_char quadCount;
} TextBoxShapeTail;

typedef struct {
    u_char v0;
    u_char v1;
    u_char v2;
    u_char v3;
} TextBoxShapeQuad;

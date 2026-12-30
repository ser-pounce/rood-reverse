#pragma once
#include <sys/types.h>

typedef struct {
    u_char x;
    u_char y;
    u_char z;
    u_char shape : 3;
    u_char angle : 5;
} vs_Range;

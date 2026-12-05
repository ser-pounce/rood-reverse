#pragma once
#include <stddef.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>

static inline u_long get_mode(int dfe, int dtd, int tpage)
{
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}

#pragma once
#include "tilePosition.h"
#include <sys/types.h>
#include <libgte.h>

typedef struct {
    vs_TilePosition tile;
    SVECTOR position;
} vs_ActorPosition;

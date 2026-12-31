#pragma once
#include <sys/types.h>

typedef struct {
    u_char x;
    u_char surface;
    u_char z;
    // The meaning of the last byte depends on the record: the layer in an actor's
    // current tile, the facing (1/256 turn) in a placement, the actor in an AI target
    // tile, the result in a path search
    u_char extra;
} __attribute__((aligned(4))) vs_TilePosition;

typedef union {
    vs_TilePosition fields;
    u_int value;
} vs_TileWord;

// A tile is often handled as a single 32-bit word: it is cleared by storing -1 (all
// bytes 0xFF, "no tile"), and the sign bit of the word is tested to tell a set tile from
// the cleared one. The matching build does these with a word cast; NON_MATCHING builds
// use well-defined C instead.
#define VS_TILE_EQ(a, b)                                                               \
    ((a).x == (b).x && (a).surface == (b).surface && (a).z == (b).z                  \
        && (a).extra == (b).extra)

#ifdef NON_MATCHING
#define VS_TILE_CLEAR(tile) \
    ((tile) = (vs_TilePosition) { 0xFF, 0xFF, 0xFF, 0xFF })
#define VS_TILE_IS_SET(tile) ((tile).extra < 0x80)
#else
#define VS_TILE_CLEAR(tile) (*(int*)&(tile) = -1)
#define VS_TILE_IS_SET(tile) (*(int*)&(tile) >= 0)
#endif

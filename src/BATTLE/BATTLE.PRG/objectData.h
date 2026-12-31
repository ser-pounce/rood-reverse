#pragma once
#include <sys/types.h>
#include <libgte.h>
#include "tilePosition.h"

enum ObjectDataType {
    objectDataNone,
    objectDataLoadShp,
    objectDataParseShp,
    objectDataLoadWep,
    objectDataParseWep,
    // 5: undefined
    objectDataCube = 6,
    objectDataLoadSeq,
    objectDataParseSeq,
    objectDataLoadEtm,
};

enum SeqType {
    seqTypeActor,
    seqTypeEffect,
    seqTypeEffectTextured,
    seqTypeChainAbility,
    seqTypeBreakArt,
    seqTypeSpecialAttack,
};

typedef struct {
    u_char dataType;
    signed char index;
    short modelId;
    void* unk4;
    u_long dataAddr;
    vs_TilePosition unkC;
    union {
        u_char actorSlot;
        u_char cubeType;
        u_char seqType;
    } param;
    char unk11;
    u_char material;
    u_char variant;
} vs_ObjectData;

int vs_battle_getEmptyObjectDataSlot(void);
int vs_battle_populateDataSlot(vs_ObjectData*);
int vs_battle_processObjectDataQueue(void);

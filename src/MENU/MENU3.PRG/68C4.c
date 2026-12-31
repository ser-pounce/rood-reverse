#include "common.h"
#include "src/SLUS_010.40/memory.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/2842C.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/44F14.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/battleUnk.h"
#include "src/BATTLE/BATTLE.PRG/objectData.h"
#include "src/MENU/MAINMENU.PRG/224.h"

static int isTwoHandedWeaponCategory(int);
static void populateDataSlot(int wepId, int material);

int loadObjectData(int category, int wepId, int material)
{
    UNUSED int _[6];
    int i;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[1];

    switch (vs_battle_loadObjectDataState) {
    case 0:
        if (category == 0) {

            vs_battle_unloadWep(1);

            if ((i = wepId) && isTwoHandedWeaponCategory(temp_s1->unk5B1)) {
                vs_battle_unloadWep(0);
                func_800FA3FC(10);
            }
        } else {
            if (category != temp_s1->unk5B1) {
                func_800FA3FC(category);
            }

            vs_battle_unloadWep(0);

            if (vs_battle_wepModels[3] && isTwoHandedWeaponCategory(category)) {
                vs_battle_unloadWep(1);
            }
        }

        populateDataSlot(wepId, material);
        func_8009D934(1, 0, 1);

        ++vs_battle_loadObjectDataState;
        break;

    case 1:
        if ((vs_battle_processObjectDataQueue() == 0) && (temp_s1->animationId == 1)) {
            func_800FA2CC();

            ++vs_battle_loadObjectDataState;
        }
        break;

    case 2:
        func_800F9E0C();
        func_800F9A78(0);
        func_800F9CB0();

        temp_s1->unk0.weaponDrawn = 0;

        vs_battle_setActorAnimation(1, 1, 0, 0);
        func_800AFA28(temp_s1, &temp_s1->unkC54, 1);
        vs_main_memcpy(&temp_s1->unk704, &temp_s1->unkC54, sizeof temp_s1->unk704);

        for (i = 0; i < 2; ++i) {
            if (vs_battle_wepModels[2 + i] != NULL) {
                vs_battle_wepModels[2 + i]->unk11 = 0;
            }
        }

        func_8009D934(1, 1, 1);

        ++vs_battle_loadObjectDataState;
        break;

    case 3:
        if (temp_s1->animationId == 101) {
            vs_battle_loadObjectDataState = 0;
            return 0;
        }

        break;
    }
    return 1;
}

static int isTwoHandedWeaponCategory(int category)
{
    if (category < 3) {
        return 0;
    }

    if (category == 8) {
        return 1;
    }

    return category & 1;
}

static void populateDataSlot(int wepId, int material)
{
    vs_ObjectData objData;
    int index;
    int var_a3;

    if (wepId == 0) {
        return;
    }

    index = 0;

    if (wepId < 96) {
        var_a3 = 240;
    } else {
        index = 1;
        var_a3 = 241;
    }

    objData.dataType = objectDataLoadWep;
    objData.index = index;
    objData.modelId = wepId;
    objData.unk4 = vs_battle_characterState->attachmentBuffers[index];
    objData.param.actorSlot = 0;
    objData.unk11 = var_a3;
    objData.material = material;

    vs_battle_populateDataSlot(&objData);
}

VS_HIDDEN(loadObjectData);

#include "common.h"
#include "9258.h"
#include "src/BATTLE/BATTLE.PRG/2842C.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/actor.h"
#include "src/BATTLE/BATTLE.PRG/entity.h"
#include "src/BATTLE/BATTLE.PRG/objectData.h"
#include "src/MENU/MAINMENU.PRG/224.h"

int loadObject(int arg0)
{
    UNUSED int _[6];
    vs_ShpModel* new_var = vs_battle_shpModels[0];

    if (arg0 == 1) {
        vs_battle_unloadWep(1);
        func_800FA2CC();
        return 0;
    }

    switch (vs_battle_loadObjectDataState) {
    case 0:
        if (new_var->unk5B1 == 10) {
            return 0;
        }

        vs_battle_unloadWep(0);
        func_800FA3FC(10);

        ++vs_battle_loadObjectDataState;
        break;

    case 1:
        if (vs_battle_processObjectDataQueue() == 0) {

            func_800FA2CC();

            vs_battle_loadObjectDataState = 0;
            return 0;
        }

        break;
    }

    return 1;
}

VS_HIDDEN(loadObject);

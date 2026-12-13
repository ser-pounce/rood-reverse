#include "common.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/BATTLE/BATTLE.PRG/30DB0.h"
#include "src/BATTLE/BATTLE.PRG/battleUi.h"
#include "src/BATTLE/BATTLE.PRG/battleUnk.h"
#include "src/BATTLE/BATTLE.PRG/camera.h"
#include "src/MENU/MAINMENU.PRG/224.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "scratch.h"
#include <libgpu.h>

extern int ashleyYOffset;
extern int ashleyRenderState;

enum ashleyRenderMode {
    ashleyRenderModeRender,
    ashleyRenderModeInit,
    ashleyRenderModeRestore
};

/**
 * Responsible for rendering 3D model.
 *
 * @param mode
 * - ashleyRenderModeInit Called when entering menu
 *
 * - ashleyRenderModeRender Called each frame while in menu
 *
 * - ashleyRenderModeRestore Called when leaving menu
 */
static void renderAshley(int mode)
{
    static int render = 0;
    static char skipFrame = 0;

    static int projectionDistance;
#ifdef ITEMMENU
    static UNUSED int _[3];
#else
    static UNUSED int _;
#endif
    static MATRIX viewMatrixBackup;
    static vs_Camera cameraBackup;

    int yOffset;
    vs_Camera* camera = &vs_scratch.camera;

    switch (mode) {
    case ashleyRenderModeRender:
        yOffset = ashleyYOffset;

        switch (ashleyRenderState) {
        case 0:
            if (yOffset < 10) {
                ashleyYOffset = ++yOffset;
            }

            yOffset = 128 - vs_battle_rowAnimationSteps[10 - yOffset];
            break;

        case 1:
            if (yOffset > 0) {
                ashleyYOffset = --yOffset;
            }

            yOffset = vs_battle_rowAnimationSteps[yOffset];
            break;

        case 2:
            if (yOffset < 10) {
                ashleyYOffset = ++yOffset;
            } else {
                ashleyRenderState = 0;
            }

            yOffset = vs_battle_rowAnimationSteps[10 - yOffset] + 128;
            break;

        case 3:
            if (yOffset > 0) {
                ashleyYOffset = --yOffset;
            }

            yOffset = 608 - yOffset * 48;
            break;
        }

        if (skipFrame != 0) {
            skipFrame = 0;
            return;
        }

        if (render != 0) {
            int scaledDistance;
            int offsetX;
            int offsetZ;
            int cameraDistance = D_800F4538[1]->menuCameraDistance;

            setVector(&camera->lookAt, ((-rsin(0xB00) * yOffset) >> 8) * cameraDistance,
                -(D_800F4538[1]->menuCameraHeightOffset << 0xB),
                ((rcos(0xB00) * yOffset) >> 8) * cameraDistance);

            scaledDistance = cameraDistance * 4;
            offsetX = rcos(0xB00) * scaledDistance;

            camera->position.vx = camera->lookAt.vx + offsetX;
            camera->position.vy = camera->lookAt.vy;

            offsetZ = rsin(0xB00) * scaledDistance;

            setVector(&camera->angles, 0, 0, 0);
            camera->farClip = 0x1000;
            camera->position.vz = camera->lookAt.vz + offsetZ;

            func_8007ACB0();
            func_800F9EB8(&vs_scratch.viewMatrix);
        }
        break;

    case ashleyRenderModeInit:
        if (render == 0) {
            ashleyYOffset = 0;
            ashleyRenderState = 2;
            skipFrame = 1;
            render = 1;
            projectionDistance = vs_main_projectionDistance;

            vs_battle_setProjectionDistance(512);

            viewMatrixBackup = ((vs_Scratch*)((void*)camera - 0x34))->viewMatrix;
            cameraBackup = *camera;
            setVector(&camera->angles, 0, 0, 0);
            camera->farClip = 0x1000;

            func_8007ACB0();
            vs_mainMenu_setBackgroundRenderPriority(2046, 128);
            func_800F9A24(0);
        }
        break;

    case ashleyRenderModeRestore:
        if (render != 0) {

            func_800F9E0C();
            vs_mainMenu_setBackgroundRenderPriority(-4, 128);
            vs_battle_setProjectionDistance(projectionDistance);

            ((vs_Scratch*)((void*)camera - 0x34))->viewMatrix = viewMatrixBackup;
            *camera = cameraBackup;
            render = 0;
        }

        break;
    }
}

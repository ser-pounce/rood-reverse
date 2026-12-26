#include "common.h"
#include "4D8.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/BATTLE/BATTLE.PRG/146C.h"
#include "src/BATTLE/BATTLE.PRG/2EA3C.h"
#include "src/BATTLE/BATTLE.PRG/5BF94.h"
#include "src/BATTLE/BATTLE.PRG/menuState.h"
#include "src/BATTLE/BATTLE.PRG/mpd.h"
#include "src/MENU/MAINMENU.PRG/2D10.h"
#include "src/MENU/MAINMENU.PRG/58EC.h"
#include "src/MENU/MAINMENU.PRG/C48.h"
#include "src/include/uiTexture.h"
#include "build/assets/MENU/MENU5.PRG/connectingMaps.h"
#include "build/assets/MENU/MENU5.PRG/doors.h"
#include "build/assets/MENU/MENU5.PRG/mapNames.h"
#include "build/assets/MENU/MENU5.PRG/paling.h"
#include "build/src/include/lbas.h"
#include "gpu.h"
#include "insertTPage.h"
#include "scratch.h"
#include <libetc.h>
#include <abs.h>

static int loadArmFile(void);
static int menuManager(void);
static void snapMapToRoom(vs_Scene* scene, int roomIndex);
static void scaleRoomVertices(vs_Scene* scene, int factor);
static int getCurrentRoomIndex(vs_Scene* scene);
static void updateRoomIndex(int searchForward);
static void setCenterpoint(vs_Scene* scene, int roomIndex);
static void smoothMapToCenterpoint(vs_Scene* scene);
static void renderScreen(void);
static void setCamera(void);
static int mapSelectionMenu(int arg0);
static void renderMap(vs_Scene* arg0);
static int renderRoom(int arg0, void* arg1, int arg2, int arg3);
static void buildYawMatrix(MATRIX* arg0, short arg1);
static void buildPitchMatrix(MATRIX* arg0, short arg1);
static void darkenBackground(void);
static void applyPalingScreenEffect(void);

/**
 * Renders the map controls based on availability.
 */
static void drawUIControls(void);

/**
 * Unclear special rendering.
 */
static void func_80107630(int x, int y, int arg2);

/**
 * Prepends a line to the ot at the top of the scratch memory.
 */
static void insertLine(int x0, int y0, int x1, int y1);

/**
 * Renders the rotated compass.
 */
static void renderCompass(int x, int y, int angle);

/**
 * Used to render the compass elements.
 */
static void computeRotatedRect(int x, int y, int w, int h, int angle);

/**
 * Adds a label to the label list.
 *
 * @param type 0 == door, 1 == connecting map.
 */
static void addMapLabel(int x, int y, int type, int doorId);

/**
 * Enumerates and renders the map label list.
 */
static void renderMapLabels(void);

/**
 * Some sort of flag retrieval, related to func_80107630.
 */
static int func_8010839C(int arg0, int arg1, int arg2);

/**
 * Renders icons that require size control, unlike renderDefaultIcon.
 */
static void renderIcon(int id, int x, int y);

/**
 * Sets or clears the action at the top of the menu.
 */
static void setNextAction(int display)
{
    if (display != 0) {
        vs_mainMenu_setMenuCommand(menuActionMenu);
        vs_mainMenu_hideMenu = 0;
        return;
    }

    vs_mainMenu_setMenuCommand(menuActionNone);
    vs_mainMenu_hideMenu = 1;
}

/**
 * Renders icon from default texpage. In practice only used with
 * Ashley's current position icon == 0.
 */
static void renderDefaultIcon(int id, int xy, int brightness, u_long* nextPrim)
{
    if (nextPrim == 0) {
        nextPrim = vs_scratch.frontOt;
    }

    vs_battle_setSpriteDefaultTexPage(128, xy, vs_uiWH(mapCurrentLocation), nextPrim)[4] =
        ((id + vs_uiU(mapCurrentLocation) / 16) << 4)
        | vs_uiGetUV0Clut(0, vs_uiV(mapCurrentLocation), mapCurrentLocation);

    ((u_long*)vs_scratch.nextPrim)[-4] = (int)(brightness | 0x64000000);
}

static int currentMapRow = -1;

/**
 * Sets up the map selection menu.
 *
 * @param currentMap Packed value:
 *
 * - Bits 0-6: Current map ID
 *
 * - Bit 7: Disables highlighting the current map
 */
static void configureMapMenu(int rowCount, int currentMap, char const* menuText[])
{
    int rowTypes[rowCount];
    int i;
    int cursorMemory;

    if (currentMapRow == -1) {
        currentMapRow = currentMap;
    }

    for (i = 0; i < rowCount; ++i) {
        rowTypes[i] = 0;
    }

    if (!(currentMap & 0x80)) {
        if (currentMapRow < rowCount) {
            rowTypes[currentMapRow] |= rowTypeEmphasized;
        }
    }

    currentMap &= 0x7F;

    if ((rowCount < 9) || (currentMap < 8)) {
        menuCursorRow(vsSubmenuMap) = currentMap;
        menuCursorPage(vsSubmenuMap) = 0;
    } else if (currentMap >= (rowCount - 8)) {
        menuCursorRow(vsSubmenuMap) = currentMap - (rowCount - 9);
        menuCursorPage(vsSubmenuMap) = rowCount - 9;
    } else {
        menuCursorRow(vsSubmenuMap) = 4;
        menuCursorPage(vsSubmenuMap) = currentMap - 4;
    }

    cursorMemory = vs_main_settings.cursorMemory;
    vs_main_settings.cursorMemory = 1;

    vs_mainmenu_setMenuRows(
        rowCount, menuRowInfo(vsSubmenuMap, 1, 0), menuText, rowTypes);

    vs_main_settings.cursorMemory = cursorMemory;
}

/**
 * Processes user input in the map selection menu.
 *
 * @return Negative if user cancels, or the selected row.
 */
static int mapSelection(void)
{
    int row = vs_mainmenu_getSelectedRow();

    if (row < -1) {
        vs_mainMenu_clearMenuExcept(5);
    } else if (row >= 0) {
        vs_mainMenu_enterSubmenu(menuCursorRow(vsSubmenuMap), 1);
    }

    return row;
}

static void setMenuItemMapName(char* mapName, char fontColor)
{
    vs_MenuItem* menuItem = vs_battle_setMenuItem(menuItemsLevel1, menuStartX,
        menuSubtitleY, menuTitleWidth, menuItemBgTeal, mapName);

    menuItem->state = menuItemStateSlideRightEdge;
    menuItem->targetPosition = menuTitleX;
    menuItem->highlighted = 1;
    menuItem->fontColor = fontColor;
}

/**
 * Clears all rows except the title, unused.
 */
static UNUSED void clearMenu(void) { vs_mainMenu_clearMenuExcept(5); }

static void menuReady(void) { vs_mainmenu_ready(); }

static int loadMapBackground(int arg0)
{
    static vs_CdQueueSlot* slot;
    static u_short* buf;
    static int state;

    if (arg0 != 0) {
        vs_CdFile cdFile;
        cdFile.lba = VS_MAPBG_BIN_LBA;
        cdFile.size = VS_MAPBG_BIN_SIZE;
        slot = vs_main_allocateCdQueueSlot(&cdFile);
        buf = vs_main_allocHeapR(VS_MAPBG_BIN_SIZE);
        vs_main_cdEnqueue(slot, buf);
        state = 0;
        return 0;
    }
    switch (state) {
    case 0:
        if (slot->state == 4) {
            vs_main_freeCdQueueSlot(slot);
            vs_main_loadClut(buf, 3, 0, 256);
            vs_battle_renderImage(vs_getXY(640, 256), buf + 256, vs_getWH(160, 240));
            vs_mainMenu_setBackgroundRenderPriority(-4, 128);
            state = 1;
        }
        return 0;
    case 1:
        vs_main_freeHeapR(buf);
        return 1;
    default:
        return 0;
    }
}

int vs_menu5_exec(u_char* state)
{
    enum state { init = 3 };

    static int armfileLoadDelay;
    static int armFileLoaded;
    static int D_80108D38;
    static u_long* menuBgBackup;
    static UNUSED int _;
    static RECT menuBgBackRects[2];

    switch (*state) {
    case init:
        currentMapRow = -1;
        menuBgBackup = vs_main_allocHeapR(0xB600);
        menuBgBackRects[0].x = 768;
        menuBgBackRects[0].y = 227;
        menuBgBackRects[0].w = 256;
        menuBgBackRects[0].h = 1;
        (&menuBgBackRects[1])->x = 672;
        (&menuBgBackRects[1])->y = 256;
        (&menuBgBackRects[1])->w = 96;
        (&menuBgBackRects[1])->h = 240;

        StoreImage(&menuBgBackRects[0], menuBgBackup);
        StoreImage(&menuBgBackRects[1], menuBgBackup + 128);
        loadMapBackground(1);

        *state = 4;
        break;

    case 4:
        if (loadMapBackground(0) == 0) {
            break;
        }

        *state = 5;

        vs_mainMenu_toggleBackgroundFade(1);

        armfileLoadDelay = 8;
        armFileLoaded = 0;
        // Fallthrough

    case 5:
        if (armFileLoaded == 0) {
            armFileLoaded = loadArmFile();
        }

        if (armfileLoadDelay != 0) {
            --armfileLoadDelay;
            break;
        } else if (armFileLoaded) {
            func_8008A4DC(0);
            func_800CB654(1);

            D_800EB9B0 = 0x200000;
            *state = 6;
        } else {
            break;
        }

        // Fallthrough

    case 6:
        *state += vs_mainmenu_ready();
        break;

    case 7:
        D_80108D38 = menuManager();

        if (D_80108D38 != 0) {
            vs_mainMenu_setBackgroundRenderPriority(-4, 128);
            func_800CB654(0);

            D_800EB9B0 = 0;

            func_8008A4DC(1);
            vs_mainMenu_setMenuCommand(menuActionNone);
            vs_mainMenu_clearMenuExcept(vs_mainMenu_menuItemIds_none);

            armfileLoadDelay = 10;
            *state = 8;
        }

        break;

    case 8:
        vs_mainMenu_toggleBackgroundFade(0);
        *state = 9;
        break;

    case 9:
        if (vs_mainMenu_backgroundFadeStep == 0) {

            menuBgBackRects[0].x = 640;
            menuBgBackRects[0].y = 256;
            menuBgBackRects[0].w = 32;
            menuBgBackRects[0].h = 240;

            (&menuBgBackRects[1])->x = 768;
            (&menuBgBackRects[1])->y = 256;
            (&menuBgBackRects[1])->w = 32;
            (&menuBgBackRects[1])->h = 240;

            ClearImage(menuBgBackRects, 0, 0, 0);
            ClearImage(&menuBgBackRects[1], 0, 0, 0);
            vs_main_loadClut((u_short*)menuBgBackup, 3, 0, 0x100);
            vs_battle_renderImage(0x010002A0, menuBgBackup + 0x80, 0xF00060);

            *state = 10;
        }
        break;

    case 10:
        if (D_80108D38 == 2) {
            vs_battle_menuState.currentMenu = 6;
        }

        vs_main_freeHeapR(menuBgBackup);

        vs_mainMenu_hideMenu = 0;
        *state = 0;
        return 1;
    }
    return 0;
}

#ifndef NON_MATCHING
#include "src/BATTLE/BATTLE.PRG/battleUiTables.h"
#endif

static vs_CdFile const sceneArmFiles[] = { { VS_DUMMY_ARM_LBA, VS_DUMMY_ARM_SIZE },
    { VS_SCEN001_ARM_LBA, VS_SCEN001_ARM_SIZE },
    { VS_SCEN002_ARM_LBA, VS_SCEN002_ARM_SIZE },
    { VS_SCEN003_ARM_LBA, VS_SCEN003_ARM_SIZE },
    { VS_SCEN004_ARM_LBA, VS_SCEN004_ARM_SIZE },
    { VS_SCEN005_ARM_LBA, VS_SCEN005_ARM_SIZE },
    { VS_SCEN006_ARM_LBA, VS_SCEN006_ARM_SIZE },
    { VS_SCEN007_ARM_LBA, VS_SCEN007_ARM_SIZE },
    { VS_SCEN008_ARM_LBA, VS_SCEN008_ARM_SIZE },
    { VS_SCEN009_ARM_LBA, VS_SCEN009_ARM_SIZE },
    { VS_SCEN010_ARM_LBA, VS_SCEN010_ARM_SIZE },
    { VS_SCEN011_ARM_LBA, VS_SCEN011_ARM_SIZE },
    { VS_SCEN012_ARM_LBA, VS_SCEN012_ARM_SIZE },
    { VS_SCEN013_ARM_LBA, VS_SCEN013_ARM_SIZE },
    { VS_SCEN014_ARM_LBA, VS_SCEN014_ARM_SIZE },
    { VS_SCEN015_ARM_LBA, VS_SCEN015_ARM_SIZE },
    { VS_SCEN016_ARM_LBA, VS_SCEN016_ARM_SIZE },
    { VS_SCEN017_ARM_LBA, VS_SCEN017_ARM_SIZE },
    { VS_SCEN018_ARM_LBA, VS_SCEN018_ARM_SIZE },
    { VS_SCEN019_ARM_LBA, VS_SCEN019_ARM_SIZE },
    { VS_SCEN020_ARM_LBA, VS_SCEN020_ARM_SIZE },
    { VS_SCEN021_ARM_LBA, VS_SCEN021_ARM_SIZE },
    { VS_SCEN022_ARM_LBA, VS_SCEN022_ARM_SIZE },
    { VS_SCEN023_ARM_LBA, VS_SCEN023_ARM_SIZE },
    { VS_SCEN024_ARM_LBA, VS_SCEN024_ARM_SIZE },
    { VS_SCEN025_ARM_LBA, VS_SCEN025_ARM_SIZE },
    { VS_SCEN026_ARM_LBA, VS_SCEN026_ARM_SIZE },
    { VS_SCEN027_ARM_LBA, VS_SCEN027_ARM_SIZE },
    { VS_SCEN028_ARM_LBA, VS_SCEN028_ARM_SIZE },
    { VS_SCEN029_ARM_LBA, VS_SCEN029_ARM_SIZE },
    { VS_SCEN030_ARM_LBA, VS_SCEN030_ARM_SIZE },
    { VS_SCEN031_ARM_LBA, VS_SCEN031_ARM_SIZE } };

static int const ashleyIconBrightness[] = { 0x00404040, 0x00505050, 0x00606060,
    0x00707070, 0x00808080, 0x00808080, 0x00808080, 0x00808080, 0x00808080, 0x00808080,
    0x00808080, 0x00808080, 0x00707070, 0x00606060, 0x00505050, 0x00404040 };

// Junk? Same values are used elsewhere for gradient lerping.
static UNUSED int const D_80102C40[] = { 0x006B4100, 0x006C8219, 0x00663040, 0x00203840,
    0x00330500, 0x00262801, 0x00200808, 0x00081010 };

static u_short mapNames[] = {
#include "build/assets/MENU/MENU5.PRG/mapNames.vsString"
};

static int menuState;
static int currentRoomIndex;
static int backgroundBrightness;
static int menuFramesCounter;
static int geomOffsetX;
static int geomOffsetY;
static int isCurrentScene;
static int cameraDistance;
static int currentScene;
static int chosenMap;
static int isPaling;
static int triggerHideUi;
static int currentSceneRow;
static int hideUi;
static vs_RoomName* roomNamesTable;
static short menuCommandsState;
static short uiAnimationState;
static UNUSED short _1[2];
static SVECTOR cameraAngles;
static SVECTOR cameraPos;
static SVECTOR centerPoint;
static vs_CdQueueSlot* sceneCdQueueSlot;
static void* armFileBuff;
static int sceneRowIdMap[32];
static int quitState;
static int mapLabelY;
static UNUSED int _2[2];

/**
 *
 *
 * @return True if arm file is loaded.
 */
static int loadArmFile(void)
{

    vs_main_stateFlags.mapPaling[0] = 1;

    if (vs_battle_sceneBuffer == NULL) {
        int paling;

        if (vs_main_mapStatus.roomFlags[1] & 0x800000) {
            vs_main_mapStatus.roomFlags[1] |= 0x400000;
        }

        triggerHideUi = 0;
        hideUi = 0;

        vs_main_bzero(&cameraAngles, sizeof cameraAngles);
        vs_main_bzero(&cameraPos, sizeof cameraPos);

        cameraAngles.vx = 568;
        currentRoomIndex = 0;
        cameraAngles.vz = cameraAngles.vy = 2048 - (u_short)VS_SCRATCH->camera.angles.vy;

        currentScene = vs_battle_getCurrentSceneId();

        if (currentScene >= 32) {
            currentScene = 0;
        }

        paling = vs_main_stateFlags.mapPaling[currentScene];

        currentSceneRow = currentScene;
        menuState = 0;
        backgroundBrightness = 128;
        menuFramesCounter = 0;
        geomOffsetX = -384;
        geomOffsetY = 0;
        quitState = 1;
        cameraDistance = ONE * 3 / 16;
        menuCommandsState = 5;
        uiAnimationState = 0;
        isPaling = paling;

        vs_battle_sceneBuffer = vs_main_allocHeapR(sceneArmFiles[currentScene].size);
        sceneCdQueueSlot = vs_main_allocateCdQueueSlot(&sceneArmFiles[currentScene]);
        vs_main_cdEnqueue(sceneCdQueueSlot, vs_battle_sceneBuffer);

        return 0;
    }

    if (sceneCdQueueSlot->state != CdQueueStateLoaded) {
        return 0;
    }

    vs_main_freeCdQueueSlot(sceneCdQueueSlot);

    roomNamesTable = vs_battle_initSceneAndGetRoomNames(vs_battle_sceneBuffer);

    vs_battle_setRoomsUnk0(vs_battle_sceneBuffer);
    scaleRoomVertices(vs_battle_sceneBuffer, 4);

    currentRoomIndex = getCurrentRoomIndex(vs_battle_sceneBuffer);

    snapMapToRoom(vs_battle_sceneBuffer, currentRoomIndex);
    SetFogNear(768, vs_main_projectionDistance);
    SetFarColor(0, 0, 0);
    setMenuItemMapName((char*)&mapNames[mapNames[currentScene]], 1);

    return 1;
}

/**
 * Processes most of the menu's logic including input.
 *
 * @return int
 */
static int menuManager(void)
{
    enum state {
        init,
        processInput,
        displayMapMenu,
        quit,
        initNewMap,
        waitForMapAnimation
    };

    int var_s2;
    int roomIndex;
    int new_var2;

    SetFarColor(0, 0, 0);

    mapLabelY = 188;
    roomIndex = currentRoomIndex;

    if (vs_main_buttonsPressed.all & PADselect) {
        triggerHideUi ^= 1;
    }

    if (vs_main_stateFlags.mapPaling[currentScene] != 0) {
        vs_mainMenu_setBackgroundRenderPriority(2046, 128);
    } else {
        vs_mainMenu_setBackgroundRenderPriority(2046, (backgroundBrightness + 128) / 2);
    }

    if (menuState != 1) {
        menuCommandsState = 5;
    }

    switch (menuState) {
    case init:
        if (backgroundBrightness > 32) {
            backgroundBrightness -= 16;
            geomOffsetX += 64;
        } else {
            vs_battle_initTextBox(0, 0, 60, 224, 16, 1, 60, 224);
            vs_battle_setTextBox(0, roomNamesTable[currentRoomIndex].name);
            ++menuState;
        }

        renderScreen();
        break;

    case processInput:
        var_s2 = 0;

        if (triggerHideUi != hideUi) {
            hideUi = triggerHideUi;
            setNextAction(triggerHideUi == 0);
        }

        if (vs_main_buttonsPressed.all & PADRright) {
            var_s2 = 5;

            vs_main_playSfxDefault(0x7E, 5);

            menuState = displayMapMenu;

            if (hideUi != 0) {
                hideUi = 0;
                setNextAction(1);
            }

            mapSelectionMenu(1);

        } else if (vs_main_buttonsPressed.all & (PADRup | PADRdown)) {

            vs_main_playSfxDefault(0x7E, 6);

            if (vs_main_buttonsPressed.all & PADRup) {
                quitState = 2;
            }

            menuState = quit;

            vs_battle_dismissTextBox(0);

        } else if (vs_main_stateFlags.mapPaling[currentScene] != 0) {
            var_s2 = 5;
        } else {
            int lStickX;
            int lStickY;

            if ((lStickX = vs_main_stickPosBuf.lStickX - 128, ABS(lStickX)) > 64
                || (lStickY = vs_main_stickPosBuf.lStickY - 128, ABS(lStickY) > 64)) {

                var_s2 = 3;

                if ((vs_main_stickPosBuf.lStickX - 128) < -64) {
                    cameraAngles.vy -= 64;
                } else if ((vs_main_stickPosBuf.lStickX - 128) > 64) {
                    cameraAngles.vy += 64;
                }

                if ((vs_main_stickPosBuf.lStickY - 128) < -64) {
                    cameraAngles.vx += 64;
                } else if ((vs_main_stickPosBuf.lStickY - 128) > 64) {
                    cameraAngles.vx -= 64;
                }

                if (cameraAngles.vx >= 0) {
                    if (cameraAngles.vx > 1024) {
                        cameraAngles.vx = 1024;
                    }
                } else {
                    cameraAngles.vx = 0;
                }

            } else {
                if (vs_main_buttonsPreviousState & PADL2) {
                    int rstickX;
                    int rstickY;

                    var_s2 = 3;

                    if ((rstickX = vs_main_stickPosBuf.rStickX - 128, ABS(rstickX) > 64)
                        || (rstickY = vs_main_stickPosBuf.rStickY - 128,
                            ABS(rstickY) > 64)) {
                        if ((vs_main_stickPosBuf.rStickX - 128) < -64) {
                            cameraAngles.vy -= 64;
                        } else if ((vs_main_stickPosBuf.rStickX - 128) > 64) {
                            cameraAngles.vy += 64;
                        }
                        if ((vs_main_stickPosBuf.rStickY - 128) < -64) {
                            cameraAngles.vx += 64;
                        } else if ((vs_main_stickPosBuf.rStickY - 128) > 64) {
                            cameraAngles.vx -= 64;
                        }
                        if (cameraAngles.vx < 0) {
                            cameraAngles.vx = 0;
                            // dummy assignment to break deduplication optimization around
                            // line 184
                        } else if ((lStickX = cameraAngles.vx) > 1024) {
                            cameraAngles.vx = 1024;
                        }
                    } else {
                        if (vs_main_buttonsPreviousState & PADLleft) {
                            cameraAngles.vy -= 64;
                        } else if (vs_main_buttonsPreviousState & PADLright) {
                            cameraAngles.vy += 64;
                        }
                        if ((vs_main_buttonsPreviousState & PADLdown)
                            && (cameraAngles.vx > 0)) {
                            cameraAngles.vx -= 64;
                        } else if ((vs_main_buttonsPreviousState & PADLup)
                                   && (cameraAngles.vx < 1024)) {
                            cameraAngles.vx += 64;
                        }
                    }
                } else if (vs_main_buttonsPreviousState & PADR2) {
                    int rstickX;
                    int rstickY;

                    var_s2 = 2;

                    if ((rstickX = vs_main_stickPosBuf.rStickX - 128, ABS(rstickX) > 64)
                        || (rstickY = vs_main_stickPosBuf.rStickY - 128,
                            ABS(rstickY) > 64)) {

                        if ((vs_main_stickPosBuf.rStickY - 128) < -0x40) {
                            cameraDistance -= ONE / 256;
                        } else if ((vs_main_stickPosBuf.rStickY - 128) > 64) {
                            cameraDistance += ONE / 256;
                        }

                        if (cameraDistance < ONE / 8) {
                            cameraDistance = ONE / 8;
                        } else if (cameraDistance > ONE / 4) {
                            cameraDistance = ONE / 4;
                        }

                    } else {
                        if (vs_main_buttonsPreviousState & PADLup
                            && (cameraDistance > ONE / 8)) {
                            cameraDistance -= ONE / 256;
                        } else if ((vs_main_buttonsPreviousState & PADLdown)
                                   && (cameraDistance < ONE / 4)) {
                            cameraDistance += ONE / 256;
                        }
                    }
                } else if (vs_main_buttonsPreviousState & PADstart) {

                    geomOffsetX = 0;
                    geomOffsetY = 0;
                    cameraDistance = ONE * 3 / 16;
                    cameraAngles.vx = 0x238;
                    cameraAngles.vy = 0x800 - (u_short)VS_SCRATCH->camera.angles.vy;
                    currentRoomIndex = getCurrentRoomIndex(vs_battle_sceneBuffer);

                    snapMapToRoom(vs_battle_sceneBuffer, currentRoomIndex);

                } else {
                    int rstickX;
                    int rstickY;

                    if ((rstickX = vs_main_stickPosBuf.rStickX - 128, ABS(rstickX) > 64)
                        || (rstickY = vs_main_stickPosBuf.rStickY - 128,
                            ABS(rstickY) > 64)) {

                        if (rstickX < -64) {
                            geomOffsetX -= 4;
                        } else if (rstickX > 64) {
                            geomOffsetX += 4;
                        }

                        if ((vs_main_stickPosBuf.rStickY - 128) < -64) {
                            geomOffsetY -= 4;
                        } else if ((vs_main_stickPosBuf.rStickY - 128) > 64) {
                            geomOffsetY += 4;
                        }

                        if (geomOffsetY < -80) {
                            geomOffsetY = -80;
                        } else if (geomOffsetY > 80) {
                            geomOffsetY = 80;
                        }

                        if (geomOffsetX < -96) {
                            geomOffsetX = -96;
                        } else if (geomOffsetX > 96) {
                            geomOffsetX = 96;
                        }

                    } else {
                        if ((vs_main_buttonsPreviousState & PADLup)
                            && (geomOffsetY > -80)) {
                            geomOffsetY -= 4;
                        } else if ((vs_main_buttonsPreviousState & PADLdown)
                                   && (geomOffsetY < 80)) {
                            geomOffsetY += 4;
                        }

                        if ((vs_main_buttonsPreviousState & PADLleft)
                            && (geomOffsetX > -96)) {
                            geomOffsetX -= 4;
                        } else if ((vs_main_buttonsPreviousState & PADLright)
                                   && (geomOffsetX < 96)) {
                            geomOffsetX += 4;
                        }
                    }

                    if ((vs_main_buttonsPreviousState & (PADL1 | PADR1))
                        != (PADL1 | PADR1)) {

                        if (vs_main_buttonRepeat & 8) {
                            updateRoomIndex(1);
                            setCenterpoint(vs_battle_sceneBuffer, currentRoomIndex);
                        } else if (vs_main_buttonRepeat & 4) {
                            updateRoomIndex(-1);
                            setCenterpoint(vs_battle_sceneBuffer, currentRoomIndex);
                        }
                    }

                    if (roomIndex != currentRoomIndex) {
                        vs_battle_setTextBox(0, roomNamesTable[currentRoomIndex].name);
                    }
                }
            }
        }

        menuCommandsState = var_s2;

        renderScreen();
        break;

    case displayMapMenu:
        renderScreen();

        chosenMap = new_var2 = mapSelectionMenu(0);

        if (new_var2 == -1) {
            break;
        } else if (new_var2 == -3) {

            menuState = quit;
            quitState = 2;

            vs_battle_dismissTextBox(0);

        } else if (new_var2 == -2) {
            menuState = processInput;

            setMenuItemMapName((char*)&mapNames[mapNames[currentScene]],
                currentScene == currentSceneRow);
        } else {

            isPaling = vs_main_stateFlags.mapPaling[currentScene];
            currentScene = sceneRowIdMap[new_var2];
            menuState = initNewMap;

            armFileBuff = vs_main_allocHeapR(sceneArmFiles[currentScene].size);
            sceneCdQueueSlot = vs_main_allocateCdQueueSlot(&sceneArmFiles[currentScene]);
            vs_main_cdEnqueue(sceneCdQueueSlot, armFileBuff);
        }
        break;

    case quit:
        uiAnimationState = 2;

        if (backgroundBrightness >= 128) {
            vs_main_freeHeapR(vs_battle_sceneBuffer);

            vs_battle_sceneBuffer = NULL;
            return quitState;
        }

        backgroundBrightness += 16;
        geomOffsetX += 64;

        renderScreen();
        break;

    case initNewMap:
        geomOffsetX += 64;

        if ((sceneCdQueueSlot->state == CdQueueStateLoaded) && (geomOffsetX >= 384)) {

            isPaling = 0;

            vs_main_freeCdQueueSlot(sceneCdQueueSlot);
            vs_main_freeHeapR(vs_battle_sceneBuffer);

            vs_battle_sceneBuffer = vs_main_allocHeapR(sceneArmFiles[currentScene].size);

            vs_main_memcpy(
                vs_battle_sceneBuffer, armFileBuff, sceneArmFiles[currentScene].size);
            vs_main_freeHeapR(armFileBuff);

            roomNamesTable = vs_battle_initSceneAndGetRoomNames(vs_battle_sceneBuffer);

            vs_battle_setRoomsUnk0(vs_battle_sceneBuffer);
            scaleRoomVertices(vs_battle_sceneBuffer, 4);

            currentRoomIndex = getCurrentRoomIndex(vs_battle_sceneBuffer);

            snapMapToRoom(vs_battle_sceneBuffer, currentRoomIndex);
            vs_battle_setTextBox(0, roomNamesTable[currentRoomIndex].name);

            geomOffsetX = -384;
            geomOffsetY = 0;
            menuState = waitForMapAnimation;
        }

        renderScreen();
        break;

    case waitForMapAnimation:
        geomOffsetX += 64;

        if (geomOffsetX >= 0) {
            menuState = processInput;
        }

        renderScreen();
        break;
    }

    ++menuFramesCounter;

    smoothMapToCenterpoint(vs_battle_sceneBuffer);

    return 0;
}

static u_short connectingMaps[] = {
#include "build/assets/MENU/MENU5.PRG/connectingMaps.vsString"
};
static u_short doors[] = {
#include "build/assets/MENU/MENU5.PRG/doors.vsString"
};

/**
 * Updates the whole screen.
 */
static void renderScreen(void)
{
    static u_short paling[] = {
#include "build/assets/MENU/MENU5.PRG/paling.vsString"
    };

    DR_STP* stp;
    vs_Scratch* pScratch = VS_SCRATCH;
    vs_Flags* flags;
    int scene;

    drawUIControls();

    stp = pScratch->nextPrim;

    SetDrawStp(stp, 1);
    AddPrim(pScratch->depthOt + 0x1FFC, stp++);

    flags = &vs_main_stateFlags;
    scene = currentScene;

    do {
    } while (0);

    pScratch->nextPrim = stp;

    if (flags->mapPaling[scene] != 0) {
        applyPalingScreenEffect();
        vs_battle_setTextBox(0, (char*)&paling[paling[0]]);
        return;
    }

    setCamera();
    darkenBackground();

    if (isPaling == 0) {
        renderMap(vs_battle_sceneBuffer);
    }
}

/**
 * Applies the current camera values.
 */
static void setCamera(void)
{
    SVECTOR sp10;
    MATRIX sp18;
    MATRIX sp38;

    cameraPos.vx =
        (((rsin(cameraAngles.vy) * cameraDistance) / ONE) * rcos(cameraAngles.vx)) / ONE;
    cameraPos.vz =
        (((rcos(cameraAngles.vy) * -cameraDistance) / ONE) * rcos(cameraAngles.vx)) / ONE;
    cameraPos.vy = (rsin(cameraAngles.vx) * -cameraDistance) / ONE;

    buildYawMatrix(&sp18, cameraAngles.vy);
    buildPitchMatrix(&sp38, cameraAngles.vx);
    func_80041C68(&sp38, &sp18);

    applyVector(&sp10, cameraPos.vx, cameraPos.vy, cameraPos.vz, = -);

    ApplyMatrix(&sp18, &sp10, (VECTOR*)sp38.t);
    SetRotMatrix(&sp18);
    SetTransMatrix(&sp38);
}

/**
 * Manages map selection.
 *
 * @return The selected map if user has chosen, -2 if there are no maps
 * for some reason, -1 otherwise.
 */
static int mapSelectionMenu(int initialize)
{
    enum state { init, getSelection };

    static int state;
    static int selectedMap;

    char const* menuText[64];
    int mapCount;
    int currentMap;
    int i;
    int areaVisited;

    if (initialize != 0) {
        state = init;
        selectedMap = 0;
    }

    switch (state) {
    case init:
        currentMap = 0;

        for (i = 1, mapCount = 0; i < 32; ++i) {

            areaVisited = vs_main_mapStatus.areaFlags[i >> 5] & (1 << (i & 0x1F));

            if (areaVisited) {

                sceneRowIdMap[mapCount] = i;
                menuText[mapCount * 2] = (char*)&mapNames[mapNames[i]];
                menuText[mapCount * 2 + 1] = NULL;

                if (currentScene == i) {
                    currentMap = mapCount;
                }

                ++mapCount;
            }
        }

        if (mapCount == 0) {
            return -2;
        }

        if (currentSceneRow == 0) {
            currentMap = 0x80;
        }

        configureMapMenu(mapCount, currentMap, menuText);

        ++state;
        break;

    case getSelection:
        selectedMap = mapSelection();

        if (selectedMap != -1) {
            return selectedMap;
        }

        break;
    }

    return -1;
}

/**
 * Unused, purpose unclear.
 */
static UNUSED void func_8010467C(int* data)
{
    int count;
    int i;
    int* ptr;

    ptr = data + 1;
    count = *data;

    for (i = 0; i < count; ++i) {
        *ptr = 1;
        ptr += 3;
    }
}

static struct {
    int x;
    int y;
} compassBounds[4];

static struct {
    short x;
    short y;
    short type;
    short id;
} mapLabels[8];

static int mapLabelCount;

/**
 * Enumerates and renders visited rooms.
 */
static void renderMap(vs_Scene* scene)
{
    int roomCount;
    int i;
    vs_Room* room;
    int* new_var;
    vs_GeomOffset prevOffset;
    vs_GeomOffset tmpOffset;

    tmpOffset.x = geomOffsetX + 0x90;
    tmpOffset.y = geomOffsetY + 0x88;

    vs_battle_getGeomOffset(&prevOffset);
    vs_battle_setGeomOffset(&tmpOffset);

    mapLabelCount = 0;
    new_var = &scene->roomCount;
    roomCount = *new_var;
    room = (vs_Room*)scene;
    room = scene->rooms;

    for (i = 0; i < roomCount; ++i, ++room) {
        if (room->visited != 0) {
            renderRoom(i, room->dataAddress, room->zoneId, room->mapId);
        }
    }

    renderMapLabels();
    vs_battle_setGeomOffset(&prevOffset);
}

static int renderRoom(int roomIndex, void* roomData, int arg2, int arg3)
{
    CVECTOR colorIn;
    CVECTOR colorOut0;
    CVECTOR colorOut1;
    int sp28[4];
    long sp38;
    long sp3C;
    u_char* var_s3;
    int i;
    int j;
    POLY_G3* polyG3;
    POLY_G4* polyG4;
    LINE_G2* lineG2;
    TILE* tile;
    int const* new_var;

    short (*var_s1)[4] = VS_SCRATCH_AT(void*, 0x100);
    int elementCount = *(int*)roomData;
    roomData += 4;

    for (i = 0; i < elementCount; ++i) {
        u_int v0 = RotTransPers(roomData, (long*)var_s1[i], &sp38, &sp3C);
        var_s1[i][2] = v0;
        v0 -= 0x40;
        var_s1[i][3] = sp38;

        if (v0 >= 0x7BF) {
            return 0;
        }

        roomData += 8;
    }

    if (roomIndex == currentRoomIndex) {
        colorIn.r = 0;
        colorIn.g = 0x80;
        colorIn.b = 0x40;
    } else {
        colorIn.r = 0;
        colorIn.g = 0x40;
        colorIn.b = 0x80;
    }

    var_s3 = roomData;
    var_s3 += 4;
    elementCount = *(int*)roomData;
    polyG3 = VS_SCRATCH->nextPrim;

    for (i = 0; i < elementCount; ++i) {

        sp38 = var_s1[var_s3[0]][2];

        if (sp38 < var_s1[var_s3[1]][2]) {
            sp38 = var_s1[var_s3[1]][2];
        }

        if (sp38 < var_s1[var_s3[2]][2]) {
            sp38 = var_s1[var_s3[2]][2];
        }

        setPolyG3(polyG3);
        polyG3->x0 = var_s1[var_s3[0]][0];
        polyG3->x1 = var_s1[var_s3[1]][0];
        polyG3->x2 = var_s1[var_s3[2]][0];
        polyG3->y0 = var_s1[var_s3[0]][1];
        polyG3->y1 = var_s1[var_s3[1]][1];
        polyG3->y2 = var_s1[var_s3[2]][1];

        DpqColor(&colorIn, var_s1[var_s3[0]][3], &colorOut0);
        setRGB0(polyG3, colorOut0.r, colorOut0.g, colorOut0.b);

        DpqColor(&colorIn, var_s1[var_s3[1]][3], &colorOut0);
        setRGB1(polyG3, colorOut0.r, colorOut0.g, colorOut0.b);

        DpqColor(&colorIn, var_s1[var_s3[2]][3], &colorOut0);
        setRGB2(polyG3, colorOut0.r, colorOut0.g, colorOut0.b);

        AddPrim((int*)VS_SCRATCH->depthOt + sp38, polyG3++);

        var_s3 += 4;
    }

    elementCount = *(int*)var_s3;
    var_s3 += 4;
    polyG4 = (POLY_G4*)polyG3;

    for (i = 0; i < elementCount; ++i) {
        sp38 = var_s1[var_s3[0]][2];

        if (sp38 < var_s1[var_s3[1]][2]) {
            sp38 = var_s1[var_s3[1]][2];
        }

        if (sp38 < var_s1[var_s3[2]][2]) {
            sp38 = var_s1[var_s3[2]][2];
        }

        if (sp38 < var_s1[var_s3[3]][2]) {
            sp38 = var_s1[var_s3[3]][2];
        }

        setPolyG4(polyG4);
        polyG4->x0 = var_s1[var_s3[0]][0];
        polyG4->x1 = var_s1[var_s3[1]][0];
        polyG4->x2 = var_s1[var_s3[3]][0];
        polyG4->x3 = var_s1[var_s3[2]][0];
        polyG4->y0 = var_s1[var_s3[0]][1];
        polyG4->y1 = var_s1[var_s3[1]][1];
        polyG4->y2 = var_s1[var_s3[3]][1];
        polyG4->y3 = var_s1[var_s3[2]][1];

        DpqColor(&colorIn, var_s1[var_s3[0]][3], &colorOut0);
        setRGB0(polyG4, colorOut0.r, colorOut0.g, colorOut0.b);

        DpqColor(&colorIn, var_s1[var_s3[1]][3], &colorOut0);
        setRGB1(polyG4, colorOut0.r, colorOut0.g, colorOut0.b);

        DpqColor(&colorIn, var_s1[var_s3[3]][3], &colorOut0);
        setRGB2(polyG4, colorOut0.r, colorOut0.g, colorOut0.b);

        DpqColor(&colorIn, var_s1[var_s3[2]][3], &colorOut0);
        setRGB3(polyG4, colorOut0.r, colorOut0.g, colorOut0.b);

        AddPrim((int*)VS_SCRATCH->depthOt + sp38, polyG4++);

        var_s3 += 4;
    }

    new_var = (int*)var_s3;
    elementCount = *new_var;
    var_s3 += 4;
    lineG2 = (LINE_G2*)polyG4;

    for (i = 0; i < elementCount; ++i) {
        long scratch = 0;
        sp38 = var_s1[var_s3[0]][2] - 1;

        if (sp38 < var_s1[var_s3[1]][2]) {
            sp38 = var_s1[var_s3[1]][2] - 1;
        }

        colorIn.g = 0x80;
        colorIn.r = 0;
        colorIn.b = 0xFF;

        DpqColor(&colorIn, var_s1[var_s3[0]][3], &colorOut0);
        DpqColor(&colorIn, var_s1[var_s3[1]][3], &colorOut1);

        setLineG2(lineG2);
        setSemiTrans(lineG2, 1);

        lineG2->x0 = var_s1[var_s3[0]][0] - 1;
        lineG2->x1 = var_s1[var_s3[1]][0] - 1;
        lineG2->y0 = var_s1[var_s3[0]][1];
        lineG2->y1 = var_s1[var_s3[1]][1];

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim(VS_SCRATCH_AT(int**, scratch)[1] + sp38, lineG2++);

        setLineG2(lineG2);
        setSemiTrans(lineG2, 1);

        lineG2->x0 = var_s1[var_s3[0]][0];
        lineG2->x1 = var_s1[var_s3[1]][0];
        lineG2->y0 = var_s1[var_s3[0]][1] - 1;
        lineG2->y1 = var_s1[var_s3[1]][1] - 1;

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim(VS_SCRATCH_AT(int**, scratch)[1] + sp38, lineG2++);

        setLineG2(lineG2);
        setSemiTrans(lineG2, 1);

        lineG2->x0 = var_s1[var_s3[0]][0] + 1;
        lineG2->x1 = var_s1[var_s3[1]][0] + 1;
        lineG2->y0 = var_s1[var_s3[0]][1];
        lineG2->y1 = var_s1[var_s3[1]][1];

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim(VS_SCRATCH_AT(int**, scratch)[1] + sp38, lineG2++);

        setLineG2(lineG2);
        setSemiTrans(lineG2, 1);

        lineG2->x0 = var_s1[var_s3[0]][0];
        lineG2->x1 = var_s1[var_s3[1]][0];
        lineG2->y0 = var_s1[var_s3[0]][1] + 1;
        lineG2->y1 = var_s1[var_s3[1]][1] + 1;

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim(VS_SCRATCH_AT(int**, scratch)[1] + sp38, lineG2++);

        if (roomIndex == currentRoomIndex) {
            colorIn.g = 0xFF;
            colorIn.r = 0;
            colorIn.b = 0x80;
            DpqColor(&colorIn, var_s1[var_s3[0]][3], &colorOut0);
            DpqColor(&colorIn, var_s1[var_s3[1]][3], &colorOut1);
        }

        setLineG2(lineG2);

        lineG2->x0 = var_s1[var_s3[0]][0];
        lineG2->x1 = var_s1[var_s3[1]][0];
        lineG2->y0 = var_s1[var_s3[0]][1];
        lineG2->y1 = var_s1[var_s3[1]][1];

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim(VS_SCRATCH_AT(int**, scratch)[1] + sp38, lineG2++);

        var_s3 += 4;
    }

    elementCount = *(int*)var_s3;
    var_s3 += 4;

    for (i = 0; i < elementCount; ++i, var_s3 += 4) {

        sp38 = var_s1[var_s3[0]][2] - 1;

        if (sp38 < var_s1[var_s3[1]][2]) {
            sp38 = var_s1[var_s3[1]][2] - 1;
        }

        if (roomIndex == currentRoomIndex) {
            colorIn.g = 0xFF;
        } else {
            colorIn.g = 0x40;
        }

        colorIn.r = 0;
        colorIn.b = 0x80;

        DpqColor(&colorIn, var_s1[var_s3[0]][3], &colorOut0);
        DpqColor(&colorIn, var_s1[var_s3[1]][3], &colorOut1);

        setLineG2(lineG2);

        do {
            setSemiTrans(lineG2, 1);
        } while (0);

        lineG2->x0 = var_s1[var_s3[0]][0];
        lineG2->x1 = var_s1[var_s3[1]][0];
        lineG2->y0 = var_s1[var_s3[0]][1];
        lineG2->y1 = var_s1[var_s3[1]][1];

        setRGB0(lineG2, colorOut0.r, colorOut0.g, colorOut0.b);
        setRGB1(lineG2, colorOut1.r, colorOut1.g, colorOut1.b);

        AddPrim((int*)VS_SCRATCH->depthOt + sp38, lineG2++);
    }

    tile = (TILE*)lineG2;
    elementCount = *(int*)var_s3;
    var_s3 += 4;

    for (i = 0; i < elementCount; ++i, var_s3 += 4) {

        sp3C = 0;
        VS_SCRATCH->nextPrim = tile;

        if ((var_s3[3] != 0) && (func_8010839C(var_s3[3], arg2, arg3) != 0)
            && (roomIndex == currentRoomIndex)) {

            func_80107630(var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 0xE, var_s3[3]);

            tile = VS_SCRATCH->nextPrim;
            sp3C = 1;
        }

        if (sp3C == 0) {
            if ((var_s3[2] & 4) && (roomIndex == currentRoomIndex)) {

                renderIcon(0, var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 0xE);
                addMapLabel(var_s1[var_s3[0]][0], var_s1[var_s3[0]][1], 1, var_s3[1]);

                if ((roomIndex == isCurrentScene) && (i == vs_battle_doorEntered)) {
                    if (menuFramesCounter & 0x10) {
                        colorIn.r = 0xFF;
                        colorIn.g = 0;
                        colorIn.b = 0x80;
                        sp3C = 1;
                    }
                } else {
                    colorIn.r = 0;
                    colorIn.g = 0xC0;
                    colorIn.b = 0xC0;
                    sp3C = 1;
                }
            }

            if ((roomIndex == currentRoomIndex) && (var_s3[2] == 0)) {
                if ((roomIndex == isCurrentScene) && (i == vs_battle_doorEntered)) {
                    if (menuFramesCounter & 0x10) {
                        colorIn.r = 0xFF;
                        colorIn.g = 0;
                        colorIn.b = 0x80;
                        sp3C = 1;
                    }
                } else {
                    colorIn.r = 0xC0;
                    colorIn.g = 0xC0;
                    colorIn.b = 0xC0;
                    sp3C = 1;
                }
            }

            j = 0;

            if ((var_s3[2] & 0xB) && (roomIndex == isCurrentScene)) {
                sp28[j++] = 0;
            }

            if ((var_s3[2] & 2) && (roomIndex == currentRoomIndex)) {
                sp28[j++] = 1;
            }

            if ((var_s3[2] & 8) && (roomIndex == currentRoomIndex)) {
                sp28[j++] = 2;
                sp28[j++] = 1;
                sp28[j++] = 3;
            }

            if ((var_s3[2] & 0x10) && (roomIndex == currentRoomIndex)) {
                sp28[j++] = 3;
            }

            if (j > 0) {

                colorIn.r = 0xA0;
                colorIn.g = 0xA0;
                colorIn.b = 0;
                sp3C = 1;

                switch (sp28[(menuFramesCounter >> 5) % j]) {
                case 0:
                    renderDefaultIcon(0,
                        ((var_s1[var_s3[0]][0] - 8) & 0xFFFF)
                            | ((var_s1[var_s3[0]][1] << 16) + 0xFFF80000),
                        *((menuFramesCounter & 0xF) + (new_var = ashleyIconBrightness)),
                        VS_SCRATCH->depthOt + 32);
                    break;

                case 1:
                    renderIcon(2, var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 0xE);
                    break;

                case 2:
                    renderIcon(1, var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 0xE);
                    break;

                case 3:
                    renderIcon(3, var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 0xE);
                    break;
                }
            }

            tile = VS_SCRATCH->nextPrim;

            if (sp3C != 0) {
                vs_Scratch* s2;
                sp38 = var_s1[var_s3[0]][2] - 1;

                setTile(tile);
                setXY0(tile, var_s1[var_s3[0]][0] - 1, var_s1[var_s3[0]][1]);
                setWH(tile, 3, 1);
                setRGB0(tile, colorIn.r, colorIn.g, colorIn.b);

                AddPrim((int*)VS_SCRATCH->depthOt + sp38, tile++);

                setTile(tile);
                setXY0(tile, var_s1[var_s3[0]][0], var_s1[var_s3[0]][1] - 1);
                setWH(tile, 1, 3);
                setRGB0(tile, colorIn.r, colorIn.g, colorIn.b);

                s2 = VS_SCRATCH;

                AddPrim(((int*)s2->depthOt) + sp38, tile++);
            }
        }
    }

    VS_SCRATCH->nextPrim = tile;

    return 1;
}

static void snapMapToRoom(vs_Scene* scene, int roomIndex)
{
    SVECTOR maxCorner;
    SVECTOR minCorner;
    int roomCount;
    int vertexCount;
    int i;
    int j;
    vs_RoomVertices* roomVertices;
    SVECTOR* vector;
    u_int zSum;
    vs_Room* room = scene->rooms;

    maxCorner.vx = 0x7FFF;
    maxCorner.vy = 0x7FFF;
    maxCorner.vz = 0x7FFF;
    minCorner.vx = -0x8000;
    minCorner.vy = -0x8000;
    minCorner.vz = -0x8000;

    roomVertices = room[roomIndex].dataAddress;
    roomCount = scene->roomCount;
    vertexCount = roomVertices->vertexCount;
    vector = roomVertices->vertices;

    for (i = 0; i < vertexCount; ++i, ++vector) {
        if (maxCorner.vx > vector->vx) {
            maxCorner.vx = vector->vx;
        }
        if (maxCorner.vy > vector->vy) {
            maxCorner.vy = vector->vy;
        }
        if (maxCorner.vz > vector->vz) {
            maxCorner.vz = vector->vz;
        }
        if (minCorner.vx < vector->vx) {
            minCorner.vx = vector->vx;
        }
        if (minCorner.vy < vector->vy) {
            minCorner.vy = vector->vy;
        }
        if (minCorner.vz < vector->vz) {
            minCorner.vz = vector->vz;
        }
    }

    centerPoint.vx = ((maxCorner.vx + minCorner.vx) / 2);
    zSum = maxCorner.vz + minCorner.vz;
    centerPoint.vz = (int)(zSum + ((u_int)zSum >> 0x1F)) >> 1;
    centerPoint.vy = minCorner.vy;

    for (j = 0; j < roomCount; ++j, ++room) {
        roomVertices = room->dataAddress;
        vertexCount = roomVertices->vertexCount;
        vector = (SVECTOR*)roomVertices;
        vector = (SVECTOR*)((short*)vector + 2);
        for (i = 0; i < vertexCount; ++i, ++vector) {
            vector->vx -= centerPoint.vx;
            vector->vy -= centerPoint.vy;
            vector->vz -= centerPoint.vz;
        }
    }
    centerPoint.vx = 0;
    centerPoint.vz = 0;
    centerPoint.vy = 0;
}

static void setCenterpoint(vs_Scene* scene, int roomIndex)
{
    SVECTOR maxCorner;
    SVECTOR minCorner;
    int roomCount;
    int vertexCount;
    int i;
    vs_RoomVertices* roomVertices;
    SVECTOR* vector;
    u_int zSum;
    vs_Room* room = scene->rooms;

    maxCorner.vx = 0x7FFF;
    maxCorner.vy = 0x7FFF;
    maxCorner.vz = 0x7FFF;
    minCorner.vx = -0x8000;
    minCorner.vy = -0x8000;
    minCorner.vz = -0x8000;

    roomVertices = room[roomIndex].dataAddress;
    roomCount = scene->roomCount;
    vertexCount = roomVertices->vertexCount;
    vector = roomVertices->vertices;

    for (i = 0; i < vertexCount; ++i, ++vector) {
        if (maxCorner.vx > vector->vx) {
            maxCorner.vx = vector->vx;
        }
        if (maxCorner.vy > vector->vy) {
            maxCorner.vy = vector->vy;
        }
        if (maxCorner.vz > vector->vz) {
            maxCorner.vz = vector->vz;
        }
        if (minCorner.vx < vector->vx) {
            minCorner.vx = vector->vx;
        }
        if (minCorner.vy < vector->vy) {
            minCorner.vy = vector->vy;
        }
        if (minCorner.vz < vector->vz) {
            minCorner.vz = vector->vz;
        }
    }

    centerPoint.vx = ((maxCorner.vx + minCorner.vx) / 2);
    zSum = maxCorner.vz + minCorner.vz;
    centerPoint.vz = (int)(zSum + ((u_int)zSum >> 0x1F)) >> 1;
    centerPoint.vy = minCorner.vy;
}

static void smoothMapToCenterpoint(vs_Scene* scene)
{
    SVECTOR svector;
    int coord;
    int roomCount;
    int vertexCount;
    int j;
    int i;
    vs_RoomVertices* dataAddress;
    SVECTOR* vector;
    vs_Room* room;

    if (centerPoint.vx == 0 && centerPoint.vy == 0 && centerPoint.vz == 0) {
        return;
    }

    coord = ABS(centerPoint.vx);

    if (coord < 8) {
        svector.vx = centerPoint.vx;
    } else {
        if (coord >= 0x81) {
            int var_v0 = centerPoint.vx;
            if (centerPoint.vx < 0) {
                var_v0 = centerPoint.vx + 7;
            }
            svector.vx = var_v0 >> 3;
        } else if (centerPoint.vx <= 0) {
            if (centerPoint.vx < 0) {
                svector.vx = -8;
            }
        } else {
            svector.vx = 8;
        }
    }

    coord = ABS(centerPoint.vy);

    if (coord < 8) {
        svector.vy = centerPoint.vy;
    } else {
        if (coord >= 0x81) {
            int var_v0 = centerPoint.vy;
            if (centerPoint.vy < 0) {
                var_v0 = centerPoint.vy + 7;
            }
            svector.vy = var_v0 >> 3;
        } else if (centerPoint.vy <= 0) {
            if (centerPoint.vy < 0) {
                svector.vy = -8;
            }
        } else {
            svector.vy = 8;
        }
    }

    coord = ABS(centerPoint.vz);

    if (coord < 8) {
        svector.vz = centerPoint.vz;
    } else {
        if (coord >= 0x81) {
            int var_v0 = centerPoint.vz;
            do {
                if (centerPoint.vz < 0) {
                    var_v0 = centerPoint.vz + 7;
                }
                svector.vz = var_v0 >> 3;
            } while (0);
        } else if (centerPoint.vz <= 0) {
            if (centerPoint.vz < 0) {
                svector.vz = -8;
            }
        } else {
            svector.vz = 8;
        }
    }

    room = scene->rooms;
    roomCount = scene->roomCount;

    for (i = 0; i < roomCount; ++i) {
        dataAddress = room->dataAddress;
        vertexCount = dataAddress->vertexCount;
        vector = (SVECTOR*)dataAddress;
        vector = dataAddress->vertices;
        for (j = 0; j < vertexCount; ++j) {
            vector->vx -= svector.vx;
            vector->vy -= svector.vy;
            vector->vz -= svector.vz;
            ++vector;
        }
        ++room;
    }
    centerPoint.vx -= svector.vx;
    centerPoint.vy -= svector.vy;
    centerPoint.vz -= svector.vz;
}

static void scaleRoomVertices(vs_Scene* scene, int factor)
{
    SVECTOR* vector;
    int roomCount;
    int vertextCount;
    int j;
    int i;
    vs_RoomVertices* roomVertices;
    vs_Room* room;

    room = scene->rooms;
    roomCount = scene->roomCount;

    for (i = 0; i < roomCount; ++i) {
        roomVertices = room->dataAddress;
        vertextCount = roomVertices->vertexCount;
        vector = (SVECTOR*)roomVertices;
        vector = (SVECTOR*)((int*)vector + 1);
        for (j = 0; j < vertextCount; ++j) {
            vector->vx *= factor;
            vector->vy *= factor;
            vector->vz *= factor;
            ++vector;
        }
        ++room;
    }
}

static void buildYawMatrix(MATRIX* arg0, short arg1)
{
    int temp_s0 = rsin(-arg1);
    int temp_v0 = rcos(-arg1);

    arg0->m[0][0] = temp_v0;
    arg0->m[0][1] = 0;
    arg0->m[0][2] = -temp_s0;
    arg0->m[1][0] = 0;
    arg0->m[1][1] = 0x1000;
    arg0->m[1][2] = 0;
    arg0->m[2][0] = temp_s0;
    arg0->m[2][1] = 0;
    arg0->m[2][2] = temp_v0;
}

static void buildPitchMatrix(MATRIX* arg0, short arg1)
{
    int temp_s0 = rsin(arg1);
    int temp_v0 = rcos(arg1);

    arg0->m[0][0] = 0x1000;
    arg0->m[0][1] = 0;
    arg0->m[0][2] = 0;
    arg0->m[1][0] = 0;
    arg0->m[1][1] = temp_v0;
    arg0->m[1][2] = -temp_s0;
    arg0->m[2][0] = 0;
    arg0->m[2][1] = temp_s0;
    arg0->m[2][2] = temp_v0;
}

static void darkenBackground(void)
{
    SPRT* sprt;
    vs_Scratch* pScratch1;
    vs_Scratch* pScratch2;

    insertTPage(0x7FE, getTPage(0, 3, 0, 0));

    pScratch1 = VS_SCRATCH;
    sprt = (SPRT*)pScratch1->nextPrim;
    setSprt(sprt);
    setSemiTrans(sprt, 1);
    setShadeTex(sprt, 1);
    setXY0(sprt, 0, 0);
    setWH(sprt, 192, 240);
    setUV0(sprt, 0, 0);
    setClut(sprt, 0, 0);
    AddPrim(pScratch1->depthOt + 0x7FE * 4, sprt++);
    VS_SCRATCH->nextPrim = sprt;

    if (vs_main_frameBuf != 0) {
        insertTPage(0x7FE, getTPage(2, 0, 320, 0));
    } else {
        insertTPage(0x7FE, getTPage(2, 0, 0, 0));
    }

    sprt = (SPRT*)VS_SCRATCH->nextPrim;
    setSprt(sprt);
    setSemiTrans(sprt, 1);
    setShadeTex(sprt, 1);
    setXY0(sprt, 192, 0);
    setWH(sprt, 128, 240);
    setUV0(sprt, 0, 0);
    setClut(sprt, 0, 0);

    pScratch2 = VS_SCRATCH;
    AddPrim(pScratch2->depthOt + 0x7FE * 4, sprt++);
    pScratch2->nextPrim = sprt;

    if (vs_main_frameBuf != 0) {
        insertTPage(0x7FE, getTPage(2, 0, 512, 0));
    } else {
        insertTPage(0x7FE, getTPage(2, 0, 192, 0));
    }
}

static int getCurrentRoomIndex(vs_Scene* scene)
{
    int i;

    int roomCount = scene->roomCount;
    vs_Room* room = vs_battle_roomData.sectionF->rooms;
    int zoneId = room->zoneId;
    int mapId = room->mapId;
    room = scene->rooms;

    for (i = 0; i < roomCount; ++i, ++room) {
        if ((room->zoneId == zoneId) && (room->mapId == mapId)) {
            return isCurrentScene = i;
        }
    }

    room = scene->rooms;
    isCurrentScene = -1;
    mapId = 0;

    for (i = 0; i < roomCount; ++i, ++room) {
        if (room->visited != 0) {
            return i;
        }
    }
    return 0;
}

static void updateRoomIndex(int searchForward)
{
    int currentIndex = currentRoomIndex;
    vs_Room* room = ((vs_Scene*)vs_battle_sceneBuffer)->rooms;

    do {
        if (searchForward > 0) {
            currentRoomIndex = roomNamesTable[currentRoomIndex].next;
        } else {
            currentRoomIndex = roomNamesTable[currentRoomIndex].prev;
        }
    } while (room[currentRoomIndex].visited == 0);

    if (currentIndex != currentRoomIndex) {
        vs_main_playSfxDefault(0x7E, 0xB);
    }
}

static void applyPalingScreenEffect(void)
{
    int y;

    insertTPage(0x7FE, getTPage(0, 3, 0, 0));

    for (y = 0; y < 239; ++y) {
        int x;
        vs_Scratch* new_var;
        int v;
        SPRT* sprt = VS_SCRATCH->nextPrim;

        setSprt(sprt);
        setSemiTrans(sprt, 1);
        setRGB0(sprt, 128, 128, 128);

        v = menuFramesCounter;
        new_var = VS_SCRATCH;

        if (y & 1) {
            x = rsin((menuFramesCounter + y) << 6);
            if (x < 0) {
                x += 127;
            }
            x = x >> 7;
        } else {
            x = rsin((menuFramesCounter + y) << 6);
            if (x < 0) {
                x += 127;
            }
            x = -(x >> 7);
        }

        setXY0(sprt, x, y);
        setWH(sprt, 192, 1);
        setUV0(sprt, 0, y);
        setClut(sprt, 0, 0);

        AddPrim(new_var->depthOt + 0x20, sprt++);

        new_var->nextPrim = sprt;

        if (vs_main_frameBuf != 0) {
            insertTPage(8, getTPage(2, 0, 320, 0));
        } else {
            insertTPage(8, getTPage(2, 0, 0, 0));
        }

        sprt = VS_SCRATCH->nextPrim;
        setSprt(sprt);
        setSemiTrans(sprt, 1);
        setRGB0(sprt, 128, 128, 128);

        if (y & 1) {
            x = rsin((menuFramesCounter + y) << 6);
            if (x < 0) {
                x += 127;
            }
            x = (x >> 7) + 192;
        } else {
            int offset;
            x = rsin((menuFramesCounter + y) << 6);
            offset = x >> 7;
            if (x < 0) {
                offset = (x + 127) >> 7;
            }
            x = 192 - offset;
        }

        setXY0(sprt, x, y);
        setWH(sprt, 128, 1);
        setUV0(sprt, 0, y);

        AddPrim(new_var->depthOt + 0x20, sprt++);

        new_var->nextPrim = sprt;

        if (vs_main_frameBuf != 0) {
            insertTPage(8, getTPage(2, 0, 512, 0));
        } else {
            insertTPage(8, getTPage(2, 0, 192, 0));
        }
    }
}

static void drawUIControlsBackground(int x, int y, int w, int h)
{
    int i;
    int lineW;
    POLY_F4* poly;
    vs_Scratch* pScratch;
    LINE_G2* line = VS_SCRATCH->nextPrim;

    for (i = y, lineW = w; i < (y + h - 1); ++i, --lineW) {
        setLineG2(line);
        setXY2(line, x, i, x + lineW - 1, i);
        setRGB0(line, 0x40, 0x38, 0x20);
        setRGB1(line, 0x10, 0x10, 8);
        AddPrim((int*)VS_SCRATCH->depthOt + 7, line++);
    }
    x += 2;
    y += 2;
    poly = (POLY_F4*)line;
    setPolyF4(poly);
    setXY4(poly, x, y, x + w - 1, y, x, y + h - 1, x + w - h, y + h - 1);
    setRGB0(poly, 0, 0, 0);
    pScratch = VS_SCRATCH;
    AddPrim(pScratch->depthOt + 28, poly++);
    pScratch->nextPrim = poly;
}

static void drawUIControls(void)
{
    static int uiXOffset;

    vs_TextBox* textBox = vs_battle_getTextBox(0);

    if (uiAnimationState == 0) {

        uiXOffset = -128;
        ++uiAnimationState;

    } else if (uiAnimationState == 1) {
        if (uiXOffset < 0) {

            uiXOffset += 16;

            if (textBox != NULL) {
                textBox->y -= 8;
                textBox->yIndent -= 8;
            }
        }
    } else if (uiAnimationState == 2) {
        if (uiXOffset >= -127) {

            uiXOffset -= 16;

            if (textBox != NULL) {
                textBox->y += 8;
                textBox->yIndent += 8;
            }
        }
    }

    if (triggerHideUi != 0) {
        return;
    }

    if (vs_main_stateFlags.mapPaling[currentScene] == 0) {
        int index = uiXOffset;
        vs_Scratch* s1 = VS_SCRATCH;

        vs_mainmenu_renderButton(buttonIdL1, index + 8, 15, s1->depthOt + 24);
        vs_mainmenu_renderButton(buttonIdR1, uiXOffset + 64, 15, s1->depthOt + 24);
        vs_mainmenu_renderButton(buttonIdL2, uiXOffset + 8, 33, s1->depthOt + 24);
        vs_mainmenu_renderButton(buttonIdR2, uiXOffset + 8, 52, s1->depthOt + 24);
        vs_mainmenu_renderButton(buttonIdCircle, uiXOffset + 8, 70, s1->depthOt + 24);

        switch (menuCommandsState) {
        case 0: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            break;
        }

        case 1: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            break;
        }

        case 2: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            break;
        }

        case 3: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            break;
        }

        case 4: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(128, 128, 128), s0->depthOt + 24);
            break;
        }

        case 5: {
            int v = ((uiXOffset + 28) & 0xFFFF) | 0x120000;
            vs_Scratch* s0 = VS_SCRATCH;

            vs_battle_renderTextRawColor(
                "BACK", v, vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("NEXT", vs_getXY(uiXOffset + 84, 18),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ROTATION", vs_getXY(uiXOffset + 28, 36),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("ZOOM", vs_getXY(uiXOffset + 28, 54),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            vs_battle_renderTextRawColor("MENU", vs_getXY(uiXOffset + 28, 72),
                vs_getRGB888(32, 32, 32), s0->depthOt + 24);
            break;
        }
        }

        drawUIControlsBackground(uiXOffset + 16, 18, 114, 12);
        drawUIControlsBackground(uiXOffset + 16, 36, 96, 12);
        drawUIControlsBackground(uiXOffset + 16, 54, 78, 12);
        drawUIControlsBackground(uiXOffset + 16, 72, 60, 12);

        insertTPage(7, getTPage(2, 0, 192, 0));

        renderCompass(62, 184, cameraAngles.vy);

    } else {
        vs_battle_renderTextRawColor("JAMMING", vs_getXY(uiXOffset + 28, 18),
            vs_getRGB888(128, 128, 128), VS_SCRATCH->depthOt + 24);
    }
}

static RECT iconRects[] = { { vs_uiRect(labelExit) }, { vs_uiRect(labelWorkshop) },
    { vs_uiRect(labelSAVE) }, { vs_uiRect(labelContainer) } };
static RECT lockIconRects[] = { { vs_uiRect(iconLocked) },
    { vs_uiRect(iconUnlockable) } };
static RECT lockLabelRects[] = { { vs_uiRect(labelLocked) },
    { vs_uiRect(labelUnlockable) } };

static void renderIcon(int id, int x, int y)
{
    RECT* icon;
    vs_Scratch* scratch = VS_SCRATCH;
    POLY_FT4* poly = scratch->nextPrim;

    setPolyFT4(poly);
    setShadeTex(poly, 1);

    icon = &iconRects[id];

    setXY4(poly, x - icon->w / 2, y, icon->w + (x - icon->w / 2), y, x - icon->w / 2,
        y + 8, icon->w + (x - icon->w / 2), y + 8);
    setUV4(poly, icon->x, icon->y, icon->x + icon->w, icon->y, icon->x, icon->y + 8,
        icon->x + icon->w, icon->y + 8);
    vs_uiSetTPage(poly, 0, tex0);
    vs_uiSetClutAt(poly, VS_UI_CLUT_1);

    AddPrim(scratch->depthOt + 28, poly++);
    scratch->nextPrim = poly;
}

static void func_80107630(int x, int y, int id)
{
    RECT* rect0;
    RECT* rect1;
    int temp;
    vs_Scratch* new_var = VS_SCRATCH;
    POLY_FT4* poly = new_var->nextPrim;
    int s6 = (id - 1);

    id = vs_main_stateFlags.unk33F[id] & 1;
    rect0 = &lockIconRects[id];

    setPolyFT4(poly);
    setShadeTex(poly, 1);
    setXY4(poly, x - (rect0->w / 2), y, rect0->w + (x - rect0->w / 2), y,
        x - (rect0->w / 2), rect0->h + y, rect0->w + (x - rect0->w / 2), rect0->h + y);
    setUV4(poly, rect0->x, rect0->y, rect0->x + rect0->w, rect0->y, rect0->x,
        rect0->y + rect0->h, rect0->x + rect0->w, rect0->y + rect0->h);
    vs_uiSetTPage(poly, 0, tex0);
    vs_uiSetClutAt(poly, VS_UI_CLUT_13);

    temp = s6 & 0x7F;

    AddPrim(new_var->depthOt + 28, poly++);

    y += rect0->h;
    rect1 = &lockLabelRects[id];

    setPolyFT4(poly);
    setShadeTex(poly, 1);
    setXY4(poly, x - (rect1->w / 2), y, rect1->w + (x - rect1->w / 2), y,
        x - (rect1->w / 2), rect1->h + y, rect1->w + (x - rect1->w / 2), rect1->h + y);
    setUV4(poly, rect1->x, rect1->y, rect1->x + rect1->w, rect1->y, rect1->x,
        rect1->y + rect1->h, rect1->x + rect1->w, rect1->y + rect1->h);
    vs_uiSetTPage(poly, 0, tex0);
    vs_uiSetClutAt(poly, VS_UI_CLUT_2);

    AddPrim(new_var->depthOt + 28, poly++);

    new_var->nextPrim = poly;

    addMapLabel(x, y, 0, temp);
}

/**
 * Renders the door name and line.
 */
static void renderDoorName(int x, int y, int doorId)
{
    int linePivotX;
    int xOffset = 186 - x;
    vs_MenuItem* menuItem;

    if (xOffset < 0) {
        xOffset += 3;
    }

    linePivotX = xOffset >> 2;

    if (linePivotX >= 0) {
        linePivotX = 186 - linePivotX;
    } else {
        linePivotX = 186;
    }

    insertLine(x, y, linePivotX, mapLabelY + 8);
    insertLine(linePivotX, mapLabelY + 8, 194, mapLabelY + 8);

    menuItem = vs_battle_setMenuItem(
        0, menuRowX, mapLabelY, 128, menuItemBgBlue, (char*)&doors[doors[doorId]]);
    menuItem->backgroundColor = menuItemBgPurple;

    mapLabelY -= 16;

    vs_battle_renderMenuItem(menuItem);
    vs_battle_getMenuItem(0)->state = menuItemStateInactive;
}

static void insertLine(int x0, int y0, int x1, int y1)
{
    vs_Scratch* p = VS_SCRATCH;
    LINE_F2* line = p->nextPrim;

    setLineF2(line);
    setXY2(line, x0, y0, x1, y1);
    setRGB0(line, 128, 128, 128);

    AddPrim((u_long*)p->depthOt + 8, line++);

    p->nextPrim = line;
}

static void renderCompass(int x, int y, int angle)
{
    int i;
    int uCoords[] = { vs_uiU(compassN), vs_uiU(compassE), vs_uiU(compassW),
        vs_uiU(compassS) };
    vs_Scratch* new_var2;
    vs_Scratch* new_var3;
    int v;
    int new_var4;

    POLY_FT4* poly = VS_SCRATCH->nextPrim;

    for (i = 0; i < 8; ++i) {

        computeRotatedRect(x, y, 43, 3, angle + (i * 256));

        setPolyFT4(poly);
        setSemiTrans(poly, 1);
        setShadeTex(poly, 1);

        new_var4 = vs_uiU2(compassCross);

        if (!(i & 3)) {
            v = vs_uiV(compassCross);
            setUV4(poly, vs_uiU(compassCross), v, new_var4, v, vs_uiU(compassCross),
                v + vs_uiH(compassCross), new_var4, v + vs_uiH(compassCross));
        } else {
            v = vs_uiV(compassTick);
            setUV4(poly, vs_uiU(compassTick), v, new_var4, v, vs_uiU(compassTick),
                v + vs_uiH(compassTick), new_var4, v + vs_uiH(compassTick));
        }

        setXY4(poly, compassBounds[0].x, compassBounds[0].y, compassBounds[1].x,
            compassBounds[1].y, compassBounds[2].x, compassBounds[2].y,
            compassBounds[3].x, compassBounds[3].y);
        vs_uiSetTPage(poly, 1, tex1);
        vs_uiSetClutAt(poly, VS_UI_CLUT_10);

        new_var3 = VS_SCRATCH;

        AddPrim(new_var3->depthOt + 28, poly++);
    }

    computeRotatedRect(x, y, 39, 39, angle + 0x200);

    for (i = 0; i < 4; ++i) {

        setPolyFT4(poly);
        setShadeTex(poly, 1);
        setXY4(poly, compassBounds[i].x - 3, compassBounds[i].y - 3,
            compassBounds[i].x + 4, compassBounds[i].y - 3, compassBounds[i].x - 3,
            compassBounds[i].y + 4, compassBounds[i].x + 4, compassBounds[i].y + 4);
        setUV4(poly, uCoords[i], vs_uiV(compassN), uCoords[i] + vs_uiW(compassN) - 1,
            vs_uiV(compassN), uCoords[i], vs_uiV2(compassN) - 1,
            uCoords[i] + vs_uiW(compassN) - 1, vs_uiV2(compassN) - 1);
        vs_uiSetTPage(poly, 0, tex1);

        if (i == 0) {
            vs_uiSetClutAt(poly, VS_UI_CLUT_9);
        } else {
            vs_uiSetClutAt(poly, VS_UI_CLUT_17);
        }

        new_var3 = VS_SCRATCH;

        AddPrim(new_var3->depthOt + 0x18, poly++);

        setPolyFT4(poly);
        setSemiTrans(poly, 1);
        setShadeTex(poly, 1);
        setXY4(poly, compassBounds[i].x - 6, compassBounds[i].y - 6,
            compassBounds[i].x + 7, compassBounds[i].y - 6, compassBounds[i].x - 6,
            compassBounds[i].y + 7, compassBounds[i].x + 7, compassBounds[i].y + 7);
        setUV4(poly, vs_uiU(compassLetterBg), vs_uiV(compassLetterBg),
            vs_uiU2(compassLetterBg) - 1, vs_uiV(compassLetterBg),
            vs_uiU(compassLetterBg), vs_uiV2(compassLetterBg) - 1,
            vs_uiU2(compassLetterBg) - 1, vs_uiV2(compassLetterBg) - 1);
        vs_uiSetTPage(poly, 1, tex1);

        if (i == 0) {
            vs_uiSetClut(poly, compassLetterBgNorth);
        } else {
            vs_uiSetClut(poly, compassLetterBg);
        }

        new_var3 = VS_SCRATCH;

        AddPrim(new_var3->depthOt + 0x18, poly++);
    }

    computeRotatedRect(x, y, 15, 15, (angle - cameraAngles.vz) + 0x200);
    computeRotatedRect(
        compassBounds[0].x, compassBounds[0].y, 15, 17, angle - cameraAngles.vz);

    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setShadeTex(poly, 1);
    setXY4(poly, compassBounds[0].x, compassBounds[0].y, compassBounds[1].x,
        compassBounds[1].y, compassBounds[2].x, compassBounds[2].y, compassBounds[3].x,
        compassBounds[3].y);
    setUV4(poly, vs_uiU(compassArrow), vs_uiV(compassArrow), vs_uiU2(compassArrow) - 1,
        vs_uiV(compassArrow), vs_uiU(compassArrow), vs_uiV2(compassArrow) - 1,
        vs_uiU2(compassArrow) - 1, vs_uiV2(compassArrow) - 1);
    vs_uiSetTPage(poly, 0, tex1);
    vs_uiSetClut(poly, compassArrow);

    new_var2 = VS_SCRATCH;
    new_var3 = VS_SCRATCH;

    AddPrim(new_var3->depthOt + 0x18, poly++);

    new_var2->nextPrim = poly;
}

static void computeRotatedRect(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int i;
    int temp_s1 = rsin(arg4);
    int temp_v0 = rcos(arg4);

    compassBounds[0].x = (-arg2 * temp_v0) + (arg3 * temp_s1);
    compassBounds[0].y = (-arg3 * temp_v0) - (arg2 * temp_s1);
    compassBounds[1].x = (arg2 * temp_v0) + (arg3 * temp_s1);
    compassBounds[1].y = (-arg3 * temp_v0) + (arg2 * temp_s1);
    compassBounds[2].x = -compassBounds[1].x;
    compassBounds[2].y = -compassBounds[1].y;
    compassBounds[3].x = -compassBounds[0].x;
    compassBounds[3].y = -compassBounds[0].y;

    for (i = 0; i < 4; ++i) {
        compassBounds[i].x = compassBounds[i].x / ONE / 2;
        compassBounds[i].y = compassBounds[i].y / ONE / 2;
        compassBounds[i].x = compassBounds[i].x + arg0;
        compassBounds[i].y = compassBounds[i].y + arg1;
    }
}

/**
 * Renders the map name and line.
 */
static void renderConnectingMapName(int x, int y, int mapId)
{
    int linePivotX;
    vs_MenuItem* menuItem;
    int areaVisited;
    int xOffset = 170 - x;

    if (xOffset < 0) {
        xOffset += 3;
    }

    linePivotX = xOffset >> 2;

    if (linePivotX < 0) {
        linePivotX = 170;
    } else {
        linePivotX = 170 - linePivotX;
    }

    insertLine(x, y, linePivotX, mapLabelY + 8);
    insertLine(linePivotX, mapLabelY + 8, 194, mapLabelY + 8);

    areaVisited = vs_main_mapStatus.areaFlags[mapId >> 5] & (1 << (mapId & 0x1F));

    if (!areaVisited) {
        mapId = VS_connectingMaps_INDEX_notVisited;
    }

    menuItem = vs_battle_setMenuItem(0, 178, mapLabelY, 144, menuItemBgBlue,
        (char*)&connectingMaps[connectingMaps[mapId]]);
    menuItem->backgroundColor = menuItemBgTeal;

    mapLabelY -= 16;

    vs_battle_renderMenuItem(menuItem);
    vs_battle_getMenuItem(0)->state = menuItemStateInactive;
}

static void addMapLabel(int x, int y, int type, int labelId)
{
    mapLabels[mapLabelCount].x = x;
    mapLabels[mapLabelCount].y = y;
    mapLabels[mapLabelCount].type = type;
    mapLabels[mapLabelCount].id = labelId;
    ++mapLabelCount;
}

static void renderMapLabels(void)
{
    int i;

    if ((menuCommandsState == 5) || (triggerHideUi != 0)) {
        return;
    }

    for (i = 0; i < mapLabelCount; ++i) {
        if (mapLabels[i].type == 0) {
            renderDoorName(mapLabels[i].x, mapLabels[i].y, mapLabels[i].id);
        }
    }

    for (i = 0; i < mapLabelCount; ++i) {
        if (mapLabels[i].type != 0) {
            renderConnectingMapName(mapLabels[i].x, mapLabels[i].y, mapLabels[i].id);
        }
    }
}

static int func_8010839C(int arg0, int arg1, int arg2)
{
    u_int temp_a2 = arg0 - 0x41;

    if ((temp_a2 < 7) && ((func_8008E7BC(arg1, arg2, temp_a2) != 0))) {
        return 0;
    }
    return vs_main_stateFlags.unk33F[arg0] < 2;
}

#pragma once
#include "common.h"
#include "146C.h"
#include "src/SLUS_010.40/gameState.h"

void func_80069C6C(int);
VS_HIDDEN(func_80069C6C);

void func_8006CD60(u_int*, int, int);
VS_HIDDEN(func_8006CD60);

void func_8006CDB8(int);
VS_HIDDEN(func_8006CDB8);

void func_8006CA20(int, SVECTOR*);
VS_HIDDEN(func_8006CA20);

void func_8006CB04(int, SVECTOR*);
VS_HIDDEN(func_8006CB04);

void startActorTrail(int, int);
VS_HIDDEN(startActorTrail);

void stopActorTrails(int, int);
VS_HIDDEN(stopActorTrails);

int func_8006C84C(int);
VS_HIDDEN(func_8006C84C);

void func_8006CDD8(SVECTOR*);
VS_HIDDEN(func_8006CDD8);

void func_8006CE50(void);
VS_HIDDEN(func_8006CE50);

void func_8006CE70(SVECTOR*);
VS_HIDDEN(func_8006CE70);

int setUiHidden(int);
VS_HIDDEN(setUiHidden);

void func_8006F450(SVECTOR* position);
VS_HIDDEN(func_8006F450);

void func_8007A824(void* prim);
VS_HIDDEN(func_8007A824);

void func_8007B0FC(void);
VS_HIDDEN(func_8007B0FC);

void func_8007B104(void);
VS_HIDDEN(func_8007B104);

void transformSceneColors(int, int, short, short, short);
VS_HIDDEN(transformSceneColors);

void transformActorColors(int, int, int, short, short, short);
VS_HIDDEN(transformActorColors);

void transformBackgroundColors(int, int, short, short, short);
VS_HIDDEN(transformBackgroundColors);

void func_8007B9A0(void);
VS_HIDDEN(func_8007B9A0);

void func_8007B9CC(void);
VS_HIDDEN(func_8007B9CC);

int updateScriptMenu(void);
VS_HIDDEN(updateScriptMenu);

void showMiscLoot(int, int, int, int);
VS_HIDDEN(showMiscLoot);

void vs_battle_forgetZoneEnemies(int, int);
VS_HIDDEN(vs_battle_forgetZoneEnemies);

void startBattleTimer(
    enum BattleTimerMode mode, enum BattleTimerLifetime lifetime, int time);
VS_HIDDEN(startBattleTimer);

void skipRoomSeen(void);
VS_HIDDEN(skipRoomSeen);

int queueShpLoad(int);
VS_HIDDEN(queueShpLoad);

void setCameraPitchPreset(int);
VS_HIDDEN(setCameraPitchPreset);

void func_8007CEC0(void);
VS_HIDDEN(func_8007CEC0);

int countActorsByRole(enum ActorRole);
VS_HIDDEN(countActorsByRole);

void stopBattleTimer(void);
VS_HIDDEN(stopBattleTimer);

void pauseBattleTimer(int);
VS_HIDDEN(pauseBattleTimer);

int cullOccludingGeometry(int);
VS_HIDDEN(cullOccludingGeometry);

int setSwitchZoneMusic(int enable);
VS_HIDDEN(setSwitchZoneMusic);

void startEffect(int, int);
VS_HIDDEN(startEffect);

void triggerEffectStage(int);
VS_HIDDEN(triggerEffectStage);

int getEffectState(void);
VS_HIDDEN(getEffectState);

void effectNop(void);
VS_HIDDEN(effectNop);

int isEffectStageReady(void);
VS_HIDDEN(isEffectStageReady);

void showCurrentRoom(void);
VS_HIDDEN(showCurrentRoom);

void hideCurrentRoom(void);
VS_HIDDEN(hideCurrentRoom);

void enableAllActors(void);
VS_HIDDEN(enableAllActors);

void disableAllActors(void);
VS_HIDDEN(disableAllActors);

void setWeaponDrawn(int, int);
VS_HIDDEN(setWeaponDrawn);

int getActorHpPercent(int);
VS_HIDDEN(getActorHpPercent);

void fullyRestoreActor(int);
VS_HIDDEN(fullyRestoreActor);

void func_8007C31C(void);
VS_HIDDEN(func_8007C31C);

void triggerActorDeath(int, int);
VS_HIDDEN(triggerActorDeath);

// Transitions fade to black or white, or wipe, the screen out and back in
enum ScreenTransitionPhase {
    screenTransitionIdle = 0,
    screenTransitionWarpOut = 1, // a warp has begun, transitioning out
    screenTransitionWarpLoading = 2, // transitioned out, the new room is being set up
    screenTransitionWarpIn = 3, // transitioning in after a warp
    screenTransitionOut = 4, // transitioning out for a script
    screenTransitionOutDone = 5, // transitioned out, held until transitioned in
    screenTransitionIn = 6, // transitioning in for a script
};

int getScreenTransitionPhase(void);
VS_HIDDEN(getScreenTransitionPhase);

void vs_battle_enableDispMask(void);
VS_HIDDEN(vs_battle_enableDispMask);

void vs_battle_disableDispMask(void);
VS_HIDDEN(vs_battle_disableDispMask);

void setScreenTransition(int, int, int);
VS_HIDDEN(setScreenTransition);

void setScreenTransitionWipeAngle(int);
VS_HIDDEN(setScreenTransitionWipeAngle);

void startScreenTransitionOut(int, int, int);
VS_HIDDEN(startScreenTransitionOut);

void startScreenTransitionIn(int, int, int);
VS_HIDDEN(startScreenTransitionIn);

void warpToMapThroughDoor(vs_Warp*, int, int);
VS_HIDDEN(warpToMapThroughDoor);

void warpToZoneThroughDoor(vs_Warp*, int, int);
VS_HIDDEN(warpToZoneThroughDoor);

void playActorSfx(int, int);
VS_HIDDEN(playActorSfx);

int spawnModelActor(u_int slot, int modelId, vs_TilePosition* tile);
VS_HIDDEN(spawnModelActor);

void setActorWeaponModels(int, int, int);
VS_HIDDEN(setActorWeaponModels);

void restoreActorWeaponModels(int actorId);
VS_HIDDEN(restoreActorWeaponModels);

void enqueueEsq(int, int);
VS_HIDDEN(enqueueEsq);

void unloadEsqAndEtm(int);
VS_HIDDEN(unloadEsqAndEtm);

void enqueueEsqAndEtm(int, int, int);
VS_HIDDEN(enqueueEsqAndEtm);

void enqueueEtm(int, int, int);
VS_HIDDEN(enqueueEtm);

void unloadEtm(int);
VS_HIDDEN(unloadEtm);

void selectEventData(int);
VS_HIDDEN(selectEventData);

int getEmptyObjectDataSlot(void);
VS_HIDDEN(getEmptyObjectDataSlot);

int getActorSlotById(int);
VS_HIDDEN(getActorSlotById);

int func_8007CFCC(int);
VS_HIDDEN(func_8007CFCC);

void walkActorToCoordinate(int, SVECTOR*);
VS_HIDDEN(walkActorToCoordinate);

int isActorWalkDone(int);
VS_HIDDEN(isActorWalkDone);

int setActorAwake(int, int);
VS_HIDDEN(setActorAwake);

int setActorsAwake(int);
VS_HIDDEN(setActorsAwake);

void setActorInactive(int actorId, int inactive);
VS_HIDDEN(setActorInactive);

int isActionUnlocked(u_int);
VS_HIDDEN(isActionUnlocked);

void setActionUnlocked(u_int);
VS_HIDDEN(setActionUnlocked);

void releaseActorControl(int actorId);
VS_HIDDEN(releaseActorControl);

void despawnActor(int);
VS_HIDDEN(despawnActor);

int func_8008C458(int, int, CVECTOR*, SVECTOR*);
VS_HIDDEN(func_8008C458);

void getFramebufferEffectScale(VECTOR* arg0);
VS_HIDDEN(getFramebufferEffectScale);

void getFramebufferEffectTint(CVECTOR* arg0);
VS_HIDDEN(getFramebufferEffectTint);

void getFramebufferEffectOffset(VECTOR* arg0);
VS_HIDDEN(getFramebufferEffectOffset);

int claimOverlayBuffer(int owner);
VS_HIDDEN(claimOverlayBuffer);

int freeOverlayBuffer(int owner);
VS_HIDDEN(freeOverlayBuffer);

int itemIdIsInInventory(int);
VS_HIDDEN(itemIdIsInInventory);

int func_8008631C(int arg0, int arg1, int targetActor, int targetLimb, void* arg4);
VS_HIDDEN(func_8008631C);

int func_800863A4(int arg0, int arg1, int targetActor, int arg3, SVECTOR* arg4,
    SVECTOR* arg5, D_800F19CC_t2* arg6);
VS_HIDDEN(func_800863A4);

int func_80089104(void);
VS_HIDDEN(func_80089104);

int setTileBlocked(int, int, int, int);
VS_HIDDEN(setTileBlocked);

void setEnteredDoor(int door);
VS_HIDDEN(setEnteredDoor);

void clearCulledGeometry(void);
VS_HIDDEN(clearCulledGeometry);

int func_8008C49C(int arg0, int arg1);
VS_HIDDEN(func_8008C49C);

int func_8008D2C0(SVECTOR arg0[]);
VS_HIDDEN(func_8008D2C0);

void setCloudstonesPaused(int);
VS_HIDDEN(setCloudstonesPaused);

void setCloudstoneFreezeTimer(int);
VS_HIDDEN(setCloudstoneFreezeTimer);

short func_8008DA24(int arg0, int arg1);
VS_HIDDEN(func_8008DA24);

short getTerrainHeight(int x, int z);
VS_HIDDEN(getTerrainHeight);

short func_8008DD0C(int arg0, int arg1);
VS_HIDDEN(func_8008DD0C);

int func_8008DDA8(int arg0, int arg1);
VS_HIDDEN(func_8008DDA8);

void setCloudstoneMoving(int index, int moving);
VS_HIDDEN(setCloudstoneMoving);

int func_8008E320(int arg0);
VS_HIDDEN(func_8008E320);

int roomHasNoSoundBank(void);
VS_HIDDEN(roomHasNoSoundBank);

short func_8008E4AC(void);
VS_HIDDEN(func_8008E4AC);

void setBackgroundParallax(int, int);
VS_HIDDEN(setBackgroundParallax);

void setBackgroundVisible(int);
VS_HIDDEN(setBackgroundVisible);

void func_8008EB04(int* arg0, int* arg1);
VS_HIDDEN(func_8008EB04);

int loadBackground(int);
VS_HIDDEN(loadBackground);

int pollBackgroundLoad(void);
VS_HIDDEN(pollBackgroundLoad);

int unloadBackground(void);
VS_HIDDEN(unloadBackground);

int func_8008B6FC(void);
VS_HIDDEN(func_8008B6FC);

int getCollisionMapDimensions(UNUSED int arg0);
VS_HIDDEN(getCollisionMapDimensions);

void func_8008F29C(int arg0, int arg1);
VS_HIDDEN(func_8008F29C);

void func_8008F30C(int arg0, int arg1);
VS_HIDDEN(func_8008F30C);

void func_8008F440(void);
VS_HIDDEN(func_8008F440);

void func_8008F9A4(int arg0, int arg1);
VS_HIDDEN(func_8008F9A4);

void func_8008FAC8(void);
VS_HIDDEN(func_8008FAC8);

void func_8008FDC4(void);
VS_HIDDEN(func_8008FDC4);

void func_80090434(void);
VS_HIDDEN(func_80090434);

void func_80090B28(void);
VS_HIDDEN(func_80090B28);

// Avoids breaking .bss order
#ifndef VS_146C_INCLUDE
extern int D_800F1868;
extern int firstPersonRendering;
extern u_short D_800F1CDC;
extern short D_800F1D00;
extern u_char D_800F1D70[];
extern short D_800F1D98[];
extern short D_800F1DA4;
extern short backgroundOffsetX;
extern short backgroundOffsetY;
extern short particleEffectSound;
extern short D_800F1DC0;
extern short D_800F1DC2;
extern short D_800F1DC4;
extern char D_800F1DCA;
extern char particleEffectDrift;
extern D_800F1DD4_t* D_800F1DD4;
#endif

VS_HIDDEN(D_800F1868);
VS_HIDDEN(firstPersonRendering);
VS_HIDDEN(D_800F1CDC);
VS_HIDDEN(D_800F1D00);
VS_HIDDEN(D_800F1D70);
VS_HIDDEN(D_800F1D98);
VS_HIDDEN(D_800F1DA4);
VS_HIDDEN(backgroundOffsetX);
VS_HIDDEN(backgroundOffsetY);
VS_HIDDEN(particleEffectSound);
VS_HIDDEN(D_800F1DC0);
VS_HIDDEN(D_800F1DC2);
VS_HIDDEN(D_800F1DC4);
VS_HIDDEN(D_800F1DCA);
VS_HIDDEN(particleEffectDrift);
VS_HIDDEN(D_800F1DD4);

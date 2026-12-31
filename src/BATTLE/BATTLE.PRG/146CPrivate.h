#pragma once
#include "common.h"
#include "146C.h"
#include "src/SLUS_010.40/gameState.h"

void func_80069C6C(int);
void func_8006CD60(u_int*, int, int);
void func_8006CDB8(int);
void func_8006CA20(int, SVECTOR*);
void func_8006CB04(int, SVECTOR*);
void startActorTrail(int, int);
void stopActorTrails(int, int);
int func_8006C84C(int);
void func_8006CDD8(SVECTOR*);
void func_8006CE50(void);
void func_8006CE70(SVECTOR*);
int setUiHidden(int);
void func_8006F450(SVECTOR* position);
void func_8007A824(void* prim);
void func_8007B0FC(void);
void func_8007B104(void);
void transformSceneColors(int, int, short, short, short);
void transformActorColors(int, int, int, short, short, short);
void transformBackgroundColors(int, int, short, short, short);
void func_8007B9A0(void);
void func_8007B9CC(void);
int updateScriptMenu(void);
void showMiscLoot(int, int, int, int);
void vs_battle_forgetZoneEnemies(int, int);
void startBattleTimer(
    enum BattleTimerMode mode, enum BattleTimerLifetime lifetime, int time);
void skipRoomSeen(void);
int queueShpLoad(int);
void setCameraPitchPreset(int);
void func_8007CEC0(void);
int countActorsByRole(enum ActorRole);
void stopBattleTimer(void);
void pauseBattleTimer(int);
int cullOccludingGeometry(int);
int setSwitchZoneMusic(int enable);
void startEffect(int, int);
void triggerEffectStage(int);
int getEffectState(void);
void effectNop(void);
int isEffectStageReady(void);
void showCurrentRoom(void);
void hideCurrentRoom(void);
void enableAllActors(void);
void disableAllActors(void);
void setWeaponDrawn(int, int);
int getActorHpPercent(int);
void fullyRestoreActor(int);
void func_8007C31C(void);
void triggerActorDeath(int, int);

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
void vs_battle_enableDispMask(void);
void vs_battle_disableDispMask(void);
void setScreenTransition(int, int, int);
void setScreenTransitionWipeAngle(int);
void startScreenTransitionOut(int, int, int);
void startScreenTransitionIn(int, int, int);
void warpToMapThroughDoor(vs_Warp*, int, int);
void warpToZoneThroughDoor(vs_Warp*, int, int);
void playActorSfx(int, int);
int spawnModelActor(u_int actorSlot, int modelId, vs_TilePosition* tile);
void setActorWeaponModels(int, int, int);
void restoreActorWeaponModels(int actorSlot);
void enqueueEsq(int, int);
void unloadEsqAndEtm(int);
void enqueueEsqAndEtm(int, int, int);
void enqueueEtm(int, int, int);
void unloadEtm(int);
void selectEventData(int);
int getEmptyObjectDataSlot(void);
int getActorSlotByShpId(int);
int hasScriptedDefeat(int);
void walkActorToCoordinate(int, SVECTOR*);
int isActorWalkDone(int);
int setActorAwake(int, int);
int setActorsAwake(int);
void setActorInactive(int actorSlot, int inactive);
int isActionUnlocked(u_int);
void setActionUnlocked(u_int);
void releaseActorControl(int actorSlot);
void despawnActor(int);
int func_8008C458(int, int, CVECTOR*, SVECTOR*);
void getFramebufferEffectScale(VECTOR* arg0);
void getFramebufferEffectTint(CVECTOR* arg0);
void getFramebufferEffectOffset(VECTOR* arg0);
int claimOverlayBuffer(int owner);
int freeOverlayBuffer(int owner);
int itemIdIsInInventory(int);
int func_8008631C(int arg0, int arg1, int targetActor, int targetLimb, void* arg4);
int func_800863A4(int arg0, int arg1, int targetActor, int arg3, SVECTOR* arg4,
    SVECTOR* arg5, ActionOutcome* arg6);
int func_80089104(void);
int setTileBlocked(int, int, int, int);
void setEnteredDoor(int door);
void clearCulledGeometry(void);
int func_8008C49C(int arg0, int arg1);
int func_8008D2C0(SVECTOR arg0[]);
void setCloudstonesPaused(int);
void setCloudstoneFreezeTimer(int);
short func_8008DA24(int arg0, int arg1);
short getTerrainHeight(int x, int z);
short func_8008DD0C(int arg0, int arg1);
int func_8008DDA8(int arg0, int arg1);
void setCloudstoneMoving(int index, int moving);
int func_8008E320(int arg0);
int roomHasNoSoundBank(void);
short func_8008E4AC(void);
void setBackgroundParallax(int, int);
void setBackgroundVisible(int);
void func_8008EB04(int* arg0, int* arg1);
int loadBackground(int);
int pollBackgroundLoad(void);
int unloadBackground(void);
int func_8008B6FC(void);
int getCollisionMapDimensions(UNUSED int arg0);
void func_8008F29C(int arg0, int arg1);
void func_8008F30C(int arg0, int arg1);
void func_8008F440(void);
void func_8008F9A4(int arg0, int arg1);
void func_8008FAC8(void);
void func_8008FDC4(void);
void func_80090434(void);
void func_80090B28(void);

// Avoids breaking .bss order
#ifndef VS_146C_INCLUDE
extern int D_800F1868;
extern int firstPersonRendering;
extern u_short D_800F1CDC;
extern short D_800F1D00;
extern u_char D_800F1D70[];
extern short D_800F1D98[10];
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

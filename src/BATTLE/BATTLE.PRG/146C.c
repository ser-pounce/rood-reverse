#include "common.h"
#define VS_146C_INCLUDE
#include "146CPrivate.h"
#include "2842CPrivate.h"
#include "2EA3CPrivate.h"
#include "30DB0Private.h"
#include "38C1CPrivate.h"
#include "40564Private.h"
#include "44F14Private.h"
#include "4B16C.h"
#include "4DEA8Private.h"
#include "57B1C.h"
#include "58578.h"
#include "5BF94Private.h"
#include "6E4CCPrivate.h"
#include "74088Private.h"
#include "7DDDCPrivate.h"
#include "battleUnk.h"
#include "cameraPrivate.h"
#include "entity.h"
#include "mainInterface.h"
#include "mpdPrivate.h"
#include "zone.h"
#include "src/SLUS_010.40/main.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/actions.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameFlags.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/graphics.h"
#include "src/SLUS_010.40/inventory.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/modifiers.h"
#include "src/SLUS_010.40/pad.h"
#include "src/SLUS_010.40/sound.h"
#include "src/SLUS_010.40/zoneState.h"
#include "src/SLUS_010.40/zones.h"
#include "src/BATTLE/INITBTL.PRG/18.h"
#include "build/assets/SLUS_010.40/vs_main_actorNames.h"
#include "insertTPage.h"
#include "scratch.h"
#include "tilePosition.h"
#include <abs.h>
#include <libetc.h>
#include <libgpu.h>
#include <libgte.h>
#include <limits.h>
#include <memory.h>
#include <rand.h>
#undef VS_146C_INCLUDE

#define CAMERA_INPUT_LOCKED()                                                           \
    ((D_800F196C == 3) || ((D_800F196C == 2) && ((cameraMode == 4) || (cameraMode == 11))))

typedef struct {
    u_int unk0;
    u_int unk4;
    ActionOutcome unk8;
    ActionOutcome unk854[4];
    int unk2984;
    int unk2988;
    u_char unk298C;
    u_char unk298D;
    char unk298E;
    char unk298F;
    SVECTOR unk2990;
    SVECTOR unk2998;
    func_800C1564_t unk29A0;
    func_800C1564_t unk29B0;
    D_800F19CC_t5 unk29C0[23];
    int unk2BE8;
    int unk2BEC;
    int unk2BF0;
    int unk2BF4;
    int unk2BF8;
    int unk2BFC;
    u_short unk2C00;
    char unk2C02;
    char unk2C03;
    char previousChainInput;
    char battleAbilityInputSuccessful;
    char battleAbilityInputAttempted;
    char unk2C07;
    u_short battleAbilityTimer;
    u_short battleAbilityTargetWindow;
    short unk2C0C;
    short unk2C0E;
} D_800F19CC_t;

typedef struct {
    MpdRoomSectionA* unk0;
    vs_ActorPosition unk4;
    int unk10;
} D_800F1910_t;

typedef struct {
    int count;
    GeometryObject object;
    MeshHeader mesh;
    MpdQuad quad;
} D_800E8548_t;

typedef struct {
    int unk0[4];
} func_80077DF0_t2;

typedef struct {
    int unk0[17];
    func_80077DF0_t2 unk44;
} func_80077DF0_t3;

typedef struct {
    VECTOR position;
    VECTOR lookAt;
} func_80077DF0_t;

typedef struct {
    int unk0;
    MpdRoomSectionA* unk4;
} D_800F1D28_t;

typedef struct {
    int unk0;
    int unk4;
    int model;
    int unkC;
    int blade;
    int unk14;
    int shield;
    int unk1C;
    int effect;
    int effectSize;
    int weaponEffect;
    int weaponEffectSize;
} ZudHeader;

typedef struct {
    int count;
    vs_Warp* values[7];
} D_800F1D08_t;

typedef struct {
    long mpdOffset;
    int mpdLen;
    long enemiesOffset;
    int enemiesLen;
    long timOffset;
    int timLen;
    int musicId;
} ZndHeader;

typedef struct {
    POLY_FT4 poly[10];
    SPRT sprite[10];
    DR_MODE drawModes[10];
} D_800F1ABC_t;

typedef struct {
    int roomSectionOffset;
    u_short roomSectionLen;
    int triggerSectionOffset;
    u_short triggerSectionLen;
    int entryScriptOffset;
    u_short entryScriptLen;
    int triggeredScriptsOffset;
    u_short triggeredScriptsLen;
    int enemySectionOffset;
    int enemySectionLen;
    int lootSectionOffset;
    int lootSectionLen;
} MpdHeader;

typedef struct {
    u_char type;
    u_char unk1;
    u_char unk2;
    u_char unk3;
    u_short flag;
    u_char flagMin;
    u_char flagMax;
    u_char slot;
    u_char unk9;
    u_char x;
    u_char z;
    u_char y;
    u_char direction;
    u_short model;
    u_char unk10[0x18];
} MpdCubeSpawn;

int loadMpdRoomSection(int, void* data);
static void updateCulledGeometry(int, vs_TilePosition*);
int func_80077F70(void);
int func_80078828(int);
int func_800792E4(int arg0, int arg1, int arg2);
void computeSphericalOffset(VECTOR*, VECTOR*, SphericalValues*);
void setCameraPositionFromAngles(SphericalValues* arg0);
void setCameraLookAtFromAngles(SphericalValues* arg0);
void func_8007B10C(int, int, int, short, short);
int warpToMap(vs_Warp*, int, int);
int warpToZone(vs_Warp*, int, int);
int func_8007C694(int, int, int, int, int);
int func_8007F434(void);
int getActionCost(u_int, vs_ActorStats*, int);
void func_80085B10(int, ActionOutcome*, ActionOutcome*, int);
void func_80086754(int, vs_ActorStats*);
void applyBattleAbilityEffect(ActionEffects*);
void func_80088CA0(void);
void enableDispMask(void);
void disableDispMask(void);
int func_8008ABF0(int arg0);
void func_8008B320(void);
void func_8008B390(int arg0, int* arg1);
int func_8008B4C8(char arg0);
static void loadZnd(int id);
void loadMpd(int arg0);
void loadZndTims(void*);
int showRoom(int);
int hideRoom(int);
void func_8008B2E0(void* arg0, int arg1, int arg2, int arg3);
void func_8008B4BC(int arg0);
void vsBattleNop2(int arg0);
ZoneContextBounds* getMapBounds(int arg0);
void func_8008B1FC(void*);
void func_8008B590(MATRIX*, int);
void func_8008B8F8(char (*arg0)[12]);
void func_8008B960(int, int, int);
static D_800F1D08_t* findDoorsAtTile(int, int, int);
MpdRoomSectionA* func_8008BC04(int, int, int);
int func_8008BEBC(MpdRoomSectionA* arg0);
int func_8008BF48(MpdRoomSectionA*);
void func_8008C0C0(void);
void func_8008C070(int arg0, MpdRoomSectionA* arg1);
int func_8008C1C8(MpdRoomSectionA* arg0);
int cullGeometryForView(int tileX, int tileZ, int surface, int zoom);
void func_8008C538(void);
void func_8008C6B4(int, int);
int func_8008C8A8(void);
void func_8008CEB0(void);
int func_8008D418(void);
MpdRoomSection13* func_8008D508(int arg0, int arg1, int arg2);
void func_8008D5FC(MpdRoomSectionA* arg0);
void func_8008D658(MpdRoomSectionA*);
void func_8008D710(void);
int getDoorId(int);
void func_8008DF14(void);
void func_8008DEAC(MpdRoomSection9* arg0, int arg1);
void func_8008E19C(int arg0, int arg1, short arg2, u_int arg3);
MpdRoomSection13* func_8008E370(int* arg0);
MpdRoomSectionA* func_8008E3B8(int* arg0);
MpdRoomSection9* func_8008E400(int*);
void func_8008E480(int arg0);
void func_800E4C64(int);
void setCloudstonePalette(int);
void loadMpdLootSection(void* arg0);
void func_8008E6DC(int);
void func_8008E8F8(void);
void func_8008E938(void);
int func_8008EA90(int arg0);
void func_8008FA14(D_800F1DD4_t*);
void func_80090A1C(D_800F1DD4_t*);

extern const Skybox skybox;
extern char D_800E8184[];
extern u_char D_800E8194[];
extern u_char D_800E81B4[];
extern u_char D_800E81C4[];
extern u_char D_800E81D4[];
extern char wepIdCategories[];
extern u_char D_800E8200[];
extern int D_800E8204[];
extern u_short D_800E82F4[];
extern int (*hitFunctions[])(vs_Action*, ActionEffects*, ActionEffects*, int, int);
extern int (*attackPrerequisiteFunctions[])(vs_Action*, u_char*);
extern int (*actionEffectMediators[])(
    vs_Action*, ActionEffects*, ActionEffects*, int, int);
extern short (*statCalculators[])(vs_Action*, ActionEffects*, ActionEffects*, int, int);
extern int D_800E8490;
extern int D_800E8494;
extern int D_800E8498;
extern short D_800E849C[];
extern char D_800E84AC[][4];
extern D_800E8548_t D_800E8548;
extern RECT D_800E85BC;
extern RECT D_800E85C4;

int D_800F1858;
int D_800F185C;
int D_800F1860;
int D_800F1864;
int D_800F1868;
int renderAllGeometry;
void* D_800F1870;
int D_800F1874;
UNUSED int D_800F1878[2];
ZoneContext zoneContext;
vs_MenuResult* D_800F18EC;
u_int cameraMode;
int D_800F18F4;
char overlayBufferOwner;
int D_800F18FC;
vs_LootListNode* lootListHead;
CameraTransition* vs_battle_cameraTransition;
int D_800F1908;
int D_800F190C;
D_800F1910_t D_800F1910;
vs_Actor* vs_battle_actors[16];
int D_800F1968;
u_int D_800F196C;
DR_STP D_800F1970[2];
DR_STP D_800F1988[2];
int recordRoomSeen;
u_char D_800F19A8[32];
int firstPersonRendering;
D_800F19CC_t* D_800F19CC;
SphericalCamera vs_battle_cameraCurrentSpherical;
vs_Actor* vs_battle_player;
u_int D_800F1A00;
u_int D_800F1A04;
u_int lastValue;
int D_800F1A0C;
short armorDpAdjustmentAmounts[8];
int D_800F1A20;
SVECTOR D_800F1A28;
VECTOR D_800F1A30;
int framebufferEffectUsesPreviousFrame;
u_int D_800F1A44;
u_int vs_battle_screenTransitionStep;
int D_800F1A50[6];
VECTOR D_800F1A68;
CVECTOR D_800F1A78;
DR_MODE vs_battle_screenTransitionDrMode[2];
int vs_battle_screenTransitionEffect;
char D_800F1A9C[4];
int vs_battle_screenTransitionAlpha;
int vs_battle_screenTransitionWipeAngle;
int vs_battle_screenTransitionSpeed;
vs_Warp vs_battle_spawnPoint;
D_800F1ABC_t* D_800F1ABC;
ScreenTransitionWipePoly vs_battle_screenTransitionWipePolyF4[2];
POLY_G4 vs_battle_screenTransitionEdgePolyG4[2];
POLY_F4 vs_battle_screenTransitionPolyF4[2];
int D_800F1B98;
int D_800F1B9C;
int D_800F1BA0;
u_short D_800F1BA4;
u_short* D_800F1BA8;
D_800F1BAC_t (*D_800F1BAC)[32];
D_800F1BB0_t D_800F1BB0;
void* D_800F1BB8;
char D_800F1BBC;
short vs_battle_doorEntered;
void* vs_battle_sceneBuffer;
ManualDisplayState vs_battle_manualDisplayState;
vs_Menu9CursorMemory vs_battle_menu9CursorMemory;
MpdRoomSection vs_battle_roomData;
DVECTOR* D_800F1CBC;
void* D_800F1CC0;
vs_Warp D_800F1CC8;
short D_800F1CD4;
char D_800F1CD6;
int vs_battle_submenuState;
u_short D_800F1CDC;
VECTOR D_800F1CE0[2];
short D_800F1D00;
D_800F1D08_t D_800F1D08;
D_800F1D28_t D_800F1D28[8];
short cloudstoneFreezeTimer;
short D_800F1D6A;
u_short D_800F1D6C;
u_char cloudstonesPaused;
char cloudstonesAltPalette;
u_char D_800F1D70[8];
int D_800F1D78[5];
UNUSED int D_800F1D90[2];
short D_800F1D98[10];
vs_CdQueueSlot* backgroundImageCdSlot;
vs_CdQueueSlot* backgroundLayoutCdSlot;
short backgroundOffsetX;
short backgroundOffsetY;
short backgroundParallaxX;
short backgroundParallaxY;
short particleEffectSound;
short backgroundTexturePageCount;
short D_800F1DC0;
short D_800F1DC2;
short D_800F1DC4;
char D_800F1DC6;
char D_800F1DC7;
char backgroundTexturePage;
u_char backgroundVisible;
char D_800F1DCA;
char particleEffectDrift;
BackgroundLayout* backgroundLayout;
u_long* backgroundImageBuffer;
D_800F1DD4_t* D_800F1DD4;

void func_80069C6C(int arg0)
{
    ActionEffects const* effects;

    if (arg0 != 0) {
        return;
    }

    effects = &D_800F19CC->unk854[D_800F19CC->unk0 & 3].sourceEffects;

    if (effects->affected.actor.slot == 0) {
        return;
    }

#ifndef NON_MATCHING
    {
        int hasTarget = effects->affected.actor.slot != 0;
        if (!hasTarget) {
            return;
        }
    }
#endif

    if ((D_800F19CC->battleAbilityTargetWindow == 0) && (func_80078828(0) != 0)) {
        D_800F19CC->battleAbilityTargetWindow =
            D_800F19CC->battleAbilityTimer + vs_gametime_vblanksPerFrame * 2;
    }
}

static void dropPendingActions(void)
{
    int i;

    for (i = 0; i < 16; ++i) {

        vs_Actor* actor = vs_battle_actors[i];

        if ((actor != NULL) && (actor->commandState == commandStatePending)
            && (vs_battle_actors[i]->command == actorCommandAction)) {
            actor->commandState = commandStateDropped;
        }
    }
}

void func_80069D78(void)
{
    syncCameraAnglesFromPosition(NULL);
    vs_scratch.firstPersonViewFacing =
        ((vs_scratch.firstPersonViewFacing & 0x7FFF) | (renderAllGeometry << 0x10));
}

/*
 * Wipes the entire saved enemy state for all zones.
 */
static void clearSavedZoneEnemies(void)
{
    vs_main_savedZoneEnemiesIndex = 0;
    vs_main_bzero(vs_main_savedZoneEnemies, sizeof vs_main_savedZoneEnemies);
}

/*
 * Resets the saved enemy state for a single zone.
 */
static void forgetZoneEnemies(int mapId, int zndId)
{
    int i;

    for (i = 0; i < 4; ++i) {
        if ((vs_main_savedZoneEnemies[i].mapId == mapId)
            && (vs_main_savedZoneEnemies[i].zndId == zndId)) {
            vs_main_bzero(vs_main_savedZoneEnemies[i].enemies,
                sizeof vs_main_savedZoneEnemies[i].enemies);
        }
    }
}

/**
 * Looks up the saved state of an enemy in the current zone.
 *
 * @param spawnIndex The enemy's index in the zone's spawn data.
 * @return The enemy's saved state, or NULL if not stored.
 */
static vs_SavedEnemyState* findSavedEnemy(int spawnIndex)
{
    int i;
    vs_SavedEnemyState* enemy = NULL;

    for (i = 0; i < 8; ++i) {
        if (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].enemies[i].spawnIndex
            == (spawnIndex + 1)) {
            enemy = &vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].enemies[i];
        }
    }

    return enemy;
}

/**
 * Returns a slot for storing an enemy's state, preferentially reusing one
 * already assigned for this enemy.
 *
 * @param spawnIndex The enemy's index in the zone's spawn data.
 * @return The enemy's existing entry, or the next slot.
 */
static vs_SavedEnemyState* getSavedEnemySlot(int spawnIndex)
{
    int i;
    vs_SavedEnemyState* enemy = NULL;

    for (i = 0; i < 8; ++i) {
        if (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].enemies[i].spawnIndex
            == (spawnIndex + 1)) {
            enemy = &vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].enemies[i];
            break;
        }
    }

    if (enemy == NULL) {
        i = vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].nextSlot;
        enemy = &vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].enemies[i];
        ++vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].nextSlot;

        if (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].nextSlot > 7) {
            vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].nextSlot = 0;
        }
    }

    return enemy;
}

/**
 * Saves an enemy's stats, statuses and position for the current zone. Does nothing for
 * actors without a spawn index.
 *
 * @param actorSlot The actor to save.
 * @param hidden Saved as the enemy's hidden value.
 */
void vs_battle_saveEnemyState(int actorSlot, int hidden)
{
    vs_ActorPosition position;
    int i;
    vs_SavedEnemyState* state;
    vs_ActorStats const* stats;
    vs_Actor const* actor = vs_battle_actors[actorSlot];

    if ((actor == NULL) || (actor->spawnIndex == actorSpawnIndexNone)) {
        return;
    }

    stats = actor->stats;
    state = getSavedEnemySlot(actor->spawnIndex);
    state->spawnIndex = actor->spawnIndex + 1;
    state->currentHp = stats->currentHp;
    state->maxHp = stats->maxHp;
    state->currentMp = stats->currentMp;
    state->maxMp = stats->maxMp;
    state->strength = stats->baseStrength;
    state->intelligence = stats->baseIntelligence;
    state->agility = stats->baseAgility;

    for (i = 0; i < 6; ++i) {
        state->limbHp[i] = stats->limbs[i].currentHp;
    }

    state->statuses = stats->statuses;

    if (vs_battle_getActorFlags(actorSlot) & 0x01000000) {
        state->hidden = hidden;
        state->currentHp = 1;
    } else {
        state->hidden = hidden;
    }

    state->aiState = packAiState(actorSlot);

    vs_battle_getActorPosition(actorSlot, &position);
    func_800A36E0(actorSlot, stats->walkType, &position);

    state->tile = position.tile;
}

static inline void linkCombatant(vs_Actor* actor, int slot)
{
    if (slot != 0) {
        actor->nextCombatant = vs_battle_actors[0]->nextCombatant;
        vs_battle_actors[0]->nextCombatant = actor;
    } else {
        actor->nextCombatant = NULL;
    }
}

static int insertCombatant(vs_Actor* actor)
{
    if ((actor->role & actorRoleCombatant) && (actor->slot != 0)) {
        int i;

        for (i = 0; i < 16; ++i) {
            if ((vs_battle_actors[i] != NULL)
                && (vs_battle_actors[i]->nextCombatant == actor)) {
                return 0;
            }
        }

        linkCombatant(actor, actor->slot);

        return 1;
    }

    return 0;
}

static int removeCombatant(vs_Actor* actor)
{
    if (actor->slot != 0) {
        int i;

        for (i = 0; i < 16; ++i) {
            if (vs_battle_actors[i] != NULL
                && vs_battle_actors[i]->nextCombatant == actor) {
                vs_battle_actors[i]->nextCombatant = actor->nextCombatant;
                actor->nextCombatant = NULL;
                return 1;
            }
        }
    }

    return 0;
}

static int removeActorBySlot(u_int actorSlot, int hidden)
{
    if (actorSlot < 16) {

        vs_Actor* actor = vs_battle_actors[actorSlot];

        if (actor != NULL) {
            int i;

            vs_battle_saveEnemyState(actorSlot, hidden);

            if (actor->role == actorRoleModelOnly) {
                func_8009F530(actorSlot);
                func_80099D6C(actorSlot);
            } else {
                func_8009CFB0(actorSlot);
                if (actor->modelType == actorModelDoubleShp) {
                    func_8009CFB0(actorSlot + 4);
                }
            }

            func_800E7454(actor);

            for (i = 0; i < 16; ++i) {
                if (vs_battle_actors[i]->nextCombatant == actor) {
                    vs_battle_actors[i]->nextCombatant = actor->nextCombatant;
                    break;
                }
            }

            vs_main_freeHeap(actor);

            vs_battle_actors[actorSlot] = NULL;
        }

        return 1;
    }

    return 0;
}

void vs_battle_applyWeaponStats(vs_Weapon* target, vs_WeaponData const* source)
{
    int i;

    vs_main_memcpy(&target->blade, (void*)&source->blade, sizeof target->blade);
    vs_main_memcpy(&target->grip, (void*)&source->grip, sizeof target->grip);

    for (i = 0; i < 3; ++i) {
        vs_main_memcpy(&target->gems[i], (void*)&source->gems[i], sizeof source->gems[i]);
    }

    target->wepId = source->blade.wepId;
    target->dropRate = source->dropRate;
    target->index = source->index;
    target->blade.material = source->material;
    target->damageType = source->blade.damageType;
    target->costType = source->blade.costType;
    target->damageTypeValue = source->grip.damageTypeValues[target->damageType];
    target->cost = source->blade.cost;
    target->cooldown = source->blade.cooldown;
    target->range = source->blade.range;
    target->currentDp = source->blade.currentDp;
    target->maxDp = source->blade.maxDp;

    target->currentPp = source->blade.currentPp;
    target->maxPp = source->blade.maxPp;
    target->currentStr = target->baseStr =
        source->blade.strength + source->grip.strength + source->gems[0].strength
        + source->gems[1].strength + source->gems[2].strength;
    target->currentInt = target->baseInt =
        source->blade.intelligence + source->grip.intelligence
        + source->gems[0].intelligence + source->gems[1].intelligence
        + source->gems[2].intelligence;
    target->currentAgility = target->baseAgility =
        source->blade.agility + source->grip.agility + source->gems[0].agility
        + source->gems[1].agility + source->gems[2].agility;

    for (i = 0; i < 6; ++i) {
        target->classAffinityBaseline.class[i] = target->classAffinity.class.buffed[i] =
            target->classAffinity.class.unbuffed[i] =
                source->blade.classes[i] + source->gems[0].classes[i]
                + source->gems[1].classes[i] + source->gems[2].classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->classAffinityBaseline.affinity[i] =
            target->classAffinity.affinity.buffed[i] =
                target->classAffinity.affinity.unbuffed[i] =
                    source->blade.affinities[i] + source->gems[0].affinities[i]
                    + source->gems[1].affinities[i] + source->gems[2].affinities[i];
        target->affinityBuff[i] = 0;
    }

    for (i = 0; i < 24; ++i) {
        target->name[i] = source->name[i];
    }
}

void vs_battle_applyShieldStats(vs_Shield* target, vs_ShieldData const* source)
{
    int i;

    vs_main_memcpy(&target->base, (void*)&source->base, sizeof source->base);

    for (i = 0; i < 3; ++i) {
        vs_main_memcpy(&target->gems[i], (void*)&source->gems[i], sizeof target->gems[i]);
    }

    target->wepId = source->base.wepId;
    target->dropRate = source->dropRate;
    target->index = source->index;
    target->base.material = source->material;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = source->base.damageTypeValues[i];
    }

    target->currentDp = source->base.currentDp;
    target->maxDp = source->base.maxDp;
    target->currentPp = source->base.currentPp;
    target->maxPp = source->base.maxPp;
    target->currentStr = target->baseStr =
        source->base.strength + source->gems[0].strength + source->gems[1].strength
        + source->gems[2].strength;
    target->currentInt = target->baseInt =
        source->base.intelligence + source->gems[0].intelligence
        + source->gems[1].intelligence + source->gems[2].intelligence;
    target->currentAgility = target->baseAgility =
        source->base.agility + source->gems[0].agility + source->gems[1].agility
        + source->gems[2].agility;

    for (i = 0; i < 6; ++i) {
        target->classAffinityBaseline.class[i] = target->classAffinity.class.buffed[i] =
            target->classAffinity.class.unbuffed[i] =
                source->base.classes[i] + source->gems[0].classes[i]
                + source->gems[1].classes[i] + source->gems[2].classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->classAffinityBaseline.affinity[i] =
            target->classAffinity.affinity.buffed[i] =
                target->classAffinity.affinity.unbuffed[i] =
                    source->base.affinities[i] + source->gems[0].affinities[i]
                    + source->gems[1].affinities[i] + source->gems[2].affinities[i];
        target->affinityBuff[i] = 0;
    }
}

void applyAccessoryStats(vs_Accessory* target, vs_AccessoryData* source)
{
    int i;

    vs_main_memcpy(target, &source->base, sizeof target->base);

    target->currentStr = source->base.strength;
    target->currentInt = source->base.intelligence;
    target->currentAgility = source->base.agility;
    target->dropRate = source->dropRate;
    target->index = source->index;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = source->base.damageTypeValues[i];
    }

    for (i = 0; i < 6; ++i) {
        target->classes[i] = source->base.classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->affinities[i] = source->base.affinities[i];
    }
}

void applyArmorStats(vs_Armor* target, vs_ArmorData* source)
{
    int i;

    vs_main_memcpy(&target->base, &source->base, sizeof target->base);

    target->base.material = source->material;
    target->currentDp = source->base.currentDp;
    target->maxDp = source->base.maxDp;
    target->currentStr = target->baseStr = source->base.strength;
    target->currentInt = target->baseInt = source->base.intelligence;
    target->currentAgility = target->baseAgility = source->base.agility;
    target->index = source->index;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = source->base.damageTypeValues[i];
    }

    for (i = 0; i < 6; ++i) {
        signed char v = source->base.classes[i];
        target->classAffinity.class.unbuffed[i] = v;
        target->classAffinity.class.buffed[i] = v;
        target->classAffinityBaseline.class[i] = v;
    }

    for (i = 0; i < 7; ++i) {
        signed char v = source->base.affinities[i];
        target->affinityBuff[i] = 0;
        target->classAffinity.affinity.unbuffed[i] = v;
        target->classAffinity.affinity.buffed[i] = v;
        target->classAffinityBaseline.affinity[i] = v;
    }

    target->dropRate = source->dropRate;
    target->unk99 = source->unk32;
}

void vs_battle_copyInventoryBladeStats(
    vs_Equipment* target, vs_InventoryBlade const* source)
{
    int i;
    vs_InventoryBlade const* tempBlade;

    target->id = source->id;
    target->subId = source->subId;
    target->wepId = source->wepId;
    target->category = source->category;
    target->currentDp = source->currentDp;
    target->maxDp = source->maxDp;
    target->currentPp = source->currentPp;
    target->maxPp = source->maxPp;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;
    target->cost = source->cost;
    target->damageType = source->damageType;
    target->costType = source->costType;
    target->cooldown = source->cooldown;
    target->range = source->range;
    target->index = source->index;

    tempBlade = source;

    for (i = 0; i < 6; ++i) {
        target->classes[i] = tempBlade->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->affinities[i] = tempBlade->affinities[i];
    }

    target->material = source->material;
}

void vs_battle_copyInventoryGripStats(
    vs_Equipment* target, vs_InventoryGrip const* source)
{
    int i;

    target->id = source->id;
    target->subId = source->subId;
    target->category = source->category;
    target->gemSlots = source->gemSlots;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;
    target->index = source->index;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = source->damageTypeValues[i];
    }
}

void vs_battle_copyInventoryArmorStats(
    vs_Equipment* target, vs_InventoryArmor const* source)
{
    int i;
    vs_InventoryArmor const* tempArmor;

    target->id = source->id;
    target->subId = source->subId;
    target->wepId = source->wepId;
    target->category = source->category;
    target->currentDp = source->currentDp;
    target->maxDp = source->maxDp;
    target->currentPp = source->currentPp;
    target->maxPp = source->maxPp;
    target->gemSlots = source->gemSlots;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;
    target->index = source->index;

    tempArmor = source;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = tempArmor->damageTypeValues[i];
    }

    for (i = 0; i < 6; ++i) {
        target->classes[i] = tempArmor->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->affinities[i] = tempArmor->affinities[i];
    }

    target->material = source->material;
}

void vs_battle_copyInventoryGemStats(vs_Equipment* target, vs_InventoryGem const* source)
{
    int i;

    target->id = source->id;
    target->subId = source->subId;
    target->gemEffect = source->gemEffect;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;
    target->index = source->index;

    for (i = 0; i < 6; ++i) {
        target->classes[i] = source->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->affinities[i] = source->affinities[i];
    }
}

void vs_battle_applyWeapon(vs_Weapon* target, vs_InventoryWeapon const* source)
{
    int i;

    vs_WeaponData* tempWeapon = vs_main_allocHeapR(sizeof *tempWeapon);
    vs_main_bzero(tempWeapon, sizeof *tempWeapon);

    if (source != NULL) {

        tempWeapon->index = source->index;

        if (source->blade != 0) {
            vs_battle_copyInventoryBladeStats(
                &tempWeapon->blade, &vs_main_inventory.blades[source->blade - 1]);
            tempWeapon->material = vs_main_inventory.blades[source->blade - 1].material;
        }

        if (source->grip != 0) {
            vs_battle_copyInventoryGripStats(
                &tempWeapon->grip, &vs_main_inventory.grips[source->grip - 1]);
        }

        for (i = 0; i < 3; ++i) {
            if (source->gems[i] != 0) {
                vs_battle_copyInventoryGemStats(
                    &tempWeapon->gems[i], &vs_main_inventory.gems[source->gems[i] - 1]);
            }
        }

        for (i = 0; i < 24; ++i) {
            tempWeapon->name[i] = source->name[i];
        }
    }

    vs_battle_applyWeaponStats(target, tempWeapon);
    vs_main_freeHeapR(tempWeapon);
}

void vs_battle_applyShield(vs_Shield* target, vs_InventoryShield const* source)
{
    vs_ShieldData* tempShield = vs_main_allocHeapR(sizeof *tempShield);
    vs_main_bzero(tempShield, sizeof *tempShield);

    if (source != NULL) {
        int i;

        tempShield->index = source->index;

        vs_battle_copyInventoryArmorStats(&tempShield->base, &source->base);

        tempShield->material = source->base.material;

        for (i = 0; i < 3; ++i) {
            if (source->gems[i] != 0) {
                vs_battle_copyInventoryGemStats(&tempShield->gems[i],
                    &vs_main_inventory.gems[(source->gems[i] & 0x7F) - 1]);
            }
        }
    }

    vs_battle_applyShieldStats(target, tempShield);
    vs_main_freeHeapR(tempShield);
}

void vs_battle_applyArmor(vs_Armor* target, vs_InventoryArmor const* source)
{
    vs_ArmorData* tempArmor = vs_main_allocHeapR(sizeof *tempArmor);
    vs_main_bzero(tempArmor, sizeof *tempArmor);

    if (source != NULL) {
        tempArmor->index = source->index;

        vs_battle_copyInventoryArmorStats(&tempArmor->base, source);

        tempArmor->material = source->material;
    }

    applyArmorStats(target, tempArmor);
    vs_main_freeHeapR(tempArmor);
}

void vs_battle_applyAccessory(vs_Accessory* target, vs_InventoryArmor const* source)
{
    vs_AccessoryData* tempAccessory = vs_main_allocHeapR(sizeof *tempAccessory);
    vs_main_bzero(tempAccessory, sizeof *tempAccessory);

    if (source != NULL) {
        tempAccessory->index = source->index;

        vs_battle_copyInventoryArmorStats(&tempAccessory->base, source);
    }

    applyAccessoryStats(target, tempAccessory);
    vs_main_freeHeapR(tempAccessory);
}

void vs_battle_nop0(UNUSED vs_ActorStats* _) { }

void func_8006B214(void)
{
    vs_ActorStats* stats = vs_battle_player->stats;

    if (stats->statuses & 0x100000) {
        func_80093FEC(stats->actorSlot, 0, 0x100000, 1);
        func_80086754(0x100000, stats);
    }
}

void func_8006B270(void)
{
    vs_ActorStats* stats = vs_battle_player->stats;

    if (stats->statuses & 0x01E00000) {
        func_80093FEC(stats->actorSlot, 0, stats->statuses & 0x01E00000, 1);
        func_80086754(stats->statuses & 0x01E00000, stats);
    }
}

void func_8006B2D4(void)
{
    vs_ActorStats* stats = vs_battle_player->stats;

    if (stats->statuses & 0x1E000000) {
        func_80093FEC(stats->actorSlot, 0, stats->statuses & 0x1E000000, 1);
        func_80086754(stats->statuses & 0x1E000000, stats);
    }
}

void vs_battle_equipWeapon(vs_InventoryWeapon const* weapon)
{
    vs_ActorStats* stats;

    vs_battle_applyWeapon(&vs_battle_player->stats->weapon, weapon);
    vs_battle_nop0(vs_battle_player->stats);

    if (weapon == NULL) {
        vs_battle_player->equippedWeaponCategory = 10;
    } else {
        vs_battle_player->equippedWeaponCategory =
            vs_main_inventory.blades[weapon->blade - 1].category;
    }

    stats = vs_battle_player->stats;
    stats->currentRange.x = stats->weapon.range.x + stats->reach;
    stats->currentRange.y = stats->weapon.range.y + stats->reach;
    stats->currentRange.z = stats->weapon.range.z + stats->reach;
    stats->currentRange.angle = stats->weapon.range.angle;
    stats->currentRange.shape = 1;

    func_8006B214();
    func_8006B270();
}

void vs_battle_equipShield(vs_InventoryShield const* shield)
{
    vs_battle_applyShield(&vs_battle_player->stats->shield, shield);
    vs_battle_nop0(vs_battle_player->stats);
    func_8006B214();
    func_8006B2D4();
}

void vs_battle_equipArmor(int bodyPart, vs_InventoryArmor const* armor)
{
    vs_battle_applyArmor(&vs_battle_player->stats->limbs[bodyPart].armor, armor);
    vs_battle_nop0(vs_battle_player->stats);
    func_8006B214();
    func_8006B2D4();
}

void vs_battle_equipAccessory(vs_InventoryArmor const* accessory)
{
    vs_battle_applyAccessory(&vs_battle_player->stats->accessory, accessory);
    vs_battle_nop0(vs_battle_player->stats);
    func_8006B214();
    func_8006B2D4();
}

void vs_battle_saveBladeStats(vs_InventoryBlade* target, vs_Equipment const* source)
{
    int i;
    vs_InventoryBlade* tempBlade;

    target->id = source->id;
    target->subId = source->subId;
    target->wepId = source->wepId;
    target->category = source->category;
    target->currentDp = source->currentDp;
    target->maxDp = source->maxDp;
    target->currentPp = source->currentPp;
    target->maxPp = source->maxPp;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;
    target->cost = source->cost;
    target->damageType = source->damageType & 3;
    target->costType = source->costType & 7;
    target->cooldown = source->cooldown;
    target->range = source->range;

    tempBlade = target;

    for (i = 0; i < 6; ++i) {
        tempBlade->classes[i] = source->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        tempBlade->affinities[i] = source->affinities[i];
    }

    target->material = source->material;
}

void vs_battle_saveGripStats(vs_InventoryGrip* target, vs_Equipment const* source)
{
    int i;

    target->id = source->id;
    target->subId = source->subId;
    target->category = source->category;
    target->gemSlots = source->gemSlots;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;

    for (i = 0; i < 4; ++i) {
        target->damageTypeValues[i] = source->damageTypeValues[i];
    }
}

void vs_battle_saveGemStats(vs_InventoryGem* target, vs_Equipment const* source)
{
    int i;

    target->id = source->id;
    target->subId = source->subId;
    target->gemEffect = source->gemEffect;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;

    for (i = 0; i < 6; ++i) {
        target->classes[i] = source->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        target->affinities[i] = source->affinities[i];
    }
}

static void copyEquipmentStats(vs_InventoryArmor* target, vs_Equipment const* source)
{
    int i;
    vs_InventoryArmor* tempArmor;

    target->id = source->id;
    target->subId = source->subId;
    target->wepId = source->wepId;
    target->category = source->category;
    target->currentDp = source->currentDp;
    target->maxDp = source->maxDp;
    target->currentPp = source->currentPp;
    target->maxPp = source->maxPp;
    target->gemSlots = source->gemSlots;
    target->strength = source->strength;
    target->intelligence = source->intelligence;
    target->agility = source->agility;

    tempArmor = target;

    for (i = 0; i < 4; ++i) {
        tempArmor->damageTypeValues[i] = source->damageTypeValues[i];
    }

    for (i = 0; i < 6; ++i) {
        tempArmor->classes[i] = source->classes[i];
    }

    for (i = 0; i < 7; ++i) {
        tempArmor->affinities[i] = source->affinities[i];
    }

    target->material = source->material;
}

void vs_battle_copyWeaponStats(vs_InventoryWeapon* target, vs_Weapon* source)
{
    if (source->blade.id != 0) {
        int i;

        source->blade.currentDp = source->currentDp;
        source->blade.currentPp = source->currentPp;

        vs_battle_saveBladeStats(
            &vs_main_inventory.blades[target->blade - 1], &source->blade);
        vs_battle_saveGripStats(
            &vs_main_inventory.grips[target->grip - 1], &source->grip);

        for (i = 0; i < 3; ++i) {
            if (source->gems[i].id != 0) {
                vs_battle_saveGemStats(
                    &vs_main_inventory.gems[target->gems[i] - 1], &source->gems[i]);
            }
        }

        for (i = 0; i < 24; ++i) {
            target->name[i] = source->name[i];
        }
    }
}

void vs_battle_copyShieldStats(vs_InventoryShield* target, vs_Shield* source)
{
    if (source->base.id != 0) {
        int i;

        source->base.currentDp = source->currentDp;
        source->base.currentPp = source->currentPp;

        copyEquipmentStats(&target->base, &source->base);

        for (i = 0; i < 3; ++i) {
            if (source->gems[i].id != 0) {
                vs_battle_saveGemStats(
                    &vs_main_inventory.gems[target->gems[i] - 1], &source->gems[i]);
            }
        }
    }
}

void vs_battle_copyArmorStats(vs_InventoryArmor* target, vs_Armor* source)
{
    if (source->base.id != 0) {
        source->base.currentDp = source->currentDp;
        copyEquipmentStats(target, &source->base);
    }
}

void vs_battle_copyAccessoryStats(vs_InventoryArmor* target, vs_Accessory const* source)
{
    if (source->base.id != 0) {
        copyEquipmentStats(target, &source->base);
    }
}

int dropWeaponRand(vs_LootedWeapon* looted, vs_Weapon* base)
{
    if (vs_main_getRand(0xFF) < base->dropRate) {
        int i;

        vs_battle_saveBladeStats(&looted->blade, &base->blade);
        vs_battle_saveGripStats(&looted->grip, &base->grip);

        for (i = 0; i < 3; ++i) {
            if (base->gems[i].id != 0) {
                vs_battle_saveGemStats(&looted->gems[i], &base->gems[i]);
            }
        }

        vs_main_memcpy(looted->name, base->name, sizeof looted->name);

        looted->difficultyFlags = 3;

        return 1;
    }

    return 0;
}

int dropShieldRand(vs_LootedShield* looted, vs_Shield* shield)
{
    if (vs_main_getRand(0xFF) < shield->dropRate) {
        int i;

        copyEquipmentStats(&looted->shield, &shield->base);

        for (i = 0; i < 3; ++i) {
            if (shield->gems[i].id != 0) {
                vs_battle_saveGemStats(&looted->gems[i], &shield->gems[i]);
            }
        }

        looted->difficultyFlags = 3;
        return 1;
    }

    return 0;
}

int dropAccessoryRand(LootedAccessory* looted, vs_Accessory* accessory)
{
    if (vs_main_getRand(0xFF) < accessory->dropRate) {

        copyEquipmentStats(&looted->accessory, &accessory->base);

        looted->difficultyFlags = 3;
        return 1;
    }

    return 0;
}

int dropArmorRand(LootedArmor* looted, vs_Armor* armor)
{
    if (vs_main_getRand(0xFF) < armor->dropRate) {
        int i;

        for (i = 0; i < 2; ++i) {
            if (looted[i].armor.id == 0) {

                copyEquipmentStats(&looted[i].armor, &armor->base);

                looted[i].difficultyFlags = 3;
                return 1;
            }
        }
    }

    return 0;
}

int dropMisc(vs_Loot* looted, vs_MiscDrop* items)
{
    int ret;
    int i;

    ret = 0;

    for (i = 0; i < 2; ++i) {

        looted->misc[i].id = items[i].id;

        if (looted->misc[i].id) {
            looted->misc[i].count = items[i].count;
            looted->misc[i].difficultyFlags = 3;
            ret = 1;
        }
    }

    return ret;
}

int dropMiscRand(vs_Loot* looted, vs_MiscDropRand* item)
{
    looted->misc[2].id = item->id;

    if (looted->misc[2].id) {
        if (vs_main_getRand(0xFF) < item->dropRate) {
            looted->misc[2].count = 1;
            looted->misc[2].difficultyFlags = 3;
            return 1;
        }
    }

    return 0;
}

void dropLoot(vs_Actor* enemy)
{
    int i;
    vs_ActorStats* stats = enemy->stats;
    vs_LootListNode* lootList = vs_main_allocHeapR(sizeof *lootList);

    if (lootList == NULL) {
        return;
    }

    vs_main_bzero(lootList, sizeof *lootList);

    lootList->actorSlot |= dropWeaponRand(&lootList->loot.weapon, &stats->weapon);
    lootList->actorSlot |= dropShieldRand(&lootList->loot.shield, &stats->shield);
    lootList->actorSlot |=
        dropAccessoryRand(&lootList->loot.accessory, &stats->accessory);

    for (i = 0; i < 6; ++i) {
        if (stats->limbs[i].armor.base.id != 0) {
            lootList->actorSlot |=
                dropArmorRand(lootList->loot.armor, &stats->limbs[i].armor);
        }
    }

    lootList->actorSlot |= dropMisc(&lootList->loot, stats->miscItems);
    lootList->actorSlot |= dropMiscRand(&lootList->loot, &stats->randomMiscItem);

    if (lootList->actorSlot != 0) {

        vs_LootListNode* node = lootListHead;
        int insertLoot = 1;

        while (node != NULL) {
            if (node->actorSlot == enemy->slot) {
                insertLoot = 0;
            }
            node = node->next;
        }

        if (insertLoot != 0) {
            int actorSlot = enemy->slot;
            vs_LootListNode* next = lootListHead;
            lootListHead = lootList;
            lootList->actorSlot = actorSlot;
            lootList->next = next;
            return;
        }
    }

    vs_main_freeHeapR(lootList);
}

void updateEnemyKills(vs_Actor* enemy)
{
    u_int actorTypeId = enemy->actorTypeId;

    if ((enemy->stats != NULL) && (enemy->role == actorRoleEngagedEnemy)) {

        vs_ActorStats* stats = enemy->stats;

        if (vs_main_scoredata.enemyKills[stats->enemyClass] < USHRT_MAX) {
            ++vs_main_scoredata.enemyKills[stats->enemyClass];
        }

        if (vs_main_scoredata.killStreakEnemyClass != (enemy->stats->enemyClass)) {
            vs_main_scoredata.killStreakEnemyClass = enemy->stats->enemyClass;
            vs_main_scoredata.killStreakEnemyCount = 0;
        } else if (vs_main_scoredata.killStreakEnemyCount < 100) {
            ++vs_main_scoredata.killStreakEnemyCount;
        }

        vs_main_scoredata.streakScore +=
            stats->maxHp + ((stats->maxHp * vs_main_scoredata.killStreakEnemyCount) / 2)
            + ((stats->maxHp * vs_main_scoredata.weaponKillStreak) / 2)
            + ((stats->maxHp * vs_main_scoredata.chainStreak) / 2);

        if (vs_main_scoredata.streakScore > 999999999) {
            vs_main_scoredata.streakScore = 999999999;
        }
    }

    if (actorTypeId < 256) {
        vs_main_scoredata.enemyKillFlags[actorTypeId / 32] |= 1 << (actorTypeId % 32);
    }
}

void updateWeaponKillStreak(UNUSED int arg0)
{
    vs_ActorStats* stats = vs_battle_player->stats;

    if (D_800F19CC->unk8.actionIndex >= 40) {
        return;
    }

    if (vs_main_scoredata.weaponKillStreakBladeCategory != stats->weapon.blade.category) {

        vs_main_scoredata.weaponKillStreakBladeCategory = stats->weapon.blade.category;
        vs_main_scoredata.weaponKillStreak = 0;

    } else if (vs_main_scoredata.weaponKillStreak < 100) {
        ++vs_main_scoredata.weaponKillStreak;
    }
}

void enemyDefeated(int arg0, int actorSlot, int arg2)
{
    vs_Actor* enemy = vs_battle_actors[actorSlot];

    if ((enemy->spawnIndex == actorSpawnIndexNone) || (enemy->defeated != 0)) {
        return;
    }

    if ((arg2 != 0) && (arg0 == 0)) {
        updateEnemyKills(enemy);
        updateWeaponKillStreak(0);
    }

    dropLoot(enemy);

    enemy->defeated = 1;
}

void func_8006C250(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        int temp_v0 = vs_battle_getActorFlags(i);
        if (!(temp_v0 & vsBattleActorFlagAnimated)) {
            vs_battle_setActorFlags(i, temp_v0 | vsBattleActorFlagAnimated);
        }
    }
}

void func_8006C2A0(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        int temp_v0 = vs_battle_getActorFlags(i);
        if (temp_v0 & vsBattleActorFlagAnimated) {
            vs_battle_setActorFlags(i, temp_v0 & ~vsBattleActorFlagAnimated);
        }
    }
}

void func_8006C2FC(void)
{
    int i;

    for (i = 1; i < 16; ++i) {
        func_8009E5C4(i);
    }

    func_8008B4C8(0);
    func_80095B70(1);

    D_800F1968 = 1;
}

void func_8006C350(void)
{
    int i;

    for (i = 1; i < 16; ++i) {
        func_8009E5C4(i);
    }

    func_80095B70(1);

    D_800F1968 = 1;
}

void func_8006C39C(void)
{
    func_8007B10C(13, 4, -4, -4, 0);
    vs_main_setClutState(0);
    func_8006C2A0();
    func_8008B4BC(1);
    setCloudstonesPaused(1);
    func_8008B4C8(0);
    func_8008E480(1);
    func_80095B70(1);

    D_800F1968 = 1;
}

void func_8006C40C(void)
{
    vs_main_setClutState(1);
    transformSceneColors(8, 4, 0, 0, 0);
    func_8006C250();
    func_8008B4BC(0);
    setCloudstonesPaused(0);
    func_8008B4C8(1);
    func_8008E480(0);
    func_80095B70(0);

    D_800F1968 = 0;
}

void nop1(void) { }

void startActorTrail(int actor, int bone) { startTrailEffect(actor, bone, 0, 0); }

void stopActorTrails(int actor, int bone) { fadeOutTrails(actor, bone); }

void func_8006C4C4(int effectId, ActionEffects* arg1, int reaction)
{
    VisualEffectRequest sp10;
    ActionOutcome* temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    sp10.effectId = effectId;
    sp10.count = 1;
    sp10.otherCount = 0;
    sp10.source.type = 4;
    sp10.source.value.actor.actor = temp_s0->sourceEffects.affected.actor.slot;
    sp10.source.value.actor.part = 0;

    if (arg1->kind == 0) {
        sp10.targets[0].type = 4;
        sp10.targets[0].value.actor.actor = arg1->affected.actor.slot;
        sp10.targets[0].value.actor.unk1 = reaction;
        sp10.targets[0].value.actor.part =
            findBoneIndex(arg1->affected.actor.slot, arg1->affected.actor.limb, 2);
    } else {
        sp10.targets[0].type = 5;
        sp10.targets[0].value.position = arg1->affected.position;
    }

    sp10.targets[0].unk2 = temp_s0->unk2;

    func_800CF3F8(&sp10, 0);
}

int func_8006C5AC(int arg0)
{
    vs_ActorPosition sp10;
    SVECTOR sp20;
    ActionOutcome* temp_s3;
    int i;

    temp_s3 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    for (i = 0; i < temp_s3->targetCount; ++i) {
        if (temp_s3->targetEffects[i].kind == 0) {

            vs_battle_getActorPosition(
                temp_s3->targetEffects[i].affected.actor.slot, &sp10);

            sp20.vx = sp10.position.vx;
            sp20.vz = sp10.position.vz;
            sp20.vy = sp10.position.vy;

            switch (temp_s3->targetEffects[i].affected.actor.reaction) {
            case reactionDamage:
            case reactionCritical:
            case reaction2:
            case reactionMiss:
                switch (vs_battle_actors[arg0]->equippedWeaponCategory) {
                case 1:
                    vs_main_panSfx(0x7E, 0x47, &sp20);
                    vs_main_panSfx(0x7E, 0x48, &sp20);
                    break;

                case 2:
                    vs_main_panSfx(0x7E, 0x49, &sp20);
                    vs_main_panSfx(0x7E, 0x4A, &sp20);
                    break;

                case 3:
                    vs_main_panSfx(0x7E, 0x4B, &sp20);
                    vs_main_panSfx(0x7E, 0x4C, &sp20);
                    break;

                case 4:
                    vs_main_panSfx(0x7E, 0x50, &sp20);
                    vs_main_panSfx(0x7E, 0x51, &sp20);
                    break;

                case 5:
                    vs_main_panSfx(0x7E, 0x52, &sp20);
                    vs_main_panSfx(0x7E, 0x53, &sp20);
                    break;

                case 6:
                    vs_main_panSfx(0x7E, 0x4D, &sp20);
                    break;

                case 7:
                    vs_main_panSfx(0x7E, 0x4E, &sp20);
                    vs_main_panSfx(0x7E, 0x4F, &sp20);
                    break;

                case 8:
                    vs_main_panSfx(0x7E, 0x54, &sp20);
                    vs_main_panSfx(0x7E, 0x55, &sp20);
                    break;

                case 10:
                    vs_main_panSfx(0x7E, 0x5B, &sp20);
                    vs_main_panSfx(0x7E, 0x5C, &sp20);
                    break;

                case 9:
                    vs_main_panSfx(0x7E, 0x69, &sp20);
                    vs_main_panSfx(0x7E, 0x6A, &sp20);
                    break;
                }

                break;

            case reaction3:
                vs_main_panSfx(0x7E, 0x33, &sp20);
                break;

            case reactionRecovery:
                break;
            }
        }
    }

    return 1;
}

int func_8006C84C(int arg0)
{
    ActionOutcome* temp_s0;
    int i;

    temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    for (i = 0; i < temp_s0->targetCount; ++i) {
        if (temp_s0->targetEffects[i].kind == 0) {
            if (temp_s0->actionIndex < 0x28) {

                if (((vs_main_actions[temp_s0->actionIndex]
                            .hitParams[0]
                            .prerequisiteFunction))
                    == 3) {

                    func_8006C4C4(temp_s0->actionIndex, &temp_s0->targetEffects[i],
                        temp_s0->targetEffects[i].affected.actor.reaction);

                } else {
                    switch (temp_s0->targetEffects[i].affected.actor.reaction) {
                    case reactionDamage:
                    case reaction2:
                    case reactionRecovery:
                        if (temp_s0->actionIndex < 0x16) {
                            func_8006C4C4(1, &temp_s0->targetEffects[i],
                                temp_s0->targetEffects[i].affected.actor.reaction);
                        } else {
                            func_8006C4C4(temp_s0->actionIndex,
                                &temp_s0->targetEffects[i],
                                temp_s0->targetEffects[i].affected.actor.reaction);
                        }
                        break;

                    case reactionCritical:
                        func_8006C4C4(0x27, &temp_s0->targetEffects[i],
                            temp_s0->targetEffects[i].affected.actor.reaction);
                        break;

                    case reaction3:
                    case reactionMiss:
                    case reactionNone:
                        func_8006C4C4(0x26, &temp_s0->targetEffects[i],
                            temp_s0->targetEffects[i].affected.actor.reaction);
                        break;
                    }
                }

            } else {
                func_8006C4C4(temp_s0->actionIndex, &temp_s0->targetEffects[i],
                    temp_s0->targetEffects[i].affected.actor.reaction);
            }

        } else {
            func_8006C4C4(0x26, &temp_s0->targetEffects[i], 0);
        }

        func_8006C5AC(arg0);
    }

    return 1;
}

void func_8006CA20(int arg0, SVECTOR* arg1)
{
    ActionOutcome* temp_s0;

    if (arg0 >= 16) {
        return;
    }

    temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    if ((temp_s0->sourceEffects.affected.actor.slot == arg0)
        && (temp_s0->sourceEffects.kind == 0)) {

        switch (temp_s0->sourceEffects.affected.actor.reaction) {
        case reaction2:
        case reaction3:
        case reactionMiss:
            break;

        case reactionDamage:
        case reactionCritical:
            func_8009EA14(arg0, &temp_s0->unk844);
            break;

        case reactionRecovery:
            if (arg0 == 0) {
                func_8009E070(0, NULL, 6);
            }

            break;
        }

        applyBattleAbilityEffect(&temp_s0->sourceEffects);
    }
}

void func_8006CB04(int arg0, SVECTOR* arg1)
{
    int applied = 0;

    if (arg0 < 0x10) {
        int i;
        int reaction = reactionNone;
        ActionOutcome* outcome = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

        for (i = 0; i < outcome->targetCount; i++) {
            if ((outcome->targetEffects[i].affected.actor.slot == arg0)
                && (outcome->targetEffects[i].kind == 0)) {
                switch (outcome->targetEffects[i].affected.actor.reaction) {
                case reactionDamage:
                case reactionCritical:
                    reaction = reactionDamage;
                    break;
                case reactionRecovery:
                    reaction = reactionRecovery;
                    break;
                case reaction3:
                case reactionMiss:
                    if ((D_800E8194[vs_main_actions[outcome->actionIndex].unk2_4] == 0)
                        && (reaction == reactionNone)) {
                        reaction = reactionMiss;
                    }
                    break;
                }
                applyBattleAbilityEffect(&outcome->targetEffects[i]);
                applied = 1;
            }
        }

        switch (reaction) {
        case reactionDamage:
            func_8009EA14(arg0, &D_800F19CC->unk29A0.unk8.vec);
            return;
        case reactionRecovery:
            if (arg0 == 0) {
                func_8009E070(0, NULL, 6);
                return;
            }
            break;
        case reactionMiss:
            func_8009DDF4(arg0, &D_800F19CC->unk29A0.unk8.vec);
            return;
        }

    } else {
        switch (arg0 & 0x1F0) {
        case 0:
        case 0x20:
            break;
        case 0x80:
            func_80093B04(arg1);
            break;
        }
    }

#ifndef NON_MATCHING
    if (applied > 1) {
        applied = 0;
    }
#endif
}

void func_8006CD60(u_int* arg0, int arg1, int arg2)
{
    vs_main_playBankSfx(0x7E, arg0, vs_main_getRand(3) + 8, arg1, arg2);
}

void func_8006CDB8(int arg0) { func_8009D854(arg0); }

void func_8006CDD8(SVECTOR* arg0)
{
    MpdRoomSection9* section = func_8008D438(arg0->vx / 128, arg0->vz / 128, 0);

    if (section != NULL) {
        func_8008DEAC(section, 1);
        func_800E68EC(section->unk0, section->unk2);
    }
}

void func_8006CE50(void) { setCloudstoneFreezeTimer(0xB4); }

void func_8006CE70(SVECTOR* arg0)
{
    int sp10;
    MpdRoomSectionA* temp_v0;
    MpdRoomSection13* temp_v0_2;
    int new_var2 = 4;
    int new_var3 = 2;

    switch (arg0->pad & 0x1F0) {
    case 0x10:
        temp_v0 = func_8008E3B8(&sp10);

        if ((temp_v0[arg0->pad & 0xF].unk0.unk8.lock.state < new_var2)
            && (temp_v0[arg0->pad & 0xF].unk0.unk8.lock.state >= new_var3)
            && (func_8007F434() != 0)) {

            temp_v0[arg0->pad & 0xF].unk0.unk8.lock.state = 0;

            vs_main_playSfxDefault(0x7E, 0x3F);
            vs_main_playSfxDefault(0x7E, 0x40);

        } else {
            func_80093B04(arg0);
        }

        break;

    case 0x20:
    case 0x100:
        temp_v0_2 = func_8008E370(&sp10);

        if ((temp_v0_2[arg0->pad & 0xF].unkC < new_var2)
            && (temp_v0_2[arg0->pad & 0xF].unkC >= 2)
            && !getStateFlag(temp_v0_2[arg0->pad & 0xF].unk10 + 0x3C0)
            && (func_8007F434() != 0)) {

            temp_v0_2[arg0->pad & 0xF].unkC = 0;

            vs_main_playSfxDefault(0x7E, 0x3F);
            vs_main_playSfxDefault(0x7E, 0x40);

        } else {
            func_80093B04(arg0);
        }
        break;
    }
}

void func_8006D028(int arg0, int arg1)
{
    D_800F185C = arg0;
    transformActorColors(0xE, 8, arg0, 0x10, 0, 0);
}

void func_8006D064(void)
{
    transformActorColors(8, 4, D_800F185C, 0, 0, 0);
    D_800F185C = 0;
}

void drawScreenTransition(void* ot)
{
    MATRIX rotTransMatrix;
    VECTOR screenCenter;
    SVECTOR zRotation;
    SVECTOR wipeEdgePos;
    VECTOR projectedPos;
    RECT rect;
    long flag;

    memset(&rect, 0, sizeof rect);

    if (vs_battle_screenTransitionAlpha != 0) {
        switch (vs_battle_screenTransitionEffect) {
        // Fade to black
        case 0:
        case 4:
        case 5:
            setXY4(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf], 0, 0, 320, 0, 0,
                240, 320, 240);
            SetDrawMode(&vs_battle_screenTransitionDrMode[vs_main_frameBuf], 0, 1,
                getTPage(0, 2, 0, 0), &rect);
            SetSemiTrans(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf], 1);
            setRGB0(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf],
                vs_battle_screenTransitionAlpha, vs_battle_screenTransitionAlpha,
                vs_battle_screenTransitionAlpha);
            AddPrim(ot + 4, &vs_battle_screenTransitionPolyF4[vs_main_frameBuf]);
            AddPrim(ot + 4, &vs_battle_screenTransitionDrMode[vs_main_frameBuf]);
            break;
        // Fade to white
        case 1:
            setXY4(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf], 0, 0, 320, 0, 0,
                240, 320, 240);
            SetDrawMode(&vs_battle_screenTransitionDrMode[vs_main_frameBuf], 0, 1,
                getTPage(0, 1, 0, 0), &rect);

            if (vs_battle_screenTransitionAlpha == 255) {
                SetSemiTrans(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf], 0);
            } else {
                SetSemiTrans(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf], 1);
            }

            setRGB0(&vs_battle_screenTransitionPolyF4[vs_main_frameBuf],
                vs_battle_screenTransitionAlpha, vs_battle_screenTransitionAlpha,
                vs_battle_screenTransitionAlpha);
            AddPrim(ot + 4, &vs_battle_screenTransitionPolyF4[vs_main_frameBuf]);
            AddPrim(ot + 4, &vs_battle_screenTransitionDrMode[vs_main_frameBuf]);
            break;
        // Screen wipe
        case 2:
            if ((vs_battle_screenTransitionStep == 4)
                || (vs_battle_screenTransitionStep == 7)) {
                setVector(
                    &zRotation, 0, 0, vs_battle_screenTransitionWipeAngle + ONE / 2);
            } else {
                setVector(&zRotation, 0, 0, vs_battle_screenTransitionWipeAngle);
            }
            setVector(&screenCenter, 160, 120, 0);
            RotMatrix_gte(&zRotation, &rotTransMatrix);
            TransMatrix(&rotTransMatrix, &screenCenter);
            SetRotMatrix(&rotTransMatrix);
            SetTransMatrix(&rotTransMatrix);

            wipeEdgePos.vz = 0;
            wipeEdgePos.vx = -360;
            wipeEdgePos.vy = -200;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.x0 =
                projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.y0 =
                projectedPos.vy;

            wipeEdgePos.vx = -360;
            wipeEdgePos.vy = 200;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.x2 =
                projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.y2 =
                projectedPos.vy;

            wipeEdgePos.vy = -200;
            wipeEdgePos.vx =
                ((((vs_battle_screenTransitionAlpha * 560) / 255) - 720) / 2);
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.x0 =
                vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.x1 =
                    projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.y0 =
                vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.y1 =
                    projectedPos.vy;

            wipeEdgePos.vy = 200;
            wipeEdgePos.vx =
                ((((vs_battle_screenTransitionAlpha * 560) / 255) - 720) / 2);
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.x2 =
                vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.x3 =
                    projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.y2 =
                vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered.y3 =
                    projectedPos.vy;

            wipeEdgePos.vy = -200;
            wipeEdgePos.vx = ((vs_battle_screenTransitionAlpha * 560) / 255) - 360;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.x1 =
                vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].x0 =
                    projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.y1 =
                vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].y0 =
                    projectedPos.vy;

            wipeEdgePos.vy = 200;
            wipeEdgePos.vx = ((vs_battle_screenTransitionAlpha * 560) / 255) - 360;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.x3 =
                vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].x2 =
                    projectedPos.vx;
            vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge.y3 =
                vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].y2 =
                    projectedPos.vy;

            wipeEdgePos.vy = -200;
            wipeEdgePos.vx = ((vs_battle_screenTransitionAlpha * 560) / 255) - 200;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].x1 = projectedPos.vx;
            vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].y1 = projectedPos.vy;

            wipeEdgePos.vy = 200;
            wipeEdgePos.vx = ((vs_battle_screenTransitionAlpha * 560) / 255) - 200;
            RotTrans(&wipeEdgePos, &projectedPos, &flag);
            vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].x3 = projectedPos.vx;
            vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf].y3 = projectedPos.vy;

            AddPrim(
                ot + 4, &vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].covered);
            AddPrim(ot + 4, &vs_battle_screenTransitionWipePolyF4[vs_main_frameBuf].edge);
            AddPrim(ot + 4, &vs_battle_screenTransitionEdgePolyG4[vs_main_frameBuf]);
            SetDrawMode(
                &vs_battle_screenTransitionDrMode[vs_main_frameBuf], 0, 1, 64, &rect);
            AddPrim(ot + 4, &vs_battle_screenTransitionDrMode[vs_main_frameBuf]);
            break;
        }
    }

    if (vs_battle_screenTransitionStep == 1 || vs_battle_screenTransitionStep == 2
        || vs_battle_screenTransitionStep == 5) {
        if (vs_battle_screenTransitionAlpha >= (255 - vs_battle_screenTransitionSpeed)) {
            if (vs_battle_screenTransitionStep == 5) {
                vs_battle_screenTransitionStep = 6;
            }
            vs_battle_screenTransitionAlpha = 255;
        } else {
            vs_battle_screenTransitionAlpha += vs_battle_screenTransitionSpeed;
        }
    } else if (vs_battle_screenTransitionStep == 4
               || vs_battle_screenTransitionStep == 7) {
        if (vs_battle_screenTransitionAlpha <= vs_battle_screenTransitionSpeed) {
            vs_battle_screenTransitionAlpha = 0;
            vs_battle_screenTransitionStep = 0;
        } else {
            vs_battle_screenTransitionAlpha -= vs_battle_screenTransitionSpeed;
        }
    }
}

int addMinDelta(int base, int a, int b)
{
    if (b < 0) {
        if (a >= b) {
            if (a != 0) {
                base += a;
            } else {
                base += b;
            }
        } else {
            base += b;
        }
    } else if ((b >= a) && (a != 0)) {
        base += a;
    } else {
        base += b;
    }
    return base;
}

int add_min(int base, int a, int b)
{

    if (b < 0) {
        if (a < b) {
            base += b;
        } else {
            base += a;
        }
    } else if (b < a) {
        base += b;
    } else {
        base += a;
    }
    return base;
}

void clampPositionToZoneBounds(VECTOR* inPos, VECTOR* outPos)
{
    UNUSED int _[2];
    int bound;
    int entityRadius;
    int maxBound;
    int v;

    entityRadius = (vs_battle_cameraCurrentSpherical.values.distance * ONE) / 2304;
    bound = zoneContext.bounds.minX * ONE * 128 + entityRadius * 360;
    maxBound = zoneContext.bounds.maxX * ONE * 128 - entityRadius * 360;

    if (maxBound < bound) {
        outPos->vx = (bound + maxBound) >> 1;
    } else {
        if (inPos->vx < bound) {
            outPos->vx = bound;
        } else if (maxBound < inPos->vx) {
            outPos->vx = maxBound;
        } else {
            outPos->vx = inPos->vx;
        }
    }

    bound = zoneContext.bounds.minZ * ONE * 128 + entityRadius * 360;
    maxBound = zoneContext.bounds.maxZ * ONE * 128 - entityRadius * 360;

    if (maxBound < bound) {
        outPos->vz = (bound + maxBound) >> 1;
    } else {
        if (inPos->vz < bound) {
            outPos->vz = bound;
        } else if (maxBound < inPos->vz) {
            outPos->vz = maxBound;
        } else {
            outPos->vz = inPos->vz;
        }
    }

    outPos->vx &= ~(ONE - 1);
    outPos->vz &= ~(ONE - 1);

    bound = inPos->vy - vs_scratch.camera.lookAt.vy;

    v = -(ONE * 96);
    if ((bound > (ONE * 96)) || (bound < v)) {
        outPos->vy = inPos->vy;
    } else {
        outPos->vy = vs_scratch.camera.lookAt.vy;
    }
    if (outPos->vy > 0) {
        outPos->vy = 0;
    }
}

int computeStepAndDisplacement(SVECTOR* targetPos, VECTOR* outStep,
    VECTOR* outDisplacement, int clampToZone, int maxSpeed)
{
    SVECTOR targetPosScaled;
    VECTOR targetPosFixed;
    VECTOR direction;
    long sxy;
    long p;
    long notCentered;

    targetPosFixed.vx = targetPos->vx * ONE;
    targetPosFixed.vz = targetPos->vz * ONE;
    targetPosFixed.vy = targetPos->vy * ONE;

    if (clampToZone != 0) {
        clampPositionToZoneBounds(&targetPosFixed, &targetPosFixed);
    }

    targetPosScaled.vx = targetPosFixed.vx / ONE;
    targetPosScaled.vz = targetPosFixed.vz / ONE;
    targetPosScaled.vy = targetPosFixed.vy / ONE;

    SetRotMatrix(&vs_scratch.viewMatrix);
    SetTransMatrix(&vs_scratch.viewMatrix);
    RotTransPers(&targetPosScaled, &sxy, &p, &notCentered);

    if (clampToZone == 0) {
        int temp_a0 = sxy / 0x10000;
        if (((sxy - (temp_a0 * 0x10000)) - 61) < 199U) {
            int new_var = 180;
            if ((temp_a0 > 60) && (temp_a0 < new_var)) {
                notCentered = 0;
            } else {
                notCentered = 1;
            }
        } else {
            notCentered = 1;
        }
    } else {
        notCentered = 1;
    }

    outDisplacement->vx = (targetPosScaled.vx * ONE) - vs_scratch.camera.lookAt.vx;
    targetPosFixed.vx = outDisplacement->vx / ONE;
    outDisplacement->vz = (targetPosScaled.vz * ONE) - vs_scratch.camera.lookAt.vz;
    targetPosFixed.vz = outDisplacement->vz / ONE;
    outDisplacement->vy = (targetPosScaled.vy * ONE) - vs_scratch.camera.lookAt.vy;
    targetPosFixed.vy = outDisplacement->vy / ONE;

    VectorNormal(&targetPosFixed, &direction);

    if (notCentered) {
        int distanceToTarget;
        if (direction.vx != 0) {
            distanceToTarget = outDisplacement->vx / direction.vx;
        } else if (direction.vz != 0) {
            distanceToTarget = outDisplacement->vz / direction.vz;
        } else if (direction.vy != 0) {
            distanceToTarget = outDisplacement->vy / direction.vy;
        } else {
            distanceToTarget = 1;
        }
        if (distanceToTarget > 40) {
            vs_battle_cameraCurrentSpherical.speed += 8;
            if (maxSpeed < vs_battle_cameraCurrentSpherical.speed) {
                vs_battle_cameraCurrentSpherical.speed = maxSpeed;
            }
        } else {
            vs_battle_cameraCurrentSpherical.speed -= 8;
            if (vs_battle_cameraCurrentSpherical.speed < 8) {
                vs_battle_cameraCurrentSpherical.speed = 8;
            }
        }
        outStep->vx = direction.vx * vs_battle_cameraCurrentSpherical.speed;
        outStep->vz = direction.vz * vs_battle_cameraCurrentSpherical.speed;
        outStep->vy = direction.vy * vs_battle_cameraCurrentSpherical.speed;
    } else {
        vs_battle_cameraCurrentSpherical.speed -= 8;
        if (vs_battle_cameraCurrentSpherical.speed < 0) {
            vs_battle_cameraCurrentSpherical.speed = 0;
        }
        outStep->vx = direction.vx * vs_battle_cameraCurrentSpherical.speed;
        outStep->vz = direction.vz * vs_battle_cameraCurrentSpherical.speed;
        outStep->vy = direction.vy * vs_battle_cameraCurrentSpherical.speed;
    }
    return notCentered;
}

int stepTowardTarget(SVECTOR* targetPos, int transformFlag, int maxSpeed)
{
    VECTOR displacement;
    VECTOR step;

    if (computeStepAndDisplacement(
            targetPos, &step, &displacement, transformFlag, maxSpeed)
        != 0) {
        vs_scratch.camera.lookAt.vx =
            addMinDelta(vs_scratch.camera.lookAt.vx, step.vx, displacement.vx);
        vs_scratch.camera.lookAt.vz =
            addMinDelta(vs_scratch.camera.lookAt.vz, step.vz, displacement.vz);
        vs_scratch.camera.lookAt.vy =
            addMinDelta(vs_scratch.camera.lookAt.vy, step.vy, displacement.vy);
    } else {
        vs_scratch.camera.lookAt.vx =
            add_min(vs_scratch.camera.lookAt.vx, step.vx, displacement.vx);
        vs_scratch.camera.lookAt.vz =
            add_min(vs_scratch.camera.lookAt.vz, step.vz, displacement.vz);
        vs_scratch.camera.lookAt.vy =
            add_min(vs_scratch.camera.lookAt.vy, step.vy, displacement.vy);
    }
    if (vs_scratch.camera.lookAt.vy > 0) {
        vs_scratch.camera.lookAt.vy = 0;
    }
    return vs_battle_cameraCurrentSpherical.speed;
}

void snapLookAtToPosition(VECTOR* arg0)
{
    func_80077DF0_t sp10;
    int new_var;

    clampPositionToZoneBounds(arg0, &sp10.position);
    sp10.lookAt.vx = sp10.position.vx - vs_scratch.camera.lookAt.vx;
    sp10.lookAt.vz = sp10.position.vz - vs_scratch.camera.lookAt.vz;
    sp10.lookAt.vy = sp10.position.vy - vs_scratch.camera.lookAt.vy;

    if (sp10.lookAt.vx > 0x12000) {
        vs_scratch.camera.lookAt.vx += 0x12000;
    } else {
        new_var = 0xFFFEE000;
        if (sp10.lookAt.vx < new_var) {
            vs_scratch.camera.lookAt.vx -= 0x12000;
        } else {
            vs_scratch.camera.lookAt.vx = sp10.position.vx;
        }
    }
    if (sp10.lookAt.vz > 0x12000) {
        vs_scratch.camera.lookAt.vz += 0x12000;
    } else {
        new_var = 0xFFFEE000;
        if (sp10.lookAt.vz < new_var) {
            vs_scratch.camera.lookAt.vz -= 0x12000;
        } else {
            vs_scratch.camera.lookAt.vz = sp10.position.vz;
        }
    }
    if (sp10.lookAt.vy < 0) {
        new_var = 0xFFFA0000;
        if (sp10.lookAt.vy < new_var) {
            vs_scratch.camera.lookAt.vy += 0x60000 + sp10.lookAt.vy;
        }
    } else if (sp10.lookAt.vy > 0x60000) {
        vs_scratch.camera.lookAt.vy -= 0x60000 - sp10.lookAt.vy;
    }
    if (vs_scratch.camera.lookAt.vy > 0) {
        vs_scratch.camera.lookAt.vy = 0;
    }
}

// https://decomp.me/scratch/axID6
void func_8006E158(void)
{
    if (vs_battle_cameraCurrentSpherical.delta.yaw == 0) {
        if (!CAMERA_INPUT_LOCKED()) {
            if ((vs_main_buttonsPreviousState & (PADL1 | PADR1)) == PADR1) {
                vs_battle_cameraCurrentSpherical.delta.yaw = 1;
                vs_battle_cameraCurrentSpherical.delta.pitch =
                    (vs_battle_cameraCurrentSpherical.values.yaw - 0x200) & ~0x1FF;
            } else if ((vs_main_buttonsPreviousState & (PADL1 | PADR1)) == PADL1) {
                vs_battle_cameraCurrentSpherical.delta.yaw = 2;
                vs_battle_cameraCurrentSpherical.delta.pitch =
                    (vs_battle_cameraCurrentSpherical.values.yaw + 0x200) & ~0x1FF;
            }
        }
    } else {
        switch (vs_battle_cameraCurrentSpherical.delta.yaw) {
        case 1:
            vs_battle_cameraCurrentSpherical.values.yaw -=
                vs_battle_cameraCurrentSpherical.delta.distance;
            if (vs_battle_cameraCurrentSpherical.values.yaw
                <= vs_battle_cameraCurrentSpherical.delta.pitch + 0x78) {
                if (((vs_main_buttonsPreviousState & (PADL1 | PADR1)) == PADR1)
                    && !CAMERA_INPUT_LOCKED()) {
                    vs_battle_cameraCurrentSpherical.delta.pitch =
                        (vs_battle_cameraCurrentSpherical.delta.pitch - 0x200) & ~0x1FF;
                }
                if (vs_battle_cameraCurrentSpherical.delta.distance > 8) {
                    vs_battle_cameraCurrentSpherical.delta.distance -= 8;
                }
            } else if (vs_battle_cameraCurrentSpherical.delta.distance < 40) {
                vs_battle_cameraCurrentSpherical.delta.distance += 8;
                if (vs_battle_cameraCurrentSpherical.delta.distance > 40) {
                    vs_battle_cameraCurrentSpherical.delta.distance = 40;
                }
            }
            if (vs_battle_cameraCurrentSpherical.values.yaw
                <= vs_battle_cameraCurrentSpherical.delta.pitch) {
                vs_battle_cameraCurrentSpherical.values.yaw &= 0xE00;
                vs_battle_cameraCurrentSpherical.delta.yaw = 0;
            }
            break;

        case 2:
            vs_battle_cameraCurrentSpherical.values.yaw +=
                vs_battle_cameraCurrentSpherical.delta.distance;
            if (vs_battle_cameraCurrentSpherical.values.yaw
                >= vs_battle_cameraCurrentSpherical.delta.pitch - 0x78) {
                if (((vs_main_buttonsPreviousState & (PADL1 | PADR1)) == PADL1)
                    && !CAMERA_INPUT_LOCKED()) {
                    vs_battle_cameraCurrentSpherical.delta.pitch =
                        (vs_battle_cameraCurrentSpherical.delta.pitch + 0x200) & ~0x1FF;
                }
                if (vs_battle_cameraCurrentSpherical.delta.distance > 8) {
                    vs_battle_cameraCurrentSpherical.delta.distance -= 8;
                }
            } else if (vs_battle_cameraCurrentSpherical.delta.distance < 40) {
                vs_battle_cameraCurrentSpherical.delta.distance += 8;
                if (vs_battle_cameraCurrentSpherical.delta.distance > 40) {
                    vs_battle_cameraCurrentSpherical.delta.distance = 40;
                }
            }
            if (vs_battle_cameraCurrentSpherical.values.yaw
                >= vs_battle_cameraCurrentSpherical.delta.pitch) {
                vs_battle_cameraCurrentSpherical.values.yaw &= 0xE00;
                vs_battle_cameraCurrentSpherical.delta.yaw = 0;
            }
            break;
        }
    }

    if (vs_main_buttonsPressed.all & PADselect) {
        if (!CAMERA_INPUT_LOCKED()) {
            switch (vs_battle_cameraCurrentSpherical.delta.mode) {
            case 0:
            case 1:
                vs_battle_cameraCurrentSpherical.delta.mode = 2;
                break;
            case 2:
            case 3:
                vs_battle_cameraCurrentSpherical.delta.mode = 0;
                break;
            }
        }
        switch (vs_battle_cameraCurrentSpherical.delta.mode) {
        case 0:
        case 1:
            vs_battle_cameraCurrentSpherical.initialDistance = 0x600;
            break;
        case 2:
        case 3:
            vs_battle_cameraCurrentSpherical.initialDistance = 0x900;
            break;
        }
    }

    switch (vs_battle_cameraCurrentSpherical.delta.mode) {
    case 0:
        if (vs_battle_cameraCurrentSpherical.values.distance <= 0x600) {
            vs_battle_cameraCurrentSpherical.values.distance = 0x600;
            vs_battle_cameraCurrentSpherical.delta.mode = 1;
            return;
        }
        if (vs_battle_cameraCurrentSpherical.values.distance
            <= vs_battle_cameraCurrentSpherical.initialDistance + 0xA0) {
            if (vs_battle_cameraCurrentSpherical.unk24 < -16) {
                vs_battle_cameraCurrentSpherical.unk24 += 16;
            } else {
                vs_battle_cameraCurrentSpherical.unk24 = -16;
            }
        } else if (vs_battle_cameraCurrentSpherical.unk24 >= -63) {
            vs_battle_cameraCurrentSpherical.unk24 -= 16;
            if (vs_battle_cameraCurrentSpherical.unk24 < -64) {
                vs_battle_cameraCurrentSpherical.unk24 = -64;
            }
        }
        if (vs_battle_cameraCurrentSpherical.values.distance
            > vs_battle_cameraCurrentSpherical.initialDistance) {
            vs_battle_cameraCurrentSpherical.values.distance +=
                vs_battle_cameraCurrentSpherical.unk24;
        }
        break;

    case 1:
        break;

    case 2:
        if (vs_battle_cameraCurrentSpherical.values.distance >= 0x900) {
            vs_battle_cameraCurrentSpherical.values.distance = 0x900;
            vs_battle_cameraCurrentSpherical.delta.mode = 3;
            return;
        }
        if (vs_battle_cameraCurrentSpherical.values.distance
            >= vs_battle_cameraCurrentSpherical.initialDistance - 0xA0) {
            if (vs_battle_cameraCurrentSpherical.unk24 > 16) {
                vs_battle_cameraCurrentSpherical.unk24 -= 16;
            } else {
                vs_battle_cameraCurrentSpherical.unk24 = 16;
            }
        } else if (vs_battle_cameraCurrentSpherical.unk24 < 64) {
            vs_battle_cameraCurrentSpherical.unk24 += 16;
            if (vs_battle_cameraCurrentSpherical.unk24 > 64) {
                vs_battle_cameraCurrentSpherical.unk24 = 64;
            }
        }
        if (vs_battle_cameraCurrentSpherical.values.distance
            < vs_battle_cameraCurrentSpherical.initialDistance) {
            vs_battle_cameraCurrentSpherical.values.distance +=
                vs_battle_cameraCurrentSpherical.unk24;
        }
        break;
    }
}

void func_8006E640(int arg0)
{
    vs_ActorPosition sp10;
    SVECTOR targetPos;
    UNUSED int _[2];

    vs_battle_getActorPosition(arg0, &sp10);
    targetPos.vx = sp10.position.vx;
    targetPos.vz = sp10.position.vz;
    targetPos.vy = sp10.position.vy - 0x5A;
    updateCulledGeometry(arg0, &sp10.tile);
    switch (cameraMode) {
    case 1:
    case 3:
        func_8006E158();
        if ((D_800F19CC->unk298D != 0xFF) && (D_800F19CC->unk2C00 != 0)) {
            targetPos.vx = D_800F19CC->unk29C0[D_800F19CC->unk298D].unk0.vx;
            targetPos.vy = D_800F19CC->unk29C0[D_800F19CC->unk298D].unk0.vy;
            targetPos.vz = D_800F19CC->unk29C0[D_800F19CC->unk298D].unk0.vz;
        }
        stepTowardTarget(&targetPos, 0, 0x28);
        break;
    case 2:
        func_8006E158();
        targetPos.vx = D_800F19CC->unk2998.vx;
        targetPos.vy = D_800F19CC->unk2998.vy;
        targetPos.vz = D_800F19CC->unk2998.vz;
        if (func_800C4734() == 1) {
            stepTowardTarget(&targetPos, 0, 8);
            return;
        }
        stepTowardTarget(&targetPos, 0, 0x28);
        break;
    case 11:
        func_8006E158();
        stepTowardTarget(&targetPos, 1, 0x28);
        break;
    case 4:
        func_8006E158();
        break;
    }
}

int func_8006E7F0(void)
{
    vs_ActorPosition position;
    int unused[5];
    int temp_a0;
    int temp_a1;
    int temp_s1;
    vs_ActorStats* stats;

    vs_battle_getActorPosition(0, &position);
    updateCulledGeometry(0, &position.tile);
    stats = vs_battle_player->stats;
    temp_s1 = vs_battle_getActorFlags(0);

    if (((vs_battle_screenTransitionStep - 1) < 2U)
        || (vs_battle_screenTransitionStep == 4)) {
        if (vs_battle_spawnPoint.faceCamera) {
            func_800B64A8(
                0, vs_battle_spawnPoint.facing << 10, stats->walkSpeed * ONE / 2);
        } else {
            func_800B64A8(0, 0, 0);
        }
    } else {

        func_8006E158();

        D_800F1A50[3] = 0;
        D_800F1A50[1] = 0;

        if (vs_main_portInfo->mode == 7) {

            temp_a1 = vs_main_portInfo->rStickX - ONE / 32;
            temp_a0 = vs_main_portInfo->rStickY - ONE / 32;

            if (((vs_main_portInfo->rStickX - ONE / 64) > ONE / 32u)
                || (temp_a0 < -ONE / 64) || (temp_a0 > ONE / 64)) {

                if (temp_a1 > ONE / 64) {
                    temp_a1 -= ONE / 64;
                } else if (temp_a1 < -ONE / 64) {
                    temp_a1 += ONE / 64;
                } else {
                    temp_a1 = 0;
                }

                if (temp_a0 > ONE / 64) {
                    temp_a0 = temp_a0 - ONE / 64;
                } else if (temp_a0 < -ONE / 64) {
                    temp_a0 = temp_a0 + ONE / 64;
                } else {
                    temp_a0 = 0;
                }
                D_800F1A50[3] = 0;
                D_800F1A50[1] = -temp_a1;
                D_800F1A50[3] = temp_a0;
            }
        }

        if ((D_800F1A50[1] == 0) && (D_800F1A50[3] == 0)) {
            if (vs_main_buttonsPreviousState & PADLdown) {
                D_800F1A50[1] = 0;
                D_800F1A50[3] = ONE / 256;
            }
            if (vs_main_buttonsPreviousState & PADLup) {
                D_800F1A50[1] += 0;
                D_800F1A50[3] -= ONE / 256;
            }
            if (vs_main_buttonsPreviousState & PADLleft) {
                D_800F1A50[3] += 0;
                D_800F1A50[1] += ONE / 256;
            }
            if (vs_main_buttonsPreviousState & PADLright) {
                D_800F1A50[3] += 0;
                D_800F1A50[1] -= ONE / 256;
            }
        }

        if (vs_battle_cameraCurrentSpherical.values.distance > ONE / 16 * 9) {
            vs_battle_cameraCurrentSpherical.values.distance = ONE / 16 * 9;
        } else if (vs_battle_cameraCurrentSpherical.values.distance < ONE / 16 * 6) {
            vs_battle_cameraCurrentSpherical.values.distance = ONE / 16 * 6;
        }

        if ((D_800F1A50[1] != 0) || (D_800F1A50[3] != 0)) {
            if (temp_s1 & 0x80000) {
                func_800B64A8(0,
                    (ratan2(D_800F1A50[1], D_800F1A50[3])
                        + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                        & 0xFFF,
                    stats->walkSpeed * ONE);
            } else if (vs_main_buttonsPreviousState & PADR2) {
                if (vs_main_buttonsPressed.all & PADRleft) {
                    func_800A48CC(0,
                        (ratan2(D_800F1A50[1], D_800F1A50[3])
                            + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                            & 0xFFF,
                        stats->walkSpeed * ONE);
                } else {
                    func_800B64A8(0,
                        (ratan2(D_800F1A50[1], D_800F1A50[3])
                            + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                            & 0xFFF,
                        stats->walkSpeed * ONE);
                }
            } else if (vs_main_buttonsPressed.all & PADRleft) {
                func_800A48CC(0,
                    (ratan2(D_800F1A50[1], D_800F1A50[3])
                        + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                        & 0xFFF,
                    stats->runSpeed * ONE);
            } else {
                func_800B64A8(0,
                    (ratan2(D_800F1A50[1], D_800F1A50[3])
                        + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                        & 0xFFF,
                    stats->runSpeed * ONE);
            }
        } else if (!(temp_s1 & 0x80000) && (vs_main_buttonsPressed.all & PADRleft)) {
            func_800A48CC(0,
                (ratan2(0, 0) + vs_battle_cameraCurrentSpherical.values.yaw + ONE / 2)
                    & 0xFFF,
                0);
        } else {
            func_800B64A8(0, ratan2(0, 0) & 0xFFF, 0);
        }
    }

    return 0;
}

int func_8006EBF8(void)
{
    int v;
    vs_ActorPosition sp10;
    VECTOR position;

    if (D_800F1968 == 0) {
        func_800A4D8C();
    }
    vs_battle_getActorPosition(0, &sp10);

    position.vx = sp10.position.vx << 0xC;
    position.vy = (sp10.position.vy << 0xC) + 0xFFFA6000;
    position.vz = sp10.position.vz << 0xC;
    snapLookAtToPosition(&position);
    setCameraPositionFromAngles(&vs_battle_cameraCurrentSpherical.values);
    return v;
}

void func_8006EC7C(void)
{
    vs_ActorPosition sp10;
    int temp_a1;
    int var_a0;

    if (vs_main_buttonsPreviousState & PADLup) {
        vs_battle_cameraCurrentSpherical.values.pitch =
            (vs_battle_cameraCurrentSpherical.values.pitch - 32) % ONE;
    }
    if (vs_main_buttonsPreviousState & PADLdown) {
        vs_battle_cameraCurrentSpherical.values.pitch =
            (vs_battle_cameraCurrentSpherical.values.pitch + 32) % ONE;
    }
    if (vs_main_buttonsPreviousState & PADLleft) {
        vs_battle_cameraCurrentSpherical.values.yaw =
            (vs_battle_cameraCurrentSpherical.values.yaw - 32) % ONE;
    }
    if (vs_main_buttonsPreviousState & PADLright) {
        vs_battle_cameraCurrentSpherical.values.yaw =
            (vs_battle_cameraCurrentSpherical.values.yaw + 32) % ONE;
    }
    if (vs_main_portInfo->mode == 7) {
        var_a0 = vs_main_portInfo->rStickX - 128;
        temp_a1 = vs_main_portInfo->rStickY - 128;

        if ((vs_main_portInfo->rStickX - 64u) > 128) {
            if (var_a0 <= 0) {
                var_a0 = vs_main_portInfo->rStickX - 64;
            } else {
                var_a0 = vs_main_portInfo->rStickX - 192;
            }
            vs_battle_cameraCurrentSpherical.values.yaw =
                (vs_battle_cameraCurrentSpherical.values.yaw + (var_a0 / 3)) % ONE;
        }
        if ((temp_a1 + 64) > 128u) {
            if (temp_a1 <= 0) {
                temp_a1 += 64;
            } else {
                temp_a1 -= 64;
            }
            vs_battle_cameraCurrentSpherical.values.pitch =
                (vs_battle_cameraCurrentSpherical.values.pitch + (temp_a1 / 3)) % ONE;
        }
    }

    if (vs_battle_cameraCurrentSpherical.values.pitch > 896) {
        vs_battle_cameraCurrentSpherical.values.pitch = 896;
    } else if (vs_battle_cameraCurrentSpherical.values.pitch < -896) {
        vs_battle_cameraCurrentSpherical.values.pitch = -896;
    }

    func_800AA850(0, vs_battle_cameraCurrentSpherical.values.yaw & 0xFFF, 0);
    vs_battle_getActorPosition(0, &sp10);
    vs_scratch.camera.position.vx = sp10.position.vx * ONE;
    vs_scratch.camera.position.vz = sp10.position.vz * ONE;
    vs_scratch.camera.position.vy = (sp10.position.vy - 180) * ONE;
    setCameraLookAtFromAngles(&vs_battle_cameraCurrentSpherical.values);
}

void func_8006EF10(void)
{
    switch (vs_battle_cameraCurrentSpherical.delta.mode) {
    case 0:
    case 1:
        D_800F19CC->unk2C0C = 0x600;
        break;
    case 2:
    case 3:
        D_800F19CC->unk2C0C = 0x900;
        break;
    }
}

void computeCameraTransition(VECTOR* targetPosition)
{
    VECTOR cameraToTarget;

    cameraToTarget.vx = (targetPosition->vx - vs_scratch.camera.position.vx) / ONE;
    cameraToTarget.vz = (targetPosition->vz - vs_scratch.camera.position.vz) / ONE;
    cameraToTarget.vy = (targetPosition->vy - vs_scratch.camera.position.vy) / ONE;

    VectorNormal(&cameraToTarget, &vs_battle_cameraTransition->direction);

    vs_battle_cameraTransition->transitionSpeed = 0x80;

    copyVector(&vs_battle_cameraTransition->targetPosition, targetPosition);

    cameraToTarget.vy = (targetPosition->vy - vs_scratch.camera.position.vy);

    vs_battle_cameraTransition->transitionFrames =
        cameraToTarget.vy
        / (vs_battle_cameraTransition->direction.vy
            * vs_battle_cameraTransition->transitionSpeed);

    vs_battle_cameraTransition->targetLookAt.vx =
        -rsin(vs_battle_cameraTransition->toSpherical.values.yaw);
    vs_battle_cameraTransition->targetLookAt.vz =
        -rcos(vs_battle_cameraTransition->toSpherical.values.yaw);
    vs_battle_cameraTransition->targetLookAt.vy =
        (-rsin(vs_battle_cameraTransition->toSpherical.values.pitch) * ONE)
        / rcos(vs_battle_cameraTransition->toSpherical.values.pitch);

    VectorNormal(&vs_battle_cameraTransition->targetLookAt,
        &vs_battle_cameraTransition->targetLookAt);

    vs_battle_cameraTransition->targetLookAt.vx =
        (vs_battle_cameraTransition->targetLookAt.vx * 0x900)
        + vs_battle_cameraTransition->targetPosition.vx;
    vs_battle_cameraTransition->targetLookAt.vz =
        (vs_battle_cameraTransition->targetLookAt.vz * 0x900)
        + vs_battle_cameraTransition->targetPosition.vz;
    vs_battle_cameraTransition->targetLookAt.vy =
        (vs_battle_cameraTransition->targetLookAt.vy * 0x900)
        + vs_battle_cameraTransition->targetPosition.vy;

    vs_battle_cameraTransition->lookAtStep.vx =
        (vs_battle_cameraTransition->targetLookAt.vx - vs_scratch.camera.lookAt.vx)
        / vs_battle_cameraTransition->transitionFrames;
    vs_battle_cameraTransition->lookAtStep.vz =
        (vs_battle_cameraTransition->targetLookAt.vz - vs_scratch.camera.lookAt.vz)
        / vs_battle_cameraTransition->transitionFrames;
    vs_battle_cameraTransition->lookAtStep.vy =
        (vs_battle_cameraTransition->targetLookAt.vy - vs_scratch.camera.lookAt.vy)
        / vs_battle_cameraTransition->transitionFrames;

    vs_battle_cameraTransition->farClipStep =
        (vs_battle_cameraTransition->toFarClip - vs_scratch.camera.farClip)
        / vs_battle_cameraTransition->transitionFrames;
    vs_battle_cameraTransition->nearClipStep =
        (vs_battle_cameraTransition->toNearClip - vs_main_nearClip)
        / vs_battle_cameraTransition->transitionFrames;
    vs_battle_cameraTransition->projectionDistanceStep =
        (vs_battle_cameraTransition->toProjectionDistance - vs_main_projectionDistance)
        / vs_battle_cameraTransition->transitionFrames;
}

int stepCameraTransition(void)
{
    int targetY;
    int nextY;
    int currentY;
    UNUSED int _[4];

    currentY = vs_scratch.camera.position.vy & ~0xFFF;
    targetY = vs_battle_cameraTransition->targetPosition.vy & ~0xFFF;
    nextY = (vs_scratch.camera.position.vy
                + (vs_battle_cameraTransition->direction.vy
                    * vs_battle_cameraTransition->transitionSpeed))
          & ~0xFFF;

    if (((currentY >= targetY) && (targetY >= nextY))
        || ((targetY >= currentY) && (nextY >= targetY))) {

        vs_scratch.camera.position.vx = vs_battle_cameraTransition->targetPosition.vx;
        vs_scratch.camera.position.vz = vs_battle_cameraTransition->targetPosition.vz;
        vs_scratch.camera.position.vy = vs_battle_cameraTransition->targetPosition.vy;
        vs_scratch.camera.lookAt.vx = vs_battle_cameraTransition->targetLookAt.vx;
        vs_scratch.camera.lookAt.vz = vs_battle_cameraTransition->targetLookAt.vz;
        vs_scratch.camera.lookAt.vy = vs_battle_cameraTransition->targetLookAt.vy;

        vs_battle_cameraCurrentSpherical = vs_battle_cameraTransition->toSpherical;

        vs_scratch.camera.farClip = vs_battle_cameraTransition->toFarClip;

        setNearClip(vs_battle_cameraTransition->toNearClip);
        vs_battle_setProjectionDistance(vs_battle_cameraTransition->toProjectionDistance);
        return 1;
    }
    vs_scratch.camera.position.vx += vs_battle_cameraTransition->direction.vx
                                   * vs_battle_cameraTransition->transitionSpeed;
    vs_scratch.camera.position.vz += vs_battle_cameraTransition->direction.vz
                                   * vs_battle_cameraTransition->transitionSpeed;
    vs_scratch.camera.position.vy += vs_battle_cameraTransition->direction.vy
                                   * vs_battle_cameraTransition->transitionSpeed;
    vs_scratch.camera.lookAt.vx += vs_battle_cameraTransition->lookAtStep.vx;
    vs_scratch.camera.lookAt.vz += vs_battle_cameraTransition->lookAtStep.vz;
    vs_scratch.camera.lookAt.vy += vs_battle_cameraTransition->lookAtStep.vy;
    vs_scratch.camera.farClip += vs_battle_cameraTransition->farClipStep;

    setNearClip(vs_main_nearClip + vs_battle_cameraTransition->nearClipStep);
    vs_battle_setProjectionDistance(
        vs_main_projectionDistance + vs_battle_cameraTransition->projectionDistanceStep);

    return 0;
}

void func_8006F450(SVECTOR* position)
{
    VisualEffectRequest request;

    request.effectId = 36;
    request.count = 1;
    request.source.type = 4;
    request.otherCount = 0;
    request.source.value.actor.actor = 0;
    request.targets[0].type = 5;
    request.targets[0].value.position.vx = position->vx;
    request.targets[0].value.position.vz = position->vz;
    request.targets[0].value.position.vy = 0;
    func_800CF3F8(&request, 0);
}

void func_8006F4B0(vs_ActorPosition* arg0)
{
    VisualEffectRequest request;

    request.effectId = 33;
    request.count = 1;
    request.source.type = 4;
    request.otherCount = 0;
    request.source.value.actor.actor = 0;
    request.targets[0].type = 5;
    request.targets[0].value.position.vx = arg0->tile.x * 128 + 64;
    request.targets[0].value.position.vz = arg0->tile.z * 128 + 64;
    request.targets[0].value.position.vy = arg0->position.vy;
    if (!(D_800F1868 & 2)) {
        func_800CF3F8(&request, 0);
    }
}

void setRoomSeen(void)
{
    u_int scene;
    u_int room;

    if (recordRoomSeen == 0) {
        return;
    }

    scene = vs_battle_getCurrentSceneId();
    vs_main_mapStatus.areaFlags[scene >> 5] |= 1 << (scene & 0x1F);
    room = vs_battle_getCurrentRoomId();
    recordRoomSeen = 0;
    vs_main_mapStatus.roomFlags[room >> 5] |= 1 << (room & 0x1F);
}

void func_8006F5CC(void)
{
    D_800F196C = 1;
    cameraMode = 0;
    setRoomSeen();
}

void func_8006F5FC(void)
{
    D_800F196C = 12;
    cameraMode = 0;
    func_8009E5C4(0);
}

void func_8006F630(D_800F19CC_t5* arg0, ActionOutcome* arg1, ActionEffects* arg2)
{
    int effect = vs_main_actions[arg1->actionIndex].hitParams[0].effect;
    u_short var_v0;

    switch (effect) {
    case 0x3A:
    case 0x3E:
        var_v0 = arg2->affected.actor.hp;
        arg0->effect = effect;
        arg0->unkC = var_v0;
        break;
    case 0x3B:
        var_v0 = arg2->affected.actor.mp;
        arg0->effect = effect;
        arg0->unkC = var_v0;
        break;
    case 0x3F:
        var_v0 = arg2->affected.actor.mp;
        arg0->effect = effect;
        arg0->unkC = var_v0;
        break;
    default:
        arg0->effect = effect;
        break;
    }

    arg0->unkE = arg2->affected.actor.hitChance;
    arg0->unk10 = arg2->inflictStatuses & 0x1FFFFFE0;
    arg0->unk14 = vs_main_actions[arg1->actionIndex].unk2_4;
    arg0->unk15 = arg1->unk3;
    arg0->unk16 = arg1->unk2;
    arg0->enemyClass =
        vs_battle_actors[arg2->affected.actor.slot & 15]->stats->enemyClass;
}

int isArtOrAbilityUnlocked(void)
{
    int category;
    int unlockArt;
    int unlockBattleAbility;
    u_int artsLearned;

    unlockBattleAbility = 0;
    category = vs_battle_player->equippedWeaponCategory % 10;
    artsLearned = vs_main_artsStatus.artsLearned[category];
    unlockArt = 0;

    if (artsLearned < 4) {
        unlockArt = vs_main_artsStatus.kills.weaponCategories[category]
                 >= vs_main_artsPointsRequirements[category][artsLearned];
    }
    if (unlockArt == 0) {
        if (vs_main_artsStatus.kills.battleAbilitiesUnlocked < 22) {
            if (vs_main_artsStatus.kills.total
                >= vs_main_battleAbilitiesPointsRequirements[vs_main_artsStatus.kills
                        .battleAbilitiesUnlocked]) {
                unlockBattleAbility = 1;
            }
        }
    }
    return (unlockArt << 0x10) | unlockBattleAbility;
}

void func_8006F848(void)
{
    VisualEffectRequest request;

    request.effectId = 20;
    request.count = 1;
    request.source.type = 5;
    request.targets[0].type = 4;
    request.otherCount = 0;
    request.targets[0].value.actor.actor = 0;
    request.targets[0].value.actor.part = 0xFD;
    func_800CF3F8(&request, 0);
}

void func_8006F89C(void)
{
    switch (D_800F18FC) {
    case 0:
        func_8006F5FC();
        break;
    case 2:
        if (isArtOrAbilityUnlocked() != 0) {
            cameraMode = 0xD;
            func_8009E070(0, NULL, 6);
            func_8006F848();
            setCloudstonesPaused(1);
        } else if ((D_800F19CC->unk8.actionIndex != 0)
                   && !(vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked)
                   && (D_800F19CC->unk8.sourceEffects.kind == 0)
                   && (D_800F19CC->unk2C07 == 0)
                   && (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)) {
            cameraMode = 0xD;
            func_8009E070(0, NULL, 6);
            func_8006F848();
            setCloudstonesPaused(1);
        } else {
            func_8006F5FC();
        }
        break;
    default:
        if ((D_800F19CC->unk8.actionIndex != 0)
            && !(vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked)
            && (D_800F19CC->unk8.sourceEffects.kind == 0) && (D_800F19CC->unk2C07 == 0)
            && (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)) {
            cameraMode = 0xD;
            func_8009E070(0, NULL, 6);
            func_8006F848();
            setCloudstonesPaused(1);
        } else {
            func_8006F5FC();
        }
        break;
    }
}

void func_8006FA20(void)
{
    u_int temp_v0_2;

    if ((D_800F19CC->unk8.actionIndex != 0)
        && !((vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked))
        && (D_800F19CC->unk8.sourceEffects.kind == 0) && (D_800F19CC->unk2C07 == 0)
        && (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)) {
        cameraMode = 0xE;
        func_8006C39C();
        displaySceneMessage(0xC, (int)D_800F19CC->unk8.actionIndex, 1);
        vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked = 1;
        return;
    }
    temp_v0_2 = isArtOrAbilityUnlocked();
    cameraMode = 14;
    func_8006C39C();
    setArtAndAbilityToUnlock(temp_v0_2 >> 0x10, temp_v0_2 & 0xFFFF);
}

void func_8006FB48(void)
{
    if (getStateFlag(0xAB) > 2) {
        if (lootListHead != NULL) {
            func_800CB158(lootListHead);
            D_800F196C = 2;
            cameraMode = 12;
            func_8006C39C();
        } else {
            func_8006F89C();
        }
        return;
    }
    func_8006F5FC();
}

void func_8006FBCC(int arg0)
{
    int i;

    for (i = 0; i < 16; ++i) {
        if ((i != D_800F19CC->unk8.sourceEffects.affected.actor.slot)
            && !(vs_battle_getActorFlags(i) & 0x01000000)
            && (vs_battle_getActorFlags(i) & vsBattleActorFlagEnabled)) {
            func_8009E5C4(i);
        }
    }
    func_8007B10C(8, 4, 0, 0, 0);
    func_8006C250();
    vs_main_setClutState(1);
    func_8008B4BC(0);
    func_80095B70(0);
    D_800F18FC = arg0;
    vs_gametime_vblanksPerFrame = 2;
    cameraMode = 0xB;
}

void func_8006FCBC(void)
{
    ActionOutcome* temp_s0;

    cameraMode = 10;
    temp_s0 = &D_800F19CC->unk854[0];
    stopActorTrails(temp_s0->sourceEffects.affected.actor.slot,
        findBoneIndex(temp_s0->sourceEffects.affected.actor.slot, 0xF0, 0));
}

void func_8006FD0C(void) { cameraMode = 9; }

void func_8006FD1C(void)
{
    ActionEffects saved;
    vs_ActorPosition position;
    ActionOutcome* action;
    int i;
    int found;

    vs_gametime_vblanksPerFrame = 2;
    action = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];
    if ((action->actionIndex >= 0x8D) && (action->actionIndex < 0xB8)) {
        func_8009CC20(action->sourceEffects.affected.actor.slot, 5);
    } else if ((action->actionIndex >= 0xB8) && (action->actionIndex < 0xE0)) {
        func_8009CC20(action->sourceEffects.affected.actor.slot, 4);
    }

    if (D_800F19CC->unk0 >= 999) {
        func_8006FD0C();
        return;
    }

    if ((D_800F19CC->battleAbilityInputSuccessful == 1)
        && (vs_battle_actors[action->targetEffects[0].affected.actor.slot]
                ->stats->currentHp
            != 0)) {
        func_800DEEA4(action);
        cameraMode = 8;
        ++D_800F19CC->unk4;
        ++D_800F19CC->unk0;
        func_80085B10(vs_main_settings.mappedChainAbilities[D_800F19CC->unk2C03 - 1],
            &D_800F19CC->unk854[D_800F19CC->unk0 & 3], &D_800F19CC->unk8, 1);
        func_80093F24(D_800F19CC->unk0);
        if (vs_main_scoredata.maxChain < D_800F19CC->unk0) {
            vs_main_scoredata.maxChain = D_800F19CC->unk0;
        }
        if (((u_char)getStateFlag(0x82) >= 10)
            && (vs_main_artsStatus.kills.battleAbilitiesUnlocked < 22)
            && (vs_main_artsStatus.kills.total
                < vs_main_battleAbilitiesPointsRequirements[vs_main_artsStatus.kills
                        .battleAbilitiesUnlocked])) {
            ++vs_main_artsStatus.kills.total;
        }
    } else if (D_800F19CC->battleAbilityInputSuccessful == 2) {
        func_800DEEA4(action);
        cameraMode = 8;
        ++D_800F19CC->unk4;
        saved = D_800F19CC->unk8.sourceEffects;
        found = 0;
        for (i = 0; i < D_800F19CC->unk8.targetCount; ++i) {
            if ((D_800F19CC->unk8.targetEffects[i].affected.actor.slot == 0)
                && (D_800F19CC->unk8.targetEffects[i].hpEffect
                    || D_800F19CC->unk8.targetEffects[i].mpEffect)) {
                D_800F19CC->unk8.sourceEffects = D_800F19CC->unk8.targetEffects[i];
                found = 1;
            }
        }
        if (!found) {
            D_800F19CC->unk8.sourceEffects = D_800F19CC->unk8.targetEffects[0];
        }
        D_800F19CC->unk8.sourceEffects.affected.actor.mp = 0;
        D_800F19CC->unk8.sourceEffects.affected.actor.hp = 0;
        for (i = 0; i < D_800F19CC->unk8.targetCount; ++i) {
            if (D_800F19CC->unk8.targetEffects[i].affected.actor.slot
                == D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
                D_800F19CC->unk8.sourceEffects.affected.actor.hp +=
                    D_800F19CC->unk8.targetEffects[i].affected.actor.hp;
                D_800F19CC->unk8.sourceEffects.affected.actor.mp +=
                    D_800F19CC->unk8.targetEffects[i].affected.actor.mp;
            }
        }
        D_800F19CC->unk8.targetEffects[0] = saved;
        D_800F19CC->unk8.targetEffects[0].affected.actor.limb =
            vs_battle_actors[D_800F19CC->unk8.targetEffects[0].affected.actor.slot]
                ->stats->defaultTargetLimb;
        D_800F19CC->unk8.targetCount = 1;
        vs_battle_getActorPosition(saved.affected.actor.slot, &position);
        D_800F19CC->unk8.unk844.vx = position.position.vx;
        D_800F19CC->unk8.unk844.vz = position.position.vz;
        D_800F19CC->unk8.unk844.vy = position.position.vy;
        ++D_800F19CC->unk0;
        action = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];
        D_800F19CC->unk2C07 = 1;
        func_80085B10(vs_main_settings.mappedDefenseAbilities[D_800F19CC->unk2C03 - 1],
            action, &D_800F19CC->unk8, 1);
        if ((vs_main_artsStatus.kills.battleAbilitiesUnlocked < 22)
            && (vs_main_artsStatus.kills.total
                < vs_main_battleAbilitiesPointsRequirements[vs_main_artsStatus.kills
                        .battleAbilitiesUnlocked])) {
            ++vs_main_artsStatus.kills.total;
        }
    } else {
        func_8006FD0C();
    }
}

void func_80070278(void)
{
    ActionOutcome* temp_s0;
    int temp_a3;

    D_800F19CC->battleAbilityTargetWindow = 0;
    D_800F19CC->battleAbilityTimer = 0;
    temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    if (((temp_s0->actionIndex - 0x16u) < 0x20) && (temp_s0->sourceEffects.kind == 0)
        && (temp_s0->sourceEffects.affected.actor.slot == 0)) {
        vs_battle_setStateFlag(0xB8, 1);
    }

    temp_a3 = D_800F19CC->unk0;

    if (temp_a3 == 0) {
        if (!(vs_main_actions[temp_s0->actionIndex].unk2_0)) {
            func_8009DD00(temp_s0->sourceEffects.affected.actor.slot,
                &D_800F19CC->unk8.unk844, temp_s0->unk48);
            D_800F19CC->battleAbilityTargetWindow =
                func_8009F8DC(temp_s0->sourceEffects.affected.actor.slot) * 2;
        } else {
            if (temp_s0->actionIndex >= 0x8D) {
                if (temp_s0->actionIndex < 0xB8) {
                    func_8009F298(temp_s0->sourceEffects.affected.actor.slot,
                        &D_800F19CC->unk8.unk844, 1);
                } else if (temp_s0->actionIndex < 0xE0) {
                    func_8009EFEC(temp_s0->sourceEffects.affected.actor.slot,
                        &D_800F19CC->unk8.unk844, 1);
                } else {
                    func_8009E2E0(temp_s0->sourceEffects.affected.actor.slot,
                        &D_800F19CC->unk8.unk844, 1);
                }
            } else {
                func_8009E2E0(temp_s0->sourceEffects.affected.actor.slot,
                    &D_800F19CC->unk8.unk844, 1);
            }
            D_800F19CC->battleAbilityTargetWindow = 0;
            vs_gametime_vblanksPerFrame = 4;
        }
    } else {
        if (temp_s0->actionIndex < 0x28) {
            func_8009EC9C(temp_s0->sourceEffects.affected.actor.slot,
                &D_800F19CC->unk8.unk844,
                vs_main_settings.mappedChainAbilities[D_800F19CC->unk2C03 - 1] - 0x16,
                temp_a3);
        } else {
            func_8009EE9C(
                temp_s0->sourceEffects.affected.actor.slot, &D_800F19CC->unk8.unk844, 0);
        }
        D_800F19CC->battleAbilityTargetWindow =
            func_8009F8DC(temp_s0->sourceEffects.affected.actor.slot) * 2;
    }

    vs_main_stopSfx(0x7E, 0x34);
    vs_main_stopSfx(0x7E, 0x35);
    vs_main_stopSfx(0x7E, 0x36);
    func_800CB50C();

    D_800F19CC->unk2C03 = 0;
    cameraMode = 7;
}

void func_800704B0(void)
{
    cameraMode = 6;
    func_800CF920();
}

void func_800704D8(void)
{
    D_800F196C = 5;
    D_800F19CC->unk8.actionIndex = 0;
    cameraMode = 1;
    func_800CB660((vs_battle_player->weaponDrawn & 1) | 2);
    func_800CAB40();
    func_8006C39C();
}

void func_8007053C(void)
{
    ActionOutcome result;
    int i;
    int kept;
    int action;

    D_800F19CC->unk2990 = D_800F19CC->unk2998;
    func_800C06E0();

    if (D_800F19CC->unk2990.pad) {
        func_800C16DC();
        func_800C06E0();
        func_800C0738();
        func_800C05B4();

        if (!vs_main_actions[D_800F19CC->unk8.actionIndex].unk2_0) {
            freeMenuItems();
            func_8006FBCC(0);
            return;
        }

        func_800704D8();
        return;
    }

    action = D_800F19CC->unk8.actionIndex;
    D_800F19CC->unk29B0.unk8.vec = D_800F19CC->unk2990;
    func_800C0700(&D_800F19CC->unk29B0);
    kept = 0;

    for (i = 0; i < D_800F19CC->unk2C00; ++i) {
        if (D_800E81C4[vs_main_actions[action].unk2_4]) {
            if (func_800C1564(&D_800F19CC->unk29B0, &D_800F19CC->unk29C0[i].unk0)) {
                vs_main_memcpy(&D_800F19CC->unk29C0[kept], &D_800F19CC->unk29C0[i],
                    sizeof(D_800F19CC_t5));
                func_8008631C(action, D_800F19CC->unk8.sourceEffects.affected.actor.slot,
                    D_800F19CC->unk29C0[kept].unk9, D_800F19CC->unk29C0[kept].unkA,
                    &result);
                func_8006F630(
                    &D_800F19CC->unk29C0[kept], &result, &result.targetEffects[0]);
                ++kept;
            }
        } else if (func_800C1564(&D_800F19CC->unk29B0, &D_800F19CC->unk29C0[i].unk0)) {
            D_800F19CC->unk29C0[kept].unk8 = 16;
            D_800F19CC->unk29C0[kept].unkA = -1;
            D_800F19CC->unk29C0[kept].unk9 = D_800F19CC->unk29C0[i].unk9;
            D_800F19CC->unk29C0[kept].unk0 = D_800F19CC->unk29C0[i].unk0;
            func_8008631C(action, D_800F19CC->unk8.sourceEffects.affected.actor.slot,
                D_800F19CC->unk29C0[kept].unk9,
                vs_battle_actors[D_800F19CC->unk29C0[kept].unk9]
                    ->stats->defaultTargetLimb,
                &result);
            func_8006F630(&D_800F19CC->unk29C0[kept], &result, &result.targetEffects[0]);
            ++kept;
        }
    }

    D_800F19CC->unk2C00 = kept;
    func_800C1664(kept, D_800F19CC->unk29C0, 1);
    cameraMode = 3;
}

void func_8007087C(ActionOutcome* arg0)
{
    vs_ActorPosition sp10;

    vs_battle_getActorPosition(arg0->sourceEffects.affected.actor.slot, &sp10);
    arg0->unk844.vx = sp10.position.vx + rsin(sp10.position.pad + ONE / 2);
    arg0->unk844.vz = sp10.position.vz + rcos(sp10.position.pad + ONE / 2);
    arg0->unk844.vy = sp10.position.vy;
}

void func_800708EC(void)
{
    char temp_v1;

    D_800F19CC->unk8.targetCount = 1;
    temp_v1 = D_800F19CC->unk29C0[D_800F19CC->unk298C].unk9;
    if (temp_v1 < 16) {
        D_800F19CC->unk8.targetEffects[0].kind = 0;
        D_800F19CC->unk8.targetEffects[0].affected.actor.slot =
            D_800F19CC->unk29C0[D_800F19CC->unk298C].unk9;
        D_800F19CC->unk8.targetEffects[0].affected.actor.limb =
            D_800F19CC->unk29C0[D_800F19CC->unk298C].unkA;
        if (D_800F19CC->unk8.targetEffects[0].affected.actor.limb == -1) {
            D_800F19CC->unk8.targetEffects[0].affected.actor.limb =
                vs_battle_actors[D_800F19CC->unk8.targetEffects[0].affected.actor.slot]
                    ->stats->defaultTargetLimb;
        }
    } else {
        D_800F19CC->unk8.targetEffects[0].kind = temp_v1 & 0x10 ? 4 : 1;
        D_800F19CC->unk8.targetEffects[0].affected.position =
            D_800F19CC->unk29C0[D_800F19CC->unk298C].unk0;
        D_800F19CC->unk8.targetEffects[0].affected.actor.mp =
            D_800F19CC->unk29C0[D_800F19CC->unk298C].unk9;
    }
    if (D_800F19CC->unk8.sourceEffects.kind == 0) {
        if (D_800F19CC->unk29C0[D_800F19CC->unk298C].unk9
            == D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
            func_8007087C(&D_800F19CC->unk8);
            return;
        }
        D_800F19CC->unk8.unk844 = D_800F19CC->unk29C0[D_800F19CC->unk298C].unk0;
        return;
    }
    D_800F19CC->unk8.unk844 = D_800F19CC->unk29C0[D_800F19CC->unk298C].unk0;
}

void func_80070B04(void)
{
    int i;

    D_800F19CC->unk8.targetCount = D_800F19CC->unk2C00;

    for (i = 0; i < D_800F19CC->unk8.targetCount; ++i) {
        if (D_800F19CC->unk29C0[i].unk9 < 0x10) {
            D_800F19CC->unk8.targetEffects[i].kind = 0;
            D_800F19CC->unk8.targetEffects[i].affected.actor.slot =
                D_800F19CC->unk29C0[i].unk9;
            D_800F19CC->unk8.targetEffects[i].affected.actor.limb =
                D_800F19CC->unk29C0[i].unkA;

            if (D_800F19CC->unk8.targetEffects[i].affected.actor.limb == -1) {
                D_800F19CC->unk8.targetEffects[i].affected.actor.limb =
                    vs_battle_actors[D_800F19CC->unk8.targetEffects[i]
                                         .affected.actor.slot]
                        ->stats->defaultTargetLimb;
            }
        } else {
            D_800F19CC->unk8.targetEffects[i].kind = 1;
            D_800F19CC->unk8.targetEffects[i].affected.position =
                D_800F19CC->unk29C0[i].unk0;
            D_800F19CC->unk8.targetEffects[i].affected.actor.mp =
                D_800F19CC->unk29C0[i].unk9;
        }
    }

    if (D_800F19CC->unk8.sourceEffects.affected.actor.slot != 0) {
        D_800F19CC->unk8.unk844 =
            vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]
                ->commandArgs.limbAction.at.position;
        return;
    }
    D_800F19CC->unk8.unk844 = D_800F19CC->unk2990;
}

void func_80070CAC(void)
{
    SVECTOR points[4];
    int count;
    int i;
    MpdRoomSection9* room;
    ActionOutcome* list = &D_800F19CC->unk8;

    list->targetCount = 0;

    switch (list->actionIndex) {
    case 93:
    case 241:
        room = func_8008E400(&count);

        for (i = 0; i < count; ++i) {
            if (room[i].unk6 != 16) {
                list->targetEffects[list->targetCount].kind = 3;
                list->targetEffects[list->targetCount].affected.position.vx =
                    room[i].unk0 * 128 + 64;
                list->targetEffects[list->targetCount].affected.position.vy =
                    (getTerrainHeight((room[i].unk0 << 7) | 64, (room[i].unk2 << 7) | 64)
                        << 17)
                    >> 17;
                list->targetEffects[list->targetCount].affected.position.vz =
                    room[i].unk2 * 128 + 64;
                list->targetEffects[list->targetCount].affected.position.pad = 128;
                ++list->targetCount;
            }
        }
        break;

    case 79:
        count = func_8008D2C0(points);

        for (i = 0; i < count; ++i) {
            list->targetEffects[list->targetCount].kind = 5;
            list->targetEffects[list->targetCount].affected.position.vx = points[i].vx;
            list->targetEffects[list->targetCount].affected.position.vy = points[i].vy;
            list->targetEffects[list->targetCount].affected.position.vz = points[i].vz;
            list->targetEffects[list->targetCount].affected.position.pad = 64;
            ++list->targetCount;
        }
        break;
    }

    func_8007087C(&D_800F19CC->unk8);
}

void func_80070F28(int arg0)
{
    int i;
    int temp_v1_2;
    u_char temp_s0;
    int var_a0;

    func_8006EF10();
    temp_s0 = D_800F19CC->unk298C;
    func_800C16DC();
    func_800C06E0();
    func_800C0738();
    func_800C05B4();

    if (arg0 != 0) {
        if (temp_s0 == 0xFF) {
            if (D_800F19CC->unk8.sourceEffects.affected.actor.slot != 0) {
                freeMenuItems();
                func_800E4C64(D_800F19CC->unk8.sourceEffects.affected.actor.slot);
                D_800F19CC->unk8.actionIndex = 0;
                func_8006FBCC(0);
                return;
            }
            if (!(vs_main_actions[D_800F19CC->unk8.actionIndex].unk2_0)) {
                freeMenuItems();
                D_800F19CC->unk8.actionIndex = 0;
                func_8006FBCC(0);
                return;
            }
            D_800F19CC->unk8.actionIndex = 0;
            func_800704D8();
            return;
        }
    }

    D_800F19CC->unk4 = 1;
    D_800F19CC->unk0 = 0;

    if (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0) {
        if (D_800F18EC->result != menuResultMagic) {
            if (D_800F18EC->result == menuResultItem) {
                removeMiscItem(D_800F18EC->params.item.itemId);
            }
        }
        D_800F18EC->result = menuResultNone;
    } else {
        func_800D82A8(D_800F19CC->unk8.sourceEffects.affected.actor.slot);
    }
    freeMenuItems();
    if (arg0 == 0) {
        func_80070CAC();
    } else if (arg0 == 2) {
        func_80070B04();
    } else {
        func_800708EC();
    }

    func_80085B10(D_800F19CC->unk8.actionIndex, D_800F19CC->unk854, &D_800F19CC->unk8, 1);

    if ((D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)
        && ((temp_v1_2 = D_800F19CC->unk8.actionIndex, (temp_v1_2 == 1))
            || ((temp_v1_2 - 0xB8) < 0x28U))
        && (D_800F19CC->unk8.targetEffects[0].kind == 0)
        && (vs_battle_actors[D_800F19CC->unk8.targetEffects[0].affected.actor.slot]
                ->spawnIndex
            != actorSpawnIndexNone)) {
        if (vs_battle_player->equippedWeaponCategory == 0xA) {

            if (vs_main_scoredata.weaponAttacks[0] <= 0xFFFEU) {
                ++vs_main_scoredata.weaponAttacks[0];
            }

        } else {
            if (vs_main_scoredata.weaponAttacks[vs_battle_player->equippedWeaponCategory]
                <= 0xFFFEU) {
                ++vs_main_scoredata
                      .weaponAttacks[vs_battle_player->equippedWeaponCategory];
            }
        }
    }

    if ((func_80077F70() >= 0x1C1)
        && (((vs_main_actions[D_800F19CC->unk8.actionIndex].flagsD_4)) == 1)) {
        D_800F19CC->unk2C0E = 0;
    } else {
        D_800F19CC->unk2C0E = (vs_main_actions[D_800F19CC->unk8.actionIndex].flagsD_4);
    }

    D_800F19CC->unk2C02 = 0;
    D_800F19CC->unk2C03 = D_800F19CC->previousChainInput = 0;
    D_800F19CC->unk2C07 = 0;

    if (D_800F19CC->unk8.actionIndex >= 55) {
        vs_main_scoredata.weaponKillStreak = 0;

        do {
        } while (0);

        switch (D_800F19CC->unk8.actionIndex) {
        case 0x4D:
        case 0x60:
        case 0xE0:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE8:
        case 0xE9:
        case 0xEA:
        case 0xEB:
            if (vs_main_scoredata.healCount < 0x3E8U) {
                vs_main_scoredata.healCount += 1;
            }
        }
    }

    cameraMode = 4;

    for (i = 0; i < 16; ++i) {
        if (i != D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
            func_8009E5C4(i);
        }
    }

    vs_main_setClutState(1);
    transformSceneColors(8, 4, 0, 0, 0);
    func_8006C250();
    func_80095B70(1);
    func_8008B4C8(0);
    func_8008B4BC(0);
}

void func_8007138C(void)
{
    vs_ObjectData object;
    VisualEffectRequest request;
    vs_ActorPosition actorPosition;
    SVECTOR soundPosition;
    ActionOutcome* action;
    int mode;
    int i;
    int j;
    int duplicate;
    int count;

    D_800F19CC->battleAbilityInputSuccessful = 0;

    if (vs_battle_player->stats->statuses & 0x8000) {
        D_800F19CC->battleAbilityInputAttempted = 1;
    } else {
        D_800F19CC->battleAbilityInputAttempted = 0;
    }

    action = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    if (!vs_main_actions[action->actionIndex].unk2_0) {
        func_80070278();
        return;
    }

    vs_battle_getActorPosition(action->sourceEffects.affected.actor.slot, &actorPosition);
    soundPosition.vx = actorPosition.position.vx;
    soundPosition.vz = actorPosition.position.vz;
    soundPosition.vy = actorPosition.position.vy;

    if (action->actionIndex < 141) {
        func_8009E2E0(
            action->sourceEffects.affected.actor.slot, &D_800F19CC->unk8.unk844, 0);
        vs_main_panSfx(0x7E, 0x34, &soundPosition);

        if (!action->sourceEffects.affected.actor.slot) {
            vs_battle_setStateFlag(0xB7, 1);
        }

        mode = 2;
    } else if (action->actionIndex < 184) {
        func_8009F298(
            action->sourceEffects.affected.actor.slot, &D_800F19CC->unk8.unk844, 0);
        vs_main_panSfx(0x7E, 0x36, &soundPosition);
        mode = 3;
    } else if (action->actionIndex < 224) {
        func_8009EFEC(
            action->sourceEffects.affected.actor.slot, &D_800F19CC->unk8.unk844, 0);
        vs_main_panSfx(0x7E, 0x34, &soundPosition);

        if (!action->sourceEffects.affected.actor.slot) {
            vs_battle_setStateFlag(0xB9, 1);
        }

        mode = 3;
    } else {
        func_8009E2E0(
            action->sourceEffects.affected.actor.slot, &D_800F19CC->unk8.unk844, 0);
        vs_main_panSfx(0x7E, 0x35, &soundPosition);
        mode = 1;
    }

    request.effectId = vs_main_actions[action->actionIndex].unk1;
    request.otherCount = 0;
    request.source.type = 4;
    request.source.value.actor.actor = action->sourceEffects.affected.actor.slot;
    request.source.value.actor.unk1 = 0;
    request.source.value.actor.part =
        findBoneIndex(action->sourceEffects.affected.actor.slot, 255, 2);

    count = 0;

    for (i = 0; i < action->targetCount; ++i) {
        if (!action->targetEffects[i].kind) {
            duplicate = 0;

            for (j = 0; j < count; ++j) {
                if (!action->targetEffects[j].kind
                    && request.targets[j].value.actor.actor
                           == action->targetEffects[i].affected.actor.slot) {
                    request.targets[j].value.actor.part = 0;
                    duplicate = 1;
                }
            }
            if (duplicate) {
                continue;
            }

            request.targets[count].type = 4;
            request.targets[count].value.actor.actor =
                action->targetEffects[i].affected.actor.slot;
            request.targets[count].value.actor.unk1 = 0;
            request.targets[count].value.actor.part =
                findBoneIndex(action->targetEffects[i].affected.actor.slot,
                    action->targetEffects[i].affected.actor.limb, 2);
            // BUG: tests the limb of the entry at the output index
            if (action->targetEffects[count].affected.actor.limb == -1) {
                request.targets[count].value.actor.part =
                    findBoneIndex(action->targetEffects[i].affected.actor.slot,
                        vs_battle_actors[action->targetEffects[i].affected.actor.slot]
                            ->stats->defaultTargetLimb,
                        2);
            } else {
                request.targets[count].value.actor.part =
                    findBoneIndex(action->targetEffects[i].affected.actor.slot,
                        action->targetEffects[i].affected.actor.limb, 2);
            }

            ++count;
        } else {
            request.targets[count].type = 5;
            request.targets[count].value.position =
                action->targetEffects[i].affected.position;
            ++count;
        }
    }

    request.count = count;

    for (i = 0; i < 16; ++i) {
        if (vs_battle_actors[i]
            && (vs_battle_actors[i]->modelType == actorModelShp
                || vs_battle_actors[i]->modelType == actorModelDoubleShp)) {
            duplicate = 0;

            for (j = 0; j < action->targetCount; ++j) {
                // BUG: indexes the hit list with the actor slot
                if (!action->targetEffects[j].kind
                    && i == action->targetEffects[i].affected.actor.slot) {
                    duplicate = 1;
                    break;
                }
            }
            if (i == action->sourceEffects.affected.actor.slot) {
                duplicate = 1;
            }
            if (!duplicate) {
                request.others[request.otherCount] = i;
                ++request.otherCount;
            }
        }
    }

    copyVector(&request.position, &action->unk844);

    if (request.effectId == 39 && action->targetEffects[0].kind == 4) {
        request.effectId = 36;
    }

    func_800CF0E8(&request, mode, action->unk2);

    if (action->actionIndex >= 141 && action->actionIndex < 224) {
        vs_Actor* actor = vs_battle_actors[action->sourceEffects.affected.actor.slot];

        object.dataType = objectDataLoadSeq;
        object.index = action->sourceEffects.affected.actor.slot;
        object.fileId = 0;

        if (action->actionIndex < 184) {
            object.param.seqType = seqTypeSpecialAttack;
            object.fileId = actor->stats
                                ->limbActions[actor->commandArgs.limbAction.limb]
                                             [actor->commandArgs.limbAction.actionSlot]
                                .spSeqId;
        } else if (object.index) {
            object.param.seqType = seqTypeSpecialAttack;
            object.fileId = actor->stats
                                ->limbActions[actor->commandArgs.limbAction.limb]
                                             [actor->commandArgs.limbAction.actionSlot]
                                .spSeqId;
        } else {
            object.param.seqType = seqTypeBreakArt;
            object.fileId = (action->actionIndex - 184) % 4;
        }

        object.material = actor->equippedWeaponCategory;
        vs_battle_populateDataSlot(&object);
    }

    func_800CB654(1);

    if (vs_main_settings.information) {
        displaySceneMessage(0xB, action->actionIndex, 1);
    }

    cameraMode = 5;
}

void func_800719DC(UNUSED int arg0) { func_80070F28(0); }

void func_800719FC(UNUSED int arg0)
{
    SVECTOR origin;
    ActionOutcome result;
    int action = D_800F19CC->unk8.actionIndex;
    int count;
    int i;
    vs_Action* spec;

    func_800A1AF8(D_800F19CC->unk8.sourceEffects.affected.actor.slot, 0, &origin, 0);
    spec = &vs_main_actions[action];
    D_800F19CC->unk29B0.unk0 = spec->range.shape;
    D_800F19CC->unk29B0.unk1 = 1;
    D_800F19CC->unk29B0.unk4.values[0] = spec->range.x;
    D_800F19CC->unk29B0.unk4.values[1] = spec->range.y;
    D_800F19CC->unk29B0.unk4.values[2] = spec->range.z;
    if (D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
        short dx;
        short dz;
        short dy;

        D_800F19CC->unk8.unk844 =
            vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]
                ->commandArgs.limbAction.at.position;
        dx = D_800F19CC->unk8.unk844.vx - origin.vx;
        dz = D_800F19CC->unk8.unk844.vz - origin.vz;
        D_800F19CC->unk29B0.unk2 = ratan2(dx, dz);
        dy = D_800F19CC->unk8.unk844.vy - origin.vy;
        D_800F19CC->unk29B0.unk4.values[3] =
            ratan2(dy, SquareRoot0(dx * dx + dz * dz)) / 16 + 64;
        D_800F19CC->unk29B0.unk8.vec =
            vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]
                ->commandArgs.limbAction.at.position;
    } else {
        D_800F19CC->unk29B0.unk4.values[3] = 64;
        D_800F19CC->unk29B0.unk2 = 0;
    }
    D_800F19CC->unk29B0.unk8.vec = origin;
    if (D_800F19CC->unk2984) {
        func_800C0700(&D_800F19CC->unk29B0);
    }
    count = 0;
    for (i = 0; i < 16; ++i) {
        u_int status = vs_battle_getActorFlags(i);

        if (vs_battle_actors[i]
            && (i != D_800F19CC->unk8.sourceEffects.affected.actor.slot
                || D_800E81B4[vs_main_actions[action].unk2_4])
            && (status & 0x3000001) == 1
            && (vs_battle_actors[i]->role & D_800E81D4[vs_main_actions[action].unk2_4])
            && !(vs_battle_actors[i]->role & actorRoleDormant)) {
            if (D_800E81C4[vs_main_actions[action].unk2_4]) {
                int limb;

                for (limb = 0; limb < 6; ++limb) {
                    int part = findBoneIndex(i, limb, 2);

                    if (part >= 0) {
                        getLimbPosition(
                            i, limb, &D_800F19CC->unk29C0[count].unk0, bonePointRoot);

                        if (func_800C1564(
                                &D_800F19CC->unk29B0, &D_800F19CC->unk29C0[count].unk0)) {
                            D_800F19CC->unk29C0[count].unk8 = func_800A1648(i, part, 0);
                            D_800F19CC->unk29C0[count].unkA = limb;
                            D_800F19CC->unk29C0[count].unk9 = i;
                            func_8008631C(action,
                                D_800F19CC->unk8.sourceEffects.affected.actor.slot, i,
                                limb, &result);
                            func_8006F630(&D_800F19CC->unk29C0[count], &result,
                                &result.targetEffects[0]);
                            ++count;
                        }
                    }
                }
            } else {
                getActorPoint(i, 255, &D_800F19CC->unk29C0[count].unk0, 0);
                if (func_800C1564(
                        &D_800F19CC->unk29B0, &D_800F19CC->unk29C0[count].unk0)) {
                    D_800F19CC->unk29C0[count].unk8 = 16;
                    D_800F19CC->unk29C0[count].unkA = -1;
                    D_800F19CC->unk29C0[count].unk9 = i;
                    func_8008631C(action,
                        D_800F19CC->unk8.sourceEffects.affected.actor.slot, i,
                        vs_battle_actors[i]->stats->defaultTargetLimb, &result);
                    func_8006F630(
                        &D_800F19CC->unk29C0[count], &result, &result.targetEffects[0]);
                    ++count;
                }
            }
        }
    }
    D_800F19CC->unk2C00 = count;
    func_800C1664(count, D_800F19CC->unk29C0, 1);
    D_800F19CC->unk298C = 240;
    cameraMode = 3;
}

void func_80071F68(int arg0)
{
    vs_ActorPosition state;
    ActionOutcome result;
    int i;
    int action = D_800F19CC->unk8.actionIndex;
    vs_ActorStats* stats;
    vs_Action* spec;
    int count;
    int j;

    D_800F19CC->unk2988 = arg0;
    D_800F19CC->unk29A0.unk0 = vs_main_actions[action].range.shape;
    spec = &vs_main_actions[action];
    D_800F19CC->unk29A0.unk1 = 1;
    vs_battle_getActorPosition(
        D_800F19CC->unk8.sourceEffects.affected.actor.slot, &state);
    D_800F19CC->unk29A0.unk2 = state.position.pad;
    stats = vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]->stats;

    if (spec->range.x == 0xFF) {
        D_800F19CC->unk29A0.unk4.values[0] = stats->currentRange.x;
        D_800F19CC->unk29A0.unk4.values[1] = stats->currentRange.y;
        D_800F19CC->unk29A0.unk4.values[2] = stats->currentRange.z;
        D_800F19CC->unk29A0.unk4.values[3] = stats->currentRange.angle * 8;
    } else {
        D_800F19CC->unk29A0.unk4.values[0] = spec->range.x;
        D_800F19CC->unk29A0.unk4.values[1] = spec->range.y;
        D_800F19CC->unk29A0.unk4.values[2] = spec->range.z;
        D_800F19CC->unk29A0.unk4.values[3] = spec->range.angle * 8;
    }

    getActorPoint(D_800F19CC->unk8.sourceEffects.affected.actor.slot, 250,
        &D_800F19CC->unk29A0.unk8.vec, 0);

    if (D_800F19CC->unk2984) {
        func_800C05EC(&D_800F19CC->unk29A0, NULL, 0, NULL);
    }

    count = 0;

    for (i = 0; i < 16; ++i) {
        u_int status = vs_battle_getActorFlags(i);

        if (vs_battle_actors[i]
            && (i != D_800F19CC->unk8.sourceEffects.affected.actor.slot
                || D_800E81B4[vs_main_actions[action].unk2_4])
            && (status & 0x3000001) == 1
            && (vs_battle_actors[i]->role & D_800E81D4[vs_main_actions[action].unk2_4])
            && !(vs_battle_actors[i]->role & actorRoleDormant)) {
            if (D_800E81C4[vs_main_actions[action].unk2_4]) {
                for (j = 0; j < 6; ++j) {
                    int part = findBoneIndex(i, j, 2);

                    if (part >= 0) {
                        getLimbPosition(
                            i, j, &D_800F19CC->unk29C0[count].unk0, bonePointRoot);

                        if (func_800C1564(
                                &D_800F19CC->unk29A0, &D_800F19CC->unk29C0[count].unk0)) {
                            D_800F19CC->unk29C0[count].unk8 = func_800A1648(i, part, 0);
                            D_800F19CC->unk29C0[count].unkA = j;
                            D_800F19CC->unk29C0[count].unk9 = i;
                            func_8008631C(action,
                                D_800F19CC->unk8.sourceEffects.affected.actor.slot, i, j,
                                &result);
                            func_8006F630(&D_800F19CC->unk29C0[count], &result,
                                &result.targetEffects[0]);
                            ++count;
                        }
                    }
                }
            } else {
                getActorPoint(i, 255, &D_800F19CC->unk29C0[count].unk0, 0);

                if (func_800C1564(
                        &D_800F19CC->unk29A0, &D_800F19CC->unk29C0[count].unk0)) {
                    D_800F19CC->unk29C0[count].unk8 = 16;
                    D_800F19CC->unk29C0[count].unkA = -1;
                    D_800F19CC->unk29C0[count].unk9 = i;
                    func_8008631C(action,
                        D_800F19CC->unk8.sourceEffects.affected.actor.slot, i,
                        vs_battle_actors[i]->stats->defaultTargetLimb, &result);
                    func_8006F630(
                        &D_800F19CC->unk29C0[count], &result, &result.targetEffects[0]);
                    ++count;
                }
            }
        }
    }

    if (D_800E81D4[vs_main_actions[action].unk2_4] & 0x80) {
        MpdRoomSection13* room = func_8008E370(&i);

        for (j = 0; j < i; ++j) {
            D_800F19CC->unk29C0[count].unk0.vx = room[j].unk0 * 128 + 64;
            D_800F19CC->unk29C0[count].unk0.vz = room[j].unk2 * 128 + 64;
            D_800F19CC->unk29C0[count].unk0.vy =
                (getTerrainHeight((room[j].unk0 << 7) | 64, (room[j].unk2 << 7) | 64)
                    << 17)
                >> 17;

            if (room[j].unk10 < 64
                && func_800C1564(
                    &D_800F19CC->unk29A0, &D_800F19CC->unk29C0[count].unk0)) {
                D_800F19CC_t5* target = &D_800F19CC->unk29C0[count];

                target->unk8 = 16;
                target->unkA = 16;
                target->unk9 = j | 0x20;
                target->unkC = 0;

                if ((u_short)room[j].unkC - 2 < 2u && room[j].unk8 == 0) {
                    target->unkE = ((stats->risk + 150) * 100) / 256;
                } else {
                    target->unkE = 0;
                }

                ++count;
                target->unk14 = 10;
                target->enemyClass = 0;
                target->unk16 = 0;
                target->unk15 = 0;
                target->unk10 = 0;
                target->effect = 0;
            }
        }
    }

    D_800F19CC->unk2C00 = count;

    if (D_800F19CC->unk2984) {
        func_800C1664(count, D_800F19CC->unk29C0, 0);
    }

    if (D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
        for (count = 0; count < D_800F19CC->unk2C00; ++count) {
            if (D_800F19CC->unk29C0[count].unk9
                    == vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor
                                            .slot]
                        ->commandArgs.limbAction.at.target.actorSlot
                && D_800F19CC->unk29C0[count].unkA
                       == vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor
                                               .slot]
                           ->commandArgs.limbAction.at.target.limb) {
                D_800F19CC->unk298C = count;
            }
        }
        if (D_800F19CC->unk298C == 0xFF) {
            for (count = 0; count < D_800F19CC->unk2C00; ++count) {
                if (D_800F19CC->unk29C0[count].unk9
                    == vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor
                                            .slot]
                        ->commandArgs.limbAction.at.target.actorSlot) {
                    D_800F19CC->unk298C = count;
                }
            }
        }
    }

    cameraMode = 1;
}

void func_80072734(int arg0)
{
    int angle;
    vs_ActorPosition state;
    vs_ActorStats* stats =
        vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]->stats;
    vs_Action* spec;
    int action = D_800F19CC->unk8.actionIndex;
    int count;
    int i;

    D_800F19CC->unk2988 = arg0;
    D_800F19CC->unk29A0.unk0 = vs_main_actions[action].range.shape;
    spec = &vs_main_actions[action];
    D_800F19CC->unk29A0.unk1 = 2;
    vs_battle_getActorPosition(
        D_800F19CC->unk8.sourceEffects.affected.actor.slot, &state);
    D_800F19CC->unk29A0.unk2 = state.position.pad;
    count = 0;

    // BUG: the angle bits of the range word can never equal 0xFF
    angle = spec->range.angle;

    if (angle == 0xFF) {
        D_800F19CC->unk29A0.unk4.values[0] = stats->currentRange.x;
        D_800F19CC->unk29A0.unk4.values[1] = stats->currentRange.y;
        D_800F19CC->unk29A0.unk4.values[2] = stats->currentRange.z;
        D_800F19CC->unk29A0.unk4.values[3] = stats->currentRange.angle * 8;
    } else {
        D_800F19CC->unk29A0.unk4.values[0] = spec->range.x;
        D_800F19CC->unk29A0.unk4.values[1] = spec->range.y;
        D_800F19CC->unk29A0.unk4.values[2] = spec->range.z;
        D_800F19CC->unk29A0.unk4.values[3] = spec->range.angle * 8;
        D_800F19CC->unk29B0.unk2 = 0;
        D_800F19CC->unk29B0.unk0 = spec->aoe.shape;
        D_800F19CC->unk29B0.unk4.values[0] = spec->aoe.x;
        D_800F19CC->unk29B0.unk4.values[1] = spec->aoe.y;
        D_800F19CC->unk29B0.unk4.values[2] = spec->aoe.z;
        D_800F19CC->unk29B0.unk4.values[3] = spec->aoe.angle * 8;

        for (i = 0; i < 10; ++i) {
            u_int status = vs_battle_getActorFlags(i);

            if (vs_battle_actors[i] && (status & 0x3000001) == 1
                && (i != D_800F19CC->unk8.sourceEffects.affected.actor.slot
                    || D_800E81B4[vs_main_actions[action].unk2_4])
                && (vs_battle_actors[i]->role
                    & D_800E81D4[vs_main_actions[action].unk2_4])
                && !(vs_battle_actors[i]->role & actorRoleDormant)) {
                if (D_800E81C4[vs_main_actions[action].unk2_4]) {
                    int limb;

                    for (limb = 0; limb < 6; ++limb) {
                        int part = findBoneIndex(i, limb, 2);

                        if (part >= 0) {
                            getLimbPosition(
                                i, limb, &D_800F19CC->unk29C0[count].unk0, bonePointRoot);
                            D_800F19CC->unk29C0[count].unk8 = func_800A1648(i, part, 0);
                            D_800F19CC->unk29C0[count].unkA = limb;
                            D_800F19CC->unk29C0[count].unk9 = i;
                            ++count;
                        }
                    }
                } else {
                    getActorPoint(i, 255, &D_800F19CC->unk29C0[count].unk0, 0);
                    D_800F19CC->unk29C0[count].unkA = -1;
                    D_800F19CC->unk29C0[count].unk9 = i;
                    ++count;
                }
            }
        }
    }

    D_800F19CC->unk2C00 = count;
    getActorPoint(D_800F19CC->unk8.sourceEffects.affected.actor.slot, 250,
        &D_800F19CC->unk29A0.unk8.vec, 0);

    if (D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
        D_800F19CC->unk2998 =
            vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]
                ->commandArgs.limbAction.at.position;
        D_800F19CC->unk2998.pad = 0;
    }
    if (D_800F19CC->unk2984) {
        func_800C05EC(
            &D_800F19CC->unk29A0, &D_800F19CC->unk29B0, count, D_800F19CC->unk29C0);
    }

    cameraMode = 2;
}

void func_80072B9C(void) { cameraMode = 0; }

void func_80072BA8(int action)
{
    UNUSED int _[2];
    vs_ActorPosition state;
    int limb;
    int part;
    int count;
    u_char category;

    D_800F19CC->unk8.actionIndex = action;
    func_800C16DC();
    func_800C06E0();
    func_800C0738();

    if (action == 0) {
        D_800F19CC->unk29A0.unk0 = 1;
        D_800F19CC->unk29A0.unk1 = 3;
        vs_battle_getActorPosition(0, &state);
        D_800F19CC->unk29A0.unk2 = state.position.pad;
        D_800F19CC->unk29A0.unk4.values[0] = 4;
        D_800F19CC->unk29A0.unk4.values[1] = 4;
        D_800F19CC->unk29A0.unk4.values[2] = 4;
        D_800F19CC->unk29A0.unk4.values[3] = 0;
        getActorPoint(0, 250, &D_800F19CC->unk29A0.unk8.vec, 0);
        func_800C05EC(&D_800F19CC->unk29A0, NULL, 0, NULL);

        D_800F19CC->unk29B0.unk0 = 2;
        D_800F19CC->unk29B0.unk1 = 3;
        vs_battle_getActorPosition(1, &state);
        D_800F19CC->unk29B0.unk2 = state.position.pad;
        D_800F19CC->unk29B0.unk4.values[0] = 4;
        D_800F19CC->unk29B0.unk4.values[1] = 4;
        D_800F19CC->unk29B0.unk4.values[2] = 4;
        D_800F19CC->unk29B0.unk4.values[3] = 0;
        getActorPoint(1, 250, &D_800F19CC->unk29B0.unk8.vec, 0);
        func_800C0700(&D_800F19CC->unk29B0);

        for (limb = 0, count = 0; limb < 6; ++limb) {
            part = findBoneIndex(1, limb, 2);
            if (part >= 0) {
                getLimbPosition(1, limb, &D_800F19CC->unk29C0[count].unk0, bonePointRoot);
                D_800F19CC->unk29C0[count].unk8 = func_800A1648(1, part, 0);
                D_800F19CC->unk29C0[count].unkA = limb;
                D_800F19CC->unk29C0[count].unk9 = 1;
                ++count;
            }
        }
        D_800F19CC->unk2C00 = count;
        func_800C1664(count, D_800F19CC->unk29C0, 0);
        cameraMode = 1;
        return;
    }

    category = vs_main_actions[action].unk2_4;
    if (D_800E8184[category]) {
        if (D_800E8194[category]) {
            if (!D_800E81C4[category]) {
                func_80072734(0);
            } else {
                func_80072734(1);
            }
        } else if (!D_800E81C4[category]) {
            func_80071F68(2);
        } else {
            func_80071F68(3);
        }
    } else if (D_800E8194[category]) {
        func_800719FC(4);
    } else {
        func_800719DC(6);
    }
}

void func_80072EC4(int arg0, int arg1)
{
    int i;
    u_int temp_v0;
    vs_Actor* temp_a0;

    D_800F196C = 2;
    vs_main_bzero(&D_800F19CC->unk8, 0x84C);
    D_800F19CC->unk8.sourceEffects.kind = 0;
    D_800F19CC->unk8.sourceEffects.affected.actor.slot = arg0;
    D_800F19CC->unk8.actionIndex = arg1;
    func_8006EF10();
    func_80088CA0();
    if (arg0 != 0) {
        D_800F19CC->unk2984 = 0;
    } else {
        D_800F19CC->unk2984 = 1;
    }
    D_800F19CC->unk298C = D_800F19CC->unk298D = -1;
    temp_a0 = vs_battle_actors[arg0];
    D_800F19CC->unk29C0[0].unk9 = temp_a0->commandArgs.limbAction.at.target.actorSlot;
    D_800F19CC->unk29C0[0].unkA = temp_a0->commandArgs.limbAction.at.target.limb;
    D_800F19CC->unk8.targetCount = 0;
    D_800F19CC->unk298E = 0;
    D_800F19CC->unk4 = 0;
    func_8009E5C4(D_800F19CC->unk8.sourceEffects.affected.actor.slot);

    if (D_800F19CC->unk2984 != 0) {
        func_800C031C();
        func_8007B10C(0xD, 4, -4, -4, 0);
    }

    func_8006C250();

    for (i = 0; i < 16; ++i) {
        if (i != D_800F19CC->unk8.sourceEffects.affected.actor.slot) {
            temp_v0 = vs_battle_getActorFlags(i);
            if (temp_v0 & vsBattleActorFlagAnimated) {
                vs_battle_setActorFlags(i, temp_v0 & ~vsBattleActorFlagAnimated);
            }
        }
    }

    if (arg0 == 0) {
        func_8008B4C8(0);
    }
    func_8008B4BC(1);
    setCloudstonesPaused(1);
    if (D_800F19CC->unk2984 != 0) {
        func_80095B70(1);
    }
    func_80072BA8(D_800F19CC->unk8.actionIndex);
    vs_main_setClutState(0);
}

void initBattleCameraTransition(void)
{
    VECTOR sp10;
    vs_ActorPosition sp20;
    int i;

    if (vs_battle_cameraTransition == NULL) {
        vs_battle_cameraTransition =
            vs_main_allocHeapR(sizeof *vs_battle_cameraTransition);
    }
    if (D_800F196C != 7) {
        vs_battle_cameraTransition->fromCameraState = vs_scratch.camera;
        vs_battle_cameraTransition->fromSpherical = vs_battle_cameraCurrentSpherical;
        vs_battle_cameraTransition->fromNearClip = vs_main_nearClip;
        vs_battle_cameraTransition->fromProjectionDistance = vs_main_projectionDistance;
        vs_battle_cameraTransition->fromFarClip = vs_scratch.camera.farClip;
    }
    vs_battle_cameraTransition->toNearClip = 4;
    vs_battle_cameraTransition->toProjectionDistance = 224;
    vs_battle_cameraTransition->toFarClip = 0x2000;
    vs_battle_getActorPosition(0, &sp20);

    vs_battle_cameraTransition->toSpherical.values.yaw = sp20.position.pad;
    vs_battle_cameraTransition->toSpherical.values.pitch = 0;
    vs_battle_cameraTransition->toSpherical.values.distance =
        vs_battle_cameraCurrentSpherical.values.distance;

    setVector(&sp10, sp20.position.vx * ONE, (sp20.position.vy - 0xB4) * ONE,
        sp20.position.vz * ONE);

    computeCameraTransition(&sp10);

    D_800F196C = 7;
    cameraMode = 0;

    func_800CB654(1);

    for (i = 0; i < 16; ++i) {
        func_8009E5C4(i);
    }

    func_8008B4C8(0);
    setCloudstonesPaused(1);
    func_80095B70(1);
    func_800A0870(1);
}

void endBattleCameraTransition(void)
{
    vs_scratch.camera = vs_battle_cameraTransition->fromCameraState;

    vs_battle_cameraCurrentSpherical = vs_battle_cameraTransition->fromSpherical;

    vs_battle_cameraCurrentSpherical.delta.pitch =
        vs_battle_cameraCurrentSpherical.values.yaw;
    setNearClip(vs_battle_cameraTransition->fromNearClip);
    vs_battle_setProjectionDistance(vs_battle_cameraTransition->fromProjectionDistance);
    if (vs_battle_cameraTransition != NULL) {
        vs_main_freeHeapR(vs_battle_cameraTransition);
        vs_battle_cameraTransition = NULL;
    }
    func_800CB654(0);
    func_8008B4C8(1);
    setCloudstonesPaused(0);
    func_80095B70(0);
    func_800A0870(0);
    func_8006F5CC();
}

void func_800733F8(int arg0)
{
    VisualEffectRequest request;

    request.effectId = arg0;
    D_800F196C = 4;
    request.count = 1;
    request.otherCount = 0;
    request.source.type = 4;
    request.source.value.actor.actor = 0;
    request.source.value.actor.unk1 = 0;
    request.source.value.actor.part = 0;
    request.targets[0].type = 4;
    request.targets[0].value.actor.actor = 0;
    request.targets[0].value.actor.unk1 = 0;
    request.targets[0].value.actor.part = 0;
    request.position.vz = 0;
    request.position.vy = 0;
    request.position.vx = 0;
    func_800CF0E8(&request, 0, 0);
    vs_gametime_vblanksPerFrame = 4;
    func_800CB654(1);
    func_8008B4C8(0);
}

void func_80073484(void)
{
    func_8006F5CC();
    vs_gametime_vblanksPerFrame = 2;
    func_800CB654(0);
    func_8008B4C8(1);
}

void func_800734C0(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        func_8009E5C4(i);
    }
    setWeaponDrawn(0, 2);
    D_800F196C = 10;
}

void func_8007350C(void) { func_8006F5CC(); }

void func_8007352C(void)
{
    D_800F196C = 6;
    func_8006C39C();
}

void func_80073554(void)
{
    D_800F196C = 1;
    func_8006C40C();
}

void func_8007357C(UNUSED int arg0, UNUSED int arg1)
{
    D_800F196C = 5;
    cameraMode = 1;
    func_800CB660((vs_battle_player->weaponDrawn & 1) | 2);
    func_8006C39C();
}

void func_800735CC(vs_MenuResult* arg0)
{
    freeMenuItems();
    arg0->state = menuResultStateIdle;
    func_8006C40C();
}

void func_800735F8(vs_MenuResult* arg0)
{
    vs_ActorPosition sp18;

    func_8008B4C8(1);
    func_800CB660(vs_battle_player->weaponDrawn & 1);

    switch (arg0->result) {
    case 5:
        break;
    case menuResultArt:
    case menuResultMagic:
    case menuResultItem:
        func_80072EC4(0, (u_short)arg0->params.value);
        return;
    case menuResultTeleport:
        vs_battle_getActorPosition(0, &sp18);
        func_8006F4B0(&sp18);
        vs_battle_setStateFlag(0xB7, 1);
        func_8007C694(arg0->params.teleport.roomId, arg0->params.teleport.tileX,
            arg0->params.teleport.tileZ, 0, 8);
        if (vs_battle_player->stats->currentMp >= arg0->params.teleport.mpCost) {
            vs_battle_player->stats->currentMp -= arg0->params.teleport.mpCost;
        }
        func_8009E070(0, NULL, 7);
        break;
    }
    func_8006F5CC();
    func_800735CC(arg0);
}

void func_80073718(void)
{
    int i;

    D_800F196C = 3;
    cameraMode = 2;
    vs_battle_setStateFlag(savedWeaponDrawn, vs_battle_player->weaponDrawn & 1);
    vs_battle_setStateFlag(
        savedCameraFacing, (vs_battle_cameraCurrentSpherical.delta.pitch / 512) & 7);
    if (vs_battle_cameraCurrentSpherical.initialDistance == 0x600) {
        vs_battle_setStateFlag(savedCameraZoom, 0);
    } else {
        vs_battle_setStateFlag(savedCameraZoom, 1);
    }

    for (i = 0; i < 16; ++i) {
        if (vs_battle_actors[i] != NULL) {
            setActorLook(i, -2, NULL, -1);
            switch (vs_battle_actors[i]->commandState) {
            case commandStateHeld:
                break;
            case commandStateDormant:
                break;
            case commandStateExecuting:
                vs_battle_actors[i]->commandState = commandStateHeld;
                break;
            default:
                if (vs_battle_actors[i]->commandState == commandStatePending) {
                    func_800E6700(i);
                }
                vs_battle_actors[i]->commandState = commandStateNone;
                break;
            }
        }
    }

    func_80095B70(1);
    D_800F1858 = 0;
    setCloudstonesPaused(1);
}

void func_80073870(void)
{
    signalEventReady();
    func_80073718();
}

void func_80073898(void)
{
    if ((getEventId() << 16) != 0) {
        D_800F196C = 3;
        cameraMode = 1;
        return;
    }
    func_80073870();
}

void func_800738E4(void)
{
    SfxOverride sp10;
    int i;

    setCloudstonesPaused(0);
    func_80095B70(0);
    renderAllGeometry = 0;

    for (i = 0; i < 16; ++i) {
        if ((vs_battle_actors[i] != NULL)
            && (vs_battle_actors[i]->commandState == commandStateHeld)) {
            vs_battle_actors[i]->commandState = commandStateExecuting;
        }
    }

    func_800DEC88(NULL);
    func_800DC638();

    if ((requestEvent(eventTriggerStep | eventTriggerDefeat, 0, 0, 0) == eventRequestMade)
        || ((vs_main_battleTimer.mode != battleTimerOff)
            && (requestEvent(eventTriggerTimer, 0, 0, 0) == eventRequestMade))) {
        func_80073870();
        return;
    }

    sp10.mode = sfxOverrideOff;
    setActorsSfxOverride(-1, &sp10);

    for (i = 0; i < 16; ++i) {
        setActorSway(i, 0);
        setActorLightColor(i, NULL);
    }

    func_80093A14();
    setFarClip(0x1000, 1);
    setCameraRoll(0);
    setUiHidden(0);
    if (vs_main_soundData.currentMusicHandle == 0xFFFF) {
        if (zoneContext.musicSlot != 0) {
            vs_main_playMusicSlot(zoneContext.musicSlot, 0x7F, 0);
        }
    } else if ((zoneContext.musicSlot != 0)
               && (vs_main_soundData.currentMusicHandle
                   == vs_main_soundData.musicHandleBySlot[zoneContext.musicSlot - 1])) {
        vs_main_fadeMusicVolume(zoneContext.musicSlot, 0x7F, 0x3C);
    }
    func_8006F5CC();
}

void func_80073AA4(void)
{
    D_800F196C = 0xB;
    func_8006C350();
}

void func_80073ACC(void)
{
    func_800CB50C();
    func_8006C40C();
    func_8006F5CC();
}

int func_80073AFC(MpdRoomSectionA* arg0)
{
    SVECTOR sp10;
    int action;
    int template;

    if (arg0->unkE == 0) {
        if (arg0->unk12 == 0) {
            int v = 7;
            sp10.vx = (arg0->unk0.unk0 << v) + 0x40;
            sp10.vz = (arg0->unk0.unk2 << v) + 0x40;
            action = 0;

            switch (arg0->unk0.unk8.lock.state) {
            case 0:
                action = 1;
                break;
            case 1:
            case 3:
                if (itemIdIsInInventory(arg0->keyOrSigil) != 0) {
                    if (arg0->keyOrSigil >= chamomileSigil) {
                        vs_battle_setStateFlag(arg0->keyOrSigil + 0x1B6, 2);
                        removeMiscItem(arg0->keyOrSigil);
                    }
                    arg0->unk0.unk8.lock.state = 0;
                    action = 2;
                } else if (getStateFlag(arg0->keyOrSigil + 0x1B6)) {
                    arg0->unk0.unk8.lock.state = 0;
                    action = 3;
                }
                break;
            }

            if (action != 0) {
                if (action == 2) {
                    template = 7; // Unlocked with key
                    if (arg0->keyOrSigil >= chamomileSigil) {
                        template = 9; // Unlocked with sigil
                    }
                    displaySceneMessage(template, arg0->keyOrSigil, 1);
                }
                func_8009E070(0, &sp10, 5);
                func_8008BEBC(arg0);
                return 0;
            }

            if (arg0->unk0.unk8.lock.state != 0) {
                switch (arg0->unk0.unk8.lock.state) {
                case 1:
                    template = 6; // Locked with key
                    if (arg0->keyOrSigil >= chamomileSigil) {
                        template = 8; // Locked with sigil
                    }
                    break;
                case 2:
                    template = 5; // Magic lock (chest)
                    break;
                case 3:
                    template = 10; // Unconditionally locked
                    break;
                }
                displaySceneMessage(template, arg0->keyOrSigil, 1);
            }

            vs_main_playSfxDefault(0x7E, 0x65);
            vs_main_playSfxDefault(0x7E, 0x66);
            func_8009E5C4(0);
            return 0;
        }
    }
    return 1;
}

void func_80073D30(MpdRoomSectionA* arg0, vs_ActorPosition* arg1, int targetStats)
{
    VisualEffectRequest request;

    D_800F19CC->unk8.sourceEffects.kind = 3;
    D_800F19CC->unk8.targetCount = 1;
    D_800F19CC->unk8.targetEffects[0].kind = 0;
    D_800F19CC->unk8.targetEffects[0].affected.actor.slot = targetStats;
    D_800F19CC->unk8.targetEffects[0].affected.actor.limb =
        vs_battle_actors[targetStats]->stats->defaultTargetLimb;
    D_800F19CC->unk4 = 1;
    D_800F19CC->unk0 = 0;
    D_800F19CC->unk29A0.unk8.vec.vx = arg1->position.vx;
    D_800F19CC->unk29A0.unk8.vec.vy = arg1->position.vy;
    D_800F19CC->unk29A0.unk8.vec.vz = arg1->position.vz;
    func_80085B10(arg0->unk0.unk6 + 6, &D_800F19CC->unk854[0], &D_800F19CC->unk8, 1);
    request.effectId = arg0->unk0.unk6 + 6;
    request.source.type = 5;
    request.targets[0].type = 4;
    request.count = 1;
    request.otherCount = 0;
    request.targets[0].value.actor.actor = targetStats;
    request.targets[0].value.actor.part = 0xFD;
    func_800CF3F8(&request, 0);
}

void func_80073E30(MpdRoomSectionA* arg0, int arg1)
{
    SVECTOR sp10;
    int var_s1;
    int shift = 7;

    sp10.vx = (arg0->unk0.unk0 << shift) + 0x40;
    sp10.vz = (arg0->unk0.unk2 << shift) + 0x40;
    var_s1 = 0;

    switch (arg0->keyOrSigil) {
    case 0:
        var_s1 = 1;
        break;
    case 1:
    case 3:
        if (!getStateFlag(arg0->unkE + 0x1B6)) {
            if (itemIdIsInInventory(arg0->unkE) == 0) {
                break;
            }
            vs_battle_setStateFlag(arg0->unkE + 0x1B6, 1);
            if (arg0->unkE >= 0x1D2) {
                removeMiscItem(arg0->unkE);
            }
        }
        arg0->keyOrSigil = 0;
        displaySceneMessage(4, arg0->unkE, 1);
        var_s1 = 1;
        break;
    }
    if (var_s1 != 0) {
        func_8009E070(0, &sp10, 2);
        func_8008D5FC(arg0);
        return;
    }
    func_8009E070(0, &sp10, 3);
}

void func_80073F7C(MpdRoomSectionA* arg0, vs_ActorPosition* arg1, int arg2)
{
    int i;

    D_800F196C = 8;
    cameraMode = 1;
    func_8006EF10();
    D_800F1910.unk0 = arg0;
    D_800F1910.unk4 = *arg1;
    D_800F1910.unk10 = arg2;
    for (i = 0; i < 16; ++i) {
        func_8009E5C4(i);
    }
    if (vs_main_settings.information != 0) {
        displaySceneMessage(0xB, arg0->unk0.unk6 + 6, 1);
    }
    D_800F19CC->unk4 = 0;
    D_800F19CC->unk8.actionIndex = 0;
}

void func_80074050(MpdRoomSectionA* arg0, int arg1)
{
    SVECTOR sp10;
    int i;
    int var_v0;

    D_800F196C = 9;
    cameraMode = 1;
    func_8006EF10();
    D_800F1910.unk0 = arg0;
    vs_battle_getActorPosition(arg1, &D_800F1910.unk4);
    D_800F1910.unk10 = arg1;

    for (i = 0; i < 16; ++i) {
        func_8009E5C4(i);
    }

    var_v0 = arg0->unk0.unk0;
    sp10.vx = (var_v0 << 7) + 0x40;
    var_v0 = arg0->unk0.unk2;
    sp10.vz = (var_v0 << 7) + 0x40;
    func_8009E070(0, &sp10, 1);
    D_800F19CC->unk4 = 0;
    D_800F19CC->unk8.actionIndex = 0;
}

int func_80074120(void)
{
    SVECTOR sp10;

    sp10.vx = (u_short)D_800F1910.unk4.position.vx;
    sp10.vy = (u_short)D_800F1910.unk4.position.vy;
    sp10.vz = (u_short)D_800F1910.unk4.position.vz;

    if ((stepTowardTarget(&sp10, 0, 0x28) == 0)
        && (((vs_battle_getActorFlags(0) & 0x08000000) != 0))) {
        return 0;
    }
    return 1;
}

int func_8007418C(void)
{
    SVECTOR sp10;

    sp10.vx = (u_short)D_800F1910.unk4.position.vx;
    sp10.vy = (u_short)D_800F1910.unk4.position.vy;
    sp10.vz = (u_short)D_800F1910.unk4.position.vz;
    return stepTowardTarget(&sp10, 0, 0x28);
}

void func_800741D4(void)
{
    cameraMode = 2;
    if (D_800F196C == 8) {
        vs_gametime_vblanksPerFrame = 4;
        func_80073D30(D_800F1910.unk0, &D_800F1910.unk4, D_800F1910.unk10);
        return;
    }
    func_80073E30(D_800F1910.unk0, D_800F1910.unk10);
}

int func_8007424C(void)
{
    int ret = 0;
    if (vs_battle_getActorFlags(0) & 0x08000000) {
        ret = func_800CB45C() == 0;
    }
    return ret;
}

int func_80074294(void) { return D_800F1868 & 3; }

void func_800742A4(void)
{
    SVECTOR sp10;
    int v;

    cameraMode = 4;
    vs_gametime_vblanksPerFrame = 2;
    v = 7;
    sp10.vx = (D_800F1910.unk0->unk0.unk0 << v) + 0x40;
    sp10.vz = (D_800F1910.unk0->unk0.unk2 << v) + 0x40;
    func_8009E070(0, &sp10, 4);
    func_800CB50C();
}

void func_80074314(void)
{
    cameraMode = 4;
    vs_gametime_vblanksPerFrame = 2;
    func_800CB50C();
    func_8008DEAC(&D_800F1910.unk0->unk0, 1);
    func_800E68EC(D_800F1910.unk0->unk0.unk0, D_800F1910.unk0->unk0.unk2);
}

int func_80074374(void)
{
    SVECTOR sp10;
    vs_ActorPosition sp18;
    int temp_s0;

    vs_battle_getActorPosition(0, &sp18);
    sp10.vx = sp18.position.vx;
    sp10.vz = sp18.position.vz;
    sp10.vy = sp18.position.vy - 0x5A;
    temp_s0 = stepTowardTarget(&sp10, 1, 0x28);

    if (func_8009E480() != 0) {
        return 0;
    }
    return temp_s0;
}

void func_800743E0()
{
    int temp_v1 = D_800F1910.unk0->keyOrSigil;
    int arg1;

    cameraMode = 3;

    if (temp_v1 != 0) {
        switch (temp_v1) {
        case 1:
            arg1 = 2;
            break;
        case 2:
            arg1 = 1;
            break;
        case 3:
            arg1 = 3;
            break;
        }
        displaySceneMessage(arg1, D_800F1910.unk0->unkE, 1);
        func_8006C2FC();
    } else {
        short temp_v1_2 = D_800F1910.unk0->unk10;
        if (temp_v1_2 < 0x40) {
            func_800CB18C((vs_Loot*)(D_800F1910.unk0 + 1));
        } else {
            func_800CB1C0(temp_v1_2 - 0x40);
        }
        func_8006C39C();
    }
}

int func_800744B8(void)
{
    vs_MenuResult* temp_v0;

    if (D_800F1910.unk0->keyOrSigil != 0) {
        if (func_800CB45C() != 0) {
            return 1;
        }
        func_8006C40C();
        return 0;
    }
    updateMenu();
    temp_v0 = getMenuResult();
    if (temp_v0->state == menuResultStateOpen) {
        return 1;
    }
    if (temp_v0->result != 0) {
        vs_battle_setStateFlag((D_800F1910.unk0->unk10 + 0x3C0), 1);
    } else {
        func_8008D5FC(D_800F1910.unk0);
    }
    freeMenuItems();
    func_8006C40C();
    return 0;
}

void func_80074580(void)
{
    if (vs_main_projectionDistance < 272) {
        vs_battle_setActorFlags(
            0, vs_battle_getActorFlags(0) & ~vsBattleActorFlagVisible);
    }

    if (stepCameraTransition() != 0) {
        cameraMode = 1;
        renderAllGeometry = 1;
        firstPersonRendering = 1;
        clearCulledGeometry();
    }
}

void checkFirstPersonViewExit(void)
{
    vs_ActorPosition sp10;

    if (!(vs_main_buttonsPressed.all & (PADRdown | PADj | PADstart))) {
        return;
    }

    cameraMode = 2;
    renderAllGeometry = 0;
    firstPersonRendering = 0;

    vs_battle_getActorPosition(0, &sp10);
    updateCulledGeometry(0, &sp10.tile);
    syncCameraAnglesFromPosition(&vs_battle_cameraTransition->toSpherical);

    if ((vs_battle_cameraTransition->toSpherical.values.yaw
            - (vs_battle_cameraTransition->toSpherical.values.yaw
                - (vs_battle_cameraTransition->toSpherical.values.yaw % 512)))
        > 0x100) {
        vs_battle_cameraTransition->toSpherical.values.yaw =
            (vs_battle_cameraTransition->toSpherical.values.yaw & ~0x1FF) + 0x200;
    } else {
        vs_battle_cameraTransition->toSpherical.values.yaw =
            vs_battle_cameraTransition->toSpherical.values.yaw & ~0x1FF;
    }

    vs_battle_cameraTransition->fromSpherical.delta.yaw = 0;
    vs_battle_cameraTransition->fromSpherical.values.yaw =
        vs_battle_cameraTransition->toSpherical.values.yaw;

    vs_battle_cameraTransition->toSpherical = vs_battle_cameraTransition->fromSpherical;

    vs_battle_cameraTransition->toNearClip = vs_battle_cameraTransition->fromNearClip;
    vs_battle_cameraTransition->toProjectionDistance =
        vs_battle_cameraTransition->fromProjectionDistance;
    vs_battle_cameraTransition->toFarClip = vs_battle_cameraTransition->fromFarClip;
    computeSphericalOffset(&vs_battle_cameraTransition->fromCameraState.position,
        &vs_battle_cameraTransition->fromCameraState.lookAt,
        &vs_battle_cameraTransition->toSpherical.values);
    computeCameraTransition(&vs_battle_cameraTransition->fromCameraState.position);
}

void func_80074744(void)
{
    if (vs_main_projectionDistance > 272) {
        vs_battle_setActorFlags(0, vs_battle_getActorFlags(0) | vsBattleActorFlagVisible);
    }
    if (stepCameraTransition() != 0) {
        endBattleCameraTransition();
    }
}

int func_80074798(vs_ActorPosition* arg0, u_char* arg1)
{
    int var_v1 = (arg0->position.pad + 0x200) & 0xFFF;
    if (var_v1 < 0) {
        var_v1 += 0x3FF;
    }
    arg1[0] = arg0->tile.x;
    arg1[2] = arg0->tile.z;
    arg1[1] = arg0->tile.surface;

    var_v1 = var_v1 >> 0xA;
    switch (var_v1) {
    case 0:
        --arg1[2];
        break;
    case 1:
        --arg1[0];
        break;
    case 2:
        ++arg1[2];
        break;
    default:
        ++arg1[0];
        break;
    }
    return var_v1;
}

int func_80074860(int arg0)
{
    vs_ActorPosition sp10;
    u_char sp20[4];

    vs_battle_getActorPosition(arg0, &sp10);
    func_80074798(&sp10, sp20);
    return requestEvent(eventTriggerInteract, 0, (int)sp20, 1) == eventRequestMade;
}

MpdRoomSectionA* func_800748B8(int arg0)
{
    vs_ActorPosition sp10;
    u_char sp20[4];
    MpdRoomSectionA* temp_s1;
    u_char* s0 = sp20;

    vs_battle_getActorPosition(arg0, &sp10);
    func_80074798(&sp10, sp20);
    temp_s1 = func_8008BC04(s0[0], s0[2], s0[1]);
    if (((((getTerrainHeight((s0[0] << 7) | 0x40, (s0[2] << 7) | 0x40) << 0x11) >> 0x11)
             - sp10.position.vy)
            + 0x3F)
        >= 0x7FU) {
        temp_s1 = NULL;
    }
    return temp_s1;
}

MpdRoomSection13* func_80074950(int arg0)
{
    vs_ActorPosition sp10;
    u_char sp20[4];
    MpdRoomSection13* temp_v0;
    int temp_s2;
    u_char* s1 = sp20;

    vs_battle_getActorPosition(arg0, &sp10);
    temp_s2 = func_80074798(&sp10, sp20);
    temp_v0 = func_8008D508(s1[0], s1[2], s1[1]);

    if ((temp_v0 != NULL) && (temp_v0->unk12 == temp_s2)) {
        if (!getStateFlag((temp_v0->unk10 + 0x3C0))) {
            int v = ((getTerrainHeight((s1[0] << 7) | 0x40, (s1[2] << 7) | 0x40) << 0x11)
                        >> 0x11)
                  + 0x60;
            if (sp10.position.vy == v) {
                return temp_v0;
            }
        }
    }
    return NULL;
}

int func_80074A20(int arg0)
{
    int ret;

    func_800E6700(arg0);
    ret = 0;

    if (vs_battle_actors[arg0] != NULL) {
        vs_battle_actors[arg0]->commandState = commandStateNone;
        if (vs_battle_actors[arg0]->stats->currentHp == 0) {
            func_80095B7C(arg0, 0);
            vs_battle_actors[arg0]->commandState = commandStateDormant;
            if (vs_battle_actors[arg0]->scriptedDefeat == 0) {
                startActorDeath(arg0, &D_800F19CC->unk29A0.unk8.vec, 1);
                setActorInactiveFlag(arg0, 1);
                if ((vs_battle_actors[arg0]->spawnIndex != actorSpawnIndexNone)
                    || (arg0 == 0)) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

static void updateCulledGeometry(int arg0, vs_TilePosition* arg1)
{
    u_int temp_v0;
    int var_a2;
    char var_a0;
    char var_a1;

    temp_v0 = vs_battle_getActorFlags(arg0) & 0x70000;
    var_a0 = 0;
    if (temp_v0 != 0) {
        var_a1 = 0;
        var_a2 = temp_v0 >> 0x10;
    } else {
        var_a0 = arg1->x;
        var_a1 = arg1->z;
        var_a2 = arg1->surface;
    }
    if (getRoomTile(var_a0, var_a1, var_a2)->unk0_18 & 1) {
        cullGeometryForView(arg1->x, arg1->z, arg1->surface,
            vs_battle_cameraCurrentSpherical.initialDistance == 0x900);
        return;
    }
    clearCulledGeometry();
}

int func_80074BAC(int actorSlot, vs_ActorPosition* position)
{
    vs_ActorPosition* coordinates = position;
    int flags = vs_battle_getActorFlags(actorSlot);
    u_int cellIndex;
    int actorOffset;
    int result = 0;
    MpdTile* cell;
    vs_Actor* actor;
    int layer = (u_int)flags >> 14;

    layer &= 1;
    cellIndex = flags & 0x70000;

    if (cellIndex != 0) {
        cell = getRoomTile(0, 0, cellIndex >> 16);
    } else {
        cell = getRoomTile(
            coordinates->tile.x, coordinates->tile.z, coordinates->tile.surface);
    }

    if (vs_battle_screenTransitionStep != 0) {
        return 0;
    }

    if (flags & 0x1000000) {
        return 0;
    }

    actorOffset = actorSlot * sizeof(*vs_battle_actors);
    actor = *(vs_Actor**)((char*)vs_battle_actors + actorOffset);

    if (coordinates->tile.x != actor->currentTile.x
        || coordinates->tile.surface != actor->currentTile.surface
        || coordinates->tile.z != actor->currentTile.z
        || layer != actor->currentTile.extra || (flags & 0x70000)) {
        if (D_800F196C != 3) {
            MpdRoomSection9* trigger;

            if (cell->unk0_13
                && requestEvent(eventTriggerStep, 0, 0, 0) == eventRequestMade) {
                func_80073898();
                actor->currentTile = coordinates->tile;
                actor->currentTile.extra = layer;

                if (cell->unk0_16) {
                    trigger = func_8008D438(coordinates->tile.x, coordinates->tile.z,
                        coordinates->tile.surface);

                    if (trigger != NULL && trigger->unk6 == 16) {
                        func_8006F4B0(position);
                    }
                }

                func_800A0ABC(actorSlot);
                return 1;
            }

            if (cell->unk0_16 && !(flags & 0x504000)) {
                trigger = func_8008D438(
                    coordinates->tile.x, coordinates->tile.z, coordinates->tile.surface);

                if (trigger != NULL) {
                    if (trigger->unk6 != 16) {
                        func_80073F7C((MpdRoomSectionA*)trigger, position, actorSlot);
                        actor->currentTile = coordinates->tile;
                        actor->currentTile.extra = layer;
                        return 1;
                    }

                    func_8006F4B0(position);
                }
            }

            if (cell->unk0_14 && !(flags & 0x4000)) {
                D_800F1D08_t* doors;
                int i;

                cellIndex = flags & 0x70000;

                if (cellIndex != 0) {
                    if (flags & 0x20000000) {
                        doors = NULL;
                    } else {
                        doors = findDoorsAtTile(0, 0, cellIndex >> 16);
                    }
                } else {
                    doors = findDoorsAtTile(coordinates->tile.x, coordinates->tile.z,
                        coordinates->tile.surface);
                }

                if (doors != NULL) {
                    for (i = 0; i < doors->count; ++i) {
                        vs_Warp* door = doors->values[i];

                        if (getStateFlag(door->unlockFlag) < door->unlockValue) {
                            continue;
                        }

                        if (door->zndId == zoneContext.zndId) {
                            warpToMap(door, 0, 8);
                        } else {
                            warpToZone(door, 0, 8);
                        }

                        func_800A0ABC(actorSlot);
                        func_8008B8F8((void*)doors->values[i]);
                        return 1;
                    }
                }
            }
        }

        if (!(flags & 0x104000)) {
            actor->currentTile = coordinates->tile;
        }

        actor->currentTile.extra = layer;
    }

    if (result == 0 && cell->unk0_17 && position->position.vy >= 17) {
        vs_Warp destination;

        flags = func_8008D418();

        if ((u_int)(flags + 1) >= 2) {
            destination.zndId = flags / 65536;
            destination.mpdId = flags % 65536;
            destination.x = destination.triggerTile.x = coordinates->tile.x;
            destination.z = destination.triggerTile.z = coordinates->tile.z;
            destination.triggerTile.surface = coordinates->tile.surface;
            destination.triggerTile.arrivalSurface = 7;
            destination.facing = coordinates->tile.extra >> 6;
            destination.walkForward = 0;
            destination.faceCamera = 0;

            if (destination.zndId == zoneContext.zndId) {
                warpToMap(&destination, 0, 8);
            } else {
                warpToZone(&destination, 0, 8);
            }

            func_800A0ABC(actorSlot);
            func_8008B8F8(NULL);
            return 0;
        }

        if (actor->stats->currentHp <= 20) {
            if (actor->stats->currentHp != 0) {
                func_80093B68(actor->stats->actorSlot, 0, 0x80000014, 0);
            }

            actor->stats->currentHp = 0;
            func_80074A20(actor->stats->actorSlot);
            return 1;
        }

        actor->stats->currentHp -= 20;
        vs_battle_setDoorEntered();
        warpToMap(&vs_battle_spawnPoint, 0, 8);
        func_80093B68(actor->stats->actorSlot, 0, 0x80000014, 0);
        func_800A0ABC(actorSlot);
        func_8008B8F8((void*)&vs_battle_spawnPoint);
        return 1;
    }

    return 0;
}

int func_800751B8(int arg0, vs_ActorPosition* arg1)
{
    MpdRoomSection9* temp_v0_2;
    MpdTile* temp_s4;
    int temp_s3;
    u_int temp_a2;
    u_int temp_v0;
    vs_Actor* temp_s0;
    vs_ActorPosition* s2 = arg1;
    UNUSED int _[4];

    temp_v0 = vs_battle_getActorFlags(arg0);
    temp_a2 = temp_v0 & 0x70000;
    temp_s3 = (temp_v0 >> 0xE);
    temp_s3 &= 1;

    if (temp_a2 != 0) {
        temp_s4 = getRoomTile(0, 0, temp_a2 >> 0x10);
    } else {
        temp_s4 = getRoomTile(arg1->tile.x, arg1->tile.z, arg1->tile.surface);
    }

    if (vs_battle_screenTransitionStep == 0) {
        if (!(temp_v0 & 0x01000000)) {
            temp_s0 = vs_battle_actors[arg0];

            if (s2->tile.x != temp_s0->currentTile.x
                || s2->tile.surface != temp_s0->currentTile.surface
                || s2->tile.z != temp_s0->currentTile.z
                || temp_s3 != temp_s0->currentTile.extra || (temp_v0 & 0x70000)) {
                if (D_800F196C != 3) {
                    if (temp_s4->unk0_16) {
                        if (!(temp_v0 & 0x16704000)) {
                            temp_v0_2 =
                                func_8008D438(s2->tile.x, s2->tile.z, s2->tile.surface);
                            if ((temp_v0_2 != NULL) && (temp_v0_2->unk6 != 0x10)) {
                                func_80073F7C((MpdRoomSectionA*)temp_v0_2, arg1, arg0);
                                memcpy(&temp_s0->currentTile, &s2->tile,
                                    sizeof temp_s0->currentTile);
                                temp_s0->currentTile.extra = temp_s3;
                                return 3;
                            }
                        }
                    }
                }
                if (!(temp_v0 & 0x504000)) {
                    memcpy(&temp_s0->currentTile, &s2->tile, sizeof temp_s0->currentTile);
                }
                temp_s0->currentTile.extra = temp_s3;
            }
            if ((temp_s4->unk0_17)) {
                if (arg1->position.vy >= 0x11) {
                    vs_battle_actors[arg0]->stats->currentHp = 0;
                    func_800792E4(0, arg0, 0);

                    if (requestEvent(eventTriggerInteract | eventTriggerDefeat, 0, 0, 0)
                        == eventRequestMade) {
                        return 1;
                    }
                    return 2;
                }
            }
        }
    }
    return 0;
}

void func_800753F8(vs_Actor* arg0, SVECTOR* arg1)
{
    if (arg0->commandArgs.nudge.x < 0) {
        if (arg0->commandArgs.nudge.x >= -0x7FFF) {
            arg1->vx = arg0->commandArgs.nudge.x / ONE;
            arg0->commandArgs.nudge.x = 0;
        } else {
            arg1->vx = -8;
            arg0->commandArgs.nudge.x += 0x8000;
        }
    } else if (arg0->commandArgs.nudge.x <= 0x7FFF) {
        arg1->vx = arg0->commandArgs.nudge.x / ONE;
        arg0->commandArgs.nudge.x = 0;
    } else {
        arg1->vx = 8;
        arg0->commandArgs.nudge.x -= 0x8000;
    }

    if (arg0->commandArgs.nudge.z < 0) {
        if (arg0->commandArgs.nudge.z >= -0x7FFF) {
            arg1->vz = arg0->commandArgs.nudge.z / ONE;
            arg0->commandArgs.nudge.z = 0;
        } else {
            arg1->vz = -8;
            arg0->commandArgs.nudge.z += 0x8000;
        }
    } else if (arg0->commandArgs.nudge.z <= 0x7FFF) {
        arg1->vz = arg0->commandArgs.nudge.z / ONE;
        arg0->commandArgs.nudge.z = 0;
    } else {
        arg1->vz = 8;
        arg0->commandArgs.nudge.z -= 0x8000;
    }

    if (arg0->commandArgs.nudge.y < 0) {
        if (arg0->commandArgs.nudge.y >= -0x7FFF) {
            arg1->vy = arg0->commandArgs.nudge.y / ONE;
            arg0->commandArgs.nudge.y = 0;
        } else {
            arg1->vy = -8;
            arg0->commandArgs.nudge.y += 0x8000;
        }
    } else if (arg0->commandArgs.nudge.y <= 0x7FFF) {
        arg1->vy = arg0->commandArgs.nudge.y / ONE;
        arg0->commandArgs.nudge.y = 0;
    } else {
        arg1->vy = 8;
        arg0->commandArgs.nudge.y -= 0x8000;
    }
}

int func_80075554(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        SVECTOR offset;
        vs_ActorPosition position;
        vs_ActorPosition target;
        int state;
        vs_Actor* actor = vs_battle_actors[i];
        int angle;

        if (actor == NULL || (vs_battle_getActorFlags(i) & 0x1000000)) {
            continue;
        }

        if (actor->role != actorRoleEngagedEnemy && actor->role != actorRoleFriendly
            && D_800F196C != 3) {
            continue;
        }

        if (actor->commandState == commandStateExecuting) {
            state = actor->commandState;

            switch (actor->command) {
            case actorCommandWalk:
            case actorCommandRun:
            case actorCommandMoveToTile:
            case 12: // Unused
            case actorCommandHoverToTile:
            case actorCommandMoveAtSpeed:
            case actorCommandFlyToTile:
                if (!(vs_battle_getActorFlags(i) & 0x4000)) {
                    state = 0;
                }

                break;
            case actorCommandNudge:
                func_800753F8(actor, &offset);
                func_800B6500(i, &offset);
                state = ((actor->commandArgs.nudge.x | actor->commandArgs.nudge.z
                             | (vs_battle_getActorFlags(i) & 0x4000))
                            != 0)
                     << 6;
                break;
            case actorCommandTeleportToTile:
                if (!(vs_battle_getActorFlags(i) & 0x12000000)) {
                    state = 0;
                }

                break;
            case actorCommandRouse:
            case actorCommandLand:
            case actorCommandTakeOff:
                if (!(vs_battle_getActorFlags(i) & 0x4000000)) {
                    state = 0;
                }

                break;
            default:
                vs_main_nop9(0xC1, 0);
                break;
            }

            actor->commandState = state;

            if (D_800F196C == 3) {
                func_800A4E68(i);
            }

            continue;
        }

        if (actor->commandState != commandStatePending) {
            continue;
        }

        vs_battle_getActorPosition(i, &position);

        if (actor->sfxRequest) {
            func_800AE4FC((vs_ShpModel*)actor->entity, actor->sfxRequest);
        }

        switch (actor->readyIndicatorRequest) {
        case actorReadyIndicatorShow:
            func_8006D028(i, 0);
            break;
        case actorReadyIndicatorHide:
            func_8006D064();
            break;
        }

        actor->readyIndicatorRequest = actorReadyIndicatorNone;

        switch (actor->command) {
        case actorCommandWait:
            state = 0;
            break;
        case actorCommandIdle:
            if (actor->targetActorSlot >= actorNone) {
                func_8009E614(i);
            } else {
                func_8009E5C4(i);
            }

            state = 0;
            break;
        case actorCommandTurn:
            setActorLook(i, -4, NULL, 0);
            func_800B6634(i, actor->commandArgs.turn.facing);
            state = 0;
            break;
        case actorCommandTurnAndLook:
            offset.vx = 0;
            offset.vy = actor->commandArgs.turn.facing;
            setActorLook(i, -3, &offset, -1);
            func_800B668C(
                i, actor->commandArgs.turn.facing, actor->commandArgs.turn.step);
            state = 0;
            break;
        case actorCommandMoveAtSpeed:
            setActorLook(i, -2, NULL, -1);

            if (actor->targetActorSlot >= actorNone) {
                func_800B64CC(i, actor->commandArgs.walk.direction,
                    actor->commandArgs.walk.speed << 12,
                    actor->commandArgs.walk.direction);
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
                func_800B64CC(i, actor->commandArgs.walk.direction,
                    actor->commandArgs.walk.speed << 12, angle);
            }

            state = ((vs_battle_getActorFlags(i) & 0x4000) != 0) << 6;
            break;
        case actorCommandWalk:
            setActorLook(i, -2, NULL, -1);

            if (actor->stats->runType == 2) {
                state = actor->stats->runSpeed << 12;
            } else if (actor->stats->runType == 0x40) {
                state = actor->stats->runSpeed << 12;
            } else {
                state = actor->stats->walkSpeed << 12;
            }

            if (actor->targetActorSlot < actorNone) {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
                func_800B64CC(i, actor->commandArgs.walk.direction, state, angle);
            } else {
                func_800B64CC(i, actor->commandArgs.walk.direction, state,
                    actor->commandArgs.walk.direction);
            }

            state = ((vs_battle_getActorFlags(i) & 0x4000) != 0) << 6;
            break;
        case actorCommandRun:
            setActorLook(i, -2, NULL, -1);

            if (actor->stats->runType == 4) {
                state = actor->stats->runSpeed << 12;
            } else if (actor->stats->runType == 0x80) {
                state = actor->stats->runSpeed << 12;
            } else {
                state = actor->stats->walkSpeed << 12;
            }

            func_800B64CC(i, actor->commandArgs.walk.direction, state,
                actor->commandArgs.walk.direction);
            state = ((vs_battle_getActorFlags(i) & 0x4000) != 0) << 6;
            break;
        case actorCommandMoveToTile:
        case 12:
        case actorCommandHoverToTile:
        case actorCommandFlyToTile:
            setActorLook(i, -2, NULL, -1);
            target.position.vx = (actor->commandArgs.tileMove.tile.x << 7) + 64;
            target.position.vz = (actor->commandArgs.tileMove.tile.z << 7) + 64;
            angle = ratan2(target.position.vx - position.position.vx,
                        target.position.vz - position.position.vz)
                  + 0x800;

            switch (actor->command) {
            case actorCommandMoveToTile:
            case 12:
                func_800B63AC(i, &actor->commandArgs.tileMove.tile,
                    actor->commandArgs.tileMove.speed, angle);
                break;
            case actorCommandFlyToTile:
                func_800B6438(i, &actor->commandArgs.tileMove.tile,
                    actor->commandArgs.tileMove.speed, angle);
                break;
            case actorCommandHoverToTile:
                func_800B6404(i, &actor->commandArgs.tileMove.tile,
                    actor->commandArgs.tileMove.speed, angle);
                break;
            }

            state = commandStateExecuting;
            break;
        case actorCommandNudge:
            func_800753F8(actor, &offset);
            func_800B6500(i, &offset);
            state = ((actor->commandArgs.nudge.x | actor->commandArgs.nudge.z
                         | (vs_battle_getActorFlags(i) & 0x4000))
                        != 0)
                 << 6;
            break;
        case actorCommandTeleportToTile:
            setActorLook(i, -2, NULL, -1);

            if (actor->targetActorSlot >= actorNone) {
                angle = position.position.pad;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2((target.tile.x - actor->commandArgs.teleport.tile.x) << 12,
                            (target.tile.z - actor->commandArgs.teleport.tile.z) << 12)
                      + 0x800;
            }

            func_800B6580(i, &actor->commandArgs.teleport.tile, angle);
            state = commandStateExecuting;
            break;
        case actorCommandFlySlow:
            setActorLook(i, -2, NULL, -1);

            if (actor->stats->runType == 0x10) {
                state = actor->stats->runSpeed << 12;
            } else {
                state = actor->stats->walkSpeed << 12;
            }

            VectorNormalSS(&actor->commandArgs.direction, &offset);

            if (actor->targetActorSlot >= actorNone) {
                angle = ratan2(offset.vx, offset.vz) + 0x800;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
            }

            func_800B653C(i, &offset, state, angle);
            state = 0;
            break;
        case actorCommandFlyFast:
            setActorLook(i, -2, NULL, -1);

            if (actor->stats->runType == 0x20) {
                state = actor->stats->runSpeed << 12;
            } else {
                state = actor->stats->walkSpeed << 12;
            }

            VectorNormalSS(&actor->commandArgs.direction, &offset);

            if (actor->targetActorSlot >= actorNone) {
                angle = ratan2(offset.vx, offset.vz) + 0x800;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
            }

            func_800B653C(i, &offset, state, angle);
            state = 0;
            break;
        case actorCommandMoveToPoint:
            offset.vx = actor->commandArgs.point.x / ONE - position.position.vx;
            offset.vy = actor->commandArgs.point.y / ONE - position.position.vy;
            offset.vz = actor->commandArgs.point.z / ONE - position.position.vz;

            if (actor->targetActorSlot >= actorNone) {
                angle = ratan2(offset.vx, offset.vz) + 0x800;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
            }

            func_800B6530(i, &offset, angle);
            state = 0;
            break;
        case actorCommandTurnHead:
            func_800B64CC(i, position.position.pad, 0, position.position.pad);
            offset.vy = actor->commandArgs.head.yaw;
            offset.vx = 0;
            setActorLook(i, -4, &offset, actor->commandArgs.head.speed);
            state = 0;
            break;
        case actorCommandSnapHead:
            func_800B64CC(i, position.position.pad, 0, position.position.pad);
            offset.vy = actor->commandArgs.head.yaw;
            offset.vx = 0;
            setActorLook(i, -4, &offset, ONE);
            state = 0;
            break;
        case actorCommandTakeOff:
            if (actor->targetActorSlot >= actorNone) {
                offset.vx = actor->commandArgs.position.vx / ONE - position.position.vx;
                offset.vy = actor->commandArgs.position.vy / ONE - position.position.vy;
                offset.vz = actor->commandArgs.position.vz / ONE - position.position.vz;
                angle = ratan2(offset.vx, offset.vz) + 0x800;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
            }

            func_800B65F4(i, &actor->commandArgs.position, angle);
            state = commandStateExecuting;
            break;
        case actorCommandLand:
            if (actor->targetActorSlot >= actorNone) {
                offset.vx = actor->commandArgs.tileMove.tile.x / ONE - position.tile.x;
                offset.vy = actor->commandArgs.tileMove.tile.surface / ONE
                          - position.tile.surface;
                offset.vz = actor->commandArgs.tileMove.tile.z / ONE - position.tile.z;
                angle = ratan2(offset.vx, offset.vz) + 0x800;
            } else {
                vs_battle_getActorPosition(actor->targetActorSlot, &target);
                angle = ratan2(target.position.vx - position.position.vx,
                            target.position.vz - position.position.vz)
                      + 0x800;
            }

            func_800B65E8(i, &actor->commandArgs.tileMove, angle);
            state = commandStateExecuting;
            break;
        case actorCommandRouse:
            func_800A2574(i, position.position.pad);
            state = commandStateExecuting;
            break;
        case actorCommandStop:
            if (!(vs_battle_getActorFlags(i) & 0x200000)) {
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = 0;
                func_800B6500(i, &offset);
            }

            state = 0;
            break;
        case actorCommandAction:
            setActorLook(i, -2, NULL, -1);
            state = actor->stats
                        ->limbActions[actor->commandArgs.limbAction.limb]
                                     [actor->commandArgs.limbAction.actionSlot]
                        .actionId;

            if (state == 0) {
                state = 1;
            }

            func_80072EC4(actor->slot, state);
            state = (D_800F19CC->unk298C == 0xFF) << 3;
            break;
        default:
            state = 0;
            break;
        }

        actor->commandState = state;

        if (D_800F196C != 3) {
            int result = func_800751B8(i, &position);

            if (result != 0) {
                return result;
            }
        } else {
            func_800A4E68(i);
        }
    }

    return 0;
}

void func_800760CC(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    u_int temp_s3;

    temp_s3 = arg1 - 16;
    SetGeomOffset(arg0 / 2, ((int)(temp_s3 + (temp_s3 >> 0x1F)) >> 1) + 0x10);
    SetGeomScreen(arg2);
    SetDefDrawEnv(vs_main_drawEnv, 0, 0, arg0, temp_s3);
    SetDefDispEnv(vs_main_dispEnv, arg0, 0, arg0, temp_s3);
    SetDefDrawEnv(&vs_main_drawEnv[1], arg0, 0, arg0, temp_s3);
    SetDefDispEnv(&vs_main_dispEnv[1], 0, 0, arg0, temp_s3);
    setRECT(&vs_main_dispEnv[0].screen, 0, 8, 256, 224);
    setRECT(&vs_main_dispEnv[1].screen, 0, 8, 256, 224);
    vs_main_screenX = 0;
    vs_main_screenY = 0;
    vs_main_screenWidth = arg0;
    vs_main_screenHeight = temp_s3;
    vs_main_drawEnv[1].dtd = 1;
    vs_main_drawEnv[0].dtd = 1;
    vs_main_drawEnv[1].dfe = 0;
    vs_main_drawEnv[0].dfe = 0;
    vs_main_drawEnv[1].isbg = 0;
    vs_main_drawEnv[0].isbg = 0;
    setRGB0(&vs_main_drawEnv[0], arg3, arg4, arg5);
    setRGB0(&vs_main_drawEnv[1], arg3, arg4, arg5);
    PutDispEnv(&vs_main_dispEnv[vs_main_frameBuf]);
    PutDrawEnv(&vs_main_drawEnv[vs_main_frameBuf]);
}

int func_8007629C(u_long* otag)
{
    int ret;
    u_int temp_a0;

    vs_main_frameBuf = vs_main_frameBuf == 0;

    vs_main_getRand(0);
    SetGeomOffset(160, 112);
    DrawSync(0);

    ret = vs_main_gametimeUpdate(vs_gametime_vblanksPerFrame);

    if (vs_main_debugPause != 0) {
        while (1) {
            vs_main_gametimeUpdate(2);

            vs_main_buttonsState = (u_short)vs_main_updatePadState(0, *vs_main_padBuffer);
            vs_main_buttonsState |= vs_main_updatePadState(16, vs_main_padBuffer[1])
                                 << 16;

            vs_main_padConnect(0, vs_main_padBuffer[0]);
            vs_main_padConnect(16, vs_main_padBuffer[1]);

            vs_main_buttonsPressed.all =
                ~vs_main_buttonsPreviousState & vs_main_buttonsState;
            temp_a0 = vs_main_buttonsPressed.all >> 16;
            vs_main_buttonsReleased =
                vs_main_buttonsPreviousState & ~vs_main_buttonsState;
            vs_main_buttonsPreviousState = vs_main_buttonsState;

            if (temp_a0 & PADstart) {
                vs_main_debugPause ^= 1;
            }

            if ((temp_a0 & PADselect) || (vs_main_debugPause == 0)) {
                break;
            }
        }
    }

    PutDispEnv(&vs_main_dispEnv[vs_main_frameBuf]);
    PutDrawEnv(&vs_main_drawEnv[vs_main_frameBuf]);
    vs_main_commitClut();
    DrawOTag(otag);
    FntFlush(-1);

    return ret;
}

void func_8007647C(int arg0, int arg1)
{
    int i;

    vs_Actor* temp_s1 = vs_battle_actors[arg0];
    vs_ActorStats* stats = temp_s1->stats;

    vs_main_bzero(stats, sizeof *stats);

    stats->maxHp = 1;
    stats->currentHp = 1;

    // BUG: Performs a fixed size string copy on a variable width string.
    for (i = 0; i < 24; ++i) {
        temp_s1->stats->name[i] =
            ((char*)&vs_main_actorNames[VS_vs_main_actorNames_OFFSET_cube])[i];
    }

    switch (arg1 & 0xFF) {
    case cubeCounter:
        stats->isIndestructible = 1;
        func_80095B7C(arg0, 8);
        break;
    case cubePush:
        /* fallthrough */
    case cubeCarry:
        stats->isIndestructible = 0;
        break;
    default:
        stats->isIndestructible = 1;
    }
    temp_s1->spawnIndex = actorSpawnIndexNone;
    temp_s1->weaponKillCredited = 0;
    temp_s1->defeated = 0;
    stats->actorSlot = actorSlotNonCombatant;
}

vs_Actor* func_800765B0(
    int index, int cubeType, vs_TilePosition* arg2, int material, int arg4)
{
    vs_ObjectData objData;
    int i;
    int var_v1_2;
    CubeActor* temp_v0;

    if (index == actorSlotNone) {
        for (i = 2; i < 16; ++i) {
            if (vs_battle_actors[i] == NULL) {
                index = i;
                break;
            }
        }
        if (i >= 16) {
            vs_main_nop10(0x86, 0);
            return NULL;
        }
    }

    if (vs_battle_actors[index] == NULL) {
        temp_v0 = vs_main_allocHeap(sizeof *temp_v0);
        vs_main_bzero(temp_v0, sizeof temp_v0->actor + sizeof temp_v0->stats);
        temp_v0->actor.stats = &temp_v0->stats;
        temp_v0->actor.entity = &temp_v0->cube.unk0;
        temp_v0->actor.shpId = 0xFE;
        temp_v0->actor.role = actorRoleModelOnly;
        temp_v0->actor.modelType = actorModelCube;
        temp_v0->actor.slot = index;
        temp_v0->actor.nextCombatant = NULL;
        temp_v0->actor.scriptedDefeat = 0;
        objData.dataType = objectDataCube;
        objData.index = index;
        objData.unkC = *arg2;
        objData.unkC.surface &= 1;
        var_v1_2 = cubeType;
        objData.unk4 = temp_v0->actor.entity;
        objData.param.cubeType = cubeType;
        if (cubeType < 0) {
            var_v1_2 = cubeType + 0xFF;
        }
        objData.unk11 = var_v1_2 >> 8;
        objData.material = material;
        objData.variant = arg2->surface >> 4;

        vs_battle_populateDataSlot(&objData);

        while (vs_battle_getEmptyObjectDataSlot() != 0) {
            vs_battle_processObjectDataQueue();
            vs_main_gametimeUpdate(0);
        }

        vs_battle_actors[index] = &temp_v0->actor;

        func_8007647C(index, cubeType);
        func_800E6178(&temp_v0->actor, -1);
        vs_battle_setActorFlags(index, 0x1846);

        return &temp_v0->actor;
    }
    return NULL;
}

void func_80076784(int arg0, vs_ActorStats* stats, vs_CharInitData* init, int arg3)
{
    int j;
    int i;
    short var_s0;

    stats->actorSlot = arg0;

    for (i = 0; i < 24; ++i) {
        stats->name[i] = init->name[i];
    }

    var_s0 = init->hp;
    if (arg3 != 0) {
        var_s0 += -10 + vs_main_getRandSmoothed(21);
    }
    if (var_s0 < 0) {
        var_s0 = 0;
    } else if (var_s0 > 999) {
        var_s0 = 999;
    }

    stats->maxHp = var_s0;
    stats->currentHp = var_s0;
    stats->risk = 0;

    var_s0 = init->mp;
    if (var_s0 != 0) {
        if (arg3 != 0) {
            var_s0 += -10 + vs_main_getRandSmoothed(21);
        }
        if (var_s0 < 0) {
            var_s0 = 0;
        } else if (var_s0 > 999) {
            var_s0 = 999;
        }
    }

    stats->maxMp = var_s0;
    stats->currentMp = var_s0;

    var_s0 = init->strength;
    if (arg3 != 0) {
        var_s0 += -10 + vs_main_getRandSmoothed(21);
    }
    if (var_s0 < 0) {
        var_s0 = 0;
    } else if (var_s0 > 999) {
        var_s0 = 999;
    }

    stats->baseStrength = var_s0;
    stats->strength = var_s0;

    var_s0 = init->intelligence;
    if (arg3 != 0) {
        var_s0 += -10 + vs_main_getRandSmoothed(21);
    }
    if (var_s0 < 0) {
        var_s0 = 0;
    } else if (var_s0 > 999) {
        var_s0 = 999;
    }

    stats->baseIntelligence = var_s0;
    stats->intelligence = var_s0;

    var_s0 = init->agility;
    if (arg3 != 0) {
        var_s0 += -10 + vs_main_getRandSmoothed(21);
    }
    if (var_s0 < 0) {
        var_s0 = 0;
    } else if (var_s0 > 999) {
        var_s0 = 999;
    }

    stats->baseAgility = var_s0;
    stats->agility = var_s0;
    stats->walkType = init->walkType;
    stats->runType = init->runType;
    stats->walkSpeed = stats->baseWalkSpeed = (init->walkSpeed * 9) / 10;
    stats->runSpeed = stats->baseRunSpeed = (init->runSpeed * 9) / 10;
    stats->enemyClass = init->enemyClass;
    stats->reach = init->reach;
    stats->baseCooldown = init->baseCooldown;
    stats->movementLimbs[0] = init->movementLimbs[0];
    stats->movementLimbs[1] = init->movementLimbs[1];
    stats->defaultTargetLimb = init->defaultTargetLimb;
    stats->isIndestructible = 0;
    stats->isAnalyzed = 0;
    vs_battle_applyWeaponStats(&stats->weapon, &init->weapon);
    stats->currentRange.x = stats->weapon.range.x + stats->reach;
    stats->currentRange.y = stats->weapon.range.y + stats->reach;
    stats->currentRange.z = stats->weapon.range.z + stats->reach;
    stats->currentRange.angle = stats->weapon.range.angle;
    stats->currentRange.shape = 1;
    vs_battle_applyShieldStats(&stats->shield, &init->shield);
    applyAccessoryStats(&stats->accessory, &init->accessory);

    for (i = 0; i < 6; ++i) {
        stats->limbs[i].currentHp = stats->limbs[i].maxHp = init->limbs[i].hp;
        stats->limbs[i].evasionBonus = init->limbs[i].evasionBonus;

        j = findBoneIndex(arg0, i, 2);

        if (j >= 0) {
            stats->limbs[i].boneIndex = j;
            stats->limbs[i].nameIndex = func_800A1648(arg0, j, 0);
        } else {
            stats->limbs[i].nameIndex = 0;
            stats->limbs[i].boneIndex = 0;
        }

        stats->limbs[i].chainEvasion = init->limbs[i].chainEvasion;

        for (j = 0; j < 4; ++j) {
            stats->limbs[i].damageTypeValues[j] = init->limbs[i].damageTypeValues[j];
        }

        for (j = 0; j < 7; ++j) {
            stats->limbs[i].affinities[j] = init->limbs[i].affinities[j];
        }

        applyArmorStats(&stats->limbs[i].armor, &init->limbs[i].armor);
    }

    vs_battle_nop0(stats);

    for (i = 0; i < 6; ++i) {
        for (j = 0; j < 4; ++j) {
            stats->limbActions[i][j].actionId = init->limbs[i].actions[j].actionId;
            stats->limbActions[i][j].index = init->limbs[i].actions[j].index;
            stats->limbActions[i][j].spSeqId = init->limbs[i].actions[j].spSeqId;
            stats->limbActions[i][j].unk3 = 1;
        }
    }

    for (i = 0; i < 6; ++i) {
        for (j = 0; j < 6; ++j) {
            stats->dpSplash[i][j] = init->limbs[i].dpSplash[j];
        }
    }

    stats->immunities = init->immunities;
    {
        int v = 0x80000000;
        do {
            stats->statuses = 0;

            if (stats->immunities < 0) {
                stats->statuses = v;
            }
        } while (0);
    }

    for (i = 0; i < 5; ++i) {
        stats->statusTimers[i] = 0;
    }

    stats->cooldown = 0;
}

void func_80076D50(u_int actorSlot, int arg1, int arg2, int arg3, int arg4)
{
    vs_Actor* temp_s1 = vs_battle_actors[actorSlot];
    vs_ActorStats* stats = temp_s1->stats;

    temp_s1->slot = actorSlot;
    temp_s1->shpId = arg1;
    temp_s1->actorTypeId = 0;
    temp_s1->bladeWepId = arg2;
    temp_s1->shieldWepId = arg3;
    temp_s1->weaponDrawn = 0;

    switch (actorSlot) {
    case 0:
        temp_s1->role = actorRoleAshley;
        break;
    case 1:
        temp_s1->role = actorRoleFriendly;
        break;
    default:
        switch (arg4 & 3) {
        case 1:
            temp_s1->role = actorRoleEngagedEnemy;
            temp_s1->weaponDrawn |= 1;
            func_8009D934(actorSlot, 1, 0);
            break;
        case 0:
            temp_s1->role = actorRoleFriendly;
            break;
        case 2:
        case 3:
            temp_s1->role = actorRoleDisengaged;
            break;
        }
    }

    temp_s1->interactable = arg4 & 0x1C;
    temp_s1->currentTile.extra = 0;
    temp_s1->currentTile.z = 0;
    temp_s1->currentTile.surface = 0;
    temp_s1->currentTile.x = 0;
    temp_s1->disposition = actorDispositionDisengaged;
    temp_s1->commandState = commandStateNone;
    stats->maxHp = 100;
    stats->currentHp = 100;
    stats->maxMp = 100;
    stats->currentMp = 100;
    stats->risk = 0;
    stats->cooldown = 0;

    if (arg1 == 41) {
        stats->walkType = 16;
        stats->runType = 32;
    } else if (arg1 == 48) {
        stats->walkType = 2;
        stats->runType = 8;
    } else {
        stats->walkType = 2;
        stats->runType = 4;
    }

    stats->walkSpeed = 9;
    stats->runSpeed = 18;
    stats->weapon.cooldown = 20;
    stats->weapon.range.x = 5;
    stats->weapon.range.y = 4;
    stats->weapon.range.z = 5;
    stats->isIndestructible = 0;
    stats->weapon.range.angle = 0;
    temp_s1->spawnIndex = actorSpawnIndexNone;
    temp_s1->weaponKillCredited = 0;
    temp_s1->defeated = 0;
    stats->actorSlot = actorSlotNonCombatant;
}

void func_80076F24(
    int actorSlot, vs_CharInitData* arg1, int arg2, int arg3, int arg4, int arg5)
{
    int temp_v1;
    vs_Actor* temp_s0;
    vs_ActorStats* stats;

    temp_s0 = vs_battle_actors[actorSlot];
    temp_s0->slot = actorSlot;
    stats = temp_s0->stats;
    temp_s0->shpId = arg1->shpId;
    temp_s0->actorTypeId = arg1->actorTypeId;
    temp_s0->bladeWepId = arg2;
    temp_s0->shieldWepId = arg3;
    temp_s0->weaponDrawn = 0;

    switch (actorSlot) {
    case 0:
        temp_s0->role = actorRoleAshley;
        break;
    case 1:
        temp_v1 = actorRoleFriendly;
        temp_s0->role = temp_v1;
        break;
    default:
        switch (arg4 & 3) {
        case 1:
            temp_s0->role = actorRoleEngagedEnemy;
            temp_s0->weaponDrawn |= 1;
            func_8009D934(actorSlot, 1, 0);
            break;
        case 2:
        case 3:
            temp_s0->role = actorRoleDisengaged;
            break;
        case 0:
            temp_s0->role = actorRoleFriendly;
            break;
        }
    }

    if (arg4 & 0x80) {
        temp_s0->scriptedDefeat = 1;
    } else {
        temp_s0->scriptedDefeat = 0;
    }

    temp_s0->interactable = arg4 & 0x1C;
    temp_s0->commandState = commandStateNone;
    temp_s0->currentTile.extra = 0;
    temp_s0->currentTile.z = 0;
    temp_s0->currentTile.surface = 0;
    temp_s0->currentTile.x = 0;
    func_80076784(actorSlot, stats, arg1, arg5);
}

int func_80077078(vs_Actor* arg0, int index, int wepId, vs_TilePosition* arg3, int arg4)
{
    vs_ObjectData sp10;

    sp10.dataType = objectDataLoadShp;
    sp10.index = index;
    sp10.fileId = wepId;
    sp10.unkC = *arg3;
    sp10.unk4 = arg0->entity;
    if (arg4 & 0x80) {
        sp10.param.actorSlot = (arg4 & 0xF00) >> 8;
        sp10.unk11 = (arg4 & 0xF000) >> 0xC;
    } else {
        sp10.param.actorSlot = actorSlotNone;
    }
    sp10.variant = 0;
    sp10.material = 2;
    return vs_battle_populateDataSlot(&sp10);
}

void func_800770FC(UNUSED vs_Actor* arg0, int arg1)
{
    vs_ObjectData sp10;

    sp10.dataType = objectDataLoadSeq;
    sp10.index = arg1;
    sp10.fileId = 0;
    sp10.param.seqType = seqTypeActor;
    vs_battle_populateDataSlot(&sp10);
}

/**
 * Replaces one weapon model of an actor.
 * @param wepId Model id. 0 removes the current model and 0xFF leaves it unchanged.
 * @param isShield 0 = blade model, 1 = shield model.
 */
void setActorWeaponModel(
    vs_Actor* actor, int actorSlot, int wepId, int isShield, int material)
{
    vs_ObjectData sp10;

    if (wepId != 0xFF) {
        int temp_s0 = (actorSlot * 2) + isShield;
        vs_battle_unloadWep(temp_s0);
        if (wepId != 0) {
            sp10.dataType = objectDataLoadWep;
            sp10.index = temp_s0;
            sp10.fileId = wepId;
            sp10.unk4 = actor->attachmentBuffers[isShield];
            sp10.param.actorSlot = actorSlot;
            if (isShield == 0) {
                sp10.unk11 = 0xF0;
            } else {
                sp10.unk11 = 0xF1;
            }
            sp10.material = material;
            vs_battle_populateDataSlot(&sp10);
        }
    }
}

void func_800771E0(vs_Actor* arg0, int arg1, int arg2, int arg3)
{
    vs_ObjectData sp10;

    if (((arg2 != 0) || (arg1 >= 2)) && ((arg1 < 2) || ((arg3 & 3) == 1))) {
        sp10.dataType = objectDataLoadSeq;
        sp10.index = arg1;
        sp10.fileId = arg0->equippedWeaponCategory;
        sp10.param.seqType = seqTypeActor;
        vs_battle_populateDataSlot(&sp10);
    }
}

ShpActor* func_80077240(int arg0, int arg1, int bladeWepId, int bladeMaterial,
    int shieldWepId, int shieldMaterial, vs_TilePosition* arg6, int arg7)
{
    int i;
    ShpActor* temp_v0;
    UNUSED int _[6];

    if (vs_battle_actors[arg0] != NULL) {
        return NULL;
    }
    if (arg0 < 0xA) {
        temp_v0 = vs_main_allocHeap(sizeof *temp_v0);
        vs_main_bzero(temp_v0, sizeof temp_v0->actor + sizeof temp_v0->stats);
        i = 0xA;
        temp_v0->actor.stats = &temp_v0->stats;
        temp_v0->actor.modelType = actorModelShp;
        temp_v0->actor.entity = &temp_v0->model.unk0;
        temp_v0->actor.attachmentBuffers[0] = &temp_v0->wepModels[0];
        temp_v0->actor.attachmentBuffers[1] = &temp_v0->wepModels[1];

        if (bladeWepId != 0) {
            for (i = 1; i < 11; ++i) {
                if (wepIdCategories[i] >= bladeWepId) {
                    break;
                }
            }
        }

        temp_v0->actor.equippedWeaponCategory = i;

        func_80077078(&temp_v0->actor, arg0, arg1, arg6, arg7);
        if (arg1 != 0x7F) {
            func_800770FC(&temp_v0->actor, arg0);
            setActorWeaponModel(&temp_v0->actor, arg0, bladeWepId, 0, bladeMaterial);
            setActorWeaponModel(&temp_v0->actor, arg0, shieldWepId, 1, shieldMaterial);
            func_800771E0(
                &temp_v0->actor, arg0, temp_v0->actor.equippedWeaponCategory, arg7);
        }
        return temp_v0;
    }
    return NULL;
}

void func_800773BC(vs_Actor* arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    vs_battle_setActorAnimation(arg1, 0, 0, 0);
    vs_battle_setActorFlags(arg1, 0x1847);
    vs_battle_actors[arg1] = arg0;
    func_80076D50(arg1, arg2, arg3, arg4, arg5);
    func_800A0AFC(arg1, 0x9000, 0x12000);
    func_8009DF3C(arg1, actorPoseNone);
    if (arg0->role & actorRoleCombatant) {
        linkCombatant(arg0, arg1);
    }
    if (arg0->weaponDrawn & 1) {
        vs_battle_setActorFlags(arg1, 0x1846);
    } else {
        vs_battle_setActorFlags(arg1, 0x46);
    }
    arg0->aiTraits = (ActorAiTraits) { 0 };
    func_800E6178(arg0, -1);
}

vs_Actor* func_800774FC(int arg0, int arg1, int bladeWepId, int bladeMaterial,
    int shieldWepId, int shieldMaterial, vs_TilePosition* arg6, int arg7)
{
    vs_Actor* temp_v0 = (vs_Actor*)func_80077240(
        arg0, arg1, bladeWepId, bladeMaterial, shieldWepId, shieldMaterial, arg6, arg7);
    if (temp_v0 != NULL) {
        while (vs_battle_getEmptyObjectDataSlot() != 0) {
            vs_battle_processObjectDataQueue();
            vs_main_gametimeUpdate(0);
        }
        func_800773BC(temp_v0, arg0, arg1, bladeWepId, shieldWepId, arg7);
        return temp_v0;
    }
    return 0;
}

vs_Actor* func_800775C0(int actorSlot, MpdEnemy* spawn, vs_CharInitData* init, int flags)
{
    vs_ObjectData object;
    vs_CdFile file;
    vs_Actor* actor;
    ZudHeader* zud;
    vs_SavedEnemyState* saved;
    int zudIndex;
    int bladeId;
    int shieldId;
    int loaded;
    int i;
    int category;
    int height;

    if (vs_battle_actors[actorSlot] == NULL) {
        zudIndex = init->zudIndex;
        bladeId = (u_char)init->weapon.blade.wepId;
        shieldId = (u_char)init->shield.base.wepId;

        if (vs_main_actorExtraShp[init->shpId]) {
            DoubleShpActor* data = vs_main_allocHeap(sizeof *data);

            data->actor.stats = &data->stats;
            data->actor.modelType = actorModelDoubleShp;
            data->actor.entity = &data->model.unk0;
            data->actor.attachmentBuffers[0] = &data->extraModel;
            actor = &data->actor;
        } else {
            ShpActor* data = vs_main_allocHeap(sizeof *data);

            data->actor.stats = &data->stats;
            data->actor.modelType = actorModelShp;
            data->actor.entity = &data->model.unk0;
            data->actor.attachmentBuffers[0] = &data->wepModels[0];
            data->actor.attachmentBuffers[1] = &data->wepModels[1];
            actor = &data->actor;
        }

        category = 10;

        if (bladeId) {
            category = init->weapon.blade.category;
        }

        actor->equippedWeaponCategory = category;

        loaded = 0;

        if (zoneContext.unk1C != NULL) {
            if (zudIndex + 1 == zoneContext.unk14) {
                loaded = 1;
            } else {
                vs_main_freeHeapR(zoneContext.unk1C);
                zoneContext.unk1C = NULL;
                zoneContext.unk14 = 0;
            }
        }

        if (!loaded) {
            file.lba = zoneContext.zudFiles[zudIndex].lba;
            file.size = zoneContext.zudFiles[zudIndex].size;

            if (zoneContext.unk18 != NULL) {
                vs_main_nop9(0xA7, 0);
            }

            zoneContext.unk18 = vs_main_allocateCdQueueSlot(&file);
            zoneContext.unk1C = vs_main_allocHeapR(file.size);
            vs_main_cdEnqueuePriority(zoneContext.unk18, zoneContext.unk1C);

            while (zoneContext.unk18->state != 4) {
                vs_main_gametimeUpdate(0);
            }

            vs_main_freeCdQueueSlot(zoneContext.unk18);
            zoneContext.unk18 = NULL;
            zoneContext.unk14 = zudIndex + 1;
        }

        zud = zoneContext.unk1C;
        object.dataType = objectDataParseShp;
        object.index = actorSlot;
        object.dataAddr = zud->model + (u_long)zud;
        object.fileId = zoneContext.zndEnemies[zudIndex].shpId;

        if ((vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].zndId
                == zoneContext.zndId)
            && (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].mapId
                == zoneContext.mapId)
            && ((saved = findSavedEnemy(spawn->index)) != NULL)) {
            object.unkC.x = saved->tile.x;
            object.unkC.z = saved->tile.z;
            object.unkC.surface = saved->tile.surface;
            height = saved->tile.extra;
            object.unkC.surface &= 1;
        } else {
            object.unkC.x = spawn->x;
            object.unkC.z = spawn->z;
            object.unkC.surface = spawn->direction;
            height = spawn->height * 64;
            object.unkC.surface &= 1;
        }

        object.unkC.extra = height;
        object.unk4 = actor->entity;
        object.param.actorSlot = actorSlotNone;
        object.variant = spawn->variant & 1;
        object.material = init->walkType;
        vs_battle_populateDataSlot(&object);

        if (init->shpId != 127) {
            if (vs_main_actorExtraShp[init->shpId]) {
                object.dataType = objectDataLoadShp;
                object.index = actorSlot + 4;
                object.fileId = zoneContext.zndEnemies[zudIndex].shpId + 1;
                object.unk4 = actor->attachmentBuffers[0];
                object.param.actorSlot = actorSlot;
                object.unk11 = 0xFC;
                object.variant = 0;
                vs_battle_populateDataSlot(&object);
            } else {
                if (bladeId) {
                    object.dataType = objectDataParseWep;
                    object.index = actorSlot * 2;
                    object.dataAddr = zud->blade + (u_long)zud;
                    object.fileId = bladeId;
                    object.unk4 = actor->attachmentBuffers[0];
                    object.param.actorSlot = actorSlot;
                    object.unk11 = 0xF0;
                    object.material = init->weapon.material;
                    vs_battle_populateDataSlot(&object);
                }

                if (shieldId) {
                    object.dataType = objectDataParseWep;
                    object.index = actorSlot * 2 + 1;
                    object.dataAddr = zud->shield + (u_long)zud;
                    object.fileId = shieldId;
                    object.unk4 = actor->attachmentBuffers[1];
                    object.param.actorSlot = actorSlot;
                    object.unk11 = 0xF1;
                    object.material = init->shield.material;
                    vs_battle_populateDataSlot(&object);
                }
            }

            if (((actorSlot < 2) || ((flags & 3) == 1)) && zud->weaponEffectSize) {
                object.dataType = objectDataParseSeq;
                object.index = actorSlot;
                object.dataAddr = zud->weaponEffect + (u_long)zud;
                object.param.seqType = seqTypeActor;
                object.fileId = actor->equippedWeaponCategory;
                vs_battle_populateDataSlot(&object);
            }

            if (zud->effectSize) {
                object.dataType = objectDataParseSeq;
                object.index = actorSlot;
                object.dataAddr = zud->effect + (u_long)zud;
                object.param.seqType = seqTypeActor;
                object.fileId = 0;
                vs_battle_populateDataSlot(&object);
            }
        }

        while (vs_battle_getEmptyObjectDataSlot()) {
            vs_battle_processObjectDataQueue();
            vs_main_gametimeUpdate(0);
        }

        vs_battle_actors[actorSlot] = actor;
        func_80076F24(actorSlot, init, bladeId, shieldId, flags, 1);

        if (actor->weaponDrawn & 1) {
            vs_battle_setActorFlags(actorSlot, 0x1846);
        } else {
            vs_battle_setActorFlags(actorSlot, 0x46);
        }

        vs_battle_setActorAnimation(actorSlot, 0, 0, 0);
        func_800A0AFC(
            actorSlot, actor->stats->walkSpeed * ONE, actor->stats->runSpeed * ONE);

        if (actor->role & actorRoleCombatant) {
            actor->nextCombatant = vs_battle_actors[0]->nextCombatant;
            vs_battle_actors[0]->nextCombatant = actor;
        }

        actor->disposition = spawn->disposition;
        actor->initialPose = spawn->initialPose;
        actor->spawnIndex = spawn->index;
        actor->weaponKillCredited = 0;
        actor->defeated = 0;
        actor->stats->miscItems[0].id = spawn->itemIds[0];
        actor->stats->miscItems[0].count = spawn->itemCounts[0];
        actor->stats->miscItems[1].id = spawn->itemIds[1];
        actor->stats->miscItems[1].count = spawn->itemCounts[1];
        actor->stats->randomMiscItem.id = spawn->randomItemId;
        actor->stats->randomMiscItem.dropRate = spawn->randomItemDropRate;

        do {
            memcpy(&actor->aiSpawnSettings, spawn->aiSpawnSettings,
                sizeof actor->aiSpawnSettings);
        } while (0);

        actor->aiTraits = init->aiTraits;

        if ((vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].zndId
                == zoneContext.zndId)
            && (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].mapId
                == zoneContext.mapId)
            && ((saved = findSavedEnemy(spawn->index)) != NULL)) {
            actor->stats->currentHp = saved->currentHp;
            actor->stats->maxHp = saved->maxHp;
            actor->stats->currentMp = saved->currentMp;
            actor->stats->maxMp = saved->maxMp;
            actor->stats->strength = actor->stats->baseStrength = saved->strength;
            actor->stats->intelligence = actor->stats->baseIntelligence =
                saved->intelligence;
            actor->stats->agility = actor->stats->baseAgility = saved->agility;

            for (i = 0; i < 6; ++i) {
                actor->stats->limbs[i].currentHp = saved->limbHp[i];
            }

            func_80086FA8(saved->statuses, actor->stats);
            i = func_800E6178(actor, saved->aiState);
        } else {
            i = func_800E6178(actor, -1);
        }

        if (i == 0) {
            func_8009DF3C(actorSlot, spawn->initialPose);
        } else {
            func_8009DF3C(actorSlot, actorPoseNone);
        }

        return actor;
    }

    return NULL;
}

int isLookAtAtDestination(void)
{
    func_80077DF0_t sp10;
    vs_ActorPosition sp30;

    vs_battle_getActorPosition(0, &sp30);
    sp10.position.vx = sp30.position.vx * ONE;
    sp10.position.vy = sp30.position.vy * ONE + 0xFFFA6000;
    sp10.position.vz = sp30.position.vz * ONE;
    if (sp10.position.vy > 0) {
        sp10.position.vy = 0;
    }
    clampPositionToZoneBounds(&sp10.position, &sp10.position);
    sp10.lookAt = vs_scratch.camera.lookAt;

    if ((sp10.position.vx == (sp10.lookAt.vx & ~0xFFF))
        && (sp10.position.vz == (sp10.lookAt.vz & ~0xFFF))
        && (sp10.position.vy == (sp10.lookAt.vy & ~0xFFF))) {
        return 1;
    }
    return 0;
}

void func_80077EC4(void)
{
    initialiseCameraFromSpherical(
        &vs_scratch.camera.position, &vs_scratch.camera.lookAt, -1, -1);
    vs_scratch.camera.farClip = 0x1000;
    vs_scratch.camera.angles.vz = 0;
    vs_scratch.camera.angles.vy = 0;
    vs_scratch.camera.angles.vx = 0;
}

void func_80077F14(int arg0, int arg1, SVECTOR* arg2)
{
    int var_v0;

    if (arg1 == -1) {
        var_v0 = 0;
    } else {
        var_v0 = findBoneIndex(arg0, arg1, 2);
    }
    func_800A1AF8(arg0, var_v0, arg2, 0);
}

int func_80077F70(void)
{
    SVECTOR sp10;
    SVECTOR sp18;
    ActionOutcome* temp_s0;
    int temp_v0;
    int temp_v0_2;
    int temp_v0_3;
    int temp_v1;

    temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0];
    func_800A1AF8(temp_s0->sourceEffects.affected.actor.slot, 0, &sp10, 0);
    if (temp_s0->targetCount != 0) {
        if (temp_s0->targetEffects[0].kind == 0) {
            func_80077F14(temp_s0->targetEffects[0].affected.actor.slot,
                temp_s0->targetEffects[0].affected.actor.limb, &sp18);
        } else {
            sp18 = temp_s0->targetEffects[0].affected.position;
        }
    } else {
        func_800A1AF8(temp_s0->sourceEffects.affected.actor.slot, 0, &sp18, 0);
    }
    temp_v0 = sp18.vx - sp10.vx;
    temp_v0_2 = sp18.vz - sp10.vz;
    temp_v0_3 = SquareRoot0((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
    temp_v1 = sp18.vy - sp10.vy;

    return SquareRoot0((temp_v1 * temp_v1) + (temp_v0_3 * temp_v0_3));
}

void func_800780A8(SVECTOR* arg0)
{
    SVECTOR sp10;
    SVECTOR sp18;
    ActionOutcome* temp_s0;

    temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0];
    func_800A1AF8(temp_s0->sourceEffects.affected.actor.slot, 0, &sp10, 0);
    if (temp_s0->targetCount != 0) {
        if (temp_s0->targetEffects[0].kind == 0) {
            func_80077F14(temp_s0->targetEffects[0].affected.actor.slot,
                temp_s0->targetEffects[0].affected.actor.limb, &sp18);
        } else {
            sp18 = temp_s0->targetEffects[0].affected.position;
        }
    } else {
        sp18 = temp_s0->unk844;
    }
    arg0->vx = sp10.vx + (sp18.vx - sp10.vx) / 2;
    arg0->vz = sp10.vz + (sp18.vz - sp10.vz) / 2;
    arg0->vy = sp10.vy + (sp18.vy - sp10.vy) / 2;
}

void func_8007820C(int arg0)
{
    SVECTOR sp10;

    func_800780A8(&sp10);
    if (arg0 != 0) {
        stepTowardTarget(&sp10, 1, 0x28);
    }
}

void func_80078248(void)
{
    if (D_800F19CC->unk2984 != 0) {
        if (D_800F19CC->unk8.sourceEffects.affected.actor.slot != 0) {
            if (++D_800F19CC->unk298E >= 0x1F) {
                func_80070F28(1);
            }
        } else if (func_800C58F8(&D_800F19CC->unk298D) != 0) {
            D_800F19CC->unk298C = D_800F19CC->unk298D;
            func_80070F28(1);
        }
    } else {
        func_80070F28(1);
    }
}

void func_800782E4(void)
{
    if (D_800F19CC->unk2984 != 0) {
        if (D_800F19CC->unk8.sourceEffects.affected.actor.slot != 0) {
            u_int v = ++D_800F19CC->unk298E;
            if (v < 0x1F) {
                return;
            }
        } else if (func_800C4794(&D_800F19CC->unk2998) == 0) {
            return;
        }
    }
    func_8007053C();
}

void func_80078364(void)
{
    if (D_800F19CC->unk2984 != 0) {
        if (D_800F19CC->unk8.sourceEffects.affected.actor.slot != 0) {
            if (++D_800F19CC->unk298E >= 0x1F) {
                D_800F19CC->unk298C = 0;
                func_80070F28(2);
            }
        } else if (func_800C58F8(&D_800F19CC->unk298D) != 0) {
            D_800F19CC->unk298C = D_800F19CC->unk298D;
            if (D_800F19CC->unk298C == 0xFF) {
                if (D_800E8184[vs_main_actions[D_800F19CC->unk8.actionIndex].unk2_4]
                    != 0) {
                    func_80072BA8(D_800F19CC->unk8.actionIndex);
                    return;
                }
                func_800C16DC();
                func_800C06E0();
                func_800C0738();
                func_800C05B4();
                func_800704D8();
                return;
            }
            func_80070F28(2);
        }
    } else {
        D_800F19CC->unk298C = 0;
        func_80070F28(2);
    }
}

void handleCombatCameraZoom(void)
{
    SVECTOR sp18;
    VECTOR sp20;
    VECTOR sp30;

    if ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
        || (vs_battle_cameraCurrentSpherical.delta.mode == 3)) {
        if (D_800F19CC->unk2C0E == 0) {
            func_8007820C(1);
            func_800780A8(&sp18);
            computeStepAndDisplacement(&sp18, &sp30, &sp20, 1, 0x28);
            if ((((sp20.vx | sp20.vy | sp20.vz) == 0)
                    && (vs_battle_cameraCurrentSpherical.delta.yaw == 0))
                && ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
                    || (vs_battle_cameraCurrentSpherical.delta.mode == 3))) {
                func_8007138C();
            }
        } else if (D_800F19CC->unk2C0E == 1) {
            func_8007820C(1);
            vs_main_projectionDistance += 0x40;
            if (vs_main_projectionDistance >= 0x300) {
                vs_main_projectionDistance = 0x300;
            }
            SetGeomScreen(vs_main_projectionDistance);
            if (vs_battle_cameraCurrentSpherical.values.distance > 0x600) {
                vs_battle_cameraCurrentSpherical.values.distance -= 0xC0;
                if (vs_battle_cameraCurrentSpherical.values.distance < 0x600) {
                    vs_battle_cameraCurrentSpherical.values.distance = 0x600;
                }
            }
            if (vs_main_projectionDistance == 0x300) {
                func_800780A8(&sp18);
                computeStepAndDisplacement(&sp18, &sp30, &sp20, 1, 0x28);
                if ((((sp20.vx | sp20.vy | sp20.vz) == 0)
                        && (vs_battle_cameraCurrentSpherical.delta.yaw == 0))
                    && ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
                        || (vs_battle_cameraCurrentSpherical.delta.mode == 3))) {
                    func_8007138C();
                }
            }
        } else if (D_800F19CC->unk2C0E == 2) {
            func_8007820C(1);
            if (vs_battle_cameraCurrentSpherical.values.distance < 0x900) {
                vs_battle_cameraCurrentSpherical.values.distance += 0xC0;
                if (vs_battle_cameraCurrentSpherical.values.distance > 0x900) {
                    vs_battle_cameraCurrentSpherical.values.distance = 0x900;
                }
            }
            if (vs_battle_cameraCurrentSpherical.values.distance == 0x900) {
                func_800780A8(&sp18);
                computeStepAndDisplacement(&sp18, &sp30, &sp20, 1, 0x28);
                if ((((sp20.vx | sp20.vy | sp20.vz) == 0)
                        && (vs_battle_cameraCurrentSpherical.delta.yaw == 0))
                    && ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
                        || (vs_battle_cameraCurrentSpherical.delta.mode == 3))) {
                    func_8007138C();
                }
            }
        } else if ((vs_battle_cameraCurrentSpherical.delta.yaw == 0)
                   && ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
                       || (vs_battle_cameraCurrentSpherical.delta.mode == 3))) {
            func_8007138C();
        }
    }
}

void func_80078748(void)
{
    ActionOutcome* temp_s0 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];
    if ((func_800CB45C() == 0)
        && ((vs_battle_getActorFlags(temp_s0->sourceEffects.affected.actor.slot)
                & 0x08000100)
            == 0x08000100)
        && (vs_battle_getEmptyObjectDataSlot() == 0) && (func_800CEEBC() != 0)) {
        func_800704B0();
    }
}

void func_800787F0(void)
{
    if (!(D_800F1868 & 2)) {
        func_80070278();
        func_800CEF74(0);
    }
}

int func_80078828(int arg0)
{
    ActionOutcome* temp_s1;
    int hasMappedAbility;
    int ret;
    int i;

    temp_s1 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];
    ret = 1;

    if ((temp_s1->sourceEffects.kind == 0) && (temp_s1->targetCount != 0)
        && (temp_s1->targetEffects[0].kind == 0)) {

        if (temp_s1->sourceEffects.affected.actor.slot == 0) {

            hasMappedAbility = 0;

            if (arg0 == 0) {

                for (i = 0; i < 3; ++i) {

                    ret = 1;

                    if (vs_main_settings.mappedChainAbilities[i] != 0) {
                        hasMappedAbility = 1;
                    }
                }

                if (hasMappedAbility == 0) {
                    ret = 0;
                }
            }

        } else {

            hasMappedAbility = 0;

            if (arg0 == 0) {

                for (i = 0; i < 3; ++i) {
                    if (vs_main_settings.mappedDefenseAbilities[i] != 0) {
                        hasMappedAbility = 1;
                    }
                }

                if (hasMappedAbility == 0) {
                    ret = 0;
                }
            }
        }

        if (temp_s1->targetEffects[0].affected.actor.slot == 0) {
            vs_battle_getActorFlags(0);
        } else if (vs_battle_actors[temp_s1->targetEffects[0].affected.actor.slot]
                       ->spawnIndex
                   == actorSpawnIndexNone) {
            ret = 0;
        }

        if (temp_s1->sourceEffects.affected.actor.slot != 0) {
            if (temp_s1->targetEffects[0].affected.actor.slot != 0) {
                ret = 0;
            }
        } else if (temp_s1->actionIndex >= 40) {
            ret = 0;
        }

        if ((temp_s1->actionIndex - 40u) < 14) {
            ret = 0;
        }

        if (temp_s1->sourceEffects.affected.actor.slot
            == temp_s1->targetEffects[0].affected.actor.slot) {
            ret = 0;
        }

        if (arg0 != 0) {

            if (temp_s1->sourceEffects.affected.actor.slot == 0) {
                if (!(getActionCost(vs_main_settings.mappedChainAbilities[arg0 - 1],
                          vs_battle_player->stats, 0)
                        & 0xFF000000)) {
                    ret = 0;
                }
            } else {
                if (!(getActionCost(vs_main_settings.mappedDefenseAbilities[arg0 - 1],
                          vs_battle_player->stats, 0)
                        & 0xFF000000)) {
                    ret = 0;
                }
            }

            if (D_800F19CC->previousChainInput == arg0) {
                ret = 0;
            }
        }

        if (D_800F19CC->battleAbilityInputAttempted != 0) {
            ret = 0;
        }
    } else {
        ret = 0;
    }

    return ret;
}

/**
 * Handles the timed button press of a chain or defense ability: judges the
 * press against the ability's timing window and records whether it succeeded.
 */
static void resolveBattleAbilityTiming(void)
{
    int var_a0;
    int i;
    int margin;
    int button;
    int isMapped;
    int abilityTimer;
    u_int* new_var;

    ActionOutcome* temp_s3 = &D_800F19CC->unk854[D_800F19CC->unk0 & 3];

    if (temp_s3->sourceEffects.affected.actor.slot == 0) {
        margin = getStateFlag(1) ? 8 : 10;
    } else {
        margin = getStateFlag(1) ? 8 : 10;
        if (temp_s3->actionIndex >= 54) {
            margin += 4;
        }
    }

    margin -= D_800F19CC->unk0 / 3;

    if (margin < 2) {
        margin = 2;
    }

    abilityTimer = D_800F19CC->battleAbilityTimer;

    if (D_800F19CC->battleAbilityTargetWindow != 0) {
        if (abilityTimer
            == (D_800F19CC->battleAbilityTargetWindow
                - (vs_gametime_vblanksPerFrame * 2))) {
            if (func_80078828(0) != 0) {
                do {
                    func_80096FF0((margin * 2) / vs_gametime_vblanksPerFrame);
                } while (0);
            }
        }
    }

    D_800F19CC->battleAbilityTimer += vs_gametime_vblanksPerFrame;

    new_var = &vs_main_buttonsPressed.all;

    if (*new_var & (PADRup | PADRright | PADRleft)) {

        if (*new_var & PADRleft) {
            button = 3;
        } else if (*new_var & PADRup) {
            button = 2;
        } else if (*new_var & PADRright) {
            button = 1;
        }

        isMapped = 0;

        if (temp_s3->sourceEffects.kind == 0) {
            if (temp_s3->sourceEffects.affected.actor.slot == 0) {
                isMapped = vs_main_settings.mappedChainAbilities[button - 1] != 0;
            } else if (vs_main_settings.mappedDefenseAbilities[button - 1] != 0) {
                isMapped = 1;
            }
        }

        if (isMapped != 0) {

            if (func_80078828(button) != 0) {

                if (D_800F19CC->battleAbilityTargetWindow == 0) {
                    renderBattleAbilityTimingResult(1);
                    D_800F19CC->battleAbilityInputAttempted = 1;
                } else if (temp_s3->sourceEffects.kind == 0) {

                    if ((D_800F19CC->battleAbilityTargetWindow - margin)
                        >= abilityTimer) {
                        renderBattleAbilityTimingResult(0);
                        D_800F19CC->battleAbilityInputSuccessful = 0;
                        D_800F19CC->battleAbilityInputAttempted = 1;
                    } else if (D_800F19CC->battleAbilityTargetWindow >= abilityTimer) {
                        renderBattleAbilityTimingResult(1);
                        D_800F19CC->battleAbilityInputSuccessful = 0;
                        D_800F19CC->battleAbilityInputAttempted = 1;
                    } else if ((D_800F19CC->battleAbilityTargetWindow + margin)
                               >= abilityTimer) {

                        renderBattleAbilityTimingResult(2);

                        if (D_800F19CC->battleAbilityInputAttempted == 0) {

                            int v =
                                (~D_800F19CC->unk2C02 & (PADRup | PADRright | PADRleft));

                            if (vs_main_buttonsPressed.all & v) {

                                if (temp_s3->sourceEffects.affected.actor.slot == 0) {

                                    if ((D_800F19CC->previousChainInput != button)
                                        && (vs_main_settings
                                                .mappedChainAbilities[button - 1]
                                            != 0)) {

                                        D_800F19CC->unk2C03 =
                                            D_800F19CC->previousChainInput = button;
                                        D_800F19CC->battleAbilityInputSuccessful = 1;
                                        D_800F19CC->battleAbilityInputAttempted = 1;

                                    } else {
                                        D_800F19CC->battleAbilityInputSuccessful = 0;
                                        D_800F19CC->battleAbilityInputAttempted = 1;
                                    }

                                } else {

                                    for (i = 0; i < temp_s3->targetCount; ++i) {

                                        if ((temp_s3->targetEffects[0].affected.actor.slot
                                                == 0)
                                            && (temp_s3->targetEffects[0].kind == 0)) {

                                            if ((D_800F19CC->previousChainInput != button)
                                                && (vs_main_settings
                                                        .mappedDefenseAbilities[button
                                                                                - 1]
                                                    != 0)) {

                                                D_800F19CC->unk2C03 =
                                                    D_800F19CC->previousChainInput =
                                                        button;
                                                D_800F19CC->battleAbilityInputSuccessful =
                                                    2;
                                                D_800F19CC->battleAbilityInputAttempted =
                                                    1;

                                                if (vs_main_scoredata.chainStreak
                                                    <= 0xFFFEU) {
                                                    ++vs_main_scoredata.chainStreak;
                                                }

                                            } else {
                                                D_800F19CC->battleAbilityInputSuccessful =
                                                    0;
                                                D_800F19CC->battleAbilityInputAttempted =
                                                    1;
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    } else {

                        var_a0 = 4;

                        if ((D_800F19CC->battleAbilityTargetWindow + (margin * 2))
                            >= abilityTimer) {
                            var_a0 = 3;
                        }

                        renderBattleAbilityTimingResult(var_a0);

                        D_800F19CC->battleAbilityInputSuccessful = 0;
                        D_800F19CC->battleAbilityInputAttempted = 1;
                    }

                    if (D_800F19CC->battleAbilityInputSuccessful == 0) {
                        vs_main_scoredata.chainStreak = 0;
                    }

                } else {

                    if (!(D_800F1868 & 3)) {
                        func_8006FD1C();
                    }

                    return;
                }

            } else if (D_800F19CC->battleAbilityInputAttempted == 0) {
                D_800F19CC->battleAbilityInputSuccessful = 0;
                D_800F19CC->battleAbilityInputAttempted = 1;
            }
        }
    }

    if (temp_s3->sourceEffects.kind == 0) {

        if (func_8009E4B0(temp_s3->sourceEffects.affected.actor.slot) != 0) {
            return;
        }

        if ((D_800F19CC->battleAbilityInputAttempted != 0)
            || (D_800F19CC->unk2C03 == 0)) {
            func_8009E5C4(temp_s3->sourceEffects.affected.actor.slot);
        }

        if ((temp_s3->targetEffects[0].kind == 0)
            && (vs_battle_actors[temp_s3->targetEffects[0].affected.actor.slot]
                    ->stats->currentHp
                == 0)) {
            func_8009E5C4(temp_s3->sourceEffects.affected.actor.slot);
        }
    }

    if (!(D_800F1868 & 3)) {
        func_8006FD1C();
    }
}

void func_80079030(void) { func_8007138C(); }

void func_80079050(void)
{
    if (func_800DEC88(&D_800F19CC->unk854[D_800F19CC->unk0 & 3]) == 0) {
        dropPendingActions();
        func_8006FCBC();
    }
}

void func_800790BC(void)
{
    ActionOutcome* var_s3;
    int j;
    int i;
    int var_s4;

    var_s4 = 1;

    for (i = 0; i < D_800F19CC->unk4; ++i) {

        var_s3 = &D_800F19CC->unk854[i % 4];

        for (j = 0; j < var_s3->targetCount; ++j) {
            if ((var_s3->targetEffects[j].kind == 0)
                && ((func_8009E4B0(var_s3->targetEffects[j].affected.actor.slot) + 1)
                    > 1u)) {
                var_s4 = 0;
            }
        }
    }

    if (var_s4 != 0) {

        var_s4 = 1;

        for (i = 0; i < D_800F19CC->unk4; ++i) {

            var_s3 = &D_800F19CC->unk854[i % 4];

            if (var_s3->sourceEffects.kind == 0) {
                func_80074A20(var_s3->sourceEffects.affected.actor.slot);
            }

            for (j = 0; j < var_s3->targetCount; ++j) {
                if ((var_s3->targetEffects[j].kind == 0)
                    && (func_80074A20(var_s3->targetEffects[j].affected.actor.slot)
                        != 0)) {
                    var_s4 = 2;
                }
            }
        }

        if (var_s3->sourceEffects.affected.actor.slot != 0) {
            var_s4 = 0;
        }

        func_8006FBCC(var_s4);
    }
}

int func_800792E4(int arg0, int arg1, int arg2)
{
    int ret = 0;
    if (vs_battle_actors[arg1] != NULL) {
        if (vs_battle_actors[arg1]->stats->currentHp == 0) {
            enemyDefeated(arg0, arg1, arg2);
            if (arg1 == 0) {
                func_8009722C();
                requestEvent(eventTriggerForced, 0, 0, 0);
                func_80073898();
                ret = 1;
            } else if (vs_battle_actors[arg1]->scriptedDefeat == 0) {
                removeActorBySlot(arg1, 1);
            }
        } else {
            func_8009E5C4(arg1);
        }
    }
    return ret;
}

void func_800793C0(void)
{
    ActionOutcome* action;
    int ready;
    int i;
    int j;
    u_char actor;

    if ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
        || (vs_battle_cameraCurrentSpherical.delta.mode == 3)) {
        if (vs_main_projectionDistance > 512) {
            vs_main_projectionDistance -= 64;
            if (vs_main_projectionDistance <= 512) {
                vs_main_projectionDistance = 512;
            }
            SetGeomScreen(vs_main_projectionDistance);
        } else if (vs_main_projectionDistance < 512) {
            vs_main_projectionDistance += 64;
            if (vs_main_projectionDistance >= 512) {
                vs_main_projectionDistance = 512;
            }
            SetGeomScreen(vs_main_projectionDistance);
        }
        if (vs_battle_cameraCurrentSpherical.values.distance < D_800F19CC->unk2C0C) {
            vs_battle_cameraCurrentSpherical.values.distance += 192;
            if (vs_battle_cameraCurrentSpherical.values.distance > D_800F19CC->unk2C0C) {
                vs_battle_cameraCurrentSpherical.values.distance = D_800F19CC->unk2C0C;
            }
        } else if (vs_battle_cameraCurrentSpherical.values.distance
                   > D_800F19CC->unk2C0C) {
            vs_battle_cameraCurrentSpherical.values.distance -= 192;
            if (vs_battle_cameraCurrentSpherical.values.distance < D_800F19CC->unk2C0C) {
                vs_battle_cameraCurrentSpherical.values.distance = D_800F19CC->unk2C0C;
            }
        }
    }
    if ((vs_main_projectionDistance != 512)
        || (vs_battle_cameraCurrentSpherical.values.distance != D_800F19CC->unk2C0C)
        || !isLookAtAtDestination()) {
        return;
    }
    ready = 1;
    for (i = 0; i < D_800F19CC->unk4; ++i) {
        action = &D_800F19CC->unk854[i % 4];
        for (j = 0; j < action->targetCount; ++j) {
            if ((action->targetEffects[j].kind == 0)
                && ((u_int)(func_8009E4B0(action->targetEffects[j].affected.actor.slot)
                            + 1)
                    >= 2)) {
                ready = 0;
            }
        }
    }
    if (!ready) {
        return;
    }
    func_8006C40C();
    func_800CB654(0);
    func_8009E5C4(D_800F19CC->unk8.sourceEffects.affected.actor.slot);
    for (i = 0; i < D_800F19CC->unk4; ++i) {
        action = &D_800F19CC->unk854[i % 4];
        for (j = 0; j < action->targetCount; ++j) {
            if (action->targetEffects[j].kind == 0) {
                func_800792E4(action->sourceEffects.affected.actor.slot,
                    action->targetEffects[j].affected.actor.slot, 1);
            }
        }
    }
    for (i = 0; i < D_800F19CC->unk4; ++i) {
        action = &D_800F19CC->unk854[i % 4];
        if (action->sourceEffects.kind == 0) {
            actor = action->sourceEffects.affected.actor.slot;
            func_800792E4(actor, actor, 1);
        }
    }
    if (D_800F196C == 3) {
        return;
    }
    if (requestEvent(eventTriggerInteract | eventTriggerDefeat, 0, 0, 0)
        == eventRequestMade) {
        func_80073898();
        return;
    }
    func_8006FB48();
}

void func_800797BC(void)
{
    updateMenu();
    if (getMenuResult()->state != menuResultStateOpen) {
        func_8006C40C();
        freeMenuItems();
        func_8006F89C();
    }
}

void func_8007980C(void)
{
    if (!(D_800F1868 & 3)) {
        func_8006FA20();
    }
}

void func_8007983C(void)
{
    updateMenu();
    if ((getMenuResult()->state != menuResultStateOpen) && (func_800CB45C() == 0)) {
        func_8006C40C();
        freeMenuItems();
        func_800CB50C();
        func_8006F89C();
    }
}

void finishLoadZnd(int id);
void func_80089DC0(int arg0);
int func_80088B6C(void);
void func_80088B8C(void);
void func_8008EC48(VECTOR* arg0);
void func_8008AC78(void);
void func_8008B28C(void);
void func_8007D734(void*);
void func_8007DF98(void);
void func_8008A3A0(void);
void func_80089098(void);

void vs_battle_exec(void)
{
    vs_ActorPosition position;
    int skipCameraUpdate;
    u_long* ot;
    u_int status;
    int ready;
    int i;
    vs_MenuResult* menu;
    void* section;
    int shortcut;

    D_800F1858 = 0;
    func_800FA35C(vs_main_startState);

    while (1) {
        finishLoadZnd(vs_battle_spawnPoint.zndId);

        do {
            func_80089DC0(vs_battle_spawnPoint.mpdId);
            D_800F1858 = 0;

            do {
                do {
                    if (vs_main_processPadState() == -1) {
                        break;
                    }

                    ot = vs_main_ot[vs_main_frameBuf];
                    D_800F1870 = ot;
                    vs_scratch.frontOt = ot + 2;
                    vs_scratch.depthOt = ot + 18;
                    ClearOTagR(ot, 2082);
                    vs_scratch.nextPrim = vs_main_prims[vs_main_frameBuf];
                    AddPrim(ot, &D_800F1970[vs_main_frameBuf]);

                    if (((vs_main_startState == 3) || (vs_main_startState == 4))
                        && (vs_main_buttonsPressed.all
                            & (PADL2 | PADR2 | PADL1 | PADR1 | PADRup | PADRright
                                | PADRdown | PADRleft | PADselect | PADstart))) {
                        vs_main_resetGame();
                    }

                    func_8008C8A8();
                    status = vs_battle_getActorFlags(0);
                    vs_battle_getActorPosition(0, &position);

                    if ((vs_battle_screenTransitionStep != 1)
                        && (vs_battle_screenTransitionStep != 2)
                        && (vs_battle_screenTransitionStep != 4)) {
                        skipCameraUpdate = 0;

                        switch (D_800F196C) {
                        case 0:
                            break;

                        case 1:
                            if (status & 0x2000) {
                                break;
                            }

                            if (requestEvent(eventTriggerIdle, 0, 0, 0)
                                == eventRequestMade) {
                                func_80073898();
                                break;
                            }

                            if (func_80074BAC(0, &position)) {
                                break;
                            }

                            if ((vs_battle_player->stats->cooldown == 0)
                                && !(status & 0x4000) && (D_800F1858 == 0)
                                && (vs_main_buttonsPreviousState & PADL2)) {
                                func_8007352C();
                                break;
                            }

                            if (D_800F1858 != 0) {
                                if ((vs_battle_player->stats->cooldown == 0)
                                    && !(status & 0x4000) && openMenu(vsMenuIdMain, 0)) {
                                    func_8007357C(0, 0);
                                    D_800F1858 = 0;
                                    break;
                                }
                            } else if ((vs_main_buttonsPressed.all & PADRup)
                                       && !(vs_main_buttonsPreviousState & PADL2)) {
                                if ((vs_battle_player->stats->cooldown == 0)
                                    && !(status & 0x4000)) {
                                    if (openMenu(vsMenuIdMain, 0)) {
                                        func_8007357C(0, 0);
                                        break;
                                    }
                                } else {
                                    D_800F1858 = 1;
                                }
                            }

                            if (vs_main_buttonsPressed.all & PADRdown) {
                                if (func_800A38E0(0) >= 0) {
                                    if (!(vs_battle_player->weaponDrawn & 1)) {
                                        func_800A3E6C(0);
                                        break;
                                    }
                                } else if (!(status & 0x3F4000)) {
                                    i = func_800A3760(0, 0xA0, 0x80);

                                    if ((i >= 0)
                                        && (vs_battle_actors[i]->interactable
                                            == actorInteractable)
                                        && (requestEvent(eventTriggerInteract, 0, i, 0)
                                            == eventRequestMade)) {
                                        func_80073898();
                                        break;
                                    }

                                    if (func_80074860(0)) {
                                        func_80073898();
                                        break;
                                    }

                                    section = func_800748B8(0);

                                    if (section) {
                                        if (!func_80073AFC(section)) {
                                            func_80073AA4();
                                            break;
                                        }
                                    } else {
                                        section = func_80074950(0);

                                        if (section) {
                                            func_80074050(section, 0);
                                            break;
                                        }
                                    }
                                }
                            }

                            if (!(status & 0x4000)) {
                                if (!(status & 0x180000)
                                    && (vs_main_buttonsPressed.all & (PADj | PADstart))) {
                                    initBattleCameraTransition();
                                    break;
                                }

                                if (vs_main_buttonsPressed.all & PADRright) {
                                    if (vs_battle_player->weaponDrawn & 1) {
                                        if ((vs_battle_player->stats->cooldown == 0)
                                            && !(vs_battle_player->stats->statuses
                                                 & 0x2000)) {
                                            vs_main_playSfxDefault(0x7E, 9);
                                            func_80072EC4(0, 1);
                                            skipCameraUpdate = 1;
                                            break;
                                        }

                                        vs_main_playSfxDefault(0x7E, 0xC);
                                    } else if (!(status & 0x180000)) {
                                        func_800734C0();
                                        break;
                                    }
                                }

                                if ((vs_main_buttonsPressed.all & PADRdown)
                                    && (vs_battle_player->weaponDrawn & 1)) {
                                    func_800734C0();
                                    break;
                                }
                            }

                            if (func_8006E7F0()) {
                                break;
                            }

                            switch (func_80075554()) {
                            case 1:
                                func_80073898();
                                break;

                            case 2:
                                D_800F18FC = 0;
                                func_8006FB48();
                                break;
                            }
                            break;

                        case 2:
                            func_8006E640(0);
                            break;

                        case 3:
                            if (cameraMode == 1) {
                                func_8006E158();
                                func_800A4D8C();
                                setCameraPositionFromAngles(
                                    &vs_battle_cameraCurrentSpherical.values);

                                if (vs_battle_cameraCurrentSpherical.delta.yaw != 0) {
                                    break;
                                }

                                if ((vs_battle_cameraCurrentSpherical.delta.mode == 1)
                                    || (vs_battle_cameraCurrentSpherical.delta.mode
                                        == 3)) {
                                    ready = 1;

                                    for (i = 0; i < 16; ++i) {
                                        if ((vs_battle_actors[i] != NULL)
                                            && (vs_battle_getActorFlags(i)
                                                & 0x20004000)) {
                                            ready = 0;
                                            break;
                                        }
                                    }

                                    if (ready) {
                                        func_80073870();
                                    }
                                }
                            } else {
                                func_800C8778();
                                func_80075554();

                                if (requestEvent(eventTriggerPoll, 0, 0, 0)
                                    == eventRequestNone) {
                                    if ((vs_main_startState == 3)
                                        || (vs_main_startState == 4)) {
                                        vs_main_resetGame();
                                    } else {
                                        func_800738E4();
                                    }
                                }
                            }
                            break;

                        case 4:
                            if (func_800CEEBC()) {
                                func_800CEF74(0);
                            }

                            if (!(D_800F1868 & 3)) {
                                func_80073484();
                            }
                            break;

                        case 5:
                            if (cameraMode == 1) {
                                updateMenu();
                                menu = getMenuResult();
                                D_800F18EC = menu;

                                if (menu->state == menuResultStateReady) {
                                    func_800735F8(menu);
                                }
                            }
                            break;

                        case 6:
                            if (vs_main_buttonsPreviousState & PADL2) {
                                func_800C9F88();

                                if (vs_main_buttonsPressed.all & PADRright) {
                                    shortcut = 1;
                                } else if (vs_main_buttonsPressed.all & PADRup) {
                                    shortcut = 2;
                                } else if (vs_main_buttonsPressed.all & PADRleft) {
                                    shortcut = 3;
                                } else if (vs_main_buttonsPressed.all & PADRdown) {
                                    shortcut = 4;
                                } else if (vs_main_buttonsPressed.all & PADLup) {
                                    shortcut = 5;
                                } else if (vs_main_buttonsPressed.all & PADLdown) {
                                    shortcut = 6;
                                } else if (vs_main_buttonsPressed.all & PADLright) {
                                    shortcut = 7;
                                } else if (vs_main_buttonsPressed.all & PADLleft) {
                                    shortcut = 8;
                                } else {
                                    break;
                                }

                                if (validateShortcutSelection(shortcut)) {
                                    func_8007357C(0, 0);
                                }
                            } else {
                                func_80073554();
                            }
                            break;

                        case 7:
                            switch (cameraMode) {
                            case 0:
                                func_80074580();
                                break;

                            case 1:
                                checkFirstPersonViewExit();
                                func_8006EC7C();
                                break;

                            case 2:
                                func_80074744();

                                if (vs_main_buttonsPressed.all & (PADj | PADstart)) {
                                    initBattleCameraTransition();
                                }
                                break;
                            }
                            break;

                        case 8:
                            switch (cameraMode) {
                            case 1:
                                if (!func_8007418C()) {
                                    func_800741D4();
                                }
                                break;

                            case 2:
                                if (!func_80074294()) {
                                    func_80074314();
                                }
                                break;

                            case 4:
                                func_80074374();

                                if (isLookAtAtDestination()) {
                                    func_800DEC88(&D_800F19CC->unk854[0]);
                                    func_8006FBCC(0);
                                    D_800F196C = 2;
                                }
                                break;
                            }

                            setCameraPositionFromAngles(
                                &vs_battle_cameraCurrentSpherical.values);
                            break;

                        case 9:
                            switch (cameraMode) {
                            case 1:
                                if (!func_80074120()) {
                                    func_800741D4();
                                }
                                break;

                            case 2:
                                if (func_8007424C()) {
                                    func_800743E0();
                                }
                                break;

                            case 3:
                                if (!func_800744B8()) {
                                    func_800742A4();
                                }
                                break;

                            case 4:
                                ready = func_80074374();

                                if (isLookAtAtDestination() && ready) {
                                    func_800CB50C();
                                    func_8006FBCC(0);
                                    D_800F196C = 2;
                                }
                                break;
                            }

                            setCameraPositionFromAngles(
                                &vs_battle_cameraCurrentSpherical.values);
                            break;

                        case 10:
                            func_800B64A8(0, 0, 0);

                            if (!func_8009E4B0(0)) {
                                func_8007350C();
                            }
                            break;

                        case 11:
                            if (!func_800CB45C()) {
                                func_80073ACC();
                            }
                            break;

                        case 12:
                            if (!func_800A47C4()) {
                                func_8006F5CC();
                            }
                            break;
                        }
                    } else {
                        if (D_800F196C == 3) {
                            func_800C8778();
                        } else if (!(status & 0x2000)) {
                            func_8006E7F0();
                        }
                    }

                    updateEvent();

                    switch (D_800F196C) {
                    case 1:
                    case 10:
                    case 12:
                        func_8006EBF8();
                        break;

                    case 2:
                        switch (cameraMode) {
                        case 7:
                        case 8:
                        case 9:
                        case 10:
                            break;

                        default:
                            setCameraPositionFromAngles(
                                &vs_battle_cameraCurrentSpherical.values);
                            break;
                        }
                        break;
                    }

                    func_80069D78();
                    vs_battle_updateViewMatrix();
                    SetRotMatrix(&vs_scratch.viewMatrix);
                    SetTransMatrix(&vs_scratch.viewMatrix);

                    if (!skipCameraUpdate) {
                        switch (D_800F196C) {
                        case 0:
                        case 1:
                            if ((vs_battle_screenTransitionStep != 1)
                                && (vs_battle_screenTransitionStep != 2)
                                && (vs_battle_screenTransitionStep != 4)) {
                                switch (func_80088B6C()) {
                                case 1:
                                    func_80073898();
                                    break;

                                case 2:
                                    D_800F18FC = 0;
                                    func_8006FB48();
                                    break;
                                }
                            }
                            break;

                        case 2:
                            func_80088B8C();

                            switch (cameraMode) {
                            case 1:
                                func_80078248();
                                break;

                            case 2:
                                func_800782E4();
                                break;

                            case 3:
                                func_80078364();
                                break;

                            case 4:
                                handleCombatCameraZoom();
                                break;

                            case 5:
                                func_80078748();
                                break;

                            case 6:
                                func_800787F0();
                                break;

                            case 7:
                                resolveBattleAbilityTiming();
                                break;

                            case 8:
                                func_80079030();
                                break;

                            case 9:
                                func_80079050();
                                break;

                            case 10:
                                func_800790BC();
                                break;

                            case 11:
                                func_800793C0();
                                break;

                            case 12:
                                func_800797BC();
                                break;

                            case 13:
                                func_8007980C();
                                break;

                            case 14:
                                func_8007983C();
                                break;
                            }

                            if (cameraMode < 4) {
                                if (cameraMode != 0) {
                                    func_800C0D78();
                                }
                            }
                            break;
                        }
                    }

                    if (D_800F190C) {
                        func_8008EC48(NULL);
                        func_8008AC78();
                        func_8008B28C();
                        SetGeomOffset(160, 112);

                        if (D_800F190C) {
                            func_800AEF94(&vs_scratch.viewMatrix);
                            vs_battle_processObjectDataQueue();
                            SetRotMatrix(&vs_scratch.viewMatrix);
                            SetTransMatrix(&vs_scratch.viewMatrix);
                            func_800941FC();
                        }
                    }

                    D_800F1868 = func_800CF060();
                    func_800CA2DC();
                    func_800CB83C();

                    for (i = 0; i < vs_gametime_vblanksPerFrame / 2; ++i) {
                        vs_main_setVibrateParams();
                        vs_main_updateBgColors();
                        vs_main_updateColorSlots();
                        vs_main_updateClutSlots();
                    }

                    drawScreenTransition(ot);
                    func_8007D734(ot);

                    if (D_800F196C == 1) {
                        func_800E511C();
                    } else if (D_800F196C == 3) {
                        func_800E5308();
                    }

                    if ((D_800F1B98 == 1) || (D_800F1B98 == 2)) {
                        SetDrawStp(&D_800F1988[vs_main_frameBuf], 1);
                        AddPrim(ot + 2080, &D_800F1988[vs_main_frameBuf]);
                    } else {
                        SetDrawStp(&D_800F1988[vs_main_frameBuf], 0);
                        AddPrim(ot + 2080, &D_800F1988[vs_main_frameBuf]);
                    }

                    func_800E45B4();
                    func_8007629C(ot + 2081);
                    func_8007DF98();
                } while (!(((vs_battle_screenTransitionStep == 1)
                               || (vs_battle_screenTransitionStep == 2))
                           && (vs_battle_screenTransitionAlpha == 255)));
            } while (!(((vs_battle_screenTransitionStep == 1)
                           || (vs_battle_screenTransitionStep == 2))
                       && (vs_battle_screenTransitionAlpha == 255)));
            func_8008A3A0();
        } while (vs_battle_screenTransitionStep != 2);
        func_80089098();
    }
}

void func_8007A824(void* arg0) { func_800C64D0(D_800F1870 + 0x2084, arg0); }

int syncCameraAnglesFromPosition(SphericalCamera* arg0)
{
    VECTOR toCamera;
    VECTOR toCameraNorm;
    int yaw;
    int pitch;

    toCamera.vx = (vs_scratch.camera.position.vx - vs_scratch.camera.lookAt.vx) / ONE;
    toCamera.vz = (vs_scratch.camera.position.vz - vs_scratch.camera.lookAt.vz) / ONE;
    toCamera.vy = (vs_scratch.camera.position.vy - vs_scratch.camera.lookAt.vy) / ONE;

    VectorNormal(&toCamera, &toCameraNorm);

    yaw = ratan2(toCameraNorm.vx, toCameraNorm.vz);
    yaw = (yaw + ONE) % ONE;
    vs_scratch.camera.angles.vy = yaw;
    pitch = ratan2(
        toCameraNorm.vy, SquareRoot12((toCameraNorm.vx * toCameraNorm.vx) / ONE
                                      + (toCameraNorm.vz * toCameraNorm.vz) / ONE));
    vs_scratch.camera.angles.vx = pitch;

    if (arg0 != NULL) {
        arg0->values.yaw = yaw;
        arg0->values.pitch = pitch;
        if (toCamera.vx != 0) {
            arg0->values.distance = (toCamera.vx * ONE) / toCameraNorm.vx;
        } else if (toCamera.vz != 0) {
            arg0->values.distance = (toCamera.vz * ONE) / toCameraNorm.vz;
        } else {
            arg0->values.distance = ONE / 4;
        }
    }
    return yaw;
}

void computeSphericalOffset(
    VECTOR* outPosition, VECTOR* basePosition, SphericalValues* angles)
{
    outPosition->vx = rsin(angles->yaw);
    outPosition->vz = rcos(angles->yaw);
    outPosition->vy = (rsin(angles->pitch) * ONE) / rcos(angles->pitch);
    VectorNormal(outPosition, outPosition);
    outPosition->vx = (outPosition->vx * angles->distance) + basePosition->vx;
    outPosition->vz = (outPosition->vz * angles->distance) + basePosition->vz;
    outPosition->vy = (outPosition->vy * angles->distance) + basePosition->vy;
}

void setCameraPositionFromAngles(SphericalValues* spherical)
{
    computeSphericalOffset(
        &vs_scratch.camera.position, &vs_scratch.camera.lookAt, spherical);
}

void setCameraLookAtFromAngles(SphericalValues* spherical)
{
    vs_scratch.camera.lookAt.vx = -rsin(spherical->yaw);
    vs_scratch.camera.lookAt.vz = -rcos(spherical->yaw);
    vs_scratch.camera.lookAt.vy =
        (-rsin(spherical->pitch) * 0x1000) / rcos(spherical->pitch);
    VectorNormal(&vs_scratch.camera.lookAt, &vs_scratch.camera.lookAt);
    vs_scratch.camera.lookAt.vx = (vs_scratch.camera.lookAt.vx * spherical->distance)
                                + vs_scratch.camera.position.vx;
    vs_scratch.camera.lookAt.vz = (vs_scratch.camera.lookAt.vz * spherical->distance)
                                + vs_scratch.camera.position.vz;
    vs_scratch.camera.lookAt.vy = (vs_scratch.camera.lookAt.vy * spherical->distance)
                                + vs_scratch.camera.position.vy;
}

void getCameraPosition(VECTOR* outPosition)
{
    outPosition->vx = vs_scratch.camera.position.vx;
    outPosition->vy = vs_scratch.camera.position.vy;
    outPosition->vz = vs_scratch.camera.position.vz;
}

void setCameraPosition(VECTOR* inPosition)
{
    vs_scratch.camera.position.vx = inPosition->vx;
    vs_scratch.camera.position.vy = inPosition->vy;
    vs_scratch.camera.position.vz = inPosition->vz;
}

void getCameraLookAt(VECTOR* outLookAt)
{
    outLookAt->vx = vs_scratch.camera.lookAt.vx;
    outLookAt->vy = vs_scratch.camera.lookAt.vy;
    outLookAt->vz = vs_scratch.camera.lookAt.vz;
}

void setCameraLookAt(VECTOR* inLookAt)
{
    vs_scratch.camera.lookAt.vx = inLookAt->vx;
    vs_scratch.camera.lookAt.vy = inLookAt->vy;
    vs_scratch.camera.lookAt.vz = inLookAt->vz;
}

void setCameraRoll(int arg0) { vs_scratch.camera.angles.vz = arg0; }

int getCameraRoll(void) { return vs_scratch.camera.angles.vz & 0xFFF; }

void vs_battle_updateViewMatrix(void)
{
    static const VECTOR initialUp = { 0, ONE, 0 };
    VECTOR delta;
    VECTOR right;
    VECTOR forward;
    VECTOR up = initialUp;
    SVECTOR negativePosition;
    MATRIX roll;
    UNUSED int _[8];
    vs_Scratch* scratch = &vs_scratch;

    setVector(&delta, (scratch->camera.position.vx - scratch->camera.lookAt.vx) / ONE,
        (scratch->camera.lookAt.vy - scratch->camera.position.vy) / ONE,
        (scratch->camera.lookAt.vz - scratch->camera.position.vz) / ONE);

    if (!(delta.vx | delta.vz)) {
        delta.vz = 1;
    }

    VectorNormal(&delta, &forward);
    OuterProduct0(&forward, &up, &right);
    VectorNormal(&right, &right);
    OuterProduct0(&right, &forward, &up);
    VectorNormal(&up, &up);
    vs_main_cameraBasis.m[0][0] = scratch->viewMatrix.m[0][0] = -right.vx;
    vs_main_cameraBasis.m[0][1] = scratch->viewMatrix.m[0][1] = right.vy;
    vs_main_cameraBasis.m[0][2] = scratch->viewMatrix.m[0][2] = right.vz;
    vs_main_cameraBasis.m[1][0] = scratch->viewMatrix.m[1][0] = -up.vx;
    vs_main_cameraBasis.m[1][1] = scratch->viewMatrix.m[1][1] = up.vy;
    vs_main_cameraBasis.m[1][2] = scratch->viewMatrix.m[1][2] = up.vz;
    vs_main_cameraBasis.m[2][0] = scratch->viewMatrix.m[2][0] = -forward.vx;
    vs_main_cameraBasis.m[2][1] = scratch->viewMatrix.m[2][1] = forward.vy;
    vs_main_cameraBasis.m[2][2] = scratch->viewMatrix.m[2][2] = forward.vz;
    roll.m[1][1] = roll.m[0][0] = rcos(scratch->camera.angles.vz);
    roll.m[1][0] = rsin(scratch->camera.angles.vz);
    roll.m[0][1] = -roll.m[1][0];
    roll.m[2][2] = ONE;
    roll.m[0][2] = roll.m[1][2] = roll.m[2][0] = roll.m[2][1] = 0;
    setVector(&delta, ONE * 9 / 8, ONE, ONE);
    ScaleMatrix(&roll, &delta);
    func_80041C68(&roll, &scratch->viewMatrix);
    setVector(&negativePosition, -scratch->camera.position.vx / ONE,
        -scratch->camera.position.vy / ONE, -scratch->camera.position.vz / ONE);
    ApplyMatrix(&scratch->viewMatrix, &negativePosition, (VECTOR*)scratch->viewMatrix.t);
    delta.vz = delta.vy = delta.vx = scratch->camera.farClip;
    ScaleMatrix(&scratch->viewMatrix, &delta);
    scratch->viewMatrix.t[0] = scratch->viewMatrix.t[0] * scratch->camera.farClip / ONE;
    scratch->viewMatrix.t[1] = scratch->viewMatrix.t[1] * scratch->camera.farClip / ONE;
    scratch->viewMatrix.t[2] = scratch->viewMatrix.t[2] * scratch->camera.farClip / ONE;
}

void vs_battle_lookAt(VECTOR* from, VECTOR* to, MATRIX* mat)
{
    static const VECTOR D_800689F8 = { 0, -ONE, 0 };
    VECTOR sp10;
    VECTOR sp20;
    VECTOR sp30;
    VECTOR sp40 = D_800689F8;
    UNUSED int _[2];

    sp10.vx = to->vx - from->vx;
    sp10.vy = to->vy - from->vy;
    sp10.vz = to->vz - from->vz;
    VectorNormal(&sp10, &sp30);
    OuterProduct0(&sp30, &sp40, &sp20);
    VectorNormal(&sp20, &sp20);
    OuterProduct0(&sp20, &sp30, &sp40);
    VectorNormal(&sp40, &sp40);
    mat->m[0][0] = sp20.vx;
    mat->m[1][0] = sp20.vy;
    mat->m[2][0] = sp20.vz;
    mat->m[0][1] = sp40.vx;
    mat->m[1][1] = sp40.vy;
    mat->m[2][1] = sp40.vz;
    mat->m[0][2] = sp30.vx;
    mat->m[1][2] = sp30.vy;
    mat->m[2][2] = sp30.vz;
}

void func_8007B0FC(void) { }

void func_8007B104(void) { }

void func_8007B10C(int arg0, int arg1, int arg2, short arg3, short arg4)
{
    vs_main_transformClutSlot(arg0, arg1, 0, arg2, arg3, arg4);
    vs_main_transformClutSlot(arg0, arg1, 1, arg2, arg3, arg4);
    vs_main_transformClutSlot(arg0, arg1, 2, arg2, arg3, arg4);
}

void transformSceneColors(int mode, int duration, short r, short g, short b)
{
    vs_main_transformClutSlot(mode, duration, 0, r, g, b);
    vs_main_transformClutSlot(mode, duration, 1, r, g, b);
    vs_main_transformClutSlot(mode, duration, 2, r, g, b);
    vs_main_transformColorSlot(mode, duration, 0, r, g, b);
    vs_main_transformClutSlot(mode, duration, 0xD, r, g, b);
}

void transformActorColors(int mode, int duration, int actor, short r, short g, short b)
{
    if (actor < 9) {
        vs_main_transformClutSlot(mode, duration, actor + 4, r, g, b);
        vs_main_transformColorSlot(mode, duration, actor + 1, r, g, b);
    }
}

void transformBackgroundColors(int mode, int duration, short r, short g, short b)
{
    vs_main_transformBgColors(mode, duration, r, g, b);
}

void func_8007B378(int arg0, u_short* arg1, int arg2, int arg3)
{
    vs_main_loadClutTransition(arg0, 0, arg1, arg3);
    // BUG: Missing last parameter to vs_main_loadClutTransition
    vs_main_loadClutTransition(arg0, 1, arg1 + 0x100);
    vs_main_loadClutTransition(arg0, 2, arg1 + 0x200);
}

void func_8007B3D0(int arg0, int arg1, u_short* arg2, int arg3)
{
    vs_main_loadClutTransition(arg0, arg1 + 4, arg2, arg3);
}

void func_8007B3F0(int arg0, CVECTOR* arg1) { vs_main_fadeBgColors(arg0, arg1); }

void func_8007B410(void)
{
    func_8007B10C(0xD, 4, -4, -4, 0);
    vs_main_setClutState(0);
    func_8006C2A0();
    func_8008B4BC(1);
    func_8008B4C8(0);
    func_8008E480(1);
    D_800F1968 = 1;
}

void func_8007B470(void)
{
    vs_main_setClutState(1);
    transformSceneColors(8, 4, 0, 0, 0);
    func_8006C250();
    func_8008B4BC(0);
    func_8008E480(0);
    D_800F1968 = 0;
}

void func_8007B4C4(void)
{
    cameraMode = 2;
    func_8007B470();
    if (D_800F1864 != 0) {
        func_8009E5C4(0);
    }
}

void func_8007B508(void)
{
    if (!(getStateFlag(menuFSubmenu))
        || ((getStateFlag(menuFSubmenu)) == menuFTimeAttackEnd)
        || ((getStateFlag(menuFSubmenu)) == menuFHealBonus)) {
        if (isArtOrAbilityUnlocked() != 0) {
            cameraMode = 5;
            if (D_800F1864 != 0) {
                func_8009E070(0, NULL, 6);
                func_8006F848();
            }
            setCloudstonesPaused(1);
            return;
        }
    }
    if ((D_800F19CC->unk8.actionIndex != 0)
        && !((vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked))
        && (D_800F19CC->unk8.sourceEffects.kind == 0) && (D_800F19CC->unk2C07 == 0)
        && (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)) {
        cameraMode = 5;
        if (D_800F1864 != 0) {
            func_8009E070(0, NULL, 6);
            func_8006F848();
        }
        setCloudstonesPaused(1);
        return;
    }
    func_8007B4C4();
}

void func_8007B63C(void)
{
    u_int temp_v0_2;

    if ((D_800F19CC->unk8.actionIndex != 0)
        && !((vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked))
        && (D_800F19CC->unk8.sourceEffects.kind == 0) && (D_800F19CC->unk2C07 == 0)
        && (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0)) {
        cameraMode = 6;
        func_8007B410();
        displaySceneMessage(0xC, D_800F19CC->unk8.actionIndex, 1);
        vs_main_actions[D_800F19CC->unk8.actionIndex].unlocked = 1;
        return;
    }
    temp_v0_2 = isArtOrAbilityUnlocked();
    cameraMode = 6;
    func_8007B410();
    setArtAndAbilityToUnlock(temp_v0_2 >> 0x10, temp_v0_2 & 0xFFFF);
}

void func_8007B764(void)
{
    if ((getStateFlag(0xAB)) >= 3) {
        if (lootListHead != NULL) {
            func_800CB158(lootListHead);
            cameraMode = 4;
            func_8007B410();
            return;
        }
        func_8007B508();
        return;
    }
    func_8007B4C4();
}

void func_8007B7DC()
{
    if (getStateFlag(0xAB) >= 3) {
        func_800CB23C();
        cameraMode = 3;
        func_8007B410();
        return;
    }
    func_8007B764();
}

void func_8007B834(void)
{
    updateMenu();
    if (getMenuResult()->state != menuResultStateOpen) {
        func_8007B470();
        freeMenuItems();
        func_8007B764();
    }
}

void func_8007B884(void)
{
    updateMenu();
    if (getMenuResult()->state != menuResultStateOpen) {
        if (D_800F1864 != 0) {
            func_8007B470();
        }
        freeMenuItems();
        if (D_800F1860 != 0) {
            func_8007B4C4();
        } else {
            func_8007B508();
        }
    }
}

void func_8007B908(void)
{
    if (!(D_800F1868 & 3)) {
        func_8007B63C();
    }
}

void func_8007B938(void)
{
    updateMenu();
    if ((getMenuResult()->state != menuResultStateOpen) && (func_800CB45C() == 0)) {
        func_8007B470();
        freeMenuItems();
        func_800CB50C();
        func_8007B508();
    }
}

void func_8007B9A0(void)
{
    D_800F1860 = 0;
    D_800F1864 = 0;
    func_8007B7DC();
}

void func_8007B9CC(void)
{
    D_800F1860 = 0;
    D_800F1864 = 1;
    func_8007B764();
}

int updateScriptMenu(void)
{
    switch (cameraMode) {
    case 3:
        func_8007B834();
        return 1;
    case 4:
        func_8007B884();
        return 1;
    case 5:
        func_8007B908();
        return 1;
    case 6:
        func_8007B938();
        return 1;
    default:
        return 0;
    }
}

void showMiscLoot(int firstId, int firstCount, int secondId, int secondCount)
{
    vs_LootListNode* temp_a0;
    vs_LootListNode* temp_v0;

    temp_v0 = vs_main_allocHeapR(sizeof *temp_v0);
    if (temp_v0 != NULL) {
        vs_main_bzero(temp_v0, sizeof *temp_v0);
        temp_v0->loot.misc[0].id = firstId;
        if (firstId & 0xFFFF) {
            temp_v0->loot.misc[0].count = firstCount;
            temp_v0->loot.misc[0].difficultyFlags = 3;
            temp_v0->actorSlot |= 1;
        }
        temp_v0->loot.misc[1].id = secondId;
        if (secondId & 0xFFFF) {
            temp_v0->loot.misc[1].count = secondCount;
            temp_v0->loot.misc[1].difficultyFlags = 3;
            temp_v0->actorSlot |= 1;
        }
        if (temp_v0->actorSlot != 0) {
            temp_a0 = lootListHead;
            temp_v0->actorSlot = actorSlotNone;
            lootListHead = temp_v0;
            temp_v0->next = temp_a0;
        } else {
            vs_main_freeHeapR(temp_v0);
        }
    }
    if (lootListHead != NULL) {
        D_800F1860 = 1;
        func_800CB158(lootListHead);
        cameraMode = 4;
        func_8007B410();
        return;
    }
    func_8007B4C4();
}

void vs_battle_forgetZoneEnemies(int arg0, int arg1) { forgetZoneEnemies(arg0, arg1); }

/**
 * Starts the on-screen timer. Its time is copied to state flags 0xA0-0xA3 every frame
 * (see updateBattleTimer).
 * @param time Start time for a countdown, as hours << 24 | minutes << 16 | seconds << 8.
 */
void startBattleTimer(
    enum BattleTimerMode mode, enum BattleTimerLifetime lifetime, int time)
{
    vs_main_battleTimer.mode = mode;
    vs_main_battleTimer.lifetime = lifetime;
    vs_main_battleTimer.time.t.h = 0;
    vs_main_battleTimer.time.t.m = 0;
    vs_main_battleTimer.time.t.s = 0;
    vs_main_battleTimer.time.t.f = 0;

    if (mode != battleTimerCountUp) {
        vs_main_battleTimer.time.t.f = time % 256;
        vs_main_battleTimer.time.t.s = (time / 256) % 256;
        vs_main_battleTimer.time.t.m = (time / 65536) % 256;
        vs_main_battleTimer.time.t.h = (time / 16777216) % 256;
    }

    vs_battle_setStateFlag(0xA0, vs_main_battleTimer.time.t.f);
    vs_battle_setStateFlag(0xA1, vs_main_battleTimer.time.t.s);
    vs_battle_setStateFlag(0xA2, vs_main_battleTimer.time.t.m);
    vs_battle_setStateFlag(0xA3, vs_main_battleTimer.time.t.h);
    func_800CB550();
}

// Stops the on-screen timer, clears its time and hides it
void stopBattleTimer(void)
{
    vs_main_battleTimer.mode = battleTimerOff;
    vs_main_battleTimer.time.t.h = 0;
    vs_main_battleTimer.time.t.m = 0;
    vs_main_battleTimer.time.t.s = 0;
    vs_main_battleTimer.time.t.f = 0;
    vs_battle_setStateFlag(0xA0, 0);
    vs_battle_setStateFlag(0xA1, vs_main_battleTimer.time.t.s);
    vs_battle_setStateFlag(0xA2, vs_main_battleTimer.time.t.m);
    vs_battle_setStateFlag(0xA3, vs_main_battleTimer.time.t.h);
    func_800CB560();
}

void pauseBattleTimer(int arg0)
{
    if (arg0 != 0) {
        int temp_v1 = vs_main_battleTimer.mode;
        vs_main_battleTimer.mode = battleTimerOff;
        vs_main_battleTimer.savedMode = temp_v1;
        func_800CB560();
        return;
    }
    vs_main_battleTimer.mode = vs_main_battleTimer.savedMode;
    func_800CB550();
}

/**
 * Hides or shows the UI (D_800EB9AF, see the status renderer in
 * 5BF94.c) and the minimap (D_800F1CD6).
 * @param hidden Nonzero = hide both, 0 = show both.
 * @return hidden
 */
int setUiHidden(int hidden)
{
    if (hidden != 0) {
        func_800CB654(1);
        func_8008B4C8(0);
    } else {
        func_800CB654(0);
        func_8008B4C8(1);
    }

    return hidden;
}

int cullOccludingGeometry(int cull)
{
    clearCulledGeometry();
    return renderAllGeometry = ~cull & 1;
}

/**
 * Sets whether loading a zone with different music than the current music switches to
 * it, otherwise the music keeps playing.
 * @param enable 1 to switch the music.
 */
int setSwitchZoneMusic(int enable) { return zoneContext.switchMusic = enable; }

void startEffect(int effectId, int actorSlot)
{
    VisualEffectRequest request;
    int i;

    int count = 0;
    vs_Actor** actors = vs_battle_actors;

    request.count = 1;
    request.source.type = 5;
    request.effectId = effectId;
    request.otherCount = 0;
    request.source.value.position.vz = 0;
    request.source.value.position.vy = 0;
    request.source.value.position.vx = 0;
    request.targets[0].type = 4;
    request.targets[0].value.actor.actor = actorSlot;
    request.targets[0].value.actor.part = 0;

    for (i = 0; i < 16; ++i) {
        if ((actors[i] != NULL) && (i != actorSlot)) {
            request.others[count] = i;
            ++count;
        }
    }

    request.otherCount = count;
    func_800CF0E8(&request, 0, 0);
}

void triggerEffectStage(int arg0) { func_800CEF74(arg0); }

int getEffectState(void) { return func_800CF48C(); }

void effectNop(void) { }

int isEffectStageReady(void) { return func_800CEEBC() != 0; }

void showCurrentRoom(void) { showRoom(0); }

void hideCurrentRoom(void) { hideRoom(0); }

void enableActor(int actorSlot)
{
    if (vs_battle_actors[actorSlot] != NULL) {
        vs_battle_setActorFlags(
            actorSlot, vs_battle_getActorFlags(actorSlot) | vsBattleActorFlagEnabled);
    }
}

void enableAllActors(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        enableActor(i);
    }
}

void disableActor(int actorSlot)
{
    if (vs_battle_actors[actorSlot] != NULL) {
        vs_battle_setActorFlags(
            actorSlot, vs_battle_getActorFlags(actorSlot) & ~vsBattleActorFlagEnabled);
    }
}

void disableAllActors(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        disableActor(i);
    }
}

UNUSED int isWeaponDrawn(int actor) { return vs_battle_actors[actor]->weaponDrawn & 1; }

void setWeaponDrawn(int arg0, int arg1)
{
    if (arg1 == 2) {
        vs_battle_actors[arg0]->weaponDrawn ^= 1;

        if (vs_battle_actors[arg0]->weaponDrawn & 1) {
            func_8009D934(arg0, 1, 0);
        } else {
            func_8009D934(arg0, 0, 0);
        }
    } else if (arg0 != 0) {
        if ((vs_battle_actors[arg0]->role == actorRoleEngagedEnemy)
            || (vs_battle_actors[arg0]->role == actorRoleDisengaged)) {
            if (arg1 != 0) {
                vs_battle_actors[arg0]->role = actorRoleEngagedEnemy;
            } else {
                vs_battle_actors[arg0]->role = actorRoleDisengaged;
            }
        }
    } else {
        (*vs_battle_actors)->weaponDrawn &= ~1;
        (*vs_battle_actors)->weaponDrawn |= arg1;
        func_8009D934(0, arg1, 1);
    }
    if (arg0 == 0) {
        func_800CB660(vs_battle_player->weaponDrawn & 1);
    }
}

void func_8007C1D8(int arg0, int arg1)
{
    if (vs_battle_actors[arg0] != 0) {
        if (arg1 != 0) {
            vs_battle_actors[arg0]->role = actorRoleEngagedEnemy;
            return;
        }
        vs_battle_actors[arg0]->role = actorRoleDisengaged;
    }
}

/**
 * Gets an actor's HP as a percentage of its maximum, at least 1 while it is alive.
 * @return The percentage, or 0 if the actor has no stats or is dead.
 */
int getActorHpPercent(int actor)
{
    vs_ActorStats* stats = vs_battle_actors[actor]->stats;

    if (stats != NULL) {
        if (stats->currentHp > 0) {

            int percent = (stats->currentHp * 100) / stats->maxHp;

            if (percent == 0) {
                percent = 1;
            }

            return percent;
        }
    }

    return 0;
}

/**
 * Restores an actor's HP, MP and limb HP to their maximums, sets its risk and action
 * delay to 0 and removes all status effects.
 */
void fullyRestoreActor(int actorSlot)
{

    if (vs_battle_actors[actorSlot] != NULL) {

        vs_ActorStats* stats = vs_battle_actors[actorSlot]->stats;

        if (stats != NULL) {
            int i;

            stats->risk = 0;
            stats->cooldown = 0;
            stats->currentHp = stats->maxHp;
            stats->currentMp = stats->maxMp;

            for (i = 0; i < 6; ++i) {
                stats->limbs[i].currentHp = stats->limbs[i].maxHp;
            }

            func_80086754(0x7FFFFFFF, stats);

            D_800F5160 = 0;
        }
    }
}

void func_8007C31C(void) { func_80086754(0, vs_battle_player->stats); }

void triggerActorDeath(int actorSlot, int animate)
{
    startActorDeath(actorSlot, NULL, animate);
}

/**
 * Sets the frame rate, the frame loop waits the matching number of vblanks.
 * @return The number of vblanks each frame lasts.
 */
int setFrameRate(FrameRate rate)
{
    if ((rate == frameRateFull) || (rate == frameRateHalf)) {
        vs_gametime_vblanksPerFrame = rate;
    }

    return vs_gametime_vblanksPerFrame;
}

int getScreenTransitionPhase(void)
{
    switch (vs_battle_screenTransitionStep) {
    case 1:
    case 2:
        return screenTransitionWarpOut;
    case 3:
        return screenTransitionWarpLoading;
    case 4:
        return screenTransitionWarpIn;
    case 5:
        return screenTransitionOut;
    case 6:
        return screenTransitionOutDone;
    case 7:
        return screenTransitionIn;
    case 0:
    default:
        return screenTransitionIdle;
    }
}

void vs_battle_enableDispMask(void) { enableDispMask(); }

void vs_battle_disableDispMask(void) { disableDispMask(); }

void setScreenTransition(int effect, int speed, int angle)
{
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    vs_battle_screenTransitionWipeAngle = angle;
}

void setScreenTransitionWipeAngle(int angle)
{
    vs_battle_screenTransitionWipeAngle = angle;
}

void startScreenTransitionOut(int effect, int speed, int angle)
{
    if (vs_battle_screenTransitionStep == 1 || vs_battle_screenTransitionStep == 2) {
        return;
    }

    vs_battle_screenTransitionStep = 5;
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    vs_battle_screenTransitionWipeAngle = angle;
}

void startScreenTransitionIn(int effect, int speed, int angle)
{
    vs_battle_screenTransitionStep = 7;
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    vs_battle_screenTransitionWipeAngle = angle;
}

void skipRoomSeen(void) { recordRoomSeen = 0; }

/** Starts a warp to a map in the current zone, with a screen transition. */
int warpToMap(vs_Warp* warp, int effect, int speed)
{
    vs_battle_spawnPoint = *warp;
    vs_battle_screenTransitionStep = 1;
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    vs_battle_spawnPoint.zndId = zoneContext.zndId;
    loadMpd(warp->mpdId);
    func_8009E5C4(0);
    func_800A0A1C(0, 1);
    func_8008B8F8(NULL);

    return 1;
}

/** As warpToMap, but records the door within one tile of the player as the one entered.
 */
void warpToMapThroughDoor(vs_Warp* warp, int effect, int speed)
{
    vs_ActorPosition sp10;

    warpToMap(warp, effect, speed);
    vs_battle_getActorPosition(0, &sp10);
    func_8008B960(sp10.tile.x, sp10.tile.z, sp10.tile.surface);
}

/** Starts a warp to a map in another zone, with a screen transition. */
int warpToZone(vs_Warp* warp, int effect, int speed)
{
    vs_battle_spawnPoint = *warp;
    vs_battle_screenTransitionStep = 2;
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    loadZnd(warp->zndId);
    func_8009E5C4(0);
    func_800A0A1C(0, 1);
    func_8008B8F8(NULL);
    return 1;
}

/** As warpToZone, but records the door within a tile of the player as the one entered. */
void warpToZoneThroughDoor(vs_Warp* warp, int effect, int speed)
{
    vs_ActorPosition sp10;

    warpToZone(warp, effect, speed);
    vs_battle_getActorPosition(0, &sp10);
    func_8008B960(sp10.tile.x, sp10.tile.z, sp10.tile.surface);
}

int func_8007C694(int arg0, int arg1, int arg2, int effect, int speed)
{
    vs_ActorPosition sp10;
    int temp_v1_2;
    int var_a0;
    int zndId;
    int mpdId;

    zndId = vs_main_locationZoneMapIds[arg0 * 2];
    mpdId = vs_main_locationZoneMapIds[arg0 * 2 + 1];

    vs_battle_spawnPoint.x = arg1;
    vs_battle_spawnPoint.z = arg2;
    vs_battle_spawnPoint.triggerTile.arrivalSurface = 0;

    vs_battle_getActorPosition(0, &sp10);

    temp_v1_2 = sp10.position.pad + 0x200;
    var_a0 = temp_v1_2 - ((temp_v1_2 / ONE) * ONE);
    if (var_a0 < 0) {
        var_a0 += 0x3FF;
    }

    vs_battle_screenTransitionStep = 1;
    vs_battle_screenTransitionEffect = effect;
    vs_battle_screenTransitionSpeed = speed;
    vs_battle_spawnPoint.facing = var_a0 >> 10;
    vs_battle_spawnPoint.faceCamera = 0;

    if (zndId != vs_battle_spawnPoint.zndId) {
        vs_battle_screenTransitionStep = 2;
        loadZnd(zndId);
    } else if (mpdId != vs_battle_spawnPoint.mpdId) {
        vs_battle_screenTransitionStep = 1;
        loadMpd(mpdId);
    }

    vs_battle_spawnPoint.zndId = zndId;
    vs_battle_spawnPoint.mpdId = mpdId;
    func_8006C250();
    func_800A0A1C(0, 1);
    func_8008B8F8(NULL);

    return 1;
}

int getRoomId(int zoneId, int mapId)
{
    int i;

    for (i = 0; i < 512; ++i) {
        if (zoneId == vs_main_locationZoneMapIds[i * 2]
            && mapId == vs_main_locationZoneMapIds[i * 2 + 1]) {
            return i;
        }
    }
    return 0;
}

int vs_battle_getCurrentRoomId(void)
{
    return getRoomId(zoneContext.zndId, zoneContext.mapId);
}

void playActorSfx(int arg0, int arg1)
{
    if ((vs_battle_actors[arg0] != 0) && (arg0 < 16)) {
        func_800AE4FC((vs_ShpModel*)vs_battle_actors[arg0]->entity, arg1);
    }
}

int func_8007C8F0(void) { return 0; }

/**
 * Queues the loading of an SHP model file.
 * @param modelId SHP model id.
 * @return The slot used plus one, or 0 if no slot was free.
 */
int queueShpLoad(int modelId)
{
    vs_ObjectData objectData;

    objectData.fileId = modelId;
    objectData.dataType = objectDataLoadShp;
    objectData.index = 0;

    return vs_battle_populateDataSlot(&objectData) + 1;
}

int spawnModelActor(u_int actorSlot, int modelId, vs_TilePosition* tile)
{
    UNUSED int _[6];
    ShpActor* temp_v0;
    vs_Actor** temp_s1;
    int s0;

    if (actorSlot < 16) {
        if (vs_battle_actors[actorSlot] == NULL) {
            temp_s1 = &vs_battle_actors[actorSlot];
            temp_v0 = vs_main_allocHeap(sizeof *temp_v0);
            *temp_s1 = &temp_v0->actor;
            temp_v0->actor.stats = &temp_v0->stats;
            temp_v0->actor.modelType = actorModelShp;
            temp_v0->actor.entity = &temp_v0->model.unk0;
            temp_v0->actor.attachmentBuffers[0] = &temp_v0->wepModels[0];
            temp_v0->actor.attachmentBuffers[1] = &temp_v0->wepModels[1];
            func_80076D50(actorSlot, modelId, 0, 0, 6);
            s0 = func_80077078(&temp_v0->actor, actorSlot, modelId, tile, 0);
            func_800E6178(*temp_s1, -1);
            return s0 + 1;
        }
    }
    return 0;
}

/**
 * Sets both weapon models of an actor, using the ids as in setActorWeaponModel.
 */
void setActorWeaponModels(int actorSlot, int bladeWepId, int shieldWepId)
{
    vs_Actor* actor = vs_battle_actors[actorSlot];

    if (actor != NULL) {
        setActorWeaponModel(actor, actorSlot, bladeWepId, 0, 0);
        setActorWeaponModel(actor, actorSlot, shieldWepId, 1, 0);
    }
}

/**
 * Gives an actor the weapon models of the weapons it has equipped.
 */
void restoreActorWeaponModels(int actorSlot)
{
    vs_ActorStats* stats;
    vs_Actor* actor = vs_battle_actors[actorSlot];

    if (actor == NULL) {
        return;
    }

    stats = actor->stats;

    if (stats == NULL) {
        return;
    }

    if (stats->weapon.blade.id != 0) {
        setActorWeaponModel(
            actor, actorSlot, stats->weapon.wepId, 0, stats->weapon.blade.material);
    } else {
        setActorWeaponModel(actor, actorSlot, 0, 0, 0);
    }

    if (stats->shield.base.id != 0) {
        setActorWeaponModel(
            actor, actorSlot, stats->shield.wepId, 1, stats->shield.base.material);
    } else {
        setActorWeaponModel(actor, actorSlot, 0, 0, 0);
    }
}

void enqueueEsq(int index, int effectId)
{
    vs_ObjectData objData;

    objData.dataType = objectDataLoadSeq;
    objData.index = index;
    objData.fileId = effectId;
    objData.param.seqType = seqTypeEffect;
    vs_battle_populateDataSlot(&objData);
}

void unloadEsqAndEtm(int arg0) { func_8009CC20(arg0, 1); }

void enqueueEsqAndEtm(int index, int effectId, int textureSlot)
{
    vs_ObjectData objData;

    objData.dataType = objectDataLoadSeq;
    objData.index = index;
    objData.fileId = effectId;
    objData.param.seqType = seqTypeEffectTextured;
    objData.unk11 = textureSlot;
    vs_battle_populateDataSlot(&objData);
}

void enqueueEtm(int index, int effectId, int textureSlot)
{
    vs_ObjectData objData;

    objData.dataType = objectDataLoadEtm;
    objData.index = index;
    objData.fileId = effectId;
    objData.unk11 = textureSlot;
    vs_battle_populateDataSlot(&objData);
}

void unloadEtm(int arg0) { func_8009D208(arg0); }

void selectEventData(int arg0) { func_8009CE9C(arg0); }

void func_8007CC8C(void) { func_8009CFA0(); }

int getEmptyObjectDataSlot(void) { return vs_battle_getEmptyObjectDataSlot(); }

void setNearClip(int arg0)
{
    vs_main_nearClip = arg0;
    func_80098160(arg0);
}

void vs_battle_setProjectionDistance(int projectionDistance)
{
    vs_main_projectionDistance = projectionDistance;
    SetGeomScreen(projectionDistance);
}

void setFarClip(int farClip, int fogDepthOverridden)
{
    vs_scratch.camera.farClip = farClip;

    if (!fogDepthOverridden) {
        if (farClip < 0) {
            farClip += 7;
        }
        farClip >>= 3;
        if (farClip > 0x800) {
            farClip = 0x800;
        } else if (farClip < 0) {
            farClip = 0;
        }
        setFogDepth(farClip);
    }
}

void initialiseCameraFromSpherical(
    VECTOR* outputPos, VECTOR* outputLookAt, int facing, int mode)
{
    vs_ActorPosition sp10;
    int temp_v0;
    int var_v0;

    if (facing != -1) {
        var_v0 = facing;
        temp_v0 = vs_battle_cameraCurrentSpherical.values.yaw;
        if (facing < 0) {
            var_v0 = facing + 7;
        }
        vs_battle_cameraCurrentSpherical.delta.pitch = (facing - ((var_v0 >> 3) * 8))
                                                    << 9;
        vs_battle_cameraCurrentSpherical.values.yaw = (facing - ((var_v0 >> 3) * 8)) << 9;
    }
    if (mode == 1) {
        vs_battle_cameraCurrentSpherical.initialDistance = 0x600;
        vs_battle_cameraCurrentSpherical.values.distance = 0x600;
        vs_battle_cameraCurrentSpherical.delta.mode = 0;
    } else if (mode == 2) {
        vs_battle_cameraCurrentSpherical.initialDistance = 0x900;
        vs_battle_cameraCurrentSpherical.values.distance = 0x900;
        vs_battle_cameraCurrentSpherical.delta.mode = mode;
    }
    vs_battle_getActorPosition(0, &sp10);
    outputLookAt->vx = sp10.position.vx << 0xC;
    outputLookAt->vy = (sp10.position.vy << 0xC) + 0xFFFA6000;
    outputLookAt->vz = sp10.position.vz << 0xC;
    clampPositionToZoneBounds(outputLookAt, outputLookAt);
    computeSphericalOffset(
        outputPos, outputLookAt, &vs_battle_cameraCurrentSpherical.values);
}

/**
 * Sets the camera's pitch to one of three presets, running from a shallow view to a
 * steep one. Any value other than the two non-default presets selects the default.
 */
void setCameraPitchPreset(int pitch)
{
    if ((pitch == -0x300) || (pitch == -0x80)) {
        vs_battle_cameraCurrentSpherical.values.pitch = pitch;
        return;
    }
    vs_battle_cameraCurrentSpherical.values.pitch = -0x180;
}

void func_8007CEA0(int arg0) { func_8009E5C4(arg0); }

void func_8007CEC0(void)
{
    int i;
    for (i = 0; i < 16; ++i) {
        if (vs_battle_actors[i] != NULL) {
            func_8007CEA0(i);
        }
    }
}

/**
 * Finds the slot of an actor from its shpId.
 * @return The slot, or 1 if there is no such actor.
 */
int getActorSlotByShpId(int shpId)
{
    u_int i;

    for (i = 0; i < 16; ++i) {
        if ((vs_battle_actors[i] != 0) && (vs_battle_actors[i]->shpId == shpId)) {
            return i;
        }
    }

    return 1;
}

vs_Actor* getActor(int actorSlot) { return vs_battle_actors[actorSlot]; }

int countActorsByRole(enum ActorRole role)
{
    u_int i;
    u_int count = 0;

    for (i = 0; i < 16; ++i) {
        if ((vs_battle_actors[i] != 0) && (vs_battle_actors[i]->role == role)) {
            ++count;
        }
    }

    return count;
}

int hasScriptedDefeat(int arg0)
{
    if (vs_battle_actors[arg0] != 0) {
        return vs_battle_actors[arg0]->scriptedDefeat;
    }
    return 0;
}

void walkActorToCoordinate(int arg0, SVECTOR* arg1)
{
    func_800A0A1C(arg0, 2);
    func_800E527C(arg0, arg1->vx, arg1->vz);
}

int isActorWalkDone(int arg0)
{
    int temp_v0 = func_800E5154(arg0);
    if (temp_v0 == 0) {
        func_800A0A1C(arg0, func_800A0A74(arg0) & ~2);
        return 1;
    }
    return temp_v0 == 2;
}

/**
 * Wakes an actor, or puts it into a dormant state. A dormant actor is in state 0x20
 * (also used for dead actors), so the enemy AI skips it (and drops it from its alert
 * list), is skipped by target selection (actorRoleDormant) and loses its target marker.
 * The model is not affected (see vs_battle_setActorFlags).
 * @param awake 0 = make dormant, nonzero = wake (only if currently commandStateDormant).
 * @return awake
 */
int setActorAwake(int actorSlot, int awake)
{
    if (awake != 0) {
        if (vs_battle_actors[actorSlot] != NULL) {
            if (vs_battle_actors[actorSlot]->commandState == commandStateDormant) {
                vs_battle_actors[actorSlot]->commandState = commandStateNone;
                vs_battle_actors[actorSlot]->role &= ~actorRoleDormant;
            }
        }
    } else {
        if (vs_battle_actors[actorSlot] != NULL) {
            vs_battle_actors[actorSlot]->commandState = commandStateDormant;
            vs_battle_actors[actorSlot]->role |= actorRoleDormant;
            func_80095B7C(actorSlot, 0);
            func_80095B7C(actorSlot, 0x40);
        }
    }

    return awake;
}

/**
 * Applies setActorAwake to every actor except actor 0 (the player).
 * @param awake 0 = make dormant, nonzero = wake.
 * @return awake
 */
int setActorsAwake(int awake)
{
    int i;

    for (i = 1; i < 16; ++i) {
        setActorAwake(i, awake);
    }

    return awake;
}

/**
 * Removes or returns actor from or to the scene's actor list, without freeing it.
 * Not to be confused with setActorAwake, which keeps the actor in the list.
 * @param inactive Nonzero = remove from the scene, 0 = put back.
 */
void setActorInactive(int actorSlot, int inactive)
{
    int listChanged;
    vs_Actor* actor = vs_battle_actors[actorSlot];

    if (actor != NULL) {
        if (inactive != 0) {
            listChanged = removeCombatant(actor);

            setActorInactiveFlag(actorSlot, inactive);

            if (listChanged != 0) {
                func_800E7608(actorSlot);
                func_800DEC88(NULL);
            }
        } else {
            listChanged = insertCombatant(actor);

            setActorInactiveFlag(actorSlot, 0);

            if (listChanged != 0) {
                func_800E5998();
                func_800DEC88(NULL);
            }
        }
    }
}

/**
 * Returns an actor to normal control: idle, with any movement command cancelled.
 * @param actorSlot Actor slot.
 */
void releaseActorControl(int actorSlot)
{
    vs_Actor* actor = vs_battle_actors[actorSlot];

    if ((actor != NULL) && (actor->commandState != commandStateDormant)) {
        actor->commandState = commandStateNone;
    }

    cancelActorMotion(actorSlot);
}

int isActionUnlocked(u_int arg0)
{
    if ((arg0 - 1) < 0xFF) {
        return vs_main_actions[arg0].unlocked;
    }
    return 0;
}

void setActionUnlocked(u_int arg0)
{
    if ((arg0 - 1) < 0xFF) {
        vs_main_actions[arg0].unlocked = 1;
    }
}

void despawnActor(int arg0) { removeActorBySlot(arg0, 0); }

void func_8007D360(void)
{
    D_800F1B98 = 0;
    D_800F1B9C = 0;
    D_800F1A20 = 0;
    setVector(&D_800F1A28, 0, 0, 0);
    setVector(&D_800F1A30, ONE, ONE, 0);
    D_800F1A78.r = 0x80;
    D_800F1A78.g = 0x80;
    D_800F1A78.b = 0x80;
    D_800F1A9C[0] = 0x80;
    D_800F1A9C[1] = 0x80;
    D_800F1A9C[2] = 0x80;
    D_800F1A68.vx = 0;
    D_800F1A68.vy = 0;
    D_800F1A68.vz = 0;
    D_800F1A44 = 0;
    framebufferEffectUsesPreviousFrame = 0;
}

void func_8007D3F8(void)
{
    D_800F1ABC = NULL;
    func_8007D360();
}

void func_8007D41C(void)
{
    int i;
    POLY_FT4* poly;
    SetPolyFT4(&D_800F1ABC->poly[0]);
    setRGB0(&D_800F1ABC->poly[0], D_800F1A78.r, D_800F1A78.g, D_800F1A78.b);
    SetSemiTrans(&D_800F1ABC->poly[0], 1);
    setUV4(&D_800F1ABC->poly[0], 0, 0, 64, 0, 0, 223, 64, 223);
    for (i = 0; i < 10; ++i) {
        (i + D_800F1ABC->poly)[0] = D_800F1ABC->poly[0];
        poly = (POLY_FT4*)(i * sizeof(POLY_FT4) + (u_long)D_800F1ABC);
        setXY4(poly, i * 64, 0, i * 64 + 64, 0, i * 64, 223, i * 64 + 64, 223);
        D_800F1ABC->poly[i].tpage = GetTPage(2, 0, i * 64, 0);
    }
    setUV4(&D_800F1ABC->poly[4], 0, 0, 63, 0, 0, 223, 63, 223);
    setUV4(&D_800F1ABC->poly[9], 0, 0, 63, 0, 0, 223, 63, 223);
    SetSprt(&D_800F1ABC->sprite[0]);
    setRGB0(&D_800F1ABC->sprite[0], D_800F1A78.r, D_800F1A78.g, D_800F1A78.b);
    SetSemiTrans(&D_800F1ABC->sprite[0], 1);
    setUV0(&D_800F1ABC->sprite[0], 0, 0);
    setWH(&D_800F1ABC->sprite[0], 64, 223);
    for (i = 0; i < 10; ++i) {
        (i + D_800F1ABC->sprite)[0] = D_800F1ABC->sprite[0];
    }
}

void func_8007D734(void* arg0)
{
    MATRIX transform;
    VECTOR translation;
    SVECTOR vertex;
    VECTOR projected;
    RECT clip;
    long flag;
    int i;

    memset(&clip, 0, sizeof(clip));

    if (D_800F1B98 == 2) {
        translation.vx = D_800F1A68.vx + 160;
        translation.vy = D_800F1A68.vy + 112;
        RotMatrix_gte(&D_800F1A28, &transform);
        TransMatrix(&transform, &translation);
        ScaleMatrix(&transform, &D_800F1A30);
        SetRotMatrix(&transform);
        SetTransMatrix(&transform);

        if ((D_800F1A28.vz & 0xFFF) || D_800F1A30.vx != ONE
            || D_800F1A30.vy != D_800F1A30.vx) {
            for (i = 0; i < 5; ++i) {
                POLY_FT4* topLeft;
                POLY_FT4* topRight;
                POLY_FT4* bottomLeft;
                POLY_FT4* bottomRight;

                setRGB0(&D_800F1ABC->poly[(vs_main_frameBuf * 5) + i], D_800F1A78.r,
                    D_800F1A78.g, D_800F1A78.b);

                if (!(D_800F1A28.vz & 0xFFF) && framebufferEffectUsesPreviousFrame) {
                    D_800F1ABC->poly[(vs_main_frameBuf * 5) + i].tpage = GetTPage(
                        2, D_800F1B9C, i * 64 + ((vs_main_frameBuf ^ 1) * 320), 0);
                } else {
                    D_800F1ABC->poly[(vs_main_frameBuf * 5) + i].tpage = GetTPage(
                        2, D_800F1B9C, i * 64 + ((vs_main_frameBuf & 1) * 320), 0);
                }

                setVector(&vertex, i * 64 - 160, -112, 0);
                RotTrans(&vertex, &projected, &flag);
                topLeft = &D_800F1ABC->poly[(vs_main_frameBuf * 5) + i];
                topLeft->x0 = projected.vx;
                topLeft->y0 = projected.vy;
                setVector(&vertex, i * 64 - 96, -112, 0);
                RotTrans(&vertex, &projected, &flag);
                topRight = &D_800F1ABC->poly[(vs_main_frameBuf * 5) + i];
                topRight->x1 = projected.vx;
                topRight->y1 = projected.vy;
                setVector(&vertex, i * 64 - 160, 111, 0);
                RotTrans(&vertex, &projected, &flag);
                bottomLeft = &D_800F1ABC->poly[(vs_main_frameBuf * 5) + i];
                bottomLeft->x2 = projected.vx;
                bottomLeft->y2 = projected.vy;
                setVector(&vertex, i * 64 - 96, 111, 0);
                RotTrans(&vertex, &projected, &flag);
                bottomRight = &D_800F1ABC->poly[(vs_main_frameBuf * 5) + i];
                bottomRight->x3 = projected.vx;
                bottomRight->y3 = projected.vy;
                AddPrim(arg0 + (D_800F1A44 * 4),
                    &D_800F1ABC->poly[(vs_main_frameBuf * 5) + i]);
            }
        } else {
            for (i = 0; i < 5; ++i) {
                SPRT* sprite;
                int index;
                u_short tpage;

                setRGB0(&D_800F1ABC->sprite[(vs_main_frameBuf * 5) + i], D_800F1A78.r,
                    D_800F1A78.g, D_800F1A78.b);
                index = (vs_main_frameBuf * 5) + i;
                sprite = (SPRT*)(index * sizeof(SPRT) + (u_long)D_800F1ABC
                                 + sizeof(D_800F1ABC->poly));
                sprite->x0 = D_800F1A68.vx + i * 64;
                sprite->y0 = D_800F1A68.vy;
                AddPrim(arg0 + (D_800F1A44 * 4), &D_800F1ABC->sprite[index]);
                tpage = framebufferEffectUsesPreviousFrame
                          ? GetTPage(
                                2, D_800F1B9C, i * 64 + ((vs_main_frameBuf ^ 1) * 320), 0)
                          : GetTPage(2, D_800F1B9C,
                                i * 64 + ((vs_main_frameBuf & 1) * 320), 0);
                SetDrawMode(&D_800F1ABC->drawModes[(vs_main_frameBuf * 5) + i], 0, 1,
                    tpage, &clip);
                AddPrim(arg0 + (D_800F1A44 * 4),
                    &D_800F1ABC->drawModes[(vs_main_frameBuf * 5) + i]);
            }
        }
    }
    if (D_800F1B98 == 1) {
        D_800F1B98 = 2;
        return;
    }
    if (D_800F1B98 >= 3) {
        ++D_800F1B98;

        if (D_800F1B98 >= 5) {
            D_800F1B98 = 0;

            if (D_800F1ABC != NULL) {
                vs_main_freeHeapR(D_800F1ABC);
                D_800F1ABC = NULL;
            }
        }
    }
}

/**
 * Turns the frame buffer effect on or off. The effect draws the contents of the frame
 * buffer back over the screen, offset, scaled, rotated, tinted and blended, which makes
 * ghosting and zoom or spin echoes of the scene.
 * @param enable 1 to turn on, 0 to turn off.
 */
void setFramebufferEffect(int enable)
{
    if (enable != 0) {
        D_800F1B98 = 1;
        if (D_800F1ABC == NULL) {
            D_800F1ABC = vs_main_allocHeapR(sizeof *D_800F1ABC);
            func_8007D41C();
        }
    } else {
        D_800F1B98 = 3;
    }
}

/** Sets the rotation of the frame buffer effect, a full turn is ONE. */
void vs_battle_setFramebufferEffectSpin(int angle) { D_800F1A28.vz = angle; }

/** Sets the scale of the frame buffer effect, ONE is normal size. */
void vs_battle_setFramebufferEffectScale(VECTOR* scale)
{
    D_800F1A30.vx = scale->vx;
    D_800F1A30.vy = scale->vy;
}

/** Sets the tint of the frame buffer effect. */
void vs_battle_setFramebufferEffectTint(CVECTOR* tint) { D_800F1A78 = *tint; }

/** Sets the offset of the frame buffer effect, in pixels. */
void vs_battle_setFramebufferEffectOffset(VECTOR* offset) { D_800F1A68 = *offset; }

/** Sets the blend mode of the frame buffer effect. */
void vs_battle_setFramebufferEffectBlendMode(int blendMode) { D_800F1B9C = blendMode; }

void func_8007DE38(int arg0) { D_800F1A20 = arg0; }

/**
 * Sets the ordering table index the frame buffer effect is drawn at. Ignored if it is
 * 0x800 or more.
 */
void vs_battle_setFramebufferEffectDepth(u_int depth)
{
    if (depth < 0x800) {
        D_800F1A44 = depth;
    }
}

/**
 * Sets whether the frame buffer effect reads the previous frame, the other half of the
 * double buffer, instead of the current one.
 */
void vs_battle_setFramebufferEffectUsePreviousFrame(int usePreviousFrame)
{
    framebufferEffectUsesPreviousFrame = usePreviousFrame;
}

int getFramebufferEffectState(void) { return D_800F1B98; }

short getFramebufferEffectSpin(void) { return D_800F1A28.vz; }

void getFramebufferEffectScale(VECTOR* scale)
{
    scale->vx = D_800F1A30.vx;
    // y is read from x, unlike the setter
    scale->vy = D_800F1A30.vx;
    scale->vz = 0;
}

void getFramebufferEffectTint(CVECTOR* tint) { *tint = D_800F1A78; }

void getFramebufferEffectOffset(VECTOR* offset) { *offset = D_800F1A68; }

int getFramebufferEffectBlendMode(void) { return D_800F1B9C; }

int func_8007DF10(void) { return D_800F1A20; }

int getFramebufferEffectDepth(void) { return D_800F1A44; }

int getFramebufferEffectUsesPreviousFrame(void)
{
    return framebufferEffectUsesPreviousFrame;
}

void func_8007DF40(void) { }

void func_8007DF48(void)
{
    int i;

    for (i = 0; i < 0x20; ++i) {
        D_800F19A8[i] = 0;
    }

    for (i = 0; i < 0x19; ++i) {
        D_800F19A8[i] = 0xFF;
    }

    overlayBufferOwner = 0;
}

void func_8007DF98(void)
{
    int i;

    for (i = 0; i < 32; ++i) {
        if (D_800F19A8[i] == 0xFE) {
            D_800F19A8[i] = 0;
        }
        if (D_800F19A8[i] == 0xFD) {
            D_800F19A8[i] = -2;
        }
    }
}

int func_8007DFF0(u_int arg0, u_int arg1, int arg2)
{
    if (arg0 > 0x18) {
        int var_a3 = 0;
        if ((arg0 + arg1) < 0x21) {
            u_int i;
            for (i = 0; i < arg1; ++i) {
                if (D_800F19A8[arg0 + i] != 0) {
                    var_a3 = 1;
                }
            }
            if (var_a3 == 0) {
                for (i = 0; i < arg1; ++i) {
                    D_800F19A8[arg0 + i] = (char)arg2;
                }
                return arg0;
            }
        }
    }
    vs_main_nop9(100, 0);
    return 0;
}

int func_8007E0A8(u_int arg0, u_int arg1, int arg2)
{
    int var_s0 = 0;

    if ((25 <= arg0) && ((arg0 + arg1) < 33)) {
        int i;

        for (i = 0; i < arg1; ++i) {
            if (D_800F19A8[arg0 + i] != arg2) {
                var_s0 = 1;
            }
        }

        if (var_s0 != 0) {
            vs_main_nop9(101, 0);
        } else {
            if (var_s0 < arg1) {
                for (i = 0; i < arg1; ++i) {
                    D_800F19A8[arg0 + i] = -3;
                }
            }
        }

        return !var_s0;
    }

    vs_main_nop9(101, 0);
    return 0;
}

/**
 * Records which overlay is using the shared overlay buffer at 0x800F9800 (overlay slots
 * 1, 3 and 4). The effect overlays use owner 2, the item menu and the screen effects
 * use owner 6. A conflict is only reported through a debug hook that does nothing here
 * and callers ignore the result.
 * @param owner Id of the overlay using the buffer.
 * @return 1 if the buffer was free.
 */
int claimOverlayBuffer(int owner)
{
    if (overlayBufferOwner == 0) {
        overlayBufferOwner = owner;

        return 1;
    }

    vs_main_nop9(0x66, 0);

    return 0;
}

/**
 * Releases ownership of the shared overlay buffer.
 * @param owner Id the buffer was claimed with.
 * @return 1 if the buffer was freed.
 */
int freeOverlayBuffer(int owner)
{
    if (overlayBufferOwner == owner) {
        overlayBufferOwner = 0;

        return 1;
    }

    vs_main_nop9(0x67, 0);

    return 0;
}

void calculateArmorClassAffinity(vs_ActorStats* stats, int arg1)
{
    int i;

    for (i = 0; i < 6; ++i) {
        u_short v = stats->limbs[arg1].armor.base.classes[i];
        stats->limbs[arg1].armor.classAffinity.class.unbuffed[i] = v;
        stats->limbs[arg1].armor.classAffinity.class.buffed[i] = v;
    }

    for (i = 0; i < 7; ++i) {
        u_short v = stats->limbs[arg1].armor.base.affinities[i];
        stats->limbs[arg1].armor.classAffinity.affinity.unbuffed[i] = v;
        stats->limbs[arg1].armor.classAffinity.affinity.buffed[i] =
            v + stats->limbs[arg1].armor.affinityBuff[i];
    }
}

void calculateShieldClassAffinity(vs_ActorStats* stats)
{
    short temp_v0_2;
    int i;

    for (i = 0; i < 6; ++i) {
        temp_v0_2 = stats->shield.base.classes[i] + stats->shield.gems[0].classes[i]
                  + stats->shield.gems[1].classes[i] + stats->shield.gems[2].classes[i];
        stats->shield.classAffinity.class.unbuffed[i] = temp_v0_2;
        stats->shield.classAffinity.class.buffed[i] = temp_v0_2;
    }

    for (i = 0; i < 7; ++i) {
        temp_v0_2 = stats->shield.base.affinities[i] + stats->shield.gems[0].affinities[i]
                  + stats->shield.gems[1].affinities[i]
                  + stats->shield.gems[2].affinities[i];
        stats->shield.classAffinity.affinity.unbuffed[i] = temp_v0_2;
        stats->shield.classAffinity.affinity.buffed[i] =
            temp_v0_2 + stats->shield.affinityBuff[i];
    }
}

void calculateWeaponClassAffinity(vs_ActorStats* stats)
{
    short temp_v0_2;
    int i;

    for (i = 0; i < 6; ++i) {
        temp_v0_2 = stats->weapon.blade.classes[i] + stats->weapon.gems[0].classes[i]
                  + stats->weapon.gems[1].classes[i] + stats->weapon.gems[2].classes[i];
        stats->weapon.classAffinity.class.unbuffed[i] = temp_v0_2;
        stats->weapon.classAffinity.class.buffed[i] = temp_v0_2;
    }

    for (i = 0; i < 7; ++i) {
        temp_v0_2 =
            stats->weapon.blade.affinities[i] + stats->weapon.gems[0].affinities[i]
            + stats->weapon.gems[1].affinities[i] + stats->weapon.gems[2].affinities[i];
        stats->weapon.classAffinity.affinity.unbuffed[i] = temp_v0_2;
        stats->weapon.classAffinity.affinity.buffed[i] =
            temp_v0_2 + stats->weapon.affinityBuff[i];
    }
}

extern u_int itemCategorySizes[];

int itemIdIsInInventory(int id)
{
    int ret;
    int i;

    if (id != 0) {
        for (i = 0; i < 8; ++i) {
            if (id < itemCategorySizes[i]) {
                break;
            }
        }

        ret = 0;

        if (i < 8) {
            switch (i) {
            case 0:
                for (i = 0; i < 16; ++i) {
                    if (vs_main_inventory.blades[i].id == id) {
                        ret = 1;
                        break;
                    }
                }
                break;
            case 1:
                for (i = 0; i < 16; ++i) {
                    if (vs_main_inventory.grips[i].id == id) {
                        ret = 1;
                        break;
                    }
                }
                break;
            case 2:
                for (i = 0; i < 16; ++i) {
                    if (vs_main_inventory.armor[i].id == id) {
                        ret = 1;
                        break;
                    }
                }
                break;
            case 4:
                for (i = 0; i < 48; ++i) {
                    if (vs_main_inventory.gems[i].id == id) {
                        ret = 1;
                        break;
                    }
                }
                break;
            case 5:
            case 6:
            case 7:
                for (i = 0; i < 64; ++i) {
                    if ((vs_main_inventory.misc[i].id == id)
                        && (vs_main_inventory.misc[i].count != 0)) {
                        ret = vs_main_inventory.misc[i].count;
                        break;
                    }
                }
                break;
            }
        }
        return ret;
    }
    return 1;
}

short getAttackGemBuff(vs_Action* action, vs_ActorStats* stats)
{
    int hasGemBuff = 0;
    int gemBuff = 0;

    if (vs_battle_actors[stats->actorSlot]->weaponDrawn & 1) {
        int i;
        if (action->type == actionTypeSpell) {
            hasGemBuff = 0;
            for (i = 0; i < 3; ++i) {
                if (stats->weapon.gems[i].gemEffect == 2) {
                    hasGemBuff = 1;
                }
            }
        } else {
            hasGemBuff = 0;
            for (i = 0; i < 3; ++i) {
                if (stats->weapon.gems[i].gemEffect == 1) {
                    hasGemBuff = 1;
                }
            }
        }
        if (hasGemBuff != 0) {
            gemBuff = 20;
        }
    }
    return gemBuff;
}

short getDefenseGemBuff(vs_Action* action, vs_ActorStats* stats, int hitNumber)
{
    int hasGemBuff;
    int i;

    int gemBuff = 0;
    if (vs_battle_actors[stats->actorSlot]->weaponDrawn & 1) {
        hasGemBuff = 0;
        if (action->type == 1) {
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 6) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
        } else {
            u_int v = action->id;
            if ((v < 40) || (((v - 54) & 0xFF) < 170)) {
                hasGemBuff = 0;
                for (i = 0; i < 3; ++i) {
                    if (stats->shield.gems[i].gemEffect == 5) {
                        hasGemBuff = 1;
                    }
                }
                if (hasGemBuff != 0) {
                    gemBuff += 20;
                }
            }
        }

        hasGemBuff = 0;
        switch (action->hitParams[hitNumber].effect) {
        case 1:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 11) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 2:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 12) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 3:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 13) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 5:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 14) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 11:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 16) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 15:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 18) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 16:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 19) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        case 17:
            for (i = 0; i < 3; ++i) {
                if (stats->shield.gems[i].gemEffect == 21) {
                    hasGemBuff = 1;
                }
            }
            if (hasGemBuff != 0) {
                gemBuff += 20;
            }
            break;
        }
    }
    return gemBuff;
}

int invalidHitFunction(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

int func_8007E97C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return D_800F1A04 != 0 ? 100 : 255;
}

int getHitGemModifier(vs_Action* action, ActionEffects* source, ActionEffects* target,
    int hitNumber, UNUSED int arg4)
{
    int gemModifier = 100;
    if ((source != NULL) && (source->kind == 0)) {
        gemModifier += getAttackGemBuff(
            action, vs_battle_actors[source->affected.actor.slot]->stats);
    }
    if ((target != NULL) && (target->kind == 0)) {
        gemModifier -= getDefenseGemBuff(
            action, vs_battle_actors[target->affected.actor.slot]->stats, hitNumber);
    }
    return gemModifier;
}

int getAgilityDifference(vs_Action* action, ActionEffects* source, ActionEffects* target,
    int hitNumber, int addVariance)
{
    int agiDiff;
    int i;
    int targetLimb = target->affected.actor.limb;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int sourceActorValue = sourceStats->agility + sourceStats->accessory.currentAgility;
    int targetActorValue = targetStats->agility + targetStats->accessory.currentAgility;

    for (i = 0; i < 6; ++i) {
        sourceActorValue += sourceStats->limbs[i].armor.currentAgility;
        targetActorValue += targetStats->limbs[i].armor.currentAgility;
    }

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {
        sourceActorValue +=
            sourceStats->weapon.currentAgility + sourceStats->shield.currentAgility;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
        targetActorValue +=
            targetStats->weapon.currentAgility + targetStats->shield.currentAgility;
    }

    sourceActorValue = sourceActorValue * (100 - sourceStats->risk) / 100;
    targetActorValue += targetStats->limbs[targetLimb].evasionBonus;
    targetActorValue = targetActorValue * (100 - targetStats->risk) / 100;
    agiDiff = sourceActorValue - targetActorValue;
    agiDiff += 100;

    if (addVariance != 0) {
        int variance = vs_main_getRandSmoothed(11);
        int v1 = agiDiff - 5;
        agiDiff = v1 + variance;
    }

    agiDiff += getAttackGemBuff(action, sourceStats);
    agiDiff -= getDefenseGemBuff(action, targetStats, hitNumber);

    if (agiDiff < 0) {
        agiDiff = 0;
    } else if (agiDiff == 255) {
        agiDiff = 254;
    }

    return agiDiff;
}

int getIntelligenceDifference(vs_Action* action, ActionEffects* source,
    ActionEffects* target, int hitNumber, int addVariance)
{
    int intDiff;
    int i;
    int targetLimb = target->affected.actor.limb;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int sourceActorValue = sourceStats->intelligence + sourceStats->accessory.currentInt;
    int targetActorValue = targetStats->intelligence + targetStats->accessory.currentInt;

    for (i = 0; i < 6; ++i) {
        sourceActorValue += sourceStats->limbs[i].armor.currentInt;
        targetActorValue += targetStats->limbs[i].armor.currentInt;
    }

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {
        sourceActorValue +=
            sourceStats->weapon.currentInt + sourceStats->shield.currentInt;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
        targetActorValue +=
            targetStats->weapon.currentInt + targetStats->shield.currentInt;
    }

    sourceActorValue = (sourceActorValue * (100 - sourceStats->risk)) / 100;
    targetActorValue += targetStats->limbs[targetLimb].evasionBonus;
    targetActorValue = (targetActorValue * (100 - targetStats->risk) / 100);
    targetActorValue = targetActorValue * targetStats->currentHp / targetStats->maxHp;
    intDiff = sourceActorValue - targetActorValue;

    if (addVariance != 0) {
        int variance = vs_main_getRandSmoothed(11);
        int v1 = intDiff - 5;
        intDiff = v1 + variance;
    }

    intDiff += getAttackGemBuff(action, sourceStats);
    intDiff -= getDefenseGemBuff(action, targetStats, hitNumber);

    if (intDiff < 0) {
        intDiff = 0;
    } else if (intDiff == 255) {
        intDiff = 254;
    }

    return intDiff;
}

int getAgilityDifference2(vs_Action* action, ActionEffects* source, ActionEffects* target,
    int hitNumber, int addVariance)
{
    int agiDiff;
    int i;
    int v;
    int targetLimb = target->affected.actor.limb;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int sourceValue = sourceStats->agility + sourceStats->accessory.currentAgility;
    int targetValue = targetStats->agility + targetStats->accessory.currentAgility;

    for (i = 0; i < 6; ++i) {
        sourceValue += sourceStats->limbs[i].armor.currentAgility;
        targetValue += targetStats->limbs[i].armor.currentAgility;
    }

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {
        sourceValue +=
            sourceStats->weapon.currentAgility + sourceStats->shield.currentAgility;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
        targetValue +=
            targetStats->weapon.currentAgility + targetStats->shield.currentAgility;
    }

    sourceValue = (sourceValue * (100 - sourceStats->risk)) / 100;
    targetValue += targetStats->limbs[targetLimb].evasionBonus;
    targetValue = targetValue * (100 - targetStats->risk) / 100;
    agiDiff = sourceValue - targetValue;
    v = agiDiff + 130;
    agiDiff = v - action->cost;

    if (addVariance != 0) {
        int variance = vs_main_getRandSmoothed(11);
        int v1 = agiDiff - 5;
        agiDiff = v1 + variance;
    }

    agiDiff += getAttackGemBuff(action, sourceStats);
    agiDiff -= getDefenseGemBuff(action, targetStats, hitNumber);

    if (agiDiff < 0) {
        agiDiff = 0;
    } else if (agiDiff == 255) {
        agiDiff = 254;
    }

    return agiDiff;
}

int getRiskModifier(UNUSED vs_Action* arg0, ActionEffects* source,
    UNUSED ActionEffects* arg2, UNUSED int hitNumber, UNUSED int arg4)
{
    int rate =
        ((vs_battle_actors[source->affected.actor.slot]->stats->risk + 150) * 100) / 256;
    if (rate == 255) {
        rate = 254;
    }
    return rate;
}

int getChainEvasionModifier(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* target, UNUSED int arg3, UNUSED int arg4)
{
    int rate;

    rate = ((255
                - vs_battle_actors[target->affected.actor.slot]
                    ->stats->limbs[target->affected.actor.limb]
                    .chainEvasion)
               * 100)
         / 255;
    if (rate == 255) {
        rate = 254;
    }
    return rate;
}

int doesAttackHit(vs_Action* action, ActionEffects* source, ActionEffects* target,
    int hitNumber, int addVariance)
{
    int chance;
    int hitChance;

    if ((target->kind == 0)
        && (vs_battle_actors[target->affected.actor.slot]->stats->actorSlot
            == actorSlotNonCombatant)) {
        hitChance = 100;
    } else {
        hitChance = hitFunctions[action->hitParams[hitNumber].hitFunction](
            action, source, target, hitNumber, addVariance);
        if ((action->type == actionTypeSpell)
            && (vs_battle_actors[target->affected.actor.slot]->stats->statuses < 0)) {
            hitChance = 0;
        }
    }

    if (D_800F1A00 == 0) {
        hitChance = 255;
    }

    if (hitChance != 255) {
        if (target->kind == 0) {
            if (vs_battle_actors[target->affected.actor.slot]->stats->statuses
                & vsBattleStatusLeftArmDown) {
                hitChance *= 2;
            }
        }
        if (hitChance > 100) {
            hitChance = 100;
        }
    }

    if ((hitNumber == 0) || (target->affected.actor.hitChance == 255)) {
        target->affected.actor.hitChance = hitChance;
    }

    chance = vs_main_getRand(100);

    if (hitChance != 255) {
        if ((source->kind == 0) && (source->affected.actor.slot == 0)) {
            hitChance += 10;
        }
        return chance < hitChance;
    }

    return 0;
}

int func_8007F434(void)
{
    int var_s0 = ((vs_battle_player->stats->risk + 150) * 100 / 256);
    if (var_s0 > 100) {
        var_s0 = 100;
    }
    return vs_main_getRand(100) < (var_s0 + 20);
}

int hitPrerequisiteCanApplyEffect(int debuff, u_char* arg1)
{
    vs_StatusEffectParams* params = &vs_main_statusEffectParams[debuff];
    vs_ActorStats* stats = vs_battle_actors[*arg1]->stats;

    if ((!(params->status & stats->immunities))
        && (!(params->blockedByMask & stats->statuses))) {
        return 0;
    }
    return 1;
}

int getEnemyClass(u_char* arg0) { return vs_battle_actors[*arg0]->stats->enemyClass; }

int hitPrerequisiteNever0(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 0; }

int hitPrerequisiteAlways0(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 1; }

int hitPrerequisiteAlways1(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 1; }

int hitPrerequisiteAlways2(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 1; }

int hitPrerequisiteUndead(UNUSED vs_Action* arg0, u_char* arg1)
{
    return getEnemyClass(arg1) == enemyClassUndead;
}

int hitPrerequisiteNotUndead(UNUSED vs_Action* arg0, u_char* arg1)
{
    return getEnemyClass(arg1) != enemyClassUndead;
}

int hitPrerequisiteNever1(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 0; }

int hitPrerequisiteNever2(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 0; }

int hitPrerequisiteNever3(UNUSED vs_Action* arg0, UNUSED u_char* arg1) { return 0; }

int hitPrerequisiteCanApplyStrDown(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(5, arg1) == 0;
}

int hitPrerequisiteCanApplyIntDown(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(7, arg1) == 0;
}

int hitPrerequisiteCanApplyAglDown(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(9, arg1) == 0;
}

int hitPrerequisiteCanApplyEquipDown(vs_Action* arg0, u_char* arg1)
{
    int i;
    int hasEquipment;
    vs_ActorStats* stats;

    if (hitPrerequisiteCanApplyEffect(19, arg1) != 0) {
        return 0;
    }

    hasEquipment = 0;
    stats = vs_battle_actors[*arg1]->stats;

    for (i = 0; i < 6; ++i) {
        if (stats->limbs[i].armor.base.id != 0) {
            hasEquipment = 1;
        }
    }

    if (stats->shield.base.id != 0) {
        hasEquipment = 1;
    }

    if (stats->weapon.blade.id != 0) {
        hasEquipment = 1;
    }

    if (hasEquipment != 0) {
        return 1;
    }

    return i = 0;
}

int hitPrerequisiteCanApplyHalfMove(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(4, arg1) == 0;
}

int hitPrerequisiteCanApplyStrUp(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(6, arg1) == 0;
}

int hitPrerequisiteCanApplyIntUp(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(8, arg1) == 0;
}

int hitPrerequisiteCanApplyAglUp(UNUSED vs_Action* arg0, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(10, arg1) == 0;
}

int hitPrerequisiteCanApplyEquipUp(vs_Action* arg0, u_char* arg1)
{
    int i;
    int hasEquipment;
    vs_ActorStats* stats;

    if (hitPrerequisiteCanApplyEffect(20, arg1) != 0) {
        return 0;
    }

    hasEquipment = 0;
    stats = vs_battle_actors[*arg1]->stats;

    for (i = 0; i < 6; ++i) {
        if (stats->limbs[i].armor.base.id != 0) {
            hasEquipment = 1;
        }
    }

    if (stats->shield.base.id != 0) {
        hasEquipment = 1;
    }

    if (stats->weapon.blade.id != 0) {
        hasEquipment = 1;
    }

    if (hasEquipment != 0) {
        return 1;
    }

    return i = 0;
}

int hitPrerequisiteCanApplyQuicken(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(11, arg1) == 0;
}

int hitPrerequisiteCanApplySilence(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(12, arg1) == 0;
}

int hitPrerequisiteCanApplyMagicWard(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(18, arg1) == 0;
}

int hitPrerequisiteCanApplyRegen(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(17, arg1) == 0;
}

int hitPrerequisiteCanApplyParalysis(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(13, arg1) == 0;
}

int hitPrerequisiteCanApplyPoison(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(14, arg1) == 0;
}

int hitPrerequisiteCanApplyNumbness(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(15, arg1) == 0;
}

int hitPrerequisiteCanApplyCurse(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(16, arg1) == 0;
}

int hitPrerequisiteCanApplyAirAttackUp(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(21, arg1) == 0)
        && (vs_battle_actors[*arg1]->stats->weapon.blade.id != 0)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteCanApplyFireAttackUp(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(22, arg1) == 0)
        && (vs_battle_actors[*arg1]->stats->weapon.blade.id != 0)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteCanApplyEarthAttackUp(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(23, arg1) == 0)
        && (vs_battle_actors[*arg1]->stats->weapon.blade.id != 0)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteCanApplyWaterAttackUp(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(24, arg1) == 0)
        && (vs_battle_actors[*arg1]->stats->weapon.blade.id != 0)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteCanApplyAirDefenseUp(UNUSED vs_Action* action, u_char* arg1)
{
    if (hitPrerequisiteCanApplyEffect(25, arg1) == 0) {
        int i;
        int hasArmor = 0;
        vs_ActorStats* stats = vs_battle_actors[*arg1]->stats;

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                hasArmor = 1;
            }
        }

        if (stats->shield.base.id != 0) {
            hasArmor = 1;
        }

        if (hasArmor != 0) {
            return 1;
        }
    }
    return 0;
}

int hitPrerequisiteCanApplyFireDefenseUp(UNUSED vs_Action* action, u_char* arg1)
{
    if (hitPrerequisiteCanApplyEffect(26, arg1) == 0) {
        int i;
        int hasArmor = 0;
        vs_ActorStats* stats = vs_battle_actors[*arg1]->stats;

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                hasArmor = 1;
            }
        }

        if (stats->shield.base.id != 0) {
            hasArmor = 1;
        }
        if (hasArmor != 0) {
            return 1;
        }
    }
    return 0;
}

int hitPrerequisiteCanApplyEarthDefenseUp(UNUSED vs_Action* action, u_char* arg1)
{
    if (hitPrerequisiteCanApplyEffect(27, arg1) == 0) {
        int i;
        int hasArmor = 0;
        vs_ActorStats* stats = vs_battle_actors[*arg1]->stats;

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                hasArmor = 1;
            }
        }

        if (stats->shield.base.id != 0) {
            hasArmor = 1;
        }
        if (hasArmor != 0) {
            return 1;
        }
    }
    return 0;
}

int hitPrerequisiteCanApplyWaterDefenseUp(UNUSED vs_Action* action, u_char* arg1)
{
    if (hitPrerequisiteCanApplyEffect(28, arg1) == 0) {
        int i;
        int hasArmor = 0;
        vs_ActorStats* stats = vs_battle_actors[*arg1]->stats;

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                hasArmor = 1;
            }
        }

        if (stats->shield.base.id != 0) {
            hasArmor = 1;
        }

        if (hasArmor != 0) {
            return 1;
        }
    }
    return 0;
}

int hitPrerequisiteCanApplyBanish(UNUSED vs_Action* action, u_char* arg1)
{
    return hitPrerequisiteCanApplyEffect(29, arg1) == 0;
}

int hitPrerequisiteCanApplyExorcise(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(30, arg1) == 0)
        && (getEnemyClass(arg1) == enemyClassUndead)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteCanApplyDrain(UNUSED vs_Action* action, u_char* arg1)
{
    if ((hitPrerequisiteCanApplyEffect(30, arg1) == 0)
        && (getEnemyClass(arg1) != enemyClassUndead)) {
        return 1;
    }
    return 0;
}

int hitPrerequisiteUnused0(UNUSED vs_Action* action, u_char* arg1) { }

int hitPrerequisiteUnused1(UNUSED vs_Action* action, u_char* arg1) { }

int hitPrerequisiteUnused2(UNUSED vs_Action* action, u_char* arg1) { }

int canPerformAttack(vs_Action* action, u_char* arg1, int hitNumber)
{
    if (hitNumber != 0) {
        if ((action->hitParams[hitNumber].prerequisiteFunction == 1) && (arg1[3] == 4)) {
            return 0;
        }
    }
    return attackPrerequisiteFunctions[action->hitParams[hitNumber].prerequisiteFunction](
        action, arg1);
}

short func_8007FE5C(
    vs_Action* action, short arg1, vs_ActorStats* sourceStats, vs_ActorStats* targetStats)
{
    int var_a0;
    int var_t0;
    int i;

    var_t0 = 100;

    if (action->type == actionTypeSpell) {
        var_a0 = 0;

        for (i = 0; i < 3; ++i) {
            if (sourceStats->weapon.gems[i].gemEffect == 4) {
                var_a0 = 1;
            }
        }

        if (var_a0 != 0) {
            var_t0 += 5;
        }

        var_a0 = 0;

        for (i = 0; i < 3; ++i) {
            if (targetStats->shield.gems[i].gemEffect == 8) {
                var_a0 = 1;
            }
        }

    } else {

        var_a0 = 0;

        for (i = 0; i < 3; ++i) {
            if (sourceStats->weapon.gems[i].gemEffect == 3) {
                var_a0 = 1;
            }
        }

        if (var_a0 != 0) {
            var_t0 += 5;
        }

        var_a0 = 0;

        for (i = 0; i < 3; ++i) {
            if (targetStats->shield.gems[i].gemEffect == 7) {
                var_a0 = 1;
            }
        }
    }

    if (var_a0 != 0) {
        var_t0 -= 5;
    }

    return (arg1 * var_t0) / 100;
}

short func_8007FF8C(int arg0, short arg1, char* arg2)
{
    int i;
    int var_t0 = 100;
    int var_a3 = 0;

    for (i = 0; i < 3; ++i) {
        if (arg2[i * 0x30 + 0xCA] == 9) {
            var_a3 = 1;
        }
    }

    if (var_a3 != 0) {
        var_t0 += 5;
    }
    return (arg1 * var_t0) / 100;
}

void func_80080000(vs_Action* action, ActionEffects* entity, short baseValue)
{
    int i;
    int limbs;
    vs_ActorStats* stats;

    for (i = 0; i < 6; ++i) {
        armorDpAdjustmentAmounts[i] = 0;
    }

    stats = vs_battle_actors[entity->affected.actor.slot]->stats;

    switch (action->unk2_4) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        limbs = 0;

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].maxHp != 0) {
                ++limbs;
            }
        }

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].maxHp != 0) {
                armorDpAdjustmentAmounts[i] = baseValue / limbs;
                entity->limbs[i].hp += armorDpAdjustmentAmounts[i];
            }
        }
        break;
    case 5:
    case 7:
    case 14:
        for (i = 0; i < 6; ++i) {
            armorDpAdjustmentAmounts[i] =
                (baseValue * stats->dpSplash[entity->affected.actor.limb][i]) / 100;
            entity->limbs[i].hp += armorDpAdjustmentAmounts[i];
        }
        break;
    case 6:
    case 8:
    case 11:
    case 12:
        armorDpAdjustmentAmounts[entity->affected.actor.limb] = baseValue;
        entity->limbs[entity->affected.actor.limb].hp += baseValue;
        break;
    }
}

void func_800801E0(vs_Action* action, ActionEffects* entity, short amount)
{
    int i;
    int limbDamageTaken = 0;
    vs_ActorStats* stats = vs_battle_actors[entity->affected.actor.slot]->stats;

    for (i = 0; i < 6; ++i) {
        if (stats->limbs[i].maxHp != 0) {
            limbDamageTaken += stats->limbs[i].maxHp - stats->limbs[i].currentHp;
        }
    }

    if (limbDamageTaken != 0) {
        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].maxHp != 0) {
                int temp_lo =
                    (amount * (stats->limbs[i].maxHp - stats->limbs[i].currentHp))
                    / limbDamageTaken;
                armorDpAdjustmentAmounts[i] = temp_lo;
                entity->limbs[i].hp = entity->limbs[i].hp + ((temp_lo << 0x10) >> 0xF);
            }
        }
    }
}

void adjustDpPp(
    vs_Action* action, vs_ActorStats* sourceStats, vs_ActorStats* targetStats, int amount)
{
    int i;

    if (action->type != actionTypeSpell) {
        if (sourceStats->weapon.currentDp >= amount) {
            sourceStats->weapon.currentDp -= amount;
        } else {
            sourceStats->weapon.currentDp = 0;
        }
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
        if (targetStats->shield.currentDp >= amount) {
            targetStats->shield.currentDp -= amount;
        } else {
            targetStats->shield.currentDp = 0;
        }
    }

    for (i = 0; i < 6; ++i) {
        if (armorDpAdjustmentAmounts[i] != 0) {
            if (targetStats->limbs[i].armor.currentDp >= armorDpAdjustmentAmounts[i]) {
                targetStats->limbs[i].armor.currentDp -= armorDpAdjustmentAmounts[i];
            } else {
                targetStats->limbs[i].armor.currentDp = 0;
            }
        }
    }
}

void func_800803A4(
    vs_Action* action, vs_ActorStats* sourceStats, vs_ActorStats* targetStats, int arg3)
{
    int var_t0;
    int var_t1;
    int i;

    var_t1 = 100;

    if (action->type != actionTypeSpell) {
        var_t0 = 0;

        for (i = 0; i < 3; ++i) {
            if (sourceStats->weapon.gems[i].gemEffect == 9) {
                var_t0 = 1;
            }
        }

        if (var_t0 != 0) {
            var_t1 += 5;
        }

        var_t1 = (((arg3 / 10) * var_t1) / 100);
        if (sourceStats->weapon.currentPp + var_t1 < sourceStats->weapon.maxPp) {
            sourceStats->weapon.currentPp = sourceStats->weapon.currentPp + var_t1;
        } else {
            sourceStats->weapon.currentPp = sourceStats->weapon.maxPp;
        }
    }

    var_t1 = 100;

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
        var_t0 = 0;
        for (i = 0; i < 3; ++i) {
            if (targetStats->shield.gems[i].gemEffect == 9) {
                var_t0 = 1;
            }
        }
        if (var_t0 != 0) {
            var_t1 -= 5;
        }

        var_t1 = (((arg3 / 10) * var_t1) / 100);
        if (targetStats->shield.currentPp + var_t1 < targetStats->shield.maxPp != 0) {
            targetStats->shield.currentPp = targetStats->shield.currentPp + var_t1;
        } else {
            targetStats->shield.currentPp = targetStats->shield.maxPp;
        }
    }
}

void triggerArmorAffinityChange(
    vs_Action* action, vs_Equipment* equipment, int affinity, int arg3, int actorSlot)
{
    int targetAffinity;
    int i;
    int physical;
    int opposingAffinity;
    int randVal;

    if (action->hitParams[0].affinity != 0) {
        affinity = action->hitParams[0].affinity - 1;
    }

    switch (affinity) {
    case 0:
        targetAffinity = 0;
        break;

    case 1:
        targetAffinity = 3;
        physical = 0;
        opposingAffinity = 1;
        break;

    case 2:
        targetAffinity = 4;
        physical = 0;
        opposingAffinity = 2;
        break;

    case 3:
        targetAffinity = 1;
        physical = 0;
        opposingAffinity = 3;
        break;

    case 4:
        targetAffinity = 2;
        physical = 0;
        opposingAffinity = 4;
        break;

    case 5:
        targetAffinity = 6;
        physical = 0;
        opposingAffinity = 5;
        break;

    case 6:
        targetAffinity = 5;
        physical = 0;
        opposingAffinity = 6;
        break;
    }

    if (equipment->affinities[targetAffinity] >= 100) {
        return;
    }

    randVal = vs_main_getRand(256);

    if ((70 - ((equipment->affinities[targetAffinity] + 100) / 4)) >= randVal) {

        ++equipment->affinities[targetAffinity];

        if (actorSlot == 0) {
            func_80096768(arg3, targetAffinity + 6, 1);
        }

        if (targetAffinity == 0) {
            for (i = 1; i < 7; ++i) {
                if (equipment->affinities[i] > -100) {

                    int randVal = vs_main_getRand(256);

                    if ((((equipment->affinities[i] + 100) / 4) + 20) >= randVal) {

                        --equipment->affinities[i];

                        if (actorSlot == 0) {
                            func_80096768(arg3, i + 6, 0x80000001);
                        }
                    }
                }
            }
            return;
        }

        if (equipment->affinities[physical] > -100) {

            int randVal = vs_main_getRand(256);

            if ((((equipment->affinities[physical] + 100) / 4) + 20) >= randVal) {

                --equipment->affinities[physical];

                if (actorSlot == 0) {
                    func_80096768(arg3, physical + 6, 0x80000001);
                }
            }
        }

        if (equipment->affinities[opposingAffinity] > -100) {

            int randVal = vs_main_getRand(256);

            if ((((equipment->affinities[opposingAffinity] + 100) / 4) + 0x14)
                >= randVal) {

                --equipment->affinities[opposingAffinity];

                if (actorSlot == 0) {
                    func_80096768(arg3, opposingAffinity + 6, 0x80000001);
                }
            }
        }
    }
}

void triggerWeaponAffinityChange(vs_Action* action, vs_Equipment* equipment, int affinity,
    int arg3, int suppressNotification)
{
    int targetAffinity;
    int i;
    int physical;
    int opposingAffinity;
    int randVal;

    if (action->hitParams[0].affinity != 0) {
        affinity = action->hitParams[0].affinity - 1;
    }

    switch (affinity) {
    case 0:
        targetAffinity = 0;
        break;

    case 1:
        targetAffinity = 1;
        physical = 0;
        opposingAffinity = 3;
        break;

    case 2:
        targetAffinity = 2;
        physical = 0;
        opposingAffinity = 4;
        break;

    case 3:
        targetAffinity = 3;
        physical = 0;
        opposingAffinity = 1;
        break;

    case 4:
        targetAffinity = 4;
        physical = 0;
        opposingAffinity = 2;
        break;

    case 5:
        targetAffinity = 5;
        physical = 0;
        opposingAffinity = 6;
        break;

    case 6:
        targetAffinity = 6;
        physical = 0;
        opposingAffinity = 5;
        break;
    }

    if (equipment->affinities[targetAffinity] >= 100) {
        return;
    }

    randVal = vs_main_getRand(256);

    if ((70 - ((equipment->affinities[targetAffinity] + 100) / 4)) < randVal) {
        return;
    }

    ++equipment->affinities[targetAffinity];

    if (suppressNotification == 0) {
        func_80096768(arg3, targetAffinity + 6, 1);
    }

    if (targetAffinity == 0) {
        for (i = 1; i < 7; ++i) {
            if (equipment->affinities[i] > -100) {

                int randVal = vs_main_getRand(256);

                if ((((equipment->affinities[i] + 100) / 4) + 20) >= randVal) {

                    --equipment->affinities[i];

                    if (suppressNotification == 0) {
                        func_80096768(arg3, i + 6, 0x80000001);
                    }
                }
            }
        }
        return;
    }

    if (equipment->affinities[physical] > -100) {

        int randVal = vs_main_getRand(256);

        if ((((equipment->affinities[physical] + 100) / 4) + 20) >= randVal) {

            --equipment->affinities[physical];

            if (suppressNotification == 0) {
                func_80096768(arg3, physical + 6, 0x80000001);
            }
        }
    }

    if (equipment->affinities[opposingAffinity] > -100) {

        int randVal = vs_main_getRand(256);

        if ((((equipment->affinities[opposingAffinity] + 100) / 4) + 20) >= randVal) {

            --equipment->affinities[opposingAffinity];

            if (suppressNotification == 0) {
                func_80096768(arg3, opposingAffinity + 6, 0x80000001);
            }
        }
    }
}

void triggerClassChange(
    UNUSED vs_Action* action, vs_Equipment* equipment, int class, int arg3, int actorSlot)
{
    int opposingClass0;
    int opposingClass1;
    int randVal;
    int targetClass = class;

    switch (class) {
    case 0:
        opposingClass0 = 1;
        opposingClass1 = 2;
        break;
    case 1:
        opposingClass0 = 2;
        opposingClass1 = 3;
        break;
    case 2:
        opposingClass0 = 3;
        opposingClass1 = 4;
        break;
    case 3:
        opposingClass0 = 4;
        opposingClass1 = 5;
        break;
    case 4:
        opposingClass0 = 5;
        opposingClass1 = 0;
        break;
    case 5:
        opposingClass0 = 0;
        opposingClass1 = 1;
        break;
    }

    if (equipment->classes[targetClass] >= 100) {
        return;
    }

    randVal = vs_main_getRand(256);

    if ((70 - (equipment->classes[targetClass] + 100) / 4) >= randVal) {

        ++equipment->classes[targetClass];

        if (actorSlot == 0) {
            func_80096768(arg3, targetClass, 1);
        }

        if (equipment->classes[opposingClass0] > -100) {

            int randVal = vs_main_getRand(256);

            if (((equipment->classes[opposingClass0] + 100) / 4 + 20) >= randVal) {

                --equipment->classes[opposingClass0];

                if (actorSlot == 0) {
                    func_80096768(arg3, opposingClass0, 0x80000001);
                }
            }
        }

        if (equipment->classes[opposingClass1] > -100) {

            int randVal = vs_main_getRand(256);

            if (((equipment->classes[opposingClass1] + 100) / 4 + 20) >= randVal) {

                --equipment->classes[opposingClass1];

                if (actorSlot == 0) {
                    func_80096768(arg3, opposingClass1, 0x80000001);
                }
            }
        }
    }
}

void func_80080C9C(vs_Action* arg0, vs_ActorStats* stats, int arg2, int arg3, int arg4)
{
    int sp10[8];
    int temp_s2;
    int i;
    vs_Equipment* equipment;
    int var_a0 = 0;

    switch (arg0->unk2_4) {
    case 1:
    case 2:
    case 3:
    case 4:
        if ((vs_battle_actors[stats->actorSlot]->weaponDrawn & 1)
            && (stats->shield.base.id != 0)) {
            sp10[var_a0++] = 0xFF;
        }

        for (i = 0; i < 6; ++i) {
            if ((stats->limbs[i].maxHp != 0) && (stats->limbs[i].armor.base.id != 0)) {
                sp10[var_a0++] = i;
            }
        }

        break;

    case 5:
    case 7:
    case 14:
        if (vs_battle_actors[stats->actorSlot]->weaponDrawn & 1) {
            if (stats->shield.base.id != 0) {
                sp10[var_a0++] = 0xFF;
            }
        }

    case 6:
    case 8:
    case 11:
    case 12:
        if (stats->limbs[arg4].maxHp && (stats->limbs[arg4].armor.base.id != 0)) {
            sp10[var_a0++] = arg4;
        }

        break;
    }

    if (var_a0 == 0) {
        return;
    }

    temp_s2 = sp10[vs_main_getRand(var_a0)];

    if (temp_s2 == 0xFF) {
        vs_Equipment* equipment = &stats->shield.base;

        if (stats->shield.base.id != 0) {

            if (arg2 != 0) {
                triggerClassChange(arg0, equipment, arg2 - 1, 0xF1, stats->actorSlot);
            }
            if (arg3 != 0) {
                triggerWeaponAffinityChange(
                    arg0, equipment, arg3 - 1, 0xF1, stats->actorSlot);
            }
        }
        calculateShieldClassAffinity(stats);
    } else {

        equipment = &stats->limbs[temp_s2].armor.base;

        if (equipment->id != 0) {
            if (arg2 != 0) {
                do {
                    triggerClassChange(arg0, equipment, arg2 - 1,
                        stats->limbs[temp_s2].nameIndex, stats->actorSlot);
                } while (0);
            }
            if (arg3 != 0) {
                triggerWeaponAffinityChange(arg0, equipment, arg3 - 1,
                    stats->limbs[temp_s2].nameIndex, stats->actorSlot);
            }
        }

        calculateArmorClassAffinity(stats, temp_s2);
    }
}

void func_80080F78(vs_Action* action, vs_ActorStats* stats, int arg2, int arg3)
{
    if (action->type != actionTypeSpell) {
        vs_Equipment* temp_s1 = &stats->weapon.blade;
        if (stats->weapon.blade.id != 0) {
            if (arg2 != 0) {
                triggerClassChange(action, temp_s1, arg2 - 1, 0xF0, stats->actorSlot);
            }
            if (arg3 != 0) {
                triggerArmorAffinityChange(
                    action, temp_s1, arg3 - 1, 0xF0, stats->actorSlot);
            }
        }
        calculateWeaponClassAffinity(stats);
    }
}

int applyStatus(int arg0, ActionEffects* entity)
{
    int cleared = 0;
    int added = 0;
    vs_StatusEffectParams* params = &vs_main_statusEffectParams[arg0];
    vs_ActorStats* stats = vs_battle_actors[entity->affected.actor.slot]->stats;

    if (stats->actorSlot != actorSlotNonCombatant) {

        int temp_t0 = stats->statuses;

        if (!(temp_t0 & params->blockedByMask)) {
            added =
                params->status & ~stats->immunities & (~temp_t0 | params->replacesMask);
            entity->inflictStatuses |= added;
            cleared = params->replacesMask & stats->statuses;
            entity->removeStatuses |= cleared;
        }
    }

    return added | cleared;
}

int clearStatus(int arg0, ActionEffects* entity)
{
    int ret = 0;
    vs_StatusEffectParams* params = &vs_main_statusEffectParams[arg0];

    if (vs_battle_actors[entity->affected.actor.slot]->stats->actorSlot
        != actorSlotNonCombatant) {
        ret = params->status
            & vs_battle_actors[entity->affected.actor.slot]->stats->statuses;
        entity->removeStatuses |= ret;
    }

    return ret;
}

short statCalculatorNop(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

short getLastValue(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return lastValue;
}

typedef struct {
    /* 0x00 */ u_char type;
    /* 0x01 */ u_char sourceAffinity;
    /* 0x02 */ u_char sourceClass;
    /* 0x03 */ u_char unk3;
    /* 0x04 */ short typeValue;
    /* 0x06 */ short weaponAffinity;
    /* 0x08 */ short weaponClass;
    /* 0x0A */ short value;
    /* 0x0C */ short weaponDamage;
    /* 0x0E */ short unkE;
    /* 0x10 */ u_char unk10;
    /* 0x11 */ u_char targetAffinity;
    /* 0x12 */ u_char targetClass;
    /* 0x13 */ u_char unk13;
    /* 0x14 */ short unk14;
    /* 0x16 */ short tempTargetAffinity;
    /* 0x18 */ short unk18;
    /* 0x1A */ short mediatingStat;
    /* 0x1C */ short shieldStat;
    /* 0x1E */ short armorStat;
    /* 0x20 */ short statFactor;
    /* 0x22 */ short shieldStatFactor;
    /* 0x24 */ short armorStatFactor;
} HitIntermediate;

static short getPhysicalAttackDamage(vs_Action* action, ActionEffects* source,
    ActionEffects* target, int nHit, int withRandMod, int applyStatuses)
{
    HitIntermediate sp18;
    int attack;
    short maxAffinity;
    short value;
    int i;
    int affinity;
    int defense;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int limb = target->affected.actor.limb;

    sp18.sourceClass = sourceStats->enemyClass;
    sp18.targetClass = targetStats->enemyClass;

    if (action->hitParams[nHit].type == 0) {
        sp18.type = sourceStats->weapon.damageType;
        if (!sp18.type) {
            sp18.type = 1;
        }
    } else {
        sp18.type = action->hitParams[nHit].type;
    }

    if (action->hitParams[nHit].affinity == 0) {
        if (!(vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1)
            || sourceStats->weapon.blade.id == 0) {
            affinity = 0;
        } else {
            affinity = 0;
            maxAffinity = 0;
            for (i = 0; i < 7; ++i) {
                if (maxAffinity < sourceStats->weapon.classAffinity.affinity.buffed[i]) {
                    maxAffinity = sourceStats->weapon.classAffinity.affinity.buffed[i];
                    affinity = i;
                }
            }
        }
        sp18.sourceAffinity = affinity;
    } else {
        sp18.sourceAffinity = action->hitParams[nHit].affinity - 1;
    }

    affinity = 0;
    maxAffinity = 0;

    for (i = 0; i < 7; ++i) {

        sp18.tempTargetAffinity =
            targetStats->limbs[limb].affinities[i]
            + targetStats->limbs[limb].armor.classAffinity.affinity.buffed[i];

        if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
            sp18.tempTargetAffinity +=
                targetStats->shield.classAffinity.affinity.buffed[i];
        }

        if (maxAffinity < sp18.tempTargetAffinity) {
            maxAffinity = sp18.tempTargetAffinity;
            affinity = i;
        }
    }

    sp18.targetAffinity = affinity;
    sp18.value = sourceStats->strength;

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {

        sp18.value = sp18.value + sourceStats->weapon.currentStr;
        sp18.typeValue = sourceStats->weapon.damageTypeValue;
        sp18.weaponAffinity =
            sourceStats->weapon.classAffinity.affinity.buffed[sp18.sourceAffinity];
        sp18.weaponClass =
            sourceStats->weapon.classAffinity.class.buffed[targetStats->enemyClass];
        sp18.weaponDamage = sp18.weaponClass + (sp18.typeValue + sp18.weaponAffinity);

        if (sourceStats->weapon.maxDp != 0) {
            sp18.weaponDamage =
                sp18.weaponDamage
                - (((sourceStats->weapon.maxDp - sourceStats->weapon.currentDp) * 100)
                    / sourceStats->weapon.maxDp);
        }

        if (sourceStats->weapon.maxPp != 0) {
            sp18.weaponDamage +=
                (sourceStats->weapon.currentPp
                    * *((sourceStats->weapon.blade.category) + D_800E82F4))
                / sourceStats->weapon.maxPp;
        }

    } else {
        sp18.weaponClass = 0;
        sp18.weaponAffinity = 0;
        sp18.typeValue = 0;
        sp18.weaponDamage = 0;
    }

    sp18.value += sourceStats->accessory.currentStr;
    sp18.weaponDamage += sourceStats->accessory.damageTypeValues[sp18.type]
                       + sourceStats->accessory.classes[sp18.targetClass]
                       + sourceStats->accessory.affinities[sp18.sourceAffinity];
    sp18.weaponDamage = sp18.weaponDamage / 4 + 100;
    sp18.mediatingStat = targetStats->strength;
    sp18.armorStat = targetStats->limbs[limb].armor.currentStr;
    sp18.shieldStat = 0;
    sp18.armorStatFactor = 100;
    sp18.shieldStatFactor = 100;
    sp18.statFactor = 100;
    sp18.statFactor = targetStats->limbs[limb].damageTypeValues[sp18.type]
                    + targetStats->limbs[limb].affinities[sp18.sourceAffinity] + 100;
    sp18.armorStatFactor =
        targetStats->limbs[limb].armor.classAffinity.class.buffed[sp18.sourceClass]
        + (targetStats->limbs[limb].armor.damageTypeValues[sp18.type]
            + targetStats->limbs[limb]
                .armor.classAffinity.affinity.buffed[sp18.sourceAffinity])
        + 100;

    if (targetStats->limbs[limb].armor.maxDp != 0) {
        sp18.armorStatFactor -= (((targetStats->limbs[limb].armor.maxDp
                                      - targetStats->limbs[limb].armor.currentDp)
                                     * 100)
                                    / targetStats->limbs[limb].armor.maxDp)
                              / 4;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {

        sp18.shieldStat += targetStats->shield.currentStr;
        sp18.shieldStatFactor =
            sp18.shieldStatFactor
            + ((targetStats->shield.damageTypeValues[sp18.type]
                   + targetStats->shield.classAffinity.affinity
                       .buffed[sp18.sourceAffinity])
                + targetStats->shield.classAffinity.class.buffed[sp18.sourceClass]);

        if (targetStats->shield.maxDp != 0) {
            sp18.shieldStatFactor -=
                (((targetStats->shield.maxDp - targetStats->shield.currentDp) * 100)
                    / targetStats->shield.maxDp)
                / 4;
        }
        if (targetStats->shield.maxPp != 0) {
            sp18.shieldStatFactor +=
                (targetStats->shield.currentPp * 100) / targetStats->shield.maxPp / 4;
        }
    }

    sp18.mediatingStat = sp18.mediatingStat + targetStats->accessory.currentStr;
    sp18.statFactor = sp18.statFactor
                    + ((targetStats->accessory.damageTypeValues[sp18.type]
                           + targetStats->accessory.classes[sp18.sourceClass])
                        + targetStats->accessory.affinities[sp18.sourceAffinity]);
    attack = (sp18.value * sp18.weaponDamage) / 100;
    attack = (attack * ((action->hitParams[nHit].statFactor * 10) + 100)) / 100;
    defense = (sp18.mediatingStat - 20) * sp18.statFactor;
    defense += sp18.shieldStat * sp18.shieldStatFactor;
    defense += sp18.armorStat * sp18.armorStatFactor;
    defense /= (targetStats->risk / 2) + 100;
    value = func_8007FE5C(action, attack - defense, sourceStats, targetStats);

    if (value < 0) {
        value = 0;
    }

    if (withRandMod != 0) {
        value += 1 + vs_main_getRand(5);
    }

    if ((applyStatuses != 0) && (sourceStats->statuses & vsBattleStatusRightArmDown)) {
        value /= 2;
    }

    if (withRandMod != 0) {

        if ((action->id < 6) && (vs_main_getRand(100) < (sourceStats->risk / 10) + 10)) {
            value = (short)((u_int)(value << 0x10) >> 0xF);
            D_800F1A0C = 1;
        }

        if (nHit == 0) {
            if (target->kind == 0) {
                func_80080F78(action, sourceStats, (targetStats->enemyClass) + 1,
                    sp18.targetAffinity + 1);
                func_80080C9C(action, targetStats, (sourceStats->enemyClass) + 1,
                    sp18.sourceAffinity + 1, limb);
            }
        }
    }

    return value;
}

short getPhysicalAttackDamageWithoutStatusModifiers(vs_Action* action,
    ActionEffects* source, ActionEffects* target, int nHit, int withRandMod)
{
    return getPhysicalAttackDamage(action, source, target, nHit, withRandMod, 0);
}

short getMagicAttackDamage(vs_Action* action, ActionEffects* source,
    ActionEffects* target, int nHit, int addRandMod)
{
    HitIntermediate sp18;
    short maxAffinity;
    short value;
    int i;
    int affinity;
    int attack;
    int defense;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int limb = target->affected.actor.limb;

    sp18.sourceClass = sourceStats->enemyClass;
    sp18.type = action->hitParams[nHit].type;

    if (action->hitParams[nHit].affinity == 0) {

        if (!(vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1)
            || sourceStats->weapon.blade.id == 0) {
            affinity = 0;
        } else {
            affinity = 0;
            maxAffinity = 0;
            for (i = 0; i < 7; ++i) {
                if (maxAffinity < sourceStats->weapon.classAffinity.affinity.buffed[i]) {
                    maxAffinity = sourceStats->weapon.classAffinity.affinity.buffed[i];
                    affinity = i;
                }
            }
        }

        sp18.sourceAffinity = affinity;

        affinity = 0;
        maxAffinity = 0;

        for (i = 0; i < 7; ++i) {
            sp18.tempTargetAffinity =
                targetStats->limbs[limb].affinities[i]
                + targetStats->limbs[limb].armor.classAffinity.affinity.buffed[i];
            if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {
                sp18.tempTargetAffinity +=
                    targetStats->shield.classAffinity.affinity.buffed[i];
            }
            if (maxAffinity < sp18.tempTargetAffinity) {
                maxAffinity = sp18.tempTargetAffinity;
                affinity = i;
            }
        }

        sp18.targetAffinity = affinity;
    } else {
        sp18.sourceAffinity = action->hitParams[nHit].affinity - 1;
        sp18.targetAffinity = action->hitParams[nHit].affinity - 1;
    }

    sp18.value = sourceStats->intelligence;

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {

        sp18.value = sp18.value + sourceStats->weapon.currentInt;
        sp18.weaponDamage = sp18.weaponAffinity =
            sourceStats->weapon.classAffinity.affinity.buffed[sp18.sourceAffinity];

        if (sourceStats->weapon.maxDp != 0) {
            sp18.weaponDamage -=
                (((sourceStats->weapon.maxDp - sourceStats->weapon.currentDp) * 100)
                    / sourceStats->weapon.maxDp);
        }
        if (sourceStats->weapon.maxPp != 0) {
            sp18.weaponDamage +=
                (sourceStats->weapon.currentPp * 100) / sourceStats->weapon.maxPp;
        }
    } else {
        sp18.weaponClass = 0;
        sp18.weaponAffinity = 0;
        sp18.typeValue = 0;
        sp18.weaponDamage = 0;
    }

    sp18.value += sourceStats->accessory.currentInt;
    sp18.weaponDamage += sourceStats->accessory.damageTypeValues[sp18.type]
                       + sourceStats->accessory.affinities[sp18.sourceAffinity];
    sp18.weaponDamage = sp18.weaponDamage / 4 + 100;
    sp18.mediatingStat = targetStats->intelligence;
    sp18.armorStat = targetStats->limbs[limb].armor.currentInt;
    sp18.shieldStat = 0;
    sp18.armorStatFactor = 100;
    sp18.shieldStatFactor = 100;
    sp18.statFactor = 100;

    if (sp18.type != 0) {
        sp18.statFactor = targetStats->limbs[limb].damageTypeValues[sp18.type] + 100;
        sp18.armorStatFactor =
            targetStats->limbs[limb].armor.damageTypeValues[sp18.type] + 100;
    }

    sp18.statFactor += targetStats->limbs[limb].affinities[sp18.sourceAffinity];
    sp18.armorStatFactor +=
        targetStats->limbs[limb].armor.classAffinity.affinity.buffed[sp18.sourceAffinity];

    if (targetStats->limbs[limb].armor.maxDp != 0) {
        sp18.armorStatFactor -= (((targetStats->limbs[limb].armor.maxDp
                                      - targetStats->limbs[limb].armor.currentDp)
                                     * 100)
                                    / targetStats->limbs[limb].armor.maxDp)
                              / 4;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {

        sp18.shieldStat = targetStats->shield.currentInt;

        if (sp18.type != 0) {
            sp18.shieldStatFactor += targetStats->shield.damageTypeValues[sp18.type];
        }

        sp18.shieldStatFactor =
            sp18.shieldStatFactor
            + targetStats->shield.classAffinity.affinity.buffed[sp18.sourceAffinity];

        if (targetStats->shield.maxDp != 0) {
            sp18.shieldStatFactor -=
                (((targetStats->shield.maxDp - targetStats->shield.currentDp) * 100)
                    / targetStats->shield.maxDp)
                / 4;
        }

        if (targetStats->shield.maxPp != 0) {
            sp18.shieldStatFactor +=
                ((targetStats->shield.currentPp * 100) / targetStats->shield.maxPp) / 4;
        }
    }

    sp18.mediatingStat = sp18.mediatingStat + targetStats->accessory.currentInt;
    sp18.statFactor += targetStats->accessory.damageTypeValues[sp18.type]
                     + targetStats->accessory.affinities[sp18.sourceAffinity];
    attack = (sp18.value * sp18.weaponDamage) / 100;
    attack = (attack * (action->hitParams[nHit].statFactor * 10 + 100)) / 100;
    defense = (sp18.mediatingStat - 20) * sp18.statFactor;
    defense += sp18.shieldStat * sp18.shieldStatFactor;
    defense += sp18.armorStat * sp18.armorStatFactor;
    defense /= (targetStats->risk >> 1) + 100;
    value = func_8007FE5C(action, attack - defense, sourceStats, targetStats);

    if (value < 0) {
        value = 0;
    }

    if (addRandMod != 0) {
        value += 1 + vs_main_getRand(5);
        if (nHit == 0) {
            if (sp18.sourceAffinity != 0) {
                if (target->kind == 0) {
                    func_80080C9C(action, targetStats, 0, sp18.sourceAffinity + 1, limb);
                }
            }
        }
    }

    return value;
}

short previousHitFactor0(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return (((D_800F19CC->unk8.targetEffects[0].affected.actor.hp
                 + D_800F19CC->unk8.targetEffects[0].affected.actor.mp)
                * arg0->hitParams[arg3].statFactor)
               / 10)
         + (D_800F19CC->unk0 - 1);
}

short hpLostFactor(vs_Action* arg0, ActionEffects* arg1, UNUSED ActionEffects* arg2,
    int arg3, UNUSED int arg4)
{
    vs_ActorStats* stats = vs_battle_actors[arg1->affected.actor.slot]->stats;
    int v = (stats->maxHp - stats->currentHp) * arg0->hitParams[arg3].statFactor;
    return (v / 10) + (D_800F19CC->unk0 - 1);
}

short previousHitFactor1(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    return (((D_800F19CC->unk8.targetEffects[0].affected.actor.hp
                 + D_800F19CC->unk8.targetEffects[0].affected.actor.mp)
                * arg0->hitParams[arg3].statFactor)
               / 10)
         + (D_800F19CC->unk0 - 1);
}

short factorCurrentHp(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    int v = vs_battle_actors[arg2->affected.actor.slot]->stats->currentHp
          * arg0->hitParams[arg3].statFactor;
    return (v / 100) + (D_800F19CC->unk0 - 1);
}

short getWeaponPp(UNUSED vs_Action* arg0, ActionEffects* arg1, UNUSED ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    return vs_battle_actors[arg1->affected.actor.slot]->stats->weapon.currentPp
         + ((u_short)D_800F19CC->unk0 - 1);
}

short factorMagicDamageReceived(vs_Action* action, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_a2 = 0;
    if (((vs_main_actions[D_800F19CC->unk8.actionIndex].type)) == actionTypeSpell) {
        if ((D_800F19CC->unk8.sourceEffects.hpEffect == 1)
            || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
            var_a2 = ((D_800F19CC->unk8.sourceEffects.affected.actor.hp
                          + D_800F19CC->unk8.sourceEffects.affected.actor.mp)
                         * action->hitParams[arg3].statFactor)
                   / 10;
        }
    }
    return var_a2;
}

short factorPhysicalDamageReceived0(vs_Action* action, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_a2 = 0;
    if (((vs_main_actions[D_800F19CC->unk8.actionIndex].type)) != actionTypeSpell) {
        if ((D_800F19CC->unk8.sourceEffects.hpEffect == 1)
            || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
            var_a2 = ((D_800F19CC->unk8.sourceEffects.affected.actor.hp
                          + D_800F19CC->unk8.sourceEffects.affected.actor.mp)
                         * action->hitParams[arg3].statFactor)
                   / 10;
        }
    }
    return var_a2;
}

short mpLostFactor(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    vs_ActorStats* stats = vs_battle_actors[arg1->affected.actor.slot]->stats;
    return (stats->maxMp - stats->currentMp) * arg0->hitParams[arg3].statFactor / 10
         + (D_800F19CC->unk0 - 1);
}

static int getRoomTrapLevel(void);

short damageFromTrapPanel(vs_Action* action, UNUSED ActionEffects* arg1,
    ActionEffects* hit, int nHit, int withRandMod)
{
    HitIntermediate sp10;
    short damage;
    int randMod;
    int dpMod;
    int defense;
    int new_var2;
    vs_ActorStats* stats = vs_battle_actors[hit->affected.actor.slot]->stats;
    int limb = hit->affected.actor.limb;

    sp10.value = stats->maxHp / 10;
    sp10.value *= action->hitParams[nHit].statFactor;
    sp10.value += (getRoomTrapLevel() + 1) * 10;
    sp10.type = action->hitParams[nHit].type;
    sp10.sourceAffinity = action->hitParams[nHit].affinity - 1;
    sp10.mediatingStat = stats->strength;
    sp10.armorStat = stats->limbs[limb].armor.currentStr;
    sp10.shieldStat = 0;
    sp10.armorStatFactor = 100;
    sp10.shieldStatFactor = 100;
    sp10.statFactor = 100;

    if (sp10.type != 0) {
        sp10.statFactor = stats->limbs[limb].damageTypeValues[sp10.type] + 100;
        sp10.armorStatFactor = stats->limbs[limb].armor.damageTypeValues[sp10.type] + 100;
    }

    if (sp10.sourceAffinity) {
        sp10.statFactor += stats->limbs[limb].affinities[sp10.sourceAffinity];
        sp10.armorStatFactor +=
            stats->limbs[limb].armor.classAffinity.affinity.buffed[sp10.sourceAffinity];
    }

    if (stats->limbs[limb].armor.maxDp != 0) {

        dpMod =
            ((stats->limbs[limb].armor.maxDp - stats->limbs[limb].armor.currentDp) * 100)
            / stats->limbs[limb].armor.maxDp;

        if (dpMod < 0) {
            dpMod += 3;
        }

        sp10.armorStatFactor -= dpMod >> 2;
    }

    if (vs_battle_actors[stats->actorSlot]->weaponDrawn & 1) {

        sp10.shieldStat = stats->shield.currentStr;

        if (sp10.type != 0) {
            sp10.shieldStatFactor += stats->shield.damageTypeValues[sp10.type];
        }

        if (sp10.sourceAffinity != 0) {
            sp10.shieldStatFactor +=
                stats->shield.classAffinity.affinity.buffed[sp10.sourceAffinity];
        }

        if (stats->shield.maxDp != 0) {

            dpMod = ((stats->shield.maxDp - stats->shield.currentDp) * 100)
                  / stats->shield.maxDp;

            if (dpMod < 0) {
                dpMod += 3;
            }

            sp10.shieldStatFactor -= dpMod >> 2;
        }

        if (stats->shield.maxPp != 0) {

            dpMod = (stats->shield.currentPp * 100) / stats->shield.maxPp;

            if (dpMod < 0) {
                dpMod += 3;
            }

            sp10.shieldStatFactor += dpMod >> 2;
        }
    }

    sp10.mediatingStat += stats->accessory.currentStr;
    sp10.statFactor += stats->accessory.damageTypeValues[sp10.type]
                     + stats->accessory.affinities[sp10.sourceAffinity];
    defense = (sp10.mediatingStat - 20) * sp10.statFactor;
    defense += sp10.shieldStat * sp10.shieldStatFactor;
    defense += sp10.armorStat * sp10.armorStatFactor;
    defense /= (stats->risk / 2) + 100;
    new_var2 = sp10.value;
    damage = new_var2 - defense;

    if (damage < 0) {
        damage = 0;
    }

    if (withRandMod != 0) {
        randMod = vs_main_getRandSmoothed(11) - 5;
    } else {
        randMod = 0;
    }

    damage += randMod;

    if (damage < 0) {
        damage = 0;
    }

    if (damage >= stats->currentHp) {
        damage = stats->currentHp - 1;
    }

    return damage;
}

short calculateHpHealed(vs_Action* action, ActionEffects* source, ActionEffects* target,
    int nHit, int withRandMod)
{
    HitIntermediate sp18;
    short value;
    int randMod;
    int attack;
    int defense;

    vs_ActorStats* sourceStats = vs_battle_actors[source->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[target->affected.actor.slot]->stats;
    int limb = target->affected.actor.limb;

    sp18.sourceClass = sourceStats->enemyClass;
    sp18.type = action->hitParams[nHit].type;
    sp18.sourceAffinity = action->hitParams[nHit].affinity - 1;
    sp18.value = sourceStats->intelligence;

    if (vs_battle_actors[sourceStats->actorSlot]->weaponDrawn & 1) {

        sp18.value += sourceStats->weapon.currentInt;

        if (sp18.sourceAffinity) {
            sp18.weaponAffinity =
                sourceStats->weapon.classAffinity.affinity.buffed[sp18.sourceAffinity];
        }

        sp18.weaponDamage = sp18.weaponAffinity;

        if (sourceStats->weapon.maxDp != 0) {
            sp18.weaponDamage =
                sp18.weaponAffinity
                - (((sourceStats->weapon.maxDp - sourceStats->weapon.currentDp) * 100)
                    / sourceStats->weapon.maxDp);
        }

        if (sourceStats->weapon.maxPp != 0) {
            sp18.weaponDamage +=
                (sourceStats->weapon.currentPp * 100) / sourceStats->weapon.maxPp;
        }
    } else {
        sp18.weaponClass = 0;
        sp18.weaponAffinity = 0;
        sp18.typeValue = 0;
        sp18.weaponDamage = 0;
    }

    sp18.value += sourceStats->accessory.currentInt;
    sp18.weaponDamage += sourceStats->accessory.damageTypeValues[sp18.type]
                       + sourceStats->accessory.affinities[sp18.sourceAffinity];
    sp18.weaponDamage = (sp18.weaponDamage / 4) + 100;
    sp18.mediatingStat = targetStats->intelligence;
    sp18.armorStat = targetStats->limbs[limb].armor.currentInt;
    sp18.shieldStat = 0;
    sp18.armorStatFactor = 100;
    sp18.shieldStatFactor = 100;
    sp18.statFactor = 100;

    if (sp18.type != 0) {
        sp18.statFactor = targetStats->limbs[limb].damageTypeValues[sp18.type] + 100;
        sp18.armorStatFactor =
            targetStats->limbs[limb].armor.damageTypeValues[sp18.type] + 100;
    }

    if (sp18.sourceAffinity != 0) {
        sp18.statFactor += targetStats->limbs[limb].affinities[sp18.sourceAffinity];
        sp18.armorStatFactor +=
            targetStats->limbs[limb]
                .armor.classAffinity.affinity.buffed[sp18.sourceAffinity];
    }

    if (targetStats->limbs[limb].armor.maxDp != 0) {
        sp18.armorStatFactor -= (((targetStats->limbs[limb].armor.maxDp
                                      - targetStats->limbs[limb].armor.currentDp)
                                     * 100)
                                    / targetStats->limbs[limb].armor.maxDp)
                              / 4;
    }

    if (vs_battle_actors[targetStats->actorSlot]->weaponDrawn & 1) {

        sp18.shieldStat = targetStats->shield.currentInt;

        if (sp18.type != 0) {
            sp18.shieldStatFactor += targetStats->shield.damageTypeValues[sp18.type];
        }

        if (sp18.sourceAffinity != 0) {
            sp18.shieldStatFactor +=
                targetStats->shield.classAffinity.affinity.buffed[sp18.sourceAffinity];
        }

        if (targetStats->shield.maxDp != 0) {
            sp18.shieldStatFactor -=
                (((targetStats->shield.maxDp - targetStats->shield.currentDp) * 100)
                    / targetStats->shield.maxDp)
                / 4;
        }

        if (targetStats->shield.maxPp != 0) {
            sp18.shieldStatFactor +=
                ((targetStats->shield.currentPp * 100) / targetStats->shield.maxPp) / 4;
        }
    }

    sp18.mediatingStat += targetStats->accessory.currentInt;
    sp18.statFactor += targetStats->accessory.damageTypeValues[sp18.type]
                     + targetStats->accessory.affinities[sp18.sourceAffinity];
    attack = (sp18.value * sp18.weaponDamage) / 100;
    attack = (attack * ((action->hitParams[nHit].statFactor * 10) + 100)) / 100;
    defense = (sp18.mediatingStat - 20) * sp18.statFactor;
    defense += sp18.shieldStat * sp18.shieldStatFactor;
    defense += sp18.armorStat * sp18.armorStatFactor;
    defense /= (targetStats->risk / 2) + 100;
    value = func_8007FE5C(action, attack - defense, sourceStats, targetStats);

    if (value < 0) {
        value = 0;
    }

    if (withRandMod != 0) {
        randMod = vs_main_getRandSmoothed(11) - 5;
    } else {
        randMod = 0;
    }

    value += randMod;

    if (value < 0) {
        value = 0;
    }

    if ((withRandMod != 0) && (nHit == 0)) {
        if (sp18.sourceAffinity != 0) {
            if (target->kind == 0) {
                func_80080C9C(action, targetStats, 0, sp18.sourceAffinity + 1, limb);
            }
        }
    }

    return value;
}

short hpHealedFromHealPanel(vs_Action* action, UNUSED ActionEffects* arg1,
    ActionEffects* hit, int nHit, int withRandMod)
{
    HitIntermediate sp10;
    short hpHealed;
    int randMod;
    int dpMod;
    int defense;
    int new_var2;

    vs_ActorStats* stats = vs_battle_actors[hit->affected.actor.slot]->stats;
    int limb = hit->affected.actor.limb;

    sp10.value = stats->maxHp / 10;
    sp10.value *= action->hitParams[nHit].statFactor;
    sp10.value += (getRoomTrapLevel() + 1) * 10;
    sp10.type = action->hitParams[nHit].type;
    sp10.sourceAffinity = action->hitParams[nHit].affinity - 1;
    sp10.mediatingStat = stats->strength;
    sp10.armorStat = stats->limbs[limb].armor.currentStr;
    sp10.shieldStat = 0;
    sp10.armorStatFactor = 100;
    sp10.shieldStatFactor = 100;
    sp10.statFactor = 100;

    if (sp10.type != 0) {
        sp10.statFactor = stats->limbs[limb].damageTypeValues[sp10.type] + 100;
        sp10.armorStatFactor = stats->limbs[limb].armor.damageTypeValues[sp10.type] + 100;
    }

    if (sp10.sourceAffinity) {
        sp10.statFactor += stats->limbs[limb].affinities[sp10.sourceAffinity];
        sp10.armorStatFactor +=
            stats->limbs[limb].armor.classAffinity.affinity.buffed[sp10.sourceAffinity];
    }

    if (stats->limbs[limb].armor.maxDp != 0) {

        dpMod =
            ((stats->limbs[limb].armor.maxDp - stats->limbs[limb].armor.currentDp) * 100)
            / stats->limbs[limb].armor.maxDp;

        if (dpMod < 0) {
            dpMod += 3;
        }

        sp10.armorStatFactor -= dpMod >> 2;
    }

    if (vs_battle_actors[stats->actorSlot]->weaponDrawn & 1) {

        sp10.shieldStat = stats->shield.currentStr;

        if (sp10.type != 0) {
            sp10.shieldStatFactor += stats->shield.damageTypeValues[sp10.type];
        }

        if (sp10.sourceAffinity != 0) {
            sp10.shieldStatFactor +=
                stats->shield.classAffinity.affinity.buffed[sp10.sourceAffinity];
        }

        if (stats->shield.maxDp != 0) {

            dpMod = ((stats->shield.maxDp - stats->shield.currentDp) * 100)
                  / stats->shield.maxDp;

            if (dpMod < 0) {
                dpMod += 3;
            }

            sp10.shieldStatFactor -= dpMod >> 2;
        }

        if (stats->shield.maxPp != 0) {

            dpMod = (stats->shield.currentPp * 100) / stats->shield.maxPp;

            if (dpMod < 0) {
                dpMod += 3;
            }

            sp10.shieldStatFactor += dpMod >> 2;
        }
    }

    sp10.mediatingStat += stats->accessory.currentStr;
    sp10.statFactor += stats->accessory.damageTypeValues[sp10.type]
                     + stats->accessory.affinities[sp10.sourceAffinity];
    defense = (sp10.mediatingStat - 20) * sp10.statFactor;
    defense += sp10.shieldStat * sp10.shieldStatFactor;
    defense += sp10.armorStat * sp10.armorStatFactor;
    defense /= (stats->risk / 2) + 100;
    new_var2 = sp10.value;
    hpHealed = new_var2 - defense;

    if (hpHealed < 0) {
        hpHealed = 0;
    }

    if (withRandMod != 0) {
        randMod = vs_main_getRandSmoothed(11) - 5;
    } else {
        randMod = 0;
    }

    hpHealed += randMod;

    if (hpHealed < 0) {
        hpHealed = 0;
    }

    return hpHealed;
}

short itemRecovery(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0;
    short temp_s0 = arg0->hitParams[arg3].statFactor * 5;

    if (arg4 != 0) {
        temp_v0 = vs_main_getRandSmoothed(0xB) - 5;
    } else {
        temp_v0 = 0;
    }

    temp_s0 += temp_v0;

    if (temp_s0 < 0) {
        temp_s0 = 0;
    }

    return temp_s0;
}

short getRecoverableHp(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return vs_battle_actors[arg2->affected.actor.slot]->stats->maxHp
         - vs_battle_actors[arg2->affected.actor.slot]->stats->currentHp;
}

short getRecoverableMp(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return vs_battle_actors[arg2->affected.actor.slot]->stats->maxMp
         - vs_battle_actors[arg2->affected.actor.slot]->stats->currentMp;
}

short previousHitFactor2(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    return (((D_800F19CC->unk8.targetEffects[0].affected.actor.hp
                 + D_800F19CC->unk8.targetEffects[0].affected.actor.mp)
                * arg0->hitParams[arg3].statFactor)
               / 10)
         + (D_800F19CC->unk0 - 1);
}

short factorMagicDamageReceivedOfType(vs_Action* action, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_a2 = 0;
    if (vs_main_actions[D_800F19CC->unk8.actionIndex].type == actionTypeSpell) {
        if ((D_800F19CC->unk8.sourceEffects.hpEffect
                == vs_main_actions[D_800F19CC->unk8.actionIndex].type)
            || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
            var_a2 = ((D_800F19CC->unk8.sourceEffects.affected.actor.hp
                          + D_800F19CC->unk8.sourceEffects.affected.actor.mp)
                         * action->hitParams[arg3].statFactor)
                   / 10;
        }
    }
    return var_a2;
}

short factorPhysicalDamageReceived1(vs_Action* action, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_a2 = 0;
    if (((vs_main_actions[D_800F19CC->unk8.actionIndex].type)) != actionTypeSpell) {
        if ((D_800F19CC->unk8.sourceEffects.hpEffect == 1)
            || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
            var_a2 = ((D_800F19CC->unk8.sourceEffects.affected.actor.hp
                          + D_800F19CC->unk8.sourceEffects.affected.actor.mp)
                         * action->hitParams[arg3].statFactor)
                   / 10;
        }
    }
    return var_a2;
}

short factorSpellCost(vs_Action* action, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_v0;

    if (vs_main_actions[D_800F19CC->unk8.actionIndex].type == actionTypeSpell) {
        var_v0 = (vs_main_actions[D_800F19CC->unk8.actionIndex].cost
                     * action->hitParams[arg3].statFactor)
               / 10;
    } else {
        var_v0 = 0;
    }

    return var_v0;
}

short factorDamageReceived(vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, int arg3, UNUSED int arg4)
{
    short var_a2 = 0;
    if ((D_800F19CC->unk8.sourceEffects.hpEffect == 1)
        || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
        var_a2 = ((D_800F19CC->unk8.sourceEffects.affected.actor.hp
                      + D_800F19CC->unk8.sourceEffects.affected.actor.mp)
                     * arg0->hitParams[arg3].statFactor)
               / 10;
    }
    return var_a2;
}

short getEquippedShieldDp(UNUSED vs_Action* arg0, ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return vs_battle_actors[arg1->affected.actor.slot]->stats->shield.currentPp;
}

short factorLastValue(UNUSED vs_Action* arg0, ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    return (lastValue * arg0->hitParams[arg3].statFactor) / 10;
}

short getPhysicalAttackDamageWithStatusModifiers(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    return getPhysicalAttackDamage(arg0, arg1, arg2, arg3, arg4, 1);
}

short getRisk(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    return vs_battle_actors[arg2->affected.actor.slot]->stats->risk;
}

short calculateStatChange(
    vs_Action* action, ActionEffects* arg1, ActionEffects* arg2, int hit, int arg4)
{
    short amount;

    if ((arg2->kind == 0)
        && (vs_battle_actors[arg2->affected.actor.slot]->stats->actorSlot
            == actorSlotNonCombatant)) {
        amount = 999;
    } else {
        amount = statCalculators[action->hitParams[hit].statCalculator](
            action, arg1, arg2, hit, arg4);
    }

    lastValue = amount;
    return amount;
}

int func_80083990(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

// TODO: Change return type, these only match with int and undefined return
int func_80083998(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(5, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_800839E8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(7, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083A38(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(9, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083A88(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(19, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083AD8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(4, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083B28(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(6, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083B78(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(8, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083BC8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(10, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083C18(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(20, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083C68(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(11, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083CB8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(12, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083D08(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x12, arg2);
}

int func_80083D2C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(17, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80083D7C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, int arg4)
{
    applyStatus(0x1D, arg2);
    if (arg4 != 0) {
        vs_battle_actors[arg2->affected.actor.slot]->stats->isAnalyzed = 1;
    }
}

int func_80083DEC(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(13, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083E3C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(14, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083E8C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(15, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083EDC(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (applyStatus(16, arg2) != 0) {
        arg2->unk1C_16 = 1;
    }
}

int func_80083F2C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x15, arg2);
}

int func_80083F50(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x16, arg2);
}

int func_80083F74(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x17, arg2);
}

int func_80083F98(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x18, arg2);
}

int func_80083FBC(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x19, arg2);
}

int func_80083FE0(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x1A, arg2);
}

int func_80084004(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x1B, arg2);
}

int func_80084028(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    applyStatus(0x1C, arg2);
}

int func_8008404C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (clearStatus(0xD, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_8008409C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (clearStatus(0xE, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_800840EC(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (clearStatus(0x10, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_8008413C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (clearStatus(0xF, arg2) != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_8008418C(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    arg2->removeStatuses |=
        (vs_battle_actors[arg2->affected.actor.slot]->stats->statuses & 0x1FFE1FE0);
}

int func_800841C8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    int temp_v1 = vs_battle_actors[arg2->affected.actor.slot]->stats->statuses & 0xE000;
    arg2->removeStatuses |= temp_v1;

    if (temp_v1 != 0) {
        arg2->unk1C_16 = 2;
    }
}

int func_80084228(UNUSED vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    arg1->unk1C_26 = 2;
}

int func_80084248(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    clearStatus(0x1E, arg2);
    arg2->affected.actor.hp =
        vs_battle_actors[arg2->affected.actor.slot]->stats->currentHp;
    arg2->hpEffect = 1;
}

int func_800842AC(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    arg2->armorDp = arg2->affected.actor.hp * 2;
    arg2->limbs[arg2->affected.actor.limb].armorDp = arg2->affected.actor.hp * 2;
    arg2->armorDpEffect = 1;
}

int func_800842F0(UNUSED vs_Action* arg0, ActionEffects* arg1, UNUSED ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    arg1->unk1C_26 = 2;
}

int func_80084310(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, int arg4)
{
    if (arg4 != 0) {
        vs_battle_setStateFlag(0x40, 1);
    }
}

int func_80084340(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, int arg4)
{
    if (arg4 != 0) {
        vs_battle_setStateFlag(0x20, 1);
    }
}

int func_80084370(UNUSED vs_Action* arg0, ActionEffects* arg1, UNUSED ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    arg1->unk1C_26 = 2;
}

int func_80084390(
    vs_Action* action, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (vs_main_actions[D_800F19CC->unk8.actionIndex].type == actionTypeSpell) {
        short amount = calculateStatChange(action, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(action, arg2, amount);
    }
}

int func_80084440(
    vs_Action* action, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (vs_main_actions[D_800F19CC->unk8.actionIndex].type != actionTypeSpell) {
        short amount = calculateStatChange(action, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(action, arg2, amount);
    }
}

int func_800844F0(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 0) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_80084570(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 1) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_800845F0(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 2) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_80084670(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 3) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_800846F0(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 4) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_80084770(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 5) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_800847F0(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    if (D_800F19CC->unk8.unk2 == 6) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int func_80084870(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    int temp_v1 = D_800F19CC->unk8.sourceEffects.hpEffect;
    if ((temp_v1 == 1) || ((temp_v1 == 3))) {
        short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
        arg2->affected.actor.hp += amount;
        arg2->hpEffect = 2;
        func_800801E0(arg0, arg2, amount);
    }
}

int increaseStrengthRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->strength += amount;
    arg2->strengthEffect = 2;
}

int increaseIntelligenceRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->intelligence += amount;
    arg2->intelligenceEffect = 2;
}

int increaseAgilityRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->agility += amount;
    arg2->agilityEffect = 2;
}

int increaseMaxHpRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->maxHp += amount;
    arg2->maxHpEffect = 2;
}

int increaseMaxMpRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->maxMp += amount;
    arg2->maxMpEffect = 2;
}

int decreaseStrengthRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->strength += amount;
    arg2->strengthEffect = 1;
}

int decreaseIntelligenceRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->intelligence += amount;
    arg2->intelligenceEffect = 1;
}

int decreaseAglityRand(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
    int amount = vs_main_getRand(4) + 1;
    arg2->agility += amount;
    arg2->agilityEffect = 1;
}

int func_80084B70(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0;
    vs_ActorStats* sourceStats = vs_battle_actors[arg1->affected.actor.slot]->stats;
    vs_ActorStats* targetStats = vs_battle_actors[arg2->affected.actor.slot]->stats;
    D_800F1A0C = 0;
    temp_v0 = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
    arg2->affected.actor.hp += temp_v0;

    if (D_800F1A0C != 0) {
        arg2->hpEffect = 3;
    } else {
        arg2->hpEffect = 1;
    }

    if (arg2->kind == 0) {

        func_80080000(arg0, arg2, temp_v0);

        if (targetStats->actorSlot != actorSlotNonCombatant) {
            arg2->removeStatuses |= targetStats->statuses & 0x8000;
        }

        if (arg4 != 0) {
            adjustDpPp(arg0, sourceStats, targetStats, temp_v0);
            func_800803A4(arg0, sourceStats, targetStats, temp_v0);
        }
    }
}

int func_80084CAC(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    vs_ActorStats* stats = vs_battle_actors[arg2->affected.actor.slot]->stats;
    short amount = calculateStatChange(arg0, arg1, arg2, arg3, arg4);

    if (stats->currentMp < amount) {
        amount = stats->currentMp;
        lastValue = stats->currentMp;
    }

    arg2->affected.actor.mp += amount;
    arg2->mpEffect = 1;
}

int func_80084D44(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    if (vs_battle_actors[arg2->affected.actor.slot]->stats->weapon.blade.id != 0) {
        u_short amount =
            vs_battle_actors[arg2->affected.actor.slot]->stats->weapon.currentPp;
        arg2->weaponPp += amount;
        arg2->weaponPpEffect = 1;
    }
}

int func_80084DA8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1, ActionEffects* arg2,
    UNUSED int arg3, UNUSED int arg4)
{
    vs_ActorStats* stats = vs_battle_actors[arg2->affected.actor.slot]->stats;

    if ((D_800F19CC->unk8.sourceEffects.hpEffect == 1)
        || (D_800F19CC->unk8.sourceEffects.hpEffect == 3)) {
        if (stats->shield.base.id != 0) {
            short amount = stats->shield.currentPp;
            arg2->shieldPp += amount;
            arg2->shieldPpEffect = 1;
        }
    }
}

int func_80084E28(
    vs_Action* action, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short amount = calculateStatChange(action, arg1, arg2, arg3, arg4);
    arg2->affected.actor.hp += amount;
    arg2->hpEffect = 2;

    if (arg2->kind == 0) {
        func_800801E0(action, arg2, amount);
    }
}

int func_80084EA0(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0 = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
    arg2->affected.actor.mp = arg2->affected.actor.mp + temp_v0;
    arg2->mpEffect = 2;
}

int func_80084EEC(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0 = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
    arg2->weaponPp += temp_v0;
    arg2->weaponPpEffect = 2;
}

int func_80084F40(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0 = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
    arg2->weaponDp += temp_v0;
    arg2->weaponDpEffect = 2;
}

int func_80084F94(
    vs_Action* arg0, ActionEffects* arg1, ActionEffects* arg2, int arg3, int arg4)
{
    short temp_v0 = calculateStatChange(arg0, arg1, arg2, arg3, arg4);
    int var_v0 = temp_v0 << 0x10;
    if (var_v0 != 0) {
        arg2->risk += temp_v0;
        arg2->riskEffect = 2;
    }
}

int func_80084FF0(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

int func_80084FF8(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

int func_80085000(UNUSED vs_Action* arg0, UNUSED ActionEffects* arg1,
    UNUSED ActionEffects* arg2, UNUSED int arg3, UNUSED int arg4)
{
}

void func_80085008(ActionEffects* arg0)
{
    int i;
    int var_v1;
    short var_a1;
    u_short var_a2;
    vs_ActorStats* stats;

    stats = vs_battle_actors[arg0->affected.actor.slot]->stats;

    switch (arg0->hpEffect) {
    case 2:
        var_a2 = stats->limbs[stats->movementLimbs[0]].currentHp
               + arg0->limbs[stats->movementLimbs[0]].hp;
        var_a1 = stats->limbs[stats->movementLimbs[1]].currentHp
               + arg0->limbs[stats->movementLimbs[1]].hp;
        break;
    case 3:
    case 1:
        var_a2 = stats->limbs[stats->movementLimbs[0]].currentHp
               - arg0->limbs[stats->movementLimbs[0]].hp;
        var_a1 = stats->limbs[stats->movementLimbs[1]].currentHp
               - arg0->limbs[stats->movementLimbs[1]].hp;
        break;
    default:
        var_a2 = stats->limbs[stats->movementLimbs[0]].currentHp;
        var_a1 = stats->limbs[stats->movementLimbs[1]].currentHp;
        break;
    }
    if (!(stats->statuses & vsBattleStatusMovementDown)) {
        if ((stats->movementLimbs[0] | stats->movementLimbs[1]) != 0) {
            var_v1 = 0;
            if (stats->movementLimbs[0] != 0) {
                var_v1 = (var_a2 << 0x10) > 0x10000;
            }
            if ((stats->movementLimbs[1] != 0) && (var_a1 >= 2)) {
                var_v1 = 1;
            }
            if (var_v1 == 0) {
                applyStatus(4, arg0);
            }
        }
    } else {
        if ((stats->movementLimbs[0] | stats->movementLimbs[1]) != 0) {
            var_v1 = 0;
            if (stats->movementLimbs[0] != 0) {
                var_v1 = (var_a2 << 0x10) > 0x10000;
            }
            if ((stats->movementLimbs[1] != 0) && (var_a1 >= 2)) {
                var_v1 = 1;
            }
            if (var_v1 != 0) {
                clearStatus(4, arg0);
            }
        }
    }
    if (arg0->affected.actor.slot == 0) {
        for (i = 0; i < 4; ++i) {
            switch (arg0->hpEffect) {
            case 2:
                var_a2 = stats->limbs[i].currentHp + arg0->limbs[i].hp;
                break;
            case 3:
            case 1:
                var_a2 = stats->limbs[i].currentHp - arg0->limbs[i].hp;
                break;
            default:
                var_a2 = stats->limbs[i].currentHp;
                break;
            }
            if (!(stats->statuses & vs_main_statusEffectParams[D_800E8200[i]].status)) {
                var_v1 = var_a2 << 0x10;
                var_v1 = 0x10000 < var_v1;
                if (!var_v1) {
                    applyStatus(D_800E8200[i], arg0);
                }
            } else {
                var_v1 = (var_a2 << 0x10) > 0x10000;
                if (var_v1) {
                    clearStatus(D_800E8200[i], arg0);
                }
            }
        }
    }
}

void func_80085390(
    vs_Action* action, ActionEffects* arg1, ActionEffects* arg2, int arg3, int hit)
{
    if ((arg2->kind == 0)
        && (vs_battle_actors[arg2->affected.actor.slot]->stats->actorSlot
            == actorSlotNonCombatant)) {
        arg2->affected.actor.hp += 999;
        arg2->hpEffect = 1;
    } else if (action->type == actionTypeSpell) {
        if ((arg2->kind == 0)
            && (vs_battle_actors[arg2->affected.actor.slot]->stats->statuses
                & 0x80040000)) {
            lastValue = 0;
        } else {
            actionEffectMediators[action->hitParams[hit].effect](
                action, arg1, arg2, hit, arg3);
        }
        if (arg2->kind == 0) {
            if (vs_battle_actors[arg2->affected.actor.slot]->stats->actorSlot
                != actorSlotNonCombatant) {
                arg2->removeStatuses |=
                    vs_battle_actors[arg2->affected.actor.slot]->stats->statuses
                    & 0x61000;
            }
        }
    } else {
        actionEffectMediators[action->hitParams[hit].effect](
            action, arg1, arg2, hit, arg3);
    }
    if ((arg3 != 0) && (arg1->kind == 0) && (arg1->affected.actor.slot == 0)
        && (arg2->kind == 0)
        && (vs_battle_actors[arg2->affected.actor.slot]->stats->actorSlot
            != actorSlotNonCombatant)
        && (action->type == actionTypeAbility || action->type == actionTypeBreakArt
            || action->type == actionTypeBaseAttack)
        && (vs_battle_actors[arg2->affected.actor.slot]->stats->currentHp
            <= arg2->affected.actor.hp)
        && (arg2->affected.actor.slot != 0)
        && (vs_battle_actors[arg2->affected.actor.slot]->weaponKillCredited == 0)) {
        int temp_s0;
        vs_battle_actors[arg2->affected.actor.slot]->weaponKillCredited = 1;
        temp_s0 = vs_battle_player->equippedWeaponCategory % 10;
        if ((getStateFlag(0x82) >= 0xA) && (vs_main_artsStatus.artsLearned[temp_s0] < 4)
            && (vs_main_artsStatus.kills.weaponCategories[temp_s0]
                < vs_main_artsPointsRequirements[temp_s0][vs_main_artsStatus
                        .artsLearned[temp_s0]])) {
            ++vs_main_artsStatus.kills.weaponCategories[temp_s0];
        }
    }
}

void func_800856F8(void* arg0) { vs_main_bzero(arg0, 0x84C); }

void func_80085718(ActionEffects* arg0)
{
    vs_main_bzero(arg0, sizeof *arg0);
    arg0->affected.actor.reaction = reactionNone;
    *(&arg0->removeStatuses + 1) = 0;
}

/**
 * Retrieves a compound value of the action type, cost, and whether
 * the stats can pay the cost.
 * @return Packed integer:
 *         - bits 31-24 = bool requirements met
 *         - bits 23-16 = enum action type
 *         - bits 15-0  = int cost
 */
int getActionCost(u_int actionId, vs_ActorStats* stats, int updateStat)
{
    int requirementsMet;
    int actionType;
    int cost;
    vs_Action* action;
    int statValue;

    action = &vs_main_actions[actionId];
    cost = action->cost;
    actionType = action->type;

    switch (actionType) {
    case actionTypeSpell:
        statValue = stats->currentMp;
        break;
    case actionTypeAbility:
        statValue = 100 - stats->risk;
        break;
    case actionTypeBreakArt:
        statValue = stats->currentHp;
        ++cost;
        break;
    case 4:
        statValue = stats->weapon.currentPp;
        break;
    case actionTypeBaseAttack:
        cost = stats->weapon.cost;
        switch (stats->weapon.costType) {
        case actionTypeSpell:
            statValue = stats->currentMp;
            break;
        case actionTypeAbility:
            statValue = 100 - stats->risk;
            break;
        case actionTypeBreakArt:
            statValue = stats->currentHp;
            ++cost;
            break;
        case 4:
            statValue = stats->weapon.currentPp;
            break;
        }
        actionType = stats->weapon.costType;
        break;
    default:
        statValue = 0;
        break;
    }

    if (actionType == actionTypeAbility) {
        if (D_800F19CC->unk4 >= 10) {
            if ((actionId - 22) < 18) {
                cost += (D_800F19CC->unk4 * D_800F19CC->unk4) / 10;
            }
        }
    }
    if (statValue >= cost) {
        if (actionType == actionTypeBreakArt) {
            --cost;
        }
        statValue -= cost;
        requirementsMet = 1;
    } else {
        if (actionType == actionTypeAbility) {
            statValue = 0;
            requirementsMet = 1;
        } else {
            requirementsMet = 0;
        }
    }

    if (updateStat != 0) {
        switch (actionType) {
        case actionTypeSpell:
            stats->currentMp = statValue;
            break;
        case actionTypeAbility:
            stats->risk = 100 - statValue;
            break;
        case actionTypeBreakArt:
            stats->currentHp = statValue;
            break;
        case 4:
            stats->weapon.currentPp = statValue;
            break;
        }
    }

    return (requirementsMet << 24) + (actionType << 16) + cost;
}

void func_80085978(int arg0, int arg1)
{
    getActionCost(arg0, vs_battle_actors[arg1]->stats, 0);
}

void func_800859B4(u_int arg0, vs_ActorStats* stats, int arg2)
{
    vs_Action* new_var = &vs_main_actions[arg0];

    if ((arg2 != 0) && ((arg0 - 0x16) >= 0x20)) {
        if (new_var->cooldown == 0xFF) {
            stats->cooldown += (stats->weapon.cooldown + stats->baseCooldown) << 8;
        } else {
            int new_var2 = new_var->cooldown + stats->baseCooldown;
            stats->cooldown += new_var2 << 8;
        }
    }
}

void func_80085A34(ActionEffects* arg0)
{
    int i;
    u_int var_a1;

    if (arg0->kind == 0) {
        if (arg0->affected.actor.hitChance == 255) {
            arg0->affected.actor.hitChance = 0;
        }

        if (arg0->affected.actor.reaction == reactionNone) {
            // The 2-bit effect fields from hpEffect on, read as one word
            var_a1 = *(u_int*)(&arg0->removeStatuses + 1);
            if (var_a1 != 0) {
                for (i = 0; i < 9; var_a1 /= 4, ++i) {
                    switch (var_a1 & 3) {
                    case 2:
                        arg0->affected.actor.reaction = reactionRecovery;
                        return;
                    case 1:
                        arg0->affected.actor.reaction = reactionDamage;
                        return;
                    case 3:
                        arg0->affected.actor.reaction = reactionCritical;
                        return;
                    }
                }
            } else if ((arg0->inflictStatuses | arg0->removeStatuses) == 0) {
                arg0->affected.actor.reaction = reactionMiss;
                arg0->affected.actor.hitChance = 0;
            }
        }
    }
}

void func_80085B10(int action, ActionOutcome* result, ActionOutcome* input, int arg3)
{
    SVECTOR origin;
    SVECTOR position;
    SVECTOR impact;
    vs_ActorStats* attackerStats;
    vs_ActorStats* stats;
    ActionEffects* entry;
    int i;
    int hit;
    int redirected;
    int target;
    u_char limb;
    vs_Action* spec = &vs_main_actions[action];
    ActionEffects* user;
    int best;
    short max;

    func_800856F8(result);
    result->actionIndex = action;
    func_80085718(&result->sourceEffects);
    result->sourceEffects.kind = input->sourceEffects.kind;

    if (result->sourceEffects.kind == 0) {
        result->sourceEffects.affected.actor.slot =
            input->sourceEffects.affected.actor.slot;
        result->sourceEffects.affected.actor.limb =
            input->sourceEffects.affected.actor.limb;
        attackerStats =
            vs_battle_actors[result->sourceEffects.affected.actor.slot]->stats;
        func_800A1AF8(result->sourceEffects.affected.actor.slot, 0, &origin, 0);
    } else {
        attackerStats = NULL;
    }

    result->targetCount = input->targetCount;

    for (i = 0; i < input->targetCount; ++i) {
        func_80085718(&result->targetEffects[i]);
        result->targetEffects[i].kind = input->targetEffects[i].kind;

        if (result->targetEffects[i].kind == 0) {
            result->targetEffects[i].affected.actor.slot =
                input->targetEffects[i].affected.actor.slot;
            result->targetEffects[i].affected.actor.limb =
                input->targetEffects[i].affected.actor.limb;
        } else if (result->targetEffects[i].kind < 6u) {
            result->targetEffects[i].affected = input->targetEffects[i].affected;
        }
    }

    result->unk844 = input->unk844;
    best = 0;
    max = 0;

    if (spec->hitParams[0].affinity != 0) {
        best = spec->hitParams[0].affinity - 1;
    } else if (attackerStats != NULL) {
        if ((vs_battle_actors[attackerStats->actorSlot]->weaponDrawn & 1)
            && attackerStats->weapon.blade.id) {
            for (i = 0; i < 7; ++i) {
                if (max < attackerStats->weapon.classAffinity.affinity.buffed[i]) {
                    max = attackerStats->weapon.classAffinity.affinity.buffed[i];
                    best = i;
                }
            }
        }
    } else {
        best = 0;
    }

    result->unk2 = best;

    if ((spec->hitParams[0].statCalculator == 2)
        || (spec->hitParams[0].statCalculator == 25)) {
        if (spec->hitParams[0].type == 0) {
            if (attackerStats->weapon.blade.id) {
                result->unk3 = attackerStats->weapon.damageType;
            } else {
                result->unk3 = 1;
            }
        } else {
            result->unk3 = spec->hitParams[0].type;
        }
    } else {
        result->unk3 = spec->hitParams[0].type;
    }

    hit = 0;
    user = &result->sourceEffects;
    lastValue = 0;
    D_800F1A04 = 0;
    D_800F1A00 = 0;

    for (; hit < 2; ++hit) {
        switch (spec->hitParams[hit].prerequisiteFunction) {
        case 6:
        case 7:
        case 8:
            func_80085390(spec, &result->sourceEffects, result->targetEffects, arg3, hit);
            break;

        case 3:
            if (result->sourceEffects.kind != 0) {
                break;
            }

            entry = &result->sourceEffects;
            stats = vs_battle_actors[result->sourceEffects.affected.actor.slot]->stats;
            D_800F1A00 = 1;
            D_800F1A04 = doesAttackHit(spec, entry, entry, hit, arg3);

            if ((D_800F1A04 != 0) || (arg3 == 0)) {
                func_80085390(spec, entry, entry, arg3, hit);

                if (arg3 && stats->isIndestructible) {
                    func_80085718(entry);
                    entry->affected.actor.reaction = reactionMiss;
                }

                func_80085008(entry);
            }
            break;

        case 0:
            break;

        default:
            for (i = 0; i < result->targetCount; ++i) {
                entry = &result->targetEffects[i];
                redirected = 0;

                if (arg3 && spec->checksLineOfSight) {
                    if (entry->kind == 0) {
                        func_80077F14(entry->affected.actor.slot,
                            entry->affected.actor.limb, &position);
                    } else {
                        position = entry->affected.position;
                    }

                    redirected = func_800E6C34(&origin, &position, &impact,
                        result->sourceEffects.affected.actor.slot);

                    if (redirected) {
                        if (impact.pad == 0) {
                            entry->kind = 1;
                            entry->affected.position = impact;
                            entry->affected.actor.mp = 128;
                            result->unk48 = 1;
                        } else {
                            if (impact.pad < 17u) {
                                target = impact.pad;

                                if ((target - 1) != entry->affected.actor.slot) {
                                    entry->affected.actor.slot = impact.pad - 1;
                                    entry->affected.actor.limb =
                                        vs_battle_actors[entry->affected.actor.slot]
                                            ->stats->defaultTargetLimb;
                                    result->unk48 = 1;
                                }
                            }

                            redirected = 0;
                        }
                    }
                }

                if (redirected) {
                    continue;
                }

                if (entry->kind != 0) {
                    continue;
                }

                stats = vs_battle_actors[entry->affected.actor.slot]->stats;
                D_800F1A00 = canPerformAttack(spec, (u_char*)entry, hit);

                if (D_800F1A00 != 0) {
                    D_800F1A04 = doesAttackHit(spec, user, entry, hit, arg3);

                    if ((D_800F1A04 != 0) || (arg3 == 0)) {
                        func_80085390(spec, user, entry, arg3, hit);
                        target = entry->affected.actor.slot;

                        if ((vs_battle_actors[target]->spawnIndex == actorSpawnIndexNone)
                            && (target != 0) && stats->isIndestructible) {
                            limb = entry->affected.actor.limb;
                            func_80085718(entry);
                            entry->affected.actor.slot = target;
                            entry->affected.actor.reaction = reactionMiss;
                            entry->affected.actor.limb = limb;
                        }

                        if (arg3 && stats->isIndestructible) {
                            limb = entry->affected.actor.limb;
                            target = entry->affected.actor.slot;
                            func_80085718(entry);
                            entry->affected.actor.reaction = reactionMiss;
                            entry->affected.actor.slot = target;
                            entry->affected.actor.limb = limb;
                        }

                        func_80085008(entry);
                    }
                } else if (hit == 0) {
                    entry->affected.actor.hitChance = 0xFF;
                }
            }
            break;
        }
    }

    func_80085A34(&result->sourceEffects);

    for (i = 0; i < result->targetCount; ++i) {
        func_80085A34(&result->targetEffects[i]);
    }

    if ((D_800F19CC->unk0 == 0) && arg3) {
        *input = *result;
    }

    if (arg3 && (attackerStats != NULL)) {
        func_800859B4(action, attackerStats, 1);
        getActionCost(action, attackerStats, 1);
    }
}

int func_8008631C(int arg0, int arg1, int targetStats, int targetLimb, void* arg4)
{
    ActionOutcome sp10;

    sp10.targetEffects[0].affected.actor.slot = targetStats;
    sp10.actionIndex = arg0;
    sp10.sourceEffects.kind = 0;
    sp10.sourceEffects.affected.actor.slot = arg1;
    sp10.targetCount = 1;
    sp10.targetEffects[0].kind = 0;
    sp10.targetEffects[0].affected.actor.limb = targetLimb;
    func_80085B10(arg0, arg4, &sp10, 0);
    return getActionCost(arg0, vs_battle_actors[arg1]->stats, 0) & 0xFF000000;
}

int func_800863A4(int arg0, int arg1, int targetStats, int arg3, SVECTOR* arg4,
    SVECTOR* arg5, ActionOutcome* arg6)
{
    ActionOutcome sp10;
    func_800C1564_t sp860;
    SVECTOR sp870;
    int var_s2;
    int temp_s0;
    int temp_s0_2;
    int temp_s1;
    int temp_v0;
    int i;

    sp10.actionIndex = arg0;
    sp10.sourceEffects.kind = 0;
    sp10.sourceEffects.affected.actor.slot = arg1;
    sp10.targetCount = 0;
    temp_v0 = (vs_main_actions[arg0].unk2_4);

    switch (temp_v0) {
    case 11:
    case 12:
        sp860.unk0 = vs_main_actions[arg0].range.shape;
        sp860.unk1 = 1;
        sp860.unk4.values[0] = vs_main_actions[arg0].range.x;
        sp860.unk4.values[1] = vs_main_actions[arg0].range.y;
        sp860.unk4.values[2] = vs_main_actions[arg0].range.z;
        temp_s1 = arg5->vx - arg4->vx;
        temp_s0 = arg5->vz - arg4->vz;
        sp860.unk2 = ratan2(temp_s1, temp_s0);
        temp_s0_2 = arg5->vy - arg4->vy;
        sp860.unk4.values[3] =
            (ratan2(temp_s0_2, SquareRoot0((temp_s1 * temp_s1) + (temp_s0 * temp_s0)))
                / 16)
            + 0x40;
        memcpy(&sp860.unk8, arg4, sizeof *arg4);
        break;

    case 2:
    case 4:
    case 6:
    case 8:
        sp860.unk0 = vs_main_actions[arg0].aoe.shape;
        sp860.unk1 = 1;
        sp860.unk4.values[0] = vs_main_actions[arg0].aoe.x;
        sp860.unk4.values[1] = vs_main_actions[arg0].aoe.y;
        sp860.unk4.values[2] = vs_main_actions[arg0].aoe.z;
        sp860.unk2 = 0;
        sp860.unk4.values[3] = vs_main_actions[arg0].aoe.angle * 8;
        memcpy(&sp860.unk8, arg5, sizeof *arg5);
        break;
    }

    switch (vs_main_actions[arg0].unk2_4) {
    case 6:
    case 8:
    case 11:
    case 12:
        var_s2 = 0;

        for (i = 0; i < 6; ++i) {
            if ((getLimbPosition(targetStats, i, &sp870, bonePointMidpoint) >= 0)
                && (func_800C1564(&sp860, &sp870) != 0)) {
                sp10.targetEffects[var_s2].kind = 0;
                sp10.targetEffects[var_s2].affected.actor.slot = targetStats;
                sp10.targetEffects[var_s2].affected.actor.limb = i;
                ++var_s2;
            }
        }

        sp10.targetCount = var_s2;
        break;

    case 5:
    case 7:
        sp10.targetEffects[0].kind = 0;
        sp10.targetEffects[0].affected.actor.slot = targetStats;
        sp10.targetEffects[0].affected.actor.limb = arg3;
        sp10.targetCount = 1;
        break;

    case 1:
    case 2:
    case 3:
    case 4:
        sp10.targetEffects[0].kind = 0;
        sp10.targetEffects[0].affected.actor.slot = targetStats;
        sp10.targetEffects[0].affected.actor.limb =
            vs_battle_actors[targetStats]->stats->defaultTargetLimb;
        sp10.targetCount = 1;
        break;
    }

    func_80085B10(arg0, arg6, &sp10, 0);
    return getActionCost(arg0, vs_battle_actors[arg1]->stats, 0) & 0xFF000000;
}

void func_80086754(int arg0, vs_ActorStats* stats)
{
    int i;
    int statDecrease;
    int statIncrease;
    u_int temp_v1_2;

    stats->statuses &= ~arg0;

    if (arg0 & 0x7E0) {
        if (!(stats->statuses & 0x7E0)) {
            stats->statusTimers[0] = 0;
        }
    }

    if (arg0 & (vsBattleStatusQuicken | vsBattleStatusMovementDown)) {
        if (!(stats->statuses & (vsBattleStatusQuicken | vsBattleStatusMovementDown))) {
            stats->statusTimers[1] = 0;
        }
    }

    if (arg0 & 0x1FF80000) {
        if (!(stats->statuses & 0x1FF80000)) {
            stats->statusTimers[2] = 0;
        }
    }

    if (arg0 & 0x2000) {
        if (!(stats->statuses & 0x2000)) {
            stats->statusTimers[3] = 0;
        }
    }

    if (arg0 & 0x8000) {
        if (!(stats->statuses & 0x8000)) {
            stats->statusTimers[4] = 0;
        }
    }

    if (arg0 & 0x24000) {
        if (!(stats->statuses & 0x24000)) {
            stats->statusTimers[5] = 0;
        }
    }

    if (arg0 & 0x60) {
        stats->strength = stats->baseStrength;
    }

    if (arg0 & 0x180) {
        stats->intelligence = stats->baseIntelligence;
    }

    if (arg0 & 0x600) {
        stats->agility = stats->baseAgility;
    }

    if (arg0 & 0x10000) {
        stats->strength = stats->baseStrength;
        stats->intelligence = stats->baseIntelligence;
        stats->agility = stats->baseAgility;
    }

    if (arg0 & (vsBattleStatusNumbness | vsBattleStatusMovementDown)) {
        if (arg0 & vsBattleStatusMovementDown) {

            if ((stats->movementLimbs[0] != 0)
                && (stats->limbs[stats->movementLimbs[0]].maxHp != 0)
                && (stats->limbs[stats->movementLimbs[0]].currentHp < 2)) {
                stats->limbs[stats->movementLimbs[0]].currentHp = 2;
            }

            if ((stats->movementLimbs[1] != 0)
                && (stats->limbs[stats->movementLimbs[1]].maxHp != 0)
                && (stats->limbs[stats->movementLimbs[1]].currentHp < 2)) {
                stats->limbs[stats->movementLimbs[1]].currentHp = 2;
            }
        }

        if (!(stats->statuses & vsBattleStatusMovementDown)) {
            stats->walkSpeed = stats->baseWalkSpeed;
            stats->runSpeed = stats->baseRunSpeed;
        }

        func_800E685C(stats->actorSlot, stats->walkSpeed, stats->runSpeed);
    }

    if ((arg0 & 0x800)
        && !(stats->statuses & (vsBattleStatusNumbness | vsBattleStatusMovementDown))) {

        stats->walkSpeed = stats->baseWalkSpeed;
        stats->runSpeed = stats->baseRunSpeed;

        func_800E685C(stats->actorSlot, stats->walkSpeed, stats->runSpeed);
    }

    if (arg0 & 0x180000) {
        if (stats->weapon.blade.id != 0) {
            stats->weapon.currentStr = stats->weapon.baseStr;
            stats->weapon.currentInt = stats->weapon.baseInt;
        }

        if (stats->shield.base.id != 0) {
            stats->shield.currentStr = stats->shield.baseStr;
            stats->shield.currentInt = stats->shield.baseInt;
        }

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                stats->limbs[i].armor.currentStr = stats->limbs[i].armor.baseStr;
                stats->limbs[i].armor.currentInt = stats->limbs[i].armor.baseInt;
            }
        }
    }

    temp_v1_2 = arg0 & 0x01E00000;

    if (temp_v1_2 != 0) {
        switch (temp_v1_2) {
        case 0x200000:
            statIncrease = 1;
            statDecrease = 3;
            break;

        case 0x400000:
            statIncrease = 2;
            statDecrease = 4;
            break;

        case 0x800000:
            statIncrease = 3;
            statDecrease = 1;
            break;

        case 0x01000000:
            statIncrease = 4;
            statDecrease = 2;
            break;

        default:
            statDecrease = 7;
            statIncrease = 7;
            break;
        }

        if (statIncrease != 7) {
            if (stats->weapon.blade.id != 0) {

                if ((stats->weapon.blade.affinities[statIncrease] < 50)
                    && (vs_main_getRand(8) == 0)) {

                    ++stats->weapon.blade.affinities[statIncrease];

                    if (stats->actorSlot == 0) {
                        func_80096768(240, statIncrease + 6, 1);
                    }
                }

                if ((stats->weapon.blade.affinities[statDecrease] > -100)
                    && (vs_main_getRand(16) == 0)) {

                    --stats->weapon.blade.affinities[statDecrease];

                    if (stats->actorSlot == 0) {
                        func_80096768(240, statDecrease + 6, 0x80000001);
                    }
                }
            }

            stats->weapon.affinityBuff[statIncrease] = 0;
            stats->weapon.affinityBuff[statDecrease] = 0;

            calculateWeaponClassAffinity(stats);
        }
    }

    temp_v1_2 = arg0 & 0x1E000000;

    if (temp_v1_2 != 0) {

        switch (temp_v1_2) {
        case 0x2000000:
            statIncrease = 1;
            statDecrease = 3;
            break;

        case 0x4000000:
            statIncrease = 2;
            statDecrease = 4;
            break;

        case 0x8000000:
            statIncrease = 3;
            statDecrease = 1;
            break;

        case 0x10000000:
            statIncrease = 4;
            statDecrease = 2;
            break;

        default:
            statDecrease = 7;
            statIncrease = 7;
            break;
        }

        if (statIncrease != 7) {
            if (stats->shield.base.id != 0) {

                if ((stats->shield.base.affinities[statIncrease] < 50)
                    && (vs_main_getRand(8) == 0)) {

                    ++stats->shield.base.affinities[statIncrease];

                    if (stats->actorSlot == 0) {
                        func_80096768(241, statIncrease + 6, 1);
                    }
                }

                if ((stats->shield.base.affinities[statDecrease] > -100)
                    && (vs_main_getRand(0x10) == 0)) {

                    --stats->shield.base.affinities[statDecrease];

                    if (stats->actorSlot == 0) {
                        func_80096768(241, statDecrease + 6, 0x80000001);
                    }
                }
            }

            stats->shield.affinityBuff[statIncrease] = 0;
            stats->shield.affinityBuff[statDecrease] = 0;

            calculateShieldClassAffinity(stats);

            for (i = 0; i < 6; ++i) {
                if (stats->limbs[i].armor.base.id != 0) {

                    if ((stats->limbs[i].armor.base.affinities[statIncrease] < 50)
                        && (vs_main_getRand(8) == 0)) {

                        ++stats->limbs[i].armor.base.affinities[statIncrease];

                        if (stats->actorSlot == 0) {
                            func_80096768(stats->limbs[i].nameIndex, statIncrease + 6, 1);
                        }
                    }

                    if ((stats->limbs[i].armor.base.affinities[statDecrease] > -100)
                        && (vs_main_getRand(16) == 0)) {

                        --stats->limbs[i].armor.base.affinities[statDecrease];

                        if (stats->actorSlot == 0) {
                            func_80096768(
                                stats->limbs[i].nameIndex, statDecrease + 6, 0x80000001);
                        }
                    }
                }

                stats->limbs[i].armor.affinityBuff[statIncrease] = 0;
                stats->limbs[i].armor.affinityBuff[statDecrease] = 0;

                calculateArmorClassAffinity(stats, i);
            }
        }

        func_800971D4();
    }
}

void buffWeaponAffinity(vs_ActorStats* stats, int arg1, int arg2, int arg3)
{
    if (stats->weapon.blade.id != 0) {
        stats->weapon.classAffinity.affinity.buffed[arg1] += arg3;
        stats->weapon.classAffinity.affinity.buffed[arg2] -= arg3;
        stats->weapon.affinityBuff[arg1] = arg3;
        stats->weapon.affinityBuff[arg2] = -arg3;
    }
}

void buffDefenseAffinity(vs_ActorStats* stats, int arg1, int arg2, int arg3)
{
    int i;

    if (stats->shield.base.id != 0) {
        stats->shield.classAffinity.affinity.buffed[arg1] += arg3;
        stats->shield.classAffinity.affinity.buffed[arg2] -= arg3;
        stats->shield.affinityBuff[arg1] = arg3;
        stats->shield.affinityBuff[arg2] = -arg3;
    }

    for (i = 0; i < 6; ++i) {
        if (stats->limbs[i].armor.base.id != 0) {
            stats->limbs[i].armor.classAffinity.affinity.buffed[arg1] += arg3;
            stats->limbs[i].armor.classAffinity.affinity.buffed[arg2] -= arg3;
            stats->limbs[i].armor.affinityBuff[arg1] = arg3;
            stats->limbs[i].armor.affinityBuff[arg2] = -arg3;
        }
    }
}

void func_80086FA8(int arg0, vs_ActorStats* stats)
{
    int i;
    int var_a3;
    u_int temp_a0;

    stats->statuses |= arg0;

    if (arg0 & 0x7E0) {
        stats->statusTimers[0] = vs_main_statusEffectParams[5].duration;
    }

    if (arg0 & (vsBattleStatusQuicken | vsBattleStatusMovementDown)) {
        stats->statusTimers[1] = vs_main_statusEffectParams[11].duration;
    }

    if (arg0 & 0x1FF80000) {
        stats->statusTimers[2] = vs_main_statusEffectParams[19].duration;
    }

    if (arg0 & 0x2000) {
        stats->statusTimers[3] = vs_main_statusEffectParams[13].duration;
    }

    if (arg0 & 0x8000) {
        stats->statusTimers[4] = vs_main_statusEffectParams[13].duration;
    }

    if (arg0 & 0x4000) {
        stats->statusTimers[5] = vs_main_statusEffectParams[14].tickInterval;
    } else if (arg0 & 0x20000) {
        stats->statusTimers[5] = vs_main_statusEffectParams[17].tickInterval;
    }

    if (arg0 & 0x20) {
        stats->strength = stats->baseStrength - (stats->baseStrength / 10);
    }

    if (arg0 & 0x40) {
        stats->strength = stats->baseStrength + (stats->baseStrength / 10);
    }

    if (arg0 & 0x80) {
        stats->intelligence = stats->baseIntelligence - (stats->baseIntelligence / 10);
    }

    if (arg0 & 0x100) {
        stats->intelligence = stats->baseIntelligence + (stats->baseIntelligence / 10);
    }

    if (arg0 & 0x200) {
        stats->agility = stats->baseAgility - (stats->baseAgility / 10);
    }
    if (arg0 & 0x400) {
        stats->agility = stats->baseAgility + (stats->baseAgility / 10);
    }

    if (arg0 & 0x10000) {
        stats->strength = stats->baseStrength - (stats->baseStrength / 10);
        stats->intelligence = stats->baseIntelligence - (stats->baseIntelligence / 10);
        stats->agility = stats->baseAgility - (stats->baseAgility / 10);
    }

    if (arg0
        & (vsBattleStatusQuicken | vsBattleStatusNumbness | vsBattleStatusMovementDown)) {

        if (stats->statuses & (vsBattleStatusNumbness | vsBattleStatusMovementDown)) {
            stats->walkSpeed = (stats->baseWalkSpeed >> 1);
            stats->runSpeed = stats->baseRunSpeed >> 1;
        } else if (stats->statuses & 0x800) {
            stats->walkSpeed = stats->baseWalkSpeed + (stats->baseWalkSpeed >> 2);
            stats->runSpeed = stats->baseRunSpeed + (stats->baseRunSpeed >> 2);
        }

        func_800E685C(stats->actorSlot, stats->walkSpeed, stats->runSpeed);
    }

    if (arg0 & 0x80000) {

        var_a3 = ((stats->intelligence + stats->weapon.currentInt) * 7) / 100;

        if (var_a3 < 0) {
            var_a3 = 0;
        }

        if (stats->weapon.blade.id != 0) {
            stats->weapon.currentStr -= var_a3;
        }

        if (stats->shield.base.id != 0) {
            stats->shield.currentStr -= var_a3;
        }

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                stats->limbs[i].armor.currentStr -= var_a3;
            }
        }
    }

    if (arg0 & 0x100000) {

        var_a3 = ((stats->intelligence + stats->weapon.currentInt) * 7) / 100;

        if (var_a3 < 0) {
            var_a3 = 0;
        }

        if (stats->weapon.blade.id != 0) {
            stats->weapon.currentStr += var_a3;
        }

        if (stats->shield.base.id != 0) {
            stats->shield.currentStr += var_a3;
        }

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].armor.base.id != 0) {
                stats->limbs[i].armor.currentStr += var_a3;
            }
        }
    }

    if (arg0 & 0x20000000) {
        stats->isAnalyzed = 1;
    }

    temp_a0 = arg0 & 0x01E00000;

    if (temp_a0 != 0) {

        var_a3 = (stats->intelligence + stats->weapon.currentInt) / 2;

        if (var_a3 < 0) {
            var_a3 = 0;
        }

        switch (temp_a0) {
        case 0x200000:
            buffWeaponAffinity(stats, 1, 3, var_a3);
            break;
        case 0x400000:
            buffWeaponAffinity(stats, 2, 4, var_a3);
            break;
        case 0x800000:
            buffWeaponAffinity(stats, 3, 1, var_a3);
            break;
        case 0x01000000:
            buffWeaponAffinity(stats, 4, 2, var_a3);
            break;
        }
    }

    temp_a0 = arg0 & 0x01E000000;

    if (temp_a0) {

        var_a3 = (stats->intelligence + stats->weapon.currentInt) / 2;

        if (var_a3 < 0) {
            var_a3 = 0;
        }

        switch (temp_a0) {
        case 0x2000000:
            buffDefenseAffinity(stats, 1, 3, var_a3);
            break;
        case 0x4000000:
            buffDefenseAffinity(stats, 2, 4, var_a3);
            break;
        case 0x8000000:
            buffDefenseAffinity(stats, 3, 1, var_a3);
            break;
        case 0x10000000:
            buffDefenseAffinity(stats, 4, 2, var_a3);
            break;
        }
    }
}

void func_80087578(int arg0, int arg1, int arg2, int arg3)
{
    if ((vs_battle_actors[arg0]->spawnIndex != actorSpawnIndexNone) || (arg0 == 0)) {
        func_80093B68(arg0, arg1, arg2, arg3);
    }
}

void applyBattleAbilityEffect(ActionEffects* arg0)
{
    int flag;
    u_int i;
    int targetActorSlot;
    vs_ActorStats* stats;

    func_800971D4();

    targetActorSlot = arg0->affected.actor.slot;
    stats = vs_battle_actors[targetActorSlot]->stats;

    if (arg0->affected.actor.reaction == reactionMiss) {
        func_80087578(targetActorSlot, arg0->affected.actor.limb, 0, 2);
    }

    switch (arg0->hpEffect) {
    case 2:

        func_80087578(
            targetActorSlot, arg0->affected.actor.limb, arg0->affected.actor.hp, 0);

        stats->currentHp += arg0->affected.actor.hp;

        if (stats->maxHp < stats->currentHp) {
            stats->currentHp = stats->maxHp;
        }

        for (i = 0; i < 6; ++i) {

            stats->limbs[i].currentHp += arg0->limbs[i].hp;

            if (stats->limbs[i].maxHp < stats->limbs[i].currentHp) {
                stats->limbs[i].currentHp = stats->limbs[i].maxHp;
            }
        }

        break;

    case 3:
    case 1:

        func_80087578(targetActorSlot, arg0->affected.actor.limb,
            arg0->affected.actor.hp | 0x80000000, 0);

        if (stats->currentHp > arg0->affected.actor.hp) {
            stats->currentHp -= arg0->affected.actor.hp;
        } else {
            stats->currentHp = 0;
        }

        for (i = 0; i < 6; ++i) {
            if (stats->limbs[i].currentHp > arg0->limbs[i].hp) {
                stats->limbs[i].currentHp -= arg0->limbs[i].hp;
            } else {
                stats->limbs[i].currentHp = 0;
            }
            if (stats->limbs[i].armor.currentDp > arg0->limbs[i].armorDp) {
                stats->limbs[i].armor.currentDp -= arg0->limbs[i].armorDp;
            } else {
                stats->limbs[i].armor.currentDp = 0;
            }
        }

        break;
    }

    switch (arg0->mpEffect) {
    case 2:
        func_80087578(
            targetActorSlot, arg0->affected.actor.limb, arg0->affected.actor.mp, 1);

        stats->currentMp += arg0->affected.actor.mp;

        if (stats->maxMp < stats->currentMp) {
            stats->currentMp = stats->maxMp;
        }

        break;

    case 1:
        func_80087578(targetActorSlot, arg0->affected.actor.limb,
            arg0->affected.actor.mp | 0x80000000, 1);

        if (stats->currentMp > arg0->affected.actor.mp) {
            stats->currentMp -= arg0->affected.actor.mp;
        } else {
            stats->currentMp = 0;
        }
        break;
    }

    switch (arg0->riskEffect) {
    case 1:
        break;

    case 2:
        func_80087578(
            targetActorSlot, arg0->affected.actor.limb, arg0->risk | 0x80000000, 8);

        if (stats->risk > arg0->risk) {
            stats->risk -= arg0->risk;
        } else {
            stats->risk = 0;
        }
        break;
    }

    switch (arg0->strengthEffect) {
    case 2:
        func_80087578(targetActorSlot, arg0->affected.actor.limb, arg0->strength, 5);

        stats->baseStrength += arg0->strength;

        if (stats->baseStrength > 999) {
            stats->baseStrength = 999;
        }

        stats->strength += arg0->strength;

        if (stats->strength > 999) {
            stats->strength = 999;
        }

        break;

    case 1:
        func_80087578(
            targetActorSlot, arg0->affected.actor.limb, arg0->strength | 0x80000000, 5);

        if (stats->baseStrength > arg0->strength) {
            stats->baseStrength -= arg0->strength;
        } else {
            stats->baseStrength = 0;
        }

        if (stats->strength > arg0->strength) {
            stats->strength -= arg0->strength;
        } else {
            stats->strength = 0;
        }

        break;
    }

    switch (arg0->intelligenceEffect) {
    case 2:
        func_80087578(targetActorSlot, arg0->affected.actor.limb, arg0->intelligence, 6);

        stats->baseIntelligence += arg0->intelligence;

        if (stats->baseIntelligence > 999) {
            stats->baseIntelligence = 999;
        }

        stats->intelligence += arg0->intelligence;

        if (stats->intelligence > 999) {
            stats->intelligence = 999;
        }

        break;

    case 1:
        func_80087578(targetActorSlot, arg0->affected.actor.limb,
            arg0->intelligence | 0x80000000, 6);

        if (stats->baseIntelligence > arg0->intelligence) {
            stats->baseIntelligence -= arg0->intelligence;
        } else {
            stats->baseIntelligence = 0;
        }

        if (stats->intelligence > arg0->intelligence) {
            stats->intelligence -= arg0->intelligence;
        } else {
            stats->intelligence = 0;
        }

        break;
    }

    switch (arg0->agilityEffect) {
    case 2:
        func_80087578(targetActorSlot, arg0->affected.actor.limb, arg0->agility, 7);

        stats->baseAgility += arg0->agility;

        if (stats->baseAgility > 999) {
            stats->baseAgility = 999;
        }

        stats->agility += arg0->agility;

        if (stats->agility > 999) {
            stats->agility = 999;
        }

        break;

    case 1:
        func_80087578(
            targetActorSlot, arg0->affected.actor.limb, arg0->agility | 0x80000000, 7);

        if (stats->baseAgility > arg0->agility) {
            stats->baseAgility -= arg0->agility;
        } else {
            stats->baseAgility = 0;
        }

        if (stats->agility > arg0->agility) {
            stats->agility -= arg0->agility;
        } else {
            stats->agility = 0;
        }
        break;
    }

    switch (arg0->maxHpEffect) {
    case 1:
        break;
    case 2:
        func_80087578(targetActorSlot, arg0->affected.actor.limb, arg0->maxHp, 3);

        stats->maxHp += arg0->maxHp;

        if (stats->maxHp > 999) {
            stats->maxHp = 999;
        }
        break;
    }

    switch (arg0->maxMpEffect) {
    case 1:
        break;
    case 2:
        func_80087578(targetActorSlot, arg0->affected.actor.limb, arg0->maxMp, 4);

        stats->maxMp += arg0->maxMp;

        if (stats->maxMp > 999) {
            stats->maxMp = 999;
        }
        break;
    }

    switch (arg0->weaponDpEffect) {
    case 1:
        break;
    case 2:
        stats->weapon.currentDp += arg0->weaponDp;

        if (stats->weapon.maxDp < stats->weapon.currentDp) {
            stats->weapon.currentDp = stats->weapon.maxDp;
        }
        break;
    }

    switch (arg0->weaponPpEffect) {
    case 2:
        stats->weapon.currentPp += arg0->weaponPp;

        if (stats->weapon.maxPp < stats->weapon.currentPp) {
            stats->weapon.currentPp = stats->weapon.maxPp;
        }

        break;

    case 1:
        if (stats->weapon.currentPp > arg0->weaponPp) {
            stats->weapon.currentPp -= arg0->weaponPp;
        } else {
            stats->weapon.currentPp = 0;
        }

        break;
    }

    switch (arg0->armorDpEffect) {
    case 1:
        if (stats->shield.currentDp > arg0->armorDp) {
            stats->shield.currentDp -= arg0->armorDp;
        } else {
            stats->shield.currentDp = 0;
        }

        if (stats->limbs[arg0->affected.actor.limb].armor.currentDp > arg0->armorDp) {
            stats->limbs[arg0->affected.actor.limb].armor.currentDp -= arg0->armorDp;
        } else {
            stats->limbs[arg0->affected.actor.limb].armor.currentDp = 0;
        }

        break;
    }

    switch (arg0->shieldPpEffect) {
    case 1:
        if (stats->shield.currentPp > arg0->shieldPp) {
            stats->shield.currentPp -= arg0->shieldPp;
        } else {
            stats->shield.currentPp = 0;
        }

        break;
    }

    flag = 1;

    if (arg0->removeStatuses != 0) {

        for (i = 0; i < 32; ++i) {

            int status = arg0->removeStatuses & flag;

            if ((status != 0) && (stats->statuses & flag)) {

                if (targetActorSlot != 0) {

                    if (stats->currentHp != 0) {
                        func_80093FEC(targetActorSlot, 0, status, 1);
                    }

                } else {
                    func_80093FEC(0, 0, status, 1);
                }

                func_80086754(arg0->removeStatuses & flag, stats);
            }

            flag <<= 1;
        }
    }

    flag = 1;

    if (arg0->inflictStatuses != 0) {

        for (i = 0; i < 32; ++i) {

            int status = arg0->inflictStatuses & flag;

            if ((status != 0) && !(stats->statuses & flag)) {

                if (targetActorSlot != 0) {

                    if (stats->currentHp != 0) {
                        func_80093FEC(targetActorSlot, 0, status, 0);
                    }

                } else {
                    func_80093FEC(0, 0, status, 0);
                }

                func_80086FA8(arg0->inflictStatuses & flag, stats);
            }

            flag <<= 1;
        }
    }
}

void func_80087EF4(vs_ActorStats* stats)
{
    int var_a0_2;
    int i;
    int statuses;

    statuses = 0;

    if ((stats->statusTimers[0] != 0) && (--stats->statusTimers[0] == 0)) {
        statuses = stats->statuses & 0x7E0;
    }

    if ((stats->statusTimers[1] != 0) && (--stats->statusTimers[1] == 0)) {
        statuses |=
            stats->statuses & (vsBattleStatusQuicken | vsBattleStatusMovementDown);
    }

    if ((stats->statusTimers[2] != 0) && (--stats->statusTimers[2] == 0)) {
        statuses |= stats->statuses & 0x1FF80000;
    }

    if ((stats->statusTimers[3] != 0) && (--stats->statusTimers[3] == 0)) {
        statuses |= stats->statuses & 0x2000;
    }

    if ((stats->statusTimers[4] != 0) && (--stats->statusTimers[4] == 0)) {
        statuses |= stats->statuses & 0x8000;
    }

    if ((stats->statusTimers[5] != 0) && (--stats->statusTimers[5] == 0)) {

        int hp;

        if (stats->statuses & 0x4000) {

            stats->statusTimers[5] = vs_main_statusEffectParams[14].tickInterval;
            hp = (stats->currentHp / 20) + vs_main_getRand(6);

            if (hp <= 0) {
                hp = 1;
            }

            if (stats->currentHp < hp) {
                stats->currentHp = 0;
            } else {
                stats->currentHp -= hp;
            }

            func_80093B68(stats->actorSlot, 0, hp | 0x80000000, 0);

        } else if (stats->statuses & 0x20000) {

            stats->statusTimers[5] = vs_main_statusEffectParams[17].tickInterval;
            hp = 2;
            hp = (stats->maxHp / 20) - hp + vs_main_getRandSmoothed(5);
            stats->currentHp += hp;

            if (stats->maxHp < stats->currentHp) {
                stats->currentHp = stats->maxHp;
            }

            for (i = 0; i < 6; ++i) {
                if (stats->limbs[i].maxHp != 0) {
                    int var_v1 = hp;

                    if (hp < 0) {
                        var_v1 = hp + 7;
                    }

                    stats->limbs[i].currentHp += (var_v1 >> 3);

                    if (stats->limbs[i].maxHp < stats->limbs[i].currentHp) {
                        stats->limbs[i].currentHp = stats->limbs[i].maxHp;
                    }
                }
            }

            func_80093B68(stats->actorSlot, 0, hp, 0);
        }
    }

    if (stats->statuses & vsBattleStatusMovementDown) {

        var_a0_2 = 0;

        if (stats->movementLimbs[0] != 0) {
            var_a0_2 = stats->limbs[stats->movementLimbs[0]].currentHp >= 2;
        }

        if ((stats->movementLimbs[1] != 0)
            && (stats->limbs[stats->movementLimbs[1]].currentHp >= 2)) {
            var_a0_2 = 1;
        }

        if (var_a0_2 != 0) {
            statuses |= vsBattleStatusMovementDown;
        }
    }

    if (stats->actorSlot == 0) {
        if (stats->statuses
            & (vsBattleStatusHeadDown | vsBattleStatusRightArmDown
                | vsBattleStatusLeftArmDown | vsBattleStatusBodyDown)) {

            for (i = 0; i < 4; ++i) {
                if (stats->statuses & D_800E8204[i]) {

                    var_a0_2 = 0;

                    if (stats->movementLimbs[0] != 0) {
                        var_a0_2 = stats->limbs[i].currentHp >= 2;
                    }

                    if (var_a0_2 != 0) {
                        statuses |= D_800E8204[i];
                    }
                }
            }
        }
    }

    if (statuses != 0) {
        func_80093FEC(stats->actorSlot, 0, statuses, 1);
        func_80086754(statuses, stats);
    }
}

int updateBattleTimer(void)
{
    int var_s1 = 0;
    int var_s2 = 0;

    if (vs_main_battleTimer.mode == var_s1) {
        return var_s1;
    }

    if (vs_main_battleTimer.mode == battleTimerCountUp) {
        if (vs_main_battleTimer.time.t.h <= 0) {
            vs_main_battleTimer.time.t.f += vs_gametime_vblanksPerFrame;
            if (vs_main_battleTimer.time.t.f > 59) {
                vs_main_battleTimer.time.t.f = 0;
                if (++vs_main_battleTimer.time.t.s > 59) {
                    vs_main_battleTimer.time.t.s = 0;
                    if (++vs_main_battleTimer.time.t.m > 59) {
                        vs_main_battleTimer.time.t.m = 0;
                        if (++vs_main_battleTimer.time.t.h > 0) {
                            vs_main_battleTimer.time.t.h = vs_main_battleTimer.mode;
                        }
                    }
                }
            }
        }
    } else if (vs_main_battleTimer.time.t.f | vs_main_battleTimer.time.t.s
               | vs_main_battleTimer.time.t.m | vs_main_battleTimer.time.t.h) {
        if (vs_main_battleTimer.time.t.f == 0) {
            vs_main_battleTimer.time.t.f = 60;
            if (--vs_main_battleTimer.time.t.s < 0) {
                vs_main_battleTimer.time.t.s = 59;
                if (--vs_main_battleTimer.time.t.m < 0) {
                    vs_main_battleTimer.time.t.m = 59;
                    if (--vs_main_battleTimer.time.t.h < 0) {
                        vs_main_battleTimer.time.t.h = 0;
                    }
                }
            }
        }

        vs_main_battleTimer.time.t.f -= vs_gametime_vblanksPerFrame;
    }

    if (vs_main_battleTimer.time.t.f != 0) {
        vs_battle_setStateFlag(
            0xA0, ((((vs_main_battleTimer.time.t.f << 0xE) + rand()) * 5u) >> 0xE) / 3);
    } else {
        vs_battle_setStateFlag(0xA0, vs_main_battleTimer.time.t.f);
    }

    vs_battle_setStateFlag(0xA1, vs_main_battleTimer.time.t.s);
    vs_battle_setStateFlag(0xA2, vs_main_battleTimer.time.t.m);
    vs_battle_setStateFlag(0xA3, vs_main_battleTimer.time.t.h);

    if ((var_s2 == 0) && (vs_main_battleTimer.time.t.f == 0)
        && (requestEvent(eventTriggerTimer, 0, 0, 0) == eventRequestMade)) {
        var_s1 = 1;
    }

    return var_s1;
}

int func_80088554(void)
{
    int var_s1;
    int i;
    int var_s5 = 0;

    for (i = 0; i < 16; ++i) {

        vs_Actor* temp_s3 = vs_battle_actors[i];
        var_s1 = 0;

        if ((temp_s3 != NULL)
            && ((temp_s3->spawnIndex != actorSpawnIndexNone) || (i == 0))) {

            int temp_v0 = vs_battle_getActorFlags(i);

            if (temp_v0 & 0x01000000) {

                if (func_8009E4B0(i) != 1) {

                    var_s1 = func_800792E4(0, i, 0);

                    if ((var_s1 == 0) && (i != 0)) {
                        if (requestEvent(
                                eventTriggerInteract | eventTriggerDefeat, 0, 0, 0)
                            == eventRequestMade) {
                            var_s1 = 1;
                        } else {
                            var_s1 = 2;
                        }
                    }
                }

            } else if ((temp_v0 & 0x01002001) == 1) {

                vs_ActorStats* stats = temp_s3->stats;

                if (stats != NULL) {

                    if (stats->cooldown > 35) {
                        stats->cooldown -= 35;
                    } else if (stats->cooldown != 0) {
                        stats->cooldown = 0;
                    }

                    if ((D_800E8490 % 30 == 0) && (stats->currentHp != 0)) {

                        if (temp_s3->weaponDrawn & 1) {

                            if (D_800E8490 % 120 == 0) {
                                if (stats->risk != 0) {
                                    --stats->risk;
                                }
                            }

                            if (D_800E8490 % 180 == 0) {

                                if (stats->currentMp < stats->maxMp) {
                                    ++stats->currentMp;
                                }

                                if (temp_s3->weaponDrawn & 1) {

                                    if (stats->weapon.currentPp != 0) {
                                        --stats->weapon.currentPp;
                                    }

                                    if (stats->shield.currentPp != 0) {
                                        --stats->shield.currentPp;
                                    }
                                }
                            }

                            if (D_800E8490 % 240 == 0) {

                                if (stats->currentHp < stats->maxHp) {
                                    if (stats->currentHp != 0) {
                                        ++stats->currentHp;
                                    }
                                }

                                if (stats->limbs[D_800E8494].maxHp != 0) {
                                    if (stats->limbs[D_800E8494].currentHp
                                        < stats->limbs[D_800E8494].maxHp) {
                                        ++stats->limbs[D_800E8494].currentHp;
                                    }
                                }
                            }

                        } else {

                            if (!(stats->statuses & vsBattleStatusBodyDown)
                                || (D_800E8490 % 120 == 0)) {

                                if (stats->risk != 0) {
                                    --stats->risk;
                                }
                            }

                            if (D_800E8490 % 60 == 0) {

                                if (stats->currentMp < stats->maxMp) {
                                    ++stats->currentMp;
                                }

                                if (temp_s3->weaponDrawn & 1) {

                                    if (stats->weapon.currentPp != 0) {
                                        --stats->weapon.currentPp;
                                    }

                                    if (stats->shield.currentPp != 0) {
                                        --stats->shield.currentPp;
                                    }
                                }
                            }

                            if (D_800E8490 % 120 == 0) {

                                if (stats->currentHp < stats->maxHp) {
                                    if (stats->currentHp != 0) {
                                        ++stats->currentHp;
                                    }
                                }

                                if (stats->limbs[D_800E8494].maxHp != 0) {
                                    if (stats->limbs[D_800E8494].currentHp
                                        < stats->limbs[D_800E8494].maxHp) {
                                        ++stats->limbs[D_800E8494].currentHp;
                                    }
                                }
                            }
                        }
                    }

                    if (D_800E8490 % 60 == 0) {

                        if (stats->currentHp != 0) {
                            func_80087EF4(stats);
                        }

                        if (stats->currentHp == 0) {

                            if (temp_s3->scriptedDefeat == 0) {
                                func_80074A20(i);
                            } else {

                                var_s1 = func_800792E4(0, i, 0);

                                if ((var_s1 == 0) && (i != 0)) {
                                    if (requestEvent(
                                            eventTriggerInteract | eventTriggerDefeat, 0,
                                            0, 0)
                                        == eventRequestMade) {
                                        var_s1 = 1;
                                    } else {
                                        var_s1 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (var_s1 != 0) {
            if (var_s5 == 0) {
                var_s5 = var_s1;
            } else if (var_s1 == 1) {
                var_s5 = 1;
            }
        }
    }

    D_800E8490 = (D_800E8490 + vs_gametime_vblanksPerFrame) % 720;

    if (D_800E8490 % 240 == 0) {
        D_800E8494 = (D_800E8494 + 1) % 6;
    }

    var_s1 = updateBattleTimer();

    if (var_s1 != 0) {
        var_s5 = var_s1;
    }

    return var_s5;
}

int func_80088B6C(void) { return func_80088554(); }

void func_80088B8C(void)
{
    if ((D_800F196C == 2) && (cameraMode < 4) && (cameraMode != 0)) {
        if ((D_800E8498 == 0)
            && (((vs_battle_actors[D_800F19CC->unk8.sourceEffects.affected.actor.slot]
                         ->stats->statuses
                     & 8)
                 != 0))
            && (D_800F19CC->unk8.sourceEffects.kind == 0)) {
            if (D_800F19CC->unk8.sourceEffects.affected.actor.slot == 0) {
                if (vs_battle_player->stats->risk < 100) {
                    ++vs_battle_player->stats->risk;
                }
            }
        }
        D_800E8498 = (D_800E8498 + vs_gametime_vblanksPerFrame) % 30;
    }
}

void func_80088CA0(void) { D_800E8498 = 0; }

void func_80088CAC(void)
{
    if (vs_main_battleTimer.lifetime == battleTimerClearOnSceneChange) {
        stopBattleTimer();
    }
    clearSavedZoneEnemies();
}

void loadMpdLbas(void* arg0, int size)
{
    if (size == 0) {
        vs_main_nop9(0x8B, 0);
    }
    zoneContext.mpdLbas = vs_main_allocHeap(size);
    vs_main_memcpy(zoneContext.mpdLbas, arg0, size);
}

void loadZndEnemies(long* data, UNUSED int arg1)
{
    zoneContext.zndEnemyCount = *data;

    if (zoneContext.zndEnemyCount != 0) {
        zoneContext.zudFiles = vs_main_allocHeap(zoneContext.zndEnemyCount * 8);
        vs_main_memcpy(zoneContext.zudFiles, data + 1,
            zoneContext.zndEnemyCount * sizeof *zoneContext.zudFiles);
        zoneContext.zndEnemies =
            vs_main_allocHeap(zoneContext.zndEnemyCount * sizeof *zoneContext.zndEnemies);
        vs_main_memcpy(zoneContext.zndEnemies,
            data + ((zoneContext.zndEnemyCount * 2) + 1),
            zoneContext.zndEnemyCount * sizeof *zoneContext.zndEnemies);
        return;
    }

    zoneContext.zudFiles = NULL;
    zoneContext.zndEnemies = NULL;
}

static void loadZnd(int id)
{
    vs_CdFile cdFile;

    cdFile.lba = vs_main_zndFiles[id].lba;
    cdFile.size = vs_main_zndFiles[id].size;
    if (zoneContext.zndCdFile != 0) {
        vs_main_nop9(0x87, 0);
    }
    zoneContext.zndCdFile = vs_main_allocateCdQueueSlot(&cdFile);
    if (zoneContext.zndData != NULL) {
        vs_main_nop9(0x88, 0);
    }
    zoneContext.zndData = vs_main_allocHeapR(cdFile.size);
    vs_main_cdEnqueuePriority(zoneContext.zndCdFile, zoneContext.zndData);
    if (zoneContext.switchMusic != 0) {
        int temp_s0 = vs_main_zndMusicMap[id];
        if (vs_main_getCurrentMusicId() != temp_s0) {
            vs_main_fadeMusicVolume(vs_main_soundData.currentMusicSlot, 0, 0x78);
        }
    }
}

void finishLoadZnd(int id)
{
    int musicId;
    int i;
    ZndHeader* header;

    if (zoneContext.zndCdFile == NULL) {
        loadZnd(id);
    }

    while (zoneContext.zndCdFile->state != CdQueueStateLoaded) {
        vs_main_gametimeUpdate(0);
    }

    vs_main_freeCdQueueSlot(zoneContext.zndCdFile);

    zoneContext.zndCdFile = NULL;

    if (vs_main_battleTimer.lifetime == battleTimerClearOnZoneLoad) {
        stopBattleTimer();
    }

    header = zoneContext.zndData;

    loadZndEnemies((long*)(header->enemiesOffset + (long)header), header->enemiesLen);
    loadZndTims((long*)(header->timOffset + (long)header));
    loadMpdLbas((long*)(header->mpdOffset + (long)header), header->mpdLen);

    musicId = header->musicId;

    vs_main_freeHeapR(header);
    zoneContext.zndData = NULL;

    if (vs_main_startState == 1) {
        resetZoneFlags(1);
    } else {
        resetZoneFlags(0);
    }

    if (vs_main_getCurrentMusicId() != musicId) {
        if (zoneContext.switchMusic != 0) {
            vs_main_stopMusic();

            for (i = 0; i < 4;) {
                vs_main_freeMusic(++i);
            }

            zoneContext.musicSlot = 0;

            if (musicId != 0) {
                vs_main_loadAndWaitInstrumentBank(musicId);
                zoneContext.musicSlot = vs_main_loadAndWaitMusicSlot(musicId, 3);
            }
        }
    }
    zoneContext.musicId = musicId;
    zoneContext.switchMusic = 1;
    zoneContext.unk38 = 0;
}

void func_80089098(void)
{
    zoneUnloadNop();
    vsBattleNop2(0);
    if (zoneContext.zndEnemies != NULL) {
        vs_main_freeHeap(zoneContext.zndEnemies);
    }
    if (zoneContext.zudFiles != NULL) {
        vs_main_freeHeap(zoneContext.zudFiles);
    }
    vs_main_freeHeap(zoneContext.mpdLbas);
}

int func_80089104(void) { return zoneContext.musicId; }

void func_80089114(void)
{
    UNUSED int _[4];
    int slots[16];
    vs_TilePosition data;
    MpdEnemy* enemy;
    vs_SavedEnemyState* saved;
    vs_CharInitData* template;
    int i;
    int visible;
    u_short param;
    int j;
    u_short actorSlot;
    u_short id;

    if (zoneContext.mpdEnemyCount == 0) {
        return;
    }

    for (j = 15; j >= 0; --j) {
        slots[j] = 0;
    }

    for (i = 0; i < zoneContext.mpdEnemyCount; ++i) {
        enemy = &zoneContext.mpdEnemies[i];
        actorSlot = (enemy->type == 0) ? enemy->slot : ((MpdCubeSpawn*)enemy)->slot;

        if (actorSlot < 16) {
            slots[actorSlot] = 1;
        }
    }

    for (i = 0; i < zoneContext.mpdEnemyCount; ++i) {
        enemy = &zoneContext.mpdEnemies[i];

        if (enemy->type == 0) {
            visible = enemy->hidden == 0;

            switch (enemy->sceneTest) {
            case 1:
                if (getStateFlag(1) != 0) {
                    visible = 0;
                }
                break;

            case 2:
                if (getStateFlag(1) != 1) {
                    visible = 0;
                }
                break;

            case 3:
                if (getStateFlag(2) != 1) {
                    visible = 0;
                }
                break;
            }

            switch (enemy->flagTest) {
            case 1:
                if (getStateFlag(0x82) != enemy->flagValue) {
                    visible = 0;
                }
                break;

            case 2:
                if (getStateFlag(0x82) > enemy->flagValue) {
                    visible = 0;
                }
                break;

            case 3:
                if (getStateFlag(0x82) < enemy->flagValue) {
                    visible = 0;
                }
                break;
            }

            switch (enemy->statTest) {
            case 1:
                if ((enemy->statValue & 0x3FF) < vs_battle_player->stats->currentHp) {
                    visible = 0;
                }
                break;

            case 2:
                if (vs_battle_player->stats->currentHp < (enemy->statValue & 0x3FF)) {
                    visible = 0;
                }
                break;

            case 3:
                if (getStateFlag(enemy->statValue & 0x3FF) != (enemy->statValue >> 10)) {
                    visible = 0;
                }
                break;

            case 4:
                if (getStateFlag(enemy->statValue & 0x3FF) > (enemy->statValue >> 10)) {
                    visible = 0;
                }
                break;

            case 5:
                if (getStateFlag(enemy->statValue & 0x3FF) < (enemy->statValue >> 10)) {
                    visible = 0;
                }
                break;
            }

            id = enemy->id;

            switch (enemy->disposition) {
            case actorDispositionDisengaged:
            case actorDispositionUnk3:
                param = 6;
                break;

            case actorDispositionFriendly:
                param = 0;
                break;

            case actorDispositionEngaged:
                param = 1;
                break;
            }
            if (enemy->scriptedDefeat) {
                param |= 0x80;
            }

            template = &zoneContext.zndEnemies[id];
            actorSlot = enemy->slot;

            if (actorSlot == 0) {
                for (j = 2; j < 10; ++j) {
                    if ((vs_battle_actors[j] == NULL) && (slots[j] == 0)) {
                        if (vs_main_actorExtraShp[template->shpId] != 0) {
                            if ((vs_battle_actors[j + 4] != NULL)
                                || (slots[j + 4] != 0)) {
                                continue;
                            }

                            slots[j + 4] = 1;
                        }

                        actorSlot = j;
                        break;
                    }
                }
                if (j >= 10) {
                    vs_main_nop10(0x86, 0);

                    if (zoneContext.unk1C != NULL) {
                        vs_main_freeHeapR(zoneContext.unk1C);
                    }

                    zoneContext.unk1C = NULL;
                    zoneContext.unk14 = 0;
                    return;
                }
            } else if (vs_main_actorExtraShp[template->shpId] != 0) {
                if ((vs_battle_actors[actorSlot + 4] == NULL)
                    && (slots[actorSlot + 4] == 0)) {
                    slots[actorSlot + 4] = 1;
                } else {
                    vs_main_nop10(0x86, 0);

                    if (zoneContext.unk1C != NULL) {
                        vs_main_freeHeapR(zoneContext.unk1C);
                    }

                    zoneContext.unk1C = NULL;
                    zoneContext.unk14 = 0;
                    return;
                }
            }

            if (visible) {
                if (id == 0x7F) {
                    data.x = enemy->x;
                    data.z = enemy->z;
                    data.surface = enemy->direction;
                    data.extra = enemy->height * 64;
                    func_800774FC(actorSlot, 0x7F, 0, 0, 0, 0, &data, param);
                } else {
                    func_800775C0(actorSlot, enemy, template, param);
                }
            }
        } else {
            u_int flag = getStateFlag(((MpdCubeSpawn*)enemy)->flag & 0x3FF);
            u_int model;
            u_int max = ((MpdCubeSpawn*)enemy)->flagMax;

            if ((flag >= ((MpdCubeSpawn*)enemy)->flagMin) && (flag <= max)) {
                data.x = ((MpdCubeSpawn*)enemy)->x;
                data.z = ((MpdCubeSpawn*)enemy)->z;
                data.surface = ((MpdCubeSpawn*)enemy)->y;
                data.extra = ((MpdCubeSpawn*)enemy)->direction * 64;
                actorSlot = ((MpdCubeSpawn*)enemy)->slot;

                if (actorSlot == actorSlotNone) {
                    for (j = 2; j < 16; ++j) {
                        if ((vs_battle_actors[j] == NULL) && (slots[j] == 0)) {
                            actorSlot = j;
                            break;
                        }
                    }
                    if (j >= 16) {
                        vs_main_nop10(0x86, 0);
                        return;
                    }
                }

                param = ((MpdCubeSpawn*)enemy)->model;
                model = param;
                func_800765B0(actorSlot, (model >> 12) | (model & 0xF00), &data,
                    ((model >> 3) & 0x1C) | (data.extra / 64), 0);
            }
        }
    }

    for (i = 0; i < 32; ++i) {
        enemy = &zoneContext.mpdEnemies[i];
        saved = findSavedEnemy(i);

        if (saved != NULL) {
            saved->hidden = enemy->hidden;
        }
    }
    if (zoneContext.unk1C != NULL) {
        vs_main_freeHeapR(zoneContext.unk1C);
    }

    zoneContext.unk1C = NULL;
    zoneContext.unk14 = 0;
}

void func_80089888(void)
{
    SVECTOR sp10;
    vs_ActorPosition sp18;
    func_80089888_t sp28;

    func_8009D458();
    sp28.unk0_0 = vs_battle_spawnPoint.x;
    sp28.unk0_16 = vs_battle_spawnPoint.z;
    sp28.unk0_8 = vs_battle_spawnPoint.triggerTile.arrivalSurface;
    sp28.unk0_24 = vs_battle_spawnPoint.facing * 64;
    func_800A30A0(0, &sp28, -0x800, 2);

    if (vs_battle_spawnPoint.walkForward) {
        switch (vs_battle_spawnPoint.facing) {
        case 0:
            sp10.vx = 0x40;
            sp10.vz = 0;
            sp10.vy = 0;
            break;
        case 1:
            sp10.vx = 0;
            sp10.vz = 0x40;
            sp10.vy = 0;
            break;
        case 2:
            sp10.vx = 0x40;
            sp10.vz = 0;
            sp10.vy = 0;
            break;
        case 3:
            sp10.vx = 0;
            sp10.vz = 0x40;
            sp10.vy = 0;
            break;
        default:
            sp10.vy = 0;
            break;
        }
        func_800A9D24(0, &sp10, 0);
    }
    vs_battle_getActorPosition(0, &sp18);
    func_8009E5C4(0);
    func_800A4828(0, &vs_scratch.viewMatrix);
    func_800A0A1C(0, 0);
    func_800E6158();
}

static void selectSavedZoneEnemies(void)
{
    int j;
    int i;
    int var_s4;
    MpdEnemy* temp_s2;
    vs_SavedEnemyState* temp_v0;

    var_s4 = 0;

    for (j = 0; j < 4; ++j) {
        if ((vs_main_savedZoneEnemies[j].lru != 0)
            && (vs_main_savedZoneEnemies[j].zndId == zoneContext.zndId)
            && (vs_main_savedZoneEnemies[j].mapId == zoneContext.mapId)) {
            var_s4 = 1;
            vs_main_savedZoneEnemiesIndex = j;
            for (i = 0; i < zoneContext.mpdEnemyCount; ++i) {
                temp_s2 = &zoneContext.mpdEnemies[i];
                temp_v0 = findSavedEnemy(i);
                if (temp_v0 != NULL) {
                    temp_s2->hidden = temp_v0->hidden;
                }
            }
            break;
        }
    }

    if (var_s4 == 0) {
        i = 0;
        for (j = 0; j < 4; ++j) {
            if (vs_main_savedZoneEnemies[j].lru < vs_main_savedZoneEnemies[i].lru) {
                i = j;
            }
        }
        vs_main_savedZoneEnemiesIndex = i;
        vs_main_bzero(&vs_main_savedZoneEnemies[i], sizeof vs_main_savedZoneEnemies[i]);
    }

    for (i = 0; i < 4; ++i) {
        if (vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].lru
            < vs_main_savedZoneEnemies[i].lru) {
            --vs_main_savedZoneEnemies[i].lru;
        }
    }

    vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].lru = 4;
    vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].zndId = zoneContext.zndId;
    vs_main_savedZoneEnemies[vs_main_savedZoneEnemiesIndex].mapId = zoneContext.mapId;
}

void loadMpdEnemySection(void* data, u_int dataLen)
{
    if (dataLen != 0) {
        zoneContext.mpdEnemies = vs_main_allocHeap(dataLen);
        vs_main_memcpy(zoneContext.mpdEnemies, data, dataLen);
        zoneContext.mpdEnemyCount = dataLen / sizeof(MpdEnemy);
        return;
    }
    zoneContext.mpdEnemies = NULL;
    zoneContext.mpdEnemyCount = 0;
}

void enableDispMask(void) { SetDispMask(1); }

void disableDispMask(void) { SetDispMask(0); }

void loadMpd(int id)
{
    vs_CdFile file;

    file.lba = zoneContext.mpdLbas[id].lba;
    file.size = zoneContext.mpdLbas[id].size;

    if (zoneContext.mpd.cdFile != NULL) {
        vs_main_nop9(0x89, 0);
    }
    zoneContext.mpd.cdFile = vs_main_allocateCdQueueSlot(&file);
    if (zoneContext.mpd.data != NULL) {
        vs_main_nop9(0x8A, 0);
    }
    zoneContext.mpd.data = vs_main_allocHeapR(file.size);
    vs_main_cdEnqueuePriority(zoneContext.mpd.cdFile, zoneContext.mpd.data);
}

void func_80089DC0(int arg0)
{
    VECTOR sp20;
    VECTOR lookAt;
    vs_ActorPosition sp40;
    int temp_s4;
    int var_a0;
    char* mpdHeader;
    int v0;

    if (zoneContext.mpd.cdFile == NULL) {
        loadMpd(arg0);
    }

    while (zoneContext.mpd.cdFile->state != CdQueueStateLoaded) {
        vs_main_gametimeUpdate(0);
    }

    vs_main_freeCdQueueSlot(zoneContext.mpd.cdFile);
    zoneContext.mpd.cdFile = NULL;

    vs_main_prims[0] = vs_main_allocHeap(0x20000);
    vs_main_prims[1] = vs_main_allocHeap(0x20000);

    vs_main_clutInit();

    mpdHeader = zoneContext.mpd.data;
    v0 = ((MpdHeader*)mpdHeader)->roomSectionOffset;

    loadMpdRoomSection(0, (void*)(v0 + (int)mpdHeader));

    zoneContext.zndId = vs_battle_spawnPoint.zndId;
    zoneContext.mapId = vs_battle_spawnPoint.mpdId;

    var_a0 = vs_battle_getCurrentSceneId();

    if (var_a0 != zoneContext.unk68) {
        zoneContext.unk68 = var_a0;
        func_80088CAC();
    }

    if (vs_main_battleTimer.lifetime == battleTimerClearOnMapLoad) {
        stopBattleTimer();
    }

    recordRoomSeen = 1;
    var_a0 = getCollisionMapDimensions(0);
    zoneContext.unk3C = (var_a0 & 0xFFFF) / 16;

    if (var_a0 < 0) {
        var_a0 += 0xFFFFF;
    }
    zoneContext.unk3E = var_a0 >> 0x14;

    if (getMapBounds(0) != NULL) {
        zoneContext.bounds = *getMapBounds(0);
    } else {
        zoneContext.bounds.minZ = 0;
        zoneContext.bounds.minX = 0;
        zoneContext.bounds.maxX = zoneContext.unk3C;
        zoneContext.bounds.maxZ = zoneContext.unk3E;
    }

    {
        short* v0;
        ZoneContextMpd* mpd = &zoneContext.mpd;
        mpd->unk0 = 0;
        v0 = &mpd->unk8;
        mpd->unk2 = 0;
        mpd->unk4 = 0;
        mpd->unk8 = 0;
        v0[1] = 0;
        v0[2] = 0;
    }

    vs_main_loadBgColors();

    if (((MpdHeader*)mpdHeader)->lootSectionLen != 0) {
        v0 = ((MpdHeader*)mpdHeader)->lootSectionOffset;
        loadMpdLootSection((void*)(v0 + (int)mpdHeader));
    }

    {
        u_short arg5;
        int arg2;
        int new_var;
        int arg4;
        int arg0 = ((MpdHeader*)mpdHeader)->triggerSectionOffset;
        arg0 += (int)mpdHeader;
        arg2 = ((MpdHeader*)mpdHeader)->entryScriptOffset;
        arg2 += ((int)mpdHeader);
        arg4 = ((MpdHeader*)mpdHeader)->triggeredScriptsOffset;
        arg4 += ((int)mpdHeader);
        arg5 = ((MpdHeader*)mpdHeader)->triggeredScriptsLen;
        new_var = 1;
        temp_s4 = loadMpdEventSections((void*)(arg0),
            ((MpdHeader*)mpdHeader)->triggerSectionLen, (void*)(arg2),
            ((MpdHeader*)mpdHeader)->entryScriptLen, (void*)(arg4), arg5,
            vs_main_startState == new_var);
    }

    if (vs_main_startState == 1) {
        vs_main_startState = 5;
    }

    v0 = ((MpdHeader*)mpdHeader)->enemySectionOffset;
    loadMpdEnemySection(
        (void*)(v0 + (int)mpdHeader), ((MpdHeader*)mpdHeader)->enemySectionLen);

    vs_main_freeHeapR(mpdHeader);

    zoneContext.mpd.data = NULL;

    selectSavedZoneEnemies();
    func_80089888();
    func_80089114();
    func_800A35A8();
    func_80093FEC(0, 0, vs_battle_player->stats->statuses & 0x21000, 1);
    func_80086754(0x21000, vs_battle_player->stats);

    firstPersonRendering = 0;
    renderAllGeometry = 0;
    D_800F1A50[0] = 1;
    D_800F1868 = 0;
    setActorsAwake(1);
    vs_main_unused1 = 0;
    vs_main_unused2 = 0;
    vs_main_unused0 = 0;
    vs_main_buttonRepeat = 0;
    vs_main_buttonsReleased = 0;
    vs_main_buttonsPressed.all = 0;
    vs_main_buttonsPreviousState = 0;
    vs_main_buttonsState = 0;
    vs_scratch.camera.farClip = ONE;

    if (vs_battle_screenTransitionEffect == 3) {
        vs_battle_screenTransitionStep = 0;
        vs_battle_screenTransitionAlpha = 0;
    } else {
        vs_battle_screenTransitionStep = 3;
    }

    setNearClip(ONE / 64);
    vs_battle_setProjectionDistance(ONE / 8);

    vs_battle_cameraCurrentSpherical.delta.yaw = 0;
    vs_battle_cameraCurrentSpherical.delta.distance = 0;
    vs_battle_cameraCurrentSpherical.values.yaw =
        vs_battle_cameraCurrentSpherical.delta.pitch;
    vs_battle_cameraCurrentSpherical.values.distance =
        vs_battle_cameraCurrentSpherical.initialDistance;
    if (vs_battle_cameraCurrentSpherical.initialDistance == (3 * ONE / 8)) {
        vs_battle_cameraCurrentSpherical.delta.mode = 1;
    } else {
        vs_battle_cameraCurrentSpherical.delta.mode = 3;
    }

    vs_battle_cameraCurrentSpherical.values.pitch = -384;
    vs_battle_cameraCurrentSpherical.unk24 = 0;

    if ((zoneContext.zndId == 27) && (zoneContext.mapId == 1)) {
        vs_battle_cameraCurrentSpherical.values.pitch = -128;
    }

    D_800F1908 = 0;

    vs_battle_getActorPosition(0, &sp40);

    sp20.vx = sp40.position.vx * ONE;
    sp20.vy = sp40.position.vy * ONE - 90 * ONE;
    sp20.vz = sp40.position.vz * ONE;

    clampPositionToZoneBounds(&sp20, &lookAt);

    vs_scratch.camera.lookAt = lookAt;
    vs_scratch.camera.angles.vy = vs_battle_cameraCurrentSpherical.values.yaw;

    setCameraPositionFromAngles(&vs_battle_cameraCurrentSpherical.values);
    vs_battle_getActorPosition(0, &sp40);
    updateCulledGeometry(0, &sp40.tile);
    func_8007D360();
    vs_main_commitClut();
    func_800760CC(0x140, 0xF0, vs_main_projectionDistance, 0, 0, 0);

    if ((temp_s4 << 0x10) != 0) {
        func_8008EA90(1);
        func_80073718();
    } else {
        if (requestEvent(eventTriggerMapLoad, 0, 0, 0) == eventRequestMade) {
            signalEventReady();
            func_8008EA90(1);
            func_80073718();
        } else {
            showCurrentRoom();
            enableAllActors();
            func_8008EA90(0);
            func_80093A14();
            func_8006F5CC();
            func_800CB654(0);
            if (zoneContext.musicSlot != 0) {
                vs_main_playMusicSlot(zoneContext.musicSlot, 0x7F, 0);
            }
            vs_battle_screenTransitionStep = 4;
            enableDispMask();
        }
    }
    vs_main_padDisconnectAll();
}

void func_8008A364(void)
{
    int i;

    for (i = 2; i < 16; ++i) {
        removeActorBySlot(i, 0);
    }
}

void func_8008A3A0(void)
{
    int i;

    for (i = 0; i < 2; ++i) {
        vs_scratch.depthOt = vs_main_ot[vs_main_frameBuf] + 4;
        ClearOTagR(vs_scratch.depthOt, 0x800);
        func_8007DF40();
        drawScreenTransition(vs_scratch.depthOt);
        func_8007629C(vs_scratch.depthOt + 0x7FF);
    }

    DrawSync(0);
    vs_main_gametimeUpdate(0);
    unloadMpdEventSections();
    setRoomSeen();
    func_8008ABF0(0);
    if (zoneContext.mpdEnemies != NULL) {
        vs_main_freeHeap(zoneContext.mpdEnemies);
    }
    if (vs_battle_actors[1] != NULL) {
        func_800E7454(vs_battle_actors[1]);
    }
    func_8008A364();
    func_800E6F1C();
    func_80095B7C(0, 0);
    func_8009D6F4();
    func_8008A6FC();
    vs_main_freeHeap(vs_main_prims[1]);
    vs_main_freeHeap(vs_main_prims[0]);
}

void func_8008A4DC(int arg0)
{
    if (arg0 != 0) {
        D_800F190C = 1;
    } else {
        D_800F190C = 0;
    }
}

int vs_battle_getSavePointId(void)
{
    vs_ActorPosition sp10;
    u_int temp_a2;
    u_int temp_v0_2;
    u_int var_a2;
    int var_a0;
    int var_a1;
    vs_TilePosition* s0;

    vs_battle_getActorPosition(0, &sp10);

    temp_v0_2 = vs_battle_getActorFlags(0);
    temp_a2 = temp_v0_2 & 0x70000;
    s0 = &sp10.tile;

    if (temp_a2 != 0) {
        var_a0 = 0;
        var_a1 = 0;
        var_a2 = temp_a2 >> 0x10;
    } else {
        var_a0 = s0->x;
        var_a1 = s0->z;
        var_a2 = s0->surface;
    }

    if ((getRoomTile(var_a0, var_a1, var_a2)->unk0_16 & 1) && (!(temp_v0_2 & 0x504000))) {
        MpdRoomSection9* room = func_8008D438(s0->x, s0->z, s0->surface);
        if ((room != NULL) && (room->unk6 == 16)) {
            return room->unkA;
        }
    }
    return 0;
}

int vs_battle_getActionBlockers(int actorSlot, int actionId)
{
    vs_Action* action = &vs_main_actions[actionId];
    vs_ActorStats* stats = vs_battle_actors[actorSlot]->stats;
    int ret = stats->cooldown != 0;

    if (!(getActionCost(actionId, stats, 0) & 0xFF000000)) {
        ret |= vsBattleActionBlockerCost;
    }

    if ((actorSlot == 0) && (!(action->unlocked << 15))) {
        ret |= vsBattleActionBlockerRestricted;
    }

    if (actionId < 141) {
        if (stats->statuses & 0x1000) {
            ret |= vsBattleActionBlockerRestricted;
        }
    } else if (actionId < 224) {
        if (vs_battle_actors[actorSlot]->weaponDrawn == 0) {
            ret |= vsBattleActionBlockerRestricted;
        }

        if (stats->statuses & 0x2000) {
            ret |= vsBattleActionBlockerRestricted;
        }
    }
    return ret;
}

void func_8008A6FC(void)
{
    vs_LootListNode* var_a0 = lootListHead;

    while (var_a0 != 0) {
        vs_LootListNode* temp_s0 = var_a0->next;
        vs_main_freeHeapR(var_a0);
        var_a0 = temp_s0;
    }
    lootListHead = NULL;
}

void loadZndTims(void* data)
{
    TIM_IMAGE tim;
    u_long* timPtrs[4];
    int numTims;
    int i;
    u_long* dataPtr = data;
    int byteOffset = 0;
    int* sizePtr = (int*)dataPtr;
    u_long** ptrTableEntry = timPtrs;

    do {
        if (*sizePtr > 0) {
            *ptrTableEntry = dataPtr + ((byteOffset / 4) + 4);
        } else {
            *ptrTableEntry = NULL;
        }
        byteOffset += *sizePtr;
        ++sizePtr;
        ++ptrTableEntry;
    } while ((long)sizePtr < ((long)data + 0x10));

    dataPtr = timPtrs[0];
    numTims = *dataPtr++;

    for (i = 0; i < numTims; ++i) {
        byteOffset = *dataPtr++;

        vs_battle_parseTim(dataPtr, &tim);

        if (tim.paddr != NULL) {
            if (tim.prect->x >= 768) {
                int line = tim.prect->y;
                u_short* pixels = (u_short*)tim.paddr;

                while (line < (tim.prect->y + tim.prect->h)) {
                    u_int clutIndex = line - 224;
                    if (clutIndex < 4) {
                        func_8008B2E0(
                            pixels, clutIndex, tim.prect->x - 768, tim.prect->w);
                    }
                    ++line;
                    pixels += tim.prect->w;
                }
            } else {
                tim.prect->x -= 320;
                tim.prect->y += 256;
                LoadImage(tim.prect, tim.paddr);
            }
        }
        dataPtr += byteOffset >> 2;
    }
    DrawSync(0);
}

int loadMpdRoomSection(int arg0, void* data)
{
    int i;
    void* temp_v0;
    MpdRoomSection* var_s0;
    MpdRoomSectionE* sectionE;
    u_int dataSz;

    D_800F1BB0.unk6 = 0;

    for (i = 0, dataSz = 0; i < 24; ++i) {
        dataSz += ((int*)data)[i];
    }

    if (dataSz == 0) {
        return 0;
    }

    vs_main_memcpy(&vs_battle_roomData.header, data, 0x60);
    temp_v0 = vs_main_allocHeap(dataSz);
    vs_main_memcpy(temp_v0, data + 0x60, dataSz);

    dataSz = 0;
    var_s0 = &vs_battle_roomData;

    for (i = 0; i < 24; i++) {
        if (((int*)data)[i] > 0) {
            (&var_s0->geometrySection)[i] = (void*)(temp_v0 + dataSz);
        } else {
            (&var_s0->geometrySection)[i] = NULL;
        }
        dataSz += ((int*)data)[i];
    }

    vs_battle_roomData.unk0 = 1;
    vs_battle_roomData.unk1 = 0;
    vs_battle_roomData.unk2 = arg0;

    if (vs_battle_roomData.geometrySection != NULL) {
        func_8008B390(11, vs_battle_roomData.geometrySection);
    }

    sectionE = vs_battle_roomData.sectionE;
    if (sectionE != NULL) {
        sectionE->unkC = (int*)(sectionE + 1);
        if (sectionE->unk8 > 0) {
            sectionE->unk10 = (int*)(sectionE + 1);
            sectionE->unk10 += sectionE->unk4 >> 2;
        } else {
            sectionE->unk10 = NULL;
        }
    }

    if (vs_battle_roomData.collisionMapSection != NULL) {
        vs_battle_roomData.collisionMapSection->unk6 =
            vs_battle_roomData.collisionMapSection->width
            * vs_battle_roomData.collisionMapSection->height;
    }

    if (vs_battle_roomData.sectionF != NULL) {
        vs_battle_initSceneAndGetRoomNames(vs_battle_roomData.sectionF);
        vs_battle_setRoomsUnk0(vs_battle_roomData.sectionF);
        vs_battle_roomData.sectionF->rooms[0].visited = 1;
        if (vs_main_stateFlags.doorEntered == 0) {
            setEnteredDoor(vs_battle_doorEntered);
        } else {
            setEnteredDoor(vs_main_stateFlags.doorEntered - 1);
            vs_main_stateFlags.doorEntered = 0;
        }
    }

    func_8008B6B4();
    func_80092548();
    func_8008D710();
    func_8008C538();
    func_80093AB4();
    func_8008E8F8();
    func_8008E938();
    func_8008B320();

    D_800F1BBC = 0;

    if (vs_battle_roomData.sectionE != NULL) {
        vs_main_wait();
    }
    return 1;
}

void vs_battle_setDoorEntered(void)
{
    vs_main_stateFlags.doorEntered = vs_battle_doorEntered + 1;
}

int showRoom(int id)
{
    if ((vs_battle_roomData.unk0 == 1) && (vs_battle_roomData.unk2 == id)) {
        vs_battle_roomData.unk1 = vs_battle_roomData.unk0;
        return 1;
    }
    return 0;
}

int hideRoom(int id)
{
    if ((vs_battle_roomData.unk0 == 1) && (vs_battle_roomData.unk2 == id)) {
        vs_battle_roomData.unk1 = 0;
        return 1;
    }
    return 0;
}

int func_8008ABF0(int arg0)
{
    if (vs_battle_roomData.unk0 == 1) {
        if (vs_battle_roomData.unk2 == arg0) {
            unloadBackground();
            func_80091378();
            func_80092A18();
            if (vs_battle_roomData.geometrySection != 0) {
                vs_main_freeHeap((void*)vs_battle_roomData.geometrySection);
            }
            vs_main_bzero(&vs_battle_roomData, 0xC4);
            return 1;
        }
    }
    return 0;
}

void func_8008AC78(void)
{
    vs_GeomOffset originalOffset;
    vs_GeomOffset mapOffset;
    RECT mapArea;
    MATRIX mapMatrix;
    DR_AREA* drawArea;
    LINE_G4* border;
    LINE_G2* edge;
    LINE_G2* nextLine;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    func_8008DF14();
    func_8009627C();
    func_8008C0C0();

    if (D_800F1BA4 == 0) {
        int i;

        for (i = 0; i < (vs_gametime_vblanksPerFrame >> 1); ++i) {
            func_80091B04();
        }
    }

    func_8008CEB0();
    func_80090EEC();

    if (vs_battle_roomData.unk0 != 1 || vs_battle_roomData.unk1 != 1) {
        return;
    }

    if (vs_battle_roomData.geometrySection != NULL) {
        int facing = VS_SCRATCH->camera.angles.vy;
        int facing0 = 1 << (((0x9C0 - facing) & 0xFFF) >> 9);
        int facing1 = 1 << (((0x840 - facing) & 0xFFF) >> 9);
        int facing2 = 1 << (((0x900 - facing) & 0xFFF) >> 9);
        VS_SCRATCH->firstPersonViewFacing =
            (VS_SCRATCH->firstPersonViewFacing & ~0xFF) | facing0 | facing1 | facing2;
        func_8008B1FC(vs_battle_roomData.geometrySection);
    }

    if (vs_battle_roomData.unk0 != 1 || vs_battle_roomData.unk1 != 1
        || !(vs_main_settings.simpleMap & 1) || vs_battle_roomData.sectionF == NULL) {
        return;
    }

    if (D_800F1CD6 != 0) {
        if (++D_800F1CD4 > 8) {
            D_800F1CD4 = 8;
        }
    } else {
        D_800F1CD4 -= 2;

        if (D_800F1CD4 < 0) {
            D_800F1CD4 = 0;
        }
    }

    if (D_800F1CD4 <= 0) {
        return;
    }

    func_8008B590(&mapMatrix, 0x800 - VS_SCRATCH->camera.angles.vy);
    SetRotMatrix(&mapMatrix);
    drawArea = VS_SCRATCH->nextPrim;
    SetDrawArea(drawArea, &vs_main_drawEnv[(vs_main_frameBuf + 1) & 1].clip);
    AddPrim(VS_SCRATCH->depthOt + 5, drawArea);
    ++drawArea;
    VS_SCRATCH->nextPrim = drawArea;

    if (vs_main_drawEnv[(vs_main_frameBuf + 1) & 1].clip.x < 320) {
        mapArea.x = 216;
    } else {
        mapArea.x = 536;
    }

    mapArea.y = 156;
    mapArea.w = 96;
    mapArea.h = 64;
    mapOffset.y = 196;
    mapOffset.x = 392 - (D_800F1CD4 << 4);
    vs_battle_getGeomOffset(&originalOffset);
    vs_battle_setGeomOffset(&mapOffset);
    func_80098F8C(vs_battle_roomData.sectionF);
    vs_battle_setGeomOffset(&originalOffset);
    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    drawArea = VS_SCRATCH->nextPrim;
    SetDrawArea(drawArea, &mapArea);
    AddPrim(VS_SCRATCH->depthOt + 5, drawArea);
    ++drawArea;
    VS_SCRATCH->nextPrim = drawArea;

    if (!(vs_main_settings.simpleMap & 2)) {
        return;
    }

    border = (LINE_G4*)drawArea;
    setLineG4(border);
    setXY4(border, 215, 155, 313, 155, 313, 220, 215, 220);
    setSemiTrans(border, 1);
    AddPrim(VS_SCRATCH->depthOt + 5, border++);
    // Retain the frame pointer for the color update below.
    nextLine = (LINE_G2*)border--;
    setLineG2(nextLine);
    setSemiTrans(nextLine, 1);
    setXY2(nextLine, 215, 220, 215, 155);
    edge = nextLine++;
    AddPrim(VS_SCRATCH->depthOt + 5, edge);
    VS_SCRATCH->nextPrim = nextLine;
    insertTPage(5, getTPage(0, 3, 0, 0));

    if (vs_battle_player->weaponDrawn == 1) {
        int pulse = rsin(D_800F1BA0 << 8) / 64;
        int shade;
        D_800F1BA0 += vs_gametime_vblanksPerFrame / 2;
        shade = 128 - pulse;
        setRGB0(border, shade, 0, 0);
        setRGB1(border, shade + 32, 0, 0);
        setRGB2(border, shade + 63, 0, 0);
        setRGB3(border, shade + 32, 0, 0);
        setRGB0(edge, shade + 32, 0, 0);
        setRGB1(edge, shade, 0, 0);
    } else {
        D_800F1BA0 = 0;
        setRGB0(border, 0, 128, 0);
        setRGB1(border, 0, 192, 0);
        setRGB2(border, 0, 255, 0);
        setRGB3(border, 0, 192, 0);
        setRGB0(edge, 0, 192, 0);
        setRGB1(edge, 0, 128, 0);
    }
}

void func_8008B1FC(void* arg0)
{
    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    func_800983F8(arg0);
    D_800F1CC0 = VS_SCRATCH->nextPrim;
    func_8009723C(arg0, firstPersonRendering);
    D_800F1BB8 = VS_SCRATCH->nextPrim;
    if (D_800F1BB0.unk6 != 0) {
        func_80098D6C(D_800F1CC0, D_800F1BB8, &D_800F1BB0, 0);
    }
}

void func_8008B28C(void)
{
    if (D_800F1BA4 == 0) {
        D_800F1CDC += vs_gametime_vblanksPerFrame;
    }
}

void func_8008B2C0(int arg0)
{
    if (vs_battle_roomData.unk0 != 0) {
        vs_battle_roomData.unk1 = arg0;
    }
}

void func_8008B2E0(void* arg0, int arg1, int arg2, int arg3)
{
    vs_main_memcpy(D_800F1BA8 + (((arg1 * 256) + arg2)), arg0, arg3 * 2);
}

void func_8008B320(void)
{
    vs_main_loadClut(D_800F1BA8, 0, 0, 0x100);
    vs_main_loadClut(D_800F1BA8 + 0x100, 1, 0, 0x100);
    vs_main_loadClut(D_800F1BA8 + 0x200, 2, 0, 0x100);
    func_80099960(D_800F1BA8 + 0x300);
}

void func_8008B390(int arg0, int* arg1)
{
    int i;

    int* var_a1 = arg1;
    int temp_t3 = *arg1;
    var_a1 = arg1 + 1;

    for (i = 0; i < temp_t3; ++i) {
        void* temp_v1 = arg1 + ((var_a1[7] >> 2));
        int temp_t0 = *(int*)temp_v1;
        int temp_t2;
        int j;

        temp_v1 += 4;
        temp_t2 = *(int*)temp_v1;
        temp_v1 += 4;

        for (j = 0; j < temp_t0; ++j, temp_v1 += 0x20) {
            *((short*)(temp_v1 + 0x1E)) += arg0;
        }

        for (j = 0; j < temp_t2; ++j, temp_v1 += 0x28) {
            *((short*)(temp_v1 + 0x1E)) += arg0;
        }
        var_a1 += 0x10;
    }
}

void func_8008B430(CVECTOR* arg0, int arg1)
{
    if ((arg0->r == 0) && (arg0->g == 0) && (arg0->b == 0) && (arg1 == 0)) {
        D_800F1BB0.unk6 = 0;
        return;
    }
    D_800F1BB0.unk6 = 1;
    D_800F1BB0.unk4 = arg1;
    D_800F1BB0.unk0 = arg0->r;
    D_800F1BB0.unk1 = arg0->g;
    D_800F1BB0.unk2 = arg0->b;
}

void func_8008B4B0(void) { D_800F1BB0.unk6 = 0; }

void func_8008B4BC(int arg0) { D_800F1BA4 = arg0; }

int func_8008B4C8(char arg0) { return D_800F1CD6 = arg0; }

void vs_battle_setRoomsUnk0(vs_Scene* scene)
{
    int i;
    vs_Room* room = scene->rooms;
    int roomCount = scene->roomCount;

    for (i = 0; i < roomCount; ++i, ++room) {
        int roomId = getRoomId(room->zoneId, room->mapId - 1);
        if (roomId > 0) {
            room->visited =
                vs_main_mapStatus.roomFlags[roomId >> 5] & (1 << (roomId & 0x1F));
        } else {
            room->visited = 0;
        }
    }
}

void vsBattleNop2(UNUSED int arg0) { }

void func_8008B590(MATRIX* arg0, int arg1)
{
    int temp_s0 = rsin(arg1);
    int temp_v0 = rcos(arg1);
    int a2 = -temp_s0;

    arg0->m[0][0] = temp_v0;
    arg0->m[0][1] = 0;
    arg0->m[0][2] = temp_s0;

    arg0->m[1][0] = ((a2 * -3138) / ONE);
    arg0->m[1][1] = 2633;
    arg0->m[1][2] = (-(temp_v0 * 3138) / ONE);

    arg0->m[2][0] = ((a2 * 2633) / ONE);
    arg0->m[2][1] = 3138;
    arg0->m[2][2] = ((temp_v0 * 2633) / ONE);
}

void func_8008B6B4(void)
{
    D_800F1D6A = 0;
    D_800F1D6C = 0;
    vs_main_bzero(D_800F1D28, sizeof D_800F1D28);
}

UNUSED MpdTile* getRoomTileMap(void) { return vs_battle_roomData.tileMap; }

int func_8008B6FC(void) { return vs_battle_roomData.section6; }

int getCollisionMapDimensions(UNUSED int arg0)
{
    if (vs_battle_roomData.collisionMapSection != NULL) {
        return (vs_battle_roomData.collisionMapSection->height << 0x14)
             | ((u_short)(vs_battle_roomData.collisionMapSection->width * 16));
    }
    return 0;
}

ZoneContextBounds* getMapBounds(UNUSED int arg0)
{
    if (vs_battle_roomData.section18 != NULL) {
        return vs_battle_roomData.section18;
    }
    return NULL;
}

MpdTile* getRoomTile(u_int x, u_int z, int surface)
{
    if (vs_battle_roomData.tileMap != NULL) {
        if (surface >= 2) {
            if (vs_battle_roomData.cloudstoneSection != NULL) {
                return &vs_battle_roomData.cloudstoneSection[surface - 2].tile;
            }
            return NULL;
        }
        if ((x < vs_battle_roomData.collisionMapSection->width)
            && (z < vs_battle_roomData.collisionMapSection->height)) {
            return &vs_battle_roomData
                        .tileMap[z * vs_battle_roomData.collisionMapSection->width + x];
        }
    }
    return NULL;
}

/**
 * Blocks or unblocks a tile in the room's walkable area.
 * @param layer 0 or 1 = layer of the tile grid, 2 and above = cloudstone (layer - 2)
 */
int setTileBlocked(int x, int row, int layer, int blocked)
{
    MpdTile* tile;

    if (vs_battle_roomData.tileMap != NULL) {
        if (blocked != 0) {
            blocked = tileShapeBlocked;
        }
        if (layer >= 2) {
            if (vs_battle_roomData.cloudstoneSection != NULL) {
                tile = &vs_battle_roomData.cloudstoneSection[layer - 2].tile;
                tile->shape = blocked;
                return 1;
            }
        } else {
            tile = &vs_battle_roomData
                        .tileMap[(layer * vs_battle_roomData.collisionMapSection->width
                                     * vs_battle_roomData.collisionMapSection->height)
                                 + (row * vs_battle_roomData.collisionMapSection->width)
                                 + x];
            tile->shape = blocked;
            return 1;
        }
    }
    return 0;
}

void func_8008B8F8(char (*arg0)[12])
{
    if (arg0 != NULL) {
        int doorId;
        vs_main_memcpy(&D_800F1CC8, arg0, sizeof D_800F1CC8);
        doorId = getDoorId((*arg0)[8]);
        vs_battle_doorEntered = doorId;
    } else {
        vs_main_bzero(&D_800F1CC8, sizeof D_800F1CC8);
        vs_battle_doorEntered = -1;
    }
}

void func_8008B960(int arg0, int arg1, int arg2)
{
    int temp_t4;
    int j;
    vs_Warp* var_s0;
    int i;

    if (vs_battle_roomData.doorSection != 0) {
        temp_t4 = vs_battle_roomData.header.doorSectionLen / 12;
        var_s0 = vs_battle_roomData.doorSection;
        for (i = 0; i < temp_t4; ++i, ++var_s0) {
            if ((arg2 >= 2) && (var_s0->triggerTile.surface == arg2)) {
                break;
            }
            if (var_s0->triggerTile.surface == arg2) {
                for (j = 0; j < 9; ++j) {
                    int new_var = 1;
                    if ((var_s0->triggerTile.x
                            == ((arg0 - new_var) + (j - ((j / 3) * 3))))
                        && (var_s0->triggerTile.z == ((arg1 - new_var) + (j / 3)))) {
                        break;
                    }
                }
                if (j != 9) {
                    break;
                }
            }
        }
        if (i == temp_t4) {
            var_s0 = NULL;
        }
    } else {
        var_s0 = NULL;
    }

    if (var_s0 != NULL) {
        vs_main_memcpy(&D_800F1CC8, var_s0, sizeof D_800F1CC8);
        temp_t4 = getDoorId(var_s0->doorId);
        vs_battle_doorEntered = temp_t4;
    } else {
        vs_main_bzero(&D_800F1CC8, sizeof D_800F1CC8);
        vs_battle_doorEntered = -1;
    }
}

static D_800F1D08_t* findDoorsAtTile(int x, int z, int surface)
{
    vs_Warp* var_s0;
    int temp_s1;
    int i;
    vs_Warp* new_var;

    if (vs_battle_roomData.doorSection != NULL) {
        var_s0 = vs_battle_roomData.doorSection;
        D_800F1D08.count = 0;
        temp_s1 = vs_battle_roomData.header.doorSectionLen / 12;

        vs_main_stateFlags.unkB2[1] = rand();

        for (i = 0; i < temp_s1; ++i, ++var_s0) {
            new_var = var_s0;
            if (((surface >= 2) && (new_var->triggerTile.surface == surface))
                || ((var_s0->triggerTile.x == x) && (var_s0->triggerTile.z == z)
                    && (var_s0->triggerTile.surface == surface))) {
                do {
                    D_800F1D08.values[D_800F1D08.count++] = var_s0;
                } while (0);
            }
        }
        return &D_800F1D08;
    }
    return NULL;
}

MpdRoomSectionA* func_8008BC04(int arg0, int arg1, int arg2)
{
    int temp_t2;
    MpdRoomSectionA* var_t0;
    int i;

    if (vs_battle_roomData.sectionA != 0) {
        temp_t2 = vs_battle_roomData.header.sectionALen / 20;
        var_t0 = vs_battle_roomData.sectionA;
        if (var_t0->unk0.unkA != 0) {
            for (i = 0; i < temp_t2; ++i, ++var_t0) {
                if ((var_t0->unk0.unk0 == arg0) && (var_t0->unk0.unk2 == arg1)
                    && (var_t0->unk0.unk4 == arg2)) {
                    return var_t0;
                }
                switch (var_t0->unk0.unk6 - 4) {
                case 0:
                    if ((var_t0->unk0.unk0 == arg0) && ((var_t0->unk0.unk2 - 1) == arg1)
                        && (var_t0->unk0.unk4 == arg2)) {
                        return var_t0;
                    }
                    break;
                case 1:
                    if (((var_t0->unk0.unk0 + 1) == arg0) && (var_t0->unk0.unk2 == arg1)
                        && (var_t0->unk0.unk4 == arg2)) {
                        return var_t0;
                    }
                    break;
                case 2:
                    if ((var_t0->unk0.unk0 == arg0) && ((var_t0->unk0.unk2 + 1) == arg1)
                        && (var_t0->unk0.unk4 == arg2)) {
                        return var_t0;
                    }
                    break;
                case 3:
                    if (((var_t0->unk0.unk0 - 1) == arg0) && (var_t0->unk0.unk2 == arg1)
                        && (var_t0->unk0.unk4 == arg2)) {
                        return var_t0;
                    }
                    break;
                }
            }
        }
    }
    return NULL;
}

void func_8008BD74(MpdRoomSectionA* arg0)
{
    MpdTile* var_a0;

    var_a0 = getRoomTile(arg0->unk0.unk0, arg0->unk0.unk2, arg0->unk0.unk4);
    if (var_a0 != NULL) {
        var_a0->shape ^= tileShapeBlocked;
    }
    var_a0 = NULL;
    switch (arg0->unk0.unk6 - 4) {
    case 0:
        var_a0 = getRoomTile(arg0->unk0.unk0, arg0->unk0.unk2 - 1, arg0->unk0.unk4);
        break;
    case 1:
        var_a0 = getRoomTile(arg0->unk0.unk0 + 1, arg0->unk0.unk2, arg0->unk0.unk4);
        break;
    case 2:
        var_a0 = getRoomTile(arg0->unk0.unk0, arg0->unk0.unk2 + 1, arg0->unk0.unk4);
        break;
    case 3:
        var_a0 = getRoomTile(arg0->unk0.unk0 - 1, arg0->unk0.unk2, arg0->unk0.unk4);
        break;
    }
    if ((arg0->unk0.unk6 >= 4) && (var_a0 != NULL)) {
        var_a0->shape ^= tileShapeBlocked;
    }
}

int func_8008BEBC(MpdRoomSectionA* arg0)
{
    if (arg0->unk12 == 0) {
        u_int temp_a0 = (u_short)arg0->keyOrSigil;
        arg0->unk12 = 1;
        if ((temp_a0 - 0x1CA) < 7) {
            func_8008E6DC((short)temp_a0 - 0x1CA);
        }
        if (arg0->unkE == 0) {
            arg0->unk13 = 8;
            func_8008C070(3, arg0);
            return 1;
        }
        func_8008BF48(arg0);
        return 1;
    }
    return 0;
}

int func_8008BF48(MpdRoomSectionA* arg0)
{
    MpdRoomSectionA* temp_s0;

    if (arg0->unkE == 0) {
        vs_main_playSfxDefault(0x7E, 0x1D);
        vs_main_playSfxDefault(0x7E, 0x1E);
    } else {
        vs_main_playSfxDefault(0x7E, 0x16);
        vs_main_playSfxDefault(0x7E, 0x17);
    }
    startRoomTask(arg0->unk0.unk8.lock.unk1);
    if (arg0->unkE != 0) {
        func_8008BD74(arg0);
    }
    if (arg0->unk10 != -1) {
        temp_s0 = vs_battle_roomData.sectionA;
        if (temp_s0[arg0->unk10].unk0.unkA != 0) {
            startRoomTask(temp_s0[arg0->unk10].unk0.unk8.lock.unk1);
            if (temp_s0[arg0->unk10].unkE != 0) {
                func_8008BD74(&temp_s0[arg0->unk10]);
            }
            temp_s0[arg0->unk10].unk12 = 1;
        }
    }
    func_8008C070(1, arg0);
    return 1;
}

void func_8008C070(int arg0, MpdRoomSectionA* arg1)
{
    int i;

    ++D_800F1D6A;

    for (i = 0; i < 8; ++i) {
        if (D_800F1D28[i].unk0 == 0) {
            D_800F1D28[i].unk0 = arg0;
            D_800F1D28[i].unk4 = arg1;
            return;
        }
    }
}

void func_8008C0C0(void)
{
    MpdRoomSectionA* temp_a0;
    int i;

    if (D_800F1D6A <= 0) {
        return;
    }

    for (i = 0; i < 8; ++i) {
        if (D_800F1D28[i].unk0 == 1) {
            if (func_8008C1C8(D_800F1D28[i].unk4) != 0) {
                D_800F1D28[i].unk0 = 0;
                D_800F1D28[i].unk4 = NULL;
                --D_800F1D6A;
            }
        } else if (D_800F1D28[i].unk0 == 2) {
            temp_a0 = D_800F1D28[i].unk4;
            if ((--temp_a0->unk0.unkA << 0x18) <= 0) {
                func_8008D658(temp_a0);
                D_800F1D28[i].unk0 = 0;
                D_800F1D28[i].unk4 = NULL;
                --D_800F1D6A;
            }
        } else if (D_800F1D28[i].unk0 == 3) {
            temp_a0 = D_800F1D28[i].unk4;
            if (!(--temp_a0->unk13)) {
                func_8008BF48(temp_a0);
                D_800F1D28[i].unk0 = 0;
                D_800F1D28[i].unk4 = NULL;
                --D_800F1D6A;
            }
        }
    }
}

int func_8008C1C8(MpdRoomSectionA* arg0)
{
    if (isRoomTaskRunning(arg0->unk0.unk8.lock.unk1) != 0) {
        return 0;
    }
    if (arg0->unkE == 0) {
        func_8008BD74(arg0);
    }
    arg0->unk12 = 0;
    arg0->unkE = arg0->unkE == 0;
    if (arg0->unk10 != -1) {
        MpdRoomSectionA* p = vs_battle_roomData.sectionA;
        if (p[arg0->unk10].unk0.unkA != 0) {
            if (p[arg0->unk10].unkE == 0) {
                func_8008BD74(&p[arg0->unk10]);
            }
            p[arg0->unk10].unkE = p[arg0->unk10].unkE == 0;
            p[arg0->unk10].unk12 = 0;
        }
    }
    return 1;
}

/**
 * Hides the geometry listed for a particular tile and camera view. Clears the previous
 * culling first.
 * @param tileX Tile x.
 * @param tileZ Tile z.
 * @param surface Tile surface.
 * @param zoom 1 if the camera is zoomed out (distance 0x900).
 * @return 1 if a matching record was found.
 */
int cullGeometryForView(int tileX, int tileZ, int surface, int zoom)
{
    MpdRoomSection11* var_a1;
    MpdRoomSection11* record;
    int i;
    int j;
    int len;
    int v;
    char* s1;

    if (vs_battle_roomData.section11 != 0) {
        clearCulledGeometry();
        v = ((vs_scratch.camera.angles.vy + 0x900) & 0xFFF) >> 9;
        var_a1 = vs_battle_roomData.section11;
        len = vs_battle_roomData.header.section11Len;
        for (i = 0; i < len;) {
            record = var_a1;
            if (record->x == tileX) {
                if ((((record->z)) == tileZ) && (((record->surface)) == surface)
                    && (((record->zoom)) == zoom)
                    && (((record->viewSector)) == (((v))))) {

                    s1 = record->geometryIds;
                    for (j = 0; j < record->count; ++j, ++s1) {
                        cullGeometryObject(*s1);
                    }
                    return 1;
                }
            }
            j = record->count + ((4 - (record->count & 3)) & 3) + 4;
            i += j;
            var_a1 = (MpdRoomSection11*)((char*)var_a1 + j);
        }
    }
    return 0;
}

/** Shows all geometry hidden by the culling, leaving objects hidden by scripts. */
void clearCulledGeometry(void)
{
    int temp_a1;
    int i;
    int* var_a0;

    var_a0 = vs_battle_roomData.geometrySection + 1;
    if (vs_battle_roomData.geometrySection != 0) {
        temp_a1 = vs_battle_roomData.geometrySection[0];
        for (i = 0; i < temp_a1; ++i) {
            *var_a0 &= ~0x1000;
            var_a0 += 16;
        }
    }
}

int func_8008C458(int arg0, UNUSED int arg1, CVECTOR* arg2, UNUSED SVECTOR* arg3)
{
    return func_80098B38(arg0, 0, arg2);
}

int func_8008C478(int arg0)
{
    if (vs_battle_roomData.section7 != 0) {
        return vs_battle_roomData.section7 + (arg0 * 8);
    }
    return 0;
}

int func_8008C49C(int arg0, int arg1)
{
    if (vs_battle_roomData.cloudstoneSection != NULL) {
        vs_battle_roomData.cloudstoneSection[arg0].rider = arg1;
        if ((arg1 >= 0) && (cloudstoneFreezeTimer == 0)) {
            D_800F1D70[arg0] = 0;
        }
        return 1;
    }
    return 0;
}

void func_8008C518(int arg0) { func_8008C49C(arg0, -1); }

void func_8008C538(void)
{
    MpdCloudstone* var_s2;
    int temp_s3;
    int i;
    int* temp_v0;
    u_int temp_a0;

    cloudstonesPaused = 0;
    cloudstoneFreezeTimer = 0;
    cloudstonesAltPalette = 0;

    for (i = 0; i < 4; ++i) {
        D_800F1D70[i] = 7;
    }

    if (vs_battle_roomData.cloudstoneSection != NULL) {
        temp_s3 = vs_battle_roomData.header.cloudstoneSectionLen / sizeof(MpdCloudstone);
        var_s2 = vs_battle_roomData.cloudstoneSection;
        for (i = 0; i < temp_s3; ++i, ++var_s2) {
            temp_v0 = func_8009195C(var_s2->geometryId);
            if (temp_v0 != NULL) {
                if (var_s2->stopped) {
                    temp_v0[0] |= 0x100;
                }

                temp_v0[1] = var_s2->x / ONE;
                temp_v0[2] = -(var_s2->y / ONE);
                temp_v0[3] = var_s2->z / ONE;
            }
        }
    }

    temp_a0 = D_800F1CC8.triggerTile.arrivalSurface;
    if (temp_a0 >= 2) {
        func_8008C6B4(temp_a0 - 2, -1);
    }
}

void func_8008C6B4(int arg0, int arg1)
{
    MpdCloudstone* temp_s0;
    int* temp_v0_5;

    if (vs_battle_roomData.cloudstoneSection != NULL) {
        temp_s0 = &vs_battle_roomData.cloudstoneSection[arg0];
        if (arg1 == -1) {
            arg1 = temp_s0->startWaypoint;
        }
        if (arg1 >= 0) {
            temp_s0->stopped = 0;
            temp_s0->rider = 0;
            temp_s0->toWaypoint = arg1;
            temp_s0->fromWaypoint = arg1;
            temp_s0->leg = arg1;
            temp_s0->timer = 0;
            temp_s0->docked = 0;

            temp_s0->x = temp_s0->waypoints[temp_s0->toWaypoint].vx;
            temp_s0->y = temp_s0->waypoints[temp_s0->toWaypoint].vy;
            temp_s0->z = temp_s0->waypoints[temp_s0->toWaypoint].vz;

            if (((temp_s0->fromWaypoint)) == ((temp_s0->lastWaypoint))) {
                temp_s0->pathDirection = 0;
                --temp_s0->toWaypoint;
            } else {
                temp_s0->pathDirection = 1;
                ++temp_s0->toWaypoint;
            }
            temp_v0_5 = func_8009195C(temp_s0->geometryId);
            if (temp_v0_5 != NULL) {
                temp_v0_5[1] = temp_s0->x / ONE;
                temp_v0_5[2] = -(temp_s0->y / ONE);
                temp_v0_5[3] = temp_s0->z / ONE;
            }
        }
    }
}

static short const D_80068BEC[] = { 8, 14, 16, 11, 7, 3, 1 };

int func_8008C8A8(void)
{
    SVECTOR point;
    MpdCloudstone* object;
    int count;
    int i;
    int tick;
    int* scene;
    u_int temp;

    if (D_800F1BA4 || vs_battle_roomData.cloudstoneSection == NULL || cloudstonesPaused) {
        return;
    }
    if (cloudstoneFreezeTimer > 0) {
        cloudstoneFreezeTimer -= vs_gametime_vblanksPerFrame >> 1;

        if (cloudstoneFreezeTimer < 30 && vs_main_frameBuf) {
            setCloudstonePalette(cloudstonesAltPalette == 0);
        }
        if (cloudstoneFreezeTimer <= 0) {
            setCloudstonePalette(0);
            cloudstoneFreezeTimer = 0;
        }

        return;
    }

    object = vs_battle_roomData.cloudstoneSection;
    count = vs_battle_roomData.header.cloudstoneSectionLen / sizeof *object;

    for (i = 0; i < count; ++i, ++object) {
        if (!object->stopped) {
            if (!object->needsRider || (*(u_int*)((char*)object + 4) & 0xFE) != 0xFE) {
                for (tick = 0; tick < (vs_gametime_vblanksPerFrame >> 1); ++tick) {
                    temp = D_800F1D70[i];

                    if (temp < 7) {
                        D_800F1D70[i] = temp + (vs_gametime_vblanksPerFrame >> 1);

                        if (D_800F1D70[i] >= 8) {
                            D_800F1D70[i] = 7;
                        }
                    }
                    if (!object->docked) {
                        object->x += object->legs[object->leg].vx;
                        object->y += object->legs[object->leg].vy;
                        object->z += object->legs[object->leg].vz;
                        point.vy = -(object->y / ONE);
                        point.vx = object->x / ONE;
                        point.vz = object->z / ONE;

                        if (func_800A4494(i + 2, &point)) {
                            object->x -= object->legs[object->leg].vx;
                            object->y -= object->legs[object->leg].vy;
                            object->z -= object->legs[object->leg].vz;
                        } else {
                            ++object->timer;

                            if (object->timer >= object->legs[object->leg].pad) {
                                object->timer = 0;
                                object->docked = 1;
                                object->x = object->waypoints[object->toWaypoint].vx;
                                object->y = object->waypoints[object->toWaypoint].vy;
                                object->z = object->waypoints[object->toWaypoint].vz;

                                if (object->toWaypoint == object->startWaypoint) {
                                    object->tile.unk0_14 = 1;
                                }
                            }
                        }
                    } else {
                        ++object->timer;

                        if (object->timer >= object->waypoints[object->toWaypoint].pad) {
                            object->timer = 0;
                            object->docked = 0;
                            object->fromWaypoint = object->toWaypoint;
                            ++object->leg;
                            object->tile.unk0_14 = 0;

                            if (object->fromWaypoint == 0) {
                                object->pathDirection = 1;
                                object->leg = 0;
                            } else if (object->fromWaypoint == object->lastWaypoint) {
                                object->pathDirection = 0;
                            }
                            if (object->pathDirection) {
                                ++object->toWaypoint;
                            } else {
                                --object->toWaypoint;
                            }
                        }
                    }
                }
            }

            scene = func_8009195C(object->geometryId);

            if (scene != NULL) {
                int y;

                scene[1] = object->x / ONE;
                y = object->y / ONE;
                temp = D_80068BEC[D_800F1D70[i]] - y;
                scene[2] = temp;
                scene[3] = object->z / ONE;
                scene[0] &= ~0x100;
            }
        } else {
            scene = func_8009195C(object->geometryId);

            if (scene != NULL) {
                scene[0] |= 0x100;
            }
        }
    }
}

void func_8008CEB0(void)
{
    MpdCloudstone* object;
    int i;
    int count;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    if (vs_battle_roomData.cloudstoneSection == NULL) {
        return;
    }
    object = vs_battle_roomData.cloudstoneSection;
    count = vs_battle_roomData.header.cloudstoneSectionLen / sizeof(MpdCloudstone);
    for (i = 0; i < count; ++i, ++object) {
        UNUSED int _[8];
        SVECTOR vertices[4];
        long projection;
        long flags;
        POLY_F4* polygon;
        int depth;
        int shade;
        MpdTile* cell;
        int height;
        int coordinate;
        int y;

        if (object->stopped || func_8009195C(object->geometryId) == NULL) {
            continue;
        }
        cell = getRoomTile(object->x / (ONE * 128), object->z / (ONE * 128), 0);
        if (cell->unk0_17 && (cell->unk0_0 < 15 || cell->unk0_0 >= 19)) {
            continue;
        }
        coordinate = object->x / ONE;
        height = getTerrainHeight(coordinate, object->z / ONE);
        height <<= 17;
        height >>= 17;
        coordinate = object->y;
        y = (coordinate /= -ONE);
        if (height <= y) {
            continue;
        }
        shade = (height - y) / 2;
        if (shade > 223) {
            shade = 223;
        }
        shade = 255 - shade;
        polygon = VS_SCRATCH->nextPrim;
        vertices[0].vx = (short)(object->x / ONE - 32) - shade / 8;
        vertices[0].vy = height;
        vertices[0].vz = (short)(object->z / ONE - 32) - shade / 8;
        vertices[1].vx = (short)(object->x / ONE + 32) + shade / 8;
        vertices[1].vy = height;
        vertices[1].vz = (short)(object->z / ONE - 32) - shade / 8;
        vertices[2].vx = (short)(object->x / ONE - 32) - shade / 8;
        vertices[2].vy = height;
        vertices[2].vz = (short)(object->z / ONE + 32) + shade / 8;
        vertices[3].vx = (short)(object->x / ONE + 32) + shade / 8;
        vertices[3].vy = height;
        vertices[3].vz = (short)(object->z / ONE + 32) + shade / 8;
        depth = RotAverage4(&vertices[0], &vertices[1], &vertices[2], &vertices[3],
            (long*)&polygon->x0, (long*)&polygon->x1, (long*)&polygon->x2,
            (long*)&polygon->x3, &projection, &flags);
        if (depth <= 4 || depth >= 2048) {
            continue;
        }
        setPolyF4(polygon);
        setSemiTrans(polygon, 1);
        setRGB0(polygon, shade / 2 + 16, shade / 2 + 16, shade / 2 + 16);
        AddPrim(VS_SCRATCH->depthOt + depth, polygon++);
        VS_SCRATCH->nextPrim = polygon;
        insertTPage(depth, getTPage(0, 2, 0, 0));
    }
}

int func_8008D2C0(SVECTOR arg0[])
{
    MpdCloudstone* var_t0;
    int i;
    int var_t1;
    int temp_t3;

    SVECTOR* a0 = arg0;

    do {
        if (vs_battle_roomData.cloudstoneSection != NULL) {
            var_t0 = vs_battle_roomData.cloudstoneSection;
            temp_t3 =
                vs_battle_roomData.header.cloudstoneSectionLen / sizeof(MpdCloudstone);
            var_t1 = 0;

            for (i = 0; i < temp_t3; ++i, ++var_t0) {
                if (!((var_t0->stopped))) {
                    do {
                        int v;
                        a0->vx = var_t0->x / ONE;
                        v = var_t0->y / ONE;
                        a0->vy = (D_80068BEC[D_800F1D70[i]] - v);
                        a0->vz = (var_t0->z / ONE);
                        a0->pad = i;
                    } while (0);
                    ++a0;
                    ++var_t1;
                }
            }
            return var_t1;
        }
    } while (0);
    return 0;
}

int vs_battle_inWorkshop(void) { return vs_battle_roomData.sectionB->isWorkshop; }

int func_8008D3E8(void) { return vs_battle_roomData.sectionB->unk31; }

int vs_battle_getCurrentSceneId(void) { return vs_battle_roomData.sectionB->sceneId; }

int func_8008D418(void)
{
    return (vs_battle_roomData.sectionB->unk52 << 0x10)
         | vs_battle_roomData.sectionB->unk54;
}

MpdRoomSection9* func_8008D438(int arg0, int arg1, int arg2)
{
    if (vs_battle_roomData.section9 != NULL) {
        MpdRoomSection9* var_t0 = vs_battle_roomData.section9;
        int temp_t1 =
            vs_battle_roomData.header.section9Len / sizeof *vs_battle_roomData.section9;
        int i;
        for (i = 0; i < temp_t1; ++i, ++var_t0) {
            if ((var_t0->unk0 == arg0) && (var_t0->unk2 == arg1)
                && (var_t0->unk4 == arg2)) {
                if (((vs_main_stateFlags.mapFlags[0] != 0)
                        || (vs_main_stateFlags.zoneFlags[0] != 0))
                    && (var_t0->unk6 < 16)) {
                    return NULL;
                } else {
                    return var_t0;
                }
            }
        }
    }
    return NULL;
}

MpdRoomSection13* func_8008D508(int arg0, int arg1, int arg2)
{
    int temp_t1;
    MpdRoomSection13* var_a3;
    int i;

    var_a3 = vs_battle_roomData.section13;
    do {
        if (var_a3 != NULL) {
            temp_t1 = vs_battle_roomData.header.section13Len
                    / sizeof *vs_battle_roomData.section13;
            for (i = 0; i < temp_t1; ++i, ++var_a3) {
                if ((var_a3->unk0 == arg0) && (var_a3->unk2 == arg1)) {
                    if (var_a3->unk4 == arg2) {
                        return var_a3;
                    }
                }
            }
        }
    } while (0);
    return NULL;
}

/** Stops the moving platforms from updating at all, or lets them resume. */
void setCloudstonesPaused(int paused) { cloudstonesPaused = paused; }

/**
 * Sets how long the moving platforms (cloudstones) stay frozen, shown in an alternate
 * palette. For the last 30 ticks the palette flashes, then they thaw. Zero thaws them
 * at once.
 * @param ticks Time left frozen.
 */
void setCloudstoneFreezeTimer(int ticks)
{

    if ((vs_battle_roomData.header.cloudstoneSectionLen / sizeof(MpdCloudstone)) != 0) {
        if (ticks != 0) {
            setCloudstonePalette(1);
        } else {
            setCloudstonePalette(0);
        }
        cloudstoneFreezeTimer = ticks;
    }
}

void func_8008D5FC(MpdRoomSectionA* arg0)
{
    if ((signed char)arg0->unk0.unkB == 0) {
        arg0->unk0.unkB = 1;
        if (arg0->unk0.unk8.s16 == 0) {
            arg0->unk0.unkA = 0x14;
            func_8008C070(2, arg0);
            return;
        }
        func_8008D658(arg0);
    }
}

void func_8008D658(MpdRoomSectionA* arg0)
{
    MpdTile* temp_v0;

    if (arg0->unk0.unk8.s16 == 0) {
        vs_main_playSfxDefault(0x7E, 0x3B);
        vs_main_playSfxDefault(0x7E, 0x3C);
    } else {
        vs_main_playSfxDefault(0x7E, 0x3D);
        vs_main_playSfxDefault(0x7E, 0x3E);
    }
    startRoomTask(arg0->unk0.unk6);
    arg0->unk0.unkB = 0;
    arg0->unk0.unk8.s16 = arg0->unk0.unk8.s16 == 0;
    temp_v0 = getRoomTile(arg0->unk0.unk0, arg0->unk0.unk2, arg0->unk0.unk4);
    if (temp_v0 != NULL) {
        temp_v0->shape = arg0->unk0.unk8.s16 * tileShapeBlocked;
    }
}

void func_8008D710(void)
{
    MpdTile* temp_s0;
    MpdRoomSection13* var_s3;
    int temp_s4;
    int i;

    if (vs_battle_roomData.section13 != NULL) {

        var_s3 = vs_battle_roomData.section13;
        temp_s4 =
            vs_battle_roomData.header.section13Len / sizeof *vs_battle_roomData.section13;

        for (i = 0; i < temp_s4; ++i, ++var_s3) {
            temp_s0 =
                getRoomTile((u_int)var_s3->unk0, (u_int)var_s3->unk2, (int)var_s3->unk4);
            if (getStateFlag((short)(var_s3->unk10 + 0x3C0))) {
                var_s3->unk8 = 1;
                func_80093824(var_s3->unk6);
                if (temp_s0 != NULL) {
                    temp_s0->shape = tileShapeBlocked;
                }
            } else {
                var_s3->unk8 = 0;
                if (temp_s0 != NULL) {
                    temp_s0->shape = tileShapeFull;
                }
            }
        }
    }
}

void vs_battle_parseTim(u_long* arg0, TIM_IMAGE* tim)
{
    ++arg0;
    tim->mode = *arg0;
    ++arg0;

    if (tim->mode & 8) {
        tim->crect = (RECT*)(arg0 + 1);
        tim->caddr = (u_long*)arg0 + 3;
        arg0 += *arg0 >> 2;
    } else {
        tim->crect = NULL;
        tim->caddr = NULL;
    }

    tim->prect = (RECT*)(arg0 + 1);
    tim->paddr = arg0 + 3;
}

// TODO: Add a type-safe NON_MATCHING lookup in the two following functions.
#define FIND_DOORS(data)                                                               \
    (data) = vs_battle_roomData.sectionF;                                              \
    (data) = &vs_battle_roomData.sectionF                                              \
                  ->rooms[vs_battle_roomData.sectionF->roomCount];                     \
    (data) += (*(int*)(data) * 8) + 4;                                                 \
    (data) += (*(int*)(data) * 4) + 4;                                                 \
    (data) += (*(int*)(data) * 4) + 4;                                                 \
    (data) += (*(int*)(data) * 4) + 4;                                                 \
    (data) += (*(int*)(data) * 4) + 4

int getDoorId(int door)
{
    if (vs_battle_roomData.sectionF != NULL) {
        int count;
        void* data;

        FIND_DOORS(data);
        count = ((vs_RoomDoors*)data)->count;
        data = ((vs_RoomDoors*)data)->doors;

        if ((door < count) && (door >= 0)) {
            data += door * sizeof(vs_RoomDoor);
            return ((vs_RoomDoor*)data)->id;
        }
    }

    return -1;
}

void setEnteredDoor(int door)
{
    vs_battle_doorEntered = door;

    if (vs_battle_roomData.sectionF != NULL) {
        int i;
        int count;
        void* data;

        FIND_DOORS(data);
        count = ((vs_RoomDoors*)data)->count;
        data = ((vs_RoomDoors*)data)->doors;

        for (i = 0; i < count; ++i, data += sizeof(vs_RoomDoor)) {
            if (i == door) {
                ((vs_RoomDoor*)data)->flags |= 0x10;
            }
        }
    }
}

#undef FIND_DOORS

short func_8008DA24(int arg0, int arg1)
{
    MpdRoomCollisionMapSection* collisionMap;
    int temp_fp;
    int temp_s0_2;
    int temp_s0_3;
    int temp_s7;
    int temp_v0;
    int temp_v0_2;
    int var_s0;
    int var_s1;
    int var_s3;
    int var_s5;
    int var_v0;
    int var_v0_3;
    int v;
    int temp_s6 = 0x8000;

    if (vs_battle_roomData.collisionMapSection != NULL) {
        temp_s7 = arg0;
        temp_s7 = temp_s7 & 0x1F;
        arg0 >>= 5;
        temp_fp = arg1 & 0x1F;
        arg1 >>= 5;
        collisionMap = vs_battle_roomData.collisionMapSection;

        if (((arg0 >> 2) >= (u_int)collisionMap->width)
            || ((arg1 >> 2) >= (u_int)collisionMap->height)) {
            return -0x8000;
        }

        temp_s6 = func_80099514(arg0, arg1, 0);
        var_s5 = (collisionMap->unk4 - ((temp_s6 & 0x7F) * 2)) * 8;

        var_s3 = temp_s7 < 0x10 ? arg0 - 1 : arg0 + 1;
        var_s1 = arg1 - 1;

        if (temp_fp >= 0x10) {
            var_s1 = arg1 + 1;
        }

        if ((var_s3 >> 2) < (u_int)collisionMap->width) {
            var_s3 =
                (collisionMap->unk4 - ((func_80099514(var_s3, arg1, 0) & 0x7F) * 2)) * 8;
            var_v0 = var_s3 - var_s5;
            if (ABS(var_v0) >= 0x40) {
                var_s3 = var_s5;
            }
        } else {
            var_s3 = var_s5;
        }

        if ((var_s1 >> 2) < (u_int)collisionMap->height) {
            var_s1 =
                (collisionMap->unk4 - ((func_80099514(arg0, var_s1, 0) & 0x7F) * 2)) * 8;
            var_v0 = var_s1 - var_s5;
            if (ABS(var_v0) >= 0x40) {
                var_s1 = var_s5;
            }
        } else {
            var_s1 = var_s5;
        }

        var_s0 = temp_s7 - 0x10;
        v = ABS(var_s0);
        var_v0_3 = temp_fp - 0x10;

        temp_s0_2 = v | (ABS(var_v0_3) << 0x10);
        temp_s0_3 = NormalClip(0, 0x20, temp_s0_2);
        temp_v0 = NormalClip(0, temp_s0_2, 0x200000);

        temp_v0_2 = 0x400 - temp_v0;
        temp_v0_2 -= temp_s0_3;

        if (temp_v0_2 >= 0) {
            temp_v0_2 = (var_s1 * temp_s0_3) + (var_s3 * temp_v0) + (var_s5 * temp_v0_2);
            var_s5 = temp_v0_2 / 1024;
        }
        temp_s6 = (var_s5 & 0x7FFF) | ((temp_s6 & 0x80) << 8);
    }
    return temp_s6;
}

short getTerrainHeight(int x, int z)
{
    MpdRoomCollisionMapSection* collisionMap = vs_battle_roomData.collisionMapSection;
    int var_a2 = 0x8000;

    if ((collisionMap != NULL) && ((u_int)(x >> 7) < collisionMap->width)
        && ((u_int)(z >> 7) < collisionMap->height)) {
        var_a2 = func_80099514(x >> 5, z >> 5, 0);
        var_a2 = (((collisionMap->unk4 - ((var_a2 & 0x7F) * 2)) * 8) & 0x7FFF)
               | ((var_a2 & 0x80) << 8);
    }
    return var_a2;
}

short func_8008DD0C(int arg0, int arg1)
{
    int temp_v1;
    MpdRoomCollisionMapSection* collisionMap = vs_battle_roomData.collisionMapSection;
    int var_a2 = 0;
    int new_var = 8;

    if ((vs_battle_roomData.collisionMapSection != NULL)
        && ((arg0 >> 7) < (u_int)collisionMap->width)
        && ((arg1 >> 7) < (u_int)collisionMap->height)) {
        var_a2 = func_80099514(arg0 >> 5, arg1 >> 5, 1);
        temp_v1 = (collisionMap->unk4 - ((var_a2 & 0x7F) * 2)) * new_var;
        if (temp_v1 > 0) {
            var_a2 = 0xF810;
        } else {
            var_a2 = (temp_v1 & 0x7FFF) | ((var_a2 & 0x80) << new_var);
        }
    }
    return var_a2;
}

int func_8008DDA8(int arg0, int arg1)
{
    int sp10 = 0x80008000;
    short* new_var = (short*)&sp10;

    MpdRoomCollisionMapSection* collisionMap = vs_battle_roomData.collisionMapSection;

    if ((collisionMap != NULL) && ((u_int)(arg0 >> 7) < collisionMap->width)) {
        if ((u_int)(arg1 >> 7) < collisionMap->height) {
            int temp_v1;
            int temp_a3 = func_80099514(arg0 >> 5, arg1 >> 5, 0);
            temp_a3 = (((collisionMap->unk4 - ((temp_a3 & 0x7F) * 2)) * 8) & 0x7FFF)
                    | ((temp_a3 & 0x80) << 8);
            new_var[0] = temp_a3;
            temp_a3 = func_80099514(arg0 >> 5, arg1 >> 5, 1);
            temp_v1 = collisionMap->unk4 - (temp_a3 & 0x7F) * 2;
            temp_v1 *= 8;
            if (temp_v1 > 0) {
                temp_a3 = 0xF810;
            } else {
                temp_v1 &= 0x7FFF;
                temp_a3 = temp_v1 | ((temp_a3 & 0x80) << 8);
            }
            new_var[1] = temp_a3;
        }
    }
    return sp10;
}

void func_8008DEAC(MpdRoomSection9* arg0, int arg1)
{
    if (arg0 == NULL) {
        MpdRoomSection9* var_a2 = vs_battle_roomData.section9;
        if (var_a2 != NULL) {
            int i;
            int temp_a3 = vs_battle_roomData.header.section9Len / 12;
            for (i = 0; i < temp_a3; ++i) {
                var_a2->unkA = arg1;
                ++var_a2;
            }
        }
    } else {
        arg0->unkA = arg1;
    }
}

void func_8008DF14(void)
{
    MpdRoomSection9* var_s3;
    int count;
    int j;
    int var_s2;
    int i;

    if (vs_battle_roomData.section9 != NULL) {
        var_s3 = vs_battle_roomData.section9;
        var_s2 = 1;
        count =
            vs_battle_roomData.header.section9Len / sizeof *vs_battle_roomData.section9;

        for (i = 0; i < count; ++i, ++var_s3) {
            if ((vs_main_stateFlags.mapFlags[0] == 0)
                && (vs_main_stateFlags.zoneFlags[0] == 0) && (var_s3->unkA != 0)) {
                for (j = 0; j < (vs_gametime_vblanksPerFrame * 2); ++j) {
                    if ((signed char)var_s3->unkB >= 0) {
                        ++var_s3->unkB;
                    }
                }
            } else {
                for (j = 0; j < vs_gametime_vblanksPerFrame; ++j) {
                    if (var_s3->unkB != 0) {
                        --var_s3->unkB;
                    }
                }
            }

            if ((var_s3->unkB != 0) && (var_s3->unk6 < 0x10)) {
                if (var_s2 != 0) {
                    vs_main_memcpy(&D_800E8548.object.matrix, &VS_SCRATCH->viewMatrix,
                        sizeof D_800E8548.object.matrix);
                    D_800F1D6C += vs_gametime_vblanksPerFrame;
                    if (D_800F1D6C >= 8) {
                        D_800F1D6C -= 8;
                        var_s2 = (D_800F1CDC >> 3) % 5;
                        D_800E85BC.x = (var_s2 * 8) + 0x48;
                        D_800E85C4.x = (var_s2 * 4) + 4;
                        MoveImage(&D_800E85BC, 0x40, 0x180);
                        MoveImage(&D_800E85C4, 0, 0x140);
                    }
                    var_s2 = 0;
                }
                j = getTerrainHeight(var_s3->unk0 << 7, var_s3->unk2 << 7) << 0x11;
                func_8008E19C(
                    var_s3->unk0 << 7, var_s3->unk2 << 7, j >> 0x11, var_s3->unkB);
            }
        }
    }
}

void func_8008E19C(int arg0, int arg1, short arg2, u_int arg3)
{
    MpdQuad* quad;
    CVECTOR* color;
    int i;

    quad = &D_800E8548.quad;
    quad->x0 = arg0 + 0x80;
    quad->z0 = arg1 + 0x80;
    quad->y0 = arg2;

    color = quad->color;
    for (i = 0; i < 3; ++i, ++color) {
        color->r = arg3;
        color->g = arg3;
        color->b = arg3;
    }

    // The fourth vertex color is not contiguous with the first three, 12 bytes past them.
    color += 3;
    color->r = arg3;
    color->g = arg3;
    color->b = arg3;
    func_8009723C(&D_800E8548, firstPersonRendering);
}

/**
 * Starts or stops a cloudstone.
 * @param index Index of the cloudstone in the room data.
 * @param moving 1 = moving, 0 = stopped.
 */
void setCloudstoneMoving(int index, int moving)
{
    int* temp_v0;
    MpdCloudstone* temp_s0 = vs_battle_roomData.cloudstoneSection;

    if (temp_s0 != NULL) {
        temp_s0 = &vs_battle_roomData.cloudstoneSection[index];
        temp_s0->stopped = moving - 1;
        temp_v0 = func_8009195C(temp_s0->geometryId);
        if (temp_v0 != NULL) {
            if (!temp_s0->stopped) {
                *temp_v0 &= ~0x100;
            } else {
                *temp_v0 |= 0x100;
            }
        }
    }
}

void* func_8008E2D4(int arg0)
{
    MpdCloudstone* temp_v1 = vs_battle_roomData.cloudstoneSection;

    if (vs_battle_roomData.cloudstoneSection != NULL) {
        temp_v1 = &vs_battle_roomData.cloudstoneSection[arg0];
        return ((char*)temp_v1) + 8 + temp_v1->toWaypoint * 16;
    }
    return NULL;
}

int func_8008E320(int arg0)
{
    MpdCloudstone* temp_v1 = vs_battle_roomData.cloudstoneSection;
    if (vs_battle_roomData.cloudstoneSection != NULL) {
        temp_v1 = &vs_battle_roomData.cloudstoneSection[arg0];
        if (temp_v1->docked == 1) {
            return temp_v1->timer;
        }
    }
    return -1;
}

MpdRoomSection13* func_8008E370(int* arg0)
{
    if (vs_battle_roomData.section13 != NULL) {
        *arg0 =
            vs_battle_roomData.header.section13Len / sizeof *vs_battle_roomData.section13;
        return vs_battle_roomData.section13;
    }
    *arg0 = 0;
    return NULL;
}

MpdRoomSectionA* func_8008E3B8(int* arg0)
{
    if (vs_battle_roomData.sectionA != 0) {
        *arg0 =
            vs_battle_roomData.header.sectionALen / sizeof *vs_battle_roomData.sectionA;
        return vs_battle_roomData.sectionA;
    }
    *arg0 = 0;
    return 0;
}

MpdRoomSection9* func_8008E400(int* arg0)
{
    if ((vs_main_stateFlags.mapFlags[0] != 0) || (vs_main_stateFlags.zoneFlags[0] != 0)) {
        *arg0 = 0;
        return NULL;
    }
    if (vs_battle_roomData.section9 != NULL) {
        *arg0 = vs_battle_roomData.header.section9Len / 12;
        return vs_battle_roomData.section9;
    }
    *arg0 = 0;
    return NULL;
}

int roomHasNoSoundBank(void) { return (u_int)vs_battle_roomData.section14 < 1; }

void func_8008E480(int arg0)
{
    func_800938AC(arg0);
    func_800918E8(arg0);
}

short func_8008E4AC(void) { return vs_battle_roomData.sectionB->unk56; }

static int getRoomTrapLevel(void) { return vs_battle_roomData.sectionB->trapLevel; }

void setCloudstonePalette(int alternate)
{
    static u_short const D_80068BFC[0x10] = { 0x10, 1, 0x865, 0xC66, 0x869, 0xCA9, 0x88D,
        0x10AD, 0xCB1, 0x14D1, 0xCD5, 0x14F5, 0xCF9, 0x113A, 0x199B, 0x21FC };

    MpdCloudstone* var_s0;
    int temp_s2;
    int i;

    if (cloudstonesAltPalette != alternate) {
        if (alternate != 0) {
            vs_main_loadClut(D_80068BFC, 2, 0x30, 0x10);
        } else {
            vs_main_loadClut(D_800F1BA8 + 0x230, 2, 0x30, 0x10);
        }

        var_s0 = vs_battle_roomData.cloudstoneSection;
        temp_s2 = vs_battle_roomData.header.cloudstoneSectionLen / sizeof(MpdCloudstone);

        for (i = 0; i < temp_s2; ++i) {
            if (var_s0->unk0_12) {
                func_80093914(var_s0->geometryId);
            }
            ++var_s0;
        }
        if (vs_battle_roomData.sectionB != NULL) {
            if (vs_battle_roomData.sectionB->unk2C >= 0) {
                toggleRoomTaskPaused(vs_battle_roomData.sectionB->unk2C);
            }
        }
        cloudstonesAltPalette = !cloudstonesAltPalette;
    }
}

int vs_battle_getMapCompletion(void)
{
    int i;
    int j;
    int value;

    if (vs_main_mapStatus.roomFlags[1] & 0x800000) {
        vs_main_mapStatus.roomFlags[1] |= 0x400000;
    }
    value = 0;
    for (i = 0; i < 16; ++i) {
        for (j = 0; j < 32; ++j) {
            int v = 1;
            if (vs_main_mapStatus.roomFlags[i] & vs_battle_mapCompletionFlags[i]
                & (v << j)) {
                ++value;
            }
        }
    }
    return (value * 100) / 361;
}

void loadMpdLootSection(void* data)
{
    if (vs_battle_roomData.section13 != NULL) {
        vs_main_memcpy(&vs_battle_roomData.section13->unk14, data,
            sizeof vs_battle_roomData.section13->unk14);
    }
}

static inline char get_D_800E84AC(int arg0, int arg1) { return D_800E84AC[arg0][arg1]; }

void func_8008E6DC(int arg0)
{
    int mapId;
    int zoneId;
    int i;
    vs_Room* room;

    room = vs_battle_roomData.sectionF->rooms;
    zoneId = room->zoneId;
    mapId = room->mapId;

    for (i = D_800E849C[arg0]; i < D_800E849C[arg0 + 1]; ++i) {
        if (((get_D_800E84AC(i, 0) == zoneId) && (get_D_800E84AC(i, 1) == mapId))
            || ((get_D_800E84AC(i, 2) == zoneId) && (get_D_800E84AC(i, 3) == mapId))) {
            vs_main_stateFlags.unk186[i] = 1;
            return;
        }
    }
}

int func_8008E7BC(int arg0, int arg1, u_int arg2)
{
    int i;
    for (i = D_800E849C[arg2]; i < D_800E849C[arg2 + 1]; ++i) {
        if (((get_D_800E84AC(i, 0) == arg0) && (get_D_800E84AC(i, 1) == arg1))
            || ((get_D_800E84AC(i, 2) == arg0) && (get_D_800E84AC(i, 3) == arg1))) {
            return vs_main_stateFlags.unk186[i];
        }
    }
    return 0;
}

void func_8008E88C(void)
{
    backgroundImageCdSlot = NULL;
    backgroundLayoutCdSlot = NULL;
    backgroundLayout = NULL;
    backgroundImageBuffer = NULL;
    D_800F1DD4 = NULL;
    backgroundVisible = 0;
    particleEffectSound = -2;
    D_800F1DCA = 0;
    particleEffectDrift = 1;
    func_8008E938();
}

void func_8008E8F8(void)
{
    if (D_800F1DD4 != NULL) {
        vs_main_freeHeap(D_800F1DD4);
    }
    D_800F1DD4 = vs_main_allocHeap(0x800);
}

void func_8008E938(void)
{
    MpdRoomSectionB* temp_s0;
    int i;

    backgroundOffsetX = 0;
    backgroundOffsetY = 0;
    backgroundParallaxX = 0x1000;
    backgroundParallaxY = 0x1000;

    if (vs_battle_roomData.sectionB != NULL) {

        temp_s0 = vs_battle_roomData.sectionB;

        for (i = 1; i < 5; ++i) {
            if (temp_s0->unk0[0] != temp_s0->unk0[i]) {
                break;
            }
        }
        if ((i == 5) && (temp_s0->unk0[0] & 0xFFFFFF)) {
            D_800F1DC6 = 1;
        } else {
            D_800F1DC6 = 0;
            func_8008EB30(temp_s0->unk0);
        }
        if ((temp_s0->unk48[0].s32 == 0) && (temp_s0->unk48[1].s32 == 0)) {
            MpdRoomCollisionMapSection* collisionMap =
                vs_battle_roomData.collisionMapSection;
            if (collisionMap != NULL) {
                temp_s0->unk48[1].s16[0] = collisionMap->width * 4;
                temp_s0->unk48[1].s16[1] = collisionMap->height * 4;
            } else {
                temp_s0->unk48[1].s16[0] = 0x20;
                temp_s0->unk48[1].s16[1] = 0x20;
            }
        }
        temp_s0->unk48[0].s16[0] *= 128;
        temp_s0->unk48[0].s16[1] *= 128;
        temp_s0->unk48[1].s16[0] *= 128;
        temp_s0->unk48[1].s16[1] *= 128;
        temp_s0->unk48[1].s16[0] -= temp_s0->unk48[0].s16[0];
        temp_s0->unk48[1].s16[1] -= temp_s0->unk48[0].s16[1];
    }
}

int func_8008EA90(int arg0)
{
    MpdRoomSectionB* new_var2 = vs_battle_roomData.sectionB;

    if (new_var2 != 0) {
        MpdRoomSectionB* new_var4 = new_var2;
        new_var2 = vs_battle_roomData.sectionB;
        if ((arg0 == 0) || (new_var4->unk34 != 1)) {
            setParticleEffect(new_var4->unk34);
        } else {
            setParticleEffect(0);
        }
        return 1;
    }
    return 0;
}

void setBackgroundParallax(int arg0, int arg1)
{
    backgroundParallaxX = arg0;
    backgroundParallaxY = arg1;
}

void setBackgroundVisible(int arg0) { backgroundVisible = arg0; }

void func_8008EB04(int* arg0, int* arg1)
{
    *arg0 = D_800F1DCA;
    *arg1 = D_800F1DC4;
}

int* func_8008EB24(void) { return D_800F1D78; }

void func_8008EB30(int* arg0)
{
    int i;
    int* var_a0;

    vs_main_memcpy(D_800F1D78, arg0, sizeof D_800F1D78);

    var_a0 = (int*)&skybox;

    var_a0 += 2;
    var_a0[0] = (*arg0++ & 0xFFFFFF) | 0x30000000;
    ++var_a0;

    for (i = 0; i < 8; ++i) {
        var_a0 += 2;
        var_a0[0] = (*arg0 & 0xFFFFFF) | 0x30000000;
        ++var_a0;
    }

    ++arg0;

    for (i = 0; i < 16; ++i) {
        var_a0 += 2;
        var_a0[0] = (*arg0 & 0xFFFFFF) | 0x30000000;
        ++var_a0;
    }

    ++arg0;

    for (i = 0; i < 8; ++i) {
        var_a0 += 2;
        var_a0[0] = (*arg0 & 0xFFFFFF) | 0x30000000;
        ++var_a0;
    }

    var_a0[2] = (arg0[1] & 0xFFFFFF) | 0x30000000;
}

void func_8008EC48(VECTOR* arg0)
{
    VECTOR position;
    MATRIX matrix;
    VECTOR* angles;
    POLY_FT4* prim;
    int red;
    int green;
    int blue;

    if ((backgroundVisible != 0) && (backgroundLayout != NULL)) {
        if (((backgroundLayout->width - 1) < 31u)
            && ((backgroundLayout->height - 1) < 31u)) {
            int x = (VS_SCRATCH->camera.angles.vy * backgroundParallaxX) / ONE
                  - backgroundOffsetX;
            int y = (VS_SCRATCH->camera.angles.vx * backgroundParallaxY) / ONE;
            y = backgroundOffsetY - y;
            renderBackground(backgroundLayout, x, y, backgroundTexturePage);
        }
    } else if (D_800F1DC6 != 0) {
        prim = VS_SCRATCH->nextPrim;
        setPolyFT4(prim);
        setXY4(prim, 0, 0, 320, 0, 0, 240, 320, 240);
        setUV4(prim, 248, 248, 249, 248, 248, 249, 249, 249);
        if (D_800F1BB0.unk6 != 0) {
            red = 128 + D_800F1BB0.unk0 * 4;
            green = 128 + D_800F1BB0.unk1 * 4;
            blue = 128 + D_800F1BB0.unk2 * 4;
            red = clamp(red, 0, 255);
            green = clamp(green, 0, 255);
            blue = clamp(blue, 0, 255);
            setRGB0(prim, red, green, blue);
        } else {
            setRGB0(prim, 128, 128, 128);
        }
        setTPage(prim, 0, 0, 64, 256);
        setClut(prim, 784, 226);
        AddPrim(VS_SCRATCH->depthOt + 0x7FF, prim++);
        VS_SCRATCH->nextPrim = prim;
    } else {
        angles = arg0;
        if (angles == NULL) {
            if (vs_battle_roomData.sectionB != NULL) {
                angles = &vs_battle_roomData.sectionB->unk14;
            } else {
                angles = D_800F1CE0;
            }
        }
        setVector(&position, VS_SCRATCH->camera.position.vx / ONE,
            VS_SCRATCH->camera.position.vy / ONE, VS_SCRATCH->camera.position.vz / ONE);
        applyVector(&position, VS_SCRATCH->camera.farClip, VS_SCRATCH->camera.farClip,
            VS_SCRATCH->camera.farClip, *=);
        applyVector(&position, ONE, ONE, ONE, /=);
        SetRotMatrix(&VS_SCRATCH->viewMatrix);
        SetTransMatrix(&VS_SCRATCH->viewMatrix);
        if (VS_SCRATCH->camera.farClip != ONE) {
            func_80098648(&position, angles, &matrix);
        } else {
            func_800985AC(&position, angles, &matrix);
        }
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        renderSkybox(&skybox);
    }
}

int loadBackground(int texturePage)
{
    u_short* temp_s0;
    int new_var;
    vs_CdFile* temp_s2;
    vs_CdFile* temp_s3;
    int var_a0;
    int var_s0;

    temp_s0 = vs_battle_roomData.section10;
    backgroundTexturePage = texturePage;
    if (temp_s0 != 0) {
        backgroundTexturePageCount = *temp_s0;
        if (func_8007DFF0(backgroundTexturePage, backgroundTexturePageCount, 5) != 0) {
            new_var = 0x800;
            temp_s2 = (vs_CdFile*)(temp_s0 + 0x20);
            temp_s3 = (vs_CdFile*)(temp_s0 + 0x42);
            var_a0 = temp_s2->size;
            var_s0 = temp_s3->size;
            if ((var_a0 & 0x7FF) != 0) {
                var_a0 = (var_a0 + new_var) - (var_a0 & 0x7FF);
            }
            if ((var_s0 & 0x7FF) != 0) {
                var_s0 = (var_s0 + new_var) - (var_s0 & 0x7FF);
            }
            backgroundImageBuffer = vs_main_allocHeapR(var_a0);
            backgroundLayout = vs_main_allocHeapR(var_s0);
            if ((backgroundImageBuffer == 0) || (backgroundLayout == 0)) {
                return 0;
            }
            backgroundImageCdSlot = vs_main_allocateCdQueueSlot(temp_s2);
            backgroundLayoutCdSlot = vs_main_allocateCdQueueSlot(temp_s3);
            vs_main_cdEnqueue(backgroundImageCdSlot, backgroundImageBuffer);
            vs_main_cdEnqueue(backgroundLayoutCdSlot, backgroundLayout);
            return 1;
        }
    }
    backgroundImageCdSlot = 0;
    backgroundLayoutCdSlot = 0;
    return 0;
}

int pollBackgroundLoad(void)
{
    if ((backgroundImageCdSlot != NULL) && (backgroundImageCdSlot->state == 4)) {
        TIM_IMAGE tim;

        *backgroundImageBuffer = 0x10;
        vs_battle_parseTim(backgroundImageBuffer, &tim);
        if (tim.paddr != NULL) {
            tim.prect->x = (tim.prect->x & 0x3F) + ((backgroundTexturePage & 0xF) << 6);
            tim.prect->y = (char)tim.prect->y + ((backgroundTexturePage & 0x10) * 0x10);
            LoadImage(tim.prect, (u_long*)tim.paddr);
        }
        if (tim.caddr != NULL) {
            vs_main_loadClut((void*)tim.caddr, 0xE, 0, 0x100);
        }
        vs_main_freeCdQueueSlot(backgroundImageCdSlot);
        backgroundImageCdSlot = NULL;
        return 0;
    }

    if ((backgroundLayoutCdSlot != NULL) && (backgroundLayoutCdSlot->state == 4)) {
        vs_main_freeHeapR(backgroundImageBuffer);
        backgroundImageBuffer = NULL;
        vs_main_freeCdQueueSlot(backgroundLayoutCdSlot);
        backgroundLayoutCdSlot = NULL;
        return 1;
    }
    return 0;
}

int unloadBackground(void)
{
    backgroundVisible = 0;
    if (backgroundLayout != NULL) {
        backgroundVisible = 0;
        func_8007E0A8(backgroundTexturePage, backgroundTexturePageCount, 5);
        vs_main_freeHeapR(backgroundLayout);
        backgroundLayout = NULL;
        return 1;
    }
    return 0;
}

void func_8008F29C(int arg0, int arg1)
{
    int i;
    D_800F1DD4_t* var_s1 = D_800F1DD4;
    D_800F1DCA = arg1;
    D_800F1DC2 = arg0;
    D_800F1DC0 = arg0;

    for (i = 0; i < arg0; ++i) {
        func_80090A1C(var_s1);
        ++var_s1;
    }
}

void func_8008F30C(int arg0, int arg1)
{
    D_800F1DD4_t* var_s1;
    int i;

    var_s1 = D_800F1DD4;
    D_800F1DC7 = 0;
    D_800F1DCA = arg1;
    D_800F1DC2 = arg0;
    D_800F1DC0 = arg0;

    for (i = 0; i < arg0; ++i, ++var_s1) {
        var_s1->unkF = rand() & 0x7F;
        var_s1->position.vx = rand() % 320;
        var_s1->position.vy = rand() % 240;
        var_s1->position.vz = rand() % 256;
        var_s1->unk8 = -1;
        var_s1->unkA = -1;
    }
}

void func_8008F440(void)
{
    SVECTOR vertices[10];
    long projection;
    long flags;
    LINE_G2* line;
    POLY_FT4* splash;
    int depth;
    D_800F1DD4_t* particle;
    int i;
    int j;
    MpdTile* cell;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    particle = D_800F1DD4;
    for (i = 0; i < D_800F1DC0; ++i, ++particle) {
        if (particle->unkC == 0) {
            if (D_800F1BA4 == 0) {
                for (j = 0; j < (vs_gametime_vblanksPerFrame >> 1); ++j) {
                    particle->position.vy += D_800F1D98[1] << particle->unkE;
                    if (particle->unkE == 0) {
                        particle->position.vx += D_800F1D98[0];
                        particle->position.vz += D_800F1D98[2];
                    }
                }
            }
            particle->unkE = 2;
            line = VS_SCRATCH->nextPrim;
            depth =
                RotTransPers(&particle->position, (long*)&line->x0, &projection, &flags);
            if ((line->x0 >= -639) && (line->x0 < 960) && (depth < 2048)) {
                if ((line->y0 > 0) && (line->y0 < 240) && (line->x0 > 0)
                    && (line->x0 < 320) && (depth > 4)) {
                    setVector(&vertices[0], particle->position.vx - D_800F1D98[0],
                        particle->position.vy - D_800F1D98[1],
                        particle->position.vz - D_800F1D98[2]);
                    RotTransPers(&vertices[0], (long*)&line->x1, &projection, &flags);
                    setLineG2(line);
                    setSemiTrans(line, 1);
                    setRGB0(line, 96, 96, 128);
                    setRGB1(line, 32, 32, 100);
                    AddPrim(VS_SCRATCH->depthOt + depth, line++);
                    VS_SCRATCH->nextPrim = line;
                    insertTPage(depth, getTPage(0, 3, 0, 0));
                    particle->unkE = 0;
                }
            } else {
                func_80090A1C(particle);
            }
            if (particle->position.vy > 0) {
                if ((particle->unkE == 0) && (i & 1)) {
                    cell = getRoomTile(
                        particle->position.vx / 128, particle->position.vz / 128, 0);
                    if ((cell != NULL) && (cell->unk0_0 != 31)) {
                        particle->unkC = 1;
                        projection = (getTerrainHeight(
                                          particle->position.vx, particle->position.vz)
                                         << 17)
                                  >> 17;
                        particle->position.vy = projection;
                    } else {
                        func_80090A1C(particle);
                    }
                } else {
                    func_80090A1C(particle);
                }
            }
        } else {
            setVector(&vertices[0], particle->position.vx - 24, particle->position.vy,
                particle->position.vz - 24);
            setVector(&vertices[1], particle->position.vx + 24, particle->position.vy,
                particle->position.vz - 24);
            setVector(&vertices[2], particle->position.vx - 24, particle->position.vy,
                particle->position.vz + 24);
            setVector(&vertices[3], particle->position.vx + 24, particle->position.vy,
                particle->position.vz + 24);
            splash = VS_SCRATCH->nextPrim;
            depth = RotTransPers4(&vertices[0], &vertices[1], &vertices[2], &vertices[3],
                (long*)&splash->x0, (long*)&splash->x1, (long*)&splash->x2,
                (long*)&splash->x3, &projection, &flags);
            depth -= 64;
            if ((depth > 0) && (depth < 2048)) {
                setPolyFT4(splash);
                setSemiTrans(splash, 1);
                setUV4(splash, (particle->unkD >> 1) * 16, 192,
                    (particle->unkD >> 1) * 16 + 16, 192, (particle->unkD >> 1) * 16, 208,
                    (particle->unkD >> 1) * 16 + 16, 208);
                setRGB0(splash, 128, 128, 128);
                setTPage(splash, 0, 3, 64, 256);
                setClut(splash, 1008, 226);
                AddPrim(VS_SCRATCH->depthOt + depth, splash++);
                VS_SCRATCH->nextPrim = splash;
                if (D_800F1BA4 == 0) {
                    particle->unkD += vs_gametime_vblanksPerFrame >> 1;
                }
                if (particle->unkD >= 8) {
                    func_80090A1C(particle);
                }
            } else {
                func_80090A1C(particle);
            }
        }
    }
}

void func_8008F9A4(int arg0, int arg1)
{
    int i;
    D_800F1DD4_t* var_s1 = D_800F1DD4;
    D_800F1DCA = arg1;
    D_800F1DC2 = arg0;
    D_800F1DC0 = arg0;

    for (i = 0; i < arg0; ++i) {
        func_8008FA14(var_s1);
        ++var_s1;
    }
}

void func_8008FA14(D_800F1DD4_t* arg0)
{
    MpdRoomSectionB* temp_s0 = vs_battle_roomData.sectionB;

    arg0->position.vx = temp_s0->unk48[0].s16[0] + (rand() % temp_s0->unk48[1].s16[0]);
    arg0->position.vz = temp_s0->unk48[0].s16[1] + (rand() % temp_s0->unk48[1].s16[1]);
    arg0->position.vy = (rand() % 512) + 0x200;
    arg0->unkC = 0;
    arg0->unkF = (rand() & 0xF) + 8;
}

void func_8008FAC8(void)
{
    long dx;
    long dy;
    POLY_G4* prim;
    int depth;
    D_800F1DD4_t* particle;
    int i;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    particle = D_800F1DD4;
    for (i = 0; i < D_800F1DC0; ++i, ++particle) {
        if (particle->unkC != 0) {
            continue;
        }
        if (D_800F1BA4 == 0) {
            particle->position.vy -= particle->unkF * vs_gametime_vblanksPerFrame;
            if (particle->position.vy < -1024) {
                func_8008FA14(particle);
            }
        }
        prim = VS_SCRATCH->nextPrim;
        depth = RotTransPers(&particle->position, (long*)&prim->x1, &dx, &dy);
        if ((prim->y1 <= 0) || (prim->y1 >= 240) || (prim->x1 <= 0) || (prim->x1 >= 320)
            || (depth <= 64) || (depth >= 2048)) {
            continue;
        }
        particle->position.vy += 192;
        depth = RotTransPers(&particle->position, (long*)&prim->x2, &dx, &dy);
        particle->position.vy -= 192;
        dx = (prim->x2 - prim->x1) / 32;
        dy = (prim->y2 - prim->y1) / 32;
        prim->x0 = prim->x1 + dx + dy;
        prim->y0 = prim->y1 + dy - dx;
        prim->x3 = prim->x1 + dx - dy;
        prim->y3 = dx + (prim->y1 + dy);
        setPolyG4(prim);
        setSemiTrans(prim, 1);
        setRGB1(prim, 192, 64, 64);
        setRGB0(prim, 32, 8, 32);
        setRGB3(prim, 32, 8, 32);
        setRGB2(prim, 0, 0, 0);
        AddPrim(VS_SCRATCH->depthOt + depth, prim++);
        VS_SCRATCH->nextPrim = prim;
        insertTPage(depth, getTPage(0, 1, 0, 0));
    }
}

void func_8008FDC4(void)
{
    UNUSED SVECTOR unused[6];
    long projection;
    long flags;
    TILE* prim;
    int depth;
    D_800F1DD4_t* particle;
    short x;
    short y;
    int i;
    int j;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    particle = D_800F1DD4;
    for (i = 0; i < D_800F1DC0; ++i, ++particle) {
        if (particle->unkC == 0) {
            if (D_800F1BA4 == 0) {
                for (j = 0; j < (vs_gametime_vblanksPerFrame >> 1); ++j) {
                    if (particle->unkE != 0) {
                        particle->position.vy += D_800F1D98[1] << particle->unkE;
                    } else {
                        particle->unkF += (rand() & 15) - 7;
                        particle->unkF &= 127;
                        if (particle->unkD != 0) {
                            particle->position.vx +=
                                (D_800F1D98[0] >> 3) + (rsin(particle->unkF << 5) >> 9);
                            particle->position.vz +=
                                (D_800F1D98[2] >> 3) - (rcos(particle->unkF << 5) >> 9);
                            particle->position.vy -= rsin(particle->unkD << 6) >> 9;
                            ++particle->unkD;
                            if (particle->unkD > 32) {
                                particle->unkD = 0;
                            }
                        } else {
                            particle->position.vx +=
                                (D_800F1D98[0] >> 3) + (rsin(particle->unkF << 5) >> 10);
                            particle->position.vz +=
                                (D_800F1D98[2] >> 3) - (rcos(particle->unkF << 5) >> 10);
                            if ((rand() & 127) == 0) {
                                particle->unkD = 1;
                            }
                        }
                        particle->position.vy += D_800F1D98[1] >> 3;
                    }
                }
            }
            particle->unkE = 2;
            prim = VS_SCRATCH->nextPrim;
            depth =
                RotTransPers(&particle->position, (long*)&prim->x0, &projection, &flags);
            if ((prim->x0 >= -639) && (prim->x0 < 960) && (depth < 2048)) {
                if (depth > 4) {
                    x = prim->x0;
                    y = prim->y0;
                    if ((y > 0) && (y < 240) && (x > 0) && (x < 320)) {
                        setTile(prim);
                        setSemiTrans(prim, 1);
                        if (i & 1) {
                            setWH(prim, 2, 2);
                        } else {
                            setWH(prim, 1, 1);
                        }
                        setRGB0(prim, 255, 255, 255);
                        AddPrim(VS_SCRATCH->depthOt + depth, prim++);
                        particle->unkE = 0;
                    }
                    projection = x + (rsin(i << 5) >> 6);
                    flags = y - (rcos(i << 5) >> 6);
                    if ((flags > 0) && (flags < 240) && (projection > 0)
                        && (projection < 320) && (depth > 4)) {
                        setTile(prim);
                        setXY0(prim, projection, flags);
                        setSemiTrans(prim, 1);
                        if ((i & 1) == 0) {
                            setWH(prim, 2, 2);
                        } else {
                            setWH(prim, 1, 1);
                        }
                        setRGB0(prim, 255, 255, 255);
                        AddPrim(VS_SCRATCH->depthOt + depth, prim++);
                        particle->unkE = 0;
                    }
                    if (particle->unkE == 0) {
                        VS_SCRATCH->nextPrim = prim;
                        insertTPage(depth, getTPage(0, 3, 64, 256));
                    }
                }
            } else {
                func_80090A1C(particle);
            }
            if (particle->position.vy > 0) {
                if ((particle->unkE == 0) && (i & 1)) {
                    particle->unkC = 1;
                    particle->unkD = 0;
                    projection =
                        (getTerrainHeight(particle->position.vx, particle->position.vz)
                            << 17)
                        >> 17;
                    particle->position.vy = projection;
                } else {
                    func_80090A1C(particle);
                }
            }
        } else {
            prim = VS_SCRATCH->nextPrim;
            depth =
                RotTransPers(&particle->position, (long*)&prim->x0, &projection, &flags);
            if ((prim->y0 > 0) && (prim->y0 < 240) && (prim->x0 > 0) && (prim->x0 < 320)
                && (depth > 4)) {
                setTile(prim);
                setSemiTrans(prim, 1);
                setWH(prim, 2, 2);
                setRGB0(prim, 128 - (particle->unkD << 4), 128 - (particle->unkD << 4),
                    128 - (particle->unkD << 4));
                AddPrim(VS_SCRATCH->depthOt + depth, prim++);
                VS_SCRATCH->nextPrim = prim;
                insertTPage(depth, getTPage(0, 3, 0, 0));
                if (D_800F1BA4 == 0) {
                    particle->unkD += vs_gametime_vblanksPerFrame >> 1;
                }
                if (particle->unkD >= 8) {
                    func_80090A1C(particle);
                }
            } else {
                func_80090A1C(particle);
            }
        }
    }
}

void func_80090434(void)
{
    UNUSED SVECTOR unused[4];
    VECTOR origin;
    VECTOR velocity;
    long flags;
    void* cursor;
    TILE* prim;
    D_800F1DD4_t* particle;
    int x;
    int y;
    int color;
    int brightness;
    int fade;
    int j;

    SetRotMatrix(&VS_SCRATCH->viewMatrix);
    SetTransMatrix(&VS_SCRATCH->viewMatrix);
    RotTrans((SVECTOR*)D_800F1CE0, &origin, &flags);
    RotTrans((SVECTOR*)D_800F1D98, &velocity, &flags);
    cursor = VS_SCRATCH->nextPrim;
    setVector(&origin, (velocity.vx - origin.vx) >> 3, (velocity.vy - origin.vy) >> 3,
        (velocity.vz - origin.vz) >> 3);
    if (D_800F1BA4 == 0) {
        if (D_800F1DC7 != 0) {
            D_800F1DC7 -= 8;
        }
    } else if (D_800F1DC7 < 96) {
        D_800F1DC7 += 8;
    }
    particle = D_800F1DD4;
    prim = cursor;
    for (flags = 0; flags < D_800F1DC0; ++flags, ++particle) {
        if (D_800F1BA4 == 0) {
            for (j = 0; j < (vs_gametime_vblanksPerFrame >> 1); ++j) {
                particle->unkF += (rand() & 15) - 7;
                particle->unkF &= 127;
                if (particle->unkD != 0) {
                    particle->position.vx += origin.vx + (rsin(particle->unkF << 5) >> 9);
                    particle->position.vz += origin.vz - (rcos(particle->unkF << 5) >> 9);
                    particle->position.vy -= rsin(particle->unkD << 6) >> 9;
                    ++particle->unkD;
                    if (particle->unkD > 32) {
                        particle->unkD = 0;
                    }
                } else {
                    particle->position.vx +=
                        origin.vx + (rsin(particle->unkF << 5) >> 10);
                    particle->position.vz +=
                        origin.vz - (rcos(particle->unkF << 5) >> 10);
                    if ((rand() & 127) == 0) {
                        particle->unkD = 1;
                    }
                }
                particle->position.vy += origin.vy;
                particle->position.vz &= 255;
                if (particle->position.vx < 0) {
                    particle->position.vx += 320;
                }
                if (particle->position.vx > 320) {
                    particle->position.vx -= 320;
                }
                if (particle->position.vy < 0) {
                    particle->position.vy += 240;
                }
                if (particle->position.vy > 240) {
                    particle->position.vy -= 240;
                }
            }
        }
        x = ((particle->position.vx - 160) << 12) / ((particle->position.vz << 2) + 3072)
          + 160;
        y = ((particle->position.vy - 120) << 12) / ((particle->position.vz << 2) + 3072)
          + 120;
        brightness = (255 - particle->position.vz) / 4;
        fade = D_800F1DC7 - 32;
        color = brightness - fade;
        if (color < 0) {
            color = 0;
        }
        if ((x < 320u) && (y < 240u)) {
            setTile(prim);
            setXY0(prim, x, y);
            setSemiTrans(prim, 1);
            if (flags & 1) {
                setWH(prim, 2, 2);
            } else {
                setWH(prim, 1, 1);
            }
            setRGB0(prim, color, color, color);
            AddPrim(VS_SCRATCH->depthOt + 4, prim++);
            cursor += sizeof(TILE);
        }
        if (((u_short)particle->unk8 < 320) && ((u_short)particle->unkA < 240)) {
            setTile(prim);
            setXY0(prim, particle->unk8, particle->unkA);
            setSemiTrans(prim, 1);
            color >>= 1;
            if (flags & 1) {
                setWH(prim, 2, 2);
            } else {
                setWH(prim, 1, 1);
            }
            setRGB0(prim, color, color, color);
            AddPrim(VS_SCRATCH->depthOt + 4, prim++);
            cursor += sizeof(TILE);
            setTile(prim);
            setXY0(prim, x - ((x - particle->unk8) * 2), y - ((y - particle->unkA) * 2));
            setSemiTrans(prim, 1);
            color >>= 1;
            if (flags & 1) {
                setWH(prim, 2, 2);
            } else {
                setWH(prim, 1, 1);
            }
            setRGB0(prim, color, color, color);
            AddPrim(VS_SCRATCH->depthOt + 4, prim++);
            cursor += sizeof(TILE);
        }
        if (D_800F1BA4 == 0) {
            particle->unk8 = x;
            particle->unkA = y;
        }
    }
    VS_SCRATCH->nextPrim = cursor;
    insertTPage(4, getTPage(0, 1, 64, 256));
}

void func_80090A1C(D_800F1DD4_t* arg0)
{
    MpdRoomSectionB* temp_s0;

    temp_s0 = vs_battle_roomData.sectionB;
    if (temp_s0 != NULL) {
        arg0->position.vx =
            temp_s0->unk48[0].s16[0] + (rand() % temp_s0->unk48[1].s16[0]);
        arg0->position.vz =
            temp_s0->unk48[0].s16[1] + (rand() % temp_s0->unk48[1].s16[1]);
    } else {
        arg0->position.vx = rand() % 4096;
        arg0->position.vz = rand() % 4096;
    }
    arg0->position.vy = (rand() % 512) - 2560;
    arg0->unkE = 2;
    arg0->unkC = 0;
    arg0->unkD = 0;
    arg0->unkF = rand() & 0x7F;
}

void func_80090B28(void)
{
    int temp_v1;
    int var_s0;
    int var_v0;

    var_s0 = rsin(D_800F1D98[5]);
    temp_v1 = rcos(D_800F1D98[4]);
    var_s0 *= D_800F1D98[6];
    if (var_s0 < 0) {
        var_s0 += 0xFFF;
    }
    var_v0 = (var_s0 >> 0xC) * temp_v1;
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    D_800F1D98[0] = (var_v0 >> 0xC);
    var_s0 = rcos(D_800F1D98[5]);
    temp_v1 = rcos(D_800F1D98[4]);
    var_s0 = -var_s0;
    var_s0 *= D_800F1D98[6];
    if (var_s0 < 0) {
        var_s0 += 0xFFF;
    }
    var_v0 = (var_s0 >> 0xC) * temp_v1;
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    D_800F1D98[2] = (var_v0 >> 0xC);
    var_v0 = rsin(D_800F1D98[4]) * D_800F1D98[6];
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    D_800F1D98[1] = (var_v0 >> 0xC);
}

const Skybox skybox = {
    {
        { { 0, -409, 0, 0x474D }, { 255, 255, 255, 0x30 } },
        { { 0, -204, -409, 0x3232 }, { 0, 127, 255, 0x30 } },
        { { 289, -204, -289, 0x3230 }, { 0, 127, 255, 0x30 } },
        { { 409, -204, 0, 0x0 }, { 0, 127, 255, 0x30 } },
        { { 289, -204, 289, 0x0 }, { 0, 127, 255, 0x30 } },
        { { 0, -204, 409, 0x0 }, { 0, 127, 255, 0x30 } },
        { { -289, -204, 289, 0x1818 }, { 0, 127, 255, 0x30 } },
        { { -409, -204, 0, 0x1818 }, { 0, 127, 255, 0x30 } },
        { { -289, -204, -289, 0x1818 }, { 0, 127, 255, 0x30 } },
        { { 0, 0, -409, 0x0 }, { 0, 0, 255, 0x30 } },
        { { 156, 0, -378, 0x0 }, { 0, 0, 255, 0x30 } },
        { { 289, 0, -289, 0x0 }, { 0, 0, 255, 0x30 } },
        { { 378, 0, -156, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { 409, 0, 0, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { 378, 0, 156, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { 289, 0, 289, 0x18 }, { 0, 0, 255, 0x30 } },
        { { 156, 0, 378, 0x0 }, { 0, 0, 255, 0x30 } },
        { { 0, 0, 409, 0x0 }, { 0, 0, 255, 0x30 } },
        { { -156, 0, 378, 0x0 }, { 0, 0, 255, 0x30 } },
        { { -289, 0, 289, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { -378, 0, 156, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { -409, 0, 0, 0x1818 }, { 0, 0, 255, 0x30 } },
        { { -378, 0, -156, 0x0 }, { 0, 0, 255, 0x30 } },
        { { -289, 0, -289, 0x0 }, { 0, 0, 255, 0x30 } },
        { { -156, 0, -378, 0x0 }, { 0, 0, 255, 0x30 } },
        { { 0, 204, -409, 0x0 }, { 255, 127, 0, 0x30 } },
        { { 289, 204, -289, 0x1818 }, { 255, 127, 0, 0x30 } },
        { { 409, 204, 0, 0x1818 }, { 255, 127, 0, 0x30 } },
        { { 289, 204, 289, 0x1818 }, { 255, 127, 0, 0x30 } },
        { { 0, 204, 409, 0x0 }, { 255, 127, 0, 0x30 } },
        { { -289, 204, 289, 0x0 }, { 255, 127, 0, 0x30 } },
        { { -409, 204, 0, 0x0 }, { 255, 127, 0, 0x30 } },
        { { -289, 204, -289, 0x0 }, { 255, 127, 0, 0x30 } },
        { { 0, 409, 0, 0x1818 }, { 0, 0, 0, 0x30 } },
    },
    {
        { 0, 1, 2, 0 },
        { 0, 2, 3, 0 },
        { 0, 3, 4, 0 },
        { 0, 4, 5, 0 },
        { 0, 5, 6, 0 },
        { 0, 6, 7, 0 },
        { 0, 7, 8, 0 },
        { 0, 8, 1, 0 },
        { 1, 9, 10, 0 },
        { 1, 2, 10, 0 },
        { 2, 10, 11, 0 },
        { 2, 11, 12, 0 },
        { 2, 3, 12, 0 },
        { 3, 12, 13, 0 },
        { 3, 13, 14, 0 },
        { 3, 4, 14, 0 },
        { 4, 14, 15, 0 },
        { 4, 15, 16, 0 },
        { 4, 5, 16, 0 },
        { 5, 16, 17, 0 },
        { 5, 17, 18, 0 },
        { 5, 6, 18, 0 },
        { 6, 18, 19, 0 },
        { 6, 19, 20, 0 },
        { 6, 7, 20, 0 },
        { 7, 20, 21, 0 },
        { 7, 21, 22, 0 },
        { 7, 8, 22, 0 },
        { 8, 22, 23, 0 },
        { 8, 23, 24, 0 },
        { 8, 1, 24, 0 },
        { 1, 24, 9, 0 },
        { 33, 25, 26, 0 },
        { 33, 26, 27, 0 },
        { 33, 27, 28, 0 },
        { 33, 28, 29, 0 },
        { 33, 29, 30, 0 },
        { 33, 30, 31, 0 },
        { 33, 31, 32, 0 },
        { 33, 32, 25, 0 },
        { 25, 9, 10, 0 },
        { 25, 26, 10, 0 },
        { 26, 10, 11, 0 },
        { 26, 11, 12, 0 },
        { 26, 27, 12, 0 },
        { 27, 12, 13, 0 },
        { 27, 13, 14, 0 },
        { 27, 28, 14, 0 },
        { 28, 14, 15, 0 },
        { 28, 15, 16, 0 },
        { 28, 29, 16, 0 },
        { 29, 16, 17, 0 },
        { 29, 17, 18, 0 },
        { 29, 30, 18, 0 },
        { 30, 18, 19, 0 },
        { 30, 19, 20, 0 },
        { 30, 31, 20, 0 },
        { 31, 20, 21, 0 },
        { 31, 21, 22, 0 },
        { 31, 32, 22, 0 },
        { 32, 22, 23, 0 },
        { 32, 23, 24, 0 },
        { 32, 25, 24, 0 },
        { 25, 24, 9, 0 },
    },
};

char D_800E8184[] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 1, 0 };

u_char D_800E8194[] = { 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

u_char D_800E81B4[] = { 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0 };

u_char D_800E81C4[] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 0 };

u_char D_800E81D4[] = { 0, 7, 7, 7, 7, 7, 7, 7, 7, 0x20, 0x80, 7, 7, 0, 0x17, 0 };

char wepIdCategories[] = { 0, 0x0C, 0x18, 0x22, 0x32, 0x38, 0x3E, 0x46, 0x52, 0x5A, 0x8E,
    0x38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 };

u_char D_800E8200[] = { 1, 2, 0, 3 };

int D_800E8204[] = { 2, 4, 1, 8 };

u_int itemCategorySizes[] = { 0x60, 0x7F, 0xFE, 0x105, 0x134, 0x143, 0x1CA, 0x200 };

int (*hitFunctions[])(vs_Action*, ActionEffects*, ActionEffects*, int, int) = {
    invalidHitFunction,
    func_8007E97C,
    getHitGemModifier,
    getAgilityDifference,
    getIntelligenceDifference,
    getAgilityDifference2,
    getRiskModifier,
    getChainEvasionModifier,
};

int (*attackPrerequisiteFunctions[])(vs_Action*, u_char*) = {
    hitPrerequisiteNever0,
    hitPrerequisiteAlways0,
    hitPrerequisiteAlways1,
    hitPrerequisiteAlways2,
    hitPrerequisiteUndead,
    hitPrerequisiteNotUndead,
    hitPrerequisiteNever1,
    hitPrerequisiteNever2,
    hitPrerequisiteNever3,
    hitPrerequisiteCanApplyStrDown,
    hitPrerequisiteCanApplyIntDown,
    hitPrerequisiteCanApplyAglDown,
    hitPrerequisiteCanApplyEquipDown,
    hitPrerequisiteCanApplyHalfMove,
    hitPrerequisiteCanApplyStrUp,
    hitPrerequisiteCanApplyIntUp,
    hitPrerequisiteCanApplyAglUp,
    hitPrerequisiteCanApplyEquipUp,
    hitPrerequisiteCanApplyQuicken,
    hitPrerequisiteCanApplySilence,
    hitPrerequisiteCanApplyMagicWard,
    hitPrerequisiteCanApplyRegen,
    hitPrerequisiteCanApplyParalysis,
    hitPrerequisiteCanApplyPoison,
    hitPrerequisiteCanApplyNumbness,
    hitPrerequisiteCanApplyCurse,
    hitPrerequisiteCanApplyAirAttackUp,
    hitPrerequisiteCanApplyFireAttackUp,
    hitPrerequisiteCanApplyEarthAttackUp,
    hitPrerequisiteCanApplyWaterAttackUp,
    hitPrerequisiteCanApplyAirDefenseUp,
    hitPrerequisiteCanApplyFireDefenseUp,
    hitPrerequisiteCanApplyEarthDefenseUp,
    hitPrerequisiteCanApplyWaterDefenseUp,
    hitPrerequisiteCanApplyBanish,
    hitPrerequisiteCanApplyExorcise,
    hitPrerequisiteCanApplyDrain,
    hitPrerequisiteUnused0,
    hitPrerequisiteUnused1,
    hitPrerequisiteUnused2,
};

u_short D_800E82F4[] = { 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x32, 0x64,
    0 };

short (*statCalculators[])(vs_Action*, ActionEffects*, ActionEffects*, int, int) = {
    statCalculatorNop,
    getLastValue,
    getPhysicalAttackDamageWithoutStatusModifiers,
    getMagicAttackDamage,
    previousHitFactor0,
    hpLostFactor,
    previousHitFactor1,
    factorCurrentHp,
    getWeaponPp,
    factorMagicDamageReceived,
    factorPhysicalDamageReceived0,
    mpLostFactor,
    damageFromTrapPanel,
    calculateHpHealed,
    hpHealedFromHealPanel,
    itemRecovery,
    getRecoverableHp,
    getRecoverableMp,
    previousHitFactor2,
    factorMagicDamageReceivedOfType,
    factorPhysicalDamageReceived1,
    factorSpellCost,
    factorDamageReceived,
    getEquippedShieldDp,
    factorLastValue,
    getPhysicalAttackDamageWithStatusModifiers,
    getRisk,
};

int (*actionEffectMediators[])(vs_Action*, ActionEffects*, ActionEffects*, int, int) = {
    func_80083990,
    func_80083998,
    func_800839E8,
    func_80083A38,
    func_80083A88,
    func_80083AD8,
    func_80083B28,
    func_80083B78,
    func_80083BC8,
    func_80083C18,
    func_80083C68,
    func_80083CB8,
    func_80083D08,
    func_80083D2C,
    func_80083D7C,
    func_80083DEC,
    func_80083E3C,
    func_80083E8C,
    func_80083EDC,
    func_80083F2C,
    func_80083F50,
    func_80083F74,
    func_80083F98,
    func_80083FBC,
    func_80083FE0,
    func_80084004,
    func_80084028,
    func_8008404C,
    func_8008409C,
    func_800840EC,
    func_8008413C,
    func_8008418C,
    func_800841C8,
    func_80084228,
    func_80084248,
    func_800842AC,
    func_800842F0,
    func_80084310,
    func_80084340,
    func_80084370,
    func_80084390,
    func_80084440,
    func_800844F0,
    func_80084570,
    func_800845F0,
    func_80084670,
    func_800846F0,
    func_80084770,
    func_800847F0,
    func_80084870,
    increaseStrengthRand,
    increaseIntelligenceRand,
    increaseAgilityRand,
    increaseMaxHpRand,
    increaseMaxMpRand,
    decreaseStrengthRand,
    decreaseIntelligenceRand,
    decreaseAglityRand,
    func_80084B70,
    func_80084CAC,
    func_80084D44,
    func_80084DA8,
    func_80084E28,
    func_80084EA0,
    func_80084EEC,
    func_80084F40,
    func_80084F94,
    func_80084FF0,
    func_80084FF8,
    func_80085000,
};

int D_800E8490 = 0;

int D_800E8494 = 0;

int D_800E8498 = 0;

short D_800E849C[] = { 0, 2, 8, 0xF, 0x14, 0x15, 0x16, 0x17 };

char D_800E84AC[][4] = {
    { 32, 14, 51, 28 },
    { 32, 20, 49, 1 },
    { 48, 5, 53, 1 },
    { 28, 14, 28, 15 },
    { 48, 6, 48, 8 },
    { 48, 14, 48, 15 },
    { 49, 4, 49, 5 },
    { 51, 5, 51, 6 },
    { 52, 1, 52, 3 },
    { 30, 3, 53, 20 },
    { 30, 5, 30, 6 },
    { 48, 3, 48, 11 },
    { 48, 10, 48, 18 },
    { 50, 16, 50, 17 },
    { 53, 17, 53, 18 },
    { 52, 1, 52, 2 },
    { 29, 3, 54, 1 },
    { 48, 19, 48, 26 },
    { 48, 23, 48, 25 },
    { 53, 15, 53, 16 },
    { 55, 18, 55, 19 },
    { 55, 17, 55, 18 },
    { 28, 1, 32, 1 },
};

int vs_battle_mapCompletionFlags[] = {
    0xFF3FFE00,
    0xBEBFDFF7,
    0xFFFFFDE8,
    0xDFFFFE6F,
    0xFFFFF807,
    0xFFFBE87D,
    0xF007FFFF,
    0xFFFFFFFF,
    0xFFFFFFFF,
    0xFFFFFFFF,
    0xFFDFFFFF,
    0xFFFFFFFF,
    0x0EFFFFFF,
    0,
    0,
    0,
};

D_800E8548_t D_800E8548 = {
    1,
    { 0x40FF, -2, { 0, 0, 0 }, { 0, 0, 0 }, 0x44,
        { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } } },
    { 0, 1 },
    { 0x80, 0, 0x80, 0, 0, -16, -16, 0, 0,
        { { 0x80, 0x80, 0x80, 0x3E }, { 0x80, 0x80, 0x80, 0 },
            { 0x80, 0x80, 0x80, 0x9F } },
        0, 0x80, 0x38B4, 0x1F, 0x80, 0x31, -16, 0, -16, 0x1F,
        { 0x80, 0x80, 0x80, 0x9F } },
};

RECT D_800E85BC = { 0x40, 0x180, 8, 0x20 };

RECT D_800E85C4 = { 0, 0x140, 4, 0x10 };

VS_HIDDEN(getCameraRoll);
VS_HIDDEN(syncCameraAnglesFromPosition);
VS_HIDDEN(setCameraRoll);
VS_HIDDEN(setFarClip);
VS_HIDDEN(initialiseCameraFromSpherical);
VS_HIDDEN(getCameraPosition);
VS_HIDDEN(setCameraPosition);
VS_HIDDEN(getCameraLookAt);
VS_HIDDEN(setCameraLookAt);
VS_HIDDEN(setNearClip);
VS_HIDDEN(getRoomTile);
VS_HIDDEN(func_8008D438);
VS_HIDDEN(getActor);
VS_HIDDEN(func_80069C6C);
VS_HIDDEN(func_8006CD60);
VS_HIDDEN(func_8006CDB8);
VS_HIDDEN(func_8006CA20);
VS_HIDDEN(func_8006CB04);
VS_HIDDEN(startActorTrail);
VS_HIDDEN(stopActorTrails);
VS_HIDDEN(func_8006C84C);
VS_HIDDEN(func_8006CDD8);
VS_HIDDEN(func_8006CE50);
VS_HIDDEN(func_8006CE70);
VS_HIDDEN(setUiHidden);
VS_HIDDEN(func_8006F450);
VS_HIDDEN(func_8007A824);
VS_HIDDEN(func_8007B0FC);
VS_HIDDEN(func_8007B104);
VS_HIDDEN(transformSceneColors);
VS_HIDDEN(transformActorColors);
VS_HIDDEN(transformBackgroundColors);
VS_HIDDEN(func_8007B9A0);
VS_HIDDEN(func_8007B9CC);
VS_HIDDEN(updateScriptMenu);
VS_HIDDEN(showMiscLoot);
VS_HIDDEN(vs_battle_forgetZoneEnemies);
VS_HIDDEN(startBattleTimer);
VS_HIDDEN(skipRoomSeen);
VS_HIDDEN(queueShpLoad);
VS_HIDDEN(setCameraPitchPreset);
VS_HIDDEN(func_8007CEC0);
VS_HIDDEN(countActorsByRole);
VS_HIDDEN(stopBattleTimer);
VS_HIDDEN(pauseBattleTimer);
VS_HIDDEN(cullOccludingGeometry);
VS_HIDDEN(setSwitchZoneMusic);
VS_HIDDEN(startEffect);
VS_HIDDEN(triggerEffectStage);
VS_HIDDEN(getEffectState);
VS_HIDDEN(effectNop);
VS_HIDDEN(isEffectStageReady);
VS_HIDDEN(showCurrentRoom);
VS_HIDDEN(hideCurrentRoom);
VS_HIDDEN(enableAllActors);
VS_HIDDEN(disableAllActors);
VS_HIDDEN(setWeaponDrawn);
VS_HIDDEN(getActorHpPercent);
VS_HIDDEN(fullyRestoreActor);
VS_HIDDEN(func_8007C31C);
VS_HIDDEN(triggerActorDeath);
VS_HIDDEN(getScreenTransitionPhase);
VS_HIDDEN(vs_battle_enableDispMask);
VS_HIDDEN(vs_battle_disableDispMask);
VS_HIDDEN(setScreenTransition);
VS_HIDDEN(setScreenTransitionWipeAngle);
VS_HIDDEN(startScreenTransitionOut);
VS_HIDDEN(startScreenTransitionIn);
VS_HIDDEN(warpToMapThroughDoor);
VS_HIDDEN(warpToZoneThroughDoor);
VS_HIDDEN(playActorSfx);
VS_HIDDEN(spawnModelActor);
VS_HIDDEN(setActorWeaponModels);
VS_HIDDEN(restoreActorWeaponModels);
VS_HIDDEN(enqueueEsq);
VS_HIDDEN(unloadEsqAndEtm);
VS_HIDDEN(enqueueEsqAndEtm);
VS_HIDDEN(enqueueEtm);
VS_HIDDEN(unloadEtm);
VS_HIDDEN(selectEventData);
VS_HIDDEN(getEmptyObjectDataSlot);
VS_HIDDEN(getActorSlotByShpId);
VS_HIDDEN(hasScriptedDefeat);
VS_HIDDEN(walkActorToCoordinate);
VS_HIDDEN(isActorWalkDone);
VS_HIDDEN(setActorAwake);
VS_HIDDEN(setActorsAwake);
VS_HIDDEN(setActorInactive);
VS_HIDDEN(isActionUnlocked);
VS_HIDDEN(setActionUnlocked);
VS_HIDDEN(releaseActorControl);
VS_HIDDEN(despawnActor);
VS_HIDDEN(func_8008C458);
VS_HIDDEN(getFramebufferEffectScale);
VS_HIDDEN(getFramebufferEffectTint);
VS_HIDDEN(getFramebufferEffectOffset);
VS_HIDDEN(claimOverlayBuffer);
VS_HIDDEN(freeOverlayBuffer);
VS_HIDDEN(itemIdIsInInventory);
VS_HIDDEN(func_8008631C);
VS_HIDDEN(func_800863A4);
VS_HIDDEN(func_80089104);
VS_HIDDEN(setTileBlocked);
VS_HIDDEN(setEnteredDoor);
VS_HIDDEN(clearCulledGeometry);
VS_HIDDEN(func_8008C49C);
VS_HIDDEN(func_8008D2C0);
VS_HIDDEN(setCloudstonesPaused);
VS_HIDDEN(setCloudstoneFreezeTimer);
VS_HIDDEN(func_8008DA24);
VS_HIDDEN(getTerrainHeight);
VS_HIDDEN(func_8008DD0C);
VS_HIDDEN(func_8008DDA8);
VS_HIDDEN(setCloudstoneMoving);
VS_HIDDEN(func_8008E320);
VS_HIDDEN(roomHasNoSoundBank);
VS_HIDDEN(func_8008E4AC);
VS_HIDDEN(setBackgroundParallax);
VS_HIDDEN(setBackgroundVisible);
VS_HIDDEN(func_8008EB04);
VS_HIDDEN(loadBackground);
VS_HIDDEN(pollBackgroundLoad);
VS_HIDDEN(unloadBackground);
VS_HIDDEN(func_8008B6FC);
VS_HIDDEN(getCollisionMapDimensions);
VS_HIDDEN(func_8008F29C);
VS_HIDDEN(func_8008F30C);
VS_HIDDEN(func_8008F440);
VS_HIDDEN(func_8008F9A4);
VS_HIDDEN(func_8008FAC8);
VS_HIDDEN(func_8008FDC4);
VS_HIDDEN(func_80090434);
VS_HIDDEN(func_80090B28);
VS_HIDDEN(D_800F1868);
VS_HIDDEN(firstPersonRendering);
VS_HIDDEN(D_800F1CDC);
VS_HIDDEN(D_800F1D00);
VS_HIDDEN(D_800F1D70);
VS_HIDDEN(D_800F1D98);
VS_HIDDEN(backgroundOffsetX);
VS_HIDDEN(backgroundOffsetY);
VS_HIDDEN(particleEffectSound);
VS_HIDDEN(D_800F1DC0);
VS_HIDDEN(D_800F1DC2);
VS_HIDDEN(D_800F1DC4);
VS_HIDDEN(D_800F1DCA);
VS_HIDDEN(particleEffectDrift);
VS_HIDDEN(D_800F1DD4);

VS_HIDDEN(D_800F1858);
VS_HIDDEN(D_800F185C);
VS_HIDDEN(D_800F1860);
VS_HIDDEN(D_800F1864);
VS_HIDDEN(renderAllGeometry);
VS_HIDDEN(D_800F1870);
VS_HIDDEN(D_800F1878);
VS_HIDDEN(D_800F18EC);
VS_HIDDEN(cameraMode);
VS_HIDDEN(overlayBufferOwner);
VS_HIDDEN(D_800F18FC);
VS_HIDDEN(D_800F1908);
VS_HIDDEN(D_800F1910);
VS_HIDDEN(recordRoomSeen);
VS_HIDDEN(D_800F19A8);
VS_HIDDEN(D_800F1A00);
VS_HIDDEN(D_800F1A04);
VS_HIDDEN(lastValue);
VS_HIDDEN(D_800F1A0C);
VS_HIDDEN(armorDpAdjustmentAmounts);
VS_HIDDEN(D_800F1A20);
VS_HIDDEN(D_800F1A28);
VS_HIDDEN(D_800F1A30);
VS_HIDDEN(framebufferEffectUsesPreviousFrame);
VS_HIDDEN(D_800F1A44);
VS_HIDDEN(D_800F1A50);
VS_HIDDEN(D_800F1A68);
VS_HIDDEN(D_800F1A78);
VS_HIDDEN(D_800F1A9C);
VS_HIDDEN(D_800F1ABC);
VS_HIDDEN(D_800F1B98);
VS_HIDDEN(D_800F1B9C);
VS_HIDDEN(D_800F1BA0);
VS_HIDDEN(D_800F1BB8);
VS_HIDDEN(D_800F1BBC);
VS_HIDDEN(D_800F1CC0);
VS_HIDDEN(D_800F1D08);
VS_HIDDEN(D_800F1D28);
VS_HIDDEN(cloudstoneFreezeTimer);
VS_HIDDEN(D_800F1D6A);
VS_HIDDEN(D_800F1D6C);
VS_HIDDEN(cloudstonesPaused);
VS_HIDDEN(cloudstonesAltPalette);
VS_HIDDEN(D_800F1D78);
VS_HIDDEN(D_800F1D90);
VS_HIDDEN(backgroundImageCdSlot);
VS_HIDDEN(backgroundLayoutCdSlot);
VS_HIDDEN(backgroundParallaxX);
VS_HIDDEN(backgroundParallaxY);
VS_HIDDEN(backgroundTexturePageCount);
VS_HIDDEN(D_800F1DC6);
VS_HIDDEN(D_800F1DC7);
VS_HIDDEN(backgroundTexturePage);
VS_HIDDEN(backgroundVisible);
VS_HIDDEN(backgroundLayout);
VS_HIDDEN(backgroundImageBuffer);

#pragma once
#include "common.h"
#include "entity.h"
#include "equipment.h"
#include "tilePosition.h"
#include "src/SLUS_010.40/range.h"
#include <sys/types.h>
#include <libgte.h>

typedef struct {
    u_short actionId;
    char index : 4;
    char spSeqId : 4;
    char unk3;
} ActorLimbAction;

// Bits 0-4 are set while the matching limb is down (HP below 2), see D_800E8200 and
// D_800E8204. The effects are: head, cannot cast like Silent; right arm, damage dealt
// halved; left arm, hit threshold doubled; body, risk recovers more slowly; movement
// limbs, movement speed halved.
// Bits 5-28 are the status effects and match the order of vs_main_statusEffectParams.
enum statuses {
    vsBattleStatusHeadDown = 1 << 0,
    vsBattleStatusRightArmDown = 1 << 1,
    vsBattleStatusLeftArmDown = 1 << 2,
    vsBattleStatusBodyDown = 1 << 3,
    vsBattleStatusMovementDown = 1 << 4,
    vsBattleStatusStrDown = 1 << 5,
    vsBattleStatusStrUp = 1 << 6,
    vsBattleStatusIntDown = 1 << 7,
    vsBattleStatusIntUp = 1 << 8,
    vsBattleStatusAgiDown = 1 << 9,
    vsBattleStatusAgiUp = 1 << 10,
    vsBattleStatusQuicken = 1 << 11,
    vsBattleStatusSilent = 1 << 12,
    vsBattleStatusParalysis = 1 << 13,
    vsBattleStatusPoison = 1 << 14,
    vsBattleStatusNumbness = 1 << 15,
    vsBattleStatusCurse = 1 << 16,
    vsBattleStatusRegen = 1 << 17,
    vsBattleStatusWard = 1 << 18,
    vsBattleStatusEquDown = 1 << 19,
    vsBattleStatusEquUp = 1 << 20,
    vsBattleStatusAirAtkUp = 1 << 21,
    vsBattleStatusFireAtkUp = 1 << 22,
    vsBattleStatusEarthAtkUp = 1 << 23,
    vsBattleStatusWaterAtkUp = 1 << 24,
    vsBattleStatusAirDefUp = 1 << 25,
    vsBattleStatusFireDefUp = 1 << 26,
    vsBattleStatusEarthDefUp = 1 << 27,
    vsBattleStatusWaterDefUp = 1 << 28
};

enum actionBlockers {
    vsBattleActionBlockerCooldown = 1 << 0,
    vsBattleActionBlockerCost = 1 << 1,
    vsBattleActionBlockerRestricted = 1 << 2
};

enum ActorFlags {
    vsBattleActorFlagEnabled = 1 << 0,
    vsBattleActorFlagVisible = 1 << 1,
    vsBattleActorFlagAnimated = 1 << 2,
    vsBattleActorFlagBladeVisible = 1 << 11,
    vsBattleActorFlagShieldVisible = 1 << 12,
    vsBattleActorFlagWeaponsVisible =
        vsBattleActorFlagBladeVisible | vsBattleActorFlagShieldVisible
};

typedef struct {
    short currentHp;
    short maxHp;
    signed char evasionBonus;
    char boneIndex;
    u_char nameIndex;
    char chainEvasion;
    short damageTypeValues[4];
    short affinities[8];
    vs_Armor armor;
} vs_ActorLimb;

typedef struct {
    char name[24];
    short currentHp;
    short maxHp;
    short currentMp;
    short maxMp;
    u_short risk;
    u_short strength;
    u_short baseStrength;
    u_short intelligence;
    u_short baseIntelligence;
    u_short agility;
    u_short baseAgility;
    char baseWalkSpeed;
    char baseRunSpeed;
    char walkType;
    char walkSpeed;
    char runType;
    char runSpeed;
    u_char movementLimbs[2];
    u_char defaultTargetLimb;
    u_int enemyClass : 3;
    u_int reach : 5;
    vs_Range currentRange;
    vs_Weapon weapon;
    vs_Shield shield;
    vs_Accessory accessory;
    vs_ActorLimb limbs[6];
    ActorLimbAction limbActions[6][4];
    char dpSplash[6][6];
    int immunities;
    int statuses;
    u_char statusTimers[8];
    u_short cooldown;
    u_char isIndestructible : 1;
    u_char isAnalyzed : 1;
    u_char baseCooldown : 6;
    u_char actorSlot;
    vs_MiscDrop miscItems[2];
    vs_MiscDropRand randomMiscItem;
} vs_ActorStats;

enum { actorSlotNonCombatant = 0x80, actorSlotNone = 0xFF };

enum { actorSpawnIndexNone = 0x80 };

enum { actorWanderUnlimited = 63 };

enum ActorRole {
    actorRoleAshley = 1 << 0,
    actorRoleFriendly = 1 << 1,
    actorRoleEngagedEnemy = 1 << 2,
    actorRoleDisengaged = 1 << 3,
    actorRoleModelOnly = 1 << 4, // no battle role
    actorRoleCombatant = actorRoleAshley | actorRoleFriendly | actorRoleEngagedEnemy,
    actorRoleDormant = 1 << 15,
};

typedef struct {
    u_short groupMemberId : 4;
    u_short behavior : 5;
    u_int groupLeaderId : 5;
    u_int patrolRoute : 2;
    u_int wanderRadius : 6;
    u_int homeTileX : 5;
    u_int homeTileZ : 5;
    u_int traitOverride : 12;
    u_int forcedActions : 2;
    u_int erraticPatrol : 1;
} ActorAiSpawnSettings;

enum ActorAllegiance {
    allegianceEnemy,
    allegianceNeutral,
    allegiancePeacefulEnemy,
    allegiancePlayer
};

enum ActorRetreatCondition {
    retreatNever,
    retreatBelowQuarterHp,
    retreatBelowHalfHp,
    retreatWhenThreatened
};

typedef struct {
    UNUSED u_int _ : 2;
    u_int trackingSpeed : 2;
    u_int wanderPattern : 3;
    u_int turnsToRetreat : 1;
    u_int climbLevel : 2;
    u_int jumpLevel : 2;
    u_int usesLongRangeAnchors : 1;
    u_int searchesForLostTarget : 1;
    u_int usesRegionRoutes : 1;
    u_int ignoresLineOfSight : 1;
    u_int detectionFov : 2;
    u_int detectionRange : 3;
    u_int allegiance : 2;
    u_int dropsAggroOnTargetLost : 1;
    u_int acquiresAllyAggro : 1;
    u_int acquiresPermanentAggro : 1;
    u_int acquiresTemporaryAggro : 1;
    u_int charmable : 1;
    enum ActorRetreatCondition retreatCondition : 2;
    u_int trapAwareness : 2;
} ActorAiTraits;

enum ActorCommandState {
    commandStateNone,
    commandStateDropped = 1 << 3,
    commandStateHeld = 1 << 4,
    commandStateDormant = 1 << 5,
    commandStateExecuting = 1 << 6,
    commandStatePending = 1 << 7,
};

enum ActorCommand {
    actorCommandNone,
    actorCommandWait,
    actorCommandIdle,
    actorCommandTurn,
    actorCommandTurnAndLook,
    // 5: Undefined
    actorCommandTurnHead = 6,
    actorCommandSnapHead,
    actorCommandStop,
    actorCommandWalk,
    actorCommandRun,
    actorCommandMoveToTile,
    // 12: Unused
    actorCommandNudge = 13,
    actorCommandHoverToTile,
    actorCommandMoveAtSpeed,
    actorCommandFlySlow,
    actorCommandFlyFast,
    actorCommandFlyToTile,
    actorCommandMoveToPoint,
    actorCommandRouse,
    actorCommandLand,
    actorCommandTakeOff,
    actorCommandTeleportToTile,
    actorCommandAction,
};

enum { actorNone = 16 };

enum ActorDisposition {
    actorDispositionDisengaged,
    actorDispositionFriendly,
    actorDispositionEngaged,
    // Is used but handled as actorDispositionDisengaged
    actorDispositionUnk3,
};

enum ActorReadyIndicatorRequest {
    actorReadyIndicatorNone,
    actorReadyIndicatorShow,
    actorReadyIndicatorHide,
};

enum ActorPose {
    actorPoseNone,
    actorPoseDormant,
    actorPoseDormantAlt,
    actorPoseRouse,
};

enum { actorInteractable = 4 };

typedef union {
    struct {
        vs_TilePosition tile;
        int speed;
    } tileMove;
    struct {
        vs_TilePosition tile;
        int facing;
    } teleport;
    SVECTOR direction;
    SVECTOR position;
    struct {
        int x;
        int z;
        int y;
    } point;
    struct {
        int x;
        int z;
        int y;
    } nudge;
    struct {
        short facing;
        short step;
    } turn;
    struct {
        short yaw;
        short speed;
    } head;
    struct {
        short direction;
        short speed;
    } walk;
    struct {
        u_short limb;
        u_short actionSlot;
        union {
            struct {
                u_short actorSlot;
                u_short limb;
            } target;
            SVECTOR position;
        } at;
    } limbAction;
} ActorCommandArgs;

enum ActorModelType { actorModelCube, actorModelShp, actorModelDoubleShp };

typedef struct vs_Actor {
    struct vs_Actor* nextCombatant;
    int slot;
    u_char commandState;
    u_char command;
    u_char targetActorSlot;
    u_char sfxRequest : 2;
    u_char readyIndicatorRequest : 2;
    ActorCommandArgs commandArgs;
    u_short shpId;
    u_short actorTypeId;
    u_short role;
    u_char disposition;
    u_char initialPose;
    int weaponDrawn;
    u_char interactable;
    u_char equippedWeaponCategory;
    u_char scriptedDefeat;
    u_char spawnIndex;
    u_char defeated;
    u_char weaponKillCredited;
    u_char bladeWepId;
    u_char shieldWepId;
    vs_TilePosition currentTile;
    ActorAiSpawnSettings aiSpawnSettings;
    ActorAiTraits aiTraits;
    vs_ActorStats* stats;
    enum ActorModelType modelType;
    EntityBase* entity;
    void* attachmentBuffers[2];
} vs_Actor;

typedef struct {
    vs_Actor actor;
    vs_ActorStats stats;
    Cube cube;
} CubeActor;

typedef struct {
    vs_Actor actor;
    vs_ActorStats stats;
    vs_ShpModel model;
    vs_WepModel wepModels[2];
} ShpActor;

typedef struct {
    vs_Actor actor;
    vs_ActorStats stats;
    vs_ShpModel model;
    vs_ShpModel extraModel;
} DoubleShpActor;

void vs_battle_nop0(vs_ActorStats*);
void func_80086FA8(int, vs_ActorStats*);

/**
 * Retrieve the reasons an action cannot be used.
 *
 * @return Mask of enum actionBlockers, 0 if the action is available
 */
int vs_battle_getActionBlockers(int actorSlot, int actionId);

int vs_battle_unloadWep(int);
int func_8009CC20(int, int);
int func_8009CFB0(int);
void func_8009D468(int);
void func_8009D934(int, int, int);
void func_8009E634(vs_ShpModel*);
void vs_battle_setActorEdgeHighlight(int, int, EdgeHighlight*, CVECTOR*);
int vs_battle_setActorAnimation(
    int actorSlot, int animation, int unused, int blendFrames);
int func_800A0768(int, CVECTOR*);
int setActorLightColor(int, CVECTOR*);
void vs_battle_setActorFlags(int actorSlot, int flags);
u_int vs_battle_getActorFlags(int actorSlot);
int vs_battle_getActorPosition(int, vs_ActorPosition*);
int func_800A13EC(int, int, int*, int);

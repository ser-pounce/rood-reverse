#pragma once
#include "actor.h"
#include "loot.h"
#include "menuState.h"
#include "uiEquipment.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/memory.h"
#include "src/include/uiTexture.h"
#include <sys/types.h>
#include <libgte.h>

typedef struct {
    int x : 12;
    int y : 12;
    u_int flip : 2;
    u_int tail : 4;
} TextOffset;

enum warlockSpellIds_e {
    spell_solidShock = 0x61,
    spell_lightningBolt,
    spell_fireball,
    spell_vulcanLance,
    spell_aquaBlast,
    spell_spiritSurge,
    spell_darkChant,
    spell_exorcism,
    spell_banish,
    spell_explosion,
    spell_thunderburst = 0x6E,
    spell_flameSphere = 0x72,
    spell_gaeaStrike = 0x76,
    spell_avalanche = 0x7A,
    spell_radialSurge = 0x7E,
    spell_meteor = 0x82,
    spell_drainHeart = 0x5E,
    spell_drainMind = 0x5F
};

enum menuItemScrollable { menuItem_scrollNone, menuItem_scrollUp, menuItem_scrollDown };

enum menuItemSlot {
    menuItemsPerLevel = 10,
    menuItemsLevel0 = 0,
    menuItemsLevel1 = menuItemsPerLevel,
    menuItemsLevel2 = 2 * menuItemsPerLevel,
    menuItemAux0 = 3 * menuItemsPerLevel,
    menuItemAux1,
    menuItemsSecondary = 32,
    menuItemCount = 40
};

enum menuItemState {
    menuItemStateInactive,
    menuItemStateIdle,
    menuItemStateSlideRightEdge,
    menuItemStateSlideY,
    menuItemStateSlideXY,
    menuItemStateSlideLeftEdge = 5
};

enum menuItemBackground {
    menuItemBgBlue = 0,
    menuItemBgBlueTealBlend = 1,
    menuItemBgTeal = 8,
    menuItemBgPurple = 16,
    menuItemBgOlive = 24
};

enum uiLayout { uiScreenWidth = 320, uiScreenHeight = 240, uiMargin = 8 };

enum menuLayout {
    menuStartX = uiScreenWidth,
    menuTopY = uiMargin + vs_uiH(menuCommandMenu),
    menuRowHeight = 16,

    menuTitleX = 180,
    menuTitleWidth = menuStartX - menuTitleX,

    menuSubtitleY = menuTopY + menuRowHeight,

    menuRowIndent = 14,
    menuRowX = menuTitleX + menuRowIndent,
    menuRowWidth = menuStartX - menuRowX
};

enum { actionCostWidth = 80, actionCostValueX = actionCostWidth - uiMargin };

typedef struct {
    u_char state;
    u_char w;
    u_char backgroundColor;
    u_char animationStep;
    u_char gradientState;
    u_char isScrollable;
    u_char highlighted;
    u_char unselectable;
    u_char buttonId;
    u_char rowIcon;
    u_char fontColor;
    u_char selected;
    u_char material;
    u_char outsetIcon;
    u_short itemPage;
    u_short count;
    u_short max;
    short x;
    short y;
    short targetPosition;
    short targetY;
    char text[32];
    char* subText;
} vs_MenuItem;

enum vs_menuId {
    vsMenuIdMain = 0,
    vsMenuIdMagic = 1,
    vsMenuIdBreakArts = 2,
    vsMenuIdBattleAbilities = 3,
    vsMenuIdItems = 4,
    vsMenuIdStatus = 5,
    vsMenuIdMap = 6,
    vsMenuIdData = 7,
    vsMenuIdOptions = 8,
    vsMenuIdScore = 9,
    vsMenuIdQuickManual = 10,
    vsMenuIdLoot = 12,
    vsMenuIdSetup = 13,
    vsMenuIdContainer = 14,
    vsMenuIdMenuF = 15,
    vsMenuIdClosing = 0x1F,
    vsMenuIdClosed = 0x3F,
    vsMenuIdFromMainMenu = 0x40
};

typedef struct {
    enum vs_menuId currentMenu : 8;
    char returnState;
    char resumeState;
    char loading;
    vs_CdQueueSlot* cdQueue;
} vs_MenuState;

typedef struct {
    u_int unk0_0 : 4;
    u_int unk0_4 : 2;
    u_int flip : 2;
    u_int shape : 4;
    u_int tail : 4;
    u_int arrowAnimFrame : 8;
    u_int speakerActor : 6;
    u_int done : 1;
    u_int unk0_31 : 1;
} TextBox_fields;

typedef struct {
    TextBox_fields unk0;
    short unk4;
    short unk6;
    char* string;
    u_short speed;
    u_short prevChunksPrinted;
    short xIndent;
    short yIndent;
    short x;
    short y;
    short centerX;
    short centerY;
    short state;
    u_char brightness;
    u_char unk1F;
    char charsPerLine;
    char lineCount;
    char animationDuration;
    char unk23;
    short unk24;
    short unk26;
    short unk28;
    short unk2A;
    short unk2C;
    short speakerAnimation;
} vs_TextBox;

typedef struct {
    char cursorMemories[0xB2];
    char unkB2[0x40];
} D_800F4EE8_t;

typedef struct {
    u_int roomId : 9;
    u_int tileX : 5;
    u_int tileZ : 5;
    u_int mpCost : 13;
} vs_TeleportDestination;

enum vs_menuResultState {
    menuResultStateIdle,
    menuResultStateOpen,
    menuResultStateReady,
};

enum vs_menuResult {
    menuResultNone = 0,
    menuResultArt = 6,
    menuResultMagic = 7,
    menuResultItem = 8,
    menuResultTeleport = 10,
};

typedef struct {
    short state;
    short result;
    union {
        vs_TeleportDestination teleport;
        struct {
            u_short actionId;
            u_short itemId;
        } item;
        int value;
    } params;
} vs_MenuResult;

typedef struct {
    int integers[10];
    char* strings[10];
} PrintfArgs;

int vs_battle_setTextBox(int, char*);
char* vs_battle_printf(char*, char*);

enum rawTextControl {
    rawTextAlignRight = '#',
    rawTextAlignCenter = '$',
    rawTextKern = '['
};

/**
 * Renders ASCII text and chains it to the provided OT.
 */
void vs_battle_renderTextRawColor(char const* text, int xy, int color, u_long* nextPrim);
/**
 * Same as vs_battle_renderTextRawColor, except color is predefined as gray midpoint
 * (0x808080).
 */
void vs_battle_renderTextRaw(char const* text, int xy, void* nextPrim);
/**
 * Renders a glyph from the font table at the specified location.
 * @return Glyph width
 */
int vs_battle_printVariableWidthFontChar(u_int glyphId, int x, int y, u_long* ot);
void vs_battle_setFontStyle(int arg0);
int vs_battle_loadMenuPrg(int arg0);

enum informationTextBoxHeader {
    informationTextBoxHeaderNone,
    informationTextBoxHeaderCaution,
    informationTextBoxHeaderInformation,
    informationTextBoxHeaderCheck
};

/**
 * Initializes textbox ID 7
 */
void vs_battle_initInformationTextBox(enum informationTextBoxHeader flags);
/**
 * Lerps between two predefined colors, used for menu item backgrounds.
 *
 * @param gradient Lerp weight from 0-8
 * @param colorIndex Valid indices are 0-8, 16, and 24
 */
int vs_battle_uiGradientStop(u_int gradient, u_int colorIndex, int brightness);
/**
 * Gets menu row element.
 */
vs_MenuItem* vs_battle_getMenuItem(int row);
/**
 * Initializes a menu row element.
 *
 * @return The populated row.
 */
vs_MenuItem* vs_battle_setMenuItem(
    int row, int x, int y, int w, int backgroundColor, char const* text);
void vs_battle_renderMenuItem(vs_MenuItem*);
int func_800C930C(int);
/**
 * Renders a digit or symbol from the battle digits.
 *
 * @param font 0 = small, 1 = large, 2 = symbols
 * @param before Can be NULL, in which case the pointer at (scratchpad + 4)[1] is used.
 * @return The position immediately to the left of the rendered value.
 */
int vs_battle_renderValue(int font, int xy, int value, u_long* before);
/**
 * Renders HP / MP / Risk bars
 */
void vs_battle_renderStatBar(int colorIndex, int w, u_long* before, int xy);
/**
 * Retrieves the status effects currently applied.
 *
 * @return Packed bits.
 */
int vs_battle_getStatusFlags(vs_ActorStats*);
int vs_battle_getLimbStatus(vs_UiEquipment_limb*);
/**
 * Determines whether the selected spell class is available
 *
 * @param spellClass Class from 0-3
 * @return Bool
 */
int vs_battle_isSpellClassUnlocked(int spellClass);
int vs_battle_chainAbilitiesUnlocked(int);
void func_800CB654(int);
void vs_battle_rMemzero(void* arg0, int arg1);
void vs_battle_rMemcpy(void* dest, void const* src, int size);
/**
 * Converts the lowest decimal digit to BCD.
 *
 * @return Packed value
 * - Bits 0-3: Lowest decimal digit from 0-9
 * - Bits 4+: value / 10
 */
int vs_battle_toBCD(int value);
int vs_battle_drawCursor(int animStep, int position);
u_int vs_battle_getRandBits(int value);
void vs_battle_addTile(u_long* before, int rgb0, int xy, int wh);
void vs_battle_insertTpage(int arg0, u_long* arg1);
vs_TextBox* vs_battle_getTextBox(int arg0);
void vs_battle_initTextBox(
    int id, int flags, int x, int y, int w, int h, int centerX, int centerY);
int vs_battle_dismissTextBox(int);
void vs_battle_insertTpage(int, u_long*);
void vs_battle_renderImage(int xy, void* buffer, int wh);
int vs_battle_getTextLineLength(char* str);
extern u_short vs_battle_menuStrings[];
extern char* vs_battle_limbNames[];
extern char vs_battle_characterWidths[];
extern u_short vs_battle_statusStrings[];
extern u_short vs_battle_doorStrings[];
extern char vs_battle_keyStrings[][24];
extern char D_800EB9AE;
extern char D_800EB9AF;
extern int D_800EB9B0;
extern vs_LootListNode* D_800EB9C4;
extern vs_Loot* D_800EB9C8;
extern vs_MenuItem* vs_battle_menuItems;
extern u_char vs_battle_rowAnimationSteps[];
extern int D_800EBBEC[];
extern char D_800EBBFC[];
extern u_char D_800EBC00[];
extern u_short vs_battle_statusIconTexOffsets[];
extern u_int D_800EBC54[];
extern char vs_battle_animationIndices[];
extern u_char vs_battle_warlockSpellIds[18];
extern u_char vs_battle_shamanSpellIds[6];
extern u_char vs_battle_sorcererSpellIds[18];
extern u_char vs_battle_enchanterSpellIds[8];
extern char vs_battle_cursorBrightnessAnimation[];
extern char vs_battle_chainAbilityOffsets[];
extern char vs_battle_defenseAbilityOffsets[];
void vs_battle_copyAligned(void* dst, const void* src, int numBytes);
void vs_battle_memcpy(void* dst, const void* src, int numBytes);
/**
 * Same as vs_battle_setSpriteDefaultTexPage, but the next
 * chained primitive is read from 0x1F800008 and
 * brightness is set to midpoint (0x80) and transparency is disabled.
 *
 * @return Primitive pointer at 0x1F800000
 */
u_long* vs_battle_setSpriteDefault(int wh, int xy);
/**
 * Same as vs_battle_setSprite, but presets the
 * texpage command to 0xE100000C i.e. x offset 768
 *
 * @return Primitive pointer at 0x1F800000
 */
u_long* vs_battle_setSpriteDefaultTexPage(
    int brightnessTransparency, int xy, int wh, u_long* nextPrim);
/**
 * Initializes a texpage command to the OT at 0x1F800000.
 * Actual 0xE1 command must be set by caller at return[1].
 *
 * @param brightnessTransparency Packed value
 * - Bits 0-7: Brightness
 * - Bit 8: Transparency
 * @return Primitive pointer at 0x1F800000
 */
u_long* vs_battle_setSprite(int brightnessTransparency, int xy, int wh, u_long* nextPrim);
/**
 * Plays SFX ID 7
 */
void vs_battle_playInvalidSfx(void);
/**
 * Plays SFX ID 6
 */
void vs_battle_playMenuLeaveSfx(void);
/**
 * Plays SFX ID 5
 */
void vs_battle_playMenuSelectSfx(void);
/**
 * Plays SFX ID 4
 */
void vs_battle_playMenuChangeSfx(void);
void vs_battle_playSfx10(void);

int vs_battle_mapStickDeadZone(int);

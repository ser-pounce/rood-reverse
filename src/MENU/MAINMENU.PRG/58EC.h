#pragma once
#include "src/BATTLE/BATTLE.PRG/5BF94.h"

typedef struct {
    char name[28];
    int menuRowFlags;
    char description[96];
} ItemsText;

enum vs_mainMenu_actionsMenuActions { actionMenuDiscard = 4, actionMenuSort = 45 };

/**
 * Adds rows to the actions menu.
 *
 * @param count High byte indicates the starting offset when there are more than 7
 * actions.
 * @param subMenuId An identifier used for some conditional logic and managing cursor
 * memory.
 */
void vs_mainMenu_addMenuActions(
    int count, int subMenuId, char const* menuText[], int rowTypes[]);

/**
 * Returns the currently highlighted action.
 */
int vs_mainMenu_getSelectedAction(void);

/**
 * Determines both whether the top level action menu has finished cleaning up, and
 * retrieves the selected action.
 *
 * @return The selected action if the main action menu hs finished cleanup, -1 otherwise.
 */
int vs_mainMenu_actionInputProcessed(void);

/**
 * Updates the action menu.
 */
void vs_mainMenu_renderItemActionMenu(void);

/**
 * Prints the selected rows' description to information box if the present.
 *
 * @param actionMenuState Function does nothing if this is < 16.
 */
void vs_mainMenu_printInformation(int sourceRow, int actionMenuState);

enum vs_mainMenu_menuCommands {
    menuActionNone,
    menuActionCommand,
    menuActionMenu,
    menuActionNum,
    menuActionWarning,
    menuActionHelp,
    menuActionInfo
};

/**
 * Sets the text at the very top of the menu.
 */
void vs_mainMenu_setMenuCommand(enum vs_mainMenu_menuCommands action);

/**
 * Controls whether the background fades in or out.
 *
 * @param fadeState 0 == fade in, fade out otherwise.
 */
void vs_mainMenu_toggleBackgroundFade(int fadeState);

/**
 * Removes the menu row.
 */
void vs_mainMenu_deactivateMenuItem(int row);

/**
 * Dismisses text box ID 7, used for the information
 * display at the bottom of the screen.
 */
void vs_mainMenu_dismissInformationBox(void);

/**
 * Initializes text box ID 7, used for the information
 * display at the bottom of the screen.
 */
void vs_mainMenu_initInformationBox(void);

/**
 * Copies the text to display in the info box.
 */
void vs_mainmenu_setInformationMessage(char const* message);

enum vs_mainMenu_buttonIDs {
    buttonIdTriangle,
    buttonIdSquare,
    buttonIdCircle,
    buttonIdCross,
    buttonIdL1,
    buttonIdR1,
    buttonIdL2,
    buttonIdR2
};

/**
 * Renders a well-known button.
 *
 * @param before Can be set to null, in which case prepends to
 * the OT at 0x1F800008.
 */
void vs_mainmenu_renderButton(
    enum vs_mainMenu_buttonIDs buttonId, int x, int y, u_long* before);

/**
 * Renders the cursor at the specified location and with the
 * provided animation step (essentially mapped to a brightness value).
 * Cursor color is set by assigning to `vs_mainMenu_cursorColor`.
 *
 * @return The next animation step.
 */
int vs_mainMenu_renderCursor(u_int animStep, int xy);

/**
 * Renders the provided value.
 */
int vs_mainMenu_renderIntColor(int value, int xy, int color, u_long* before);

enum vs_mainMenu_icons {
    mainMenuIconGripBase = 10,
    mainMenuIconArmorBase = 14,
    mainMenuIconShield = 15,
    mainMenuIconGem = 22
};

/**
 * Renders a well-known icon at the specified point.
 *
 * @param icon Packed value:
 *
 * - Bits 0-7: Icon id
 *
 * - Bit 8: Toggle low / high brightness
 *
 * - Bits 16-17: Scrollable indicator
 */
void vs_mainMenu_renderMenuRowIcon(int icon, int x, int y);

enum actionCostSlot { actionCostValue, actionCostLabel };

/**
 * Populates one of two elements for displaying action costs.
 *
 * @param slot The element to populate: the cost type label or its value.
 * @param disabled Displays value in gray.
 */
void vs_mainmenu_setActionCost(
    enum actionCostSlot slot, char const* text, int xOffset, int disabled);

/**
 * Renders the brownish, chisel-shaped background used behind command buttons.
 */
void vs_mainmenu_renderButtonBackground(int x, int y, int w, int h);

/**
 * Sets the background rendering position within the OT.
 *
 * @param otOffset Generally small negative values when fading out (-2, -4),
 * and large values when fading in (2046 / 2047). Positive values also disable
 * the limb status indicator.
 */
void vs_mainMenu_setBackgroundRenderPriority(int otOffset, int brightness);

/**
 * Unpacks the RLE buffer and stores it in VRAM.
 */
void vs_mainMenu_unpackMenubg(u_int* buf);

/**
 * Submenu ids, used to index the cursor memory and to select the menu level data.
 */
enum vsSubmenu {
    vsSubmenuMap = 0,
    vsSubmenuScore = 1,
    vsSubmenuManual = 2,
    vsSubmenuMagic = 5,
    vsSubmenuWarlockLevel,
    vsSubmenuWarlock,
    vsSubmenuShaman,
    vsSubmenuSorcerer,
    vsSubmenuEnchanter,
    vsSubmenuTeleport,
    vsSubmenuBreakArtsBase,
    vsSubmenuWeaponTypes = 22,
    vsSubmenuBattleAbilities,
    vsSubmenuChainAbilities,
    vsSubmenuDefenseAbilities,
    vsSubmenuUnlockAbilityType,
    vsSubmenuUnlockChain,
    vsSubmenuUnlockDefense,
    vsSubmenuItemCategory,
    vsSubmenuItemListBase,
    vsSubmenuEquip = 52,
    vsSubmenuWorkshop,
    vsSubmenuAttachGemsTop,
    vsSubmenuAttachGemsBase,
    vsSubmenuDisassembleTop = 57,
    vsSubmenuDisassembleBase,
    vsSubmenuRenameWeapon = 60,
    vsSubmenuCombineTop,
    vsSubmenuStatusLimb = 65,
    vsSubmenuStatusEquipment,
    vsSubmenuData,
    vsSubmenuDataFiles,
    vsSubmenuOptions,
    vsSubmenuOptionSimpleMap,
    vsSubmenuOptionAbilityTiming,
    vsSubmenuOptionWeaponStatus,
    vsSubmenuOptionArmorStatus,
    vsSubmenuOptionCursorMemory,
    vsSubmenuOptionInformation,
    vsSubmenuOptionPuzzleMode,
    vsSubmenuOptionSound,
    vsSubmenuOptionVibration,
    vsSubmenuTransferTop,
    vsSubmenuTransferCategory,
    vsSubmenuTransferItemListBase
};

#define vsSubmenuBreakArts(weaponType) (vsSubmenuBreakArtsBase + (weaponType) - 1)
#define vsSubmenuItemList(category) (vsSubmenuItemListBase + (category))
#define vsSubmenuAttachGems(isShield) (vsSubmenuAttachGemsBase + (isShield))
#define vsSubmenuDisassemble(isShield) (vsSubmenuDisassembleBase + (isShield))
#define vsSubmenuTransferItemList(category) \
    (vsSubmenuTransferItemListBase + (category))

#define menuVisibleRows(level) (10 - (level))

/**
 * Packs the rowInfo argument of vs_mainmenu_setMenuRows.
 *
 * @param id Submenu identifier, indexes the cursor memory.
 * @param level Menu level, 0-2. The rows are the menu items starting at
 * level * menuItemsPerLevel.
 * @param extraWidth Widens each row to the left by this many pixels.
 */
#define menuRowInfo(id, level, extraWidth) \
    (((extraWidth) << 12) | ((level) << 8) | (id))

#define menuRowIcon(id) ((id) << 26)

enum {
    menuRowIconShield = menuRowIcon(mainMenuIconShield),
    menuRowIconGem = menuRowIcon(mainMenuIconGem)
};

enum vs_mainMenu_rowTypeFlags {
    rowTypeDisabled = 1,
    rowTypeSecondary = 2,
    rowTypeEmphasized = 4,
    rowTypeSelected = 8,
};

/**
 * Initialises multiple menu rows
 *
 * @param rowCount
 * @param rowInfo Packed values, see menuRowInfo
 * - Bits 0-7: Submenu identifier for cursor history
 * - Bits 8-11: Menu level
 * - Bits 12+: Extra row width in pixels
 * @param strings Pairs of strings for the menu and info text box.
 * @param rowTypes Packed row style flags.
 */
void vs_mainmenu_setMenuRows(
    int rowCount, int rowInfo, char const* strings[], int rowTypes[]);

/**
 * Stores the currently selected row for later cursor retrieval.
 *
 * @return Packed value:
 *
 * - Bits 0-7: The absolute row offset.
 *
 * - Bits 8-15: The row's identifer.
 */
int vs_mainMenu_storeCursor(void);

/**
 * Retrieve absolute row confirmed by the user.
 */
int vs_mainMenu_getConfirmedRow(void);

enum vs_mainMenu_menuSelection {
    menuSelectionConfirm,
    menuSelectionCancel = -1,
    menuSelectionQuit = -2
};

/**
 * Retrieve currently selected row.
 *
 * @return The relative row, or -1 if menu cleanup is still ongoing.
 */
int vs_mainmenu_getSelectedRow(void);

/**
 * Renders the item rows and manages user input.
 */
void vs_mainMenu_renderItemsList(void);

/**
 * Draws `character` at the specified offset, intended for row labels.
 *
 * @return The x position immediately after the rendered character.
 */
int vs_mainMenu_renderRowLabel(
    u_int character, int x, vs_MenuItem* menuItem, u_long* before);

/**
 * Renders the tab navigation arrows, e.g. in the inventory, container,
 * or status menus.
 *
 * @param mode 0 == intended for item category navigation,
 * renders arrows only. 1 == Renders the arrows at the top
 * right of the screen, adding "L1/R1" prompts next to them.
 */
void vs_mainMenu_renderTabNavigation(int mode);

/**
 * Controls whether the purple action cost elements are rendered.
 */
extern char vs_mainMenu_displayActionCost;

/**
 * Increments while appending actions to the command menu.
 * Values of 16+ indicate that the menu has finished rendering.
 */
extern char vs_mainMenu_actionMenuState;

/**
 * 0 for regular orange cursor, 1 for teal.
 */
extern char vs_mainMenu_cursorColor;

/**
 * Setting to 1 disables rendering the menu rows on the right.
 */
extern char vs_mainMenu_hideMenu;

/**
 * Can be polled to determine whether the background is
 * fully faded out or int.
 */
extern int vs_mainMenu_backgroundFadeStep;

/**
 * Increments while appending items to the items list.
 * Values of 16+ indicate that the list has finished rendering.
 */
extern char vs_mainMenu_itemsListRow;

/**
 * Freezes the tab arrow animation and sets their color to teal.
 */
extern char vs_mainMenu_freezeTabArrows;

enum vs_mainMenu_statusUiIds {
    statusUiPp,
    statusUiDp,
    statusUistatPageFirstElement,
    statusUistatPageLastElement = 8,
    statusUiPrincipleItem,
    statusUiRange = 16,
    statusUiRisk,
    statusUiStr,
    statusUiInt,
    statusUiAgi,
};

enum vs_mainMenu_statPage {
    statPageClass,
    statPageAffinity,
    statPageType,
    statPageNone,
};

// Avoids breaking .bss order
#ifndef VS_58EC_INCLUDE
extern char rangeRiskData[8];
extern short D_80102488[4];

/**
 * memzero'd but otherwise seems to be unused.
 */
extern char D_80102490[8];

extern short D_80102498[4];

/**
 * Holds the ID of the item in the current status view.
 */
extern char vs_mainMenu_currentStatusViewItem;

/**
 * For whatever reason the text for MENUC is loaded with ITEMNAME and
 * ITEMHELP and is available to all modules.
 */
extern u_short* vs_mainMenu_menu12Text;

/**
 * Stores the basic stats for display at the bottom right of the UI.
 */
extern short vs_mainMenu_strIntAgi[8];

/**
 * Holds the ID of the current cursor position on the status view.
 */
extern u_char vs_mainMenu_selectedStatusViewElement;

/**
 * Which stat page is currently active.
 */
extern char vs_mainMenu_itemStatPage;

/**
 * Holds the values for class / affinity / type
 * Format is as follows but the actual data is accessed
 * as a flat array.
 *
 * struct vs_mainMenu_equipmentStats_t {
 *   vs_ClassAffinityCurrent classAffinityCurrent;
 *   short types[4];
 *   short damageType;
 *   short unk4A[11];
 *   vs_ClassAffinityBaseline classAffinityBaseline;
 * };
 */
extern short vs_mainMenu_equipmentStats[64];

/**
 * Exposes the text table imported from ITEMHELP.BIN
 */
extern u_short* vs_mainMenu_itemHelp;

/**
 * Controls which of the class / affinity / type pages are accessible.
 */
extern char vs_mainMenu_enabledStatPages;

/**
 * Flags that determine which of the UI elements shoud be rendered.
 */
extern char vs_mainMenu_equipmentSubtype;

/**
 * Purpose unclear, seems to be related to an unused game setting.
 */
extern char vs_mainMenu_containerEmptyBackup;
#endif

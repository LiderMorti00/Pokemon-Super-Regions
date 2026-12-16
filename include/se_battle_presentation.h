#ifndef GUARD_SE_BATTLE_PRESENTATION_H
#define GUARD_SE_BATTLE_PRESENTATION_H

#include "battle_bg.h"
#include "constants/map_types.h"

#define SE_BATTLE_TYPE_BADGE_SHADOW_COLOR 4
#define SE_BATTLE_FRAME_PALETTE 14
#define SE_BATTLE_EFFECTIVENESS_PALETTE 15
#define SE_BATTLE_EFFECTIVENESS_RED 1
#define SE_BATTLE_EFFECTIVENESS_GREEN 2
#define SE_BATTLE_MESSAGE_FILL_COLOR 6

struct SEBattleBackdrop
{
    struct BattleBackground background;
    const u16 *palette;
    bool32 keepInOverworldFog;
};

const struct SEBattleBackdrop *SE_GetBattleBackdrop(u16 environment, u16 map, enum MapType mapType);
bool32 SE_UseBattleCommandButtons(void);
void SE_LoadBattleMenuGfx(void);
bool32 SE_DrawBattleMoveDescriptionFrame(void);
void SE_CommitBattleButtonPalettes(void);
void SE_DrawBattleCommandButtons(u8 selected);
bool32 SE_DrawBattleActionPrompt(void);
void SE_SetBattleMoveCard(u8 slot, enum Type type);
void SE_SetBattleMoveTypeBadge(enum Type type);
bool32 SE_HighlightBattleMoveCard(u8 selected);
bool32 SE_DrawBattleMovePanel(u8 windowId);

#endif

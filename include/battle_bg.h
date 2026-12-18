#ifndef GUARD_BATTLE_BG_H
#define GUARD_BATTLE_BG_H

// BG palette banks used by the scenery, separate from the battle text windows.
#define BATTLE_SCENERY_PALETTES ((1 << 2) | (1 << 3) | (1 << 4))

struct BattleBackground
{
    const void *tileset;
    const void *tilemap;
};

struct BattleBackgroundEntry
{
    const void *tileset;
    const void *tilemap;
};

void BattleInitBgsAndWindows(void);
void InitBattleBgsVideo(void);
void LoadBattleMenuWindowGfx(void);
void DrawMainBattleBackground(void);
void LoadBattleTextboxAndBackground(void);
void InitLinkBattleVsScreen(u8 taskId);
void DrawBattleEntryBackground(void);
bool32 BattleIntroScrollsBackdrop(void);
bool8 LoadChosenBattleElement(u8 caseId);
void DrawTerrainTypeBattleBackground(void);

#endif // GUARD_BATTLE_BG_H

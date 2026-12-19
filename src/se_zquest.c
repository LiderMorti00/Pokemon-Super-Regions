#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "regions.h"
#include "item.h"
#include "pokemon.h"
#include "battle.h"
#include "battle_main.h"
#include "move.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/metatile_labels.h"
#include "constants/moves.h"
#include "constants/pokemon.h"

// Super Emerald: Kukui and Burnet's expedition in Sevii (Z-Moves).

void SE_ZQ_UpdateKiaweVents(void)
{
    static const struct Coords16 vents[] = {{6, 14}, {12, 13}, {8, 13}};
    u16 lit = FlagGet(FLAG_SE_ZQ_KIAWE_LIT) ? ARRAY_COUNT(vents) : VarGet(VAR_TEMP_4);

    for (u32 i = 0; i < ARRAY_COUNT(vents); i++)
    {
        s32 x = vents[i].x + MAP_OFFSET;
        s32 y = vents[i].y + MAP_OFFSET;
        u16 tile = i < lit ? METATILE_SeviiIslands123_LitFireVent : METATILE_SeviiIslands123_FireVent;
        MapGridSetMetatileIdAt(x, y, tile | PACK_COLLISION(MapGridGetCollisionAt(x, y)));
    }
}

static const u16 sPrimaCrystals[] = {ITEM_NORMALIUM_Z, ITEM_FIRIUM_Z, ITEM_ROCKIUM_Z};
static const u16 sPrimaFlags[] = {FLAG_SE_ZC_PRIMA_NORMALIUM, FLAG_SE_ZC_PRIMA_FIRIUM, FLAG_SE_ZC_PRIMA_ROCKIUM};
static const u8 sPrimaTypes[] = {TYPE_NORMAL, TYPE_FIRE, TYPE_ROCK};

// Damaging moves of a type known by the party (Eggs left out)
static u32 CountPartyMovesOfType(u32 type)
{
    u32 i, j, count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + j);
            if (move != MOVE_NONE && GetMoveType(move) == type && !IsBattleMoveStatus(move))
                count++;
        }
    }
    return count;
}

// Kukui's gift: of the three One Island crystals, the one that suits the party best (Normal on a tie).
// Out: VAR_RESULT = item, also kept in VAR_SE_ZQ_KUKUI_CRYSTAL; its "One Island" flag is set.
void SE_ZQ_ChooseKukuiCrystal(void)
{
    u32 i, best = ARRAY_COUNT(sPrimaCrystals), bestCount = 0;

    // Fire and Rock first when the party has moves of them (Normal moves are everywhere);
    // crystals already found on Mt. Ember are skipped
    for (i = 1; i < ARRAY_COUNT(sPrimaCrystals); i++)
    {
        u32 count = CountPartyMovesOfType(sPrimaTypes[i]);
        if (!FlagGet(sPrimaFlags[i]) && count > bestCount)
        {
            best = i;
            bestCount = count;
        }
    }
    for (i = 0; best == ARRAY_COUNT(sPrimaCrystals) && i < ARRAY_COUNT(sPrimaCrystals); i++)
    {
        if (!FlagGet(sPrimaFlags[i]))
            best = i;
    }
    if (best == ARRAY_COUNT(sPrimaCrystals))
        best = 0; // cannot happen: three sources for three crystals
    FlagSet(sPrimaFlags[best]);
    VarSet(VAR_SE_ZQ_KUKUI_CRYSTAL, sPrimaCrystals[best]);
    gSpecialVar_Result = sPrimaCrystals[best];
}

// The other two One Island sources (Mt. Ember's item ball and Olivia's trial).
// In: VAR_0x8004 = preferred crystal. Out: VAR_RESULT = that crystal if still missing, else the
// first one still missing (ITEM_NONE if the three are taken). Nothing is marked: the script calls
// SE_ZQ_MarkPrimaCrystal once the crystal is in the Bag.
void SE_ZQ_PickPrimaCrystal(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPrimaCrystals); i++)
    {
        if (sPrimaCrystals[i] == gSpecialVar_0x8004 && !FlagGet(sPrimaFlags[i]))
        {
            gSpecialVar_Result = sPrimaCrystals[i];
            return;
        }
    }
    for (i = 0; i < ARRAY_COUNT(sPrimaCrystals); i++)
    {
        if (!FlagGet(sPrimaFlags[i]))
        {
            gSpecialVar_Result = sPrimaCrystals[i];
            return;
        }
    }
    gSpecialVar_Result = ITEM_NONE;
}

// In: VAR_0x8004 = a One Island crystal just received
void SE_ZQ_MarkPrimaCrystal(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPrimaCrystals); i++)
        if (sPrimaCrystals[i] == gSpecialVar_0x8004)
            FlagSet(sPrimaFlags[i]);
}

// Hau's practice needs the ring and a usable move matching a held type Z-Crystal.
// VAR_RESULT: 0 no held crystal, 1 ready, 2 no matching move, 3 no ring, 4 needs recovery.
void SE_ZQ_CheckPractice(void)
{
    u32 i, j;
    bool32 holding = FALSE, needsRecovery = FALSE;

    if (!CheckBagHasItem(ITEM_Z_POWER_RING, 1))
    {
        gSpecialVar_Result = 3;
        return;
    }

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);
        u32 type;

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (GetItemHoldEffect(item) != HOLD_EFFECT_Z_CRYSTAL || GetItemSecondaryId(item) >= NUMBER_OF_MON_TYPES)
            continue;
        holding = TRUE;
        type = GetItemSecondaryId(item);
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + j);
            if (move == MOVE_NONE || GetMoveType(move) != type)
                continue;
            if (GetMonData(mon, MON_DATA_HP) != 0 && GetMonData(mon, MON_DATA_PP1 + j) != 0)
            {
                gSpecialVar_Result = 1;
                return;
            }
            needsRecovery = TRUE;
        }
        StringCopy(gStringVar1, gTypesInfo[type].name);
    }
    gSpecialVar_Result = needsRecovery ? 4 : holding ? 2 : 0;
}

// Out: VAR_RESULT = number of trials done (0-7). The first four came with the expedition;
// Ilima, Kiawe and Sophocles joined later (AUDIT pass 39).
void SE_ZQ_CountTrials(void)
{
    gSpecialVar_Result = FlagGet(FLAG_SE_ZQ_TRIAL_MALLOW) + FlagGet(FLAG_SE_ZQ_TRIAL_LANA)
                       + FlagGet(FLAG_SE_ZQ_TRIAL_OLIVIA) + FlagGet(FLAG_SE_ZQ_TRIAL_MINA)
                       + FlagGet(FLAG_SE_ZQ_TRIAL_ILIMA) + FlagGet(FLAG_SE_ZQ_TRIAL_KIAWE)
                       + FlagGet(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
}

// Out: VAR_RESULT = TRUE once Sophocles' three sensors have been checked
void SE_ZQ_SensorsChecked(void)
{
    gSpecialVar_Result = FlagGet(FLAG_SE_ZQ_SOPH_SENSOR_1) && FlagGet(FLAG_SE_ZQ_SOPH_SENSOR_2)
                      && FlagGet(FLAG_SE_ZQ_SOPH_SENSOR_3);
}

// In: VAR_0x8004 = type. Out: VAR_RESULT = TRUE if a party Pokémon knows a damaging move of it.
void SE_ZQ_PartyKnowsMoveType(void)
{
    gSpecialVar_Result = CountPartyMovesOfType(gSpecialVar_0x8004) > 0;
}

// Objects of the expedition (FLAG_SE_ZOBJ_*): TRUE if hidden at this point of the quest.
bool32 SE_ZQ_IsObjectHidden(u16 flagId)
{
    u32 state = VarGet(VAR_SE_ZQ_STATE);

    switch (flagId)
    {
    case FLAG_SE_ZOBJ_HAU_ARRIVAL:
        return state != 0;
    case FLAG_SE_ZOBJ_HAU_HOUSE:
        return state >= 2;
    case FLAG_SE_ZOBJ_HAU_OUTSIDE:
        return state < 2;
    case FLAG_SE_ZOBJ_TRIAL_CAPTAIN:
        return FALSE; // always there; before Kukui's introduction they send the player to One Island
    case FLAG_SE_ZOBJ_LUSAMINE_TOWN:
        return FlagGet(FLAG_SE_ZQ_REPORTED);
    case FLAG_SE_ZOBJ_LUSAMINE_CAPE:
        return !FlagGet(FLAG_SE_ZQ_REPORTED);
    case FLAG_SE_ZOBJ_GLADION:
        return VarGet(VAR_SE_ROCKET_QUEST) < 7;
    case FLAG_SE_ZOBJ_KAHILI:
        return state < 2;
    }
    return FALSE;
}

static bool32 IsExpeditionLegend(u16 flagId)
{
    switch (flagId)
    {
    case FLAG_SE_LEG_TAPU_KOKO:
    case FLAG_SE_LEG_TAPU_LELE:
    case FLAG_SE_LEG_TAPU_BULU:
    case FLAG_SE_LEG_TAPU_FINI:
    case FLAG_SE_LEG_NIHILEGO:
    case FLAG_SE_LEG_BUZZWOLE:
    case FLAG_SE_LEG_PHEROMOSA:
    case FLAG_SE_LEG_XURKITREE:
    case FLAG_SE_LEG_CELESTEELA:
    case FLAG_SE_LEG_KARTANA:
    case FLAG_SE_LEG_GUZZLORD:
    case FLAG_SE_LEG_POIPOLE:
    case FLAG_SE_LEG_NAGANADEL:
    case FLAG_SE_LEG_STAKATAKA:
    case FLAG_SE_LEG_BLACEPHALON:
        return TRUE;
    }
    return FALSE;
}

bool32 SE_ShouldHideLegend(u16 flagId, mapsec_u16_t mapSection)
{
    if (flagId == FLAG_SE_LEG_VICTINI
     && mapSection == MAPSEC_POKEMON_MANSION
     && VarGet(VAR_REGIONS_CAMPAIGN) == REGIONS_CAMPAIGN_KANTO)
        return TRUE;

    if (IsExpeditionLegend(flagId))
        return FlagGet(flagId) || !FlagGet(FLAG_SE_ZQ_REPORTED);

    switch (flagId)
    {
    case FLAG_HIDE_MOLTRES:
        return mapSection == MAPSEC_MT_SILVER
            && (!FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED) || FlagGet(FLAG_FOUGHT_MOLTRES));
    case FLAG_SN_HIDE_REGISTEEL:
        return mapSection == MAPSEC_IRON_RUINS && !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    case FLAG_SN_HIDE_REGIROCK:
        return mapSection == MAPSEC_ROCK_PEAK_RUINS && !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    case FLAG_SE_LEG_ARTICUNO_GALAR:
    case FLAG_SE_LEG_ZAPDOS_GALAR:
    case FLAG_SE_LEG_MOLTRES_GALAR:
        return FlagGet(flagId) || !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    // Mythical and non-legendary Paradox encounters keep their original unlock.
    case FLAG_SE_LEG_VICTINI:
    case FLAG_SE_LEG_KELDEO:
    case FLAG_SE_LEG_MELOETTA:
    case FLAG_SE_LEG_JIRACHI:
    case FLAG_SE_LEG_DIANCIE:
    case FLAG_SE_LEG_HOOPA:
    case FLAG_SE_LEG_VOLCANION:
    case FLAG_SE_LEG_PECHARUNT:
    case FLAG_SE_LEG_ZARUDE:
    case FLAG_SE_LEG_MANAPHY:
    case FLAG_SE_LEG_MARSHADOW:
    case FLAG_SE_LEG_ZERAORA:
    case FLAG_SE_LEG_MAGEARNA:
    case FLAG_SE_LEG_MELTAN:
    case FLAG_SE_LEG_MELMETAL:
    case FLAG_SE_LEG_WALKING_WAKE:
    case FLAG_SE_LEG_IRON_LEAVES:
    case FLAG_SE_LEG_IRON_BOULDER:
    case FLAG_SE_LEG_IRON_CROWN:
    case FLAG_SE_LEG_RAGING_BOLT:
    case FLAG_SE_LEG_GOUGING_FIRE:
        return FlagGet(flagId) || !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    }

    if (flagId < FLAG_SE_LEGENDS_START || flagId > FLAG_SE_LEGENDS_END)
        return FALSE;
    if (FlagGet(flagId))
        return TRUE;

    switch (GetRegionForSectionId(mapSection))
    {
    case REGION_HOENN:
        return !FlagGet(FLAG_SYS_GAME_CLEAR);
    case REGION_JOHTO:
        return !FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED);
    case REGION_KANTO:
        if (GetKantoSubregion(mapSection) == KANTO_SUBREGION_KANTO)
            return !FlagGet(FLAG_SE_KANTO_CHAMPION);
        break;
    default:
        break;
    }
    return !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
}

// A static legend that fled or was knocked out vanishes for now, but
// removeobject also set its flag, which would hide it for good. Clear the flag
// so it is back the next time the map loads.
void SE_LetLastTalkedLegendReturn(void)
{
    u16 flagId = GetObjectEventFlagIdByLocalIdAndMap(gSpecialVar_LastTalked,
                                                     gSaveBlock1Ptr->location.mapNum,
                                                     gSaveBlock1Ptr->location.mapGroup);
    if ((flagId >= FLAG_SE_LEGENDS_START && flagId <= FLAG_SE_LEGENDS_END)
     || (flagId >= FLAG_SE_LEG_ARTICUNO_GALAR && flagId <= FLAG_SE_LEG_MOLTRES_GALAR))
        FlagClear(flagId);
}

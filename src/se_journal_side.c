// Super Emerald: travel journal, Side Quests, Helping People and Activities (see se_journal_data.c).
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "region_map.h"
#include "roamer.h"
#include "string_util.h"
#include "se_journal.h"
#include "constants/items.h"
#include "constants/se_wonder_trade.h"
#include "constants/se_bikes.h"

#define Add SE_Journal_Add
#define SET JOURNAL_SET

u32 SE_WonderTradeFanState(u32 fan);

static void Done(struct JournalEntry *e)
{
    if (e != NULL)
        e->status = JOURNAL_STATUS_DONE;
}

// ---------------------------------------------------------------------------
// SIDE QUESTS
// ---------------------------------------------------------------------------

struct TrialInfo
{
    u16 flag;
    const u8 *place;
    const u8 *text;
};

// Burnet's list order (SE_ZQ_EventScript_ListTrials)
static const struct TrialInfo sTrials[] =
{
    { FLAG_SE_ZQ_TRIAL_KIAWE,     COMPOUND_STRING("SEVII · ONE ISLAND"),   COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Kiawe, on the summit\nof Mt. Ember.") },
    { FLAG_SE_ZQ_TRIAL_SOPHOCLES, COMPOUND_STRING("SEVII · TWO ISLAND"),   COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Sophocles, at Cape\nBrink.") },
    { FLAG_SE_ZQ_TRIAL_MALLOW,    COMPOUND_STRING("SEVII · THREE ISLAND"), COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Mallow, in Berry\nForest.") },
    { FLAG_SE_ZQ_TRIAL_LANA,      COMPOUND_STRING("SEVII · FOUR ISLAND"),  COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Lana, by Icefall Cave.") },
    { FLAG_SE_ZQ_TRIAL_ILIMA,     COMPOUND_STRING("SEVII · FIVE ISLAND"),  COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Ilima, in the town of\nFive Island.") },
    { FLAG_SE_ZQ_TRIAL_OLIVIA,    COMPOUND_STRING("SEVII · SIX ISLAND"),   COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Olivia, in Ruin\nValley.") },
    { FLAG_SE_ZQ_TRIAL_MINA,      COMPOUND_STRING("SEVII · SEVEN ISLAND"), COMPOUND_STRING("Seven trials, in any order. Next on\nBurnet's list: Mina, on Seven Island.") },
};

static void Side_Kukui(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 state = VarGet(VAR_SE_ZQ_STATE);
    u32 i, trials = 0;

    if (state == 0)
        return;
    for (i = 0; i < ARRAY_COUNT(sTrials); i++)
        trials += FlagGet(sTrials[i].flag);
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Kukui's Expedition"));
    if (e == NULL)
        return;
    e->total = 7;
    e->progress = trials;

    if (state == 1)
    {
        SET(e, "SEVII · ONE ISLAND", "Meet Prof. Kukui at his house in One\nIsland Town, west of the Pokémon\nCenter.");
        e->total = 0;
    }
    else if (trials < 7)
    {
        for (i = 0; i < ARRAY_COUNT(sTrials); i++)
        {
            if (!FlagGet(sTrials[i].flag))
            {
                e->place = sTrials[i].place;
                e->text = sTrials[i].text;
                break;
            }
        }
    }
    else if (state < 3 || !FlagGet(FLAG_SE_ZQ_SEVEN_THANKED))
        SET(e, "SEVII · ONE ISLAND", "All seven trials are done. Report to\nBurnet at Kukui's house on One\nIsland.");
    else if (!FlagGet(FLAG_SE_ZQ_KUKUI_BURNET_WON))
        SET(e, "SEVII · ONE ISLAND", "Kukui wants a battle. Talk to him\nat his house on One Island.");
    else
    {
        SET(e, "SEVII ISLANDS", "The expedition's report is filed.\nBurnet still has notes about the\nislands.");
        Done(e);
    }
}

static void Side_Magnolia(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_SE_DMAX_GOT_BAND))
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Magnolia's Research"));
    if (!FlagGet(FLAG_SE_DMAX_HOP_WON))
        SET(e, "SINNOH · BATTLE PARK", "Try Dynamax in a practice battle with\nHop, Magnolia's assistant, in the\nBattle Park of the Fight Area.");
    else if (!FlagGet(FLAG_SE_DMAX_LEON_WON))
        SET(e, "SINNOH · BATTLE PARK", "Leon is waiting for an exhibition\nmatch in the Battle Park.");
    else if (!FlagGet(FLAG_SE_DMAX_LEON_REWARD))
        SET(e, "SINNOH · BATTLE PARK", "Talk to Leon in the Battle Park.");
    else
    {
        SET(e, "SINNOH · BATTLE PARK", "Hop and Leon are always up for\nanother Dynamax battle.");
        Done(e);
    }
}

static void Side_Wally(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_WALLY_QUEST);

    if (stage == 0 && !FlagGet(FLAG_SE_JOHTO_INITIALIZED))
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Wally's Journey"));
    if (stage == 0)
        SET(e, "JOHTO · ECRUTEAK CITY", "Wally left Victory Road to travel.\nLook for him in Ecruteak City.");
    else if (stage == 1)
        SET(e, "KANTO · CELADON CITY", "Wally headed east to Kanto. Look for\nhim in Celadon City.");
    else if (stage == 2 && !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED))
        SET(e, "SINNOH · HEARTHOME CITY", "Wally is in Hearthome City. He wants\nto battle after you win the Sinnoh\nLeague.");
    else if (stage == 2)
        SET(e, "SINNOH · HEARTHOME CITY", "Battle Wally in Hearthome City.");
    else
    {
        SET(e, "HOENN · VERDANTURF TOWN", "Wally went home to Verdanturf Town.");
        Done(e);
    }
}

static void Side_Steven(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_STEVEN_QUEST);

    if (stage == 0)
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Steven's Journey"));
    if (stage == 1)
        SET(e, "KANTO · PEWTER CITY", "Steven went to study stones in\nKanto. Look for him in Pewter City.");
    else if (stage == 2 && !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED))
        SET(e, "SINNOH · OREBURGH CITY", "Steven is in Oreburgh City. He wants\nto battle after you win the Sinnoh\nLeague.");
    else if (stage == 2)
        SET(e, "SINNOH · OREBURGH CITY", "Battle Steven in Oreburgh City.");
    else
    {
        SET(e, "SINNOH · OREBURGH CITY", "You battled Steven, champion to\nchampion.");
        Done(e);
    }
}

static void Side_Geeta(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_SE_TERA_GEETA_MET) && !FlagGet(FLAG_SE_TERA_GEETA_LOST))
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Terastallization"));
    if (!FlagGet(FLAG_SE_TERA_GEETA_MET))
        SET(e, "JOHTO · SAFARI ZONE GATE", "Geeta is waiting for another try at\nthe Johto Safari Zone gate.");
    else
    {
        SET(e, "JOHTO · SAFARI ZONE GATE", "Geeta showed you Terastallization.\nThe Tera Orb stays charged\nbetween battles.");
        Done(e);
    }
}

static void Side_MegaRing(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 state = VarGet(VAR_SE_MEGA_RING_STATE);

    if (state == 0)
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Mega Evolution"));
    if (state == 1)
        SET(e, "HOENN · PETALBURG CITY", "Steven is waiting for you outside the\nPetalburg City Gym.");
    else
    {
        SET(e, "HOENN", "Steven gave you the Mega Ring. Mega\nStones can be found all over Hoenn.");
        Done(e);
    }
}

static void Side_GSBall(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    bool32 placed = FlagGet(FLAG_SE_GS_BALL_PLACED);

    if (!placed && !CheckBagHasItem(ITEM_GS_BALL, 1))
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("The GS Ball"));
    if (FlagGet(FLAG_SE_DONE_CELEBI))
    {
        SET(e, "JOHTO · ILEX FOREST", "The shrine of Ilex Forest is quiet\nagain.");
        Done(e);
    }
    else if (placed)
        SET(e, "JOHTO · ILEX FOREST", "The GS Ball rests in the shrine of\nIlex Forest. Visit the shrine again.");
    else
        SET(e, "JOHTO · ILEX FOREST", "You found a strange GS Ball in the\nRuins of Alph. Take it to the old\nshrine in Ilex Forest.");
}

static void Side_Zinnia(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("The Falling Star"));
    if (FlagGet(FLAG_SE_ZINNIA_EPILOGUE))
    {
        SET(e, "HOENN · BIRTH ISLAND", "Rayquaza destroyed the meteoroid.\nSomething fell toward Birth Island.\nProf. Cozmo knows the way there.");
        Done(e);
    }
    else if (FlagGet(FLAG_SE_ZINNIA_SKY_PILLAR))
        SET(e, "HOENN · MOSSDEEP CITY", "Rayquaza destroyed the meteoroid.\nThe Space Center in Mossdeep City\nmay have news.");
    else if (FlagGet(FLAG_SE_ZINNIA_SPACE_CENTER))
        SET(e, "HOENN · SKY PILLAR", "Zinnia will call Rayquaza from the\ntop of Sky Pillar. Meet her there.");
    else if (FlagGet(FLAG_SE_ZINNIA_MET_FALLS))
        SET(e, "HOENN · MOSSDEEP CITY", "Zinnia warned of a meteoroid heading\nfor Hoenn. Meet her at the Space\nCenter in Mossdeep City.");
    else
        SET(e, "HOENN · METEOR FALLS", "Strange lights were seen over\nMeteor Falls. Someone is waiting\ninside.");
}

static void Side_PrimalOrbs(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    bool32 groudon = FlagGet(FLAG_DEFEATED_GROUDON), kyogre = FlagGet(FLAG_DEFEATED_KYOGRE);

    if (!groudon && !kyogre)
        return;
    e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("The Ancient Orbs"));
    if ((!groudon || FlagGet(FLAG_SE_RECEIVED_RED_ORB)) && (!kyogre || FlagGet(FLAG_SE_RECEIVED_BLUE_ORB)))
    {
        SET(e, "HOENN · MT. PYRE", "The old woman of Mt. Pyre entrusted\nyou with an orb. Its Pokémon returns\nto its true form while holding it.");
        Done(e);
    }
    else
        SET(e, "HOENN · MT. PYRE", "You faced a super-ancient Pokémon.\nThe old woman at the summit of\nMt. Pyre may want to hear about it.");
}

static void Side_ParadoxResearch(struct JournalBuilder *b)
{
    if (!FlagGet(FLAG_SE_TERA_GEETA_REMATCH))
        return;

    struct JournalEntry *e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Geeta's Paradox Research"));
    if (FlagGet(FLAG_SE_GEETA_PARADOX_IRON_TREADS))
    {
        SET(e, "JOHTO · SAFARI ZONE GATE", "You helped Geeta compare Donphan\nwith two different Paradox Pokémon.");
        Done(e);
    }
    else if (FlagGet(FLAG_SE_GEETA_PARADOX_GREAT_TUSK))
        SET(e, "JOHTO · SAFARI ZONE GATE", "Show Geeta a Great Tusk in your\nparty for the next comparison.");
    else
        SET(e, "JOHTO · SAFARI ZONE GATE", "Show Geeta a Donphan in your party.\nShe's back at the Safari Zone gate.");
}

static void Side_SinnohRoamer(struct JournalBuilder *b, enum Species species, u8 *place, const u8 *title)
{
    u16 section = SE_GetSinnohRoamerMapSection(species);
    if (section == MAPSEC_NONE)
        return;

    struct JournalEntry *e = Add(b, JOURNAL_SECTION_SIDE, title);
    if (e == NULL)
        return;

    GetMapName(place, section, 0);
    e->place = place;
    e->text = COMPOUND_STRING("Look for it in the grass on this\nroute. Check again if it moves.");
}

static EWRAM_DATA u8 sMespritPlace[32];
static EWRAM_DATA u8 sCresseliaPlace[32];

void SE_Journal_BuildSide(struct JournalBuilder *b)
{
    Side_MegaRing(b);
    Side_GSBall(b);
    Side_PrimalOrbs(b);
    Side_Zinnia(b);
    Side_Kukui(b);
    Side_Magnolia(b);
    Side_Geeta(b);
    Side_ParadoxResearch(b);
    Side_SinnohRoamer(b, SPECIES_MESPRIT, sMespritPlace, COMPOUND_STRING("Mesprit on the Move"));
    Side_SinnohRoamer(b, SPECIES_CRESSELIA, sCresseliaPlace, COMPOUND_STRING("Cresselia on the Move"));
    Side_Wally(b);
    Side_Steven(b);
}

// ---------------------------------------------------------------------------
// HELPING PEOPLE
// ---------------------------------------------------------------------------

static void Help_MrStone(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_SYS_POKENAV_GET))
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("Mr. Stone's Letter"));
    if (!FlagGet(FLAG_DELIVERED_STEVEN_LETTER))
        SET(e, "HOENN · RUSTBORO CITY", "Mr. Stone, Devon Corp. 3F: Deliver\nhis Letter to Steven in Granite Cave.\nThen report back to him.");
    else if (!FlagGet(FLAG_RECEIVED_EXP_SHARE))
        SET(e, "HOENN · RUSTBORO CITY", "Report back to Mr. Stone on the third\nfloor of Devon Corp. in Rustboro City.");
    else
    {
        SET(e, "HOENN · RUSTBORO CITY", "Mr. Stone thanked you for delivering\nthe Letter.");
        Done(e);
    }
}

static void Help_Wattson(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_GOT_BASEMENT_KEY_FROM_WATTSON))
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("Wattson's Request"));
    if (FlagGet(FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON))
    {
        SET(e, "HOENN · MAUVILLE CITY", "You shut down the generator in New\nMauville for Wattson.");
        Done(e);
    }
    else if (VarGet(VAR_NEW_MAUVILLE_STATE) == 2)
        SET(e, "HOENN · MAUVILLE CITY", "Report back to Wattson in Mauville\nCity.");
    else
        SET(e, "HOENN · NEW MAUVILLE", "Shut down the generator in New\nMauville with the Basement Key. Then\nreport back to Wattson. Surf east\non Route 110 to get there.");
}

static void Help_Moomoo(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 fed = VarGet(VAR_SE_MOOMOO);

    if (!FlagGet(FLAG_SE_JOURNAL_MOOMOO) && fed == 0)
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("The Sick Miltank"));
    if (fed < 7)
    {
        SET(e, "JOHTO · ROUTE 39", "The farm's twins: Moomoo is sick.\nFeed Oran Berries to the Miltank in\nthe Moomoo Farm barn.");
        e->total = 7;
        e->progress = fed;
    }
    else if (fed == 7 || fed == 9)
        SET(e, "JOHTO · ROUTE 39", "Moomoo is healthy again. Talk to the\nfarmer's wife at Moomoo Farm.");
    else
    {
        SET(e, "JOHTO · ROUTE 39", "Moomoo is healthy and the farm sells\nMoomoo Milk again.");
        Done(e);
    }
}

static void Help_MuseumThief(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_THIEF_QUEST);

    if (stage == 0)
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("The Stolen Moon Stone"));
    switch (stage)
    {
    case 1: SET(e, "KANTO · MT. MOON", "The Pewter Museum's curator: Find\nthe thief in the striped shirt. He\nran toward Mt. Moon."); break;
    case 2: SET(e, "KANTO · ROUTE 24", "The thief got away again, north past\nCerulean City."); break;
    case 3:
    case 5: SET(e, "KANTO · PEWTER CITY", "You got the Moon Stone back. Return\nit to the curator of the Pewter\nMuseum."); break;
    default:
        SET(e, "KANTO · PEWTER CITY", "The Moon Stone is back in the Pewter\nMuseum.");
        Done(e);
        break;
    }
}

static void Help_Spirits(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_SPIRIT_QUEST);

    if (stage == 0)
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("Restless Spirits"));
    switch (stage)
    {
    case 1: SET(e, "KANTO · LAVENDER TOWN", "The elder of the Volunteer House:\nHelp the possessed channelers in\nPokémon Tower. The first is on 3F."); break;
    case 2: SET(e, "KANTO · LAVENDER TOWN", "Two channelers are still possessed,\nhigher up in Pokémon Tower."); break;
    case 3: SET(e, "KANTO · LAVENDER TOWN", "One channeler is still possessed, on\nthe top floor of Pokémon Tower."); break;
    case 4:
    case 6:
    case 7: SET(e, "KANTO · LAVENDER TOWN", "The tower is quiet. Tell the elder\nin Lavender's Volunteer Pokémon\nHouse."); break;
    default:
        SET(e, "KANTO · LAVENDER TOWN", "The spirits of Pokémon Tower are at\nrest.");
        Done(e);
        break;
    }
    if (e != NULL && stage >= 1 && stage <= 4)
    {
        e->total = 3;
        e->progress = stage - 1;
    }
}

static const u16 sEeveeFanFlags[] =
{
    FLAG_SE_EEVEE_FAN_VAPOREON, FLAG_SE_EEVEE_FAN_JOLTEON, FLAG_SE_EEVEE_FAN_FLAREON, FLAG_SE_EEVEE_FAN_ESPEON,
    FLAG_SE_EEVEE_FAN_UMBREON, FLAG_SE_EEVEE_FAN_LEAFEON, FLAG_SE_EEVEE_FAN_GLACEON, FLAG_SE_EEVEE_FAN_SYLVEON,
};

static void Help_EeveeFan(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 i, shown = 0;

    for (i = 0; i < ARRAY_COUNT(sEeveeFanFlags); i++)
        shown += FlagGet(sEeveeFanFlags[i]);
    if (!FlagGet(FLAG_SE_JOURNAL_EEVEE_FAN) && shown == 0 && !FlagGet(FLAG_SE_EEVEE_FAN_DONE))
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("The Eevee Fan"));
    if (FlagGet(FLAG_SE_EEVEE_FAN_DONE))
    {
        SET(e, "KANTO · CELADON CITY", "You showed the Eevee fan all eight\nEeveelutions.");
        Done(e);
        return;
    }
    SET(e, "KANTO · CELADON CITY", "A fan in the Celadon Condominiums\nwants to see every Eeveelution.\nBring them in your party.");
    if (e != NULL)
    {
        e->total = 8;
        e->progress = shown;
    }
}

static void Help_Rotom(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!FlagGet(FLAG_SE_JOURNAL_ROTOM) && !FlagGet(FLAG_SE_RECEIVED_ROTOM_CATALOG))
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("The Old Chateau's TV"));
    if (FlagGet(FLAG_SE_RECEIVED_ROTOM_CATALOG))
    {
        SET(e, "SINNOH · OLD CHATEAU", "The collector gave you his Rotom\nCatalog.");
        Done(e);
    }
    else
        SET(e, "SINNOH · OLD CHATEAU", "The collector at the entrance wants\nto see the ghost in the old TV.\nCatch it upstairs and show him.");
}

struct RequestInfo
{
    u16 var;
    u16 metFlag;
    const u8 *title;
    const u8 *place;
    const u8 *asks[3];
};

static const struct RequestInfo sRequests[] =
{
    {
        VAR_SE_REQUEST_JOHTO, FLAG_SE_JOURNAL_REQ_JOHTO, COMPOUND_STRING("Hoenn Pokémon"), COMPOUND_STRING("JOHTO · GOLDENROD CITY"),
        { COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Wingull or a\nPelipper in your party."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Spinda in your\nparty."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see an Absol in your\nparty.") },
    },
    {
        VAR_SE_REQUEST_KANTO, FLAG_SE_JOURNAL_REQ_KANTO, COMPOUND_STRING("Johto Pokémon"), COMPOUND_STRING("KANTO · CELADON CITY"),
        { COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Girafarig or\na Farigiraf in your party."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Sneasel or a\nWeavile in your party."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Mantine or a\nMantyke in your party.") },
    },
    {
        VAR_SE_REQUEST_SINNOH, FLAG_SE_JOURNAL_REQ_SINNOH, COMPOUND_STRING("Kanto Pokémon"), COMPOUND_STRING("SINNOH · HEARTHOME CITY"),
        { COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Tauros in your\nparty."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Kangaskhan in\nyour party."),
          COMPOUND_STRING("The researcher in the Pokémon\nCenter wants to see a Chansey or a\nBlissey in your party.") },
    },
};

static void Help_Requests(struct JournalBuilder *b)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRequests); i++)
    {
        struct JournalEntry *e;
        u32 stage = VarGet(sRequests[i].var);
        if (stage == 0 && !FlagGet(sRequests[i].metFlag))
            continue;
        e = Add(b, JOURNAL_SECTION_HELP, sRequests[i].title);
        if (e == NULL)
            return;
        e->place = sRequests[i].place;
        e->total = 3;
        e->progress = stage > 3 ? 3 : stage;
        if (stage >= 3)
        {
            e->text = COMPOUND_STRING("The researcher has seen all three\nPokémon.");
            e->status = JOURNAL_STATUS_DONE;
        }
        else
            e->text = sRequests[i].asks[stage];
    }
}

static void Help_Rydel(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 v = VarGet(VAR_SE_RYDEL_BIKE);
    bool32 mach = (v & SE_RYDEL_MACH_DONE) != 0, acro = (v & SE_RYDEL_ACRO_DONE) != 0;

    if (!(v & SE_RYDEL_ERRANDS_GIVEN))
        return;
    e = Add(b, JOURNAL_SECTION_HELP, COMPOUND_STRING("Rydel's Errands"));
    if (e == NULL)
        return;
    e->total = 2;
    e->progress = mach + acro;
    if (v & SE_RYDEL_COMBINED_GIVEN)
    {
        SET(e, "HOENN · MAUVILLE CITY", "Rydel gave you the Combined Bike.\nPress A while riding to switch\nbetween Mach and Acro.");
        Done(e);
    }
    else if (mach && acro)
        SET(e, "HOENN · MAUVILLE CITY", "Both errands are done. Report back\nto Rydel at Rydel's Cycles in\nMauville City.");
    else if (!mach)
        SET(e, "HOENN · ROUTE 110", "Rydel, Mauville City: Ride the\nCycling Road on Route 110 in under\na minute on the Mach Bike.");
    else
        SET(e, "HOENN · ROUTE 119", "Rydel, Mauville City: Ride 20 steps\nalong the white rails of Route 119\non the Acro Bike.");
}

void SE_Journal_BuildHelp(struct JournalBuilder *b)
{
    Help_MrStone(b);
    Help_Wattson(b);
    Help_Rydel(b);
    Help_Moomoo(b);
    Help_Requests(b);
    Help_MuseumThief(b);
    Help_Spirits(b);
    Help_EeveeFan(b);
    Help_Rotom(b);
}

// ---------------------------------------------------------------------------
// ACTIVITIES
// ---------------------------------------------------------------------------

static EWRAM_DATA u8 sWonderTradeText[160] = {0};

static const u8 *const sWonderFanTowns[SE_WT_COUNT] =
{
    [SE_WT_SLATEPORT]  = COMPOUND_STRING("Slateport"),
    [SE_WT_GOLDENROD]  = COMPOUND_STRING("Goldenrod"),
    [SE_WT_VERMILION]  = COMPOUND_STRING("Vermilion"),
    [SE_WT_ONE_ISLAND] = COMPOUND_STRING("One Island"),
    [SE_WT_JUBILIFE]   = COMPOUND_STRING("Jubilife"),
};

static void Activity_WonderTrade(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 i, ready = 0, open = 0;
    u8 *str;

    if (!FlagGet(FLAG_SE_JOURNAL_WONDER_TRADE) && (VarGet(VAR_SE_WT_FLAGS) & 0x1F) == 0)
        return;
    e = Add(b, JOURNAL_SECTION_ACTIVITIES, COMPOUND_STRING("Wonder Trade"));
    if (e == NULL)
        return;
    e->place = COMPOUND_STRING("POKéMON CENTERS");
    str = StringCopy(sWonderTradeText, COMPOUND_STRING("Wonder Pokéfans trade once a day.\nReady now: "));
    for (i = 0; i < SE_WT_COUNT; i++)
    {
        u32 state = SE_WonderTradeFanState(i);
        if (state == SE_WT_STATE_LOCKED)
            continue;
        open++;
        if (state != SE_WT_STATE_READY)
            continue;
        if (ready == 2)
            str = StringCopy(str, COMPOUND_STRING(",\n"));
        else if (ready != 0)
            str = StringCopy(str, COMPOUND_STRING(", "));
        str = StringCopy(str, sWonderFanTowns[i]);
        ready++;
    }
    if (ready == 0)
        StringCopy(str, COMPOUND_STRING("none. Come back\ntomorrow."));
    else
        StringCopy(str, COMPOUND_STRING("."));
    e->text = sWonderTradeText;
    if (open == 0)
        e->status = JOURNAL_STATUS_DISCOVERED;
}

static void Activity(struct JournalBuilder *b, const u8 *title, const u8 *place, const u8 *text, bool32 known, bool32 open)
{
    struct JournalEntry *e;
    if (!known)
        return;
    e = Add(b, JOURNAL_SECTION_ACTIVITIES, title);
    if (e == NULL)
        return;
    e->place = place;
    e->text = text;
    if (!open)
        e->status = JOURNAL_STATUS_DISCOVERED;
}

static void BuildTrickHouseActivity(struct JournalBuilder *b)
{
    // Match the unlocks in Route110_TrickHouseEntrance_EventScript_CheckReadyForNextPuzzle.
    static const u16 sPuzzleUnlockFlags[] =
    {
        0, FLAG_BADGE03_GET, FLAG_BADGE04_GET, FLAG_BADGE05_GET,
        FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET, FLAG_SYS_GAME_CLEAR
    };
    struct JournalEntry *e;
    u16 completed = VarGet(VAR_TRICK_HOUSE_LEVEL);
    bool32 prizePending = VarGet(VAR_TRICK_HOUSE_PRIZE_PICKUP) != 0;

    if (!FlagGet(FLAG_VISITED_MAUVILLE_CITY) && !FlagGet(FLAG_LANDMARK_TRICK_HOUSE))
        return;

    e = Add(b, JOURNAL_SECTION_ACTIVITIES, COMPOUND_STRING("Trick House"));
    if (e == NULL)
        return;

    e->place = COMPOUND_STRING("HOENN · ROUTE 110");
    if (prizePending)
    {
        e->text = COMPOUND_STRING("You have a reward to collect at the\nTrick House on Route 110.");
    }
    else if (completed >= ARRAY_COUNT(sPuzzleUnlockFlags))
    {
        e->text = COMPOUND_STRING("You solved all eight Trick House\npuzzles. Check the entrance for\nany unclaimed tent rewards.");
        Done(e);
    }
    else if (completed == 0 || FlagGet(sPuzzleUnlockFlags[completed]))
    {
        e->text = COMPOUND_STRING("A puzzle is ready at the Trick House\non Route 110.");
    }
    else
    {
        e->text = COMPOUND_STRING("More progress in Hoenn will unlock\nthe next Trick House puzzle.");
        e->status = JOURNAL_STATUS_DISCOVERED;
    }
}

void SE_Journal_BuildActivities(struct JournalBuilder *b)
{
    bool32 frontierKnown = FlagGet(FLAG_SYS_GAME_CLEAR) || FlagGet(FLAG_LANDMARK_BATTLE_FRONTIER);
    bool32 frontierOpen = FlagGet(FLAG_RECEIVED_SS_TICKET) || FlagGet(FLAG_LANDMARK_BATTLE_FRONTIER);

    Activity(b, COMPOUND_STRING("Contests"), COMPOUND_STRING("HOENN · LILYCOVE CITY"),
             COMPOUND_STRING("Enter your Pokémon in Cool, Beauty,\nCute, Smart or Tough contests at the\nContest Hall."),
             FlagGet(FLAG_VISITED_LILYCOVE_CITY), TRUE);
    BuildTrickHouseActivity(b);
    Activity(b, COMPOUND_STRING("Battle Tents"), COMPOUND_STRING("HOENN"),
             COMPOUND_STRING("Three battle challenges in Slateport,\nVerdanturf and Fallarbor, with\nrental or your own Pokémon."),
             FlagGet(FLAG_VISITED_SLATEPORT_CITY) || FlagGet(FLAG_VISITED_VERDANTURF_TOWN) || FlagGet(FLAG_VISITED_FALLARBOR_TOWN), TRUE);
    Activity(b, COMPOUND_STRING("Trainer Hill"), COMPOUND_STRING("HOENN · ROUTE 111"),
             FlagGet(FLAG_SYS_GAME_CLEAR) ? COMPOUND_STRING("Climb the floors of Trainer Hill\nagainst the clock, north of Mauville\non Route 111.")
                                          : COMPOUND_STRING("Trainer Hill opens after you become\nthe champion of Hoenn."),
             FlagGet(FLAG_LANDMARK_TRAINER_HILL), FlagGet(FLAG_SYS_GAME_CLEAR));
    Activity(b, COMPOUND_STRING("Game Corners"), COMPOUND_STRING("ALL REGIONS"),
             COMPOUND_STRING("Win coins at the slots and trade them\nfor prizes. Each Game Corner has its\nown TMs, Veilstone's too."),
             FlagGet(FLAG_VISITED_MAUVILLE_CITY) || FlagGet(FLAG_SE_VISITED_GOLDENROD_CITY) || FlagGet(FLAG_WORLD_MAP_CELADON_CITY) || FlagGet(FLAG_SE_VISITED_VEILSTONE_CITY_SINNOH), TRUE);
    Activity(b, COMPOUND_STRING("Fossil Revival"), COMPOUND_STRING("JOHTO · RUINS OF ALPH"),
             VarGet(VAR_SE_ALPH_FOSSIL_STATE) != 0 ? COMPOUND_STRING("A fossil is being revived. Pick it up\nat the lab of the Ruins of Alph.")
                                                   : COMPOUND_STRING("The scientists at the lab of the\nRuins of Alph revive fossils."),
             FlagGet(FLAG_SE_VISITED_VIOLET_CITY) || VarGet(VAR_SE_ALPH_FOSSIL_STATE) != 0, TRUE);
    Activity(b, COMPOUND_STRING("Hoenn Safari Zone"), COMPOUND_STRING("HOENN · ROUTE 121"),
             COMPOUND_STRING("Catch rare Pokémon with Safari\nBalls. The entrance is on Route 121,\nwest of Lilycove City."),
             FlagGet(FLAG_VISITED_LILYCOVE_CITY), TRUE);
    Activity(b, COMPOUND_STRING("Battle Frontier"), COMPOUND_STRING("HOENN · BATTLE FRONTIER"),
             frontierOpen ? COMPOUND_STRING("Seven facilities with their Frontier\nBrains. Sail there from Slateport\nor Lilycove.")
                          : COMPOUND_STRING("You need the S.S. Ticket to sail to\nthe Battle Frontier. Your dad has it\nfor you at home in Littleroot Town."),
             frontierKnown, frontierOpen);
    Activity(b, COMPOUND_STRING("World Tournament"), COMPOUND_STRING("JOHTO · ROUTE 40"),
             COMPOUND_STRING("Six-on-six cups at level 50 under\nStandard, Tactical or Free rules.\nThe Alola cup needs Burnet's report."),
             FlagGet(FLAG_SE_VISITED_OLIVINE_CITY), TRUE);
    Activity(b, COMPOUND_STRING("Johto Safari Zone"), COMPOUND_STRING("JOHTO · SAFARI ZONE GATE"),
             COMPOUND_STRING("Catch Pokémon from faraway places\nwith Safari Balls. The gate is west\nof Cianwood City."),
             FlagGet(FLAG_SE_VISITED_SAFARI_ZONE_GATE), TRUE);
    Activity(b, COMPOUND_STRING("Tera Types"), COMPOUND_STRING("JOHTO · SAFARI ZONE GATE"),
             COMPOUND_STRING("A researcher at the gate changes a\nPokémon's Tera Type for 10 Tera\nShards of the new type."),
             CheckBagHasItem(ITEM_TERA_ORB, 1) || FlagGet(FLAG_SE_TERA_SHARDS_EXPLAINED), TRUE);
    Activity(b, COMPOUND_STRING("Type Master"), COMPOUND_STRING("JOHTO · NATIONAL PARK"),
             COMPOUND_STRING("Show the Type Master a Pokémon of\ntoday's type for a reward. The type\nchanges every day."),
             FlagGet(FLAG_SE_JOURNAL_TYPE_MASTER), TRUE);
    Activity(b, COMPOUND_STRING("Kanto Safari Zone"), COMPOUND_STRING("KANTO · FUCHSIA CITY"),
             COMPOUND_STRING("Catch Pokémon with Safari Balls in\nthe Safari Zone, at the north end of\nFuchsia City."),
             FlagGet(FLAG_WORLD_MAP_FUCHSIA_CITY), TRUE);
    Activity(b, COMPOUND_STRING("Mansion Hotel"), COMPOUND_STRING("KANTO · CINNABAR ISLAND"),
             COMPOUND_STRING("Battle the daily Trainers on the\nterraces of the Pokémon Mansion\nHotel. Agatha is on the top floor."),
             FlagGet(FLAG_WORLD_MAP_CINNABAR_ISLAND), TRUE);
    Activity(b, COMPOUND_STRING("Super Contests"), COMPOUND_STRING("SINNOH · HEARTHOME CITY"),
             COMPOUND_STRING("Enter your Pokémon in contests at\nthe Hearthome City Contest Hall."),
             FlagGet(FLAG_SE_VISITED_HEARTHOME_CITY_SINNOH), TRUE);
    Activity(b, COMPOUND_STRING("Great Marsh"), COMPOUND_STRING("SINNOH · PASTORIA CITY"),
             COMPOUND_STRING("Sinnoh's Safari Zone. Look for rare\nPokémon in the mud with Safari\nBalls."),
             FlagGet(FLAG_SE_VISITED_PASTORIA_CITY_SINNOH), TRUE);
    Activity(b, COMPOUND_STRING("Battle Tower"), COMPOUND_STRING("SINNOH · FIGHT AREA"),
             COMPOUND_STRING("Win streaks of battles, singles or\ndoubles, and a Dynamax Challenge\nwith its own record."),
             FlagGet(FLAG_SE_VISITED_FIGHT_AREA_SINNOH), TRUE);
    Activity(b, COMPOUND_STRING("Battle Park"), COMPOUND_STRING("SINNOH · FIGHT AREA"),
             FlagGet(FLAG_SE_DMAX_GOT_BAND) ? COMPOUND_STRING("Dynamax battles with Hop and Leon,\nnext to the Battle Tower.")
                                            : COMPOUND_STRING("The park next to the Battle Tower.\nSomething new may open here after\nthe Sinnoh League."),
             FlagGet(FLAG_SE_VISITED_FIGHT_AREA_SINNOH), FlagGet(FLAG_SE_DMAX_GOT_BAND));
    Activity_WonderTrade(b);
}

// Super Emerald: what the PokéNav travel journal shows. Each entry appears once the game
// has introduced it (a character asked for help, a route was announced, a place was found)
// and is computed from the flags, vars and items the events themselves use. Nothing here
// changes the save.
#include "global.h"
#include "constants/regions_campaign.h"
#include "event_data.h"
#include "item.h"
#include "battle_setup.h"
#include "se_journal.h"
#include "pokedex.h"
#include "se_ships.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/se_ships.h"

struct JournalEntry *SE_Journal_Add(struct JournalBuilder *b, u32 section, const u8 *title)
{
    struct JournalEntry *e;
    if (b->count >= b->max)
        return NULL;
    e = &b->entries[b->count++];
    e->title = title;
    e->place = NULL;
    e->text = NULL;
    e->section = section;
    e->status = JOURNAL_STATUS_ACTIVE;
    e->isNext = FALSE;
    e->progress = 0;
    e->total = 0;
    return e;
}

#define Add SE_Journal_Add
#define SET JOURNAL_SET
#define CountFlags SE_Journal_CountFlags

u32 SE_Journal_CountFlags(u32 first, u32 n)
{
    u32 i, c = 0;
    for (i = 0; i < n; i++)
        if (FlagGet(first + i))
            c++;
    return c;
}

// ---------------------------------------------------------------------------
// MAIN QUESTS
// ---------------------------------------------------------------------------

static bool32 IsRocketCaseClosed(void)
{
    return VarGet(VAR_SE_ROCKET_QUEST) >= 7;
}

static bool32 IsGalacticCaseClosed(void)
{
    return VarGet(VAR_SE_GALACTIC_QUEST) >= 9;
}

static bool32 KnowsPostJohtoRoutes(void)
{
    // Prof. Elm announces the Magnet Train, Prof. Birch's call and the Goldenrod officer
    return FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED) && CheckBagHasItem(ITEM_PASS, 1);
}

static void Main_Hoenn(struct JournalBuilder *b)
{
    u32 m, i;
    struct JournalEntry *e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Hoenn"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 8;
    e->progress = CountFlags(FLAG_BADGE01_GET, 8);

    // Evidence of progress first: an old save past a milestone is never sent back for a side flag
    m = FlagGet(FLAG_SYS_GAME_CLEAR) ? 9 : 0;
    for (i = 8; m == 0 && i >= 3; i--)
        if (FlagGet(FLAG_BADGE01_GET + i - 1))
            m = i;

    if (m < 3 && !FlagGet(FLAG_DELIVERED_STEVEN_LETTER))
        SET(e, "HOENN · GRANITE CAVE", "Deliver the Letter to Steven.\nEnter Granite Cave from Dewford Town.\nMr. Briney sails there from his\ncottage on Route 104.");
    else if (m < 3 && !FlagGet(FLAG_BADGE02_GET))
        SET(e, "HOENN · DEWFORD TOWN", "Challenge Brawly at the Dewford\nTown Gym.");
    else if (m < 3 && !FlagGet(FLAG_DELIVERED_DEVON_GOODS))
    {
        if (!FlagGet(FLAG_DOCK_REJECTED_DEVON_GOODS))
            SET(e, "HOENN · SLATEPORT CITY", "Sail to Slateport with Mr. Briney.\nTalk to Dock at Stern's Shipyard\nto clear the museum entrance.");
        else
            SET(e, "HOENN · SLATEPORT CITY", "Find Capt. Stern upstairs in the\nOceanic Museum. Bring him the\nDevon Parts.");
    }
    else if (m < 3 && !FlagGet(FLAG_BADGE03_GET))
        SET(e, "HOENN · MAUVILLE CITY", "Challenge Wattson at the Mauville\nCity Gym. Go north from Slateport\nalong Route 110.");
    else if (m < 4 && !FlagGet(FLAG_MET_ARCHIE_METEOR_FALLS))
        SET(e, "HOENN · METEOR FALLS", "Follow Team Magma to Meteor Falls.\nFrom Route 112, cross Fiery Path,\nthen take Routes 113 and 114\npast Fallarbor Town.");
    else if (m < 4 && !FlagGet(FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY))
        SET(e, "HOENN · MT. CHIMNEY", "Stop Team Magma at the top of\nMt. Chimney. Ride the cable car\nfrom Route 112.");
    else if (m < 4 && !FlagGet(FLAG_BADGE04_GET))
        SET(e, "HOENN · LAVARIDGE TOWN", "Challenge Flannery at the Lavaridge\nTown Gym. Walk down Jagged Pass\nfrom Mt. Chimney.");
    else if (m < 5 && !FlagGet(FLAG_BADGE05_GET))
        SET(e, "HOENN · PETALBURG CITY", "Challenge your father, Norman, at\nthe Petalburg City Gym.");
    else if (m < 6 && !FlagGet(FLAG_RECEIVED_HM_SURF))
        SET(e, "HOENN · PETALBURG CITY", "Visit Wally's house in Petalburg\nCity. His father wants to see you.");
    else if (m < 6 && VarGet(VAR_WEATHER_INSTITUTE_STATE) == 0)
        SET(e, "HOENN · ROUTE 119", "Surf east of Mauville on Route 118,\nthen go north to Route 119. Check\non the Weather Institute.");
    else if (m < 6 && !FlagGet(FLAG_KECLEON_FLED_FORTREE) && !FlagGet(FLAG_RECEIVED_DEVON_SCOPE))
        SET(e, "HOENN · ROUTE 120", "Something invisible blocks Fortree\nCity's Gym. Look for Steven on the\nbridge of Route 120, east of Fortree.");
    else if (m < 6 && !FlagGet(FLAG_KECLEON_FLED_FORTREE) && !FlagGet(FLAG_BADGE06_GET))
        SET(e, "HOENN · FORTREE CITY", "Use the Devon Scope on what blocks\nthe Fortree City Gym.");
    else if (m < 6 && !FlagGet(FLAG_BADGE06_GET))
        SET(e, "HOENN · FORTREE CITY", "Challenge Winona at the Fortree\nCity Gym.");
    else if (m < 7 && VarGet(VAR_MT_PYRE_STATE) == 0)
        SET(e, "HOENN · MT. PYRE", "Team Aqua is heading for Mt. Pyre.\nGo east to Route 122 and climb to\nthe summit.");
    else if (m < 7 && !CheckBagHasItem(ITEM_MAGMA_EMBLEM, 1) && VarGet(VAR_SLATEPORT_HARBOR_STATE) == 0)
        SET(e, "HOENN · MT. PYRE", "Talk to the old woman at the summit\nof Mt. Pyre.");
    else if (m < 7 && VarGet(VAR_SLATEPORT_HARBOR_STATE) == 0)
        SET(e, "HOENN · JAGGED PASS", "Stop Team Magma in their hideout.\nUse the Magma Emblem on Jagged Pass,\nbetween Mt. Chimney and Lavaridge.");
    else if (m < 7 && VarGet(VAR_SLATEPORT_HARBOR_STATE) == 1)
        SET(e, "HOENN · SLATEPORT CITY", "Team Aqua is after Capt. Stern's\nsubmarine. Hurry to Slateport\nHarbor.");
    else if (m < 7 && !FlagGet(FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE))
        SET(e, "HOENN · LILYCOVE CITY", "Raid the Team Aqua Hideout. Surf\nfrom Lilycove City's east shore to\nthe cave in the cove.");
    else if (m < 7 && !FlagGet(FLAG_BADGE07_GET))
        SET(e, "HOENN · MOSSDEEP CITY", "Challenge Tate & Liza at the\nMossdeep City Gym. Surf east from\nLilycove along Route 124.");
    else if (m < 8 && !FlagGet(FLAG_DEFEATED_MAGMA_SPACE_CENTER))
        SET(e, "HOENN · MOSSDEEP CITY", "Team Magma is at the Mossdeep Space\nCenter. Stop them there.");
    else if (m < 8 && !FlagGet(FLAG_RECEIVED_HM_DIVE))
        SET(e, "HOENN · MOSSDEEP CITY", "Visit Steven at his house in\nMossdeep City.");
    else if (m < 8 && !FlagGet(FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN))
        SET(e, "HOENN · SEAFLOOR CAVERN", "Find Team Aqua's submarine. Dive in\nthe deep water of Route 128 and\nenter Seafloor Cavern.");
    else if (m < 8 && VarGet(VAR_SOOTOPOLIS_CITY_STATE) <= 1)
        SET(e, "HOENN · SOOTOPOLIS CITY", "Go to Sootopolis City. Dive on\nRoute 126 and surface inside the\ncrater.");
    else if (m < 8 && VarGet(VAR_SOOTOPOLIS_CITY_STATE) == 2)
        SET(e, "HOENN · SOOTOPOLIS CITY", "Find Wallace in the Cave of Origin,\nin Sootopolis City.");
    else if (m < 8 && VarGet(VAR_SOOTOPOLIS_CITY_STATE) == 3)
        SET(e, "HOENN · SKY PILLAR", "Meet Wallace at Sky Pillar. Surf to\nRoute 131, east of Pacifidlog Town.");
    else if (m < 8 && VarGet(VAR_SOOTOPOLIS_CITY_STATE) == 4)
        SET(e, "HOENN · SKY PILLAR", "Climb to the top of Sky Pillar\nand find Rayquaza.");
    else if (m < 8 && VarGet(VAR_SOOTOPOLIS_CITY_STATE) == 5 && VarGet(VAR_SKY_PILLAR_STATE) < 2)
        SET(e, "HOENN · SOOTOPOLIS CITY", "Hurry back to Sootopolis City.");
    else if (m < 8 && !FlagGet(FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE))
        SET(e, "HOENN · SOOTOPOLIS CITY", "Speak to Archie and Maxie near the\nSootopolis City Gym.");
    else if (m < 8 && !FlagGet(FLAG_RECEIVED_HM_WATERFALL))
        SET(e, "HOENN · SOOTOPOLIS CITY", "Speak to Wallace outside the Gym.\nHe has Waterfall for you.");
    else if (m < 8 && !FlagGet(FLAG_BADGE08_GET))
        SET(e, "HOENN · SOOTOPOLIS CITY", "Challenge Wallace at the Sootopolis\nCity Gym.");
    else if (m < 9 && !FlagGet(FLAG_SYS_GAME_CLEAR))
        SET(e, "HOENN · EVER GRANDE CITY", "Challenge the Pokémon League. Surf\nto Ever Grande City on Route 128\nand cross Victory Road.");
    else if (!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE))
        SET(e, "HOENN · PETALBURG CITY", "Visit Norman at the Petalburg City\nGym. He wants to talk to the new\nchampion.");
    else
    {
        SET(e, "HOENN", "You are the champion of Hoenn.");
        e->status = JOURNAL_STATUS_DONE;
        e->isNext = FALSE;
    }
}

struct GymInfo
{
    u16 flag;
    const u8 *place;
    const u8 *text;
};

static const struct GymInfo sJohtoGyms[] =
{
    // Suggested order from Olivine, where the ship arrives
    { FLAG_JOHTO_BADGE6_GET, COMPOUND_STRING("JOHTO · OLIVINE CITY"),   COMPOUND_STRING("Challenge Jasmine at the Olivine City\nGym.") },
    { FLAG_JOHTO_BADGE5_GET, COMPOUND_STRING("JOHTO · CIANWOOD CITY"),  COMPOUND_STRING("Challenge Chuck at the Cianwood City\nGym. Surf west from Olivine.") },
    { FLAG_JOHTO_BADGE4_GET, COMPOUND_STRING("JOHTO · ECRUTEAK CITY"),  COMPOUND_STRING("Challenge Morty at the Ecruteak City\nGym, north of Olivine.") },
    { FLAG_JOHTO_BADGE3_GET, COMPOUND_STRING("JOHTO · GOLDENROD CITY"), COMPOUND_STRING("Challenge Whitney at the Goldenrod\nCity Gym.") },
    { FLAG_JOHTO_BADGE2_GET, COMPOUND_STRING("JOHTO · AZALEA TOWN"),    COMPOUND_STRING("Challenge Bugsy at the Azalea Town\nGym, past Ilex Forest.") },
    { FLAG_JOHTO_BADGE1_GET, COMPOUND_STRING("JOHTO · VIOLET CITY"),    COMPOUND_STRING("Challenge Falkner at the Violet City\nGym.") },
    { FLAG_JOHTO_BADGE7_GET, COMPOUND_STRING("JOHTO · MAHOGANY TOWN"),  COMPOUND_STRING("Challenge Pryce at the Mahogany Town\nGym, east of Ecruteak.") },
    { FLAG_JOHTO_BADGE8_GET, COMPOUND_STRING("JOHTO · BLACKTHORN CITY"), COMPOUND_STRING("Challenge Clair at the Blackthorn City\nGym. Cross the Ice Path from\nRoute 44.") },
};

static const struct GymInfo sKantoGyms[] =
{
    // Suggested order from Vermilion, where the ship arrives
    { FLAG_BADGE11_GET, COMPOUND_STRING("KANTO · VERMILION CITY"), COMPOUND_STRING("Challenge Lt. Surge at the Vermilion\nCity Gym.") },
    { FLAG_BADGE14_GET, COMPOUND_STRING("KANTO · SAFFRON CITY"),   COMPOUND_STRING("Challenge Sabrina at the Saffron City\nGym, north of Vermilion.") },
    { FLAG_BADGE12_GET, COMPOUND_STRING("KANTO · CELADON CITY"),   COMPOUND_STRING("Challenge Erika at the Celadon City\nGym, west of Saffron.") },
    { FLAG_BADGE10_GET, COMPOUND_STRING("KANTO · CERULEAN CITY"),  COMPOUND_STRING("Challenge Misty at the Cerulean City\nGym, north of Saffron.") },
    { FLAG_BADGE09_GET, COMPOUND_STRING("KANTO · PEWTER CITY"),    COMPOUND_STRING("Challenge Brock at the Pewter City\nGym. Cross Mt. Moon from Route 4.") },
    { FLAG_BADGE13_GET, COMPOUND_STRING("KANTO · FUCHSIA CITY"),   COMPOUND_STRING("Challenge Janine at the Fuchsia City\nGym, in the south of Kanto.") },
    { FLAG_BADGE15_GET, COMPOUND_STRING("KANTO · CINNABAR ISLAND"), COMPOUND_STRING("Challenge Blaine at the Cinnabar\nIsland Gym. Surf south from Pallet\nTown or Fuchsia City.") },
    { FLAG_BADGE16_GET, COMPOUND_STRING("KANTO · VIRIDIAN CITY"),  COMPOUND_STRING("Challenge the leader of the Viridian\nCity Gym. It opens once you have the\nother seven Kanto badges.") },
};

static const struct GymInfo sSinnohGyms[] =
{
    { FLAG_SINNOH_BADGE1_GET, COMPOUND_STRING("SINNOH · OREBURGH CITY"), COMPOUND_STRING("Challenge Roark at the Oreburgh City\nGym. Go east from Jubilife through\nOreburgh Gate.") },
    { FLAG_SINNOH_BADGE2_GET, COMPOUND_STRING("SINNOH · ETERNA CITY"),   COMPOUND_STRING("Challenge Gardenia at the Eterna City\nGym, past Eterna Forest.") },
    { FLAG_SINNOH_BADGE3_GET, COMPOUND_STRING("SINNOH · VEILSTONE CITY"), COMPOUND_STRING("Challenge Maylene at the Veilstone\nCity Gym, east of Mt. Coronet.") },
    { FLAG_SINNOH_BADGE4_GET, COMPOUND_STRING("SINNOH · PASTORIA CITY"), COMPOUND_STRING("Challenge Crasher Wake at the\nPastoria City Gym.") },
    { FLAG_SINNOH_BADGE5_GET, COMPOUND_STRING("SINNOH · HEARTHOME CITY"), COMPOUND_STRING("Challenge Fantina at the Hearthome\nCity Gym.") },
    { FLAG_SINNOH_BADGE6_GET, COMPOUND_STRING("SINNOH · CANALAVE CITY"), COMPOUND_STRING("Challenge Byron at the Canalave City\nGym.") },
    { FLAG_SINNOH_BADGE7_GET, COMPOUND_STRING("SINNOH · SNOWPOINT CITY"), COMPOUND_STRING("Challenge Candice at the Snowpoint\nCity Gym, at the north end of\nSinnoh.") },
    { FLAG_SINNOH_BADGE8_GET, COMPOUND_STRING("SINNOH · SUNYSHORE CITY"), COMPOUND_STRING("Challenge Volkner at the Sunyshore\nCity Gym, east of Route 222.") },
};

static bool32 SetNextGym(struct JournalEntry *e, const struct GymInfo *gyms)
{
    u32 i;
    for (i = 0; i < 8; i++)
    {
        if (!FlagGet(gyms[i].flag))
        {
            e->place = gyms[i].place;
            e->text = gyms[i].text;
            return TRUE;
        }
    }
    return FALSE;
}

static void Main_Johto(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    // Norman's ticket announces Johto
    if (!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE))
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Johto"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 8;
    e->progress = CountFlags(FLAG_JOHTO_BADGE1_GET, 8);

    if (!FlagGet(FLAG_SE_JOHTO_INITIALIZED) && e->progress == 0)
        SET(e, "HOENN · SLATEPORT CITY", "Sail to Olivine City, in Johto.\nTalk to the sailor at Slateport\nHarbor.");
    else if (SetNextGym(e, sJohtoGyms))
        ;
    else if (!FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED))
        SET(e, "JOHTO · INDIGO PLATEAU", "Challenge the Indigo League. From\nNew Bark Town, go east on Route 27,\nthrough Tohjo Falls and north on\nRoute 26.");
    else if (!CheckBagHasItem(ITEM_PASS, 1))
        SET(e, "JOHTO · NEW BARK TOWN", "Visit Prof. Elm at his lab in New\nBark Town.");
    else
    {
        SET(e, "JOHTO", "You are the champion of Johto.");
        e->status = JOURNAL_STATUS_DONE;
        e->isNext = FALSE;
    }
}

static void Main_Kanto(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (!KnowsPostJohtoRoutes() && VarGet(VAR_SE_KANTO_ARRIVAL) == 0)
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Kanto"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 8;
    e->progress = CountFlags(FLAG_BADGE09_GET, 8);

    if (VarGet(VAR_SE_KANTO_ARRIVAL) == 0 && e->progress == 0)
        SET(e, "JOHTO · OLIVINE CITY", "Sail to Vermilion City, in Kanto.\nTalk to the sailor at Olivine Port,\nor take the Magnet Train from\nGoldenrod City.");
    else if (VarGet(VAR_SE_KANTO_ARRIVAL) != 2 && e->progress == 0)
        SET(e, "KANTO · VERMILION CITY", "Meet Prof. Oak at Vermilion Harbor.");
    else if (SetNextGym(e, sKantoGyms))
        ;
    else if (!FlagGet(FLAG_SE_KANTO_CHAMPION))
        SET(e, "KANTO · INDIGO PLATEAU", "Return to the Indigo Plateau for the\nKanto League rematch.");
    else if (!HasTrainerBeenFought(TRAINER_SE_RED))
        SET(e, "JOHTO · MT. SILVER", "Climb Mt. Silver. Its path starts at\nthe League Reception Gate, west on\nRoute 28.");
    else if (!FlagGet(FLAG_SFR_RECEIVED_SINNOH_STARTER) || !FlagGet(FLAG_SFR_RECEIVED_SHINY_CHARM))
        SET(e, "KANTO · PALLET TOWN", "Visit Prof. Oak at his lab in Pallet\nTown.");
    else
    {
        SET(e, "KANTO", "You are the champion of Kanto.");
        e->status = JOURNAL_STATUS_DONE;
        e->isNext = FALSE;
    }
}

static void Main_Sinnoh(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    bool32 open = SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE);

    if (!KnowsPostJohtoRoutes() && !open && VarGet(VAR_SE_SINNOH_ARRIVAL) == 0)
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Sinnoh"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 8;
    e->progress = CountFlags(FLAG_SINNOH_BADGE1_GET, 8);

    if (!open && e->progress == 0)
    {
        SET(e, "HOENN · LITTLEROOT TOWN", "You need the Canalave Ticket. Get it\nfrom Prof. Birch at his lab in\nLittleroot Town.");
        e->status = JOURNAL_STATUS_DISCOVERED;
    }
    else if (VarGet(VAR_SE_SINNOH_ARRIVAL) == 0 && e->progress == 0)
        SET(e, "HOENN · SLATEPORT CITY", "Sail to Canalave City, in Sinnoh.\nShips leave from Slateport, Olivine\nand Vermilion.");
    else if (!FlagGet(FLAG_SE_RECEIVED_SINNOH_STARTER) && e->progress == 0)
        SET(e, "SINNOH · SANDGEM TOWN", "Visit Prof. Rowan in Sandgem Town.\nGo east from Canalave to Jubilife\nCity, then south.");
    else if (SetNextGym(e, sSinnohGyms))
        ;
    else if (!FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED))
        SET(e, "SINNOH · POKéMON LEAGUE", "Challenge the Pokémon League. Surf\nnorth from Sunyshore on Route 223\nto Victory Road.");
    else
    {
        SET(e, "SINNOH", "You are the champion of Sinnoh.");
        e->status = JOURNAL_STATUS_DONE;
        e->isNext = FALSE;
    }
}

static void Main_RocketCase(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_ROCKET_QUEST);

    if (!FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED))
        return;
    if (stage == 0 && !KnowsPostJohtoRoutes() && !FlagGet(FLAG_SE_JOURNAL_ROCKET_OFFICER))
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Team Rocket's Return"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 7;
    e->progress = stage > 7 ? 7 : stage;

    switch (stage)
    {
    case 0:
        if (!FlagGet(FLAG_SE_JOURNAL_ROCKET_OFFICER))
            SET(e, "JOHTO · GOLDENROD CITY", "Ask the officer in Goldenrod City\nwhat he knows about Slowpoke Well.");
        else
            SET(e, "JOHTO · AZALEA TOWN", "Look for the Rocket executive at\nSlowpoke Well in Azalea Town.");
        break;
    case 1: SET(e, "JOHTO · LAKE OF RAGE", "Find Petrel at the Lake of Rage,\nnorth of Mahogany Town."); break;
    case 2: SET(e, "JOHTO · GOLDENROD CITY", "Find Ariana in the storage room of\nGoldenrod's Underground."); break;
    case 3: SET(e, "JOHTO · GOLDENROD CITY", "Stop Archer at the Goldenrod Radio\nTower."); break;
    case 4: SET(e, "JOHTO · MAHOGANY TOWN", "Enter the Rocket hideout under\nMahogany Town's souvenir shop."); break;
    case 5:
        if (!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII))
            SET(e, "KANTO · CERULEAN CITY", "You need a ferry pass for Five\nIsland. Ask Bill at his cottage\nnorth of Cerulean City.");
        else
            SET(e, "SEVII · FIVE ISLAND", "Search the warehouse on Five Island.\nThe ferry leaves from Vermilion\nCity.");
        break;
    case 6: SET(e, "KANTO · CELADON CITY", "Find Giovanni in the hideout under\nthe Celadon Game Corner."); break;
    default:
        if (!FlagGet(FLAG_SE_SILPH_GIFT) || FlagGet(FLAG_SE_GIOVANNI_REWARD_PENDING))
            SET(e, "KANTO · SAFFRON CITY", "The case is closed. Visit the Silph\nCo. president in Saffron City.");
        else
        {
            SET(e, "JOHTO AND KANTO", "Team Rocket is gone for good.");
            e->status = JOURNAL_STATUS_DONE;
            e->isNext = FALSE;
        }
        break;
    }
}

static void Main_GalacticCase(struct JournalBuilder *b)
{
    struct JournalEntry *e;
    u32 stage = VarGet(VAR_SE_GALACTIC_QUEST);

    if (stage == 0 && !FlagGet(FLAG_SE_JOURNAL_LOOKER_MET))
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Looker's Last Case"));
    if (e == NULL)
        return;
    e->isNext = TRUE;
    e->total = 9;
    e->progress = stage > 9 ? 9 : stage;

    switch (stage)
    {
    case 0:
        if (!FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED))
        {
            // A reminder, not something to do now: the Sinnoh entry already points to the League
            SET(e, "SINNOH · VEILSTONE CITY", "Looker asked you to come back after\nyou win the Sinnoh League. He waits\nin Veilstone City.");
            e->isNext = FALSE;
        }
        else
            SET(e, "SINNOH · VEILSTONE CITY", "Report to Looker in Veilstone City.");
        break;
    case 1: SET(e, "SINNOH · LAKE VERITY", "Find Mars at Lake Verity."); break;
    case 2: SET(e, "SINNOH · LAKE ACUITY", "Find Jupiter at Lake Acuity."); break;
    case 3: SET(e, "SINNOH · LAKE VALOR", "Find Saturn at Lake Valor."); break;
    case 4: SET(e, "SINNOH · VEILSTONE CITY", "Find Charon in Veilstone's Galactic\nWarehouse."); break;
    case 5: SET(e, "SINNOH · VEILSTONE CITY", "Report back to Looker in Veilstone\nCity."); break;
    case 6: SET(e, "SINNOH · ETERNA CITY", "Visit the old Galactic Building in\nEterna City."); break;
    case 7: SET(e, "SINNOH · VEILSTONE CITY", "Find Cyrus at Galactic HQ in\nVeilstone City."); break;
    case 8: SET(e, "SINNOH · VEILSTONE CITY", "Tell Looker in Veilstone City that\nCyrus has given up."); break;
    default:
        if (FlagGet(FLAG_SE_CYRUS_REWARD_PENDING))
            SET(e, "SINNOH · VEILSTONE CITY", "Looker is keeping something for you\nin Veilstone City.");
        else
        {
            SET(e, "SINNOH", "Team Galactic's case is closed.");
            e->status = JOURNAL_STATUS_DONE;
            e->isNext = FALSE;
        }
        break;
    }
}

u32 SE_CountPlatesOwned(void);

static void Side_Plates(struct JournalBuilder *b)
{
    if (!FlagGet(FLAG_SE_PLATES_STARTED))
        return;

    struct JournalEntry *e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("The Seventeen Plates"));
    if (e == NULL)
        return;

    e->total = 17;
    if (FlagGet(FLAG_SE_PLATES_REWARD))
    {
        e->progress = 17;
        SET(e, "SINNOH · HALL OF ORIGIN", "The Plates answered in the Hall of\nOrigin. Tell Cynthia in Celestic\nTown what happened.");
        e->status = JOURNAL_STATUS_DONE;
        return;
    }
    e->progress = SE_CountPlatesOwned();
    if (e->progress >= 17)
        SET(e, "SINNOH · HALL OF ORIGIN", "You have all seventeen Plates. Take\nthem to the Hall of Origin, beyond\nthe altar of Spear Pillar.");
    else
        SET(e, "SINNOH · CELESTIC TOWN", "Cynthia asked you to gather all\nseventeen Plates. They are scattered\nall over Sinnoh.");
}

static void Side_LisiaTour(struct JournalBuilder *b)
{
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;

    struct JournalEntry *e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Lisia's Contest Tour"));
    if (e == NULL)
        return;

    if (FlagGet(FLAG_SE_LISIA_TOUR_DONE))
    {
        SET(e, "SINNOH · HEARTHOME CITY", "You won the finale of Lisia's\nCuteness Contest tour.");
        e->status = JOURNAL_STATUS_DONE;
    }
    else if (FlagGet(FLAG_SE_LISIA_TOUR_LILYCOVE))
    {
        SET(e, "SINNOH · HEARTHOME CITY", "Speak to Lisia at the Contest Hall\nand win the tour's finale.");
    }
    else
    {
        SET(e, "HOENN · LILYCOVE CITY", "Ask Juan at the Contest Hall\nand place ahead of Lisia.");
        e->status = JOURNAL_STATUS_DISCOVERED;
    }
}

static void Side_CoronetInvestigation(struct JournalBuilder *b)
{
    if (!FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED) || !IsGalacticCaseClosed())
        return;

    struct JournalEntry *e = Add(b, JOURNAL_SECTION_SIDE, COMPOUND_STRING("Echoes of Mt. Coronet"));
    if (e == NULL)
        return;

    e->total = 2;
    e->progress = !!FlagGet(FLAG_SE_CORONET_PILLAR_NOTE) + !!FlagGet(FLAG_SE_CORONET_CAVE_NOTE);
    if (FlagGet(FLAG_SE_CORONET_COMPLETED))
    {
        SET(e, "SINNOH · CELESTIC TOWN", "Cynthia recorded both accounts at\nthe ruins in Celestic Town.");
        e->status = JOURNAL_STATUS_DONE;
    }
    else if (!FlagGet(FLAG_SE_CORONET_STARTED))
    {
        SET(e, "SINNOH · CELESTIC TOWN", "Speak to Cynthia inside the ruins.\nShe has a question about Mt. Coronet.");
        e->status = JOURNAL_STATUS_DISCOVERED;
    }
    else if (!FlagGet(FLAG_SE_CORONET_PILLAR_NOTE) && !FlagGet(FLAG_SE_CORONET_CAVE_NOTE))
        SET(e, "SINNOH · MT. CORONET", "Read the altar at Spear Pillar and\nthe stones deep in Turnback Cave.\nEither inscription can come first.");
    else if (!FlagGet(FLAG_SE_CORONET_PILLAR_NOTE))
        SET(e, "SINNOH · SPEAR PILLAR", "Read the inscription at the altar\non Mt. Coronet.");
    else if (!FlagGet(FLAG_SE_CORONET_CAVE_NOTE))
        SET(e, "SINNOH · TURNBACK CAVE", "Read the stones in the deepest room.\nThe cave entrance is at Sendoff Spring.");
    else
        SET(e, "SINNOH · CELESTIC TOWN", "Take both inscriptions back to\nCynthia inside the ruins.");
}

struct JournalLegend
{
    u16 species;
    u16 discoveryFlag;
    u16 encounterFlag;
    const u8 *place;
    const u8 *hint;
};

#define LEGEND(mon, discovery, encounter, place, hint) \
    { SPECIES_##mon, discovery, encounter, COMPOUND_STRING(place), COMPOUND_STRING(hint) }

static const struct JournalLegend sJournalLegends[] =
{
    LEGEND(GROUDON, FLAG_SYS_GAME_CLEAR, FLAG_DEFEATED_GROUDON, "HOENN · ROUTE 119",
        "Ask the Weather Institute about\nunusual sunlight to find Terra Cave."),
    LEGEND(KYOGRE, FLAG_SYS_GAME_CLEAR, FLAG_DEFEATED_KYOGRE, "HOENN · ROUTE 119",
        "Ask the Weather Institute about\nheavy rain to find Marine Cave."),
    LEGEND(RAYQUAZA, FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, FLAG_DEFEATED_RAYQUAZA, "HOENN · SKY PILLAR",
        "Return to the summit of Sky Pillar.\nBring a Mach Bike for the cracked\nfloors on this visit."),
    LEGEND(REGIROCK, FLAG_RECEIVED_HM_DIVE, FLAG_DEFEATED_REGIROCK, "HOENN · DESERT RUINS",
        "Dive to the Sealed Chamber on Route\n134 to unlock the Desert Ruins."),
    LEGEND(REGICE, FLAG_RECEIVED_HM_DIVE, FLAG_DEFEATED_REGICE, "HOENN · ISLAND CAVE",
        "Unlock the ruins from the Sealed\nChamber. Find Island Cave on Route 105."),
    LEGEND(REGISTEEL, FLAG_RECEIVED_HM_DIVE, FLAG_DEFEATED_REGISTEEL, "HOENN · ANCIENT TOMB",
        "Unlock the ruins from the Sealed\nChamber. Find Ancient Tomb on Route 120."),
    LEGEND(MEW, FLAG_ENABLE_SHIP_FARAWAY_ISLAND, FLAG_DEFEATED_MEW, "HOENN · FARAWAY ISLAND",
        "Bring the Old Sea Map to the ferry\nattendant in Lilycove.\nLook in the tall grass on the island."),
    LEGEND(DEOXYS, FLAG_ENABLE_SHIP_BIRTH_ISLAND, FLAG_BATTLED_DEOXYS, "HOENN · BIRTH ISLAND",
        "Bring the Aurora Ticket to the ferry\nattendant in Lilycove.\nFollow the moving triangle."),
    LEGEND(LUGIA, FLAG_SE_RECEIVED_SILVER_WING, FLAG_SE_LUGIA_DONE, "JOHTO · WHIRL ISLANDS",
        "Take Jasmine's Silver Wing into the\nWhirl Islands and find the deepest\nchamber."),
    LEGEND(HO_OH, FLAG_SE_RECEIVED_RAINBOW_WING, FLAG_SE_HO_OH_DONE, "JOHTO · BELL TOWER",
        "Take Morty's Rainbow Wing to the\ntop of the Bell Tower in Ecruteak."),
    LEGEND(ARTICUNO, FLAG_WORLD_MAP_FUCHSIA_CITY, FLAG_FOUGHT_ARTICUNO, "KANTO · SEAFOAM ISLANDS",
        "Search the lowest floor of the\nSeafoam Islands, west of Route 19."),
    LEGEND(ZAPDOS, FLAG_WORLD_MAP_CERULEAN_CITY, FLAG_FOUGHT_ZAPDOS, "KANTO · POWER PLANT",
        "Follow the water on Route 10\nto the Power Plant."),
    LEGEND(MEWTWO, FLAG_SE_KANTO_CHAMPION, FLAG_FOUGHT_MEWTWO, "KANTO · CERULEAN CAVE",
        "Surf to the cave northwest of\nCerulean City and explore the\nlowest floor."),
    LEGEND(TAPU_KOKO, FLAG_SE_ZQ_REPORTED, FLAG_SE_LEG_TAPU_KOKO, "SEVII · KINDLE ROAD",
        "After Burnet's report, look along\nKindle Road on One Island."),
    LEGEND(TAPU_FINI, FLAG_SE_ZQ_REPORTED, FLAG_SE_LEG_TAPU_FINI, "SEVII · TREASURE BEACH",
        "After Burnet's report, look on\nTreasure Beach on One Island."),
    LEGEND(TAPU_BULU, FLAG_SE_ZQ_REPORTED, FLAG_SE_LEG_TAPU_BULU, "SEVII · BERRY FOREST",
        "After Burnet's report, explore\nBerry Forest on Three Island."),
    LEGEND(TAPU_LELE, FLAG_SE_ZQ_REPORTED, FLAG_SE_LEG_TAPU_LELE, "SEVII · MEMORIAL PILLAR",
        "After Burnet's report, head to\nMemorial Pillar from Five Isle Meadow."),
    LEGEND(NIHILEGO, FLAG_SE_ZQ_REPORTED, FLAG_SE_LEG_NIHILEGO, "SEVII · CAPE BRINK",
        "After Burnet's report, search\nCape Brink on Two Island."),
    LEGEND(DIALGA, FLAG_SE_VISITED_CELESTIC_TOWN_SINNOH, FLAG_SN_DONE_DIALGA, "SINNOH · SPEAR PILLAR",
        "Climb Mt. Coronet to Spear Pillar.\nLook to the left of the altar."),
    LEGEND(PALKIA, FLAG_SE_VISITED_CELESTIC_TOWN_SINNOH, FLAG_SN_DONE_PALKIA, "SINNOH · SPEAR PILLAR",
        "Climb Mt. Coronet to Spear Pillar.\nLook to the right of the altar."),
    LEGEND(GIRATINA, FLAG_SE_CORONET_STARTED, FLAG_SN_DONE_GIRATINA, "SINNOH · TURNBACK CAVE",
        "Find Turnback Cave past Sendoff\nSpring. Read the pillars to track your\nprogress through the cave."),
    LEGEND(ARCEUS, FLAG_SE_SINNOH_LEAGUE_CLEARED, FLAG_SN_DONE_ARCEUS, "SINNOH · HALL OF ORIGIN",
        "After the Sinnoh League, inspect\nthe altar at Spear Pillar."),
};

#undef LEGEND

// Regional legend counters (AUDIT pass 64): every legendary or mythical Pokémon met in a region's
// maps, counted from the Pokédex. The Galarian birds share their number with Kanto's, so they are
// counted by their own catch flags.
static const u16 sLegendsHoenn[] = {
    SPECIES_GROUDON,
    SPECIES_KYOGRE,
    SPECIES_RAYQUAZA,
    SPECIES_REGIROCK,
    SPECIES_REGICE,
    SPECIES_REGISTEEL,
    SPECIES_LATIAS,
    SPECIES_LATIOS,
    SPECIES_MEW,
    SPECIES_DEOXYS,
    SPECIES_SOLGALEO,
    SPECIES_LUNALA,
    SPECIES_JIRACHI,
    SPECIES_XERNEAS,
    SPECIES_YVELTAL,
    SPECIES_ZYGARDE,
    SPECIES_DIANCIE,
    SPECIES_VOLCANION,
};
static const u16 sLegendsJohto[] = {
    SPECIES_LUGIA,
    SPECIES_HO_OH,
    SPECIES_SUICUNE,
    SPECIES_RAIKOU,
    SPECIES_ENTEI,
    SPECIES_CELEBI,
    SPECIES_PECHARUNT,
    SPECIES_CHI_YU,
    SPECIES_IRON_BOULDER,
    SPECIES_MIRAIDON,
    SPECIES_HOOPA,
    SPECIES_CHIEN_PAO,
    SPECIES_WO_CHIEN,
    SPECIES_WALKING_WAKE,
    SPECIES_KORAIDON,
    SPECIES_TERAPAGOS,
    SPECIES_FEZANDIPITI,
    SPECIES_IRON_CROWN,
    SPECIES_GOUGING_FIRE,
    SPECIES_IRON_LEAVES,
    SPECIES_RAGING_BOLT,
    SPECIES_OKIDOGI,
    SPECIES_MUNKIDORI,
    SPECIES_TING_LU,
    SPECIES_RESHIRAM,
};
static const u16 sLegendsKanto[] = {
    SPECIES_MEWTWO,
    SPECIES_ARTICUNO,
    SPECIES_ZAPDOS,
    SPECIES_MOLTRES,
    SPECIES_TERRAKION,
    SPECIES_LANDORUS,
    SPECIES_VICTINI,
    SPECIES_THUNDURUS,
    SPECIES_COBALION,
    SPECIES_ZEKROM,
    SPECIES_MELOETTA,
    SPECIES_KELDEO,
    SPECIES_TORNADUS,
    SPECIES_KYUREM,
    SPECIES_VIRIZION,
};
static const u16 sLegendsSevii[] = {
    SPECIES_MAGEARNA,
    SPECIES_ZERAORA,
    SPECIES_TAPU_LELE,
    SPECIES_BLACEPHALON,
    SPECIES_MARSHADOW,
    SPECIES_TAPU_KOKO,
    SPECIES_POIPOLE,
    SPECIES_TAPU_FINI,
    SPECIES_NAGANADEL,
    SPECIES_TYPE_NULL,
    SPECIES_GUZZLORD,
    SPECIES_STAKATAKA,
    SPECIES_BUZZWOLE,
    SPECIES_PHEROMOSA,
    SPECIES_COSMOG,
    SPECIES_NECROZMA,
    SPECIES_CELESTEELA,
    SPECIES_XURKITREE,
    SPECIES_KARTANA,
    SPECIES_TAPU_BULU,
    SPECIES_NIHILEGO,
};
static const u16 sLegendsSinnoh[] = {
    SPECIES_DIALGA,
    SPECIES_PALKIA,
    SPECIES_GIRATINA,
    SPECIES_ARCEUS,
    SPECIES_UXIE,
    SPECIES_MESPRIT,
    SPECIES_AZELF,
    SPECIES_HEATRAN,
    SPECIES_REGIGIGAS,
    SPECIES_REGIDRAGO,
    SPECIES_REGIELEKI,
    SPECIES_CRESSELIA,
    SPECIES_DARKRAI,
    SPECIES_SHAYMIN,
    SPECIES_ZACIAN,
    SPECIES_ZAMAZENTA,
    SPECIES_CALYREX,
    SPECIES_MELTAN,
    SPECIES_MELMETAL,
    SPECIES_SPECTRIER,
    SPECIES_GLASTRIER,
    SPECIES_ENAMORUS,
    SPECIES_KUBFU,
    SPECIES_ZARUDE,
    SPECIES_MANAPHY,
    SPECIES_ETERNATUS,
};

static u32 CountCaughtSpecies(const u16 *list, u32 count)
{
    u32 caught = 0;
    for (u32 i = 0; i < count; i++)
        caught += GetSetPokedexFlag(SpeciesToNationalPokedexNum(list[i]), FLAG_GET_CAUGHT) != 0;
    return caught;
}

static void LegendCounter(struct JournalBuilder *b, const u8 *title, const u8 *place, u32 caught, u32 total, bool32 known)
{
    if (!known && caught == 0)
        return;
    struct JournalEntry *e = Add(b, JOURNAL_SECTION_LEGENDARIES, title);
    if (e == NULL)
        return;
    e->place = place;
    e->total = total;
    e->progress = caught;
    if (caught >= total)
    {
        e->text = COMPOUND_STRING("Every legendary Pokémon met in this\nregion is in your Pokédex.");
        e->status = JOURNAL_STATUS_DONE;
    }
    else
    {
        e->text = COMPOUND_STRING("Legendary and mythical Pokémon wait\nin far corners of this region. The\nPokédex counts those you caught.");
    }
}

static void BuildLegendCounters(struct JournalBuilder *b)
{
    u32 galar = !!FlagGet(FLAG_SE_LEG_ARTICUNO_GALAR) + !!FlagGet(FLAG_SE_LEG_ZAPDOS_GALAR) + !!FlagGet(FLAG_SE_LEG_MOLTRES_GALAR);

    LegendCounter(b, COMPOUND_STRING("Legends of Hoenn"), COMPOUND_STRING("HOENN"),
                  CountCaughtSpecies(sLegendsHoenn, ARRAY_COUNT(sLegendsHoenn)), ARRAY_COUNT(sLegendsHoenn), FlagGet(FLAG_SYS_GAME_CLEAR));
    LegendCounter(b, COMPOUND_STRING("Legends of Johto"), COMPOUND_STRING("JOHTO"),
                  CountCaughtSpecies(sLegendsJohto, ARRAY_COUNT(sLegendsJohto)), ARRAY_COUNT(sLegendsJohto), VarGet(VAR_SE_JOHTO_ARRIVAL) != 0);
    LegendCounter(b, COMPOUND_STRING("Legends of Kanto"), COMPOUND_STRING("KANTO"),
                  CountCaughtSpecies(sLegendsKanto, ARRAY_COUNT(sLegendsKanto)), ARRAY_COUNT(sLegendsKanto), VarGet(VAR_SE_KANTO_ARRIVAL) != 0);
    LegendCounter(b, COMPOUND_STRING("Legends of Sevii"), COMPOUND_STRING("SEVII ISLANDS"),
                  CountCaughtSpecies(sLegendsSevii, ARRAY_COUNT(sLegendsSevii)), ARRAY_COUNT(sLegendsSevii), VarGet(VAR_SE_SEVII_ALOLA_STORY) != 0 || VarGet(VAR_SE_ZQ_STATE) != 0);
    LegendCounter(b, COMPOUND_STRING("Legends of Sinnoh"), COMPOUND_STRING("SINNOH"),
                  CountCaughtSpecies(sLegendsSinnoh, ARRAY_COUNT(sLegendsSinnoh)) + galar, ARRAY_COUNT(sLegendsSinnoh) + 3, VarGet(VAR_SE_SINNOH_ARRIVAL) != 0);
}

static void BuildLegendaryJournal(struct JournalBuilder *b)
{
    for (u32 i = 0; i < ARRAY_COUNT(sJournalLegends); i++)
    {
        const struct JournalLegend *legend = &sJournalLegends[i];
        enum NationalDexOrder number = SpeciesToNationalPokedexNum(legend->species);
        bool32 caught = GetSetPokedexFlag(number, FLAG_GET_CAUGHT);
        bool32 resolved = FlagGet(legend->encounterFlag);
        if (!caught && !resolved && !FlagGet(legend->discoveryFlag) && !GetSetPokedexFlag(number, FLAG_GET_SEEN))
            continue;

        struct JournalEntry *e = Add(b, JOURNAL_SECTION_LEGENDARIES, GetSpeciesName(legend->species));
        if (e == NULL)
            return;
        e->place = legend->place;
        e->text = legend->hint;
        if (caught || resolved)
        {
            e->status = JOURNAL_STATUS_DONE;
            e->text = caught ? COMPOUND_STRING("Registered as caught in the Pokédex.")
                             : COMPOUND_STRING("You finished the encounter.\nCaught data is still missing.");
        }
    }
}

static void Main_Epilogue(struct JournalBuilder *b)
{
    struct JournalEntry *e;

    if (FlagGet(FLAG_SE_HEARD_NORMAN_EPILOGUE))
    {
        e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Journey's End"));
        SET(e, "MAIN STORY COMPLETE", "Norman is proud of you. There's\nstill plenty to see and do in every\nregion.");
        if (e != NULL)
            e->status = JOURNAL_STATUS_DONE;
        return;
    }
    if (!FlagGet(FLAG_SE_KANTO_CHAMPION) || !IsRocketCaseClosed() || !IsGalacticCaseClosed()
     || !HasTrainerBeenFought(TRAINER_SE_RED))
        return;
    e = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Journey's End"));
    SET(e, "HOENN · PETALBURG CITY", "Visit Norman at the Petalburg City\nGym. He wants to hear about your\njourney.");
    if (e != NULL)
        e->isNext = TRUE;
}

// ---------------------------------------------------------------------------

static void Main_KantoCampaign(struct JournalBuilder *b)
{
    struct JournalEntry *entry = Add(b, JOURNAL_SECTION_MAIN, COMPOUND_STRING("Kanto field survey"));

    if (entry == NULL)
        return;

    entry->total = 1;
    if (FlagGet(FLAG_BADGE09_GET))
    {
        SET(entry, "KANTO · PEWTER CITY", "You earned the Boulder Badge.");
        entry->progress = 1;
        entry->status = JOURNAL_STATUS_DONE;
        return;
    }

    entry->isNext = TRUE;
    if (!FlagGet(FLAG_SFR_DEXNAV_GET))
        SET(entry, "KANTO · ROUTE 2", "An assistant near Viridian City\ncan install the DexNav. Continue\nthrough the forest to Pewter City.");
    else
        SET(entry, "KANTO · PEWTER CITY", "Head through Viridian Forest\nand challenge Brock at the Gym.");
}

u32 SE_Journal_Build(struct JournalEntry *entries, u32 max)
{
    struct JournalBuilder b = { .entries = entries, .count = 0, .max = max };
    u32 i;

    if (VarGet(VAR_REGIONS_CAMPAIGN) == REGIONS_CAMPAIGN_KANTO)
    {
        Main_KantoCampaign(&b);
        return b.count;
    }

    Main_Epilogue(&b);
    Main_Hoenn(&b);
    Main_Johto(&b);
    Main_RocketCase(&b);
    Main_Kanto(&b);
    Main_Sinnoh(&b);
    Main_GalacticCase(&b);
    SE_Journal_BuildSide(&b);
    SE_Journal_BuildHelp(&b);
    SE_Journal_BuildActivities(&b);
    Side_CoronetInvestigation(&b);
    Side_LisiaTour(&b);
    Side_Plates(&b);
    BuildLegendCounters(&b);
    BuildLegendaryJournal(&b);

    // With nothing left in the main story, the NEXT OBJECTIVE card says so
    for (i = 0; i < b.count; i++)
        if (entries[i].isNext)
            break;
    if (i == b.count && FlagGet(FLAG_SE_HEARD_NORMAN_EPILOGUE))
        entries[0].isNext = TRUE;
    return b.count;
}

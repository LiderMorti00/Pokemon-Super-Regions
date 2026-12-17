#include "global.h"
#include "event_data.h"
#include "item.h"
#include "se_ships.h"
#include "strings.h"
#include "constants/items.h"

// Super Emerald: which ships the player can take, in one place. The sailors' menus
// (data/scripts/se_ships.inc and the LILYCOVE harbor), the sea lanes of the POKéNAV
// world map and the POKéNAV port card all ask SeIsShipRouteOpen, so the map never
// announces a trip that the port does not offer.

static bool32 HasItem(u16 item)
{
    return CheckBagHasItem(item, 1);
}

bool32 SeIsShipRouteOpen(u32 from, u32 to)
{
    bool32 hoennLeague = FlagGet(FLAG_SYS_GAME_CLEAR);

    switch (to)
    {
    case SE_PORT_OLIVINE:
        return HasItem(ITEM_JOHTO_TICKET) || VarGet(VAR_SE_JOHTO_ARRIVAL) != 0
            || FlagGet(FLAG_SE_JOHTO_INITIALIZED) || FlagGet(FLAG_SE_RECEIVED_JOHTO_TICKET);
    case SE_PORT_SLATEPORT:
        if (from == SE_PORT_LILYCOVE)
            return hoennLeague;
        return TRUE;
    case SE_PORT_VERMILION:
        // The Rainbow Pass comes from Kanto and also recovers the route for older saves.
        return FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED) || HasItem(ITEM_RAINBOW_PASS);
    case SE_PORT_CANALAVE:
        return HasItem(ITEM_CANALAVE_TICKET) || VarGet(VAR_SE_SINNOH_ARRIVAL) != 0
            || FlagGet(FLAG_SE_SINNOH_INITIALIZED) || FlagGet(FLAG_SE_RECEIVED_CANALAVE_TICKET);
    case SE_PORT_SEVII:
        return HasItem(ITEM_RAINBOW_PASS);
    case SE_PORT_LILYCOVE:
        return hoennLeague;
    case SE_PORT_FRONTIER:
        return hoennLeague && FlagGet(FLAG_MET_SCOTT_ON_SS_TIDAL);
    case SE_PORT_SOUTHERN_ISLAND:
        return FlagGet(FLAG_ENABLE_SHIP_SOUTHERN_ISLAND) && HasItem(ITEM_EON_TICKET);
    case SE_PORT_BIRTH_ISLAND:
        return FlagGet(FLAG_ENABLE_SHIP_BIRTH_ISLAND) && HasItem(ITEM_AURORA_TICKET);
    case SE_PORT_FARAWAY_ISLAND:
        return FlagGet(FLAG_ENABLE_SHIP_FARAWAY_ISLAND) && HasItem(ITEM_OLD_SEA_MAP);
    case SE_PORT_NAVEL_ROCK:
        return FlagGet(FLAG_ENABLE_SHIP_NAVEL_ROCK) && HasItem(ITEM_MYSTIC_TICKET);
    }
    return FALSE;
}

// special: VAR_0x8008 = the port the player is at, VAR_0x800B = the destination
bool8 SeShipRouteOpen(void)
{
    return SeIsShipRouteOpen(gSpecialVar_0x8008, gSpecialVar_0x800B);
}

// The ships of each port, in the order of the sailor's menu. Expeditions (event tickets) are
// only listed once the ticket is in the bag, so the card never gives them away.
static const u8 sPortDests_Slateport[] = { SE_PORT_LILYCOVE, SE_PORT_FRONTIER, SE_PORT_OLIVINE, SE_PORT_VERMILION, SE_PORT_CANALAVE, SE_PORT_NONE };
static const u8 sPortDests_Lilycove[]  = { SE_PORT_SLATEPORT, SE_PORT_FRONTIER, SE_PORT_SOUTHERN_ISLAND, SE_PORT_BIRTH_ISLAND, SE_PORT_FARAWAY_ISLAND, SE_PORT_NAVEL_ROCK, SE_PORT_NONE };
static const u8 sPortDests_Vermilion[] = { SE_PORT_SLATEPORT, SE_PORT_OLIVINE, SE_PORT_CANALAVE, SE_PORT_SEVII, SE_PORT_NONE };
static const u8 sPortDests_Olivine[]   = { SE_PORT_SLATEPORT, SE_PORT_VERMILION, SE_PORT_CANALAVE, SE_PORT_NONE };
static const u8 sPortDests_Canalave[]  = { SE_PORT_SLATEPORT, SE_PORT_OLIVINE, SE_PORT_VERMILION, SE_PORT_NONE };

const u8 *SeGetPortDestinations(u32 port)
{
    switch (port)
    {
    case SE_PORT_SLATEPORT: return sPortDests_Slateport;
    case SE_PORT_LILYCOVE:  return sPortDests_Lilycove;
    case SE_PORT_VERMILION: return sPortDests_Vermilion;
    case SE_PORT_OLIVINE:   return sPortDests_Olivine;
    case SE_PORT_CANALAVE:  return sPortDests_Canalave;
    }
    return NULL;
}

bool32 SeIsExpeditionDest(u32 dest)
{
    return dest >= SE_PORT_SOUTHERN_ISLAND && dest <= SE_PORT_NAVEL_ROCK;
}

static const u8 *const sPortNames[] =
{
    [SE_PORT_OLIVINE]         = COMPOUND_STRING("OLIVINE"),
    [SE_PORT_SLATEPORT]       = COMPOUND_STRING("SLATEPORT"),
    [SE_PORT_VERMILION]       = COMPOUND_STRING("VERMILION"),
    [SE_PORT_CANALAVE]        = COMPOUND_STRING("CANALAVE"),
    [SE_PORT_SEVII]           = COMPOUND_STRING("SEVII ISLANDS"),
    [SE_PORT_LILYCOVE]        = COMPOUND_STRING("LILYCOVE"),
    [SE_PORT_FRONTIER]        = COMPOUND_STRING("BATTLE FRONTIER"),
    [SE_PORT_SOUTHERN_ISLAND] = COMPOUND_STRING("SOUTHERN ISLAND"),
    [SE_PORT_BIRTH_ISLAND]    = COMPOUND_STRING("BIRTH ISLAND"),
    [SE_PORT_FARAWAY_ISLAND]  = COMPOUND_STRING("FARAWAY ISLAND"),
    [SE_PORT_NAVEL_ROCK]      = COMPOUND_STRING("NAVEL ROCK"),
};

const u8 *SeGetPortName(u32 port)
{
    if (port == SE_PORT_NONE || port >= ARRAY_COUNT(sPortNames))
        return gText_EmptyString2;
    return sPortNames[port];
}

// What a closed route still needs, in a few words
const u8 *SeGetShipRequirement(u32 from, u32 to)
{
    switch (to)
    {
    case SE_PORT_OLIVINE:   return COMPOUND_STRING("Ask Norman");
    case SE_PORT_VERMILION: return COMPOUND_STRING("After JOHTO LEAGUE");
    case SE_PORT_CANALAVE:
        if (FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED))
            return COMPOUND_STRING("Ask Prof. Birch");
        return COMPOUND_STRING("After JOHTO LEAGUE");
    case SE_PORT_SEVII:     return COMPOUND_STRING("Pass from Bill");
    case SE_PORT_FRONTIER:
        if (FlagGet(FLAG_SYS_GAME_CLEAR))
            return COMPOUND_STRING("Meet Scott aboard"); // the card adds "the S.S. Tidal"
        return COMPOUND_STRING("After HOENN LEAGUE");
    case SE_PORT_SLATEPORT:
    case SE_PORT_LILYCOVE:  return COMPOUND_STRING("After HOENN LEAGUE");
    }
    return gText_EmptyString2;
}

// ---------------------------------------------------------------------------
// POKéNAV region map card (SELECT on a port or on a place with rematches)

#include "region_map.h"
#include "sinnoh_specials.h"
#include "constants/region_map_sections.h"

static u32 GetPortForMapSec(u32 mapSecId)
{
    switch (mapSecId)
    {
    case MAPSEC_SLATEPORT_CITY: return SE_PORT_SLATEPORT;
    case MAPSEC_LILYCOVE_CITY:  return SE_PORT_LILYCOVE;
    case MAPSEC_VERMILION_CITY: return SE_PORT_VERMILION;
    case MAPSEC_OLIVINE_CITY:   return SE_PORT_OLIVINE;
    case MAPSEC_CANALAVE_CITY:  return SE_PORT_CANALAVE;
    }
    return SE_PORT_NONE;
}

// The heading of the ships card: the port the ships leave from. Only the card uses it, so the
// city names of the map and of every other screen stay as they are.
const u8 *SeGetPokenavCardTitle(u32 mapSecId)
{
    switch (GetPortForMapSec(mapSecId))
    {
    case SE_PORT_SLATEPORT: return COMPOUND_STRING("SLATEPORT HARBOR");
    case SE_PORT_LILYCOVE:  return COMPOUND_STRING("LILYCOVE HARBOR");
    case SE_PORT_VERMILION: return COMPOUND_STRING("VERMILION HARBOR");
    case SE_PORT_OLIVINE:   return COMPOUND_STRING("OLIVINE PORT");
    case SE_PORT_CANALAVE:  return COMPOUND_STRING("CANALAVE PORT");
    }
    return NULL;
}

u32 SeGetPokenavCardType(u32 mapSecId)
{
    if (GetPortForMapSec(mapSecId) != SE_PORT_NONE)
        return SE_CARD_SHIPS;
    switch (mapSecId)
    {
    case MAPSEC_INDIGO_PLATEAU:
    case MAPSEC_SAFFRON_CITY:
        if (FlagGet(FLAG_SE_KANTO_CHAMPION))
            return SE_CARD_REMATCHES;
        break;
    case MAPSEC_SURVIVAL_AREA:
    case MAPSEC_POKEMON_LEAGUE_SINNOH:
        if (FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED))
            return SE_CARD_REMATCHES;
        break;
    }
    return SE_CARD_NONE;
}

static u32 AddLine(struct SePokenavCardLine *lines, u32 n, const u8 *text, u32 style)
{
    if (n < SE_CARD_MAX_LINES)
    {
        lines[n].text = text;
        lines[n].style = style;
        n++;
    }
    return n;
}

static const u8 sText_AgainTomorrow[] = _("  Again tomorrow");

static u32 AddRematch(struct SePokenavCardLine *lines, u32 n, const u8 *name, bool32 doneToday)
{
    if (!doneToday)
        return AddLine(lines, n, name, SE_CARD_LINE_OPEN);
    n = AddLine(lines, n, name, SE_CARD_LINE_CLOSED);
    return AddLine(lines, n, sText_AgainTomorrow, SE_CARD_LINE_NOTE);
}

static const u8 *const sDojoLeaderNames[16] =
{
    COMPOUND_STRING("BROCK"), COMPOUND_STRING("MISTY"), COMPOUND_STRING("LT. SURGE"), COMPOUND_STRING("ERIKA"),
    COMPOUND_STRING("KOGA"), COMPOUND_STRING("SABRINA"), COMPOUND_STRING("BLAINE"), COMPOUND_STRING("BLUE"),
    COMPOUND_STRING("FALKNER"), COMPOUND_STRING("BUGSY"), COMPOUND_STRING("WHITNEY"), COMPOUND_STRING("MORTY"),
    COMPOUND_STRING("CHUCK"), COMPOUND_STRING("JASMINE"), COMPOUND_STRING("PRYCE"), COMPOUND_STRING("CLAIR"),
};

// Same order as sBattlegroundLeaderFlags in sinnoh_specials.c
static const struct { const u8 *name; u16 dailyFlag; } sBattlegroundLeaders[8] =
{
    { COMPOUND_STRING("ROARK"),    FLAG_DAILY_SN_BG_ROARK },
    { COMPOUND_STRING("GARDENIA"), FLAG_DAILY_SN_BG_GARDENIA },
    { COMPOUND_STRING("WAKE"),     FLAG_DAILY_SN_BG_WAKE },
    { COMPOUND_STRING("MAYLENE"),  FLAG_DAILY_SN_BG_MAYLENE },
    { COMPOUND_STRING("FANTINA"),  FLAG_DAILY_SN_BG_FANTINA },
    { COMPOUND_STRING("CANDICE"),  FLAG_DAILY_SN_BG_CANDICE },
    { COMPOUND_STRING("BYRON"),    FLAG_DAILY_SN_BG_BYRON },
    { COMPOUND_STRING("VOLKNER"),  FLAG_DAILY_SN_BG_VOLKNER },
};

u32 SeBuildPokenavCard(u32 mapSecId, struct SePokenavCardLine *lines)
{
    u32 i, n = 0;
    u32 port = GetPortForMapSec(mapSecId);

    if (port != SE_PORT_NONE)
    {
        const u8 *dests = SeGetPortDestinations(port);

        if ((port == SE_PORT_SLATEPORT || port == SE_PORT_LILYCOVE) && !FlagGet(FLAG_SYS_GAME_CLEAR))
        {
            n = AddLine(lines, n, COMPOUND_STRING("Ships sail after the"), SE_CARD_LINE_CLOSED);
            return AddLine(lines, n, COMPOUND_STRING("HOENN LEAGUE."), SE_CARD_LINE_CLOSED);
        }
        for (i = 0; dests[i] != SE_PORT_NONE; i++)
        {
            if (SeIsShipRouteOpen(port, dests[i]))
            {
                n = AddLine(lines, n, SeGetPortName(dests[i]), SE_CARD_LINE_OPEN);
            }
            else if (!SeIsExpeditionDest(dests[i])) // never give an expedition away
            {
                n = AddLine(lines, n, SeGetPortName(dests[i]), SE_CARD_LINE_CLOSED);
                if (dests[i] == SE_PORT_FRONTIER && FlagGet(FLAG_SYS_GAME_CLEAR))
                {
                    n = AddLine(lines, n, COMPOUND_STRING("Meet Scott aboard"), SE_CARD_LINE_NOTE);
                    n = AddLine(lines, n, COMPOUND_STRING("the S.S. Tidal"), SE_CARD_LINE_NOTE);
                }
                else
                {
                    n = AddLine(lines, n, SeGetShipRequirement(port, dests[i]), SE_CARD_LINE_NOTE);
                }
            }
        }
        return n;
    }

    switch (mapSecId)
    {
    case MAPSEC_INDIGO_PLATEAU:
        n = AddRematch(lines, n, COMPOUND_STRING("ELITE FOUR"), FlagGet(FLAG_DAILY_SE_KANTO_LEAGUE));
        n = AddRematch(lines, n, COMPOUND_STRING("ORO (outside)"), FlagGet(FLAG_DAILY_SE_RIVAL_ORO));
        break;
    case MAPSEC_POKEMON_LEAGUE_SINNOH:
        n = AddRematch(lines, n, COMPOUND_STRING("ELITE FOUR"), FlagGet(FLAG_DAILY_SE_SINNOH_LEAGUE));
        break;
    case MAPSEC_SAFFRON_CITY:
    {
        u8 leaders[4];
        SeGetDojoLeadersToday(leaders);
        n = AddLine(lines, n, COMPOUND_STRING("At the DOJO today:"), SE_CARD_LINE_NOTE);
        for (i = 0; i < 4; i++)
            n = AddRematch(lines, n, sDojoLeaderNames[leaders[i]], FlagGet(FLAG_DAILY_SE_DOJO_BROCK + leaders[i]));
        break;
    }
    case MAPSEC_SURVIVAL_AREA:
    {
        u32 picked = SeGetBattlegroundLeadersToday(NULL);
        n = AddRematch(lines, n, COMPOUND_STRING("LUCAS"), FlagGet(FLAG_DAILY_SE_RIVAL_LUCAS));
        for (i = 0; i < ARRAY_COUNT(sBattlegroundLeaders); i++)
        {
            if (picked & (1u << i))
                n = AddRematch(lines, n, sBattlegroundLeaders[i].name, FlagGet(sBattlegroundLeaders[i].dailyFlag));
        }
        break;
    }
    }
    return n;
}

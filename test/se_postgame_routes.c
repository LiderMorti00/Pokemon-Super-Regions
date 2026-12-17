#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "script.h"
#include "se_ships.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/se_ships.h"

extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddHelixFossilToList[];
extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddDomeFossilToList[];
extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddOldAmberToList[];

// Super Emerald: after the Johto League the player picks the next region. Both orders must
// open the same ships, whichever region comes first, and never strand the player away from Hoenn.

static void SetUpJohtoLeagueCleared(void)
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_JOHTO_TICKET, 1);
    VarSet(VAR_SE_JOHTO_ARRIVAL, 1);
    FlagSet(FLAG_SE_JOHTO_LEAGUE_CLEARED);
}

TEST("SE postgame: before the Johto League only Olivine and Slateport are linked")
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_JOHTO_TICKET, 1);
    VarSet(VAR_SE_JOHTO_ARRIVAL, 1);

    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_SLATEPORT));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
}

TEST("SE postgame: Sinnoh first, then Kanto and the Sevii Islands")
{
    SetUpJohtoLeagueCleared();
    // Kanto opens with the League; Sinnoh waits for Prof. Birch's ticket.
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));

    AddBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    VarSet(VAR_SE_SINNOH_ARRIVAL, 1);
    // Home is always one ship away from Canalave.
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_VERMILION));

    // Losing the ticket (sold or tossed) keeps the route once the player has arrived.
    RemoveBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));

    // Kanto afterwards: Vermilion is still open, the islands wait for Bill's pass.
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    AddBagItem(ITEM_RAINBOW_PASS, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SLATEPORT));
}

TEST("SE postgame: Kanto and the Sevii Islands first, then Sinnoh")
{
    SetUpJohtoLeagueCleared();
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    FlagSet(FLAG_SE_KANTO_INITIALIZED);
    AddBagItem(ITEM_RAINBOW_PASS, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_OLIVINE));

    // Canalave still needs Prof. Birch, from any port.
    EXPECT(!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
    AddBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
}

TEST("SE postgame: Canalave remains reachable in older saves without an arrival record")
{
    static const u16 legacyFlags[] = {FLAG_SE_SINNOH_INITIALIZED, FLAG_SE_RECEIVED_CANALAVE_TICKET};

    for (u32 i = 0; i < ARRAY_COUNT(legacyFlags); i++)
    {
        EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
        FlagSet(legacyFlags[i]);
        EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
        EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
        EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));
        FlagClear(legacyFlags[i]);
    }
}

TEST("SE postgame: the port card names what a closed route still needs")
{
    SetUpJohtoLeagueCleared();
    EXPECT(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE) != NULL);
    EXPECT_EQ(StringCompare(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE), COMPOUND_STRING("Ask Prof. Birch")), 0);
}

TEST("SE postgame: leaving a cruise with a field move clears the destination and sailing state")
{
    static void (*const resetAfterFieldMove[])(void) = {
        Overworld_ResetStateAfterFly,
        Overworld_ResetStateAfterTeleport,
        Overworld_ResetStateAfterDigEscRope,
    };

    for (u32 i = 0; i < ARRAY_COUNT(resetAfterFieldMove); i++)
    {
        VarSet(VAR_SE_CRUISE_STATE, 2);
        VarSet(VAR_SE_CRUISE_DEST, SE_PORT_CANALAVE);
        FlagSet(FLAG_SYS_CRUISE_MODE);

        resetAfterFieldMove[i]();

        EXPECT_EQ(VarGet(VAR_SE_CRUISE_STATE), 0);
        EXPECT_EQ(VarGet(VAR_SE_CRUISE_DEST), 0);
        EXPECT(!FlagGet(FLAG_SYS_CRUISE_MODE));
    }
}

TEST("SE postgame: Cinnabar needs the fossil in the Bag even if it was obtained before")
{
    static const struct {
        const u8 *script;
        u16 item;
        u16 obtained;
        u16 revived;
    } fossils[] = {
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddHelixFossilToList, ITEM_HELIX_FOSSIL, FLAG_GOT_HELIX_FOSSIL, FLAG_REVIVED_HELIX},
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddDomeFossilToList, ITEM_DOME_FOSSIL, FLAG_GOT_DOME_FOSSIL, FLAG_REVIVED_DOME},
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddOldAmberToList, ITEM_OLD_AMBER, FLAG_GOT_OLD_AMBER, FLAG_REVIVED_AMBER},
    };

    for (u32 i = 0; i < ARRAY_COUNT(fossils); i++)
    {
        FlagSet(fossils[i].obtained);
        EXPECT(AddBagItem(fossils[i].item, 1));
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, TRUE);

        EXPECT(RemoveBagItem(fossils[i].item, 1));
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, FALSE);

        EXPECT(AddBagItem(fossils[i].item, 1));
        FlagSet(fossils[i].revived);
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, FALSE);
    }
}

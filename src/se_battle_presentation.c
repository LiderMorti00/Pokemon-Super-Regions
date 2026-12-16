#include "global.h"
#include "graphics.h"
#include "battle.h"
#include "battle_message.h"
#include "bg.h"
#include "constants/battle.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "international_string_util.h"
#include "palette.h"
#include "safari_zone.h"
#include "text.h"
#include "window.h"
#include "se_battle_presentation.h"

static const u32 sFieldTiles[] = INCGFX_U32("graphics/battle_environment/modern/field/tiles.png", ".4bpp.smol");
static const u32 sFieldMap[] = INCGFX_U32("graphics/battle_environment/modern/field/map.bin", ".smolTM");
static const u16 sFieldPalette[] = INCGFX_U16("graphics/battle_environment/modern/field/palette.pal", ".gbapal");

static const u32 sForestTiles[] = INCGFX_U32("graphics/battle_environment/modern/forest/tiles.png", ".4bpp.smol");
static const u32 sForestMap[] = INCGFX_U32("graphics/battle_environment/modern/forest/map.bin", ".smolTM");
static const u16 sForestPalette[] = INCGFX_U16("graphics/battle_environment/modern/forest/palette.pal", ".gbapal");

static const u32 sWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/water/tiles.png", ".4bpp.smol");
static const u32 sWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/water/map.bin", ".smolTM");
static const u16 sWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/water/palette.pal", ".gbapal");

static const u32 sSandTiles[] = INCGFX_U32("graphics/battle_environment/modern/sand/tiles.png", ".4bpp.smol");
static const u32 sSandMap[] = INCGFX_U32("graphics/battle_environment/modern/sand/map.bin", ".smolTM");
static const u16 sSandPalette[] = INCGFX_U16("graphics/battle_environment/modern/sand/palette.pal", ".gbapal");

static const u32 sMountainTiles[] = INCGFX_U32("graphics/battle_environment/modern/mountain/tiles.png", ".4bpp.smol");
static const u32 sMountainMap[] = INCGFX_U32("graphics/battle_environment/modern/mountain/map.bin", ".smolTM");
static const u16 sMountainPalette[] = INCGFX_U16("graphics/battle_environment/modern/mountain/palette.pal", ".gbapal");

static const u32 sCaveTiles[] = INCGFX_U32("graphics/battle_environment/modern/cave/tiles.png", ".4bpp.smol");
static const u32 sCaveMap[] = INCGFX_U32("graphics/battle_environment/modern/cave/map.bin", ".smolTM");
static const u16 sCavePalette[] = INCGFX_U16("graphics/battle_environment/modern/cave/palette.pal", ".gbapal");

static const u32 sSnowTiles[] = INCGFX_U32("graphics/battle_environment/modern/snow/tiles.png", ".4bpp.smol");
static const u32 sSnowMap[] = INCGFX_U32("graphics/battle_environment/modern/snow/map.bin", ".smolTM");
static const u16 sSnowPalette[] = INCGFX_U16("graphics/battle_environment/modern/snow/palette.pal", ".gbapal");

static const u32 sIndoorTiles[] = INCGFX_U32("graphics/battle_environment/modern/indoor/tiles.png", ".4bpp.smol");
static const u32 sIndoorMap[] = INCGFX_U32("graphics/battle_environment/modern/indoor/map.bin", ".smolTM");
static const u16 sIndoorPalette[] = INCGFX_U16("graphics/battle_environment/modern/indoor/palette.pal", ".gbapal");

static const u32 sForestWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/forest-water/tiles.png", ".4bpp.smol");
static const u32 sForestWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/forest-water/map.bin", ".smolTM");
static const u16 sForestWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/forest-water/palette.pal", ".gbapal");

static const u32 sMarshTiles[] = INCGFX_U32("graphics/battle_environment/modern/marsh/tiles.png", ".4bpp.smol");
static const u32 sMarshMap[] = INCGFX_U32("graphics/battle_environment/modern/marsh/map.bin", ".smolTM");
static const u16 sMarshPalette[] = INCGFX_U16("graphics/battle_environment/modern/marsh/palette.pal", ".gbapal");

static const u32 sCaveIceTiles[] = INCGFX_U32("graphics/battle_environment/modern/cave-ice/tiles.png", ".4bpp.smol");
static const u32 sCaveIceMap[] = INCGFX_U32("graphics/battle_environment/modern/cave-ice/map.bin", ".smolTM");
static const u16 sCaveIcePalette[] = INCGFX_U16("graphics/battle_environment/modern/cave-ice/palette.pal", ".gbapal");

static const u32 sCaveWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/cave-water/tiles.png", ".4bpp.smol");
static const u32 sCaveWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/cave-water/map.bin", ".smolTM");
static const u16 sCaveWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/cave-water/palette.pal", ".gbapal");

static const u32 sSnowWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/snow-water/tiles.png", ".4bpp.smol");
static const u32 sSnowWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/snow-water/map.bin", ".smolTM");
static const u16 sSnowWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/snow-water/palette.pal", ".gbapal");

static const u32 sSnowRockTiles[] = INCGFX_U32("graphics/battle_environment/modern/snow-rock/tiles.png", ".4bpp.smol");
static const u32 sSnowRockMap[] = INCGFX_U32("graphics/battle_environment/modern/snow-rock/map.bin", ".smolTM");
static const u16 sSnowRockPalette[] = INCGFX_U16("graphics/battle_environment/modern/snow-rock/palette.pal", ".gbapal");

static const u32 sCoastSandTiles[] = INCGFX_U32("graphics/battle_environment/modern/coast-sand/tiles.png", ".4bpp.smol");
static const u32 sCoastSandMap[] = INCGFX_U32("graphics/battle_environment/modern/coast-sand/map.bin", ".smolTM");
static const u16 sCoastSandPalette[] = INCGFX_U16("graphics/battle_environment/modern/coast-sand/palette.pal", ".gbapal");

static const u32 sAshTiles[] = INCGFX_U32("graphics/battle_environment/modern/ash/tiles.png", ".4bpp.smol");
static const u32 sAshMap[] = INCGFX_U32("graphics/battle_environment/modern/ash/map.bin", ".smolTM");
static const u16 sAshPalette[] = INCGFX_U16("graphics/battle_environment/modern/ash/palette.pal", ".gbapal");

static const u32 sTowerStoneTiles[] = INCGFX_U32("graphics/battle_environment/modern/tower-stone/tiles.png", ".4bpp.smol");
static const u32 sTowerStoneMap[] = INCGFX_U32("graphics/battle_environment/modern/tower-stone/map.bin", ".smolTM");
static const u16 sTowerStonePalette[] = INCGFX_U16("graphics/battle_environment/modern/tower-stone/palette.pal", ".gbapal");

static const u32 sRuinsStoneTiles[] = INCGFX_U32("graphics/battle_environment/modern/ruins-stone/tiles.png", ".4bpp.smol");
static const u32 sRuinsStoneMap[] = INCGFX_U32("graphics/battle_environment/modern/ruins-stone/map.bin", ".smolTM");
static const u16 sRuinsStonePalette[] = INCGFX_U16("graphics/battle_environment/modern/ruins-stone/palette.pal", ".gbapal");

static const u32 sIndoorWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/indoor-water/tiles.png", ".4bpp.smol");
static const u32 sIndoorWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/indoor-water/map.bin", ".smolTM");
static const u16 sIndoorWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/indoor-water/palette.pal", ".gbapal");

static const u32 sIndustrialTiles[] = INCGFX_U32("graphics/battle_environment/modern/industrial/tiles.png", ".4bpp.smol");
static const u32 sIndustrialMap[] = INCGFX_U32("graphics/battle_environment/modern/industrial/map.bin", ".smolTM");
static const u16 sIndustrialPalette[] = INCGFX_U16("graphics/battle_environment/modern/industrial/palette.pal", ".gbapal");

static const u32 sVolcanicRidgeTiles[] = INCGFX_U32("graphics/battle_environment/modern/volcanic-ridge/tiles.png", ".4bpp.smol");
static const u32 sVolcanicRidgeMap[] = INCGFX_U32("graphics/battle_environment/modern/volcanic-ridge/map.bin", ".smolTM");
static const u16 sVolcanicRidgePalette[] = INCGFX_U16("graphics/battle_environment/modern/volcanic-ridge/palette.pal", ".gbapal");

static const u32 sVolcanicCaveTiles[] = INCGFX_U32("graphics/battle_environment/modern/volcanic-cave/tiles.png", ".4bpp.smol");
static const u32 sVolcanicCaveMap[] = INCGFX_U32("graphics/battle_environment/modern/volcanic-cave/map.bin", ".smolTM");
static const u16 sVolcanicCavePalette[] = INCGFX_U16("graphics/battle_environment/modern/volcanic-cave/palette.pal", ".gbapal");

static const u32 sManorTiles[] = INCGFX_U32("graphics/battle_environment/modern/manor/tiles.png", ".4bpp.smol");
static const u32 sManorMap[] = INCGFX_U32("graphics/battle_environment/modern/manor/map.bin", ".smolTM");
static const u16 sManorPalette[] = INCGFX_U16("graphics/battle_environment/modern/manor/palette.pal", ".gbapal");

static const u32 sTatamiTiles[] = INCGFX_U32("graphics/battle_environment/modern/tatami/tiles.png", ".4bpp.smol");
static const u32 sTatamiMap[] = INCGFX_U32("graphics/battle_environment/modern/tatami/map.bin", ".smolTM");
static const u16 sTatamiPalette[] = INCGFX_U16("graphics/battle_environment/modern/tatami/palette.pal", ".gbapal");

static const u32 sMineTiles[] = INCGFX_U32("graphics/battle_environment/modern/mine/tiles.png", ".4bpp.smol");
static const u32 sMineMap[] = INCGFX_U32("graphics/battle_environment/modern/mine/map.bin", ".smolTM");
static const u16 sMinePalette[] = INCGFX_U16("graphics/battle_environment/modern/mine/palette.pal", ".gbapal");

static const u32 sCharredTowerTiles[] = INCGFX_U32("graphics/battle_environment/modern/charred-tower/tiles.png", ".4bpp.smol");
static const u32 sCharredTowerMap[] = INCGFX_U32("graphics/battle_environment/modern/charred-tower/map.bin", ".smolTM");
static const u16 sCharredTowerPalette[] = INCGFX_U16("graphics/battle_environment/modern/charred-tower/palette.pal", ".gbapal");

static const u32 sGraveyardTiles[] = INCGFX_U32("graphics/battle_environment/modern/graveyard/tiles.png", ".4bpp.smol");
static const u32 sGraveyardMap[] = INCGFX_U32("graphics/battle_environment/modern/graveyard/map.bin", ".smolTM");
static const u16 sGraveyardPalette[] = INCGFX_U16("graphics/battle_environment/modern/graveyard/palette.pal", ".gbapal");

static const u32 sShipCabinTiles[] = INCGFX_U32("graphics/battle_environment/modern/ship-cabin/tiles.png", ".4bpp.smol");
static const u32 sShipCabinMap[] = INCGFX_U32("graphics/battle_environment/modern/ship-cabin/map.bin", ".smolTM");
static const u16 sShipCabinPalette[] = INCGFX_U16("graphics/battle_environment/modern/ship-cabin/palette.pal", ".gbapal");


static const u32 sSpearPillarTiles[] = INCGFX_U32("graphics/battle_environment/modern/spear-pillar/tiles.png", ".4bpp.smol");
static const u32 sSpearPillarMap[] = INCGFX_U32("graphics/battle_environment/modern/spear-pillar/map.bin", ".smolTM");
static const u16 sSpearPillarPalette[] = INCGFX_U16("graphics/battle_environment/modern/spear-pillar/palette.pal", ".gbapal");

#define BACKDROP(name) { .background = {s##name##Tiles, s##name##Map}, .palette = s##name##Palette }

static const struct SEBattleBackdrop sField = BACKDROP(Field);
static const struct SEBattleBackdrop sForest = BACKDROP(Forest);
static const struct SEBattleBackdrop sWater = BACKDROP(Water);
static const struct SEBattleBackdrop sSand = BACKDROP(Sand);
static const struct SEBattleBackdrop sMountain = BACKDROP(Mountain);
static const struct SEBattleBackdrop sCave = BACKDROP(Cave);
static const struct SEBattleBackdrop sSnow = BACKDROP(Snow);
static const struct SEBattleBackdrop sIndoor = BACKDROP(Indoor);
static const struct SEBattleBackdrop sForestWater = BACKDROP(ForestWater);
static const struct SEBattleBackdrop sMarsh = BACKDROP(Marsh);
static const struct SEBattleBackdrop sCaveIce = BACKDROP(CaveIce);
static const struct SEBattleBackdrop sCaveWater = BACKDROP(CaveWater);
static const struct SEBattleBackdrop sSnowWater = BACKDROP(SnowWater);
static const struct SEBattleBackdrop sSnowRock = BACKDROP(SnowRock);
static const struct SEBattleBackdrop sCoastSand = BACKDROP(CoastSand);
static const struct SEBattleBackdrop sAsh = BACKDROP(Ash);
static const struct SEBattleBackdrop sTowerStone = {
    .background = {sTowerStoneTiles, sTowerStoneMap},
    .palette = sTowerStonePalette,
    .keepInOverworldFog = TRUE,
};
static const struct SEBattleBackdrop sRuinsStone = BACKDROP(RuinsStone);
static const struct SEBattleBackdrop sIndoorWater = BACKDROP(IndoorWater);

static const struct SEBattleBackdrop sIndustrial = BACKDROP(Industrial);
static const struct SEBattleBackdrop sVolcanicRidge = BACKDROP(VolcanicRidge);
static const struct SEBattleBackdrop sVolcanicCave = BACKDROP(VolcanicCave);
static const struct SEBattleBackdrop sManor = BACKDROP(Manor);
static const struct SEBattleBackdrop sTatami = BACKDROP(Tatami);
static const struct SEBattleBackdrop sMine = {
    .background = {sMineTiles, sMineMap},
    .palette = sMinePalette,
    .keepInOverworldFog = TRUE,
};
static const struct SEBattleBackdrop sCharredTower = BACKDROP(CharredTower);
static const struct SEBattleBackdrop sGraveyard = {
    .background = {sGraveyardTiles, sGraveyardMap},
    .palette = sGraveyardPalette,
    .keepInOverworldFog = TRUE,
};

static const struct SEBattleBackdrop sShipCabin = BACKDROP(ShipCabin);
static const struct SEBattleBackdrop sSpearPillar = BACKDROP(SpearPillar);

#undef BACKDROP

struct SEBattleScenery
{
    const struct SEBattleBackdrop *land;
    const struct SEBattleBackdrop *water;
    const struct SEBattleBackdrop *sand;
};

static const struct SEBattleScenery *GetMapBattleScenery(u16 map)
{
    static const struct SEBattleScenery sWoods = { &sForest, &sForestWater };
    static const struct SEBattleScenery sWetlands = { &sMarsh, &sForestWater };
    static const struct SEBattleScenery sWoodedLake = { .water = &sForestWater };
    static const struct SEBattleScenery sFrozenLake = { &sSnow, &sSnowWater };
    static const struct SEBattleScenery sFrozenMountain = { &sSnowRock, &sSnowWater };
    static const struct SEBattleScenery sFrozenCave = { &sCaveIce, &sCaveWater };
    static const struct SEBattleScenery sBeach = { &sCoastSand, &sWater };
    static const struct SEBattleScenery sSandyShore = { .sand = &sCoastSand };
    static const struct SEBattleScenery sAshRoute = { .land = &sAsh };
    static const struct SEBattleScenery sTower = { .land = &sTowerStone };
    static const struct SEBattleScenery sRuins = { .land = &sRuinsStone };
    static const struct SEBattleScenery sFloodedShip = { .water = &sIndoorWater };
    static const struct SEBattleScenery sFactory = { .land = &sIndustrial };
    static const struct SEBattleScenery sVolcanicSlopes = { .land = &sVolcanicRidge };
    static const struct SEBattleScenery sVolcanicTunnels = { .land = &sVolcanicCave };
    static const struct SEBattleScenery sHauntedManor = { .land = &sManor };
    static const struct SEBattleScenery sWoodenTower = { .land = &sTatami };
    static const struct SEBattleScenery sMiningGallery = { .land = &sMine };
    static const struct SEBattleScenery sBurnedTower = { .land = &sCharredTower };
    static const struct SEBattleScenery sMountainCemetery = { .land = &sGraveyard };
    static const struct SEBattleScenery sPassengerCabin = { .land = &sShipCabin };
    static const struct SEBattleScenery sTempleSummit = { .land = &sSpearPillar };

    switch (map)
    {
    case MAP_PETALBURG_WOODS:
    case MAP_VIRIDIAN_FOREST:
    case MAP_ILEX_FOREST_HNS:
    case MAP_ETERNA_FOREST_SINNOH:
    case MAP_THREE_ISLAND_BERRY_FOREST:
        return &sWoods;
    case MAP_GREAT_MARSH_SINNOH:
    case MAP_ROUTE212_SOUTH_SINNOH:
        return &sWetlands;
    case MAP_LAKE_OF_RAGE_HNS:
    case MAP_LAKE_VERITY_SINNOH:
    case MAP_LAKE_VERITY_LOW_WATER_SINNOH:
    case MAP_LAKE_VALOR_SINNOH:
    case MAP_SENDOFF_SPRING_SINNOH:
    case MAP_ROUTE119:
    case MAP_ROUTE120:
    case MAP_SAFARI_ZONE_NORTHWEST:
    case MAP_SAFARI_ZONE_NORTH:
    case MAP_SAFARI_ZONE_SOUTHWEST:
    case MAP_SAFARI_ZONE_SOUTH:
    case MAP_SAFARI_ZONE_SOUTHEAST:
    case MAP_SAFARI_ZONE_CENTER:
    case MAP_SAFARI_ZONE_EAST:
    case MAP_SAFARI_ZONE_NORTH_FRLG:
    case MAP_SAFARI_ZONE_WEST:
    case MAP_SAFARI_ZONE_LOW_MID_HNS:
    case MAP_SAFARI_ZONE_TOP_MID_HNS:
        return &sWoodedLake;
    case MAP_LAKE_ACUITY_SINNOH:
    case MAP_ACUITY_LAKEFRONT_SINNOH:
        return &sFrozenLake;
    case MAP_MT_SILVER_SNOW_HNS:
    case MAP_MT_SILVER_SUMMIT_DAY_HNS:
        return &sFrozenMountain;
    case MAP_SHOAL_CAVE_LOW_TIDE_ICE_ROOM:
    case MAP_ISLAND_CAVE:
    case MAP_ICEBERG_RUINS_SINNOH:
    case MAP_ICE_PATH_1F_HNS:
    case MAP_ICE_PATH_B1F_HNS:
    case MAP_ICE_PATH_B2F_HNS:
    case MAP_ICE_PATH_B3F_HNS:
    case MAP_ICE_PATH_B4F_HNS:
    case MAP_FOUR_ISLAND_ICEFALL_CAVE_ENTRANCE:
    case MAP_FOUR_ISLAND_ICEFALL_CAVE_1F:
    case MAP_FOUR_ISLAND_ICEFALL_CAVE_B1F:
    case MAP_FOUR_ISLAND_ICEFALL_CAVE_BACK:
    case MAP_SNOWPOINT_TEMPLE_B1F_SINNOH:
    case MAP_SNOWPOINT_TEMPLE_B2F_SINNOH:
    case MAP_SNOWPOINT_TEMPLE_B3F_SINNOH:
    case MAP_SNOWPOINT_TEMPLE_B4F_SINNOH:
    case MAP_SNOWPOINT_TEMPLE_B5F_SINNOH:
        return &sFrozenCave;
    case MAP_ONE_ISLAND_TREASURE_BEACH:
        return &sBeach;
    case MAP_ROUTE19:
    case MAP_ROUTE20:
    case MAP_ROUTE104:
    case MAP_ROUTE105:
    case MAP_ROUTE106:
    case MAP_ROUTE107:
    case MAP_ROUTE109:
    case MAP_ROUTE115:
    case MAP_SLATEPORT_CITY:
    case MAP_LILYCOVE_CITY:
    case MAP_MOSSDEEP_CITY:
    case MAP_ROUTE213_SINNOH:
    case MAP_ROUTE222_SINNOH:
    case MAP_ROUTE224_SINNOH:
    case MAP_SUNYSHORE_CITY_SINNOH:
        return &sSandyShore;
    case MAP_ROUTE113:
        return &sAshRoute;
    case MAP_POKEMON_TOWER_1F:
    case MAP_POKEMON_TOWER_2F:
    case MAP_POKEMON_TOWER_3F:
    case MAP_POKEMON_TOWER_4F:
    case MAP_POKEMON_TOWER_5F:
    case MAP_POKEMON_TOWER_6F:
    case MAP_POKEMON_TOWER_7F:
    case MAP_LOST_TOWER_1F_SINNOH:
    case MAP_LOST_TOWER_2F_SINNOH:
    case MAP_LOST_TOWER_3F_SINNOH:
    case MAP_LOST_TOWER_4F_SINNOH:
    case MAP_LOST_TOWER_5F_SINNOH:
    case MAP_MT_PYRE_1F:
    case MAP_MT_PYRE_2F:
    case MAP_MT_PYRE_3F:
    case MAP_MT_PYRE_4F:
    case MAP_MT_PYRE_5F:
    case MAP_MT_PYRE_6F:
        return &sTower;
    case MAP_RUINS_OF_ALPH_B1F_HNS:
    case MAP_DESERT_RUINS:
    case MAP_ANCIENT_TOMB:
    case MAP_ROCK_PEAK_RUINS_SINNOH:
    case MAP_IRON_RUINS_SINNOH:
    case MAP_SKY_PILLAR_1F:
    case MAP_SKY_PILLAR_2F:
    case MAP_SKY_PILLAR_3F:
    case MAP_SKY_PILLAR_4F:
    case MAP_SKY_PILLAR_5F:
    case MAP_SOLACEON_RUINS_MANIAC_TUNNEL_ROOM_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM1_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM2_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM3_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM4_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM5_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM6_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM7_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM1_NORTHWEST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM1_SOUTHEAST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM2_NORTHEAST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM2_SOUTHEAST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM3_NORTHWEST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM3_SOUTHWEST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM4_SOUTHEAST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM5_SOUTHEAST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM5_SOUTHWEST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM6_NORTHWEST_SINNOH:
    case MAP_SOLACEON_RUINS_ROOM6_SOUTHEAST_SINNOH:
    case MAP_TURNBACK_CAVE_ENTRANCE_SINNOH:
    case MAP_TURNBACK_CAVE_ROOM1_SINNOH:
    case MAP_TURNBACK_CAVE_PILLAR1_SINNOH:
    case MAP_TURNBACK_CAVE_ROOM2_SINNOH:
    case MAP_TURNBACK_CAVE_PILLAR2_SINNOH:
    case MAP_TURNBACK_CAVE_ROOM3_SINNOH:
    case MAP_TURNBACK_CAVE_PILLAR3_SINNOH:
    case MAP_TURNBACK_CAVE_GIRATINA_ROOM_SINNOH:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER:
        return &sRuins;
    case MAP_ABANDONED_SHIP_ROOMS_B1F:
    case MAP_ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS:
        return &sFloodedShip;
    case MAP_NEW_MAUVILLE_INSIDE:
    case MAP_POWER_PLANT:
    case MAP_FUEGO_IRONWORKS_INSIDE_SINNOH:
    case MAP_ROUTE119_WEATHER_INSTITUTE_1F:
    case MAP_ROUTE119_WEATHER_INSTITUTE_2F:
    case MAP_ROCKET_HIDEOUT_B1F:
    case MAP_ROCKET_HIDEOUT_B2F:
    case MAP_ROCKET_HIDEOUT_B3F:
    case MAP_ROCKET_HIDEOUT_B4F:
    case MAP_ROCKET_HIDEOUT_B1F_HNS:
    case MAP_ROCKET_HIDEOUT_B2F_HNS:
    case MAP_ROCKET_HIDEOUT_B3F_HNS:
    case MAP_FIVE_ISLAND_ROCKET_WAREHOUSE:
    case MAP_ETERNA_CITY_GALACTIC_BUILDING_1F_SINNOH:
    case MAP_ETERNA_CITY_GALACTIC_BUILDING_2F_SINNOH:
    case MAP_GALACTIC_HQ_4F_SINNOH:
        return &sFactory;
    case MAP_MT_CHIMNEY:
    case MAP_JAGGED_PASS:
    case MAP_MT_EMBER_EXTERIOR:
    case MAP_MT_EMBER_SUMMIT:
    case MAP_STARK_MOUNTAIN_SINNOH:
        return &sVolcanicSlopes;
    case MAP_FIERY_PATH:
    case MAP_MAGMA_HIDEOUT_1F:
    case MAP_MAGMA_HIDEOUT_2F_1R:
    case MAP_MAGMA_HIDEOUT_2F_2R:
    case MAP_MAGMA_HIDEOUT_2F_3R:
    case MAP_MAGMA_HIDEOUT_3F_1R:
    case MAP_MAGMA_HIDEOUT_3F_2R:
    case MAP_MAGMA_HIDEOUT_3F_3R:
    case MAP_MAGMA_HIDEOUT_4F:
    case MAP_MT_EMBER_SUMMIT_PATH_1F:
    case MAP_MT_EMBER_SUMMIT_PATH_2F:
    case MAP_MT_EMBER_SUMMIT_PATH_3F:
    case MAP_MT_EMBER_RUBY_PATH_1F:
    case MAP_MT_EMBER_RUBY_PATH_B1F:
    case MAP_MT_EMBER_RUBY_PATH_B2F:
    case MAP_MT_EMBER_RUBY_PATH_B3F:
    case MAP_MT_EMBER_RUBY_PATH_B4F:
    case MAP_MT_EMBER_RUBY_PATH_B5F:
    case MAP_MT_EMBER_RUBY_PATH_B1F_STAIRS:
    case MAP_MT_EMBER_RUBY_PATH_B2F_STAIRS:
    case MAP_STARK_MOUNTAIN_ROOM1_SINNOH:
    case MAP_STARK_MOUNTAIN_ROOM2_WEST_SINNOH:
    case MAP_STARK_MOUNTAIN_ROOM2_EAST_SINNOH:
    case MAP_STARK_MOUNTAIN_ROOM3_SINNOH:
        return &sVolcanicTunnels;
    case MAP_OLD_CHATEAU_ENTRANCE_SINNOH:
    case MAP_OLD_CHATEAU_SIDE_ROOM_1_SINNOH:
    case MAP_OLD_CHATEAU_SIDE_ROOM_2_SINNOH:
    case MAP_OLD_CHATEAU_DINING_ROOM_SINNOH:
    case MAP_OLD_CHATEAU_2F_SINNOH:
        return &sHauntedManor;
    case MAP_SPROUT_TOWER_1F_HNS:
    case MAP_SPROUT_TOWER_2F_HNS:
    case MAP_SPROUT_TOWER_3F_HNS:
    case MAP_TIN_TOWER_1F_HNS:
    case MAP_TIN_TOWER_2F_HNS:
    case MAP_TIN_TOWER_3F_HNS:
    case MAP_TIN_TOWER_4F_HNS:
    case MAP_TIN_TOWER_5F_HNS:
    case MAP_TIN_TOWER_6F_HNS:
    case MAP_TIN_TOWER_7F_HNS:
    case MAP_TIN_TOWER_8F_HNS:
    case MAP_TIN_TOWER_9F_HNS:
        return &sWoodenTower;
    case MAP_RUSTURF_TUNNEL:
    case MAP_OREBURGH_MINE_B1F_SINNOH:
    case MAP_OREBURGH_MINE_B2F_SINNOH:
    case MAP_IRON_ISLAND_1F_SINNOH:
    case MAP_IRON_ISLAND_B1F_LEFT_SINNOH:
    case MAP_IRON_ISLAND_B1F_RIGHT_SINNOH:
    case MAP_IRON_ISLAND_B2F_LEFT_SINNOH:
    case MAP_IRON_ISLAND_B2F_RIGHT_SINNOH:
    case MAP_IRON_ISLAND_B3F_SINNOH:
        return &sMiningGallery;
    case MAP_BURNED_TOWER_1F_HNS:
    case MAP_BURNED_TOWER_B1F_HNS:
        return &sBurnedTower;
    case MAP_MT_PYRE_EXTERIOR:
    case MAP_MT_PYRE_SUMMIT:
        return &sMountainCemetery;
    case MAP_SS_TIDAL_CORRIDOR:
    case MAP_SS_TIDAL_LOWER_DECK:
    case MAP_SS_TIDAL_ROOMS:
    case MAP_SSAQUA_1F_HNS:
    case MAP_SSAQUA_B1F_HNS:
    case MAP_SSAQUA_CAPTAINS_ROOM_HNS:
    case MAP_SSAQUA_PLAYERS_ROOM_HNS:
    case MAP_SSAQUA_ROOM_NW_HNS:
    case MAP_SSAQUA_ROOM_NE_HNS:
    case MAP_SSAQUA_ROOM_NNE_HNS:
    case MAP_SSAQUA_ROOM_SSW_HNS:
    case MAP_SSAQUA_ROOM_SSE_HNS:
    case MAP_SSAQUA_ROOM_SE_HNS:
    case MAP_SSAQUA_ROOM_SW_HNS:
        return &sPassengerCabin;
    case MAP_SPEAR_PILLAR_SINNOH:
        return &sTempleSummit;
    default:
        return NULL;
    }
}

const struct SEBattleBackdrop *SE_GetBattleBackdrop(u16 environment, u16 map, enum MapType mapType)
{
    static const struct SEBattleBackdrop *const sDefaultBackdrops[BATTLE_ENVIRONMENT_COUNT] = {
        [BATTLE_ENVIRONMENT_GRASS] = &sField,
        [BATTLE_ENVIRONMENT_PLAIN] = &sField,
        [BATTLE_ENVIRONMENT_PUDDLE] = &sField,
        [BATTLE_ENVIRONMENT_LONG_GRASS] = &sForest,
        [BATTLE_ENVIRONMENT_MARSH] = &sForest,
        [BATTLE_ENVIRONMENT_SWAMP] = &sForest,
        [BATTLE_ENVIRONMENT_WATER] = &sWater,
        [BATTLE_ENVIRONMENT_POND] = &sWater,
        [BATTLE_ENVIRONMENT_SAND] = &sSand,
        [BATTLE_ENVIRONMENT_MOUNTAIN] = &sMountain,
        [BATTLE_ENVIRONMENT_CAVE] = &sCave,
        [BATTLE_ENVIRONMENT_ICE] = &sSnow,
        [BATTLE_ENVIRONMENT_SNOW] = &sSnow,
        [BATTLE_ENVIRONMENT_BUILDING] = &sIndoor,
    };

    // Preserve dedicated battle scenes and the terrain used by move effects.
    if (environment >= ARRAY_COUNT(sDefaultBackdrops) || sDefaultBackdrops[environment] == NULL)
        return NULL;

    bool32 onWater = environment == BATTLE_ENVIRONMENT_WATER || environment == BATTLE_ENVIRONMENT_POND;
    const struct SEBattleScenery *scenery = GetMapBattleScenery(map);
    if (scenery != NULL)
    {
        const struct SEBattleBackdrop *backdrop = onWater ? scenery->water : scenery->land;
        if (environment == BATTLE_ENVIRONMENT_SAND && scenery->sand != NULL)
            backdrop = scenery->sand;
        if (backdrop != NULL)
            return backdrop;
    }

    if (mapType == MAP_TYPE_UNDERGROUND && onWater)
        return &sCaveWater;
    if (mapType == MAP_TYPE_OCEAN_ROUTE && environment == BATTLE_ENVIRONMENT_SAND)
        return &sCoastSand;
    return sDefaultBackdrops[environment];
}

#define FIRST_BUTTON_PALETTE 10
#define MESSAGE_FRAME_TILE 0x1d0
#define COMMAND_WIDTH 64
#define COMMAND_HEIGHT 24
#define COMMAND_SHEET_WIDTH (2 * COMMAND_WIDTH)
#define COMMAND_SHEET_HEIGHT (4 * COMMAND_HEIGHT)
#define MOVE_CARD_WIDTH 88
#define MOVE_CARD_HEIGHT 24
#define MOVE_DETAILS_WIDTH 64
#define MOVE_DETAILS_ROW_HEIGHT 24
#define MOVE_DETAILS_PALETTE 5
#define TYPE_BADGE_FILL 9

static const u8 sCommandButtons[] = INCGFX_U8("graphics/battle_interface/modern/commands.png", ".4bpp");
static const u16 sCommandPalette[] = INCGFX_U16("graphics/battle_interface/modern/commands.pal", ".gbapal");
static const u8 sActionPrompt[] = INCGFX_U8("graphics/battle_interface/modern/prompt.png", ".4bpp");
static const u16 sActionPromptPalette[] = INCGFX_U16("graphics/battle_interface/modern/prompt.pal", ".gbapal");
static const u8 sMessageFrame[] = INCGFX_U8("graphics/battle_interface/modern/message_frame.png", ".4bpp");
static const u8 sMoveCard[] = INCGFX_U8("graphics/battle_interface/modern/move.png", ".4bpp");
static const u8 sMoveDetails[] = INCGFX_U8("graphics/battle_interface/modern/details.png", ".4bpp");

static EWRAM_DATA u16 sPendingButtonPalettePage = 0;
static EWRAM_DATA u8 sPendingMoveCursor = 0;

bool32 SE_UseBattleCommandButtons(void)
{
    return gBattleScripting.windowsType == B_WIN_TYPE_NORMAL
        && !HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL | BATTLE_TYPE_POKEDUDE);
}

static void DrawBattleFrameAroundWindow(u8 windowId)
{
    u32 left = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT);
    u32 top = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP);
    u32 width = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u32 height = GetWindowAttribute(windowId, WINDOW_HEIGHT);
    u32 palette = SE_BATTLE_FRAME_PALETTE;
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 0, left - 1, top - 1, 1, 1, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 1, left, top - 1, width, 1, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 2, left + width, top - 1, 1, 1, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 3, left - 1, top, 1, height, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 4, left + width, top, 1, height, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 5, left - 1, top + height, 1, 1, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 6, left, top + height, width, 1, palette);
    FillBgTilemapBufferRect(0, MESSAGE_FRAME_TILE + 7, left + width, top + height, 1, 1, palette);
}

bool32 SE_DrawBattleMoveDescriptionFrame(void)
{
    if (!SE_UseBattleCommandButtons())
        return FALSE;

    DrawBattleFrameAroundWindow(B_WIN_MOVE_DESCRIPTION);
    FillWindowPixelBuffer(B_WIN_MOVE_DESCRIPTION, PIXEL_FILL(1));
    PutWindowTilemap(B_WIN_MOVE_DESCRIPTION);
    return TRUE;
}

void SE_LoadBattleMenuGfx(void)
{
    static const u16 sMoveFrameColors[] = {
        RGB(2, 2, 4), // White type-label lettering uses a dark pixel shadow.
        RGB(14, 13, 16), RGB(6, 5, 8), RGB(29, 24, 13),
        RGB(12, 11, 15), RGB(24, 23, 27), RGB(18, 17, 22),
    };
    sPendingButtonPalettePage = 0;
    if (SE_UseBattleCommandButtons())
    {
        LoadPalette(sMoveFrameColors, BG_PLTT_ID(MOVE_DETAILS_PALETTE) + SE_BATTLE_TYPE_BADGE_SHADOW_COLOR,
                    sizeof(sMoveFrameColors));
        u16 effectivenessPalette[16];
        memcpy(effectivenessPalette, gBattleWindowTextPalette, sizeof(effectivenessPalette));
        memcpy(effectivenessPalette + SE_BATTLE_TYPE_BADGE_SHADOW_COLOR, sMoveFrameColors, sizeof(sMoveFrameColors));
        effectivenessPalette[SE_BATTLE_EFFECTIVENESS_RED] = RGB(20, 4, 5);
        effectivenessPalette[SE_BATTLE_EFFECTIVENESS_GREEN] = RGB(3, 14, 7);
        LoadPalette(effectivenessPalette, BG_PLTT_ID(SE_BATTLE_EFFECTIVENESS_PALETTE), sizeof(effectivenessPalette));
        LoadPalette(sActionPromptPalette, BG_PLTT_ID(SE_BATTLE_FRAME_PALETTE), PLTT_SIZE_4BPP);
        LoadBgTiles(0, sMessageFrame, sizeof(sMessageFrame), MESSAGE_FRAME_TILE);
        DrawBattleFrameAroundWindow(B_WIN_MSG);
        FillWindowPixelBuffer(B_WIN_MSG, PIXEL_FILL(SE_BATTLE_MESSAGE_FILL_COLOR));
        PutWindowTilemap(B_WIN_MSG);
        CopyWindowToVram(B_WIN_MSG, COPYWIN_FULL);
    }
}

void SE_DrawBattleCommandButtons(u8 selected)
{
    static const u8 *const sLabels[][4] = {
        {COMPOUND_STRING("FIGHT"), COMPOUND_STRING("BAG"), COMPOUND_STRING("POKéMON"), COMPOUND_STRING("RUN")},
        {COMPOUND_STRING("BALL"), COMPOUND_STRING("POKéBLOCK"), COMPOUND_STRING("GO NEAR"), COMPOUND_STRING("RUN")},
        {COMPOUND_STRING("BALL"), COMPOUND_STRING("BAIT"), COMPOUND_STRING("ROCK"), COMPOUND_STRING("RUN")},
    };
    static const u8 sIdleColor[] = {0, 14, 13};
    static const u8 sSelectedColor[] = {0, 13, 14};

    u32 labels = 0;
    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        labels = GetSafariActions() == SAFARI_ACTIONS_FRLG ? 2 : 1;

    for (u32 slot = 0; slot < ARRAY_COUNT(sLabels[0]); slot++)
    {
        u32 x = (slot & 1) * COMMAND_WIDTH;
        u32 y = (slot >> 1) * COMMAND_HEIGHT;
        u32 srcY = y + (slot == selected ? 2 * COMMAND_HEIGHT : 0);
        u32 palette = FIRST_BUTTON_PALETTE + slot;
        BlitBitmapRectToWindow(B_WIN_ACTION_MENU, sCommandButtons,
                              x, srcY, COMMAND_SHEET_WIDTH, COMMAND_SHEET_HEIGHT,
                              x, y, COMMAND_WIDTH, COMMAND_HEIGHT);
        s32 textX = x + GetStringCenterAlignXOffset(FONT_NARROW, sLabels[labels][slot], COMMAND_WIDTH);
        AddTextPrinterParameterized4(B_WIN_ACTION_MENU, FONT_NARROW, textX, y + 4,
                                    0, 0, slot == selected ? sSelectedColor : sIdleColor,
                                    TEXT_SKIP_DRAW, sLabels[labels][slot]);
        PutWindowRectTilemapOverridePalette(B_WIN_ACTION_MENU, x / 8, y / 8,
                                            COMMAND_WIDTH / 8, COMMAND_HEIGHT / 8, palette);
    }
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_FULL);
    sPendingButtonPalettePage = DISPLAY_HEIGHT;
}

bool32 SE_DrawBattleActionPrompt(void)
{
    if (!SE_UseBattleCommandButtons())
        return FALSE;
    SetWindowAttribute(B_WIN_ACTION_PROMPT, WINDOW_PALETTE_NUM, SE_BATTLE_FRAME_PALETTE);
    BlitBitmapToWindow(B_WIN_ACTION_PROMPT, sActionPrompt, 0, 0, 112, 48);
    return TRUE;
}

static EWRAM_DATA enum Type sMoveCardTypes[MAX_MON_MOVES];

static bool32 UseTypeMoveCards(void)
{
    return SE_UseBattleCommandButtons() && gBattleStruct != NULL && !gBattleStruct->zmove.viewing;
}

// The fill color of each type's icon on the Pokémon summary screen (graphics/types/move_types_*.pal),
// so a move card and the type icon of the same type look the same.
static const u16 sTypeColors[NUMBER_OF_MON_TYPES] = {
    [TYPE_NORMAL] = RGB(21, 21, 15), [TYPE_FIGHTING] = RGB(24, 6, 5),
    [TYPE_FLYING] = RGB(21, 18, 30), [TYPE_POISON] = RGB(20, 8, 20),
    [TYPE_GROUND] = RGB(28, 24, 13), [TYPE_ROCK] = RGB(23, 20, 7),
    [TYPE_BUG] = RGB(21, 23, 4), [TYPE_GHOST] = RGB(14, 11, 19),
    [TYPE_STEEL] = RGB(23, 23, 26), [TYPE_FIRE] = RGB(30, 16, 6),
    [TYPE_WATER] = RGB(13, 18, 30), [TYPE_GRASS] = RGB(15, 25, 10),
    [TYPE_ELECTRIC] = RGB(31, 26, 6), [TYPE_PSYCHIC] = RGB(31, 11, 17),
    [TYPE_ICE] = RGB(19, 27, 27), [TYPE_DRAGON] = RGB(14, 7, 31),
    [TYPE_DARK] = RGB(14, 11, 9), [TYPE_FAIRY] = RGB(27, 16, 23),
    [TYPE_STELLAR] = RGB(12, 23, 24), [TYPE_MYSTERY] = RGB(13, 20, 18),
};

void SE_SetBattleMoveTypeBadge(enum Type type)
{
    u16 color = sTypeColors[type < NUMBER_OF_MON_TYPES ? type : TYPE_MYSTERY];
    u16 r = color & 31, g = (color >> 5) & 31, b = color >> 10;
    const u16 badgeColors[] = {
        color,
        RGB(r * 2 / 3, g * 2 / 3, b * 2 / 3),
    };
    LoadPalette(badgeColors, BG_PLTT_ID(MOVE_DETAILS_PALETTE) + TYPE_BADGE_FILL, sizeof(badgeColors));
}

static void LoadMoveCardColors(u8 slot, bool32 selected)
{
    u16 palette[16] = {0};
    u16 color = sTypeColors[sMoveCardTypes[slot]];
    u16 r = color & 31, g = (color >> 5) & 31, b = color >> 10;
    u16 dark = RGB(r * 11 / 20, g * 11 / 20, b * 11 / 20);
    u16 mid = RGB(r * 31 / 40, g * 31 / 40, b * 31 / 40);
    u16 pastel = RGB((r + 31) / 2, (g + 31) / 2, (b + 31) / 2);

    // Card layout in graphics/battle_interface/modern/move.png: 8 outline, 9 white ring, 10 dark rim and
    // lower band, 6 type color, 7 shade between them, 11 name box border, 14 name box, 12 its shaded
    // bottom. Unselected cards are raised in the type's color; the selected card turns pastel and flat,
    // with an outline in the type's color.
    palette[5] = RGB(14, 13, 16);
    palette[6] = selected ? pastel : color;
    palette[7] = selected ? pastel : mid;
    palette[8] = selected ? color : RGB(8, 8, 8);
    palette[9] = RGB(31, 31, 31);
    palette[10] = selected ? pastel : dark;
    palette[11] = selected ? RGB(31, 31, 31) : pastel;
    palette[12] = selected ? RGB(31, 31, 31) : RGB(24, 23, 21);
    palette[13] = RGB(7, 6, 9);
    palette[14] = RGB(31, 31, 31);
    palette[15] = RGB(25, 24, 26);
    LoadPalette(palette, BG_PLTT_ID(FIRST_BUTTON_PALETTE + slot), sizeof(palette));
}

void SE_SetBattleMoveCard(u8 slot, enum Type type)
{
    if (!UseTypeMoveCards())
        return;
    sMoveCardTypes[slot] = type < NUMBER_OF_MON_TYPES ? type : TYPE_MYSTERY;
}

bool32 SE_HighlightBattleMoveCard(u8 selected)
{
    if (!UseTypeMoveCards() || gMultiUsePlayerCursor != 0xff)
        return FALSE;
    sPendingMoveCursor = selected;
    sPendingButtonPalettePage = 2 * DISPLAY_HEIGHT;
    return TRUE;
}

void SE_CommitBattleButtonPalettes(void)
{
    // Both pages share palette banks. Switch the palettes with the visible tilemap page.
    if (sPendingButtonPalettePage == 0 || sPendingButtonPalettePage != gBattle_BG0_Y)
        return;

    if (sPendingButtonPalettePage == DISPLAY_HEIGHT)
        LoadPalette(sCommandPalette, BG_PLTT_ID(FIRST_BUTTON_PALETTE), sizeof(sCommandPalette));
    else
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            LoadMoveCardColors(slot, slot == sPendingMoveCursor);

    sPendingButtonPalettePage = 0;
}

bool32 SE_DrawBattleMovePanel(u8 windowId)
{
    bool32 isMoveName = windowId >= B_WIN_MOVE_NAME_1 && windowId <= B_WIN_MOVE_NAME_4;
    if (!isMoveName && windowId != B_WIN_PP && windowId != B_WIN_PP_REMAINING && windowId != B_WIN_MOVE_TYPE)
        return FALSE;
    if (isMoveName)
        SetWindowAttribute(windowId, WINDOW_PALETTE_NUM, UseTypeMoveCards() ? FIRST_BUTTON_PALETTE + windowId - B_WIN_MOVE_NAME_1 : 5);
    if (!SE_UseBattleCommandButtons())
        return FALSE;

    if (isMoveName)
    {
        if (!UseTypeMoveCards())
            return FALSE;
        BlitBitmapToWindow(windowId, sMoveCard, 0, 0, MOVE_CARD_WIDTH, MOVE_CARD_HEIGHT);
        if (sMoveCardTypes[windowId - B_WIN_MOVE_NAME_1] == TYPE_MYSTERY)
            FillWindowPixelRect(windowId, 6, 7, 4, MOVE_CARD_WIDTH - 14, 16);
        return TRUE;
    }

    u32 x = 0;
    u32 y = MOVE_DETAILS_ROW_HEIGHT;
    u32 width = WindowWidthPx(windowId);
    if (windowId == B_WIN_MOVE_TYPE)
        y = 0;
    else if (windowId == B_WIN_PP_REMAINING)
        x = WindowWidthPx(B_WIN_PP);
    BlitBitmapRectToWindow(windowId, sMoveDetails, x, y, MOVE_DETAILS_WIDTH, 2 * MOVE_DETAILS_ROW_HEIGHT,
                          0, 0, width, MOVE_DETAILS_ROW_HEIGHT);
    return TRUE;
}

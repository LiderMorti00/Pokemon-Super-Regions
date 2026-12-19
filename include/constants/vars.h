#ifndef GUARD_CONSTANTS_VARS_H
#define GUARD_CONSTANTS_VARS_H

#define VARS_START 0x4000

// temporary vars
// The first 0x10 vars are temporary--they are cleared every time a map is loaded.
#define TEMP_VARS_START            0x4000
#define VAR_TEMP_0                 (TEMP_VARS_START + 0x0)
#define VAR_TEMP_1                 (TEMP_VARS_START + 0x1)
#define VAR_TEMP_2                 (TEMP_VARS_START + 0x2)
#define VAR_TEMP_3                 (TEMP_VARS_START + 0x3) // Note: Used when the player checks a TV
#define VAR_TEMP_4                 (TEMP_VARS_START + 0x4)
#define VAR_TEMP_5                 (TEMP_VARS_START + 0x5)
#define VAR_TEMP_6                 (TEMP_VARS_START + 0x6)
#define VAR_TEMP_7                 (TEMP_VARS_START + 0x7)
#define VAR_TEMP_8                 (TEMP_VARS_START + 0x8)
#define VAR_TEMP_9                 (TEMP_VARS_START + 0x9)
#define VAR_TEMP_A                 (TEMP_VARS_START + 0xA)
#define VAR_TEMP_B                 (TEMP_VARS_START + 0xB)
#define VAR_TEMP_C                 (TEMP_VARS_START + 0xC)
#define VAR_TEMP_D                 (TEMP_VARS_START + 0xD)
#define VAR_TEMP_E                 (TEMP_VARS_START + 0xE)
#define VAR_TEMP_F                 (TEMP_VARS_START + 0xF)
#define TEMP_VARS_END              VAR_TEMP_F
#define NUM_TEMP_VARS              (TEMP_VARS_END - TEMP_VARS_START + 1)

// object gfx id vars
// These 0x10 vars are used to dynamically control a map object's sprite.
// For example, the rival's sprite id is dynamically set based on the player's gender.
// See VarGetObjectEventGraphicsId().
#define VAR_OBJ_GFX_ID_0           0x4010
#define VAR_OBJ_GFX_ID_1           0x4011
#define VAR_OBJ_GFX_ID_2           0x4012
#define VAR_OBJ_GFX_ID_3           0x4013
#define VAR_OBJ_GFX_ID_4           0x4014
#define VAR_OBJ_GFX_ID_5           0x4015
#define VAR_OBJ_GFX_ID_6           0x4016
#define VAR_OBJ_GFX_ID_7           0x4017
#define VAR_OBJ_GFX_ID_8           0x4018
#define VAR_OBJ_GFX_ID_9           0x4019
#define VAR_OBJ_GFX_ID_A           0x401A
#define VAR_OBJ_GFX_ID_B           0x401B
#define VAR_OBJ_GFX_ID_C           0x401C
#define VAR_OBJ_GFX_ID_D           0x401D
#define VAR_OBJ_GFX_ID_E           0x401E
#define VAR_OBJ_GFX_ID_F           0x401F

#if IS_FRLG

#include "constants/vars_frlg.h"

#else

// general purpose vars
#define VAR_RECYCLE_GOODS                                0x4020
#define VAR_REPEL_STEP_COUNT                             0x4021
#define VAR_ICE_STEP_COUNT                               0x4022
#define VAR_STARTER_MON                                  0x4023 // 0=Treecko, 1=Torchic, 2=Mudkip
#define VAR_MIRAGE_RND_H                                 0x4024 // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_MIRAGE_RND_L                                 0x4025 // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_SECRET_BASE_MAP                              0x4026
#define VAR_CYCLING_ROAD_RECORD_COLLISIONS               0x4027
#define VAR_CYCLING_ROAD_RECORD_TIME_L                   0x4028
#define VAR_CYCLING_ROAD_RECORD_TIME_H                   0x4029
#define VAR_FRIENDSHIP_STEP_COUNTER                      0x402A
#define VAR_POISON_STEP_COUNTER                          0x402B
#define VAR_RESET_RTC_ENABLE                             0x402C
#define VAR_ENIGMA_BERRY_AVAILABLE                       0x402D
#define VAR_WONDER_NEWS_STEP_COUNTER                     0x402E

#define VAR_FRONTIER_MANIAC_FACILITY                     0x402F
#define VAR_FRONTIER_GAMBLER_CHALLENGE                   0x4030
#define VAR_FRONTIER_GAMBLER_SET_CHALLENGE               0x4031
#define VAR_FRONTIER_GAMBLER_AMOUNT_BET                  0x4032
#define VAR_FRONTIER_GAMBLER_STATE                       0x4033

#define VAR_DEOXYS_ROCK_STEP_COUNT                       0x4034
#define VAR_DEOXYS_ROCK_LEVEL                            0x4035
#define VAR_PC_BOX_TO_SEND_MON                           0x4036
#define VAR_ABNORMAL_WEATHER_LOCATION                    0x4037
#define VAR_ABNORMAL_WEATHER_STEP_COUNTER                0x4038
#define VAR_SHOULD_END_ABNORMAL_WEATHER                  0x4039
#define VAR_FARAWAY_ISLAND_STEP_COUNTER                  0x403A
#define VAR_REGICE_STEPS_1                               0x403B
#define VAR_REGICE_STEPS_2                               0x403C
#define VAR_REGICE_STEPS_3                               0x403D
#define VAR_ALTERING_CAVE_WILD_SET                       0x403E
#define VAR_DISTRIBUTE_EON_TICKET                        0x403F // This var is read and written, but is always zero. The only way to obtain the Eon Ticket in Emerald is via Record Mixing
#define VAR_DAYS                                         0x4040
#define VAR_FANCLUB_FAN_COUNTER                          0x4041
#define VAR_FANCLUB_LOSE_FAN_TIMER                       0x4042
#define VAR_DEPT_STORE_FLOOR                             0x4043
#define VAR_TRICK_HOUSE_LEVEL                            0x4044
#define VAR_POKELOT_PRIZE_ITEM                           0x4045
#define VAR_NATIONAL_DEX                                 0x4046
#define VAR_SEEDOT_SIZE_RECORD                           0x4047
#define VAR_ASH_GATHER_COUNT                             0x4048
#define VAR_BIRCH_STATE                                  0x4049
#define VAR_CRUISE_STEP_COUNT                            0x404A
#define VAR_POKELOT_RND1                                 0x404B // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_RND2                                 0x404C // Unused if OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES is TRUE
#define VAR_POKELOT_PRIZE_PLACE                          0x404D
#define VAR_SFR_DEXNAV_SPECIES                           0x404E // Super Fire Red: DexNav
#define VAR_LOTAD_SIZE_RECORD                            0x404F
#define VAR_LITTLEROOT_TOWN_STATE                        0x4050
#define VAR_OLDALE_TOWN_STATE                            0x4051
#define VAR_DEWFORD_TOWN_STATE                           0x4052 // Unused Var
#define VAR_LAVARIDGE_TOWN_STATE                         0x4053
#define VAR_CURRENT_SECRET_BASE                          0x4054 // was probably allocated for VAR_FALLARBOR_TOWN_STATE at one point
#define VAR_VERDANTURF_TOWN_STATE                        0x4055 // Unused Var
#define VAR_PACIFIDLOG_TOWN_STATE                        0x4056 // Unused Var
#define VAR_PETALBURG_CITY_STATE                         0x4057
#define VAR_SLATEPORT_CITY_STATE                         0x4058
#define VAR_MAUVILLE_CITY_STATE                          0x4059 // Unused Var
#define VAR_RUSTBORO_CITY_STATE                          0x405A
#define VAR_FORTREE_CITY_STATE                           0x405B // Unused Var
#define VAR_LILYCOVE_CITY_STATE                          0x405C // Unused Var
#define VAR_MOSSDEEP_CITY_STATE                          0x405D
#define VAR_SOOTOPOLIS_CITY_STATE                        0x405E
#define VAR_EVER_GRANDE_CITY_STATE                       0x405F // Unused Var
#define VAR_ROUTE101_STATE                               0x4060
#define VAR_ROUTE102_STATE                               0x4061 // Unused Var
#define VAR_ROUTE103_STATE                               0x4062 // Unused Var
#define VAR_ROUTE104_STATE                               0x4063
#define VAR_ROUTE105_STATE                               0x4064 // Unused Var
#define VAR_ROUTE106_STATE                               0x4065 // Unused Var
#define VAR_ROUTE107_STATE                               0x4066 // Unused Var
#define VAR_ROUTE108_STATE                               0x4067 // Unused Var
#define VAR_ROUTE109_STATE                               0x4068 // Unused Var
#define VAR_ROUTE110_STATE                               0x4069
#define VAR_ROUTE111_STATE                               0x406A // Unused Var
#define VAR_ROUTE112_STATE                               0x406B // Unused Var
#define VAR_ROUTE113_STATE                               0x406C // Unused Var
#define VAR_ROUTE114_STATE                               0x406D // Unused Var
#define VAR_ROUTE115_STATE                               0x406E // Unused Var
#define VAR_ROUTE116_STATE                               0x406F
#define VAR_ROUTE117_STATE                               0x4070 // Unused Var
#define VAR_ROUTE118_STATE                               0x4071
#define VAR_ROUTE119_STATE                               0x4072
#define VAR_ROUTE120_STATE                               0x4073 // Unused Var
#define VAR_ROUTE121_STATE                               0x4074
#define VAR_ROUTE122_STATE                               0x4075 // Unused Var
#define VAR_ROUTE123_STATE                               0x4076 // Unused Var
#define VAR_ROUTE124_STATE                               0x4077 // Unused Var
#define VAR_ROUTE125_STATE                               0x4078 // Unused Var
#define VAR_ROUTE126_STATE                               0x4079 // Unused Var
#define VAR_ROUTE127_STATE                               0x407A // Unused Var
#define VAR_ROUTE128_STATE                               0x407B
#define VAR_ROUTE129_STATE                               0x407C // Unused Var
#define VAR_ROUTE130_STATE                               0x407D // Unused Var
#define VAR_ROUTE131_STATE                               0x407E // Unused Var
#define VAR_ROUTE132_STATE                               0x407F // Unused Var
#define VAR_ROUTE133_STATE                               0x4080 // Unused Var
#define VAR_ROUTE134_STATE                               0x4081 // Unused Var
#define VAR_LITTLEROOT_HOUSES_STATE_MAY                  0x4082
#define VAR_SFR_DEXNAV_STEP_COUNTER                      0x4083 // Super Fire Red: DexNav
#define VAR_BIRCH_LAB_STATE                              0x4084
#define VAR_PETALBURG_GYM_STATE                          0x4085 // 0-1: Wally tutorial, 2-6: 0-4 badges, 7: Defeated Norman, 8: Rematch Norman
#define VAR_CONTEST_HALL_STATE                           0x4086
#define VAR_CABLE_CLUB_STATE                             0x4087
#define VAR_CONTEST_TYPE                                 0x4088
#define VAR_SECRET_BASE_INITIALIZED                      0x4089
#define VAR_CONTEST_PRIZE_PICKUP                         0x408A
#define VAR_SFR_HOENN_STARTER                            0x408B // Super Fire Red: Hoenn starter (0 Treecko, 1 Torchic, 2 Mudkip); VAR_STARTER_MON stays Kanto's
#define VAR_LITTLEROOT_HOUSES_STATE_BRENDAN              0x408C
#define VAR_LITTLEROOT_RIVAL_STATE                       0x408D
#define VAR_BOARD_BRINEY_BOAT_STATE                      0x408E
#define VAR_DEVON_CORP_3F_STATE                          0x408F
#define VAR_BRINEY_HOUSE_STATE                           0x4090
#define VAR_SFR_HOENN_STATE                              0x4091 // Super Fire Red: 0 Kanto, 1 sailing to Hoenn, 2 met Brendan, 3 got starter, 4 got Pokenav
#define VAR_LITTLEROOT_INTRO_STATE                       0x4092
#define VAR_MAUVILLE_GYM_STATE                           0x4093
#define VAR_LILYCOVE_MUSEUM_2F_STATE                     0x4094
#define VAR_LILYCOVE_FAN_CLUB_STATE                      0x4095
#define VAR_BRINEY_LOCATION                              0x4096
#define VAR_INIT_SECRET_BASE                             0x4097
#define VAR_PETALBURG_WOODS_STATE                        0x4098
#define VAR_LILYCOVE_CONTEST_LOBBY_STATE                 0x4099
#define VAR_RUSTURF_TUNNEL_STATE                         0x409A
#define VAR_SE_MEGA_RING_STATE                           0x409B // Super Emerald: 1 = Steven waits outside Petalburg Gym, 2 = Mega Ring received
#define VAR_ELITE_4_STATE                                0x409C
#define VAR_SE_KANTO_ARRIVAL                             0x409D // Super Emerald: 1 = Oak waits at the Vermilion dock, 2 = got the Kanto starter
#define VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE      0x409E
#define VAR_MOSSDEEP_SPACE_CENTER_STATE                  0x409F
#define VAR_SLATEPORT_HARBOR_STATE                       0x40A0
#define VAR_SE_KANTO_STATE_VERSION                       0x40A1 // Super Emerald: version of the Kanto world state applied to this save
#define SE_KANTO_STATE_VERSION                           7      // bump when SE_EventScript_KantoWorldState changes
#define VAR_SEAFLOOR_CAVERN_STATE                        0x40A2
#define VAR_CABLE_CAR_STATION_STATE                      0x40A3
#define VAR_SAFARI_WARP_STATE                            0x40A4 // see include/constants/safaris.h
#define VAR_TRICK_HOUSE_BEING_WATCHED_STATE              0x40A5
#define VAR_TRICK_HOUSE_FOUND_TRICK_MASTER               0x40A6
#define VAR_TRICK_HOUSE_ENTRANCE_STATE                   0x40A7
#define VAR_UNUSED_0x40A8                                0x40A8 // Unused Var
#define VAR_CYCLING_CHALLENGE_STATE                      0x40A9
#define VAR_SLATEPORT_MUSEUM_1F_STATE                    0x40AA
#define VAR_TRICK_HOUSE_PUZZLE_1_STATE                   0x40AB
#define VAR_TRICK_HOUSE_PUZZLE_2_STATE                   0x40AC
#define VAR_TRICK_HOUSE_PUZZLE_3_STATE                   0x40AD
#define VAR_TRICK_HOUSE_PUZZLE_4_STATE                   0x40AE
#define VAR_TRICK_HOUSE_PUZZLE_5_STATE                   0x40AF
#define VAR_TRICK_HOUSE_PUZZLE_6_STATE                   0x40B0
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE                   0x40B1
#define VAR_TRICK_HOUSE_PUZZLE_8_STATE                   0x40B2
#define VAR_WEATHER_INSTITUTE_STATE                      0x40B3
#define VAR_SS_TIDAL_STATE                               0x40B4
#define VAR_TRICK_HOUSE_ENTER_FROM_CORRIDOR              0x40B5
#define VAR_TRICK_HOUSE_PUZZLE_7_STATE_2                 0x40B6 // Leftover from RS, never set
#define VAR_SLATEPORT_FAN_CLUB_STATE                     0x40B7
#define VAR_UNUSED_0x40B8                                0x40B8 // Unused Var
#define VAR_MT_PYRE_STATE                                0x40B9
#define VAR_NEW_MAUVILLE_STATE                           0x40BA
#define VAR_UNUSED_0x40BB                                0x40BB // Unused Var
#define VAR_BRAVO_TRAINER_BATTLE_TOWER_ON                0x40BC
#define VAR_JAGGED_PASS_ASH_WEATHER                      0x40BD
#define VAR_GLASS_WORKSHOP_STATE                         0x40BE
#define VAR_METEOR_FALLS_STATE                           0x40BF
#define VAR_SOOTOPOLIS_MYSTERY_EVENTS_STATE              0x40C0
#define VAR_TRICK_HOUSE_PRIZE_PICKUP                     0x40C1
#define VAR_PACIFIDLOG_TM_RECEIVED_DAY                   0x40C2
#define VAR_VICTORY_ROAD_1F_STATE                        0x40C3
#define VAR_FOSSIL_RESURRECTION_STATE                    0x40C4
#define VAR_WHICH_FOSSIL_REVIVED                         0x40C5
#define VAR_STEVENS_HOUSE_STATE                          0x40C6
#define VAR_OLDALE_RIVAL_STATE                           0x40C7
#define VAR_JAGGED_PASS_STATE                            0x40C8
#define VAR_SCOTT_PETALBURG_ENCOUNTER                    0x40C9
#define VAR_SKY_PILLAR_STATE                             0x40CA
#define VAR_MIRAGE_TOWER_STATE                           0x40CB
#define VAR_FOSSIL_MANIAC_STATE                          0x40CC
#define VAR_CABLE_CLUB_TUTORIAL_STATE                    0x40CD
#define VAR_FRONTIER_BATTLE_MODE                         0x40CE
#define VAR_FRONTIER_FACILITY                            0x40CF
#define VAR_HAS_ENTERED_BATTLE_FRONTIER                  0x40D0 // Var is used like a flag.
#define VAR_SCOTT_STATE                                  0x40D1
#define VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE               0x40D2
#define VAR_DEX_UPGRADE_JOHTO_STARTER_STATE              0x40D3
#define VAR_SS_TIDAL_SCOTT_STATE                         0x40D4 // Always equal to FLAG_MET_SCOTT_ON_SS_TIDAL
#define VAR_ROAMER_POKEMON                               0x40D5 // 0 = Latias, 1 = Latios
#define VAR_TRAINER_HILL_IS_ACTIVE                       0x40D6
#define VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE                 0x40D7
#define VAR_SOOTOPOLIS_WALLACE_STATE                     0x40D8
#define VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT 0x40D9
#define VAR_REGISTER_BIRCH_STATE                         0x40DA
#define VAR_UNUSED_0x40DB                                0x40DB // Unused Var
#define VAR_UNUSED_0x40DC                                0x40DC // Unused Var
#define VAR_GIFT_PICHU_SLOT                              0x40DD
#define VAR_GIFT_UNUSED_1                                0x40DE // Var is written to, but never read
#define VAR_GIFT_UNUSED_2                                0x40DF // Var is written to, but never read
#define VAR_GIFT_UNUSED_3                                0x40E0 // Var is written to, but never read
#define VAR_GIFT_UNUSED_4                                0x40E1 // Var is written to, but never read
#define VAR_GIFT_UNUSED_5                                0x40E2 // Var is written to, but never read
#define VAR_GIFT_UNUSED_6                                0x40E3 // Var is written to, but never read
#define VAR_GIFT_UNUSED_7                                0x40E4 // var is written to, but never read
#define VAR_UNUSED_0x40E5                                0x40E5 // Unused Var
#define VAR_DAILY_SLOTS                                  0x40E6
#define VAR_DAILY_WILDS                                  0x40E7
#define VAR_DAILY_BLENDER                                0x40E8
#define VAR_DAILY_PLANTED_BERRIES                        0x40E9
#define VAR_DAILY_PICKED_BERRIES                         0x40EA
#define VAR_DAILY_ROULETTE                               0x40EB
#define VAR_SECRET_BASE_STEP_COUNTER                     0x40EC // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LAST_ITEM_USED                   0x40ED // Used by Secret Base TV programs
#define VAR_SECRET_BASE_LOW_TV_FLAGS                     0x40EE // Used by Secret Base TV programs
#define VAR_SECRET_BASE_HIGH_TV_FLAGS                    0x40EF // Used by Secret Base TV programs
#define VAR_SECRET_BASE_IS_NOT_LOCAL                     0x40F0 // Set to TRUE while in another player's secret base.
#define VAR_DAILY_BP                                     0x40F1
#define VAR_WALLY_CALL_STEP_COUNTER                      0x40F2
#define VAR_SCOTT_FORTREE_CALL_STEP_COUNTER              0x40F3
#define VAR_ROXANNE_CALL_STEP_COUNTER                    0x40F4
#define VAR_SCOTT_BF_CALL_STEP_COUNTER                   0x40F5
#define VAR_RIVAL_RAYQUAZA_CALL_STEP_COUNTER             0x40F6
#define VAR_UNUSED_0x40F7                                0x40F7 // Unused Var
#include "constants/regions_campaign.h"

#define VAR_REGIONS_CAMPAIGN                             0x40F8 // Set once, when starting a new game
#define VAR_REGIONS_STARTER                              0x40F9 // Initial partner species
#define VAR_UNUSED_0x40FA                                0x40FA // Unused Var
#define VAR_UNUSED_0x40FB                                0x40FB // Unused Var
#define VAR_UNUSED_0x40FC                                0x40FC // Unused Var
#define VAR_UNUSED_0x40FD                                0x40FD // Unused Var
#define VAR_UNUSED_0x40FE                                0x40FE // Unused Var
#define VAR_UNUSED_0x40FF                                0x40FF // Unused Var

#ifdef SFR_GEN_VARS
#define VARS_END                                         0x40FF
#else
#define VARS_END                                         KANTO_VARS_END // Super Fire Red: Emerald vars + Kanto vars
#endif
#define VARS_COUNT                                       (VARS_END - VARS_START + 1)

// FRLG vars: real IDs for Kanto live in vars_kanto.h (Super Fire Red).
#ifndef SFR_GEN_VARS
#include "constants/vars_kanto.h"
#endif
#ifndef VAR_MASSAGE_COOLDOWN_STEP_COUNTER
#define VAR_MASSAGE_COOLDOWN_STEP_COUNTER   0
#endif
#ifndef VAR_ELEVATOR_FLOOR
#define VAR_ELEVATOR_FLOOR                  0
#endif
#ifndef VAR_RESORT_GORGEOUS_REQUESTED_MON
#define VAR_RESORT_GORGEOUS_REQUESTED_MON   0
#endif
#ifndef VAR_RESORT_GORGEOUS_REWARD
#define VAR_RESORT_GORGEOUS_REWARD          0
#endif
#ifndef VAR_RESORT_GOREGEOUS_STEP_COUNTER
#define VAR_RESORT_GOREGEOUS_STEP_COUNTER   0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_TINT_IDX
#define VAR_TRAINER_CARD_MON_ICON_TINT_IDX  0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_1
#define VAR_TRAINER_CARD_MON_ICON_1         0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_2
#define VAR_TRAINER_CARD_MON_ICON_2         0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_3
#define VAR_TRAINER_CARD_MON_ICON_3         0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_4
#define VAR_TRAINER_CARD_MON_ICON_4         0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_5
#define VAR_TRAINER_CARD_MON_ICON_5         0
#endif
#ifndef VAR_TRAINER_CARD_MON_ICON_6
#define VAR_TRAINER_CARD_MON_ICON_6         0
#endif
#ifndef VAR_HERACROSS_SIZE_RECORD
#define VAR_HERACROSS_SIZE_RECORD           0
#endif
#ifndef VAR_MAGIKARP_SIZE_RECORD
#define VAR_MAGIKARP_SIZE_RECORD            0
#endif
#ifndef VAR_HOF_BRAG_STATE
#define VAR_HOF_BRAG_STATE                  0
#endif
#ifndef VAR_EGG_BRAG_STATE
#define VAR_EGG_BRAG_STATE                  0
#endif
#ifndef VAR_LINK_WIN_BRAG_STATE
#define VAR_LINK_WIN_BRAG_STATE             0
#endif
#ifndef VAR_RENEWABLE_ITEM_STEP_COUNTER
#define VAR_RENEWABLE_ITEM_STEP_COUNTER     0
#endif

#ifndef VAR_MAP_SCENE_PALLET_TOWN_OAK
#define VAR_MAP_SCENE_PALLET_TOWN_OAK                        0
#endif
#ifndef VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB
#define VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB         0
#endif
#ifndef VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE
#define VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE               0
#endif
#ifndef VAR_MAP_SCENE_VIRIDIAN_CITY_MART
#define VAR_MAP_SCENE_VIRIDIAN_CITY_MART                     0
#endif
#ifndef VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN
#define VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN                  0
#endif
#ifndef VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB
#define VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB  0
#endif
#ifndef VAR_MAP_SCENE_ROUTE16
#define VAR_MAP_SCENE_ROUTE16                                0
#endif
#ifndef VAR_MAP_SCENE_ROUTE22
#define VAR_MAP_SCENE_ROUTE22                                0
#endif
#ifndef VAR_MAP_SCENE_INDIGO_PLATEAU_EXTERIOR
#define VAR_MAP_SCENE_INDIGO_PLATEAU_EXTERIOR                0
#endif
#ifndef VAR_MAP_SCENE_POKEMON_LEAGUE
#define VAR_MAP_SCENE_POKEMON_LEAGUE                         0
#endif
#ifndef VAR_MAP_SCENE_TRAINER_TOWER
#define VAR_MAP_SCENE_TRAINER_TOWER                          0
#endif
#ifndef VAR_MAP_SCENE_POKEMON_CENTER_TEALA
#define VAR_MAP_SCENE_POKEMON_CENTER_TEALA                   0
#endif

#endif

// Super Emerald: extended vars for Johto and Sinnoh (gSaveBlock1Ptr->extVars).
#define EXT_VARS_START                0x5000
#define EXT_VARS_COUNT                128
#define JOHTO_VARS_START              0x5000 // 64 vars
#define SINNOH_VARS_START             0x5040 // 64 vars

#define VAR_SE_JOHTO_STATE_VERSION    0x5000 // Super Emerald: bump SE_JOHTO_STATE_VERSION when the Johto state changes
#define SE_JOHTO_STATE_VERSION        4
#define VAR_SE_JOHTO_STARTER          0x5002 // 1 Cyndaquil, 2 Totodile, 3 Chikorita (0 = unknown)
#define VAR_SE_ORO_STATE              0x5003 // Oro (Gold) rival battles won: 0-3
#define VAR_BUG_CONTEST_STATE         0x5004 // Bug-Catching Contest (Heart & Soul scripts)
#define VAR_BLACKTHORN_GYM_STATE      0x5005 // Blackthorn Gym bridges built: 0-4 (Heart & Soul scripts)
#define VAR_SE_ELEVATOR               0x5006 // 1 = just rode the Goldenrod Dept. Store elevator
#define VAR_SE_ALPH_FOSSIL_STATE      0x5007 // Ruins of Alph lab: 0 none, 1 reviving, 2 ready
#define VAR_SE_ALPH_FOSSIL_SPECIES    0x5008 // species being revived at the Ruins of Alph lab
#define VAR_SE_CRUISE_DEST            0x5009 // ship trips between regions: 1 Olivine, 2 Slateport, 3 Vermilion, 4 Canalave
#define VAR_SE_CRUISE_STATE           0x500A // 0 none, 1 boarding, 2 sailing, 3 arrived
#define VAR_SE_TRAIN_RIDE             0x500B // Magnet Train ride scene: 1 leave Goldenrod, 2 reach Saffron, 3 leave Saffron, 4 reach Goldenrod
#define VAR_SE_JOHTO_ARRIVAL          0x5001 // 1 = just arrived at Olivine by ship, 2 = met Jasmine
#define VAR_SE_WALLY_QUEST            0x500C // Wally's journey: 0 Ecruteak, 1 Celadon, 2 Hearthome, 3 done
#define VAR_SE_STEVEN_QUEST           0x500D // Steven's journey: 0 Ruins of Alph, 1 Pewter, 2 Oreburgh, 3 done
#define VAR_SE_REQUEST_JOHTO          0x500E // Goldenrod researcher requests done: 0-3
#define VAR_SE_REQUEST_KANTO          0x500F // Celadon researcher requests done: 0-3
#define VAR_SE_REQUEST_SINNOH         0x5010 // Hearthome researcher requests done: 0-3
#define VAR_SE_ROCKET_QUEST           0x5011 // Rocket's return: 0 Proton, 1 Petrel, 2 Ariana, 3 Archer (Johto), 4 Mahogany hideout, 5 Five Island warehouse, 6 Giovanni (Celadon), 7 done
#define VAR_SE_MOOMOO                 0x5012 // Sick Miltank (Route 39): berries fed 0-7, 8 = rewarded, 9 = milk pending
#define VAR_SE_THIEF_QUEST            0x5013 // Pewter Museum thief (Kanto): 0 unknown, 1 Mt. Moon, 2 Route 24, 3 caught, 4 rewarded, 5 shard pending
#define VAR_SE_SPIRIT_QUEST           0x5014 // Restless spirits (Kanto): 0 unknown, 1-3 Pokemon Tower floors, 4 calmed, 5 rewarded, 6 tag pending, 7 stone pending
#define VAR_SE_GALACTIC_QUEST         0x5015 // 0 Looker, 1 Mars, 2 Jupiter, 3 Saturn, 4 Charon, 5 back to Looker, 6 Eterna building, 7 Cyrus, 8 report back, 9 closed
#define VAR_SE_TOWER_DATA_START       0x5016 // 0x5016-0x5026: the Battle Tower data that isn't loaded (Hoenn or Sinnoh), see SE_SwapTowerData
#define VAR_SE_TOWER_DATA_END         0x5026
#define VAR_SE_TYPE_MASTER_DAY        0x5027 // National Park Type Master (Johto): day of the last shown type + 1
#define VAR_SE_DOME_DATA_START        0x5028 // 0x5028-0x5034: the Battle Dome records that aren't loaded (Hoenn's Dome or the PWT), see SE_SwapDomeData
#define VAR_SE_DOME_DATA_END          0x5034
#define VAR_SE_PWT_CUP                0x5035 // Pokemon World Tournament: chosen cup (SE_PWT_CUP_*)
#define VAR_SE_MAPVIEW_VERSION        0x5036 // Super Emerald: version of the map data the saved screen (mapView) was taken from
#define SE_MAPVIEW_VERSION            7      // redraw Cape Brink and the Route 228/229 connection on older saves
#define VAR_BUG_CONTEST_SPORT_BALLS   0x5037 // Sport Balls owned before the loan, plus one (0 = unknown)
#define VAR_BUG_CONTEST_GATE          0x5038 // 0 legacy/none, 1 south entrance, 2 side entrance

#define VAR_SE_SINNOH_STATE_VERSION   0x5040 // Super Emerald: bump SE_SINNOH_STATE_VERSION when the Sinnoh state changes
#define SE_SINNOH_STATE_VERSION       5
#define VAR_SE_SINNOH_STARTER         0x5041 // 1 Turtwig, 2 Chimchar, 3 Piplup (0 = none yet)
#define VAR_SE_LUCAS_STATE            0x5042 // Lucas rival battles won: 0-3
#define VAR_SE_SINNOH_ARRIVAL         0x5043 // 1 = just arrived at Canalave by ship, 2 = met Dawn
// Vars of LiderMorti00's Sinnoh repo, used by its imported scripts
#define VAR_SN_SINNOH_STORY           0x5044 // story progress; always SN_SINNOH_STORY_DONE here (post-story Sinnoh)
#define SN_SINNOH_STORY_DONE          40
#define VAR_SN_STARTER_MON            0x5045 // 0 Turtwig, 1 Chimchar, 2 Piplup (the player's Sinnoh starter)
#define VAR_SN_HONEY_TREE             0x5046
#define VAR_SN_HONEY_DAY              0x5047
#define VAR_SN_TROPHY_SPECIES         0x5048
#define VAR_SN_SAFARI_START           0x5049 // Pokémon owned when the Great Marsh Safari Game started
#define VAR_SE_SUNYSHORE_GYM_STATE    0x504A // Sunyshore Gym switch puzzle (was shared with VAR_MAUVILLE_GYM_STATE)
// Super Emerald: last heal location of each region (heal location id, 0 = none), for Teleport
#define VAR_SE_HEAL_KANTO             0x504B
#define VAR_SE_HEAL_JOHTO             0x504C
#define VAR_SE_HEAL_HOENN             0x504D
#define VAR_SE_HEAL_SINNOH            0x504E
#define VAR_SE_TUTORS_MET_LO          0x504F // move tutors the player has talked to (bits 0-15, SE_TUTOR_*)
#define VAR_SE_TUTORS_MET_HI          0x5050 // bits 16-31
#define VAR_SE_FAV_ITEM_2             0x5051 // favourite key items 2-4 (LEFT, RIGHT, DOWN); the first one (UP)
#define VAR_SE_FAV_ITEM_3             0x5052 // is gSaveBlock1Ptr->registeredItem, as in old saves
#define VAR_SE_FAV_ITEM_4             0x5053
#define VAR_SE_RYDEL_BIKE             0x5054 // Rydel's errands and the Combined Bike (SE_RYDEL_* bits, rail steps in bits 8-15)
#define VAR_SE_WT_DAY_0               0x5055 // Wonder Trade: game day of each Pokéfan's last trade (0x5055-0x5059)
#define VAR_SE_WT_BATTLES_0           0x505A // Wonder Trade: VAR_SE_BATTLES_DONE at each Pokéfan's last trade (0x505A-0x505E)
#define VAR_SE_WT_FLAGS               0x505F // Wonder Trade: bits 0-4 traded once, bits 5-9 last trade without clock, bit 15 no-clock mode chosen
#define VAR_SE_BATTLES_DONE           0x5060 // battles finished on the field (wraps)
#define VAR_SE_SEVII_ALOLA_STORY      0x5061 // One Island harbor: 0 not told, 1 told, 2 older save already past the arrival (told on talking)
#define VAR_SE_ZQ_STATE               0x5062 // Kukui's expedition: 0 not met, 1 Hau met (went ahead), 2 introduction done (Z-Power Ring), 3 four trials reported
#define VAR_SE_ZQ_KUKUI_CRYSTAL       0x5063 // the crystal Kukui gave (one of the three One Island crystals)
#define VAR_SE_PWT_FORMAT             0x5069 // Pokemon World Tournament: chosen format (SE_PWT_FORMAT_*); 0 = Standard (also for old saves)
#define VAR_SE_FMT_CHALLENGE          0x506A // format of the Tower / Dome / PWT challenge entered (SE_PWT_FORMAT_* + 1); 0 = older save
#define VAR_SN_NEWSPRESS_SPECIES      0x506B // Solaceon News Press request, cleared at the next daily reset
#define VAR_SN_HONEY_PENDING          0x506C // 21 tree bits over two variables: slathered today
#define VAR_SN_HONEY_READY            0x506E // 21 tree bits over two variables: ready to check
#define VAR_SE_QUICK_MENU_ORDER       0x5070 // five quick menu icons, three bits per position
#define VAR_SE_DMAX_TOWER_DATA        0x5064 // 0x5064-0x5068: Sinnoh Battle Tower Dynamax challenge records (swapped with the singles slot)

#define SPECIAL_VARS_START            0x8000
// special vars
// They are commonly used as parameters to commands, or return values from commands.
#define VAR_0x8000                    0x8000
#define VAR_0x8001                    0x8001
#define VAR_0x8002                    0x8002
#define VAR_0x8003                    0x8003
#define VAR_0x8004                    0x8004
#define VAR_0x8005                    0x8005
#define VAR_0x8006                    0x8006
#define VAR_0x8007                    0x8007
#define VAR_0x8008                    0x8008
#define VAR_0x8009                    0x8009
#define VAR_0x800A                    0x800A
#define VAR_0x800B                    0x800B
#define VAR_FACING                    0x800C
#define VAR_RESULT                    0x800D
#define VAR_ITEM_ID                   0x800E
#define VAR_LAST_TALKED               0x800F
#define VAR_CONTEST_RANK              0x8010
#define VAR_CONTEST_CATEGORY          0x8011
#define VAR_MON_BOX_ID                0x8012
#define VAR_MON_BOX_POS               0x8013
#define VAR_UNUSED_0x8014             0x8014
#define VAR_TRAINER_BATTLE_OPPONENT_A 0x8015 // Alias of TRAINER_BATTLE_PARAM.opponentA

#define SPECIAL_VARS_END              0x8015

// FRLG special vars (currently zeroed out)
#define VAR_TEXT_COLOR                0
#define VAR_PREV_TEXT_COLOR           0

// Text color ids for VAR_TEXT_COLOR / VAR_PREV_TEXT_COLOR
#define NPC_TEXT_COLOR_MALE      0 // Blue, for male NPCs
#define NPC_TEXT_COLOR_FEMALE    1 // Red, for female NPCs
#define NPC_TEXT_COLOR_MON       2 // Black, for Pokémon
#define NPC_TEXT_COLOR_NEUTRAL   3 // Black, for inanimate objects and messages from the game
#define NPC_TEXT_COLOR_DEFAULT 255 // If an NPC is selected, use the color specified by GetColorFromTextColorTable, otherwise use Neutral.

// If an overworld trigger uses this pseudo-variable as the trigger check,
// then the script will be run using RunScriptImmediately instead of in the
// global script context. This means it will run faster, but cannot do any
// cutscenes nor call a wait command. Used for weather effects in vanilla.
#define TRIGGER_RUN_IMMEDIATELY   0

// Temp var aliases
#define VAR_TEMP_CHALLENGE_STATUS  VAR_TEMP_0

#define VAR_TEMP_MIXED_RECORDS         VAR_TEMP_0
#define VAR_TEMP_RECORD_MIX_GIFT_ITEM  VAR_TEMP_1

#define VAR_TEMP_PLAYING_PYRAMID_MUSIC  VAR_TEMP_E

#define VAR_TEMP_FRONTIER_TUTOR_SELECTION  VAR_TEMP_D
#define VAR_TEMP_FRONTIER_TUTOR_ID         VAR_TEMP_E

#define VAR_TEMP_TRANSFERRED_SPECIES  VAR_TEMP_1

#if TESTING
#define TESTING_VARS_START                  0x9000
#define TESTING_VAR_DIFFICULTY              (TESTING_VARS_START + 0x0)
#define TESTING_VAR_TRAINER_SLIDES          (TESTING_VARS_START + 0x1)
#define TESTING_VAR_UNUSED_2                (TESTING_VARS_START + 0x2)
#define TESTING_VAR_UNUSED_3                (TESTING_VARS_START + 0x3)
#define TESTING_VAR_UNUSED_4                (TESTING_VARS_START + 0x4)
#define TESTING_VAR_UNUSED_5                (TESTING_VARS_START + 0x5)
#define TESTING_VAR_UNUSED_6                (TESTING_VARS_START + 0x6)
#define TESTING_VAR_UNUSED_7                (TESTING_VARS_START + 0x7)
#endif // TESTING

#endif // GUARD_CONSTANTS_VARS_H

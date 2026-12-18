PalletTown_PlayersHouse_1F_Frlg_MapScripts::
	.byte 0

@ Super Emerald: this is RED's house; his mother treats the player as a visiting TRAINER
PalletTown_PlayersHouse_1F_EventScript_Mom::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, RegionsKanto_EventScript_Mom
	lock
	faceplayer
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
	release
	end

@ Displays special text if interacted with from side or back (which are normally inaccessible)
PalletTown_PlayersHouse_1F_EventScript_TV::
	lockall
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_PlayersHouse_1F_EventScript_TVScreen
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreen::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreenMale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad
	return

PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad
	return

PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, a visitor! You're the\n"
	.string "trainer from Hoenn, aren't you?\p"
	.string "My son Red left on his journey\n"
	.string "years ago… He hardly ever visits.\p"
	.string "You look tired. Why don't you and\n"
	.string "your Pokémon take a quick rest?$"

PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There! You and your\n"
	.string "Pokémon are looking great.\p"
	.string "If you ever meet Red, tell him\n"
	.string "to call his mother!$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad::
	.string "There's a movie on TV.\n"
	.string "Four boys are walking on railroad\l"
	.string "tracks.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad::
	.string "There's a movie on TV.\n"
	.string "A girl with her hair in pigtails is\l"
	.string "walking up a brick road.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_OopsWrongSide::
	.string "Oops, wrong side…$"

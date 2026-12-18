SaffronCity_MagnetTrainStation_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SE_SaffronStation_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SE_SaffronStation_OnWarpInto
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_SaffronStation_OnFrame
	.byte 0

@ Super Emerald: HGSS look, texts from Pokemon Heart & Soul (tools/sfr/hns/import_kanto_hgss.py)

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_BeforeReconstruction
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_Text:
	.string "Thanks to the Magnet Train, Kanto\n"
	.string "and Johto are just a short ride\l"
	.string "apart now.$"

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_BeforeReconstruction
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_Text:
	.string "Hi. Do you have a rail PASS?\n"
	.string "I have one.\p"
	.string "All the people in Saffron who ride\n"
	.string "the Magnet Train have PASSES.$"

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_BeforeReconstruction
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_Text:
	.string "Whew…\p"
	.string "How many times have I gone back\n"
	.string "and forth between Kanto and Johto?$"


SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_BeforeReconstruction::
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_BeforeReconstruction_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Teacher_BeforeReconstruction_Text:
	.string "The engineers are checking the track\l"
	.string "between Saffron and Goldenrod.$"

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_BeforeReconstruction::
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_BeforeReconstruction_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Lass_BeforeReconstruction_Text:
	.string "I wanted to buy a pass, but they're\n"
	.string "waiting for the trial runs to finish.$"

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_BeforeReconstruction::
	msgbox SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_BeforeReconstruction_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_MagnetTrainStation_Frlg_Nerd_BeforeReconstruction_Text:
	.string "I came to see the test train.\p"
	.string "The station is open to visitors.\n"
	.string "The platforms are for staff today.$"

RegionsKanto_EventScript_MagnetTrainTesting::
	msgbox RegionsKanto_Text_MagnetTrainTesting, MSGBOX_DEFAULT
	release
	end

RegionsKanto_Text_MagnetTrainTesting:
	.string "The Magnet Train is still on\n"
	.string "its trial runs.\p"
	.string "You can look around the station.\n"
	.string "There is no passenger service yet.$"

RegionsKanto_EventScript_InitCampaign::
	setvar VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO
	setflag FLAG_REGIONS_HIDE_MANSION_HOTEL_STAFF
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	clearflag FLAG_HIDE_RIVAL_IN_LAB
	setflag FLAG_HIDE_POKEDEX
	setrespawn HEAL_LOCATION_PALLET_TOWN
	end

RegionsKanto_EventScript_Mom::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, RegionsKanto_EventScript_MomHeal
	msgbox RegionsKanto_Text_MomDirections, MSGBOX_DEFAULT
	release
	end

RegionsKanto_EventScript_MomHeal::
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox RegionsKanto_Text_MomFarewell, MSGBOX_DEFAULT
	release
	end

RegionsKanto_EventScript_Oak::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, RegionsKanto_EventScript_OakAdvice
	msgbox RegionsKanto_Text_OakProject, MSGBOX_DEFAULT
	msgbox RegionsKanto_Text_BulbasaurChoice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RegionsKanto_EventScript_PickBulbasaur
	msgbox RegionsKanto_Text_CharmanderChoice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RegionsKanto_EventScript_PickCharmander
	msgbox RegionsKanto_Text_SquirtleChoice, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RegionsKanto_EventScript_PickSquirtle
	msgbox RegionsKanto_Text_TakeYourTime, MSGBOX_DEFAULT
	release
	end

RegionsKanto_EventScript_PickBulbasaur::
	setvar VAR_REGIONS_STARTER, SPECIES_BULBASAUR
	goto RegionsKanto_EventScript_EquipTrainer

RegionsKanto_EventScript_PickCharmander::
	setvar VAR_REGIONS_STARTER, SPECIES_CHARMANDER
	goto RegionsKanto_EventScript_EquipTrainer

RegionsKanto_EventScript_PickSquirtle::
	setvar VAR_REGIONS_STARTER, SPECIES_SQUIRTLE

RegionsKanto_EventScript_EquipTrainer::
	givemon VAR_REGIONS_STARTER, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RegionsKanto_EventScript_PartnerSentToPC
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Common_EventScript_NoMoreRoomForPokemon
	goto RegionsKanto_EventScript_UnlockDevices

RegionsKanto_EventScript_PartnerSentToPC::
	msgbox RegionsKanto_Text_PartnerSentToPC, MSGBOX_DEFAULT

RegionsKanto_EventScript_UnlockDevices::
	bufferspeciesname STR_VAR_1, VAR_REGIONS_STARTER
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_WORLD_MAP_PALLET_TOWN
	setflag FLAG_SYS_B_DASH
	playfanfare MUS_OBTAIN_ITEM
	message RegionsKanto_Text_ReceivedGear
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	giveitem ITEM_POKE_BALL, 8
	msgbox RegionsKanto_Text_OakAdvice, MSGBOX_DEFAULT
	release
	end

RegionsKanto_EventScript_OakAdvice::
	msgbox RegionsKanto_Text_OakAdvice, MSGBOX_DEFAULT
	release
	end

RegionsKanto_EventScript_Rival::
	goto_if_unset FLAG_SYS_POKEMON_GET, RegionsKanto_EventScript_RivalWaiting
	trainerbattle_single TRAINER_REGIONS_BLUE_FIELD_TRIAL, RegionsKanto_Text_RivalChallenge, RegionsKanto_Text_RivalResult
	msgbox RegionsKanto_Text_RivalFarewell, MSGBOX_AUTOCLOSE
	end

RegionsKanto_EventScript_RivalWaiting::
	msgbox RegionsKanto_Text_RivalWaiting, MSGBOX_NPC
	end

RegionsKanto_EventScript_Route2Aide::
	lock
	faceplayer
	goto_if_set FLAG_SFR_DEXNAV_GET, RegionsKanto_EventScript_DexNavOffer
	msgbox RegionsKanto_Text_DexNavInstall, MSGBOX_DEFAULT
	setflag FLAG_SFR_DEXNAV_GET
	setflag FLAG_SFR_DEXNAV_DETECTOR
RegionsKanto_EventScript_DexNavOffer::
	msgbox RegionsKanto_Text_DexNavOffer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionsKanto_EventScript_DexNavDone
	msgbox RegionsKanto_Text_DexNavHelp, MSGBOX_DEFAULT
RegionsKanto_EventScript_DexNavDone::
	release
	end

RegionsKanto_EventScript_PalletBoundary::
	lockall
	msgbox RegionsKanto_Text_PalletBoundary, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, RegionsKanto_Movement_StepSouth
	waitmovement 0
	releaseall
	end

RegionsKanto_Movement_StepSouth:
	walk_down
	step_end

RegionsKanto_Text_MomDirections:
	.string "Oak left word at the house.\p"
	.string "He's starting a field survey.\n"
	.string "Try the lab at the south end of town.$"

RegionsKanto_Text_MomFarewell:
	.string "All rested? I'll be here when\n"
	.string "you have news from the survey.$"

RegionsKanto_Text_OakProject:
	.string "I'm surveying Kanto's wild Pokémon.\p"
	.string "You'll need a partner before you\n"
	.string "can make your first field report.$"

RegionsKanto_Text_BulbasaurChoice:
	.string "Would you like BULBASAUR to\n"
	.string "be your survey partner?$"

RegionsKanto_Text_CharmanderChoice:
	.string "Would you like CHARMANDER to\n"
	.string "be your survey partner?$"

RegionsKanto_Text_SquirtleChoice:
	.string "Would you like SQUIRTLE to\n"
	.string "be your survey partner?$"

RegionsKanto_Text_TakeYourTime:
	.string "Come back when you've decided.$"

RegionsKanto_Text_PartnerSentToPC:
	.string "Your party is full, so your\n"
	.string "partner was sent to the PC.$"

RegionsKanto_Text_ReceivedGear:
	.string "{PLAYER} received {STR_VAR_1},\n"
	.string "a Pokédex and a PokéNav!$"

RegionsKanto_Text_OakAdvice:
	.string "The PokéNav has our map and a\n"
	.string "journal for your fieldwork.\p"
	.string "Look for my assistant on Route 2.\n"
	.string "They've been testing a tool there.$"

RegionsKanto_Text_RivalWaiting:
	.string "I brought my Poliwag along.\n"
	.string "Pick a partner and come see me!$"

RegionsKanto_Text_RivalChallenge:
	.string "Let's do a trial run for Oak.\n"
	.string "My Poliwag is ready when you are!$"

RegionsKanto_Text_RivalResult:
	.string "I'll add that to my field notes.$"

RegionsKanto_Text_RivalFarewell:
	.string "I hear the Gym in Pewter takes\n"
	.string "new Trainers. See you up there!$"

RegionsKanto_Text_DexNavInstall:
	.string "Oak said you'd be coming.\p"
	.string "I've enabled DexNav on your\n"
	.string "PokéNav. Use it to find Pokémon.$"

RegionsKanto_Text_DexNavOffer:
	.string "Want a quick explanation of how\n"
	.string "to search with DexNav?$"

RegionsKanto_Text_DexNavHelp:
	.string "Open DexNav and choose a Pokémon\n"
	.string "that appears in this area.\p"
	.string "Start a search. If you see a rustle,\n"
	.string "get close without running.$"

RegionsKanto_Text_PalletBoundary:
	.string "The survey starts at Oak's lab.\n"
	.string "Ask him for a Pokémon first.$"

RegionsKanto_Text_BrockIntro:
	.string "You've come through Viridian Forest.\p"
	.string "Let's see how your team holds up\n"
	.string "against the rock of Pewter Gym!$"

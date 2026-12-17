@ Super Emerald: Kukui and Burnet's expedition in Sevii.
@ Hau meets the player on One Island, Kukui gives the Z-Power Ring and a first Z-Crystal in House2,
@ Hau teaches Z-Moves outside, seven trials wait on the seven isles (Mallow, Lana, Olivia and Mina
@ came first; Ilima, Kiawe and Sophocles joined later), and Burnet's report brings out the Tapus and
@ the Ultra Beasts. 18 type Z-Crystals are spread over the seven isles.

@ ---------------------------------------------------------------------------------------------
@ One Island: Hau by the harbor (VAR_TEMP_1 = 1 set by One Island's OnTransition)

SE_ZQ_EventScript_HauArrival::
	lockall
	setvar VAR_TEMP_1, 0
	textcolor NPC_TEXT_COLOR_MALE
	call SE_ZQ_EventScript_FaceHau
	playse SE_PIN
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, Common_Movement_Delay48
	waitmovement 0
	msgbox SE_ZQ_Text_HauArrival
	msgbox SE_ZQ_Text_HauOfferToGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauExploreFirst
	msgbox SE_ZQ_Text_HauFollowMe
	closemessage
	setvar VAR_SE_ZQ_STATE, 1
	fadescreen FADE_TO_BLACK
	warp MAP_ONE_ISLAND_HOUSE2, 0
	waitstate
	releaseall
	end

SE_ZQ_EventScript_HauExploreFirst::
	msgbox SE_ZQ_Text_HauSeeYouThere
	closemessage
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, SE_ZQ_Movement_HauRunOff
	waitmovement 0
	removeobject LOCALID_ONE_ISLAND_HAU_ARRIVAL
	setvar VAR_SE_ZQ_STATE, 1
	releaseall
	end

@ The player and Hau turn to face each other, wherever the player came in from
SE_ZQ_EventScript_FaceHau::
	getdirectiontoface VAR_0x8005, LOCALID_PLAYER, LOCALID_ONE_ISLAND_HAU_ARRIVAL
	call_if_eq VAR_0x8005, DIR_NORTH, SE_ZQ_EventScript_PlayerFaceUp
	call_if_eq VAR_0x8005, DIR_SOUTH, SE_ZQ_EventScript_PlayerFaceDown
	call_if_eq VAR_0x8005, DIR_WEST, SE_ZQ_EventScript_PlayerFaceLeft
	call_if_eq VAR_0x8005, DIR_EAST, SE_ZQ_EventScript_PlayerFaceRight
	getdirectiontoface VAR_0x8005, LOCALID_ONE_ISLAND_HAU_ARRIVAL, LOCALID_PLAYER
	call_if_eq VAR_0x8005, DIR_NORTH, SE_ZQ_EventScript_HauFaceUp
	call_if_eq VAR_0x8005, DIR_SOUTH, SE_ZQ_EventScript_HauFaceDown
	call_if_eq VAR_0x8005, DIR_WEST, SE_ZQ_EventScript_HauFaceLeft
	call_if_eq VAR_0x8005, DIR_EAST, SE_ZQ_EventScript_HauFaceRight
	return
SE_ZQ_EventScript_PlayerFaceUp:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceDown:
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceLeft:
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceRight:
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return
SE_ZQ_EventScript_HauFaceUp:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_NORTH
	return
SE_ZQ_EventScript_HauFaceDown:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_SOUTH
	return
SE_ZQ_EventScript_HauFaceLeft:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_WEST
	return
SE_ZQ_EventScript_HauFaceRight:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_EAST
	return

SE_ZQ_Movement_HauRunOff::
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	set_invisible
	step_end

@ Talking to him before the scene runs (should not happen, but costs nothing)
SE_ZQ_EventScript_HauArrivalTalk::
	lockall
	setvar VAR_TEMP_1, 1
	releaseall
	goto SE_ZQ_EventScript_HauArrival

SE_ZQ_Text_HauArrival::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! You're a Trainer, right?\n"
	.string "I'm Hau! Nice to meet you!\p"
	.string "I came over from Alola with\n"
	.string "Professor Kukui and Professor Burnet.\p"
	.string "They're studying the Alolan Pokémon\n"
	.string "that live on these islands!$"

SE_ZQ_Text_HauOfferToGuide::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} They're in the house west of the\n"
	.string "Pokémon Center. Want me to take\l"
	.string "you there?$"

SE_ZQ_Text_HauFollowMe::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Awesome! Come on, this way!$"

SE_ZQ_Text_HauSeeYouThere::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No worries! Have a look around.\p"
	.string "It's the house west of the Pokémon\n"
	.string "Center. I'll tell the professors\l"
	.string "you're coming!$"

@ The neighbour by the harbor points at the house while the player hasn't met the expedition
SE_ZQ_EventScript_OneIslandOldMan::
	lock
	faceplayer
	goto_if_ge VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_OneIslandOldManUsual
	msgbox SE_ZQ_Text_OldManPointsHouse
	release
	end

SE_ZQ_EventScript_OneIslandOldManUsual::
	release
	goto OneIsland_EventScript_OldMan

SE_ZQ_Text_OldManPointsHouse::
	.string "Some visitors from Alola rented the\n"
	.string "house west of the Pokémon Center.\p"
	.string "A professor, his wife and a cheerful\n"
	.string "boy. They're looking for Trainers!$"

@ The lass who lived in House2 now enjoys the island outside
SE_ZQ_EventScript_OneIslandLass::
	msgbox SE_ZQ_Text_OneIslandLass, MSGBOX_NPC
	end

SE_ZQ_Text_OneIslandLass::
	.string "I lent my house to the visitors from\n"
	.string "Alola. They're so lively!\p"
	.string "Young people all want to go off to\n"
	.string "big cities. But I want to stay here\l"
	.string "forever!$"

@ ---------------------------------------------------------------------------------------------
@ House2: the introduction (VAR_TEMP_1 = 1 set by House2's OnTransition while VAR_SE_ZQ_STATE < 2)

SE_ZQ_EventScript_HouseIntro::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_ZQ_Text_IntroHau
	applymovement LOCALID_ONE_ISLAND_HOUSE2_KUKUI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SE_ZQ_Text_IntroKukui
	textcolor NPC_TEXT_COLOR_FEMALE
	applymovement LOCALID_ONE_ISLAND_HOUSE2_BURNET, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SE_ZQ_Text_IntroBurnet
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_ZQ_Text_IntroZMoves
	giveitem ITEM_Z_POWER_RING
	call_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_RingPending
	special SE_ZQ_ChooseKukuiCrystal
	bufferitemname STR_VAR_1, VAR_SE_ZQ_KUKUI_CRYSTAL
	msgbox SE_ZQ_Text_IntroCrystal
	giveitem VAR_SE_ZQ_KUKUI_CRYSTAL
	call_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_CrystalPending
	msgbox SE_ZQ_Text_IntroHowToHold
	msgbox SE_ZQ_Text_IntroHauPractice
	closemessage
	applymovement LOCALID_ONE_ISLAND_HOUSE2_HAU, SE_ZQ_Movement_HauLeaveHouse
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_ONE_ISLAND_HOUSE2_HAU
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_ZQ_Text_IntroTrials
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_ZQ_Text_IntroNearestTrial
	setvar VAR_SE_ZQ_STATE, 2
	releaseall
	end

SE_ZQ_EventScript_RingPending::
	setflag FLAG_SE_ZQ_RING_PENDING
	msgbox SE_ZQ_Text_BagFullComeBack
	return

SE_ZQ_EventScript_CrystalPending::
	setflag FLAG_SE_ZQ_CRYSTAL_PENDING
	msgbox SE_ZQ_Text_BagFullComeBack
	return

SE_ZQ_Movement_HauLeaveHouse::
	walk_down
	walk_left
	set_invisible
	step_end

SE_ZQ_Text_IntroHau::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Professors! I found a Trainer\n"
	.string "by the harbor!$"

SE_ZQ_Text_IntroKukui::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola, cousin!\n"
	.string "I'm Kukui, a Pokémon professor.\p"
	.string "This is my wife, Professor Burnet.\n"
	.string "We came all the way from Alola!$"

SE_ZQ_Text_IntroBurnet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi there!\p"
	.string "Ships from Alola have docked here\n"
	.string "for generations.\p"
	.string "The Pokémon on board stayed, and\n"
	.string "their Alolan forms took root on\l"
	.string "every island of Sevii.\p"
	.string "We're here to find out how they\n"
	.string "settled in, island by island!$"

SE_ZQ_Text_IntroZMoves::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And where there are Alolan\n"
	.string "Pokémon, there's Alolan battling!\p"
	.string "Ever heard of Z-Moves? They're the\n"
	.string "big finish of an Alolan battle!\p"
	.string "Give a Z-Crystal to a Pokémon that\n"
	.string "knows a move of the crystal's type.\p"
	.string "Wear a Z-Power Ring, and that move\n"
	.string "can become a Z-Move!\p"
	.string "It takes everything you and your\n"
	.string "Pokémon have, so you only get one\l"
	.string "Z-Move per battle. Pick your moment!\p"
	.string "Here, this is for you!$"

SE_ZQ_Text_IntroCrystal::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And a crystal to go with it!\n"
	.string "The {STR_VAR_1} suits your team.$"

SE_ZQ_Text_IntroHowToHold::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Open your Bag, choose the crystal\n"
	.string "and GIVE it to your Pokémon.\p"
	.string "In battle, pick a move of the same\n"
	.string "type and press START to power it\l"
	.string "up into a Z-Move!$"

SE_ZQ_Text_IntroHauPractice::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Let's try it out for real!\n"
	.string "I'll wait for you by the door!$"

SE_ZQ_Text_IntroTrials::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} One more thing!\p"
	.string "Seven friends from Alola came along,\n"
	.string "one for each island, and each one\l"
	.string "has a trial for you.\p"
	.string "Kiawe is at the top of Mt. Ember,\n"
	.string "right here on One Island.\p"
	.string "Sophocles is at Cape Brink, on Two\n"
	.string "Island. Mallow is in Berry Forest,\l"
	.string "on Three Island.\p"
	.string "Lana is by Icefall Cave, on Four\n"
	.string "Island. Ilima is in the town of\l"
	.string "Five Island.\p"
	.string "Olivia is in Ruin Valley, on Six\n"
	.string "Island. And Mina is on Seven Island.\p"
	.string "Our map on the wall shows where\n"
	.string "they are. You can take them on in\l"
	.string "any order!\p"
	.string "Come and tell me once you've\n"
	.string "cleared all seven, okay?$"

SE_ZQ_Text_IntroNearestTrial::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The closest one is Kiawe's,\n"
	.string "up on Mt. Ember. The climb is part\l"
	.string "of his trial!\p"
	.string "All seven trials can be done in\n"
	.string "any order. Go where you like!$"

SE_ZQ_Text_BagFullComeBack::
	.string "Oh, your Bag is full!\n"
	.string "Come back for it when there's room.$"

@ ---------------------------------------------------------------------------------------------
@ House2: Kukui

SE_ZQ_EventScript_Kukui::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	call_if_set FLAG_SE_ZQ_RING_PENDING, SE_ZQ_EventScript_GiveRingAgain
	call_if_set FLAG_SE_ZQ_CRYSTAL_PENDING, SE_ZQ_EventScript_GiveCrystalAgain
	call_if_set FLAG_SE_ZQ_KUKUI_BURNET_WON, SE_ZQ_EventScript_KukuiCheckReward
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_KukuiMenuReported
	msgbox SE_ZQ_Text_KukuiHello
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_ChoiceZMoves, SE_ZQ_Text_ChoiceStarters, SE_ZQ_Text_ChoiceBye
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_KukuiZMoves
	goto_if_eq VAR_RESULT, 1, SE_ZQ_EventScript_KukuiStarters
	goto SE_ZQ_EventScript_KukuiBye

SE_ZQ_EventScript_KukuiMenuReported::
	msgbox SE_ZQ_Text_KukuiHello
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_ChoiceZMoves, SE_ZQ_Text_ChoiceStarters, SE_ZQ_Text_ChoiceDouble, SE_ZQ_Text_ChoiceBye
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_KukuiZMoves
	goto_if_eq VAR_RESULT, 1, SE_ZQ_EventScript_KukuiStarters
	goto_if_eq VAR_RESULT, 2, SE_ZQ_EventScript_KukuiDouble
	goto SE_ZQ_EventScript_KukuiBye

SE_ZQ_EventScript_GiveRingAgain::
	giveitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	clearflag FLAG_SE_ZQ_RING_PENDING
	return

SE_ZQ_EventScript_GiveCrystalAgain::
	bufferitemname STR_VAR_1, VAR_SE_ZQ_KUKUI_CRYSTAL
	msgbox SE_ZQ_Text_HereIsYourCrystal
	giveitem VAR_SE_ZQ_KUKUI_CRYSTAL
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	clearflag FLAG_SE_ZQ_CRYSTAL_PENDING
	msgbox SE_ZQ_Text_IntroHowToHold
	return

SE_ZQ_EventScript_KukuiCheckReward::
	goto_if_unset FLAG_SE_ZQ_GOT_DOUBLE_REWARD, SE_ZQ_EventScript_KukuiDoubleReward
	return

SE_ZQ_EventScript_StillNoRoom::
	msgbox SE_ZQ_Text_BagFullComeBack
	release
	end

SE_ZQ_EventScript_KukuiZMoves::
	msgbox SE_ZQ_Text_KukuiZMovesAgain
	release
	end

SE_ZQ_EventScript_KukuiStarters::
	release
	goto SE_EventScript_Starters_ALOLA

SE_ZQ_EventScript_KukuiBye::
	msgbox SE_ZQ_Text_KukuiBye
	release
	end

SE_ZQ_EventScript_KukuiDouble::
	msgbox SE_ZQ_Text_KukuiDoubleOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_KukuiBye
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SE_ZQ_EventScript_KukuiNeedTwo
	msgbox SE_ZQ_Text_KukuiDoubleGo
	closemessage
	cleartrainerflag TRAINER_PROF_KUKUI
	cleartrainerflag TRAINER_PROF_BURNET
	setflag FLAG_SE_NO_WHITEOUT
	trainerbattle_two_trainers_sn TRAINER_PROF_KUKUI, SE_ZQ_Text_KukuiDefeat, TRAINER_PROF_BURNET, SE_ZQ_Text_BurnetDefeat
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_ZQ_EventScript_KukuiDoubleLost
	special HealPlayerParty
	msgbox SE_ZQ_Text_KukuiDoubleWon
	setflag FLAG_SE_ZQ_KUKUI_BURNET_WON
	goto_if_set FLAG_SE_ZQ_GOT_DOUBLE_REWARD, SE_ZQ_EventScript_KukuiBye
SE_ZQ_EventScript_KukuiDoubleReward::
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	setflag FLAG_SE_ZQ_GOT_DOUBLE_REWARD
	msgbox SE_ZQ_Text_KukuiDoubleReward
	release
	end

SE_ZQ_EventScript_KukuiDoubleLost::
	special HealPlayerParty
	msgbox SE_ZQ_Text_KukuiDoubleLost
	release
	end

SE_ZQ_EventScript_KukuiNeedTwo::
	msgbox SE_ZQ_Text_KukuiNeedTwo
	release
	end

SE_ZQ_Text_ChoiceZMoves::
	.string "Z-Moves$"
SE_ZQ_Text_ChoiceStarters::
	.string "Alolan partners$"
SE_ZQ_Text_ChoiceDouble::
	.string "Double battle$"
SE_ZQ_Text_ChoiceBye::
	.string "See you$"

SE_ZQ_Text_KukuiHello::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola, cousin! What's up?$"

SE_ZQ_Text_HereIsYourCrystal::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There's room in your Bag now?\n"
	.string "Then here's your {STR_VAR_1}!$"

SE_ZQ_Text_KukuiZMovesAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A Z-Move needs three things:\p"
	.string "The Z-Power Ring, a Z-Crystal held\n"
	.string "by your Pokémon, and a move of the\l"
	.string "crystal's type.\p"
	.string "Pick that move, press START, and\n"
	.string "let it rip! Only once per battle,\l"
	.string "so save it for the right moment.$"

SE_ZQ_Text_KukuiBye::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Keep pushing, cousin!$"

SE_ZQ_Text_KukuiDoubleOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared the trials!\p"
	.string "Burnet and I make a pretty good\n"
	.string "team, you know.\p"
	.string "Want to take us on in a double\n"
	.string "battle?$"

SE_ZQ_Text_KukuiDoubleGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Woo! Give it everything you've got!$"

SE_ZQ_Text_KukuiDefeat::
	.string "Yeah! That's what I call a battle!$"

SE_ZQ_Text_BurnetDefeat::
	.string "We fought as one, and still lost!$"

SE_ZQ_Text_KukuiDoubleWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your team really clicked!\n"
	.string "Come back for a rematch anytime!$"

SE_ZQ_Text_KukuiDoubleReward::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That's a little thank-you from the\n"
	.string "both of us!$"

SE_ZQ_Text_KukuiDoubleLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Good battle, cousin!\n"
	.string "We're here whenever you want\l"
	.string "another shot!$"

SE_ZQ_Text_KukuiNeedTwo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You'll need at least two Pokémon\n"
	.string "that can battle!$"

@ ---------------------------------------------------------------------------------------------
@ House2: Burnet, the wall map and the notes

SE_ZQ_EventScript_Burnet::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_BurnetReported
	special SE_ZQ_CountTrials
	goto_if_eq VAR_RESULT, 7, SE_ZQ_EventScript_BurnetReport
	msgbox SE_ZQ_Text_BurnetTrialsLeft
	call SE_ZQ_EventScript_ListBurnetTrials
	release
	end

SE_ZQ_EventScript_BurnetReport::
	msgbox SE_ZQ_Text_BurnetReport
	setflag FLAG_SE_ZQ_REPORTED
	setflag FLAG_SE_ZQ_SEVEN_THANKED
	setvar VAR_SE_ZQ_STATE, 3
	msgbox SE_ZQ_Text_BurnetKukuiWantsBattle
	release
	end

@ Saves that reported with the first four trials keep their report (Tapus, Ultra Beasts, the
@ Alola cup); the three new trials are an extra part of the expedition.
SE_ZQ_EventScript_BurnetReported::
	goto_if_set FLAG_SE_ZQ_SEVEN_THANKED, SE_ZQ_EventScript_BurnetHints
	special SE_ZQ_CountTrials
	goto_if_eq VAR_RESULT, 7, SE_ZQ_EventScript_BurnetSevenDone
	msgbox SE_ZQ_Text_BurnetNewFriends
	call SE_ZQ_EventScript_ListBurnetTrials
SE_ZQ_EventScript_BurnetHints::
	msgbox SE_ZQ_Text_BurnetHints
	release
	end

SE_ZQ_EventScript_BurnetSevenDone::
	msgbox SE_ZQ_Text_BurnetSevenDone
	setflag FLAG_SE_ZQ_SEVEN_THANKED
	goto SE_ZQ_EventScript_BurnetHints

SE_ZQ_EventScript_ListTrials::
	setvar VAR_0x8005, FALSE
	goto SE_ZQ_EventScript_ListTrialsCommon

SE_ZQ_EventScript_ListBurnetTrials::
	setvar VAR_0x8005, TRUE
	call SE_ZQ_EventScript_ListTrialsCommon
	setvar VAR_0x8005, FALSE
	return

SE_ZQ_EventScript_ListTrialsCommon::
	call_if_unset FLAG_SE_ZQ_TRIAL_KIAWE, SE_ZQ_EventScript_ListKiawe
	call_if_unset FLAG_SE_ZQ_TRIAL_SOPHOCLES, SE_ZQ_EventScript_ListSophocles
	call_if_unset FLAG_SE_ZQ_TRIAL_MALLOW, SE_ZQ_EventScript_ListMallow
	call_if_unset FLAG_SE_ZQ_TRIAL_LANA, SE_ZQ_EventScript_ListLana
	call_if_unset FLAG_SE_ZQ_TRIAL_ILIMA, SE_ZQ_EventScript_ListIlima
	call_if_unset FLAG_SE_ZQ_TRIAL_OLIVIA, SE_ZQ_EventScript_ListOlivia
	call_if_unset FLAG_SE_ZQ_TRIAL_MINA, SE_ZQ_EventScript_ListMina
	return

SE_ZQ_EventScript_ListMallow::
	loadword 0, SE_ZQ_Text_ListMallow
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListLana::
	loadword 0, SE_ZQ_Text_ListLana
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListOlivia::
	loadword 0, SE_ZQ_Text_ListOlivia
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListMina::
	loadword 0, SE_ZQ_Text_ListMina
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListSophocles::
	loadword 0, SE_ZQ_Text_ListSophocles
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListIlima::
	loadword 0, SE_ZQ_Text_ListIlima
	goto SE_ZQ_EventScript_PrintTrialHint
SE_ZQ_EventScript_ListKiawe::
	loadword 0, SE_ZQ_Text_ListKiawe
	goto SE_ZQ_EventScript_PrintTrialHint

SE_ZQ_EventScript_PrintTrialHint::
	call_if_eq VAR_0x8005, TRUE, SE_ZQ_EventScript_SetBurnetSpeaker
	callstd MSGBOX_DEFAULT
	return

SE_ZQ_EventScript_SetBurnetSpeaker::
	setspeaker SE_ZQ_Text_SpeakerBurnet
	return

SE_ZQ_Text_SpeakerBurnet:
	.string "Burnet$"

SE_ZQ_EventScript_WallMap::
	lockall
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_WallMapReported
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_WallMapEmpty
	msgbox SE_ZQ_Text_WallMapTrials
	special SE_ZQ_CountTrials
	goto_if_eq VAR_RESULT, 7, SE_ZQ_EventScript_WallMapAllDone
	call SE_ZQ_EventScript_ListTrials
	releaseall
	end

SE_ZQ_EventScript_WallMapAllDone::
	msgbox SE_ZQ_Text_WallMapAllDone
	releaseall
	end

SE_ZQ_EventScript_WallMapEmpty::
	msgbox SE_ZQ_Text_WallMapEmpty
	releaseall
	end

SE_ZQ_EventScript_WallMapReported::
	special SE_ZQ_CountTrials
	call_if_lt VAR_RESULT, 7, SE_ZQ_EventScript_WallMapPendingTrials
	msgbox SE_ZQ_Text_WallMapGuardians
	releaseall
	end

SE_ZQ_EventScript_WallMapPendingTrials::
	msgbox SE_ZQ_Text_WallMapTrials
	call SE_ZQ_EventScript_ListTrials
	return

SE_ZQ_EventScript_Notes::
	lockall
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_NotesReported
	msgbox SE_ZQ_Text_NotesForms
	releaseall
	end

SE_ZQ_EventScript_NotesReported::
	msgbox SE_ZQ_Text_NotesAnomalies
	releaseall
	end

SE_ZQ_Text_BurnetTrialsLeft::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} How are the trials going?\n"
	.string "These are the ones left:$"

SE_ZQ_Text_ListMallow::
	.string "Mallow, Berry Forest,\n"
	.string "Three Island.$"
SE_ZQ_Text_ListLana::
	.string "Lana, by Icefall Cave,\n"
	.string "Four Island.$"
SE_ZQ_Text_ListOlivia::
	.string "Olivia, Ruin Valley,\n"
	.string "Six Island.$"
SE_ZQ_Text_ListMina::
	.string "Mina, Seven Island.$"
SE_ZQ_Text_ListSophocles::
	.string "Sophocles, Cape Brink,\n"
	.string "Two Island.$"
SE_ZQ_Text_ListIlima::
	.string "Ilima, the town of\n"
	.string "Five Island.$"
SE_ZQ_Text_ListKiawe::
	.string "Kiawe, Mt. Ember's summit,\n"
	.string "One Island.$"

SE_ZQ_Text_BurnetReport::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared all seven trials?\n"
	.string "That's amazing!\p"
	.string "And just in time. Our sensors have\n"
	.string "picked up two things.\p"
	.string "First, the island guardians, the\n"
	.string "Tapus, have been seen around Sevii,\l"
	.string "each one in a different place.\p"
	.string "Second, strange anomalies, like the\n"
	.string "ones where Ultra Beasts show up in\l"
	.string "Alola, on several islands.\p"
	.string "Lusamine went to Cape Brink, on Two\n"
	.string "Island, to look into one of them.\p"
	.string "I've marked everything we know on\n"
	.string "the map and in my notes!$"

SE_ZQ_Text_BurnetKukuiWantsBattle::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, and Kukui's been itching to\n"
	.string "battle you. Go say hi!$"

SE_ZQ_Text_BurnetNewFriends::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Three more friends from Alola\n"
	.string "have come to help: Ilima, Kiawe and\l"
	.string "Sophocles. Each one has a trial too!\p"
	.string "These are the ones left:$"

SE_ZQ_Text_BurnetSevenDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared all seven trials!\n"
	.string "One on every island of Sevii.\p"
	.string "Thanks to you, we know how Alolan\n"
	.string "Pokémon live on each of them.\l"
	.string "The expedition is complete!$"

SE_ZQ_Text_BurnetHints::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The guardians like places\n"
	.string "that feel like home to them.\p"
	.string "A long road of hot springs, a forest\n"
	.string "full of Berries, a beach where things\l"
	.string "wash up, a memorial by the sea…\p"
	.string "As for the anomalies, my notes have\n"
	.string "every reading we've had so far!$"

SE_ZQ_Text_WallMapEmpty::
	.string "It's a map of the Sevii Islands,\n"
	.string "covered in notes about Alolan forms.$"

SE_ZQ_Text_WallMapTrials::
	.string "A map of the Sevii Islands.\n"
	.string "Pins mark the trials left:$"

SE_ZQ_Text_WallMapAllDone::
	.string "All seven pins have a check mark.\n"
	.string "Better tell Burnet!$"

SE_ZQ_Text_WallMapGuardians::
	.string "New pins on the map…\p"
	.string "Guardians: Kindle Road, Berry Forest,\n"
	.string "Treasure Beach, Memorial Pillar.\p"
	.string "Anomalies: Cape Brink, Mt. Ember,\n"
	.string "Treasure Beach, Berry Forest, Pattern\l"
	.string "Bush, Water Path, Sevault Canyon.$"

SE_ZQ_Text_NotesForms::
	.string "Burnet's notes: “Alolan Raichu,\n"
	.string "Exeggutor and Marowak appear when\l"
	.string "their kind evolves on these islands.\p"
	.string "Sevii's wild Pokémon carry a bit of\n"
	.string "Alola, just like the old sailors\l"
	.string "say at the harbor.”$"

SE_ZQ_Text_NotesAnomalies::
	.string "Burnet's notes: “Readings are\n"
	.string "strongest at Cape Brink.\p"
	.string "Lusamine says anomalies come and go\n"
	.string "where the land feels out of place:\l"
	.string "A volcano summit, a canyon, a bush\l"
	.string "in strange patterns, open water…”$"

@ ---------------------------------------------------------------------------------------------
@ One Island: Hau's Z-Move practice outside House2

SE_ZQ_EventScript_HauOutside::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_ZQ_PRACTICE_WON, SE_ZQ_EventScript_HauRematch
	special SE_ZQ_CheckPractice
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_HauGiveCrystalFirst
	goto_if_eq VAR_RESULT, 2, SE_ZQ_EventScript_HauWrongMove
	goto_if_eq VAR_RESULT, 3, SE_ZQ_EventScript_HauMissingRing
	goto_if_eq VAR_RESULT, 4, SE_ZQ_EventScript_HauNeedsRecovery
	msgbox SE_ZQ_Text_HauReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauLater
	goto SE_ZQ_EventScript_HauBattle

SE_ZQ_EventScript_HauRematch::
	msgbox SE_ZQ_Text_HauRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauLater
SE_ZQ_EventScript_HauBattle::
	msgbox SE_ZQ_Text_HauGo
	closemessage
	cleartrainerflag TRAINER_HAU_PRACTICE
	setflag FLAG_SE_NO_WHITEOUT
	trainerbattle_no_intro TRAINER_HAU_PRACTICE, SE_ZQ_Text_HauDefeat
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special HealPlayerParty
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_ZQ_EventScript_HauLost
	setflag FLAG_SE_ZQ_PRACTICE_WON
	msgbox SE_ZQ_Text_HauWon
	release
	end

SE_ZQ_EventScript_HauLost::
	msgbox SE_ZQ_Text_HauLost
	release
	end

SE_ZQ_EventScript_HauLater::
	msgbox SE_ZQ_Text_HauLater
	release
	end

SE_ZQ_EventScript_HauGiveCrystalFirst::
	msgbox SE_ZQ_Text_HauGiveCrystalFirst
	release
	end

SE_ZQ_EventScript_HauWrongMove::
	msgbox SE_ZQ_Text_HauWrongMove
	release
	end

SE_ZQ_EventScript_HauMissingRing::
	msgbox SE_ZQ_Text_HauMissingRing
	release
	end

SE_ZQ_EventScript_HauNeedsRecovery::
	msgbox SE_ZQ_Text_HauNeedsRecovery
	release
	end

SE_ZQ_Text_HauMissingRing::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You'll need a Z-Power Ring first!\p"
	.string "Go see Professor Kukui inside.\n"
	.string "I'll be here when you're ready!$"

SE_ZQ_Text_HauNeedsRecovery::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've got the right move!\p"
	.string "Make sure the Pokémon holding the\n"
	.string "crystal can battle and has PP left\l"
	.string "for that move. Then let's practice!$"

SE_ZQ_Text_HauReady::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ready for some Z-Move practice?\p"
	.string "Pick a move of your crystal's type\n"
	.string "and press START before choosing it.\l"
	.string "I'll show you mine too!$"

SE_ZQ_Text_HauRematch::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Want to go again? I've been\n"
	.string "practicing my Z-Move!$"

SE_ZQ_Text_HauGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! Here I come!$"

SE_ZQ_Text_HauDefeat::
	.string "Whoa! What a Z-Move!$"

SE_ZQ_Text_HauWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've totally got it!\p"
	.string "Remember, only one per battle.\n"
	.string "Good luck with the trials!$"

SE_ZQ_Text_HauLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was fun! Rest up and try\n"
	.string "again whenever you want!$"

SE_ZQ_Text_HauLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No problem! I'll be right here.$"

SE_ZQ_Text_HauGiveCrystalFirst::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hold on! None of your Pokémon\n"
	.string "is holding a Z-Crystal.\p"
	.string "Open your Bag, choose the crystal\n"
	.string "and GIVE it to a Pokémon.\p"
	.string "Then come back and we'll practice!$"

SE_ZQ_Text_HauWrongMove::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your crystal needs a\n"
	.string "{STR_VAR_1}-type move to work!\p"
	.string "Give it to a Pokémon that knows one,\n"
	.string "or teach it a move of that type.$"

@ ---------------------------------------------------------------------------------------------
@ Before Kukui's introduction, the captains send the player to One Island

SE_ZQ_EventScript_MallowNotYet::
	msgbox SE_ZQ_Text_MallowNotYet
	release
	end

SE_ZQ_Text_MallowNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Mallow, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_LanaNotYet::
	msgbox SE_ZQ_Text_LanaNotYet
	release
	end

SE_ZQ_Text_LanaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Alola. I'm Lana, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_OliviaNotYet::
	msgbox SE_ZQ_Text_OliviaNotYet
	release
	end

SE_ZQ_Text_OliviaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, hello! I'm Olivia,\n"
	.string "a Kahuna from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_MinaNotYet::
	msgbox SE_ZQ_Text_MinaNotYet
	release
	end

SE_ZQ_Text_MinaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hey. I'm Mina. I paint,\n"
	.string "and sometimes I give trials.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

@ ---------------------------------------------------------------------------------------------
@ The seven trials. Each one: a question about the place, then a battle. The crystal is the reward.

SE_ZQ_EventScript_Mallow::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_MallowNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_MALLOW, SE_ZQ_EventScript_MallowDone
	msgbox SE_ZQ_Text_MallowIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_MallowQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_BerryCheri, SE_ZQ_Text_BerryChesto, SE_ZQ_Text_BerryPecha
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_MallowRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_MALLOW
	trainerbattle_no_intro TRAINER_CAPTAIN_MALLOW, SE_ZQ_Text_MallowDefeat
	setflag FLAG_SE_ZQ_TRIAL_MALLOW
	msgbox SE_ZQ_Text_MallowCleared
SE_ZQ_EventScript_MallowReward::
	giveitem ITEM_GRASSIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_GRASSIUM
	setspeaker SE_ZQ_Text_SpeakerMallow
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_MallowDone::
	goto_if_unset FLAG_SE_ZC_GOT_GRASSIUM, SE_ZQ_EventScript_MallowReward
	msgbox SE_ZQ_Text_MallowDone
	release
	end

SE_ZQ_Text_MallowIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Mallow, a Trial\n"
	.string "Captain. Grass types are my thing!\p"
	.string "This forest is a chef's dream,\n"
	.string "Berries everywhere!\p"
	.string "Ready to take my trial?$"

SE_ZQ_Text_MallowQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} First, a cooking question!\n"
	.string "Which Berry wakes up a sleepy\l"
	.string "Pokémon?$"

SE_ZQ_Text_BerryCheri::
	.string "Cheri Berry$"
SE_ZQ_Text_BerryChesto::
	.string "Chesto Berry$"
SE_ZQ_Text_BerryPecha::
	.string "Pecha Berry$"

SE_ZQ_Text_MallowRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Right! Chesto Berries are hard,\n"
	.string "but they work every time.\p"
	.string "Now for the main course!$"

SE_ZQ_Text_MallowDefeat::
	.string "Well done! A perfect dish!$"

SE_ZQ_Text_MallowCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared my trial!\n"
	.string "Here's the Grassium Z!$"

SE_ZQ_Text_MallowDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Try the Berries around here.\n"
	.string "Some only grow in this forest!$"

SE_ZQ_EventScript_Lana::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_LanaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_LANA, SE_ZQ_EventScript_LanaDone
	msgbox SE_ZQ_Text_LanaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_LanaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonLapras, SE_ZQ_Text_MonSeel, SE_ZQ_Text_MonDelibird
	goto_if_ne VAR_RESULT, 2, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_LanaRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_LANA
	trainerbattle_no_intro TRAINER_CAPTAIN_LANA, SE_ZQ_Text_LanaDefeat
	setflag FLAG_SE_ZQ_TRIAL_LANA
	msgbox SE_ZQ_Text_LanaCleared
SE_ZQ_EventScript_LanaReward::
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_WATERIUM
	setspeaker SE_ZQ_Text_SpeakerLana
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_LanaDone::
	goto_if_unset FLAG_SE_ZC_GOT_WATERIUM, SE_ZQ_EventScript_LanaReward
	msgbox SE_ZQ_Text_LanaDone
	release
	end

SE_ZQ_Text_LanaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Alola. I'm Lana, the Water\n"
	.string "Trial Captain.\p"
	.string "The cave behind me is full of\n"
	.string "Pokémon that love the cold sea.\p"
	.string "Will you take my trial?$"

SE_ZQ_Text_LanaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Three Pokémon live around Icefall\n"
	.string "Cave. Which one is not a Water type?$"

SE_ZQ_Text_MonLapras::
	.string "Lapras$"
SE_ZQ_Text_MonSeel::
	.string "Seel$"
SE_ZQ_Text_MonDelibird::
	.string "Delibird$"

SE_ZQ_Text_LanaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That's right. Delibird is Ice and\n"
	.string "Flying. It just likes the cold.\p"
	.string "Now, let's battle. I won't go easy.$"

SE_ZQ_Text_LanaDefeat::
	.string "…You reeled me in.$"

SE_ZQ_Text_LanaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You passed. This Waterium Z\n"
	.string "is yours.$"

SE_ZQ_Text_LanaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Some say there's a crystal\n"
	.string "that shines like ice in the cave.$"

SE_ZQ_EventScript_Olivia::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_OliviaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_OLIVIA, SE_ZQ_EventScript_OliviaDone
	setvar VAR_RESULT, 0
	call_if_unset FLAG_SE_ZQ_OLIVIA_MARK_SUN, SE_ZQ_EventScript_OliviaNotRead
	call_if_unset FLAG_SE_ZQ_OLIVIA_MARK_MOON, SE_ZQ_EventScript_OliviaNotRead
	goto_if_eq VAR_RESULT, 255, SE_ZQ_EventScript_OliviaGoLook
	msgbox SE_ZQ_Text_OliviaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_OliviaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MarksFireWater, SE_ZQ_Text_MarksSunMoon, SE_ZQ_Text_MarksTwoStars
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_OliviaRight
	closemessage
	cleartrainerflag TRAINER_KAHUNA_OLIVIA
	trainerbattle_no_intro TRAINER_KAHUNA_OLIVIA, SE_ZQ_Text_OliviaDefeat
	setflag FLAG_SE_ZQ_TRIAL_OLIVIA
	msgbox SE_ZQ_Text_OliviaCleared
SE_ZQ_EventScript_OliviaReward::
	setvar VAR_0x8004, ITEM_ROCKIUM_Z
	special SE_ZQ_PickPrimaCrystal
	copyvar VAR_0x8004, VAR_RESULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	special SE_ZQ_MarkPrimaCrystal
	setflag FLAG_SE_ZC_OLIVIA_REWARD
	setspeaker SE_ZQ_Text_SpeakerOlivia
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

@ Ruin Valley (AUDIT pass 41): Olivia asks about the two carved stones by the Dotted Hole
SE_ZQ_EventScript_OliviaNotRead::
	setvar VAR_RESULT, 255
	return

SE_ZQ_EventScript_OliviaGoLook::
	goto_if_set FLAG_SE_ZQ_OLIVIA_ASKED, SE_ZQ_EventScript_OliviaGoLookAgain
	msgbox SE_ZQ_Text_OliviaGoLook
	setflag FLAG_SE_ZQ_OLIVIA_ASKED
	release
	end

SE_ZQ_EventScript_OliviaGoLookAgain::
	msgbox SE_ZQ_Text_OliviaGoLookAgain
	release
	end

SE_ZQ_EventScript_MarkSun::
	msgbox SE_ZQ_Text_MarkSun, MSGBOX_SIGN
	goto_if_unset FLAG_SE_ZQ_OLIVIA_ASKED, SE_ZQ_EventScript_End
	setflag FLAG_SE_ZQ_OLIVIA_MARK_SUN
	end

SE_ZQ_EventScript_MarkMoon::
	msgbox SE_ZQ_Text_MarkMoon, MSGBOX_SIGN
	goto_if_unset FLAG_SE_ZQ_OLIVIA_ASKED, SE_ZQ_EventScript_End
	setflag FLAG_SE_ZQ_OLIVIA_MARK_MOON
	end

SE_ZQ_EventScript_OliviaDone::
	goto_if_unset FLAG_SE_ZQ_OLIVIA_MARK_SUN, SE_ZQ_EventScript_OliviaDoneOld
	goto_if_unset FLAG_SE_ZC_OLIVIA_REWARD, SE_ZQ_EventScript_OliviaReward
	msgbox SE_ZQ_Text_OliviaDone
	release
	end

@ A save that beat her before pass 41 (when her trial was elsewhere): she only says it was passed, and
@ gives a pending prize here. Her trial only exists in Ruin Valley now.
SE_ZQ_EventScript_OliviaDoneOld::
	msgbox SE_ZQ_Text_OliviaDoneOld
	goto_if_unset FLAG_SE_ZC_OLIVIA_REWARD, SE_ZQ_EventScript_OliviaReward
	release
	end

SE_ZQ_Text_OliviaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You read both stones? Then\n"
	.string "let's see how sharp your eyes are!\p"
	.string "Shall we start my trial?$"

SE_ZQ_Text_OliviaGoLook::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, hello! I'm Olivia, a\n"
	.string "Kahuna from Alola.\p"
	.string "These ruins are as old as the rocks\n"
	.string "of my island. I love them!\p"
	.string "Here's my trial: Two stones of this\n"
	.string "valley bear old carvings.\p"
	.string "Find them, read them both, and come\n"
	.string "back to me!$"

SE_ZQ_Text_OliviaGoLookAgain::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Two carved stones, somewhere\n"
	.string "around these ruins. Look closely!$"

SE_ZQ_Text_OliviaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} What do the carvings on the two\n"
	.string "stones show?$"

SE_ZQ_Text_MarksFireWater::
	.string "Fire and water$"
SE_ZQ_Text_MarksSunMoon::
	.string "The sun and the moon$"
SE_ZQ_Text_MarksTwoStars::
	.string "Two stars$"

SE_ZQ_Text_MarkSun::
	.string "A sun is carved into this stone.\n"
	.string "Its rays reach for the sky.$"

SE_ZQ_Text_MarkMoon::
	.string "A crescent moon is carved into\n"
	.string "this stone, worn smooth by time.$"

SE_ZQ_Text_OliviaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Sharp as a gem! Now show me what\n"
	.string "your team is made of!$"

SE_ZQ_Text_OliviaDefeat::
	.string "Rock solid. I'm impressed!$"

SE_ZQ_Text_OliviaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take this crystal.\n"
	.string "Make it shine!$"

SE_ZQ_Text_OliviaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The sun and the moon… Some say\n"
	.string "two Pokémon of light sleep in\l"
	.string "this valley.$"

SE_ZQ_Text_OliviaDoneOld::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, it's you! You already\n"
	.string "passed my trial. Rock solid!\p"
	.string "These ruins are lovely, aren't they?$"

SE_ZQ_EventScript_Mina::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_MinaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_MINA, SE_ZQ_EventScript_MinaDone
	msgbox SE_ZQ_Text_MinaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_MinaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonJigglypuff, SE_ZQ_Text_MonClefairy, SE_ZQ_Text_MonSnubbull
	goto_if_ne VAR_RESULT, 0, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_MinaRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_MINA
	trainerbattle_no_intro TRAINER_CAPTAIN_MINA, SE_ZQ_Text_MinaDefeat
	setflag FLAG_SE_ZQ_TRIAL_MINA
	msgbox SE_ZQ_Text_MinaCleared
SE_ZQ_EventScript_MinaReward::
	giveitem ITEM_FAIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_FAIRIUM
	setspeaker SE_ZQ_Text_SpeakerMina
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_MinaDone::
	goto_if_unset FLAG_SE_ZC_GOT_FAIRIUM, SE_ZQ_EventScript_MinaReward
	msgbox SE_ZQ_Text_MinaDone
	release
	end

SE_ZQ_Text_MinaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hey. I'm Mina. I paint,\n"
	.string "and sometimes I give trials.\p"
	.string "I'm painting a Fairy-type Pokémon,\n"
	.string "but it's not done yet.\p"
	.string "Want to try my trial?$"

SE_ZQ_Text_MinaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Look at my painting. It's round and\n"
	.string "pink, with big eyes, and it's\l"
	.string "singing everyone to sleep.\p"
	.string "Who is it?$"

SE_ZQ_Text_MonJigglypuff::
	.string "Jigglypuff$"
SE_ZQ_Text_MonClefairy::
	.string "Clefairy$"
SE_ZQ_Text_MonSnubbull::
	.string "Snubbull$"

SE_ZQ_Text_MinaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yup. You've got a good eye.\n"
	.string "Now let's see your battling.$"

SE_ZQ_Text_MinaDefeat::
	.string "Nice colors. I like your style.$"

SE_ZQ_Text_MinaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Trial cleared.\n"
	.string "Here, the Fairium Z.$"

SE_ZQ_Text_MinaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll paint your team next.\n"
	.string "Hold still… just kidding.$"

SE_ZQ_EventScript_TrialLater::
	msgbox SE_ZQ_Text_TrialLater
	release
	end

SE_ZQ_EventScript_TrialWrong::
	msgbox SE_ZQ_Text_TrialWrong
	release
	end

SE_ZQ_EventScript_TrialNoRoom::
	msgbox SE_ZQ_Text_TrialNoRoom
	release
	end

SE_ZQ_Text_TrialLater::
	.string "Come back whenever you're ready!$"

SE_ZQ_Text_TrialWrong::
	.string "Hmm, not quite! Think it over and\n"
	.string "talk to me again.$"

SE_ZQ_Text_TrialNoRoom::
	.string "Your Bag is full! Make some room and\n"
	.string "come back for your crystal.$"

SE_ZQ_Text_SpeakerMallow:
	.string "Mallow$"

SE_ZQ_Text_SpeakerLana:
	.string "Lana$"

SE_ZQ_Text_SpeakerOlivia:
	.string "Olivia$"

SE_ZQ_Text_SpeakerMina:
	.string "Mina$"

SE_ZQ_Text_SpeakerSophocles:
	.string "Sophocles$"

SE_ZQ_Text_SpeakerIlima:
	.string "Ilima$"

SE_ZQ_Text_SpeakerKiawe:
	.string "Kiawe$"

SE_ZQ_Text_TrialReturnToBurnet::
	.string "Tell Burnet you cleared this trial!$"

@ ---------------------------------------------------------------------------------------------
@ Z-Crystals found on the isles (object flag = FLAG_SE_ZC_*)

@ Ruin Valley's crystal is an item ball again (AUDIT pass 41); Mt. Ember's crystal is Kiawe's reward
SE_ZQ_EventScript_ItemGroundium::
	finditem ITEM_GROUNDIUM_Z
	end

SE_ZQ_EventScript_End::
	end

SE_ZQ_EventScript_ItemBuginium::
	finditem ITEM_BUGINIUM_Z
	end
SE_ZQ_EventScript_ItemPoisonium::
	finditem ITEM_POISONIUM_Z
	end
SE_ZQ_EventScript_ItemIcium::
	finditem ITEM_ICIUM_Z
	end
SE_ZQ_EventScript_ItemDragonium::
	finditem ITEM_DRAGONIUM_Z
	end
SE_ZQ_EventScript_ItemSteelium::
	finditem ITEM_STEELIUM_Z
	end
SE_ZQ_EventScript_ItemFlyinium::
	finditem ITEM_FLYINIUM_Z
	end

@ Seven Island: the karate fan's errand (Fightinium Z)
SE_ZQ_EventScript_KarateFan::
	lock
	faceplayer
	goto_if_set FLAG_SE_ZC_FIGHTINIUM, SE_ZQ_EventScript_KarateFanDone
	msgbox SE_ZQ_Text_KarateFanAsk
	setvar VAR_0x8004, TYPE_FIGHTING
	special SE_ZQ_PartyKnowsMoveType
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_KarateFanNotYet
	msgbox SE_ZQ_Text_KarateFanThanks
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_FIGHTINIUM
	release
	end

SE_ZQ_EventScript_KarateFanNotYet::
	msgbox SE_ZQ_Text_KarateFanNotYet
	release
	end

SE_ZQ_EventScript_KarateFanDone::
	msgbox SE_ZQ_Text_KarateFanDone
	release
	end

SE_ZQ_Text_KarateFanAsk::
	.string "I came to Sevii to train like the\n"
	.string "Black Belts of the canyon!\p"
	.string "Show me a Pokémon that knows a\n"
	.string "Fighting-type move!$"

SE_ZQ_Text_KarateFanNotYet::
	.string "None of your Pokémon knows one?\n"
	.string "Come back when one does!$"

SE_ZQ_Text_KarateFanThanks::
	.string "Hiyah! What form! Take this crystal,\n"
	.string "it's wasted on me!$"

SE_ZQ_Text_KarateFanDone::
	.string "One day, I'll unleash my own\n"
	.string "Z-Move! Hiyah!$"

@ ---------------------------------------------------------------------------------------------
@ Lusamine: Two Island's market, then Cape Brink after the report

SE_ZQ_EventScript_LusamineTown::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_ZQ_Text_LusamineTown
	release
	end

SE_ZQ_EventScript_LusamineCape::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_set FLAG_SE_ZQ_LUSAMINE_WON, SE_ZQ_EventScript_LusamineCheckReward
	call_if_unset FLAG_SE_LEG_NIHILEGO, SE_ZQ_EventScript_LusamineNihilegoPresent
	call_if_set FLAG_SE_LEG_NIHILEGO, SE_ZQ_EventScript_LusamineNihilegoCaught
	msgbox SE_ZQ_Text_LusamineAnomalyHints
	msgbox SE_ZQ_Text_LusamineOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_LusamineLater
	msgbox SE_ZQ_Text_LusamineGo
	closemessage
	cleartrainerflag TRAINER_LUSAMINE_CAPE
	trainerbattle_no_intro TRAINER_LUSAMINE_CAPE, SE_ZQ_Text_LusamineDefeat
	setflag FLAG_SE_ZQ_LUSAMINE_WON
	goto_if_set FLAG_SE_ZC_GOT_PSYCHIUM, SE_ZQ_EventScript_LusamineAfter
SE_ZQ_EventScript_LusamineReward::
	msgbox SE_ZQ_Text_LusamineReward
	giveitem ITEM_PSYCHIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_PSYCHIUM
SE_ZQ_EventScript_LusamineAfter::
	msgbox SE_ZQ_Text_LusamineAfter
	release
	end

SE_ZQ_EventScript_LusamineCheckReward::
	goto_if_unset FLAG_SE_ZC_GOT_PSYCHIUM, SE_ZQ_EventScript_LusamineReward
	goto SE_ZQ_EventScript_LusamineAfter

SE_ZQ_EventScript_LusamineNihilegoPresent::
	msgbox SE_ZQ_Text_LusamineCape
	return

SE_ZQ_EventScript_LusamineNihilegoCaught::
	msgbox SE_ZQ_Text_LusamineNihilegoCaught
	return

SE_ZQ_EventScript_LusamineLater::
	msgbox SE_ZQ_Text_LusamineLater
	release
	end

SE_ZQ_Text_LusamineTown::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I am Lusamine, of the\n"
	.string "Aether Foundation.\p"
	.string "I came with Kukui's expedition to\n"
	.string "watch over the Pokémon of Sevii.\p"
	.string "This market sells such charming\n"
	.string "things… Isn't that lovely?$"

SE_ZQ_Text_LusamineCape::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, it's you.\p"
	.string "The readings here are unlike\n"
	.string "anything else in Sevii.\p"
	.string "In Alola, such anomalies open the\n"
	.string "way for Ultra Beasts, creatures from\l"
	.string "another world.\p"
	.string "One seems to have settled right\n"
	.string "here, on this cape.$"

SE_ZQ_Text_LusamineNihilegoCaught::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, you caught the Nihilego here.\p"
	.string "There's still more to learn about\n"
	.string "the other anomalies.$"

SE_ZQ_Text_LusamineAnomalyHints::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Other Ultra Beasts may be resting\n"
	.string "where the land feels strange:\l"
	.string "A summit, a canyon, the open water…$"

SE_ZQ_Text_LusamineOffer::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Before you go looking, show me how\n"
	.string "you treat your Pokémon.\l"
	.string "Will you battle me?$"

SE_ZQ_Text_LusamineGo::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} How delightful. Let us begin.$"

SE_ZQ_Text_LusamineDefeat::
	.string "Such beautiful bonds…$"

SE_ZQ_Text_LusamineReward::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've earned this.$"

SE_ZQ_Text_LusamineAfter::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Be careful with the\n"
	.string "Ultra Beasts. They are not\l"
	.string "from our world.$"

SE_ZQ_Text_LusamineLater::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} As you wish.$"

@ ---------------------------------------------------------------------------------------------
@ Gladion: Five Island, once Team Rocket's case is closed

SE_ZQ_EventScript_Gladion::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_ZQ_GLADION_WON, SE_ZQ_EventScript_GladionCheckReward
	msgbox SE_ZQ_Text_GladionIntro
	msgbox SE_ZQ_Text_GladionOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_GladionLater
	msgbox SE_ZQ_Text_GladionGo
	closemessage
	cleartrainerflag TRAINER_GLADION_FIVE_ISLAND
	trainerbattle_no_intro TRAINER_GLADION_FIVE_ISLAND, SE_ZQ_Text_GladionDefeat
	setflag FLAG_SE_ZQ_GLADION_WON
	goto_if_set FLAG_SE_ZC_GOT_DARKINIUM, SE_ZQ_EventScript_GladionAfter
SE_ZQ_EventScript_GladionReward::
	msgbox SE_ZQ_Text_GladionReward
	giveitem ITEM_DARKINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_DARKINIUM
SE_ZQ_EventScript_GladionAfter::
	msgbox SE_ZQ_Text_GladionAfter
	release
	end

SE_ZQ_EventScript_GladionCheckReward::
	goto_if_unset FLAG_SE_ZC_GOT_DARKINIUM, SE_ZQ_EventScript_GladionReward
	goto SE_ZQ_EventScript_GladionAfter

SE_ZQ_EventScript_GladionLater::
	msgbox SE_ZQ_Text_GladionLater
	release
	end

SE_ZQ_Text_GladionIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …So you're the one who\n"
	.string "ran Team Rocket off these islands.\p"
	.string "I'm Gladion. I came with Kukui's\n"
	.string "expedition, though not for the\l"
	.string "research.\p"
	.string "My mother runs the Aether\n"
	.string "Foundation. Lusamine.\p"
	.string "When she gets interested in\n"
	.string "something, I like to keep an eye\l"
	.string "on it myself.$"

SE_ZQ_Text_GladionOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Enough talk. Battle me.$"

SE_ZQ_Text_GladionGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Don't hold back.$"

SE_ZQ_Text_GladionDefeat::
	.string "…Not bad. Not bad at all.$"

SE_ZQ_Text_GladionReward::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take it. I don't need two.$"

SE_ZQ_Text_GladionAfter::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} If you see my mother on\n"
	.string "Two Island, tell her… never mind.$"

SE_ZQ_Text_GladionLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Tch. Suit yourself.$"

@ ---------------------------------------------------------------------------------------------
@ The three trials added later (AUDIT pass 39). Each one moves an island crystal to its reward:
@ Sophocles gives Cape Brink's Electrium Z and Ilima Lost Cave's Ghostium Z. Kiawe (on Mt. Ember's
@ summit since pass 41) gives Mt. Ember's crystal. A save that already took that crystal from the old
@ item ball gets a Bottle Cap.


@ Before Kukui's introduction they send the player to One Island
SE_ZQ_EventScript_SophoclesNotYet::
	msgbox SE_ZQ_Text_SophoclesNotYet
	release
	end

SE_ZQ_EventScript_IlimaNotYet::
	msgbox SE_ZQ_Text_IlimaNotYet
	release
	end

SE_ZQ_EventScript_KiaweNotYet::
	msgbox SE_ZQ_Text_KiaweNotYet
	release
	end

SE_ZQ_EventScript_PrizeNoRoom::
	msgbox SE_ZQ_Text_PrizeNoRoom
	release
	end

@ --- Sophocles, Cape Brink (Two Island): a sensor that reads wrong ----------------------------

SE_ZQ_EventScript_Sophocles::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_SophoclesNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_SOPHOCLES, SE_ZQ_EventScript_SophoclesDone
	goto_if_set FLAG_SE_ZQ_SOPH_EXPLAINED, SE_ZQ_EventScript_SophoclesQuestion
	goto_if_set FLAG_SE_ZQ_SOPH_STARTED, SE_ZQ_EventScript_SophoclesWaiting
	msgbox SE_ZQ_Text_SophoclesIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_SophoclesTask
	setflag FLAG_SE_ZQ_SOPH_STARTED
	release
	end

SE_ZQ_EventScript_SophoclesWaiting::
	special SE_ZQ_SensorsChecked
	goto_if_eq VAR_RESULT, TRUE, SE_ZQ_EventScript_SophoclesAskMolayne
	msgbox SE_ZQ_Text_SophoclesSensorsLeft
	release
	end

SE_ZQ_EventScript_SophoclesAskMolayne::
	msgbox SE_ZQ_Text_SophoclesAskMolayne
	release
	end

SE_ZQ_EventScript_SophoclesQuestion::
	msgbox SE_ZQ_Text_SophoclesQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonTogedemaru, SE_ZQ_Text_MonOricorio, SE_ZQ_Text_MonCharjabug
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_SophoclesRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_SOPHOCLES
	trainerbattle_no_intro TRAINER_CAPTAIN_SOPHOCLES, SE_ZQ_Text_SophoclesDefeat
	setflag FLAG_SE_ZQ_TRIAL_SOPHOCLES
	msgbox SE_ZQ_Text_SophoclesCleared
SE_ZQ_EventScript_SophoclesReward::
	goto_if_set FLAG_SE_ZC_ELECTRIUM, SE_ZQ_EventScript_SophoclesBottleCap
	giveitem ITEM_ELECTRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_ELECTRIUM
	setflag FLAG_SE_ZC_GOT_SOPHOCLES
	setspeaker SE_ZQ_Text_SpeakerSophocles
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_SophoclesBottleCap::
	msgbox SE_ZQ_Text_AlreadyHaveCrystal
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_PrizeNoRoom
	setflag FLAG_SE_ZC_GOT_SOPHOCLES
	setspeaker SE_ZQ_Text_SpeakerSophocles
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_SophoclesDone::
	goto_if_unset FLAG_SE_ZC_GOT_SOPHOCLES, SE_ZQ_EventScript_SophoclesReward
	msgbox SE_ZQ_Text_SophoclesDone
	release
	end

@ The three sensors (bg events of Cape Brink)
SE_ZQ_EventScript_Sensor1::
	lockall
	call SE_ZQ_EventScript_SensorActive
	msgbox SE_ZQ_Text_SensorNormal
	setflag FLAG_SE_ZQ_SOPH_SENSOR_1
	releaseall
	end

SE_ZQ_EventScript_Sensor2::
	lockall
	call SE_ZQ_EventScript_SensorActive
	msgbox SE_ZQ_Text_SensorNormal
	setflag FLAG_SE_ZQ_SOPH_SENSOR_2
	releaseall
	end

SE_ZQ_EventScript_Sensor3::
	lockall
	call SE_ZQ_EventScript_SensorActive
	msgbox SE_ZQ_Text_SensorOdd
	setflag FLAG_SE_ZQ_SOPH_SENSOR_3
	releaseall
	end

@ Outside the trial the sensors just hum (the script stops here)
SE_ZQ_EventScript_SensorActive::
	goto_if_unset FLAG_SE_ZQ_SOPH_STARTED, SE_ZQ_EventScript_SensorIdle
	goto_if_set FLAG_SE_ZQ_TRIAL_SOPHOCLES, SE_ZQ_EventScript_SensorIdle
	return

SE_ZQ_EventScript_SensorIdle::
	msgbox SE_ZQ_Text_SensorIdle
	releaseall
	end

@ --- Molayne, Sophocles' cousin, reads the results ------------------------------------------

SE_ZQ_EventScript_Molayne::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_ZQ_TRIAL_SOPHOCLES, SE_ZQ_EventScript_MolayneOffer
	goto_if_set FLAG_SE_ZQ_SOPH_EXPLAINED, SE_ZQ_EventScript_MolayneTellSophocles
	goto_if_unset FLAG_SE_ZQ_SOPH_STARTED, SE_ZQ_EventScript_MolayneHello
	special SE_ZQ_SensorsChecked
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_MolayneCheckThem
	msgbox SE_ZQ_Text_MolayneReading
	setflag FLAG_SE_ZQ_SOPH_EXPLAINED
	release
	end

SE_ZQ_EventScript_MolayneHello::
	msgbox SE_ZQ_Text_MolayneHello
	release
	end

SE_ZQ_EventScript_MolayneCheckThem::
	msgbox SE_ZQ_Text_MolayneCheckThem
	release
	end

SE_ZQ_EventScript_MolayneTellSophocles::
	msgbox SE_ZQ_Text_MolayneTellSophocles
	release
	end

SE_ZQ_EventScript_MolayneOffer::
	msgbox SE_ZQ_Text_MolayneOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_MolayneGo
	closemessage
	cleartrainerflag TRAINER_ELITE_FOUR_MOLAYNE
	trainerbattle_no_intro TRAINER_ELITE_FOUR_MOLAYNE, SE_ZQ_Text_MolayneDefeat
	setflag FLAG_SE_ZQ_MOLAYNE_WON
	msgbox SE_ZQ_Text_MolayneAfter
	release
	end

@ --- Ilima, Five Island: which Alolan Pokémon settled in the meadow ---------------------------

SE_ZQ_EventScript_Ilima::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_IlimaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_ILIMA, SE_ZQ_EventScript_IlimaDone
	goto_if_set FLAG_SE_ZQ_ILIMA_ASKED, SE_ZQ_EventScript_IlimaQuestion
	goto_if_set FLAG_SE_ZQ_ILIMA_STARTED, SE_ZQ_EventScript_IlimaWaiting
	msgbox SE_ZQ_Text_IlimaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_IlimaTask
	setflag FLAG_SE_ZQ_ILIMA_STARTED
	release
	end

SE_ZQ_EventScript_IlimaWaiting::
	msgbox SE_ZQ_Text_IlimaWaiting
	release
	end

SE_ZQ_EventScript_IlimaQuestion::
	msgbox SE_ZQ_Text_IlimaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonStufful, SE_ZQ_Text_MonRockruff, SE_ZQ_Text_MonYungoos
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_IlimaRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_ILIMA
	trainerbattle_no_intro TRAINER_CAPTAIN_ILIMA, SE_ZQ_Text_IlimaDefeat
	setflag FLAG_SE_ZQ_TRIAL_ILIMA
	msgbox SE_ZQ_Text_IlimaCleared
SE_ZQ_EventScript_IlimaReward::
	goto_if_set FLAG_SE_ZC_GHOSTIUM, SE_ZQ_EventScript_IlimaBottleCap
	giveitem ITEM_GHOSTIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GHOSTIUM
	setflag FLAG_SE_ZC_GOT_ILIMA
	setspeaker SE_ZQ_Text_SpeakerIlima
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_IlimaBottleCap::
	msgbox SE_ZQ_Text_AlreadyHaveCrystal
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_PrizeNoRoom
	setflag FLAG_SE_ZC_GOT_ILIMA
	setspeaker SE_ZQ_Text_SpeakerIlima
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_IlimaDone::
	goto_if_unset FLAG_SE_ZC_GOT_ILIMA, SE_ZQ_EventScript_IlimaReward
	msgbox SE_ZQ_Text_IlimaDone
	release
	end

@ The neighbour who looks after the meadow
SE_ZQ_EventScript_FiveIslandNeighbor::
	lock
	faceplayer
	goto_if_unset FLAG_SE_ZQ_ILIMA_STARTED, SE_ZQ_EventScript_NeighborUsual
	goto_if_set FLAG_SE_ZQ_TRIAL_ILIMA, SE_ZQ_EventScript_NeighborUsual
	msgbox SE_ZQ_Text_NeighborClue
	setflag FLAG_SE_ZQ_ILIMA_ASKED
	release
	end

SE_ZQ_EventScript_NeighborUsual::
	msgbox SE_ZQ_Text_NeighborUsual
	release
	end

@ --- Kiawe, Mt. Ember summit (One Island): the trial of flames (AUDIT pass 41) ---------------
@ Kiawe shows the order of the three fire vents of the summit; the player lights them in that order
@ (a mistake puts them out: start again), then Kiawe offers the battle. His reward is the Mt. Ember
@ crystal that lay in an item ball on the way up (FLAG_SE_ZC_MT_EMBER_BALL, the One Island trio).
@ Saves that cleared his Ruin Valley trial keep it, and get that crystal too if they never took the ball.

SE_ZQ_EventScript_Kiawe::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_KiaweNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_KIAWE, SE_ZQ_EventScript_KiaweDone
	goto_if_set FLAG_SE_ZQ_KIAWE_LIT, SE_ZQ_EventScript_KiaweOffer
	goto_if_set FLAG_SE_ZQ_KIAWE_STARTED, SE_ZQ_EventScript_KiaweAgain
	msgbox SE_ZQ_Text_KiaweIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	setflag FLAG_SE_ZQ_KIAWE_STARTED
	call SE_ZQ_EventScript_KiaweDemo
	release
	end

SE_ZQ_EventScript_KiaweAgain::
	msgbox SE_ZQ_Text_KiaweAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SE_ZQ_EventScript_KiaweShowAgain
	msgbox SE_ZQ_Text_KiaweGoOn
	release
	end

SE_ZQ_EventScript_KiaweShowAgain::
	call SE_ZQ_EventScript_KiaweDemo
	release
	end

@ The order: Left vent, right vent, middle vent (VAR_TEMP_4 counts the vents lit, 0 when the map loads)
SE_ZQ_EventScript_KiaweDemo::
	setvar VAR_TEMP_4, 0
	call SE_ZQ_EventScript_DrawVents
	msgbox SE_ZQ_Text_KiaweDemo1
	setvar VAR_TEMP_4, 1
	call SE_ZQ_EventScript_DrawVents
	playse SE_M_EMBER
	waitse
	msgbox SE_ZQ_Text_KiaweDemo2
	setvar VAR_TEMP_4, 2
	call SE_ZQ_EventScript_DrawVents
	playse SE_M_EMBER
	waitse
	msgbox SE_ZQ_Text_KiaweDemo3
	setvar VAR_TEMP_4, 3
	call SE_ZQ_EventScript_DrawVents
	playse SE_M_EMBER
	waitse
	msgbox SE_ZQ_Text_KiaweDemo4
	setvar VAR_TEMP_4, 0
	call SE_ZQ_EventScript_DrawVents
	return

SE_ZQ_EventScript_DrawVents::
	special SE_ZQ_UpdateKiaweVents
	special DrawWholeMapView
	return

SE_ZQ_EventScript_KiaweOffer::
	msgbox SE_ZQ_Text_KiaweOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_KiaweRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_KIAWE
	trainerbattle_no_intro TRAINER_CAPTAIN_KIAWE, SE_ZQ_Text_KiaweDefeat
	setflag FLAG_SE_ZQ_TRIAL_KIAWE
	msgbox SE_ZQ_Text_KiaweCleared
SE_ZQ_EventScript_KiaweReward::
	goto_if_set FLAG_SE_ZC_MT_EMBER_BALL, SE_ZQ_EventScript_KiaweBottleCap
	setvar VAR_0x8004, ITEM_FIRIUM_Z
	special SE_ZQ_PickPrimaCrystal
	goto_if_eq VAR_RESULT, ITEM_NONE, SE_ZQ_EventScript_KiaweBottleCap
	copyvar VAR_0x8004, VAR_RESULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	special SE_ZQ_MarkPrimaCrystal
	setflag FLAG_SE_ZC_MT_EMBER_BALL
	setflag FLAG_SE_ZC_GOT_KIAWE
	setspeaker SE_ZQ_Text_SpeakerKiawe
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_KiaweBottleCap::
	msgbox SE_ZQ_Text_AlreadyHaveCrystal
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_PrizeNoRoom
	setflag FLAG_SE_ZC_MT_EMBER_BALL
	setflag FLAG_SE_ZC_GOT_KIAWE
	setspeaker SE_ZQ_Text_SpeakerKiawe
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

@ Saves that cleared his trial before pass 41 (Groundium Z) still find Mt. Ember's crystal with him;
@ he only says the trial was cleared
SE_ZQ_EventScript_KiaweDone::
	goto_if_unset FLAG_SE_ZC_GOT_KIAWE, SE_ZQ_EventScript_KiaweReward
	goto_if_unset FLAG_SE_ZC_MT_EMBER_BALL, SE_ZQ_EventScript_KiaweEmberCrystal
	msgbox SE_ZQ_Text_KiaweDone
	release
	end

SE_ZQ_EventScript_KiaweEmberCrystal::
	setvar VAR_0x8004, ITEM_FIRIUM_Z
	special SE_ZQ_PickPrimaCrystal
	goto_if_eq VAR_RESULT, ITEM_NONE, SE_ZQ_EventScript_KiaweEmberNone
	msgbox SE_ZQ_Text_KiaweFoundOnTheWay
	copyvar VAR_0x8004, VAR_RESULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_PrizeNoRoom
	special SE_ZQ_MarkPrimaCrystal
SE_ZQ_EventScript_KiaweEmberNone::
	setflag FLAG_SE_ZC_MT_EMBER_BALL
	msgbox SE_ZQ_Text_KiaweDone
	release
	end

@ The three fire vents of the summit (bg events): 1 left, 2 right, 3 middle
SE_ZQ_EventScript_VentLeft::
	lockall
	setvar VAR_0x8005, 1
	goto SE_ZQ_EventScript_Vent

SE_ZQ_EventScript_VentRight::
	lockall
	setvar VAR_0x8005, 2
	goto SE_ZQ_EventScript_Vent

SE_ZQ_EventScript_VentMiddle::
	lockall
	setvar VAR_0x8005, 3
	goto SE_ZQ_EventScript_Vent

SE_ZQ_EventScript_Vent::
	goto_if_unset FLAG_SE_ZQ_KIAWE_STARTED, SE_ZQ_EventScript_VentUsual
	goto_if_set FLAG_SE_ZQ_KIAWE_LIT, SE_ZQ_EventScript_VentBurning
	goto_if_set FLAG_SE_ZQ_TRIAL_KIAWE, SE_ZQ_EventScript_VentUsual
	@ the expected vent is the next one in the order: 1, 2, 3
	copyvar VAR_0x8006, VAR_TEMP_4
	addvar VAR_0x8006, 1
	goto_if_ne VAR_0x8005, VAR_0x8006, SE_ZQ_EventScript_VentWrong
	addvar VAR_TEMP_4, 1
	call SE_ZQ_EventScript_DrawVents
	playse SE_M_EMBER
	waitse
	goto_if_eq VAR_TEMP_4, 3, SE_ZQ_EventScript_VentAllLit
	msgbox SE_ZQ_Text_VentLit
	releaseall
	end

SE_ZQ_EventScript_VentAllLit::
	setflag FLAG_SE_ZQ_KIAWE_LIT
	msgbox SE_ZQ_Text_VentAllLit
	releaseall
	end

SE_ZQ_EventScript_VentWrong::
	setvar VAR_TEMP_4, 0
	call SE_ZQ_EventScript_DrawVents
	playse SE_M_HAZE
	waitse
	msgbox SE_ZQ_Text_VentWrong
	releaseall
	end

SE_ZQ_EventScript_VentBurning::
	msgbox SE_ZQ_Text_VentBurning
	releaseall
	end

SE_ZQ_EventScript_VentUsual::
	msgbox SE_ZQ_Text_VentUsual
	releaseall
	end

@ --- Kahili, Alola's Elite Four, on Bond Bridge (Three Island) -------------------------------

SE_ZQ_EventScript_Kahili::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_ZQ_Text_KahiliHello
	goto_if_unset FLAG_SE_ZQ_REPORTED, SE_ZQ_EventScript_KahiliEnd
	msgbox SE_ZQ_Text_KahiliOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_KahiliLater
	msgbox SE_ZQ_Text_KahiliGo
	closemessage
	cleartrainerflag TRAINER_ELITE_FOUR_KAHILI
	trainerbattle_no_intro TRAINER_ELITE_FOUR_KAHILI, SE_ZQ_Text_KahiliDefeat
	setflag FLAG_SE_ZQ_KAHILI_WON
	msgbox SE_ZQ_Text_KahiliAfter
SE_ZQ_EventScript_KahiliEnd::
	release
	end

SE_ZQ_EventScript_KahiliLater::
	msgbox SE_ZQ_Text_KahiliLater
	release
	end

@ --- Texts ------------------------------------------------------------------------------------

SE_ZQ_Text_SophoclesNotYet::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh! H-hi. I'm Sophocles,\n"
	.string "a Trial Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_Text_IlimaNotYet::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Ilima, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_Text_KiaweNotYet::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola. I'm Kiawe, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Seven trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's down in One Island\l"
	.string "town, in the house west of the\l"
	.string "Pokémon Center. Get your Z-Power\l"
	.string "Ring there, then climb back up!$"

SE_ZQ_Text_AlreadyHaveCrystal::
	.string "This crystal was once lying on the\n"
	.string "island… and you found it already?\p"
	.string "Then take this instead!$"

SE_ZQ_Text_PrizeNoRoom::
	.string "Your Bag is full! Make some room and\n"
	.string "come back for your prize.$"

SE_ZQ_Text_SophoclesIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the Trainer doing the\n"
	.string "trials? Great timing!\p"
	.string "I built sensors for Burnet's study\n"
	.string "and set three of them on the cape.\p"
	.string "But one of them keeps sending crazy\n"
	.string "numbers, and I can't tell which!\p"
	.string "Will you take on my trial and help\n"
	.string "me find out?$"

SE_ZQ_Text_SophoclesTask::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Thanks! The sensors are small\n"
	.string "posts with red stickers.\p"
	.string "One is west of the house up north,\n"
	.string "one is in the grass on the west path,\l"
	.string "and one is by the steps halfway up.\p"
	.string "Check all three, then show the\n"
	.string "readings to my cousin Molayne.\l"
	.string "He's great at reading data!$"

SE_ZQ_Text_SophoclesSensorsLeft::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Look for the red posts west\n"
	.string "of the house, in the grass on the\l"
	.string "west path and by the middle steps.\p"
	.string "Check all three, then talk to\n"
	.string "Molayne!$"

SE_ZQ_Text_SophoclesAskMolayne::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've got all three readings?\n"
	.string "Show them to Molayne!$"

SE_ZQ_Text_SophoclesQuestion::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Molayne figured it out? So\n"
	.string "the sensor isn't broken at all!\p"
	.string "Then tell me: Which Pokémon was\n"
	.string "behind the crazy numbers?$"

SE_ZQ_Text_MonTogedemaru::
	.string "Togedemaru$"
SE_ZQ_Text_MonOricorio::
	.string "Oricorio$"
SE_ZQ_Text_MonCharjabug::
	.string "Charjabug$"

SE_ZQ_Text_SophoclesRight::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Right! A Pom-Pom Oricorio,\n"
	.string "dancing on my sensor!\p"
	.string "They came for the flowers, and now\n"
	.string "they live here. That's real data!\p"
	.string "Okay… now the battle part of the\n"
	.string "trial. My Electric types are ready!$"

SE_ZQ_Text_SophoclesDefeat::
	.string "My calculations were off…$"

SE_ZQ_Text_SophoclesCleared::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared my trial!\n"
	.string "Here's your prize!$"

SE_ZQ_Text_SophoclesDone::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm adding an Oricorio filter\n"
	.string "to my sensors. No more crazy numbers!$"

SE_ZQ_Text_SensorIdle::
	.string "A small post with a sticker that\n"
	.string "says “Sophocles”. It hums quietly.$"

SE_ZQ_Text_SensorNormal::
	.string "You checked the sensor.\n"
	.string "The readings look steady.$"

SE_ZQ_Text_SensorOdd::
	.string "You checked the sensor.\n"
	.string "The readings jump up and down!\p"
	.string "There are bright feathers all\n"
	.string "around the post…$"

SE_ZQ_Text_MolayneHello::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hello. I'm Molayne, of Alola's\n"
	.string "Elite Four.\p"
	.string "My cousin Sophocles asked me to\n"
	.string "help with his sensors. He's a\l"
	.string "genius, but he worries a lot.$"

SE_ZQ_Text_MolayneCheckThem::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll need the readings of all\n"
	.string "three sensors to tell what's wrong.$"

SE_ZQ_Text_MolayneReading::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Let's see… Two sensors read\n"
	.string "steady. The one by the rocks jumps.\p"
	.string "Jumps of static, bright feathers\n"
	.string "and a field full of flowers…\p"
	.string "An Electric Pokémon that dances\n"
	.string "over flowers, from Alola.\p"
	.string "The sensor works fine. A Pokémon\n"
	.string "made this place its home!\p"
	.string "Go tell Sophocles. He'll be relieved.$"

SE_ZQ_Text_MolayneTellSophocles::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Tell Sophocles what we found.\n"
	.string "The battle part of the trial is his.$"

SE_ZQ_Text_MolayneOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Thanks for helping my cousin.\p"
	.string "His sensors gave me some ideas for\n"
	.string "my own Steel types. Want to see\l"
	.string "them in a battle?$"

SE_ZQ_Text_MolayneGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then let's run the test!$"

SE_ZQ_Text_MolayneDefeat::
	.string "The data doesn't lie. You're strong.$"

SE_ZQ_Text_MolayneAfter::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Molayne:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Come back for another test\n"
	.string "whenever you like.$"

SE_ZQ_Text_IlimaIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Ilima, the Trial\n"
	.string "Captain of Five Island.\p"
	.string "My trial is a field study: A good\n"
	.string "Trainer knows the Pokémon around\l"
	.string "them.\p"
	.string "Will you take it on?$"

SE_ZQ_Text_IlimaTask::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Splendid! An Alolan Pokémon\n"
	.string "has settled in the meadow east of\l"
	.string "town. Which one is it?\p"
	.string "The lady who looks after the meadow\n"
	.string "lives in the west of town, near the\l"
	.string "fisherman. Ask her!$"

SE_ZQ_Text_IlimaWaiting::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The lady who looks after the\n"
	.string "meadow is in the west of town.\l"
	.string "Ask her about the meadow!$"

SE_ZQ_Text_IlimaQuestion::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You talked to her? Then tell\n"
	.string "me: Which Pokémon settled in the\l"
	.string "meadow?$"

SE_ZQ_Text_MonStufful::
	.string "Stufful$"
SE_ZQ_Text_MonRockruff::
	.string "Rockruff$"
SE_ZQ_Text_MonYungoos::
	.string "Yungoos$"

SE_ZQ_Text_IlimaRight::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Exactly! Rockruff, the puppy\n"
	.string "with a rock collar.\p"
	.string "Now let's see if you battle as well\n"
	.string "as you observe!$"

SE_ZQ_Text_IlimaDefeat::
	.string "Splendid! You truly are strong.$"

SE_ZQ_Text_IlimaCleared::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared my trial! I found\n"
	.string "this crystal in Lost Cave.\l"
	.string "It's yours!$"

SE_ZQ_Text_IlimaDone::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm writing down all I learn\n"
	.string "about this island. Splendid place!$"

SE_ZQ_Text_NeighborClue::
	.string "The meadow? I walk there every day.\p"
	.string "Some years ago, puppies with a rock\n"
	.string "collar came from the harbor.\p"
	.string "Now there's a whole pack! At dusk,\n"
	.string "they all howl at the sky.$"

SE_ZQ_Text_NeighborUsual::
	.string "I look after the meadow east of\n"
	.string "town. The Pokémon there are like\l"
	.string "family to me.$"

SE_ZQ_Text_KiaweIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola. I'm Kiawe, a Trial\n"
	.string "Captain, and a fire dancer.\p"
	.string "The climb up here was part of the\n"
	.string "trial. Now comes the trial of flames!\p"
	.string "Will you take it on?$"

SE_ZQ_Text_KiaweDemo1::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Three fire vents smolder on this\n"
	.string "summit. Watch the order, closely!\p"
	.string "First, the vent by the rocks on\n"
	.string "the left…$"

SE_ZQ_Text_KiaweDemo2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then, the one on the right…$"

SE_ZQ_Text_KiaweDemo3::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And last, the one in the middle!$"

SE_ZQ_Text_KiaweDemo4::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Left, right, middle. Light them\n"
	.string "in that order, and the fire of the\l"
	.string "mountain will answer you.$"

SE_ZQ_Text_KiaweAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Shall I show you the order of\n"
	.string "the vents again?$"

SE_ZQ_Text_KiaweGoOn::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Light the three vents in the\n"
	.string "right order. I'm watching!$"

SE_ZQ_Text_KiaweOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The whole summit is burning!\n"
	.string "You've got the rhythm of fire.\p"
	.string "Will you battle me now?$"

SE_ZQ_Text_KiaweRight::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then face the fire of my\n"
	.string "own Pokémon!$"

SE_ZQ_Text_KiaweDefeat::
	.string "My flames… burned out.$"

SE_ZQ_Text_KiaweCleared::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared my trial! This was\n"
	.string "on the way up the mountain.$"

SE_ZQ_Text_KiaweFoundOnTheWay::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You already cleared my trial,\n"
	.string "right?\p"
	.string "I found this on the way up the\n"
	.string "mountain. Take it!$"

SE_ZQ_Text_KiaweDone::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} From up here, you can see all\n"
	.string "of One Island. The fire of this\l"
	.string "mountain keeps it warm.$"

SE_ZQ_Text_VentUsual::
	.string "Hot air rises from a crack in\n"
	.string "the rock.$"

SE_ZQ_Text_VentLit::
	.string "Flames shoot up from the vent!$"

SE_ZQ_Text_VentAllLit::
	.string "Flames shoot up from the vent!\p"
	.string "The three vents burn together.\n"
	.string "Kiawe is waiting for you!$"

SE_ZQ_Text_VentWrong::
	.string "The flames sputter and die out…\p"
	.string "That wasn't the right order. Start\n"
	.string "again from the first vent!$"

SE_ZQ_Text_VentBurning::
	.string "The vent is burning brightly.$"

SE_ZQ_Text_KahiliHello::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Kahili:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola. I'm Kahili, of Alola's\n"
	.string "Elite Four.\p"
	.string "I flew from island to island with\n"
	.string "my bird Pokémon to get here.\p"
	.string "The Pikipek here nest on the bridge\n"
	.string "pillars. Back home, they use trees.\p"
	.string "Birds always find a way to make a\n"
	.string "new place their own.$"

SE_ZQ_Text_KahiliOffer::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Kahili:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Burnet told me about your\n"
	.string "report. Would you battle me?$"

SE_ZQ_Text_KahiliGo::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Kahili:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then let the wind decide!$"

SE_ZQ_Text_KahiliDefeat::
	.string "A clean shot. Well played.$"

SE_ZQ_Text_KahiliAfter::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Kahili:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll stay here a while longer.\n"
	.string "Battle me again anytime.$"

SE_ZQ_Text_KahiliLater::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Kahili:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Another time, then.$"

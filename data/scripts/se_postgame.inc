@ Pokémon Super Emerald: postgame scripts (Kanto and Hoenn) carried over from Super Fire Red.
@ Kanto ones are reworked in the Kanto blocks; Hoenn ones are unlocked by FLAG_SYS_GAME_CLEAR.

SE_EventScript_VermilionToOlivine::
	msgbox SFR_Text_VermilionSailorAllAboard, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	fadescreenspeed FADE_TO_BLACK, 12
	delay 60
	setvar VAR_SE_CRUISE_DEST, 1
	goto SE_EventScript_BoardAqua
	waitstate
	release
	end

SE_EventScript_VermilionToSlateport::
	msgbox SFR_Text_VermilionSailorAllAboard, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	fadescreenspeed FADE_TO_BLACK, 12
	delay 60
	setvar VAR_SE_CRUISE_DEST, 2
	goto SE_EventScript_BoardTidal
	waitstate
	release
	end

SE_Text_VermilionSailorWhere:
	.string "Where would you like to sail?$"

SFR_EventScript_VermilionHoennSailorDeclined::
	msgbox SFR_Text_VermilionSailorComeBackAnytime, MSGBOX_DEFAULT
	release
	end

SFR_Text_VermilionSailorBoardToSlateport:
	.string "The S.S. Tidal is bound for\n"
	.string "Slateport City in Hoenn.\p"
	.string "Would you like to board?$"

SFR_Text_VermilionSailorAllAboard:
	.string "All aboard!$"

SFR_Text_VermilionSailorComeBackAnytime:
	.string "Come back whenever you're ready\n"
	.string "to set sail.$"

@ Super Emerald: Kanto is reached from Johto now; Lilycove has no ferry to Kanto.
SE_EventScript_LilycoveOfferKanto::
	return

@ ---------------------------------------------------------------------------
@ Kanto Gym Leader rematches
SFR_EventScript_BrockRematch::
	lock
	faceplayer
	msgbox SFR_Text_BrockRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_BROCK_REMATCH
	trainerbattle_no_intro TRAINER_SFR_BROCK_REMATCH, SFR_Text_BrockRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_BROCK_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_BrockRematch:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Brock:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! I heard about your\n"
	.string "win at the Pokémon League!\p"
	.string "My rock-hard Pokémon have trained\n"
	.string "harder than ever.\p"
	.string "Want to test them?$"

SFR_Text_BrockRematchDefeat:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Brock:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My defense crumbled…\n"
	.string "You're as solid as ever!$"

SFR_EventScript_MistyRematch::
	lock
	faceplayer
	msgbox SFR_Text_MistyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_MISTY_REMATCH
	trainerbattle_no_intro TRAINER_SFR_MISTY_REMATCH, SFR_Text_MistyRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_MISTY_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_MistyRematch:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Misty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, it's you! I heard you\n"
	.string "defeated Lance!\p"
	.string "I've been training WATER Pokémon\n"
	.string "from all over the world.\p"
	.string "Care for a splash?$"

SFR_Text_MistyRematchDefeat:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Misty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're still way too strong!$"

SFR_EventScript_LtSurgeRematch::
	lock
	faceplayer
	msgbox SFR_Text_LtSurgeRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_LT_SURGE_REMATCH
	trainerbattle_no_intro TRAINER_SFR_LT_SURGE_REMATCH, SFR_Text_LtSurgeRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_LT_SURGE_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_LtSurgeRematch:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Lt. Surge:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, champion! Ready\n"
	.string "for another battle?\p"
	.string "My ELECTRIC troops are charged up\n"
	.string "like never before! Wanna rumble?$"

SFR_Text_LtSurgeRematchDefeat:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Lt. Surge:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Whoa! You zapped us good!$"

SFR_EventScript_ErikaRematch::
	lock
	faceplayer
	msgbox SFR_Text_ErikaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_ERIKA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_ERIKA_REMATCH, SFR_Text_ErikaRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_ERIKA_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_ErikaRematch:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Erika:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, welcome back…\p"
	.string "My garden has grown with flowers\n"
	.string "from many lands.\p"
	.string "Would you care for a battle?$"

SFR_Text_ErikaRematchDefeat:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Erika:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh my… Splendid, as always.$"

SFR_EventScript_KogaRematch::
	lock
	faceplayer
	msgbox SFR_Text_KogaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_KOGA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_KOGA_REMATCH, SFR_Text_KogaRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_KOGA_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_KogaRematch:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Janine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fufufu… The champion has\n"
	.string "come back!\p"
	.string "My father trained me even harder\n"
	.string "after our last battle.\p"
	.string "Will you face my new techniques?$"

SFR_Text_KogaRematchDefeat:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Janine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hmph… I still have a long\n"
	.string "way to go!$"

SFR_EventScript_SabrinaRematch::
	lock
	faceplayer
	msgbox SFR_Text_SabrinaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_SABRINA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_SABRINA_REMATCH, SFR_Text_SabrinaRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_SABRINA_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_SabrinaRematch:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Sabrina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I foresaw your return.\p"
	.string "My psychic powers have grown\n"
	.string "stronger still.\p"
	.string "Shall we battle?$"

SFR_Text_SabrinaRematchDefeat:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Sabrina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Even my visions could not\n"
	.string "foresee this outcome…$"

SFR_EventScript_BlaineRematch::
	lock
	faceplayer
	msgbox SFR_Text_BlaineRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_BLAINE_REMATCH
	trainerbattle_no_intro TRAINER_SFR_BLAINE_REMATCH, SFR_Text_BlaineRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SFR_BLAINE_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SFR_Text_BlaineRematch:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blaine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hah! The champion is back!\p"
	.string "My fiery Pokémon burn hotter than\n"
	.string "any volcano! Ready to get scorched?$"

SFR_Text_BlaineRematchDefeat:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blaine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I've burned out!\n"
	.string "You're a true flame, kid!$"

SFR_EventScript_BlueRematch::
	lock
	faceplayer
	msgbox SE_Text_BlueRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_BLUE_REMATCH
	trainerbattle_no_intro TRAINER_SE_BLUE_REMATCH, SE_Text_BlueRematchDefeat
	buffertrainername STR_VAR_3, TRAINER_SE_BLUE_REMATCH
	msgbox SFR_Text_KantoRematchAfter, MSGBOX_DEFAULT
	release
	end

SE_Text_BlueRematch:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you beat Lance again…\p"
	.string "Heh. I knew you had it in you.\p"
	.string "But I've been training too.\n"
	.string "Let's see who's stronger now!$"

SE_Text_BlueRematchDefeat:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Tch. Still can't beat you.\n"
	.string "Next time, for sure!$"

SFR_EventScript_KantoRematchDecline::
	msgbox SFR_Text_KantoRematchDecline, MSGBOX_DEFAULT
	release
	end

SFR_Text_KantoRematchDecline:
	.string "Come back whenever you're ready.$"

SFR_Text_KantoRematchAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}{STR_VAR_3}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was a great battle!\n"
	.string "Come challenge me again anytime.$"

@ ---------------------------------------------------------------------------
@ Prof. Oak after the Kanto League rematch: a Sinnoh starter, then the Shiny Charm
@ ---------------------------------------------------------------------------
@ Oak: Sinnoh starter and Shiny Charm
SFR_EventScript_OakAfterHoenn::
	goto_if_unset FLAG_SFR_RECEIVED_SINNOH_STARTER, SFR_EventScript_OakSinnohStarter
	goto_if_set FLAG_SFR_RECEIVED_SHINY_CHARM, SFR_EventScript_OakAfterHoennDone
	call_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SFR_EventScript_OakShinyCharmThree
	call_if_set FLAG_SE_SINNOH_LEAGUE_CLEARED, SFR_EventScript_OakShinyCharmFour
	giveitem ITEM_SHINY_CHARM
	goto_if_eq VAR_RESULT, FALSE, SFR_EventScript_OakAfterHoennDone
	setflag FLAG_SFR_RECEIVED_SHINY_CHARM
	msgbox SFR_Text_OakExplainShinyCharm, MSGBOX_DEFAULT
SFR_EventScript_OakAfterHoennDone::
	return

@ Super Emerald: SINNOH can be won before or after the KANTO rematch
SFR_EventScript_OakShinyCharmThree::
	msgbox SFR_Text_OakShinyCharm, MSGBOX_DEFAULT
	return
SFR_EventScript_OakShinyCharmFour::
	msgbox SFR_Text_OakShinyCharmFour, MSGBOX_DEFAULT
	return

SFR_EventScript_OakSinnohStarter::
	call_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SFR_EventScript_OakSinnohIntroThree
	call_if_set FLAG_SE_SINNOH_LEAGUE_CLEARED, SFR_EventScript_OakSinnohIntroFour
	goto SFR_EventScript_OakSinnohStarterChoose
SFR_EventScript_OakSinnohIntroThree::
	msgbox SFR_Text_OakSinnohStarterIntro, MSGBOX_DEFAULT
	return
SFR_EventScript_OakSinnohIntroFour::
	msgbox SFR_Text_OakSinnohStarterIntroFour, MSGBOX_DEFAULT
	return
SFR_EventScript_OakSinnohStarterChoose::
	message SFR_Text_OakWhichSinnohStarter
	waitmessage
	dynmultipush SFR_Text_Turtwig, 0
	dynmultipush SFR_Text_Chimchar, 1
	dynmultipush SFR_Text_Piplup, 2
	dynmultistack 20, 4, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SFR_EventScript_OakTurtwig
	case 1, SFR_EventScript_OakChimchar
	setvar VAR_0x8004, SPECIES_PIPLUP
	goto SFR_EventScript_OakConfirmSinnohStarter
	end

SFR_EventScript_OakTurtwig::
	setvar VAR_0x8004, SPECIES_TURTWIG
	goto SFR_EventScript_OakConfirmSinnohStarter
	end

SFR_EventScript_OakChimchar::
	setvar VAR_0x8004, SPECIES_CHIMCHAR
	goto SFR_EventScript_OakConfirmSinnohStarter
	end

SFR_EventScript_OakConfirmSinnohStarter::
	bufferspeciesname STR_VAR_1, VAR_0x8004
	showmonpic VAR_0x8004, 10, 3
	msgbox SFR_Text_OakSoYouWant, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_OakSinnohStarterChoose
	givemon VAR_0x8004, 45, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SFR_EventScript_OakSinnohStarterParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SFR_EventScript_OakSinnohStarterPC
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	release
	end

SFR_EventScript_OakSinnohStarterParty::
	call SFR_EventScript_OakReceivedSinnohStarter
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_OakSinnohStarterEnd
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto SFR_EventScript_OakSinnohStarterEnd
	end

SFR_EventScript_OakSinnohStarterPC::
	call SFR_EventScript_OakReceivedSinnohStarter
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_OakSinnohStarterSent
	call Common_EventScript_NameReceivedBoxMon
SFR_EventScript_OakSinnohStarterSent::
	call Common_EventScript_TransferredToPC
	goto SFR_EventScript_OakSinnohStarterEnd
	end

SFR_EventScript_OakReceivedSinnohStarter::
	setflag FLAG_SFR_RECEIVED_SINNOH_STARTER
	playfanfare MUS_OBTAIN_ITEM
	message SFR_Text_ReceivedSinnohStarter
	waitmessage
	waitfanfare
	return

SFR_EventScript_OakSinnohStarterEnd::
	msgbox SFR_Text_OakAfterSinnohStarter, MSGBOX_DEFAULT
	call SFR_EventScript_OakAfterHoenn
	release
	end

SFR_Text_Turtwig:
	.string "Turtwig$"
SFR_Text_Chimchar:
	.string "Chimchar$"
SFR_Text_Piplup:
	.string "Piplup$"

SFR_Text_OakSinnohStarterIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You earned all\n"
	.string "sixteen badges of Johto and Kanto\l"
	.string "and beat the LEAGUE again!\p"
	.string "You've come a long way since\n"
	.string "Hoenn. Three regions conquered!\l"
	.string "Remarkable!\p"
	.string "To celebrate, I have a gift for you.\p"
	.string "A friend of mine, Prof. Rowan, sent\n"
	.string "me three Pokémon from Sinnoh.\p"
	.string "Like the others, they hold an\n"
	.string "EVERSTONE.$"

SFR_Text_OakSinnohStarterIntroFour:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You earned all\n"
	.string "sixteen badges of Johto and Kanto\l"
	.string "and beat the LEAGUE again!\p"
	.string "Hoenn, Johto, Kanto and Sinnoh…\n"
	.string "Four regions conquered! Remarkable!\p"
	.string "To celebrate, I have a gift for you.\p"
	.string "Prof. Rowan, whom you've met in\n"
	.string "Sinnoh, sent me three Pokémon.\p"
	.string "Like the others, they hold an\n"
	.string "EVERSTONE.$"

SFR_Text_OakWhichSinnohStarter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Which one will you choose?$"

SFR_Text_OakSoYouWant:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So, you want {STR_VAR_1}?$"

SFR_Text_ReceivedSinnohStarter:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from Prof. Oak!$"

SFR_Text_OakAfterSinnohStarter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There are so many Pokémon out\n"
	.string "there, from every corner of the world.\p"
	.string "Oh, and there's one more thing\n"
	.string "I'd like you to have.$"

SFR_Text_OakShinyCharmFour:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A trainer who has conquered\n"
	.string "four regions deserves something\l"
	.string "special.\p"
	.string "Please, take this!$"

SFR_Text_OakShinyCharm:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A trainer who has conquered\n"
	.string "three regions deserves something\l"
	.string "special.\p"
	.string "Please, take this!$"

SFR_Text_OakExplainShinyCharm:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That's the SHINY CHARM.\p"
	.string "It makes rare, differently colored\n"
	.string "Pokémon appear more often.$"

@ ---------------------------------------------------------------------------
@ New Regis: Regieleki (Ancient Tomb) and Regidrago (Desert Ruins) appear once the three
@ classic Regis are done; Regigigas (Island Cave) once all five are done.
@ ---------------------------------------------------------------------------
@ Regidrago, Regigigas and Regieleki
SFR_EventScript_CheckClassicRegis::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_DEFEATED_REGIROCK, SFR_EventScript_CheckRegisDone
	goto_if_unset FLAG_DEFEATED_REGICE, SFR_EventScript_CheckRegisDone
	goto_if_unset FLAG_DEFEATED_REGISTEEL, SFR_EventScript_CheckRegisDone
	setvar VAR_RESULT, TRUE
SFR_EventScript_CheckRegisDone::
	return

SFR_EventScript_CheckAllFiveRegis::
	call SFR_EventScript_CheckClassicRegis
	goto_if_eq VAR_RESULT, FALSE, SFR_EventScript_CheckRegisDone
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_SFR_DEFEATED_REGIELEKI, SFR_EventScript_CheckRegisDone
	goto_if_unset FLAG_SFR_DEFEATED_REGIDRAGO, SFR_EventScript_CheckRegisDone
	setvar VAR_RESULT, TRUE
	return

SFR_EventScript_SetupRegieleki::
	setflag FLAG_SFR_HIDE_REGIELEKI
	goto_if_set FLAG_SFR_DEFEATED_REGIELEKI, SFR_EventScript_CheckRegisDone
	call SFR_EventScript_CheckClassicRegis
	goto_if_eq VAR_RESULT, FALSE, SFR_EventScript_CheckRegisDone
	clearflag FLAG_SFR_HIDE_REGIELEKI
	return

SFR_EventScript_Regieleki::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIELEKI, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SFR_EventScript_RegielekiRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SFR_EventScript_RegielekiRan
	setflag FLAG_SFR_DEFEATED_REGIELEKI
	setflag FLAG_SFR_HIDE_REGIELEKI
	goto Common_EventScript_RemoveStaticPokemon
	end

SFR_EventScript_RegielekiRan::
	setvar VAR_0x8004, SPECIES_REGIELEKI
	goto Common_EventScript_LegendaryFlewAway
	end

SFR_EventScript_SetupRegidrago::
	setflag FLAG_SFR_HIDE_REGIDRAGO
	goto_if_set FLAG_SFR_DEFEATED_REGIDRAGO, SFR_EventScript_CheckRegisDone
	call SFR_EventScript_CheckClassicRegis
	goto_if_eq VAR_RESULT, FALSE, SFR_EventScript_CheckRegisDone
	clearflag FLAG_SFR_HIDE_REGIDRAGO
	return

SFR_EventScript_Regidrago::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIDRAGO, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SFR_EventScript_RegidragoRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SFR_EventScript_RegidragoRan
	setflag FLAG_SFR_DEFEATED_REGIDRAGO
	setflag FLAG_SFR_HIDE_REGIDRAGO
	goto Common_EventScript_RemoveStaticPokemon
	end

SFR_EventScript_RegidragoRan::
	setvar VAR_0x8004, SPECIES_REGIDRAGO
	goto Common_EventScript_LegendaryFlewAway
	end

SFR_EventScript_SetupRegigigas::
	setflag FLAG_SFR_HIDE_REGIGIGAS
	goto_if_set FLAG_SFR_DEFEATED_REGIGIGAS, SFR_EventScript_CheckRegisDone
	call SFR_EventScript_CheckAllFiveRegis
	goto_if_eq VAR_RESULT, FALSE, SFR_EventScript_CheckRegisDone
	clearflag FLAG_SFR_HIDE_REGIGIGAS
	return

SFR_EventScript_Regigigas::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIGIGAS, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SFR_EventScript_RegigigasRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SFR_EventScript_RegigigasRan
	setflag FLAG_SFR_DEFEATED_REGIGIGAS
	setflag FLAG_SFR_HIDE_REGIGIGAS
	goto Common_EventScript_RemoveStaticPokemon
	end

SFR_EventScript_RegigigasRan::
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	goto Common_EventScript_LegendaryFlewAway
	end



@ ---------------------------------------------------------------------------
@ Event tickets after becoming Champion
SE_EventScript_RivalEonTicket::
	checkitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RivalUnlockEonTicket
	msgbox SE_Text_RivalEonTicket, MSGBOX_DEFAULT
	giveitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox SE_Text_TicketUseAtLilycove, MSGBOX_DEFAULT
SE_EventScript_RivalUnlockEonTicket:
	setflag FLAG_SFR_RECEIVED_EON_TICKET
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	return

SE_EventScript_BrineyOldSeaMap::
	checkitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_BrineyUnlockFarawayIsland
	msgbox SE_Text_BrineyOldSeaMap, MSGBOX_DEFAULT
	giveitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox SE_Text_TicketUseAtLilycove, MSGBOX_DEFAULT

SE_EventScript_BrineyUnlockFarawayIsland:
	setflag FLAG_SFR_RECEIVED_OLD_SEA_MAP
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	return

SE_EventScript_CozmoAuroraTicket::
	checkitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_CozmoUnlockBirthIsland
	msgbox SE_Text_CozmoAuroraTicket, MSGBOX_DEFAULT
	giveitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox SE_Text_TicketUseAtLilycove, MSGBOX_DEFAULT
	call SE_EventScript_CozmoRecordAuroraTicket
	release
	end

SE_EventScript_CozmoUnlockBirthIsland:
	call SE_EventScript_CozmoRecordAuroraTicket
	goto SE_EventScript_CozmoAfterTicket

SE_EventScript_CozmoRecordAuroraTicket:
	setflag FLAG_SFR_RECEIVED_AURORA_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	return

@ Talking to COZMO again once the player has the AURORA TICKET (also from older saves)
SE_EventScript_CozmoAfterTicket::
	goto_if_unset FLAG_RECEIVED_TM_RETURN, Common_EventScript_NopReturn @ the METEORITE is still to be handed over
	goto_if_set FLAG_BATTLED_DEOXYS, SE_EventScript_CozmoMetVisitor
	goto_if_set FLAG_DEFEATED_DEOXYS, SE_EventScript_CozmoMetVisitor
	msgbox SE_Text_CozmoBirthIslandNotYet, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CozmoMetVisitor::
	msgbox SE_Text_CozmoBirthIslandMet, MSGBOX_DEFAULT
	release
	end

SE_Text_CozmoBirthIslandNotYet:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Cozmo:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Have you been to\n"
	.string "Birth Island yet?\p"
	.string "Show your AURORA TICKET at the\n"
	.string "harbor in Lilycove City.\p"
	.string "If something moves on the island,\n"
	.string "stop and see where it goes.$"

SE_Text_CozmoBirthIslandMet:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Cozmo:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You met the visitor on\n"
	.string "Birth Island? So it was a Pokémon!\p"
	.string "Those traces in the METEORITE…\n"
	.string "Could they have come from it?\p"
	.string "Thank you, {PLAYER}! That gives me\n"
	.string "something new to look for.$"

SE_EventScript_WallyMysticTicket::
	checkitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_WallyUnlockMysticTicket
	msgbox SE_Text_WallyMysticTicket, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox SE_Text_TicketUseAtLilycove, MSGBOX_DEFAULT
SE_EventScript_WallyUnlockMysticTicket:
	setflag FLAG_SFR_RECEIVED_MYSTIC_TICKET
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	return

SE_Text_RivalEonTicket:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{RIVAL}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}{KUN}! Congratulations,\n"
	.string "champion!\p"
	.string "Dad got this from a friend, but I\n"
	.string "think you should have it.\p"
	.string "It's an EON TICKET. It takes you to\n"
	.string "an island in the south where a rare\l"
	.string "Pokémon is said to live.$"

SE_Text_BrineyOldSeaMap:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mr. Briney:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ahoy, champion!\p"
	.string "While tidying up, I found this old\n"
	.string "map. It shows an island I've never\l"
	.string "sailed to.\p"
	.string "Mind you, that coast doesn't show\n"
	.string "itself easily. Keep sailing past\l"
	.string "where the chart goes blank, and the\l"
	.string "island will find you.\p"
	.string "An adventurer like you should have\n"
	.string "it!$"

SE_Text_CozmoAuroraTicket:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Cozmo:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, the new champion!\p"
	.string "I've traced other meteorite falls.\n"
	.string "One of the stones landed far out\l"
	.string "at sea, on Birth Island.\p"
	.string "Something's been seen moving there.\n"
	.string "Could you go take a look? I've got\l"
	.string "a ticket for you.\p"
	.string "If something moves, watch where it\n"
	.string "goes before you take another step.$"

SE_Text_WallyMysticTicket:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You're the champion\n"
	.string "now. That's amazing!\p"
	.string "My uncle got this ticket, but I'm\n"
	.string "not strong enough to use it yet.\p"
	.string "A sailor told him the cave inside\n"
	.string "splits in two. One path climbs to\l"
	.string "the summit, the other sinks deep\l"
	.string "below, and something waits at both.\p"
	.string "I want you to have it!$"

SE_Text_TicketUseAtLilycove:
	.string "Show it at Lilycove City's harbor\n"
	.string "to set sail.$"

@ ---------------------------------------------------------------------------
@ Kanto, the first time the player sails there: the FireRed story is over
@ (no Team Rocket, Silph Co. and Pokémon Tower back to normal, Saffron open,
@ Snorlax gone), like Kanto in HeartGold / SoulSilver with Cinnabar rebuilt.
SE_EventScript_InitKantoPostgame::
	goto_if_set FLAG_SE_KANTO_INITIALIZED, Common_EventScript_NopReturn
	setflag FLAG_SE_KANTO_INITIALIZED
	setvar VAR_SE_KANTO_ARRIVAL, 1
	call SE_EventScript_KantoWorldState
	return

@ Kanto and the Sevii Islands after their stories. Safe to run again: src/script.c runs it on
@ entering Kanto when VAR_SE_KANTO_STATE_VERSION is older than SE_KANTO_STATE_VERSION, so saves
@ made with an older version of this list catch up.
SE_EventScript_KantoWorldState::
	@ FireRed story and link-only people that never appear here
	setflag FLAG_HIDE_OAK_IN_CHAMP_ROOM
	setflag FLAG_HIDE_POKEDEX
	setflag FLAG_HIDE_MG_DELIVERYMEN
	setflag FLAG_HIDE_VERMILION_CITY_OAKS_AIDE
	setflag FLAG_HIDE_FOUR_ISLAND_RIVAL
	setflag FLAG_HIDE_CINNABAR_BILL
	setflag FLAG_HIDE_CINNABAR_POKECENTER_BILL
	@ Bill waits at his sea cottage with the ticket to the Sevii Islands
	setflag FLAG_HELPED_BILL_IN_SEA_COTTAGE
	setflag FLAG_HIDE_BILL_CLEFAIRY
	clearflag FLAG_HIDE_BILL_HUMAN_SEA_COTTAGE
	setflag FLAG_HIDE_FAME_CHECKER_ERIKA_JOURNALS
	setflag FLAG_HIDE_FAME_CHECKER_KOGA_JOURNAL
	setflag FLAG_HIDE_FAME_CHECKER_LT_SURGE_JOURNAL
	setflag FLAG_HIDE_SAFFRON_CITY_POKECENTER_SABRINA_JOURNALS
	setflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	setflag FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY
	@ Pallet Town, Oak's lab, Viridian, Route 22
	setflag FLAG_PALLET_LADY_NOT_BLOCKING_SIGN
	setflag FLAG_VISITED_OAKS_LAB
	setflag FLAG_BEAT_RIVAL_IN_OAKS_LAB
	setflag FLAG_HIDE_RIVAL_IN_LAB
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
	setflag FLAG_HIDE_BULBASAUR_BALL
	setflag FLAG_HIDE_SQUIRTLE_BALL
	setflag FLAG_HIDE_CHARMANDER_BALL
	setflag FLAG_GOT_POKEBALLS_FROM_OAK_AFTER_22_RIVAL
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 3
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 9
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 2
	setvar VAR_MAP_SCENE_ROUTE22, 4
	setflag FLAG_HIDE_ROUTE_22_RIVAL
	@ Pewter, Cerulean, Route 24
	setvar VAR_MAP_SCENE_PEWTER_CITY, 2
	setvar VAR_MAP_SCENE_CERULEAN_CITY_RIVAL, 1
	setvar VAR_MAP_SCENE_CERULEAN_CITY_ROCKET, 1
	setvar VAR_MAP_SCENE_ROUTE24, 1
	setflag FLAG_HIDE_CERULEAN_RIVAL
	setflag FLAG_HIDE_CERULEAN_ROCKET
	setflag FLAG_HIDE_NUGGET_BRIDGE_ROCKET
	@ Vermilion: the S.S. Anne has left
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	setvar VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR, 1
	setflag FLAG_HIDE_SS_ANNE
	setflag FLAG_HIDE_SS_ANNE_RIVAL
	@ Lavender: Pokémon Tower is calm, Mr. Fuji is home
	setvar VAR_MAP_SCENE_POKEMON_TOWER_2F, 1
	setvar VAR_MAP_SCENE_POKEMON_TOWER_6F, 1
	setflag FLAG_HIDE_TOWER_RIVAL
	setflag FLAG_HIDE_TOWER_ROCKET_1
	setflag FLAG_HIDE_TOWER_ROCKET_2
	setflag FLAG_HIDE_TOWER_ROCKET_3
	setflag FLAG_HIDE_TOWER_FUJI
	clearflag FLAG_HIDE_POKEHOUSE_FUJI
	setflag FLAG_RESCUED_MR_FUJI
	@ Celadon: no Rocket Hideout
	setflag FLAG_HIDE_GAME_CORNER_ROCKET
	setflag FLAG_HIDE_CELADON_ROCKETS
	setflag FLAG_HIDE_HIDEOUT_GIOVANNI
	setflag FLAG_HIDE_SILPH_SCOPE
	@ Saffron: Silph Co. freed, gates open
	setvar VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES, 1
	setvar VAR_MAP_SCENE_SILPH_CO_7F, 1
	setvar VAR_MAP_SCENE_SILPH_CO_11F, 1
	setflag FLAG_HIDE_SILPH_RIVAL
	setflag FLAG_HIDE_SILPH_ROCKETS
	setflag FLAG_HIDE_SAFFRON_ROCKETS
	clearflag FLAG_HIDE_SAFFRON_CIVILIANS
	setflag FLAG_SILPH_2F_DOOR_1
	setflag FLAG_SILPH_2F_DOOR_2
	setflag FLAG_SILPH_3F_DOOR_1
	setflag FLAG_SILPH_3F_DOOR_2
	setflag FLAG_SILPH_4F_DOOR_1
	setflag FLAG_SILPH_4F_DOOR_2
	setflag FLAG_SILPH_5F_DOOR_1
	setflag FLAG_SILPH_5F_DOOR_2
	setflag FLAG_SILPH_5F_DOOR_3
	setflag FLAG_SILPH_6F_DOOR
	setflag FLAG_SILPH_7F_DOOR_1
	setflag FLAG_SILPH_7F_DOOR_2
	setflag FLAG_SILPH_7F_DOOR_3
	setflag FLAG_SILPH_8F_DOOR
	setflag FLAG_SILPH_9F_DOOR_1
	setflag FLAG_SILPH_9F_DOOR_2
	setflag FLAG_SILPH_9F_DOOR_3
	setflag FLAG_SILPH_9F_DOOR_4
	setflag FLAG_SILPH_10F_DOOR
	setflag FLAG_SILPH_11F_DOOR
	@ Snorlax no longer blocks Routes 12 and 16
	setflag FLAG_HIDE_ROUTE_12_SNORLAX
	setflag FLAG_WOKE_UP_ROUTE_12_SNORLAX
	setflag FLAG_HIDE_ROUTE_16_SNORLAX
	@ Cinnabar Gym is open (Blaine's Secret Key not needed)
	setflag FLAG_HIDE_POKEMON_MANSION_B1F_SECRET_KEY
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND, 4
	@ Every other Team Rocket member in Kanto and the Sevii Islands
	setflag FLAG_HIDE_MISC_KANTO_ROCKETS
	setflag FLAG_HIDE_FIVE_ISLAND_ROCKETS
	setflag FLAG_HIDE_MT_EMBER_EXTERIOR_ROCKETS
	setflag FLAG_HIDE_ICEFALL_CAVE_ROCKETS
	@ Sevii Islands: exploration only, the Bill/Celio story is already over
	setflag FLAG_SYS_SEVII_MAP_123
	setflag FLAG_SYS_SEVII_MAP_4567
	setflag FLAG_SEVII_DETOUR_FINISHED
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND_2, 2
	setvar VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 3
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 7
	setflag FLAG_HIDE_CINNABAR_BILL
	setflag FLAG_HIDE_CINNABAR_POKECENTER_BILL
	setflag FLAG_HIDE_ONE_ISLAND_BILL
	setflag FLAG_HIDE_ONE_ISLAND_POKECENTER_BILL
	@ Two and Three Island: Lostelle is home, the bikers are gone
	setvar VAR_MAP_SCENE_TWO_ISLAND_JOYFUL_GAME_CORNER, 4
	setvar VAR_MAP_SCENE_TWO_ISLAND, 4
	setflag FLAG_TWO_ISLAND_SHOP_INTRODUCED @ the shop has been open for years: full stock, no
	setflag FLAG_TWO_ISLAND_SHOP_EXPANDED_1 @ thanks for a LOSTELLE rescue the player never did
	setflag FLAG_TWO_ISLAND_SHOP_EXPANDED_2
	setflag FLAG_RESCUED_LOSTELLE
	setflag FLAG_GOT_MOON_STONE_FROM_JOYFUL_GAME_CORNER
	setflag FLAG_HIDE_LOSTELLE_IN_BERRY_FOREST
	setflag FLAG_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE
	setflag FLAG_HIDE_TWO_ISLAND_GAME_CORNER_BIKER
	clearflag FLAG_HIDE_LOSTELLE_IN_HER_HOME
	setvar VAR_MAP_SCENE_THREE_ISLAND, 4
	setflag FLAG_HIDE_THREE_ISLAND_BIKERS
	setflag FLAG_HIDE_THREE_ISLAND_LONE_BIKER
	setflag FLAG_HIDE_THREE_ISLAND_ANTIBIKERS
	@ Four Island: Lorelei is at home, no rival
	setvar VAR_MAP_SCENE_FOUR_ISLAND, 1
	setvar VAR_MAP_SCENE_ICEFALL_CAVE_BACK, 1
	setflag FLAG_HIDE_FOUR_ISLAND_RIVAL
	setflag FLAG_HIDE_ICEFALL_CAVE_LORELEI
	clearflag FLAG_HIDE_LORELEI_IN_HER_HOUSE
	@ Five Island: the warehouse is empty and open
	setvar VAR_MAP_SCENE_ROCKET_WAREHOUSE, 1
	setflag FLAG_UNLOCKED_ROCKET_WAREHOUSE
	setflag FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE
	@ Mt. Ember and Six Island: no RUBY, no SAPPHIRE, no thief
	setvar VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 2
	setflag FLAG_HIDE_RUBY
	setflag FLAG_HIDE_SAPPHIRE
	setflag FLAG_HIDE_DOTTED_HOLE_SCIENTIST
	setvar VAR_MAP_SCENE_SIX_ISLAND_POKEMON_CENTER_1F, 1
	setflag FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL
	setvar VAR_SE_KANTO_STATE_VERSION, SE_KANTO_STATE_VERSION
	return

@ ---------------------------------------------------------------------------
@ Vermilion City: Prof. Oak meets the player at the dock with a Kanto starter
@ The Oak scene plays when the player steps off the ship. Players who reach Kanto another way
@ (Magnet Train, the Johto routes) find Oak waiting at the dock instead (VAR_SE_KANTO_ARRIVAL 3).
SE_EventScript_VermilionOakArrivalCheck::
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 23, SE_EventScript_VermilionOakWaits
	goto_if_ne VAR_TEMP_3, 32, SE_EventScript_VermilionOakWaits
	goto SE_EventScript_VermilionOakArrival
	end

@ Oak's arrival spot (23,34) is the gangway, only reachable through the pier ticket check, which
@ always turns the player back (Rainbow Pass or not). The waiting Oak stands on the open pier.
SE_EventScript_VermilionOakWaits::
	setvar VAR_SE_KANTO_ARRIVAL, 3
	clearflag FLAG_SE_HIDE_VERMILION_OAK
	setobjectxyperm LOCALID_VERMILION_SE_OAK, 25, 30
	setobjectmovementtype LOCALID_VERMILION_SE_OAK, MOVEMENT_TYPE_FACE_LEFT
	addobject LOCALID_VERMILION_SE_OAK
	end

SE_EventScript_VermilionShowOak::
	clearflag FLAG_SE_HIDE_VERMILION_OAK
	setobjectxyperm LOCALID_VERMILION_SE_OAK, 25, 30
	setobjectmovementtype LOCALID_VERMILION_SE_OAK, MOVEMENT_TYPE_FACE_LEFT
	return

SE_EventScript_VermilionOakTalk::
	lockall
	faceplayer
	goto_if_ne VAR_SE_KANTO_ARRIVAL, 3, SE_EventScript_VermilionOakTalkEnd
	msgbox SE_Text_VermilionOakWelcomeOverland, MSGBOX_DEFAULT
	msgbox SE_Text_VermilionOakWelcome, MSGBOX_DEFAULT
	goto SE_EventScript_VermilionOakChoose
	end

SE_EventScript_VermilionOakTalkEnd::
	releaseall
	end

SE_EventScript_VermilionOakArrival::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	clearflag FLAG_SE_HIDE_VERMILION_OAK
	addobject LOCALID_VERMILION_SE_OAK
	applymovement LOCALID_VERMILION_SE_OAK, SE_Movement_VermilionOakApproach
	waitmovement 0
	msgbox SE_Text_VermilionOakWelcomeShip, MSGBOX_DEFAULT
	msgbox SE_Text_VermilionOakWelcome, MSGBOX_DEFAULT
SE_EventScript_VermilionOakChoose::
	message SE_Text_OakWhichKantoStarter
	waitmessage
	dynmultipush SE_Text_Bulbasaur, 0
	dynmultipush SE_Text_Charmander, 1
	dynmultipush SE_Text_Squirtle, 2
	dynmultistack 20, 4, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SE_EventScript_OakBulbasaur
	case 1, SE_EventScript_OakCharmander
	setvar VAR_0x8004, SPECIES_SQUIRTLE
	goto SE_EventScript_OakConfirmKantoStarter
	end

SE_EventScript_OakBulbasaur::
	setvar VAR_0x8004, SPECIES_BULBASAUR
	goto SE_EventScript_OakConfirmKantoStarter
	end

SE_EventScript_OakCharmander::
	setvar VAR_0x8004, SPECIES_CHARMANDER
	goto SE_EventScript_OakConfirmKantoStarter
	end

SE_EventScript_OakConfirmKantoStarter::
	bufferspeciesname STR_VAR_1, VAR_0x8004
	showmonpic VAR_0x8004, 10, 3
	msgbox SFR_Text_OakSoYouWant, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, SE_EventScript_VermilionOakChoose
	givemon VAR_0x8004, 45, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SE_EventScript_OakKantoStarterParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SE_EventScript_OakKantoStarterPC
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_OakKantoStarterParty::
	call SE_EventScript_OakReceivedKantoStarter
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_OakKantoStarterEnd
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto SE_EventScript_OakKantoStarterEnd
	end

SE_EventScript_OakKantoStarterPC::
	call SE_EventScript_OakReceivedKantoStarter
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_OakKantoStarterSent
	call Common_EventScript_NameReceivedBoxMon
SE_EventScript_OakKantoStarterSent::
	call Common_EventScript_TransferredToPC
	goto SE_EventScript_OakKantoStarterEnd
	end

SE_EventScript_OakReceivedKantoStarter::
	setvar VAR_SE_KANTO_ARRIVAL, 2
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_ReceivedKantoStarter
	waitmessage
	waitfanfare
	return

SE_EventScript_OakKantoStarterEnd::
	checkitem ITEM_RAINBOW_PASS
	call_if_eq VAR_RESULT, FALSE, SE_EventScript_VermilionOakBill
	call_if_eq VAR_RESULT, TRUE, SE_EventScript_VermilionOakBillMet
	msgbox SE_Text_VermilionOakGoodbye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VERMILION_SE_OAK, SE_Movement_VermilionOakLeave
	waitmovement 0
	removeobject LOCALID_VERMILION_SE_OAK
	setflag FLAG_SE_HIDE_VERMILION_OAK
	releaseall
	end

SE_EventScript_VermilionOakBill::
	msgbox SE_Text_VermilionOakBill, MSGBOX_DEFAULT
	return

SE_EventScript_VermilionOakBillMet::
	msgbox SE_Text_VermilionOakBillMet, MSGBOX_DEFAULT
	return

SE_Movement_VermilionOakApproach:
	walk_up
	step_end

SE_Movement_VermilionOakLeave:
	walk_down
	step_end

SE_Text_Bulbasaur:
	.string "Bulbasaur$"
SE_Text_Charmander:
	.string "Charmander$"
SE_Text_Squirtle:
	.string "Squirtle$"

SE_Text_VermilionOakWelcomeShip:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, you must be {PLAYER}!\n"
	.string "Welcome to Kanto!\p"
	.string "How was the crossing from Olivine?\n"
	.string "I hear the sea was kind today.$"

SE_Text_VermilionOakWelcomeOverland:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, you must be {PLAYER}!\n"
	.string "Welcome to Kanto!\p"
	.string "You came overland from Johto, I see.\n"
	.string "I expected you on the ship from\l"
	.string "Olivine, so I waited here.$"

SE_Text_VermilionOakWelcome:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Prof. Oak. Birch told me\n"
	.string "all about the champion of Hoenn, who\l"
	.string "conquered Johto as well!\p"
	.string "Kanto has eight gyms of its own.\n"
	.string "Win all eight badges and the\l"
	.string "Pokémon League will welcome you\l"
	.string "back for a tougher challenge.\p"
	.string "To start you off, I'd like you\n"
	.string "to have one of these Pokémon.\p"
	.string "They're well trained, and each\n"
	.string "one holds an EVERSTONE.$"

SE_Text_OakWhichKantoStarter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Which one will you choose?$"

SE_Text_ReceivedKantoStarter:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from Prof. Oak!$"

SE_Text_VermilionOakBill:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, and my friend Bill asked\n"
	.string "about you.\p"
	.string "He's staying at his SEA COTTAGE on\n"
	.string "Cerulean Cape, north of Cerulean.\p"
	.string "He goes to the Sevii Islands all the\n"
	.string "time. Why don't you pay him a visit?$"

SE_Text_VermilionOakBillMet:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, and Bill tells me you've\n"
	.string "already visited his SEA COTTAGE.\p"
	.string "With his RAINBOW PASS, the ferry\n"
	.string "here can take you to the Sevii\l"
	.string "Islands whenever you like.$"

SE_Text_VermilionOakGoodbye:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My lab is in Pallet Town.\n"
	.string "Come and visit me anytime!\p"
	.string "And if you beat the LEAGUE again\n"
	.string "with all eight Kanto badges, I'll\l"
	.string "have something special for you.$"

@ ---------------------------------------------------------------------------
@ Bill's Sea Cottage on Cerulean Cape: the Rainbow Pass to the Sevii Islands
SE_EventScript_SeaCottageBill::
	lock
	faceplayer
	checkitem ITEM_RAINBOW_PASS
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_SeaCottageBillAfter
	msgbox SE_Text_SeaCottageBillPass, MSGBOX_DEFAULT
	giveitem ITEM_RAINBOW_PASS
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_SeaCottageBillBagFull
	msgbox SE_Text_SeaCottageBillAfterPass, MSGBOX_DEFAULT
	release
	end

SE_EventScript_SeaCottageBillBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

SE_EventScript_SeaCottageBillAfter::
	msgbox SE_Text_SeaCottageBillAfterPass, MSGBOX_DEFAULT
	release
	end

SE_Text_SeaCottageBillPass:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Bill:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hiya! You must be {PLAYER}!\n"
	.string "Prof. Oak told me all about you.\p"
	.string "I just got back from the Sevii\n"
	.string "Islands. My friend Celio lives on\l"
	.string "One Island.\p"
	.string "You should see them for yourself!\n"
	.string "Here, take this.$"

SE_Text_SeaCottageBillAfterPass:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Bill:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That RAINBOW PASS works on\n"
	.string "the Seagallop ferries.\p"
	.string "Show it to the crew at Vermilion's\n"
	.string "port and they'll take you to every\l"
	.string "one of the Sevii Islands!$"

@ ---------------------------------------------------------------------------
@ Saffron City Dojo: four Gym Leaders of Kanto and Johto come to train each day
@ (after the Kanto League rematch). Each one can be battled once a day, with the rematch team.
SE_SaffronDojo_OnLoad::
	special SE_DojoSelectLeaders
	end

SE_EventScript_DojoSlot0::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_4
	goto SE_EventScript_DojoLeader

SE_EventScript_DojoSlot1::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_5
	goto SE_EventScript_DojoLeader

SE_EventScript_DojoSlot2::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_6
	goto SE_EventScript_DojoLeader

SE_EventScript_DojoSlot3::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_7
	goto SE_EventScript_DojoLeader

SE_EventScript_DojoLeader::
	goto_if_ne VAR_TEMP_8, VAR_DAYS, SE_EventScript_DojoChangeover
	switch VAR_0x8008
	case 0, SE_EventScript_DojoBrock
	case 1, SE_EventScript_DojoMisty
	case 2, SE_EventScript_DojoLtSurge
	case 3, SE_EventScript_DojoErika
	case 4, SE_EventScript_DojoKoga
	case 5, SE_EventScript_DojoSabrina
	case 6, SE_EventScript_DojoBlaine
	case 7, SE_EventScript_DojoBlue
	case 8, SE_EventScript_DojoFalkner
	case 9, SE_EventScript_DojoBugsy
	case 10, SE_EventScript_DojoWhitney
	case 11, SE_EventScript_DojoMorty
	case 12, SE_EventScript_DojoChuck
	case 13, SE_EventScript_DojoJasmine
	case 14, SE_EventScript_DojoPryce
	case 15, SE_EventScript_DojoClair
	release
	end

SE_EventScript_DojoChangeover::
	msgbox SE_Text_DojoChangeover, MSGBOX_DEFAULT
	release
	end

SE_Text_DojoChangeover::
	.string "My training for the day is done.\n"
	.string "Step outside and come back to meet\l"
	.string "today's group.$"

SE_EventScript_DojoBrock::
	goto_if_set FLAG_DAILY_SE_DOJO_BROCK, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_BrockRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_BROCK_REMATCH
	trainerbattle_no_intro TRAINER_SFR_BROCK_REMATCH, SFR_Text_BrockRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_BROCK
	buffertrainername STR_VAR_3, TRAINER_SFR_BROCK_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoMisty::
	goto_if_set FLAG_DAILY_SE_DOJO_MISTY, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_MistyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_MISTY_REMATCH
	trainerbattle_no_intro TRAINER_SFR_MISTY_REMATCH, SFR_Text_MistyRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_MISTY
	buffertrainername STR_VAR_3, TRAINER_SFR_MISTY_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoLtSurge::
	goto_if_set FLAG_DAILY_SE_DOJO_LT_SURGE, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_LtSurgeRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_LT_SURGE_REMATCH
	trainerbattle_no_intro TRAINER_SFR_LT_SURGE_REMATCH, SFR_Text_LtSurgeRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_LT_SURGE
	buffertrainername STR_VAR_3, TRAINER_SFR_LT_SURGE_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoErika::
	goto_if_set FLAG_DAILY_SE_DOJO_ERIKA, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_ErikaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_ERIKA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_ERIKA_REMATCH, SFR_Text_ErikaRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_ERIKA
	buffertrainername STR_VAR_3, TRAINER_SFR_ERIKA_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoKoga::
	goto_if_set FLAG_DAILY_SE_DOJO_KOGA, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_KogaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_KOGA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_KOGA_REMATCH, SFR_Text_KogaRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_KOGA
	buffertrainername STR_VAR_3, TRAINER_SFR_KOGA_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoSabrina::
	goto_if_set FLAG_DAILY_SE_DOJO_SABRINA, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_SabrinaRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_SABRINA_REMATCH
	trainerbattle_no_intro TRAINER_SFR_SABRINA_REMATCH, SFR_Text_SabrinaRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_SABRINA
	buffertrainername STR_VAR_3, TRAINER_SFR_SABRINA_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoBlaine::
	goto_if_set FLAG_DAILY_SE_DOJO_BLAINE, SE_EventScript_DojoDoneToday
	msgbox SFR_Text_BlaineRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SFR_BLAINE_REMATCH
	trainerbattle_no_intro TRAINER_SFR_BLAINE_REMATCH, SFR_Text_BlaineRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_BLAINE
	buffertrainername STR_VAR_3, TRAINER_SFR_BLAINE_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoBlue::
	goto_if_set FLAG_DAILY_SE_DOJO_BLUE, SE_EventScript_DojoDoneToday
	msgbox SE_Text_BlueRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_BLUE_REMATCH
	trainerbattle_no_intro TRAINER_SE_BLUE_REMATCH, SE_Text_BlueRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_BLUE
	buffertrainername STR_VAR_3, TRAINER_SE_BLUE_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoFalkner::
	goto_if_set FLAG_DAILY_SE_DOJO_FALKNER, SE_EventScript_DojoDoneToday
	msgbox SE_Text_FalknerRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_FALKNER_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_FALKNER_REMATCH, SE_Text_FalknerRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_FALKNER
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_FALKNER_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoBugsy::
	goto_if_set FLAG_DAILY_SE_DOJO_BUGSY, SE_EventScript_DojoDoneToday
	msgbox SE_Text_BugsyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_BUGSY_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_BUGSY_REMATCH, SE_Text_BugsyRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_BUGSY
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_BUGSY_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoWhitney::
	goto_if_set FLAG_DAILY_SE_DOJO_WHITNEY, SE_EventScript_DojoDoneToday
	msgbox SE_Text_WhitneyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_WHITNEY_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_WHITNEY_REMATCH, SE_Text_WhitneyRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_WHITNEY
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_WHITNEY_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoMorty::
	goto_if_set FLAG_DAILY_SE_DOJO_MORTY, SE_EventScript_DojoDoneToday
	msgbox SE_Text_MortyRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_MORTY_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_MORTY_REMATCH, SE_Text_MortyRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_MORTY
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_MORTY_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoChuck::
	goto_if_set FLAG_DAILY_SE_DOJO_CHUCK, SE_EventScript_DojoDoneToday
	msgbox SE_Text_ChuckRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_CHUCK_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_CHUCK_REMATCH, SE_Text_ChuckRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_CHUCK
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_CHUCK_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoJasmine::
	goto_if_set FLAG_DAILY_SE_DOJO_JASMINE, SE_EventScript_DojoDoneToday
	msgbox SE_Text_JasmineRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_JASMINE_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_JASMINE_REMATCH, SE_Text_JasmineRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_JASMINE
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_JASMINE_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoPryce::
	goto_if_set FLAG_DAILY_SE_DOJO_PRYCE, SE_EventScript_DojoDoneToday
	msgbox SE_Text_PryceRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_PRYCE_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_PRYCE_REMATCH, SE_Text_PryceRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_PRYCE
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_PRYCE_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoClair::
	goto_if_set FLAG_DAILY_SE_DOJO_CLAIR, SE_EventScript_DojoDoneToday
	msgbox SE_Text_ClairRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SFR_EventScript_KantoRematchDecline
	cleartrainerflag TRAINER_SE_LEADER_CLAIR_REMATCH
	trainerbattle_no_intro TRAINER_SE_LEADER_CLAIR_REMATCH, SE_Text_ClairRematchDefeat
	setflag FLAG_DAILY_SE_DOJO_CLAIR
	buffertrainername STR_VAR_3, TRAINER_SE_LEADER_CLAIR_REMATCH
	msgbox SE_Text_DojoAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DojoDoneToday::
	msgbox SE_Text_DojoDoneToday, MSGBOX_DEFAULT
	release
	end

SE_Text_DojoAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}{STR_VAR_3}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} What a battle! I'll keep training\n"
	.string "here. Come back tomorrow!$"

SE_Text_DojoDoneToday:
	.string "That was a great battle today.\p"
	.string "Let's have another one tomorrow!$"

@ ---------------------------------------------------------------------------
@ Rivals: Oro waits outside the Indigo Plateau (after the Kanto League) and Lucas at the
@ Survival Area (after the Sinnoh League). One battle a day each.
SE_EventScript_HideRival::
	setflag FLAG_TEMP_11
	return

SE_EventScript_OroRematch::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SE_RIVAL_ORO, SE_EventScript_OroRematchDone
	msgbox SE_Text_OroRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_OroRematchNo
	goto_if_eq VAR_SE_JOHTO_STARTER, 2, SE_EventScript_OroRematchMeganium
	goto_if_eq VAR_SE_JOHTO_STARTER, 3, SE_EventScript_OroRematchTyphlosion
	cleartrainerflag TRAINER_SE_ORO_REMATCH_FERALIGATR
	trainerbattle_no_intro TRAINER_SE_ORO_REMATCH_FERALIGATR, SE_Text_OroRematchDefeat
	goto SE_EventScript_OroRematchWon

SE_EventScript_OroRematchMeganium::
	cleartrainerflag TRAINER_SE_ORO_REMATCH_MEGANIUM
	trainerbattle_no_intro TRAINER_SE_ORO_REMATCH_MEGANIUM, SE_Text_OroRematchDefeat
	goto SE_EventScript_OroRematchWon

SE_EventScript_OroRematchTyphlosion::
	cleartrainerflag TRAINER_SE_ORO_REMATCH_TYPHLOSION
	trainerbattle_no_intro TRAINER_SE_ORO_REMATCH_TYPHLOSION, SE_Text_OroRematchDefeat
SE_EventScript_OroRematchWon::
	setflag FLAG_DAILY_SE_RIVAL_ORO
SE_EventScript_OroRematchDone::
	msgbox SE_Text_OroRematchDone, MSGBOX_DEFAULT
	release
	end

SE_EventScript_OroRematchNo::
	msgbox SE_Text_OroRematchNo, MSGBOX_DEFAULT
	release
	end

SE_EventScript_LucasRematch::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SE_RIVAL_LUCAS, SE_EventScript_LucasRematchDone
	msgbox SE_Text_LucasRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_LucasRematchNo
	goto_if_eq VAR_SE_SINNOH_STARTER, 2, SE_EventScript_LucasRematchEmpoleon
	goto_if_eq VAR_SE_SINNOH_STARTER, 3, SE_EventScript_LucasRematchTorterra
	cleartrainerflag TRAINER_SE_LUCAS_REMATCH_INFERNAPE
	trainerbattle_no_intro TRAINER_SE_LUCAS_REMATCH_INFERNAPE, SE_Text_LucasRematchDefeat
	goto SE_EventScript_LucasRematchWon

SE_EventScript_LucasRematchEmpoleon::
	cleartrainerflag TRAINER_SE_LUCAS_REMATCH_EMPOLEON
	trainerbattle_no_intro TRAINER_SE_LUCAS_REMATCH_EMPOLEON, SE_Text_LucasRematchDefeat
	goto SE_EventScript_LucasRematchWon

SE_EventScript_LucasRematchTorterra::
	cleartrainerflag TRAINER_SE_LUCAS_REMATCH_TORTERRA
	trainerbattle_no_intro TRAINER_SE_LUCAS_REMATCH_TORTERRA, SE_Text_LucasRematchDefeat
SE_EventScript_LucasRematchWon::
	setflag FLAG_DAILY_SE_RIVAL_LUCAS
SE_EventScript_LucasRematchDone::
	msgbox SE_Text_LucasRematchDone, MSGBOX_DEFAULT
	release
	end

SE_EventScript_LucasRematchNo::
	msgbox SE_Text_LucasRematchNo, MSGBOX_DEFAULT
	release
	end

SE_Text_OroRematch:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gold:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, {PLAYER}! I knew you'd\n"
	.string "show up here sooner or later.\p"
	.string "I've been training on Mt. Silver.\n"
	.string "My team's never been stronger!\p"
	.string "Come on, one more battle!$"

SE_Text_OroRematchDefeat:
	.string "Argh! You're still ahead of me!$"

SE_Text_OroRematchDone:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gold:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was awesome! I'll be here\n"
	.string "again tomorrow. Don't keep me waiting!$"

SE_Text_OroRematchNo:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gold:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Huh? Not today? Fine, I'll be\n"
	.string "right here!$"

SE_Text_LucasRematch:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! I've been training\n"
	.string "with the people at the Battleground.\p"
	.string "I want to see how far I've come.\n"
	.string "Will you battle me?$"

SE_Text_LucasRematchDefeat:
	.string "You're amazing, as always!$"

SE_Text_LucasRematchDone:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Thanks for the battle!\n"
	.string "Let's do it again tomorrow!$"

SE_Text_LucasRematchNo:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, OK. I'll keep training\n"
	.string "here for now.$"

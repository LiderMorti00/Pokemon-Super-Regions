Route209_sinnoh_MapScripts::
	.byte 0


Route209_EventScript_Albert::
	trainerbattle_single TRAINER_SHEILA_SINNOH, Route209_Text_AlbertIntro, Route209_Text_AlbertDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Albert_Rematch
	msgbox Route209_Text_AlbertPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_AlbertPost::
	.string "It's obvious you raise your Pokémon\n"
	.string "with a lot of love.$"

Route209_EventScript_Albert_Rematch::
	trainerbattle_rematch TRAINER_SHEILA_SINNOH, Route209_Text_AlbertIntro, Route209_Text_AlbertDefeat
	msgbox Route209_Text_AlbertPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_AlbertDefeat::
	.string "Good stuff! Your Pokémon are in\n"
	.string "impeccable condition.$"

Route209_Text_AlbertIntro::
	.string "Let me see how much you've raised your\n"
	.string "Pokémon.$"

Route209_EventScript_Jennifer::
	trainerbattle_single TRAINER_SHIRLEY_SINNOH, Route209_Text_JenniferIntro, Route209_Text_JenniferDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Jennifer_Rematch
	msgbox Route209_Text_JenniferPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_JenniferPost::
	.string "Raise your Pokémon with lots of love,\n"
	.string "and they'll bond closely with you.$"

Route209_EventScript_Jennifer_Rematch::
	trainerbattle_rematch TRAINER_SHIRLEY_SINNOH, Route209_Text_JenniferIntro, Route209_Text_JenniferDefeat
	msgbox Route209_Text_JenniferPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_JenniferDefeat::
	.string "Giggle… They're raised with a lot of\n"
	.string "care!$"

Route209_Text_JenniferIntro::
	.string "Please, let me battle the Pokémon\n"
	.string "you've raised!$"

Route209_EventScript_Shelley::
	trainerbattle_single TRAINER_MOLLIE_SINNOH, Route209_Text_ShelleyIntro, Route209_Text_ShelleyDefeat
	msgbox Route209_Text_ShelleyPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_ShelleyPost::
	.string "While working the ranch, I get to raise\n"
	.string "my Pokémon, too.\p"
	.string "I'd say it's the best of both worlds!$"

Route209_Text_ShelleyDefeat::
	.string "Fancy folks like you have fancy\n"
	.string "Pokémon too, it looks like.$"

Route209_Text_ShelleyIntro::
	.string "Say, honey, where'd you come from?\n"
	.string "What kinds of Pokémon are you with?$"

Route209_EventScript_Richard::
	trainerbattle_single TRAINER_GARRET_SINNOH, Route209_Text_RichardIntro, Route209_Text_RichardDefeat
	msgbox Route209_Text_RichardPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_RichardPost::
	.string "Nothing beats being fit and healthy!\p"
	.string "Come on, won't you run with me? To a\n"
	.string "better tomorrow!$"

Route209_Text_RichardDefeat::
	.string "Oops! You threw off my running rhythm.$"

Route209_Text_RichardIntro::
	.string "I jog every morning to keep my\n"
	.string "Pokémon fit.$"

Route209_EventScript_Raul::
	trainerbattle_single TRAINER_MARK_SINNOH, Route209_Text_RaulIntro, Route209_Text_RaulDefeat
	msgbox Route209_Text_RaulPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_RaulPost::
	.string "If I get out of rhythm, I can't get my\n"
	.string "act together.$"

Route209_Text_RaulDefeat::
	.string "It's a goal of sorts, I'd say!$"

Route209_Text_RaulIntro::
	.string "Jogging is about rhythm. Battling is\n"
	.string "about rhythm, too!$"

Route209_EventScript_Danielle::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1_SINNOH, Route209_Text_DanielleIntro, Route209_Text_DanielleDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Danielle_Rematch
	msgbox Route209_Text_DaniellePost, MSGBOX_AUTOCLOSE
	end

Route209_Text_DaniellePost::
	.string "I don't want to be a trainer. I want to\n"
	.string "be a Pokémon!$"

Route209_EventScript_Danielle_Rematch::
	trainerbattle_rematch TRAINER_GRUNT_MT_CHIMNEY_1_SINNOH, Route209_Text_DanielleIntro, Route209_Text_DanielleDefeat
	msgbox Route209_Text_DaniellePost, MSGBOX_AUTOCLOSE
	end

Route209_Text_DanielleDefeat::
	.string "So sad… So bitter…$"

Route209_Text_DanielleIntro::
	.string "Hi, hi! I'm a Pokémon!$"

Route209_EventScript_EmmaLil::
	trainerbattle_double TRAINER_LUIS_SINNOH, Route209_Text_EmmaLilIntro, Route209_Text_EmmaLilDefeat, Route209_Text_EmmaLilNotEnough
	msgbox Route209_Text_EmmaLilPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_EmmaLilPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Emma:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was awesome! Are you maybe\n"
	.string "a Pokémon genius?\p"
	.string "You're well deserving of respect!$"

Route209_Text_EmmaLilNotEnough::
	.string "We won't talk to people who have only\n"
	.string "one Pokémon!$"

Route209_Text_EmmaLilDefeat::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Emma:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Waaah!$"

Route209_Text_EmmaLilIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Emma:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We're tough because we battle\n"
	.string "together!$"

Route209_EventScript_TySue::
	trainerbattle_double TRAINER_DOMINIK_SINNOH, Route209_Text_TySueIntro, Route209_Text_TySueDefeat, Route209_Text_TySueNotEnough
	msgbox Route209_Text_TySuePost, MSGBOX_AUTOCLOSE
	end

Route209_Text_TySuePost::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Sue, even in defeat, you're so\n"
	.string "beautiful…!$"

Route209_Text_TySueNotEnough::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I don't want to do anything\n"
	.string "without Sue…\p"
	.string "Bring two Pokémon at least, OK?$"

Route209_Text_TySueDefeat::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I only have eyes for Sue. Maybe\n"
	.string "that's why we lost?$"

Route209_Text_TySueIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're not supposed to intrude on\n"
	.string "my time with Sue!$"

Route209_EventScript_PtNpc1::
	msgbox Route209_Text_PtNpc1, MSGBOX_NPC
	end

Route209_Text_PtNpc1::
	.string "Where departed Pokémon sleep… This\n"
	.string "is the Lost Tower.$"

Route209_EventScript_SNFisher_Done::
	msgbox Route209_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end

Route209_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_GOOD_ROD, Route209_EventScript_SNFisher_Done
	checkitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_SNFisher_Done
	msgbox Route209_EventScript_SNFisher_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route209_EventScript_SNFisher_Done
	giveitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_GOOD_ROD
	goto Route209_EventScript_SNFisher_Done

Route209_EventScript_SNFisher_Ask::
	.string "Hmm! GOOD ROD is really good!\p"
	.string "Wouldn't you agree?$"

Route209_EventScript_SNFisher_After::
	.string "First, you face any body of water, then\n"
	.string "you use your fishing rod.\p"
	.string "Next, you must focus! If a Pokémon\n"
	.string "bites, “!” appears.\p"
	.string "That's your cue to reel it in!$"

Route209_EventScript_SNHoneyTree::
	lock
	setvar VAR_0x8004, 6
	special SinnohHoneyState
	goto_if_eq VAR_RESULT, 0, Route209_EventScript_SNHoneyTree_Fresh
	goto_if_eq VAR_RESULT, 2, Route209_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end

Route209_EventScript_SNHoneyTree_Battle::
	setvar VAR_0x8004, 6
	special SinnohHoneyClear
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end

Route209_EventScript_SNHoneyTree_End::
	release
	end

Route209_EventScript_SNHoneyTree_Fresh::
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route209_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route209_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_0x8004, 6
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
	goto Route209_EventScript_SNHoneyTree_End

Route209_EventScript_PtSign1::
	msgbox Route209_Text_PtSign1, MSGBOX_SIGN
	end

Route209_Text_PtSign1::
	.string "Rt. 209 Hearthome City$"

Route209_EventScript_PtSign2::
	msgbox Route209_Text_PtSign2, MSGBOX_SIGN
	end

Route209_Text_PtSign2::
	.string "Rt. 209 Solaceon Town$"

Route209_EventScript_PtSign3::
	msgbox Route209_Text_PtSign3, MSGBOX_SIGN
	end

Route209_Text_PtSign3::
	.string "TRAINER Tips You may register one of\n"
	.string "the Key Items in your Bag for instant\l"
	.string "use.\p"
	.string "Simply press the Y Button to use the\n"
	.string "registered item instantly.$"

Route209_EventScript_SNTower::
	lock
	goto_if_set FLAG_SN_DONE_SPIRITOMB, Route209_EventScript_SNTowerText
	checkitem ITEM_ODD_KEYSTONE
	goto_if_eq VAR_RESULT, FALSE, Route209_EventScript_SNTowerText
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route209_EventScript_SNTowerText
	msgbox Route209_Text_SNPutKeystone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route209_EventScript_SNTowerEnd
	removeitem ITEM_ODD_KEYSTONE
	goto Route209_EventScript_SNSpiritomb
	end

Route209_EventScript_SNSpiritomb::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPIRITOMB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_SPIRITOMB, 50
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Route209_EventScript_SNSpiritomb_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Route209_EventScript_SNSpiritomb_Ran
	setflag FLAG_SN_DONE_SPIRITOMB
	
	release
	end

Route209_EventScript_SNSpiritomb_Ran::
	setvar VAR_0x8004, SPECIES_SPIRITOMB
	release
	end

Route209_EventScript_SNTowerEnd::
	release
	end

Route209_Text_SNPutKeystone::
	.string "It's the Hallowed Tower.\p"
	.string "The ODD KEYSTONE seems to fit in the\n"
	.string "gap.\p"
	.string "Would you like to put it in?$"

Route209_EventScript_SNTowerText::
	msgbox Route209_Text_SNTower, MSGBOX_DEFAULT
	goto Route209_EventScript_SNTowerEnd

Route209_Text_SNTower::
	.string "It's the Hallowed Tower.\p"
	.string "…Is that crying coming from inside the\n"
	.string "tower?$"

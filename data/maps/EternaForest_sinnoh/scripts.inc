EternaForest_sinnoh_MapScripts::
	.byte 0

EternaForest_EventScript_Cheryl::
	lockall
	goto_if_ne VAR_SN_SINNOH_STORY, 22, EternaForest_EventScript_CherylEnd
	applymovement LOCALID_FOREST_CHERYL, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_SN_CHERYL_MET, EternaForest_EventScript_SNCherylAgain
	setflag FLAG_SN_CHERYL_MET
	msgbox EternaForest_Text_CherylAsk, MSGBOX_DEFAULT
	goto EternaForest_EventScript_SNCherylGo

EternaForest_EventScript_CherylEnd::
	releaseall
	end

EternaForest_EventScript_SNCherylGo::
	closemessage
	special HealPlayerParty
	setfollowernpc LOCALID_FOREST_CHERYL, FNPC_ALL_LAND, EternaForest_EventScript_CherylHeal, PARTNER_CHERYL
	setvar VAR_SN_SINNOH_STORY, 23
	goto EternaForest_EventScript_CherylEnd

EternaForest_EventScript_CherylHeal::
	lock
	msgbox EternaForest_Text_CherylHeal, MSGBOX_DEFAULT
	special HealPlayerParty
	release
	end

EternaForest_Text_CherylHeal::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll keep your Pokémon in\n"
	.string "perfect health.$"

EternaForest_Text_CherylAsk::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hello, my name's Cheryl. And you are…?\p"
	.string "OK, so your name is {PLAYER}. I'm\n"
	.string "sincerely glad to meet you.\p"
	.string "{PLAYER}, may I ask a big favor of you?\p"
	.string "I want to get through this forest, but\n"
	.string "I'm afraid of doing it alone.\p"
	.string "I've heard that there is a sinister\n"
	.string "group of people called Team Galactic\p"
	.string "about.\p"
	.string "I think there'd be safety in numbers.\n"
	.string "Please, may I go through with you?\p"
	.string "{PLAYER} decided to go with Cheryl!$"

EternaForest_EventScript_SNCherylAgain::
	msgbox EternaForest_Text_SNCherylAgain, MSGBOX_DEFAULT
	goto EternaForest_EventScript_SNCherylGo

EternaForest_Text_SNCherylAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hi, {PLAYER}! I've been\n"
	.string "waiting like I said.\p"
	.string "Let's get through this forest\n"
	.string "together.$"

EternaForest_EventScript_Jack::
	trainerbattle_single TRAINER_JODY_SINNOH, EternaForest_Text_JackIntro, EternaForest_Text_JackDefeat
	msgbox EternaForest_Text_JackPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_JackPost::
	.string "It would seem that coolness alone\n"
	.string "doesn't add up to any wins…$"

EternaForest_Text_JackDefeat::
	.string "Don't ignore bug Pokémon! That really\n"
	.string "bugs me!$"

EternaForest_Text_JackIntro::
	.string "What's cool, you might ask? No? I'll\n"
	.string "tell you anyway: Bug Pokémon!$"

EternaForest_EventScript_Briana::
	trainerbattle_single TRAINER_WENDY_SINNOH, EternaForest_Text_BrianaIntro, EternaForest_Text_BrianaDefeat
	msgbox EternaForest_Text_BrianaPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_BrianaPost::
	.string "You can't avoid bug Pokémon ever in\n"
	.string "the forest.\p"
	.string "I didn't have any Antidotes with me,\n"
	.string "either. It was the worst!$"

EternaForest_Text_BrianaDefeat::
	.string "Oh, you!$"

EternaForest_Text_BrianaIntro::
	.string "We're just out on a power walk!$"

EternaForest_EventScript_Lindsey::
	trainerbattle_single TRAINER_KEIRA_SINNOH, EternaForest_Text_LindseyIntro, EternaForest_Text_LindseyDefeat
	msgbox EternaForest_Text_LindseyPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_LindseyPost::
	.string "The Old Chateau… There should be\n"
	.string "none alive in it…\p"
	.string "And yet there is a pervasive sense of\n"
	.string "a presence…$"

EternaForest_Text_LindseyDefeat::
	.string "It is I that has gone down in defeat.$"

EternaForest_Text_LindseyIntro::
	.string "I see it… I see it…\p"
	.string "I see you going down in defeat…$"

EternaForest_EventScript_Elijah::
	trainerbattle_single TRAINER_JENNIFER_SINNOH, EternaForest_Text_ElijahIntro, EternaForest_Text_ElijahDefeat
	msgbox EternaForest_Text_ElijahPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_ElijahPost::
	.string "There still remain many mysteries yet\n"
	.string "to be solved in this strange world…$"

EternaForest_Text_ElijahDefeat::
	.string "Urmmm… Urrrrmmmmm…$"

EternaForest_Text_ElijahIntro::
	.string "When a trainer and a Pokémon bond as\n"
	.string "one, a wondrous power is born…$"

EternaForest_EventScript_Phillip::
	trainerbattle_single TRAINER_HOPE_SINNOH, EternaForest_Text_PhillipIntro, EternaForest_Text_PhillipDefeat
	msgbox EternaForest_Text_PhillipPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_PhillipPost::
	.string "There's a Pokémon ability named Swarm.$"

EternaForest_Text_PhillipDefeat::
	.string "Whoooh…$"

EternaForest_Text_PhillipIntro::
	.string "Here comes the swarm!$"

EternaForest_EventScript_Donald::
	trainerbattle_single TRAINER_SHANNON_SINNOH, EternaForest_Text_DonaldIntro, EternaForest_Text_DonaldDefeat
	msgbox EternaForest_Text_DonaldPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_DonaldPost::
	.string "I thought it was a rare Pokémon, but\n"
	.string "it turned out to be just a trainer!$"

EternaForest_Text_DonaldDefeat::
	.string "Awawawawah…$"

EternaForest_Text_DonaldIntro::
	.string "My senses tingle… I've spotted a rare\n"
	.string "Pokémon!$"

EternaForest_EventScript_Kody::
	trainerbattle_single TRAINER_MICHELLE_SINNOH, EternaForest_Text_KodyIntro, EternaForest_Text_KodyDefeat
	msgbox EternaForest_Text_KodyPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_KodyPost::
	.string "The Old Chateau… I sense… a\n"
	.string "particularly strong presence there.$"

EternaForest_Text_KodyDefeat::
	.string "Oh, no! My Meditite!$"

EternaForest_Text_KodyIntro::
	.string "A strange presence has been felt… It\n"
	.string "is emanating from…you!$"

EternaForest_EventScript_Rachael::
	trainerbattle_single TRAINER_CAROLINE_SINNOH, EternaForest_Text_RachaelIntro, EternaForest_Text_RachaelDefeat
	msgbox EternaForest_Text_RachaelPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_RachaelPost::
	.string "Forests are mystifying… They seem to\n"
	.string "gather such unexplainable energy.$"

EternaForest_Text_RachaelDefeat::
	.string "Your victory… There is nothing\n"
	.string "strange about it.$"

EternaForest_Text_RachaelIntro::
	.string "This forest is strange, you know… It\n"
	.string "seems to fill me with energy…$"

EternaForest_EventScript_PtNpc1::
	msgbox EternaForest_Text_PtNpc1, MSGBOX_NPC
	end

EternaForest_Text_PtNpc1::
	.string "I'm searching for bug Pokémon so I can\n"
	.string "win at the Eterna Gym.\p"
	.string "Bug Pokémon are great, you know? They\n"
	.string "grow really fast!$"

EternaForest_EventScript_SNHoneyTree::
	lock
	setvar VAR_0x8004, 18
	special SinnohHoneyState
	goto_if_eq VAR_RESULT, 0, EternaForest_EventScript_SNHoneyTree_Fresh
	goto_if_eq VAR_RESULT, 2, EternaForest_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end

EternaForest_EventScript_SNHoneyTree_Battle::
	setvar VAR_0x8004, 18
	special SinnohHoneyClear
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end

EternaForest_EventScript_SNHoneyTree_End::
	release
	end

EternaForest_EventScript_SNHoneyTree_Fresh::
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, EternaForest_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaForest_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_0x8004, 18
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
	goto EternaForest_EventScript_SNHoneyTree_End

EternaForest_EventScript_SNMossRock::
	msgbox EternaForest_EventScript_SNMossRock_Text, MSGBOX_SIGN
	end

EternaForest_EventScript_SNMossRock_Text::
	.string "The rock is covered in moss. It feels\n"
	.string "pleasantly cool.$"

EternaForest_EventScript_Sign2::
	msgbox EternaForest_Text_Sign2, MSGBOX_SIGN
	end

EternaForest_Text_Sign2::
	.string "Eterna Forest$"

EternaForest_EventScript_Sign1::
	msgbox EternaForest_Text_Sign1, MSGBOX_SIGN
	end

EternaForest_Text_Sign1::
	.string "Eterna Forest$"

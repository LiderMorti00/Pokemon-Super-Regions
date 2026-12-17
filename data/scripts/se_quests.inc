@ Super Emerald: side quests that link the four regions together.
@  - Wally's journey: Ecruteak City -> Celadon City -> Hearthome City (VAR_SE_WALLY_QUEST)
@  - Steven's journey: Ruins of Alph -> Pewter City -> Oreburgh City (VAR_SE_STEVEN_QUEST)
@  - Pokemon requests: researchers in the Goldenrod, Celadon and Hearthome Pokemon Centers
@ The quest characters use FLAG_SE_QUEST_* flags, which are never set: IsObjectTemplateHidden
@ shows each of them only at its own quest stage.

SE_EventScript_QuestBagFull::
	msgbox SE_Text_QuestBagFull, MSGBOX_DEFAULT
	release
	end

SE_EventScript_QuestLeave::
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ ---------------------------------------------------------------------------
@ Wally
@ ---------------------------------------------------------------------------
SE_EventScript_WallyJohto::
	lock
	faceplayer
	msgbox SE_Text_WallyJohto, MSGBOX_DEFAULT
	call SE_EventScript_WallyMysticTicket
	setvar VAR_SE_WALLY_QUEST, 1
	goto SE_EventScript_QuestLeave

SE_EventScript_WallyKanto::
	lock
	faceplayer
	call SE_EventScript_WallyMysticTicket
	goto_if_defeated TRAINER_SE_WALLY_KANTO, SE_EventScript_WallyKanto_Reward
	msgbox SE_Text_WallyKanto, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WallyNotNow
	cleartrainerflag TRAINER_SE_WALLY_KANTO
	trainerbattle_no_intro TRAINER_SE_WALLY_KANTO, SE_Text_WallyKantoDefeat
SE_EventScript_WallyKanto_Reward::
	msgbox SE_Text_WallyKantoAfter, MSGBOX_DEFAULT
	giveitem ITEM_PP_MAX, 3
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_WallyKantoBye, MSGBOX_DEFAULT
	setvar VAR_SE_WALLY_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_WallySinnoh::
	lock
	faceplayer
	call SE_EventScript_WallyMysticTicket
	goto_if_defeated TRAINER_SE_WALLY_SINNOH, SE_EventScript_WallySinnoh_Reward
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_WallySinnohWait
	msgbox SE_Text_WallySinnoh, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WallyNotNow
	cleartrainerflag TRAINER_SE_WALLY_SINNOH
	trainerbattle_no_intro TRAINER_SE_WALLY_SINNOH, SE_Text_WallySinnohDefeat
SE_EventScript_WallySinnoh_Reward::
	msgbox SE_Text_WallySinnohAfter, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_WallySinnohBye, MSGBOX_DEFAULT
	setvar VAR_SE_WALLY_QUEST, 3
	goto SE_EventScript_QuestLeave

SE_EventScript_WallySinnohWait::
	msgbox SE_Text_WallySinnohWait, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WallyNotNow::
	msgbox SE_Text_WallyNotNow, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Steven
@ ---------------------------------------------------------------------------
SE_EventScript_StevenJohto::
	lock
	faceplayer
	msgbox SE_Text_StevenJohto, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_StevenJohtoBye, MSGBOX_DEFAULT
	setvar VAR_SE_STEVEN_QUEST, 1
	goto SE_EventScript_QuestLeave

SE_EventScript_StevenKanto::
	lock
	faceplayer
	msgbox SE_Text_StevenKanto, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_StevenKantoBye, MSGBOX_DEFAULT
	setvar VAR_SE_STEVEN_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_StevenSinnoh::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_STEVEN_SINNOH, SE_EventScript_StevenSinnoh_Reward
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_StevenSinnohWait
	msgbox SE_Text_StevenSinnoh, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_StevenNotNow
	cleartrainerflag TRAINER_SE_STEVEN_SINNOH
	trainerbattle_no_intro TRAINER_SE_STEVEN_SINNOH, SE_Text_StevenSinnohDefeat
SE_EventScript_StevenSinnoh_Reward::
	msgbox SE_Text_StevenSinnohAfter, MSGBOX_DEFAULT
	giveitem ITEM_METAGROSSITE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_StevenSinnohBye, MSGBOX_DEFAULT
	setvar VAR_SE_STEVEN_QUEST, 3
	goto SE_EventScript_QuestLeave

SE_EventScript_StevenSinnohWait::
	msgbox SE_Text_StevenSinnohWait, MSGBOX_DEFAULT
	release
	end

SE_EventScript_StevenNotNow::
	msgbox SE_Text_StevenNotNow, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Pokemon requests. VAR_0x8004/VAR_0x8005 = the two species that count.
@ ---------------------------------------------------------------------------
SE_EventScript_RequestCheck::
	checkspecies VAR_0x8004
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RequestHas
	checkspecies VAR_0x8005
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RequestHas
	setvar VAR_RESULT, FALSE
	return
SE_EventScript_RequestHas::
	setvar VAR_RESULT, TRUE
	return

@ Goldenrod: Pokemon from Hoenn
SE_EventScript_RequestJohto::
	lock
	faceplayer
	goto_if_ge VAR_SE_REQUEST_JOHTO, 3, SE_EventScript_RequestJohtoDone
	goto_if_ge VAR_SE_REQUEST_JOHTO, 1, SE_EventScript_RequestJohtoNext
	msgbox SE_Text_RequestJohtoIntro, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_REQ_JOHTO
SE_EventScript_RequestJohtoNext::
	switch VAR_SE_REQUEST_JOHTO
	case 0, SE_EventScript_RequestJohto0
	case 1, SE_EventScript_RequestJohto1
	case 2, SE_EventScript_RequestJohto2
SE_EventScript_RequestJohto0::
	setvar VAR_0x8004, SPECIES_WINGULL
	setvar VAR_0x8005, SPECIES_PELIPPER
	msgbox SE_Text_RequestJohto0, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_JOHTO, 1
	goto SE_EventScript_RequestMore
SE_EventScript_RequestJohto1::
	setvar VAR_0x8004, SPECIES_SPINDA
	setvar VAR_0x8005, SPECIES_SPINDA
	msgbox SE_Text_RequestJohto1, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 3
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_JOHTO, 2
	goto SE_EventScript_RequestMore
SE_EventScript_RequestJohto2::
	setvar VAR_0x8004, SPECIES_ABSOL
	setvar VAR_0x8005, SPECIES_ABSOL
	msgbox SE_Text_RequestJohto2, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanksLast, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_JOHTO, 3
SE_EventScript_RequestJohtoDone::
	msgbox SE_Text_RequestJohtoDone, MSGBOX_DEFAULT
	release
	end

@ Celadon: Pokemon from Johto
SE_EventScript_RequestKanto::
	lock
	faceplayer
	goto_if_ge VAR_SE_REQUEST_KANTO, 3, SE_EventScript_RequestKantoDone
	goto_if_ge VAR_SE_REQUEST_KANTO, 1, SE_EventScript_RequestKantoNext
	msgbox SE_Text_RequestKantoIntro, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_REQ_KANTO
SE_EventScript_RequestKantoNext::
	switch VAR_SE_REQUEST_KANTO
	case 0, SE_EventScript_RequestKanto0
	case 1, SE_EventScript_RequestKanto1
	case 2, SE_EventScript_RequestKanto2
SE_EventScript_RequestKanto0::
	setvar VAR_0x8004, SPECIES_GIRAFARIG
	setvar VAR_0x8005, SPECIES_FARIGIRAF
	msgbox SE_Text_RequestKanto0, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_KANTO, 1
	goto SE_EventScript_RequestMore
SE_EventScript_RequestKanto1::
	setvar VAR_0x8004, SPECIES_SNEASEL
	setvar VAR_0x8005, SPECIES_WEAVILE
	msgbox SE_Text_RequestKanto1, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_PP_MAX, 2
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_KANTO, 2
	goto SE_EventScript_RequestMore
SE_EventScript_RequestKanto2::
	setvar VAR_0x8004, SPECIES_MANTINE
	setvar VAR_0x8005, SPECIES_MANTYKE
	msgbox SE_Text_RequestKanto2, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanksLast, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_KANTO, 3
SE_EventScript_RequestKantoDone::
	msgbox SE_Text_RequestKantoDone, MSGBOX_DEFAULT
	release
	end

@ Hearthome: Pokemon from Kanto
SE_EventScript_RequestSinnoh::
	lock
	faceplayer
	goto_if_ge VAR_SE_REQUEST_SINNOH, 3, SE_EventScript_RequestSinnohDone
	goto_if_ge VAR_SE_REQUEST_SINNOH, 1, SE_EventScript_RequestSinnohNext
	msgbox SE_Text_RequestSinnohIntro, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_REQ_SINNOH
SE_EventScript_RequestSinnohNext::
	switch VAR_SE_REQUEST_SINNOH
	case 0, SE_EventScript_RequestSinnoh0
	case 1, SE_EventScript_RequestSinnoh1
	case 2, SE_EventScript_RequestSinnoh2
SE_EventScript_RequestSinnoh0::
	setvar VAR_0x8004, SPECIES_TAUROS
	setvar VAR_0x8005, SPECIES_TAUROS
	msgbox SE_Text_RequestSinnoh0, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_SINNOH, 1
	goto SE_EventScript_RequestMore
SE_EventScript_RequestSinnoh1::
	setvar VAR_0x8004, SPECIES_KANGASKHAN
	setvar VAR_0x8005, SPECIES_KANGASKHAN
	msgbox SE_Text_RequestSinnoh1, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanks, MSGBOX_DEFAULT
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_SINNOH, 2
	goto SE_EventScript_RequestMore
SE_EventScript_RequestSinnoh2::
	setvar VAR_0x8004, SPECIES_CHANSEY
	setvar VAR_0x8005, SPECIES_BLISSEY
	msgbox SE_Text_RequestSinnoh2, MSGBOX_DEFAULT
	call SE_EventScript_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_RequestNotYet
	msgbox SE_Text_RequestThanksLast, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_REQUEST_SINNOH, 3
SE_EventScript_RequestSinnohDone::
	msgbox SE_Text_RequestSinnohDone, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RequestNotYet::
	msgbox SE_Text_RequestNotYet, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RequestMore::
	msgbox SE_Text_RequestMore, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Texts
@ ---------------------------------------------------------------------------
SE_Text_QuestBagFull:
	.string "Oh, your Bag is full.\n"
	.string "Make some room and come back!$"

SE_Text_WallyJohto:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! I can't believe it!\n"
	.string "The champion of Hoenn, here in Johto!\p"
	.string "After you beat me at Victory Road,\n"
	.string "I decided to see the world too.\p"
	.string "The people of Ecruteak say legendary\n"
	.string "Pokémon once lived in these towers…\p"
	.string "My Gallade and I still have a lot\n"
	.string "to learn. I'll head east to Kanto.\p"
	.string "When we meet again, I want to show\n"
	.string "you how much stronger we've gotten!$"

SE_Text_WallyKanto:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! I knew you'd come\n"
	.string "to Kanto after beating the Johto\l"
	.string "LEAGUE. Everyone's talking about it!\p"
	.string "I've been training on the routes\n"
	.string "around Celadon. Will you battle me?$"

SE_Text_WallyKantoDefeat:
	.string "You're still so far ahead of me…$"

SE_Text_WallyKantoAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Haha… I still lost, but it\n"
	.string "was closer than last time, right?\p"
	.string "In Ecruteak I only attacked. Here I\n"
	.string "learned to switch out and wait for\l"
	.string "the right moment.\p"
	.string "Here, take these. They really helped\n"
	.string "my team while I trained.$"

SE_Text_WallyKantoBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I heard there's a region far\n"
	.string "to the north called Sinnoh.\p"
	.string "I'll train there next. See you in\n"
	.string "Hearthome City, {PLAYER}!$"

SE_Text_WallySinnohWait:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You made it to\n"
	.string "Sinnoh too!\p"
	.string "I want our next battle to be our\n"
	.string "best one ever.\p"
	.string "Come back after you've beaten the\n"
	.string "Sinnoh LEAGUE, okay?$"

SE_Text_WallySinnoh:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You won the Sinnoh LEAGUE!\n"
	.string "Remember our first trip together?\p"
	.string "When we first met, I couldn't even\n"
	.string "catch a Pokémon on my own.\p"
	.string "Now my team and I are ready.\n"
	.string "{PLAYER}, let's battle with everything!$"

SE_Text_WallySinnohDefeat:
	.string "This is what a true champion is like!$"

SE_Text_WallySinnohAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …I lost again. But I'm not sad.\n"
	.string "I gave it everything I had.\p"
	.string "I planned the whole battle around\n"
	.string "my Gallade, like you do with your\l"
	.string "team. It almost worked!\p"
	.string "Please take this. It's my thanks for\n"
	.string "everything you've shown me.$"

SE_Text_WallySinnohBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm going home to Verdanturf.\n"
	.string "My family must be worried by now.\p"
	.string "{PLAYER}, thank you. For everything.$"

SE_Text_WallyNotNow:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh… Okay. I'll keep training\n"
	.string "here until you're ready!$"

SE_Text_StevenJohto:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, {PLAYER}! The champion\n"
	.string "of Hoenn, all the way out in Johto.\p"
	.string "These RUINS are fascinating. The\n"
	.string "Unown carvings speak of stones that\l"
	.string "awaken hidden power in Pokémon.\p"
	.string "I'm following those legends from\n"
	.string "region to region. Here, take this.\l"
	.string "I found it in the ruins.$"

SE_Text_StevenJohtoBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My research will take me to\n"
	.string "Pewter City in Kanto next.\p"
	.string "It has a famous MUSEUM of SCIENCE.\n"
	.string "Come find me there!$"

SE_Text_StevenKanto:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, we meet again.\p"
	.string "The fossils in the Pewter Museum\n"
	.string "are older than any stone I've seen.\p"
	.string "The Ruins of Alph stones and these\n"
	.string "fossils share the same crystal veins.\p"
	.string "That kind of rock forms under great\n"
	.string "pressure, deep inside a mountain…\p"
	.string "The stones of legend seem to come\n"
	.string "from deep inside Sinnoh's mountains.\p"
	.string "You've helped my research more than\n"
	.string "you know. Please, take these.$"

SE_Text_StevenKantoBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll be in Oreburgh City in\n"
	.string "Sinnoh, near its old coal mine.\p"
	.string "When you get there… let's have a\n"
	.string "battle worthy of two champions.$"

SE_Text_StevenSinnohWait:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! The mine here is full\n"
	.string "of stones I've never seen before.\p"
	.string "Become the champion of Sinnoh first.\n"
	.string "Then we'll battle, champion to\l"
	.string "champion.$"

SE_Text_StevenSinnoh:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you've won in Sinnoh!\n"
	.string "You've come so far since Hoenn.\p"
	.string "The coal seams run right into MT.\n"
	.string "CORONET. That's where the veins from\l"
	.string "Alph and Pewter were formed.\p"
	.string "My team has trained in every region\n"
	.string "I've visited, just like you.\p"
	.string "Shall we see which of us is truly\n"
	.string "the strongest?$"

SE_Text_StevenSinnohDefeat:
	.string "I knew it… You are the best there is.$"

SE_Text_StevenSinnohAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} What a battle! The stones of\n"
	.string "legend were right about you.\p"
	.string "This is the stone that started my\n"
	.string "journey. I want you to have it.$"

SE_Text_StevenSinnohBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My search is over. I'll go\n"
	.string "back to my home in Mossdeep.\p"
	.string "Come visit whenever you're in Hoenn.\n"
	.string "Take care, {PLAYER}.$"

SE_Text_StevenNotNow:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll be waiting here. Come\n"
	.string "back whenever you're ready.$"

SE_Text_RequestJohtoIntro:
	.string "Oh! You came from Hoenn, didn't you?\n"
	.string "I'm a Pokémon researcher.\p"
	.string "I study how Pokémon from other\n"
	.string "regions live here in Johto.\p"
	.string "Could you show me some Pokémon from\n"
	.string "Hoenn? I'll reward you, of course!$"

SE_Text_RequestJohto0:
	.string "First, I'd love to see a Wingull\n"
	.string "or a Pelipper in your party.$"

SE_Text_RequestJohto1:
	.string "Next, please show me a Spinda.\n"
	.string "I want to see its spot pattern!$"

SE_Text_RequestJohto2:
	.string "Last one! The rare Absol. They say\n"
	.string "it lives on Hoenn's Route 120.$"

SE_Text_RequestJohtoDone:
	.string "Thanks to you, my study of Hoenn\n"
	.string "Pokémon is complete!\p"
	.string "I hear a colleague of mine in\n"
	.string "Celadon City studies Johto Pokémon.$"

SE_Text_RequestKantoIntro:
	.string "You're the trainer who beat the\n"
	.string "Johto LEAGUE! What luck!\p"
	.string "I'm researching Pokémon that live\n"
	.string "in Johto but not in Kanto.\p"
	.string "Could you show me a few? I'll give\n"
	.string "you something nice for each one!$"

SE_Text_RequestKanto0:
	.string "First, a Girafarig, please. Its tail\n"
	.string "has a brain of its own, you know!$"

SE_Text_RequestKanto1:
	.string "Next, a Sneasel or a Weavile. They\n"
	.string "live in Johto's Ice Path.$"

SE_Text_RequestKanto2:
	.string "Last one! A Mantine or a Mantyke.\n"
	.string "They swim near Cianwood City.$"

SE_Text_RequestKantoDone:
	.string "My notes on Johto Pokémon are\n"
	.string "complete! Thank you so much!\p"
	.string "A friend of mine in Hearthome City,\n"
	.string "Sinnoh, is studying Kanto Pokémon.$"

SE_Text_RequestSinnohIntro:
	.string "Wow, a trainer who's been to Hoenn,\n"
	.string "Johto and Kanto!\p"
	.string "I'm writing a book about Pokémon\n"
	.string "from Kanto. Could you help me?\p"
	.string "Show me the Pokémon I ask for,\n"
	.string "and I'll reward you well!$"

SE_Text_RequestSinnoh0:
	.string "First, a Tauros. You can find them\n"
	.string "in Kanto's Safari Zone.$"

SE_Text_RequestSinnoh1:
	.string "Next, a Kangaskhan. I hear they live\n"
	.string "in Rock Tunnel.$"

SE_Text_RequestSinnoh2:
	.string "Last one! A Chansey or a Blissey.\n"
	.string "Please, I've never seen one up close!$"

SE_Text_RequestSinnohDone:
	.string "My book about Kanto Pokémon is\n"
	.string "finished, all thanks to you!\p"
	.string "You really are a trainer of the\n"
	.string "whole WORLD.$"

SE_Text_RequestNotYet:
	.string "Come back when you have one in\n"
	.string "your party!$"

SE_Text_RequestThanks:
	.string "Oh! That's it! Thank you!\n"
	.string "Here's your reward.$"

SE_Text_RequestThanksLast:
	.string "Amazing! That's the last one!\n"
	.string "Here, you've earned this.$"

SE_Text_RequestMore:
	.string "I have another request for you.\n"
	.string "Talk to me again whenever you can.$"

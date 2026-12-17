HearthomeCity_Gym_sinnoh_MapScripts::
	.byte 0


HearthomeCity_Gym_EventScript_Donny::
	trainerbattle_single TRAINER_JEFFREY_4_SINNOH, HearthomeCity_Gym_Text_DonnyIntro, HearthomeCity_Gym_Text_DonnyDefeat
	msgbox HearthomeCity_Gym_Text_DonnyPost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_DonnyPost::
	.string "Read the plaque by each entrance.\n"
	.string "It tells you which symbol to trust.$"

HearthomeCity_Gym_Text_DonnyDefeat::
	.string "Argh! You picked the wrong door,\n"
	.string "but you still beat me!$"

HearthomeCity_Gym_Text_DonnyIntro::
	.string "Hey, now! You're not even close to\n"
	.string "Fantina's room yet.\p"
	.string "You have to beat me before you can go,\n"
	.string "you know?$"

HearthomeCity_Gym_EventScript_Molly::
	trainerbattle_single TRAINER_JEFFREY_5_SINNOH, HearthomeCity_Gym_Text_MollyIntro, HearthomeCity_Gym_Text_MollyDefeat
	msgbox HearthomeCity_Gym_Text_MollyPost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_MollyPost::
	.string "Since you're here, you might as well\n"
	.string "take on every trainer.$"

HearthomeCity_Gym_Text_MollyDefeat::
	.string "Uh, whoopsie! That didn't end well!$"

HearthomeCity_Gym_Text_MollyIntro::
	.string "Boo! Did I scare you? This battle will!$"

HearthomeCity_Gym_EventScript_Mackenzie::
	trainerbattle_single TRAINER_CAMERON_1_SINNOH, HearthomeCity_Gym_Text_MackenzieIntro, HearthomeCity_Gym_Text_MackenzieDefeat
	msgbox HearthomeCity_Gym_Text_MackenziePost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_MackenziePost::
	.string "I'm going over the reasons why I lost.\n"
	.string "That way, I'll win next time.$"

HearthomeCity_Gym_Text_MackenzieDefeat::
	.string "Your strength is dazzling! I have to\n"
	.string "shield my eyes!$"

HearthomeCity_Gym_Text_MackenzieIntro::
	.string "Eek! That's so bright!\p"
	.string "Surprise attack!$"

HearthomeCity_Gym_EventScript_Allen::
	trainerbattle_single TRAINER_CAMERON_2_SINNOH, HearthomeCity_Gym_Text_AllenIntro, HearthomeCity_Gym_Text_AllenDefeat
	msgbox HearthomeCity_Gym_Text_AllenPost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_AllenPost::
	.string "I'll remember you and your shifty\n"
	.string "Pokémon, too. I'm watching you…$"

HearthomeCity_Gym_Text_AllenDefeat::
	.string "I kinda deserved that, didn't I? I\n"
	.string "gotta stop mouthing off like that…$"

HearthomeCity_Gym_Text_AllenIntro::
	.string "What, were you just dawdling around\n"
	.string "hoping I'd notice you for a battle?\p"
	.string "You know you're going to get whupped\n"
	.string "here, don't you?$"

HearthomeCity_Gym_EventScript_Chance::
	trainerbattle_single TRAINER_CAMERON_3_SINNOH, HearthomeCity_Gym_Text_ChanceIntro, HearthomeCity_Gym_Text_ChanceDefeat
	msgbox HearthomeCity_Gym_Text_ChancePost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_ChancePost::
	.string "Whatever happens in life, it's better\n"
	.string "to try to enjoy it the best one can.\p"
	.string "Getting lost between these rooms\n"
	.string "again and again taught me that.$"

HearthomeCity_Gym_Text_ChanceDefeat::
	.string "Let me guess. You are enjoying\n"
	.string "yourself.$"

HearthomeCity_Gym_Text_ChanceIntro::
	.string "Are you lost? Are you enjoying\n"
	.string "yourself?$"

HearthomeCity_Gym_EventScript_Catherine::
	trainerbattle_single TRAINER_CAMERON_4_SINNOH, HearthomeCity_Gym_Text_CatherineIntro, HearthomeCity_Gym_Text_CatherineDefeat
	msgbox HearthomeCity_Gym_Text_CatherinePost, MSGBOX_AUTOCLOSE
	end

HearthomeCity_Gym_Text_CatherinePost::
	.string "I think, sometimes, one has to make\n"
	.string "mistakes to learn what is right.$"

HearthomeCity_Gym_Text_CatherineDefeat::
	.string "You're the kind of person who can keep\n"
	.string "going forward even into the unknown.$"

HearthomeCity_Gym_Text_CatherineIntro::
	.string "What does it feel like, opening one\n"
	.string "door after another without knowing\l"
	.string "where it leads?$"

HearthomeCity_Gym_EventScript_Leader::
	goto_if_set FLAG_SYS_GAME_CLEAR, HearthomeCity_Gym_EventScript_SNRematch
	trainerbattle_single TRAINER_JEFFREY_3_SINNOH, HearthomeCity_Gym_Text_LeaderIntro, HearthomeCity_Gym_Text_LeaderDefeat, HearthomeCity_Gym_EventScript_LeaderDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_ITEM_TM65_FROM_FANTINA, HearthomeCity_Gym_EventScript_GiveTM
	msgbox HearthomeCity_Gym_Text_LeaderPostBattle, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_Text_LeaderPostBattle::
	.string "Another gym badge…\p"
	.string "But you must not forget this. There\n"
	.string "are many other trainers.\p"
	.string "Strong trainers, too. There are many\n"
	.string "more in Sinnoh.\p"
	.string "Have patience! You must become\n"
	.string "stronger, one at a time.$"

HearthomeCity_Gym_EventScript_GiveTM::
	giveitem ITEM_TM65
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ITEM_TM65_FROM_FANTINA
	msgbox HearthomeCity_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_Text_ExplainTM::
	.string "That TM65… It contains SHADOW CLAW.\p"
	.string "A very startling move it is. Its hits\n"
	.string "turn critical often!$"

HearthomeCity_Gym_EventScript_LeaderDefeated::
	message HearthomeCity_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox HearthomeCity_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_SINNOH_BADGE5_GET
	settrainerflag TRAINER_JEFFREY_4_SINNOH
	settrainerflag TRAINER_JEFFREY_5_SINNOH
	settrainerflag TRAINER_CAMERON_1_SINNOH
	settrainerflag TRAINER_CAMERON_2_SINNOH
	settrainerflag TRAINER_CAMERON_3_SINNOH
	settrainerflag TRAINER_CAMERON_4_SINNOH
	goto HearthomeCity_Gym_EventScript_GiveTM

HearthomeCity_Gym_Text_ExplainBadge::
	.string "That badge will let you use the hidden\n"
	.string "move DEFOG outside of battle.\p"
	.string "Also, you can make use of this\n"
	.string "Technical Machine.\p"
	.string "That is what I think.$"

HearthomeCity_Gym_Text_ReceivedBadge::
	.string "{PLAYER} received the Relic badge from\n"
	.string "Fantina!$"

HearthomeCity_Gym_Text_LeaderDefeat::
	.string "I am dumbfounded!\p"
	.string "So very, very strong! You, your\n"
	.string "Pokémon, so strong!\p"
	.string "Your power is admirable! I shall honor\n"
	.string "it with this gym badge!$"

HearthomeCity_Gym_Text_LeaderIntro::
	.string "Ohohoho!!\p"
	.string "Finally, you have arrived!\p"
	.string "Since I came to this country, always I\n"
	.string "try to learn new things.\p"
	.string "They hold contests in this city? I say\n"
	.string "to myself, enfin, I will excel.\p"
	.string "That is why I dress this way. C'est une\n"
	.string "performance!\p"
	.string "Also, I study Pokémon very much. I have\n"
	.string "come to be gym leader.\p"
	.string "And, uh, so it shall be that you\n"
	.string "challenge me.\p"
	.string "But I shall win. That is what a gym\n"
	.string "leader does, non?$"

HearthomeCity_Gym_EventScript_SNRematch::
	lock
	faceplayer
	msgbox HearthomeCity_Gym_EventScript_SNRematch_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HearthomeCity_Gym_EventScript_SNRematch_No
	msgbox HearthomeCity_Gym_EventScript_SNRematch_Go, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KATELYN_1_SINNOH, HearthomeCity_Gym_EventScript_SNRematch_Defeat
	msgbox HearthomeCity_Gym_EventScript_SNRematch_After, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_EventScript_SNRematch_After::
	.string "That was a great battle! Come back\n"
	.string "anytime for another match!$"

HearthomeCity_Gym_EventScript_SNRematch_Defeat::
	.string "Amazing… You really are the CHAMPION!$"

HearthomeCity_Gym_EventScript_SNRematch_Go::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Fantina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then I won't hold back this time!$"

HearthomeCity_Gym_EventScript_SNRematch_No::
	msgbox HearthomeCity_Gym_EventScript_SNRematch_NoT, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_EventScript_SNRematch_NoT::
	.string "Come back whenever you're ready!$"

HearthomeCity_Gym_EventScript_SNRematch_Ask::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Fantina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You became the champion!\n"
	.string "Welcome back!\p"
	.string "I've been training even harder since\n"
	.string "our last battle.\p"
	.string "Will you battle me again?$"

HearthomeCity_Gym_EventScript_PtGymGuide::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_BADGE5_GET, HearthomeCity_Gym_EventScript_PtGymGuideAfter
	msgbox HearthomeCity_Gym_Text_PtGymGuide, MSGBOX_DEFAULT
	msgbox HearthomeCity_Gym_Text_SNGuideInfo, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_Text_SNGuideInfo::
	.string "Let me tell you about this gym!\p"
	.string "The gym leader is Fantina, the\n"
	.string "Alluring, Soulful Dancer. She is also a\l"
	.string "famous contest star.\p"
	.string "She uses Ghost-type Pokémon like\n"
	.string "Duskull, Haunter and Mismagius.\p"
	.string "Ghost types are weak to Ghost and\n"
	.string "Dark moves, and Normal and Fighting\l"
	.string "moves can't touch them!\p"
	.string "To reach Fantina, you must pass\n"
	.string "three rooms, each with two doors.\p"
	.string "Each door bears a symbol. Only one\n"
	.string "of them leads onward.\p"
	.string "Read the plaque by each room's\n"
	.string "entrance: It tells you which symbol\l"
	.string "to choose.\p"
	.string "A wrong door leads to a side room.\n"
	.string "Leave it by the door you came in\l"
	.string "and you're back where you chose!\p"
	.string "The door in each room's south wall\n"
	.string "always leads back toward me.$"

HearthomeCity_Gym_Text_PtGymGuide::
	.string "Hey, there! How's it going,\n"
	.string "champion?\p"
	.string "I'm the gym guide! I help out trainers\n"
	.string "who come to challenge the gym leader.$"

HearthomeCity_Gym_EventScript_PtGymGuideAfter::
	msgbox HearthomeCity_Gym_Text_PtGymGuideAfter, MSGBOX_DEFAULT
	release
	end

HearthomeCity_Gym_Text_PtGymGuideAfter::
	.string "Oh! {PLAYER}! You've beaten the gym\n"
	.string "leader!\p"
	.string "There seems to be no end to how tough\n"
	.string "you are getting!\p"
	.string "At least that's how I see it!\p"
	.string "…You do realize I say that to\n"
	.string "everyone, right?$"

HearthomeCity_Gym_EventScript_PtGymStatue::
	lockall
	goto_if_set FLAG_SINNOH_BADGE5_GET, HearthomeCity_Gym_EventScript_PtGymStatueWon
	msgbox HearthomeCity_Gym_Text_PtGymStatue, MSGBOX_DEFAULT
	releaseall
	end

HearthomeCity_Gym_Text_PtGymStatue::
	.string "Hearthome City POKéMON GYM\n"
	.string "Leader: Fantina\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas$"

HearthomeCity_Gym_EventScript_PtGymStatueWon::
	msgbox HearthomeCity_Gym_Text_PtGymStatueWon, MSGBOX_DEFAULT
	releaseall
	end

HearthomeCity_Gym_Text_PtGymStatueWon::
	.string "Hearthome City POKéMON GYM\n"
	.string "Leader: Fantina\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas, {PLAYER}$"

HearthomeCity_Gym_EventScript_HintRoom1::
	msgbox HearthomeCity_Gym_Text_HintRoom1, MSGBOX_SIGN
	end

HearthomeCity_Gym_EventScript_HintRoom2::
	msgbox HearthomeCity_Gym_Text_HintRoom2, MSGBOX_SIGN
	end

HearthomeCity_Gym_EventScript_HintRoom3::
	msgbox HearthomeCity_Gym_Text_HintRoom3, MSGBOX_SIGN
	end

HearthomeCity_Gym_Text_HintRoom1::
	.string "Two doors, two symbols.\p"
	.string "Look around this room and seek the\n"
	.string "symbol that appears only once.$"

HearthomeCity_Gym_Text_HintRoom2::
	.string "The painting on the north wall\n"
	.string "knows the way.\p"
	.string "Choose the door that bears its\n"
	.string "symbol.$"

HearthomeCity_Gym_Text_HintRoom3::
	.string "Candles burn beside the false door.\p"
	.string "Choose the symbol that no flame\n"
	.string "lights.$"

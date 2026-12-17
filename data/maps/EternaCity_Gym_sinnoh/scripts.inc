	.include "data/maps/EternaCity_Gym_sinnoh/gym_metatiles.inc"

EternaCity_Gym_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, EternaCity_Gym_OnLoad
	.byte 0

@ Super Emerald: the gate to GARDENIA (10,7) opens once the three gardeners are beaten.
EternaCity_Gym_OnLoad::
	call EternaCity_Gym_EventScript_TryOpenGate
	end

EternaCity_Gym_EventScript_TryOpenGate::
	goto_if_not_defeated TRAINER_VITO_SINNOH, EternaCity_Gym_EventScript_GateStaysShut
	goto_if_not_defeated TRAINER_OWEN_SINNOH, EternaCity_Gym_EventScript_GateStaysShut
	goto_if_not_defeated TRAINER_WARREN_SINNOH, EternaCity_Gym_EventScript_GateStaysShut
	setmetatile 10, 7, METATILE_EternaGym_gate_open, FALSE
	setvar VAR_RESULT, TRUE
	return

EternaCity_Gym_EventScript_GateStaysShut::
	setvar VAR_RESULT, FALSE
	return

@ After each gardener's battle
EternaCity_Gym_EventScript_GardenerDefeated::
	call EternaCity_Gym_EventScript_TryOpenGate
	goto_if_eq VAR_RESULT, FALSE, EternaCity_Gym_EventScript_GardenerDefeatedEnd
	special DrawWholeMapView
	playse SE_DOOR
	msgbox EternaCity_Gym_Text_GateOpened, MSGBOX_DEFAULT
EternaCity_Gym_EventScript_GardenerDefeatedEnd::
	release
	end

EternaCity_Gym_Text_GateOpened::
	.string "Creak…\p"
	.string "The garden gate north of the\n"
	.string "clearing swung open!$"

EternaCity_Gym_EventScript_GardenNotice::
	msgbox EternaCity_Gym_Text_GardenNotice, MSGBOX_SIGN
	end

EternaCity_Gym_Text_GardenNotice::
	.string "GARDEN NOTICE\p"
	.string "Defeat all three gardeners to open\n"
	.string "the gate to Gardenia's garden.\p"
	.string "From the main junction, take the\n"
	.string "west and east paths to find two.\p"
	.string "For the third, look west of the\n"
	.string "path near the entrance.$"


EternaCity_Gym_EventScript_Caroline::
	trainerbattle_single TRAINER_VITO_SINNOH, EternaCity_Gym_Text_CarolineIntro, EternaCity_Gym_Text_CarolineDefeat, EternaCity_Gym_EventScript_GardenerDefeated
	msgbox EternaCity_Gym_Text_CarolinePost, MSGBOX_AUTOCLOSE
	end

EternaCity_Gym_Text_CarolinePost::
	.string "Gardenia loves GRASS-type Pokémon\n"
	.string "more than anything.$"

EternaCity_Gym_Text_CarolineDefeat::
	.string "My petals fell…$"

EternaCity_Gym_Text_CarolineIntro::
	.string "Welcome! Without further ado, let's go!$"

EternaCity_Gym_EventScript_Jenna::
	trainerbattle_single TRAINER_OWEN_SINNOH, EternaCity_Gym_Text_JennaIntro, EternaCity_Gym_Text_JennaDefeat, EternaCity_Gym_EventScript_GardenerDefeated
	msgbox EternaCity_Gym_Text_JennaPost, MSGBOX_AUTOCLOSE
	end

EternaCity_Gym_Text_JennaPost::
	.string "FIRE and FLYING moves are strong\n"
	.string "against GRASS Pokémon.$"

EternaCity_Gym_Text_JennaDefeat::
	.string "Wilted…$"

EternaCity_Gym_Text_JennaIntro::
	.string "My Grass-type Pokémon can dole out\n"
	.string "some serious special attacks…\p"
	.string "I won't let you win…easily!$"

EternaCity_Gym_EventScript_Angela::
	trainerbattle_single TRAINER_WARREN_SINNOH, EternaCity_Gym_Text_AngelaIntro, EternaCity_Gym_Text_AngelaDefeat, EternaCity_Gym_EventScript_GardenerDefeated
	msgbox EternaCity_Gym_Text_AngelaPost, MSGBOX_AUTOCLOSE
	end

EternaCity_Gym_Text_AngelaPost::
	.string "Gardenia's Roserade is her\n"
	.string "strongest Pokémon.$"

EternaCity_Gym_Text_AngelaDefeat::
	.string "You're really strong!$"

EternaCity_Gym_Text_AngelaIntro::
	.string "You can't win when you're distracted by\n"
	.string "the lovely aromas of Pokémon!$"

EternaCity_Gym_EventScript_Gardenia::
	goto_if_set FLAG_SYS_GAME_CLEAR, EternaCity_Gym_EventScript_SNRematch
	trainerbattle_single TRAINER_ALEXIA_SINNOH, EternaCity_Gym_Text_GardeniaIntro, EternaCity_Gym_Text_GardeniaDefeat, EternaCity_Gym_EventScript_GardeniaDefeated, NO_MUSIC
	goto_if_unset FLAG_SN_RECEIVED_TM_GIGA_DRAIN, EternaCity_Gym_EventScript_GiveTM
	msgbox EternaCity_Gym_Text_GardeniaPost, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_Text_GardeniaPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yup! If there's one thing I can tell\n"
	.string "about you, it's this!\p"
	.string "You and your Pokémon are gonna get\n"
	.string "even tougher, and I mean seriously!$"

EternaCity_Gym_EventScript_GiveTM::
	msgbox EternaCity_Gym_Text_GiveTM, MSGBOX_DEFAULT
	giveitem ITEM_TM86
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_TM_GIGA_DRAIN
	msgbox EternaCity_Gym_Text_TMInfo, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_Text_TMInfo::
	.string "That TM86 contains the move GRASS\n"
	.string "KNOT.\p"
	.string "It's one of my favorite moves.\p"
	.string "The heavier the foe, the more damage\n"
	.string "this move will cause.$"

EternaCity_Gym_Text_GiveTM::
	.string "With the Forest badge, your Pokémon\n"
	.string "can use the hidden move CUT outside\p"
	.string "of battle.\p"
	.string "I've also got something else. It's a\n"
	.string "gift from me!$"

EternaCity_Gym_EventScript_GardeniaDefeated::
	message EternaCity_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE2_GET
	setvar VAR_SN_SINNOH_STORY, 27
	goto EternaCity_Gym_EventScript_GiveTM
	end

EternaCity_Gym_Text_ReceivedBadge::
	.string "{PLAYER} received the Forest badge\n"
	.string "from Gardenia!$"

EternaCity_Gym_Text_GardeniaDefeat::
	.string "I might've said it before, but you're\n"
	.string "really tough!\p"
	.string "Wasn't it hard for you to raise your\n"
	.string "Pokémon to be so good?\p"
	.string "I guess that's a measure of how much\n"
	.string "you love your Pokémon.\p"
	.string "In recognition of that, I proudly grant\n"
	.string "you this!$"

EternaCity_Gym_Text_GardeniaIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You kept me waiting!\p"
	.string "I'm Eterna's gym leader, Gardenia, the\n"
	.string "Grass-type master!\p"
	.string "When I first saw you, I was convinced\n"
	.string "you'd find your way to me.\p"
	.string "My hunch was right on the money. You\n"
	.string "have a winning aura about you.\p"
	.string "So, anyway, this will be fun. Let's have\n"
	.string "our battle!$"

EternaCity_Gym_EventScript_SNRematch::
	lock
	faceplayer
	msgbox EternaCity_Gym_EventScript_SNRematch_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaCity_Gym_EventScript_SNRematch_No
	msgbox EternaCity_Gym_EventScript_SNRematch_Go, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISAIAH_5_SINNOH, EternaCity_Gym_EventScript_SNRematch_Defeat
	msgbox EternaCity_Gym_EventScript_SNRematch_After, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_EventScript_SNRematch_After::
	.string "That was a great battle! Come back\n"
	.string "anytime for another match!$"

EternaCity_Gym_EventScript_SNRematch_Defeat::
	.string "Amazing… You really are the CHAMPION!$"

EternaCity_Gym_EventScript_SNRematch_Go::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Then I won't hold back this time!$"

EternaCity_Gym_EventScript_SNRematch_No::
	msgbox EternaCity_Gym_EventScript_SNRematch_NoT, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_EventScript_SNRematch_NoT::
	.string "Come back whenever you're ready!$"

EternaCity_Gym_EventScript_SNRematch_Ask::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You became the champion!\n"
	.string "Welcome back!\p"
	.string "I've been training even harder since\n"
	.string "our last battle.\p"
	.string "Will you battle me again?$"

EternaCity_Gym_EventScript_Guide::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_BADGE2_GET, EternaCity_Gym_EventScript_GuideWon
	msgbox EternaCity_Gym_Text_Guide, MSGBOX_DEFAULT
	msgbox EternaCity_Gym_Text_SNGuideInfo, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_Text_SNGuideInfo::
	.string "Let me tell you about this gym!\p"
	.string "The gym leader is Gardenia, the\n"
	.string "Grass-Type Lover. Her gym is a big\l"
	.string "greenhouse of glass and iron.\p"
	.string "She uses Grass-type Pokémon like\n"
	.string "Turtwig, Cherrim and Roserade.\p"
	.string "Grass types are weak to Fire, Flying,\n"
	.string "Ice, Poison and Bug moves!\p"
	.string "Gardenia's garden is behind a gate\n"
	.string "north of the central clearing.\p"
	.string "It only opens once you've beaten\n"
	.string "her three gardeners.\p"
	.string "Each one tends a different corner:\n"
	.string "The Red roses by the white bench,\l"
	.string "the tall YELLOW sunflowers, and the\l"
	.string "Blue flowers around the lily pond.\p"
	.string "The notice in the clearing tells you\n"
	.string "where to look.$"

EternaCity_Gym_Text_Guide::
	.string "Hey, there! How's it going,\n"
	.string "champion?\p"
	.string "I'm the gym guide! I help out trainers\n"
	.string "who come to challenge the gym leader.$"

EternaCity_Gym_EventScript_GuideWon::
	msgbox EternaCity_Gym_Text_GuideWon, MSGBOX_DEFAULT
	release
	end

EternaCity_Gym_Text_GuideWon::
	.string "Oh! {PLAYER}! You've beaten the gym\n"
	.string "leader!\p"
	.string "Your Pokémon look much tougher than\n"
	.string "when they went in, too!\p"
	.string "At least that's how I see it!$"

EternaCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_SINNOH_BADGE2_GET, EternaCity_Gym_EventScript_GymStatuePostVictory
	msgbox EternaCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

EternaCity_Gym_Text_GymStatue::
	.string "Eterna City POKéMON GYM\n"
	.string "Leader: Gardenia\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas$"

EternaCity_Gym_EventScript_GymStatuePostVictory::
	msgbox EternaCity_Gym_Text_GymStatuePlayerWon, MSGBOX_DEFAULT
	releaseall
	end

EternaCity_Gym_Text_GymStatuePlayerWon::
	.string "Eterna City POKéMON GYM\n"
	.string "Leader: Gardenia\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas, {PLAYER}$"

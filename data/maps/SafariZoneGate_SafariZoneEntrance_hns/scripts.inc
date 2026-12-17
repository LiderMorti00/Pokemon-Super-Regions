SafariZoneGate_SafariZoneEntrance_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_JohtoSafari_OnFrame
	.byte 0


SafariZoneGate_SafariZoneEntrance_Text_Baoba::
	.string "Hi {PLAYER}!\p"
	.string "How are you enjoying the SAFARI\n"
	.string "ZONE?$"

SE_J_SafariZoneGate_SafariZoneEntrance_hns_SafariZoneGate_SafariZoneEntrance_EventScript_Baoba::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Baoba, MSGBOX_NPC
	end

SafariZoneGate_SafariZoneEntrance_EventScript_WelcomeAttendant::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Welcome, MSGBOX_NPC
	end

SafariZoneGate_SafariZoneEntrance_Text_Welcome:
	.string "Welcome to Johto's Safari Zone!\p"
	.string "There are six habitats here. Look\n"
	.string "around to find different Pokémon\l"
	.string "in the grass and water.$"

SafariZoneGate_SafariZoneEntrance_EventScript_Boy::
	lock
	faceplayer
	checkitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, TRUE, SafariZoneGate_SafariZoneEntrance_EventScript_BoyExplain
	msgbox SafariZoneGate_SafariZoneEntrance_Text_BoyGiveCase, MSGBOX_DEFAULT
	giveitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
SafariZoneGate_SafariZoneEntrance_EventScript_BoyExplain:
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Boy, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_Text_BoyGiveCase:
	.string "Here, you seem like you need this.$"

SafariZoneGate_SafariZoneEntrance_Text_Boy:
	.string "Have you read the charts on the wall?\p"
	.string "One explains the Safari Game, and\n"
	.string "the other gives catching tips.$"

SE_J_SafariZoneGate_SafariZoneEntrance_hns_SafariZoneGate_SafariZoneEntrance_EventScript_Chart1::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Rules, MSGBOX_SIGN
	end

SE_J_SafariZoneGate_SafariZoneEntrance_hns_SafariZoneGate_SafariZoneEntrance_EventScript_Chart2::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_CatchingTips, MSGBOX_SIGN
	end

SafariZoneGate_SafariZoneEntrance_Text_Rules:
	.string "Safari Game Rules\p"
	.string "Entry costs ¥500. Each game gives\n"
	.string "you 30 Safari Balls and 500 steps.\p"
	.string "The game ends when you run out of\n"
	.string "Safari Balls or steps.$"

SafariZoneGate_SafariZoneEntrance_Text_CatchingTips:
	.string "Safari Catching Tips\p"
	.string "Throw a Pokéblock the Pokémon\n"
	.string "likes to make it less likely to flee.\p"
	.string "Going closer makes them easier to\n"
	.string "catch, but more likely to flee.$"

SafariZoneGate_SafariZoneEntrance_EventScript_Engineer::
	lock
	faceplayer
	msgbox SafariZoneGate_SafariZoneEntrance_Text_Engineer, MSGBOX_DEFAULT
	closemessage
	release
	end

SafariZoneGate_SafariZoneEntrance_Text_Engineer::
	.string "Sorry trainer, this area is still\n"
	.string "under construction. Check back\l"
	.string "later!$"

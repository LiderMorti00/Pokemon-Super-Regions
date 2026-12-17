Route218_East_sinnoh_MapScripts::
	.byte 0


Route218_East_EventScript_PtNpc1::
	msgbox Route218_East_Text_PtNpc1, MSGBOX_NPC
	end

Route218_East_Text_PtNpc1::
	.string "Boy… I sure am thirsty…$"

Route218_East_EventScript_SNFisher_Done::
	msgbox Route218_East_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end

Route218_East_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_OLD_ROD, Route218_East_EventScript_SNFisher_Done
	checkitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, TRUE, Route218_East_EventScript_SNFisher_Done
	msgbox Route218_East_EventScript_SNFisher_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route218_East_EventScript_SNFisher_Done
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_OLD_ROD
	goto Route218_East_EventScript_SNFisher_Done

Route218_East_EventScript_SNFisher_Ask::
	.string "Yes, sir! An OLD ROD is a good thing!\p"
	.string "You think so too, am I right?$"

Route218_East_EventScript_SNFisher_After::
	.string "First, you face any body of water, then\n"
	.string "you use your fishing rod.\p"
	.string "Next, you focus! If a Pokémon bites,\n"
	.string "“!” appears.\p"
	.string "That's your cue to reel it in!$"

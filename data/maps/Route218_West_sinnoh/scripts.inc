Route218_West_sinnoh_MapScripts::
	.byte 0


Route218_West_EventScript_PtNpc1::
	msgbox Route218_West_Text_PtNpc1, MSGBOX_NPC
	end

Route218_West_Text_PtNpc1::
	.string "Route 218 up ahead is a great fishing\n"
	.string "hole that's almost unknown to people.$"

Route218_West_EventScript_Scientist::
	msgbox Route218_West_Text_Scientist, MSGBOX_NPC
	end

Route218_West_EventScript_ScientistCounter::
	goto_if_set FLAG_SN_R218_SCIENTIST_DONE, Route218_West_EventScript_End
	lockall
	msgbox Route218_West_Text_Scientist, MSGBOX_DEFAULT
	releaseall
	end

Route218_West_EventScript_End::
	end

Route218_West_Text_Scientist::
	.string "I'm studying the Pokémon that\n"
	.string "live in the waters of Route 218.\p"
	.string "The species you find can depend\n"
	.string "on how you fish.$"

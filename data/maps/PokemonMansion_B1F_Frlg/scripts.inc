@ Super Emerald: Pokémon Mansion Hotel, basement. Kitchens, storerooms and staff room.
@ Victini (static, se_dexfill.inc) lives in the back storeroom; the staff talk about it.
PokemonMansion_B1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RegionsKanto_Mansion_OnTransition
	.byte 0

PokemonMansion_B1F_EventScript_Statue::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_B1F_EventScript_Statue_BeforeReconstruction
	msgbox PokemonMansion_B1F_Text_Crates, MSGBOX_SIGN
	end

PokemonMansion_B1F_EventScript_DiarySep1st::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, RegionsKanto_EventScript_MansionSpareKey
	msgbox PokemonMansion_B1F_Text_Roster, MSGBOX_SIGN
	end

PokemonMansion_B1F_EventScript_Cook::
	msgbox PokemonMansion_B1F_Text_Cook, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_Chef::
	msgbox PokemonMansion_B1F_Text_Chef, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_Cook2::
	msgbox PokemonMansion_B1F_Text_Cook2, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_Porter::
	msgbox PokemonMansion_B1F_Text_Porter, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_Maid::
	msgbox PokemonMansion_B1F_Text_Maid, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_WaitressBreak::
	msgbox PokemonMansion_B1F_Text_WaitressBreak, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_WaiterBreak::
	msgbox PokemonMansion_B1F_Text_WaiterBreak, MSGBOX_NPC
	end

PokemonMansion_B1F_EventScript_CookVictini::
	lock
	faceplayer
	goto_if_set FLAG_SE_LEG_VICTINI, PokemonMansion_B1F_EventScript_CookVictiniGone
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, PokemonMansion_B1F_EventScript_CookBeforeVictini
	msgbox PokemonMansion_B1F_Text_CookVictini, MSGBOX_DEFAULT
	release
	end

PokemonMansion_B1F_EventScript_CookBeforeVictini::
	msgbox PokemonMansion_B1F_Text_CookBeforeVictini, MSGBOX_DEFAULT
	release
	end

PokemonMansion_B1F_EventScript_CookVictiniGone::
	msgbox PokemonMansion_B1F_Text_CookVictiniGone, MSGBOX_DEFAULT
	release
	end

PokemonMansion_B1F_Text_Crates::
	.string "Crates of fruit, flour and bottles\n"
	.string "of Moomoo Milk.$"

PokemonMansion_B1F_Text_Roster::
	.string "It's the staff roster.\p"
	.string "“Kitchen: 5 a.m. Dining room: 7 a.m.\n"
	.string "Do NOT leave sweets in storage.”$"

PokemonMansion_B1F_Text_Cook::
	.string "Breakfast for eighty guests…\n"
	.string "I need more Tauros-sized pans!$"

PokemonMansion_B1F_Text_Chef::
	.string "I'm the head chef. Our Lava Cookies\n"
	.string "are famous all over Kanto.\p"
	.string "The secret? A pinch of salt from\n"
	.string "the volcano. Don't tell anyone!$"

PokemonMansion_B1F_Text_Cook2::
	.string "Stew's ready! Out of the way, out\n"
	.string "of the way!$"

PokemonMansion_B1F_Text_Porter::
	.string "This storeroom has everything the\n"
	.string "hotel needs, from sheets to soap.$"

PokemonMansion_B1F_Text_Maid::
	.string "We wash the guests' sheets down\n"
	.string "here. The laundry never stops!$"

PokemonMansion_B1F_Text_WaitressBreak::
	.string "Five minutes of rest… The dining\n"
	.string "room upstairs is packed today.$"

PokemonMansion_B1F_Text_WaiterBreak::
	.string "Madam Agatha pays well and feeds us\n"
	.string "better. Best job on the island!$"

PokemonMansion_B1F_Text_CookVictini::
	.string "Macarons keep vanishing from the\n"
	.string "back storeroom.\p"
	.string "All we find are tiny crumbs and a\n"
	.string "warm feeling, like after a win.\p"
	.string "Madam Agatha says it's a good-luck\n"
	.string "guest. Go and see, if you like.$"

PokemonMansion_B1F_Text_CookBeforeVictini::
	.string "I'm making macarons for the guests.\n"
	.string "They always go fast upstairs!$"

PokemonMansion_B1F_Text_CookVictiniGone::
	.string "No more missing macarons since you\n"
	.string "met our little guest.\p"
	.string "I miss it a bit, to be honest.$"

PokemonMansion_B1F_EventScript_Statue_BeforeReconstruction::
	msgbox PokemonMansion_B1F_EventScript_Statue_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_B1F_EventScript_Statue_BeforeReconstruction_Text:
	.string "The crates are empty. Someone took\n"
	.string "their contents before leaving.$"

RegionsKanto_EventScript_MansionSpareKey::
	lockall
	goto_if_set FLAG_HIDE_POKEMON_MANSION_B1F_SECRET_KEY, RegionsKanto_EventScript_MansionRegisterEmpty
	msgbox RegionsKanto_Text_MansionSpareKey, MSGBOX_DEFAULT
	giveitem ITEM_SECRET_KEY
	goto_if_eq VAR_RESULT, FALSE, RegionsKanto_EventScript_MansionSpareKeyDone
	setflag FLAG_HIDE_POKEMON_MANSION_B1F_SECRET_KEY
RegionsKanto_EventScript_MansionSpareKeyDone::
	releaseall
	end

RegionsKanto_EventScript_MansionRegisterEmpty::
	msgbox RegionsKanto_Text_MansionRegisterEmpty, MSGBOX_DEFAULT
	releaseall
	end

RegionsKanto_Text_MansionSpareKey:
	.string "A key is tied to the old storage\n"
	.string "register. The tag reads “GYM.”$"

RegionsKanto_Text_MansionRegisterEmpty:
	.string "The storage register is open to\n"
	.string "the entry for the Gym's spare key.$"

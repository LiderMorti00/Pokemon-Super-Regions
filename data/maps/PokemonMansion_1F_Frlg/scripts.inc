@ Super Emerald: the Pokémon Mansion is now the Pokémon Mansion Hotel, run by Agatha.
@ Ground floor: lobby, halls and the great dining room full of guests from all over the world.
PokemonMansion_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonMansion_1F_OnTransition
	.byte 0

PokemonMansion_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_POKEMON_MANSION_1F
	call RegionsKanto_EventScript_StyleMansion
	end

PokemonMansion_1F_EventScript_Statue::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_1F_EventScript_Statue_BeforeReconstruction
	msgbox PokemonMansion_1F_Text_Plaque, MSGBOX_SIGN
	end

PokemonMansion_1F_EventScript_Bellhop::
	msgbox PokemonMansion_1F_Text_Bellhop, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestKalos::
	msgbox PokemonMansion_1F_Text_GuestKalos, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestHistory::
	msgbox PokemonMansion_1F_Text_GuestHistory, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestFood::
	msgbox PokemonMansion_1F_Text_GuestFood, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestAlola::
	msgbox PokemonMansion_1F_Text_GuestAlola, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestGirl::
	msgbox PokemonMansion_1F_Text_GuestGirl, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestMom::
	msgbox PokemonMansion_1F_Text_GuestMom, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestGalar::
	msgbox PokemonMansion_1F_Text_GuestGalar, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestVolcano::
	msgbox PokemonMansion_1F_Text_GuestVolcano, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_Waitress::
	msgbox PokemonMansion_1F_Text_Waitress, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_Waiter::
	msgbox PokemonMansion_1F_Text_Waiter, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestJohto::
	msgbox PokemonMansion_1F_Text_GuestJohto, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestSinnoh::
	msgbox PokemonMansion_1F_Text_GuestSinnoh, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestPaldea::
	msgbox PokemonMansion_1F_Text_GuestPaldea, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_GuestUnova::
	msgbox PokemonMansion_1F_Text_GuestUnova, MSGBOX_NPC
	end

PokemonMansion_1F_EventScript_Maid::
	msgbox PokemonMansion_1F_Text_Maid, MSGBOX_NPC
	end

PokemonMansion_1F_Text_Plaque::
	.string "Pokémon Mansion Hotel\p"
	.string "“Rebuilt from the ashes, stone by\n"
	.string "stone, by the people of Cinnabar.”$"

PokemonMansion_1F_Text_Bellhop::
	.string "Welcome to the Pokémon Mansion\n"
	.string "Hotel!\p"
	.string "The dining room is on your left.\n"
	.string "The guest rooms are upstairs.\p"
	.string "Our manager, Madam Agatha, lives on\n"
	.string "the top floor.$"

PokemonMansion_1F_Text_GuestKalos::
	.string "I came all the way from Kalos.\p"
	.string "A mansion rebuilt as a hotel on a\n"
	.string "volcano island… Magnifique!$"

PokemonMansion_1F_Text_GuestHistory::
	.string "Before the eruption, this place\n"
	.string "was a ruin full of scary stories.\p"
	.string "Now look at it! Fresh flowers and\n"
	.string "warm soup.$"

PokemonMansion_1F_Text_GuestFood::
	.string "The chef makes Lava Cookies with\n"
	.string "real volcanic salt.\p"
	.string "I've had six. I regret nothing.$"

PokemonMansion_1F_Text_GuestAlola::
	.string "I flew in from Alola for the hot\n"
	.string "springs of Cinnabar.\p"
	.string "It feels like home, but with more\n"
	.string "fire Pokémon.$"

PokemonMansion_1F_Text_GuestGirl::
	.string "Mommy says the hotel has a ghost!\p"
	.string "But it's the nice lady upstairs.\n"
	.string "She has lots of Gengar.$"

PokemonMansion_1F_Text_GuestMom::
	.string "The manager used to be one of the\n"
	.string "Elite Four.\p"
	.string "My daughter thinks she's a ghost.\n"
	.string "I hope she doesn't hear that…$"

PokemonMansion_1F_Text_GuestGalar::
	.string "I'm from Galar. I came for the\n"
	.string "afternoon tea.\p"
	.string "It's almost as good as at home.\n"
	.string "Almost.$"

PokemonMansion_1F_Text_GuestVolcano::
	.string "I lived on Cinnabar when the\n"
	.string "volcano erupted.\p"
	.string "When Agatha bought the old ruin,\n"
	.string "the whole island came to help.\p"
	.string "Now tourists come from all over\n"
	.string "the world. We're very proud.$"

PokemonMansion_1F_Text_Waitress::
	.string "Today's special is Magby curry!\n"
	.string "Don't worry, there's no Magby in it.$"

PokemonMansion_1F_Text_Waiter::
	.string "Excuse me, coming through!\p"
	.string "The dining room is full every day\n"
	.string "since the reopening.$"

PokemonMansion_1F_Text_GuestJohto::
	.string "I'm from Goldenrod City.\p"
	.string "My friends said the rooms upstairs\n"
	.string "have a view of the volcano!$"

PokemonMansion_1F_Text_GuestSinnoh::
	.string "I came from Sinnoh by boat.\p"
	.string "The guests on the terraces love\n"
	.string "battling. Be careful up there!$"

PokemonMansion_1F_Text_GuestPaldea::
	.string "This is my third trip from Paldea.\p"
	.string "Every time I come back, the island\n"
	.string "looks a little more alive.$"

PokemonMansion_1F_Text_GuestUnova::
	.string "In Unova we have tall buildings,\n"
	.string "but nothing with this much history.$"

PokemonMansion_1F_Text_Maid::
	.string "Madam Agatha wants every corner to\n"
	.string "shine. Not one speck of ash!$"

RegionsKanto_Mansion_OnTransition::
	call RegionsKanto_EventScript_StyleMansion
	end

RegionsKanto_EventScript_StyleMansion::
	goto_if_ne VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, Common_EventScript_NopReturn
	setflag FLAG_REGIONS_HIDE_MANSION_HOTEL_STAFF
	setweather WEATHER_SHADE
	return

PokemonMansion_1F_EventScript_Statue_BeforeReconstruction::
	msgbox PokemonMansion_1F_EventScript_Statue_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_1F_EventScript_Statue_BeforeReconstruction_Text:
	.string "An old evacuation notice.\p"
	.string "“Return the Gym spare key to the\n"
	.string "basement storage register.”$"

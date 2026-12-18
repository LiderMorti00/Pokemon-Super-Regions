@ Super Emerald: Pokémon Mansion Hotel, top floor. The gallery, the great hall with the book of the
@ rebuilding, and the room of the manager, Agatha (optional battle, ghost team).
PokemonMansion_3F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RegionsKanto_Mansion_OnTransition
	.byte 0

PokemonMansion_3F_EventScript_Statue::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_3F_EventScript_Statue_BeforeReconstruction
	msgbox PokemonMansion_3F_Text_Portrait, MSGBOX_SIGN
	end

PokemonMansion_3F_EventScript_DiaryFeb6th::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_3F_EventScript_DiaryFeb6th_BeforeReconstruction
	msgbox PokemonMansion_3F_Text_Book1, MSGBOX_SIGN
	msgbox PokemonMansion_3F_Text_Book2, MSGBOX_SIGN
	msgbox PokemonMansion_3F_Text_Book3, MSGBOX_SIGN
	end

PokemonMansion_3F_EventScript_Agatha::
	lock
	faceplayer
	goto_if_defeated TRAINER_AGATHA_HOTEL, PokemonMansion_3F_EventScript_AgathaAfter
	msgbox PokemonMansion_3F_Text_AgathaStory, MSGBOX_DEFAULT
	msgbox PokemonMansion_3F_Text_AgathaAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PokemonMansion_3F_EventScript_AgathaDecline
	msgbox PokemonMansion_3F_Text_AgathaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_AGATHA_HOTEL, PokemonMansion_3F_Text_AgathaDefeat
	msgbox PokemonMansion_3F_Text_AgathaPostBattle, MSGBOX_DEFAULT
	goto PokemonMansion_3F_EventScript_AgathaCellarNews

PokemonMansion_3F_EventScript_AgathaDecline::
	msgbox PokemonMansion_3F_Text_AgathaDecline, MSGBOX_DEFAULT
	release
	end

PokemonMansion_3F_EventScript_AgathaAfter::
	msgbox PokemonMansion_3F_Text_AgathaAfter, MSGBOX_DEFAULT

PokemonMansion_3F_EventScript_AgathaCellarNews::
	goto_if_set FLAG_SE_LEG_VICTINI, PokemonMansion_3F_EventScript_AgathaVictiniCaught
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, PokemonMansion_3F_EventScript_AgathaDone
	msgbox PokemonMansion_3F_Text_AgathaVictiniHint, MSGBOX_DEFAULT
	goto PokemonMansion_3F_EventScript_AgathaDone

PokemonMansion_3F_EventScript_AgathaVictiniCaught::
	msgbox PokemonMansion_3F_Text_AgathaVictiniCaught, MSGBOX_DEFAULT

PokemonMansion_3F_EventScript_AgathaDone::
	release
	end

PokemonMansion_3F_EventScript_AgathaMaid::
	msgbox PokemonMansion_3F_Text_AgathaMaid, MSGBOX_NPC
	end

PokemonMansion_3F_EventScript_Reader::
	msgbox PokemonMansion_3F_Text_Reader, MSGBOX_NPC
	end

PokemonMansion_3F_EventScript_Reader2::
	msgbox PokemonMansion_3F_Text_Reader2, MSGBOX_NPC
	end

PokemonMansion_3F_EventScript_Painter::
	msgbox PokemonMansion_3F_Text_Painter, MSGBOX_NPC
	end

PokemonMansion_3F_EventScript_GalleryOldMan::
	msgbox PokemonMansion_3F_Text_GalleryOldMan, MSGBOX_NPC
	end

PokemonMansion_3F_EventScript_Maid::
	msgbox PokemonMansion_3F_Text_Maid, MSGBOX_NPC
	end

PokemonMansion_3F_Text_Portrait::
	.string "A portrait of the mansion's first\n"
	.string "owner, smiling at the new hotel.$"

PokemonMansion_3F_Text_Book1::
	.string "“The Rebirth of the Mansion”\p"
	.string "When the volcano erupted, the old\n"
	.string "Pokémon Mansion was left in ruins\l"
	.string "and Cinnabar lost its homes.\p"
	.string "A woman came to the island: Agatha,\n"
	.string "who had just left the Elite Four.$"

PokemonMansion_3F_Text_Book2::
	.string "She walked through the ruins and\n"
	.string "met the mansion's old owner.\p"
	.string "He told her of the house's happy\n"
	.string "years, before the dark ones.\p"
	.string "Agatha bought the ruin and said,\n"
	.string "“A house with ghosts needs life.”\p"
	.string "The rebuilding of Cinnabar began\n"
	.string "here, with this house.$"

PokemonMansion_3F_Text_Book3::
	.string "The islanders, the old owner and\n"
	.string "Agatha's ghost Pokémon worked side\l"
	.string "by side for many seasons.\p"
	.string "The Pokémon Mansion Hotel opened\n"
	.string "on a sunny spring morning.\p"
	.string "Since then, visitors from all over\n"
	.string "the world come to Cinnabar.\p"
	.string "And the island is more alive than\n"
	.string "it has ever been.$"

PokemonMansion_3F_Text_AgathaStory::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hmm? A visitor in my room?\p"
	.string "I'm Agatha, the manager of this\n"
	.string "hotel. I left the Elite Four.\p"
	.string "When I came to Cinnabar after the\n"
	.string "eruption, I saw this mansion in\l"
	.string "ruins.\p"
	.string "I spoke with its old owner, and I\n"
	.string "decided to help rebuild the island,\l"
	.string "starting with this house.\p"
	.string "A ghost lady running a hotel full\n"
	.string "of life. Funny, isn't it?$"

PokemonMansion_3F_Text_AgathaAsk::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My ghosts still need some exercise.\n"
	.string "Will you battle this old lady?$"

PokemonMansion_3F_Text_AgathaIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hah! I may be retired, but I'm no\n"
	.string "soft old grandma!\p"
	.string "Let me show you what my ghosts do\n"
	.string "when the guests are asleep!$"

PokemonMansion_3F_Text_AgathaDecline::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Scared of ghosts? Come back when\n"
	.string "you've grown a spine.$"

PokemonMansion_3F_Text_AgathaDefeat::
	.string "Hohoho! You're a special one!$"

PokemonMansion_3F_Text_AgathaPostBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was the most fun I've had\n"
	.string "since we laid the last brick.$"

PokemonMansion_3F_Text_AgathaVictiniHint::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} By the way, a little guest lives in\n"
	.string "our cellar, and nobody checked it in.\p"
	.string "It appeared while we rebuilt. Since\n"
	.string "then, everything has gone well.\p"
	.string "They say it's a Pokémon that brings\n"
	.string "victory. Go and say hello.$"

PokemonMansion_3F_Text_AgathaAfter::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The guests love you, you\n"
	.string "know. Stay as long as you like.$"

PokemonMansion_3F_Text_AgathaVictiniCaught::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Agatha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take good care of our little guest.\n"
	.string "You're both welcome here anytime.$"

PokemonMansion_3F_Text_AgathaMaid::
	.string "Madam Agatha's room is just here.\p"
	.string "She looks scary, but she bakes the\n"
	.string "staff a cake every Sunday.$"

PokemonMansion_3F_Text_Reader::
	.string "This book tells how the hotel was\n"
	.string "built. Read it, it's on the table.$"

PokemonMansion_3F_Text_Reader2::
	.string "The great hall is my favorite room.\n"
	.string "It's so quiet up here.$"

PokemonMansion_3F_Text_Painter::
	.string "I'm painting the sea from this\n"
	.string "window. The light is perfect.$"

PokemonMansion_3F_Text_GalleryOldMan::
	.string "I was the owner of this mansion.\p"
	.string "When Agatha came, I gave her the\n"
	.string "keys and a box of old memories.\p"
	.string "I still live here. Best room in\n"
	.string "the house, free of charge!$"

PokemonMansion_3F_Text_Maid::
	.string "The gallery windows face the sea.\n"
	.string "Guests come up here at sunset.$"

PokemonMansion_3F_EventScript_Statue_BeforeReconstruction::
	msgbox PokemonMansion_3F_EventScript_Statue_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_3F_EventScript_Statue_BeforeReconstruction_Text:
	.string "Smoke has blackened the portrait.\n"
	.string "Only the frame still has color.$"

PokemonMansion_3F_EventScript_DiaryFeb6th_BeforeReconstruction::
	msgbox PokemonMansion_3F_EventScript_DiaryFeb6th_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_3F_EventScript_DiaryFeb6th_BeforeReconstruction_Text:
	.string "There are field notes in the book.\p"
	.string "The pages about the lower floors\n"
	.string "are too badly burned to read.$"

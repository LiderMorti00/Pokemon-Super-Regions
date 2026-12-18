@ Super Emerald: Pokémon Mansion Hotel, first floor. Guest rooms and two terraces where guests
@ challenge the player: different guests from different regions each day.
PokemonMansion_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RegionsKanto_Mansion_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_2F_OnLoad
	.byte 0

PokemonMansion_2F_EventScript_Statue::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_2F_EventScript_Statue_BeforeReconstruction
	msgbox PokemonMansion_2F_Text_Vase, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly5th::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_2F_EventScript_DiaryJuly5th_BeforeReconstruction
	msgbox PokemonMansion_2F_Text_GuestBook, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly10th::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, PokemonMansion_2F_EventScript_DiaryJuly10th_BeforeReconstruction
	msgbox PokemonMansion_2F_Text_Postcard, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_GuestBoy::
	msgbox PokemonMansion_2F_Text_GuestBoy, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_GuestGrandma::
	msgbox PokemonMansion_2F_Text_GuestGrandma, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_GuestPhotographer::
	msgbox PokemonMansion_2F_Text_GuestPhotographer, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_GuestTrainer::
	msgbox PokemonMansion_2F_Text_GuestTrainer, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_GuestScientist::
	msgbox PokemonMansion_2F_Text_GuestScientist, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_GuestHoneymoon::
	msgbox PokemonMansion_2F_Text_GuestHoneymoon, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_Maid::
	msgbox PokemonMansion_2F_Text_Maid, MSGBOX_NPC
	end

PokemonMansion_2F_EventScript_Maid2::
	msgbox PokemonMansion_2F_Text_Maid2, MSGBOX_NPC
	end

@ Used by data/scripts/pokemon_mansion.inc (the old secret switch, no longer placed on any map).
PokemonMansion_Text_PressSecretSwitch::
	.string "A secret switch!\p"
	.string "Press it?$"

PokemonMansion_Text_WhoWouldnt::
	.string "Who wouldn't?$"

PokemonMansion_Text_NotQuiteYet::
	.string "Not quite yet!$"

PokemonMansion_2F_Text_Vase::
	.string "A vase of fresh flowers from the\n"
	.string "island's gardens.$"

PokemonMansion_2F_Text_GuestBook::
	.string "It's the guest book.\p"
	.string "“Wonderful stay! The ghosts were\n"
	.string "very polite.” - A guest from Johto$"

PokemonMansion_2F_Text_Postcard::
	.string "A postcard on the desk.\p"
	.string "“Dear Mom, the volcano is asleep\n"
	.string "and so am I. Love, Jun.”$"

PokemonMansion_2F_Text_GuestBoy::
	.string "My room has a bed AND a desk!\n"
	.string "This is the best trip ever!$"

PokemonMansion_2F_Text_GuestGrandma::
	.string "I stayed here when it was still a\n"
	.string "mansion, sixty years ago.\p"
	.string "The rooms are even nicer now.$"

PokemonMansion_2F_Text_GuestPhotographer::
	.string "From this window I can photograph\n"
	.string "the volcano at sunset.$"

PokemonMansion_2F_Text_GuestTrainer::
	.string "I'm resting before the Cinnabar\n"
	.string "Gym. Blaine's quizzes are tough!$"

PokemonMansion_2F_Text_GuestScientist::
	.string "I used to work in a lab on this\n"
	.string "island, before the eruption.\p"
	.string "I'm glad the place has a happier\n"
	.string "story now.$"

PokemonMansion_2F_Text_GuestHoneymoon::
	.string "We're on our honeymoon!\p"
	.string "The terraces are so romantic…\n"
	.string "until someone challenges you.$"

PokemonMansion_2F_Text_Maid::
	.string "Room service! Oh, sorry, you're not\n"
	.string "a guest. Enjoy your visit!$"

PokemonMansion_2F_Text_Maid2::
	.string "The terraces are for guests who\n"
	.string "love battling. Watch your step!$"

@ Terrace guests: five of the 24 hotel guests each day (src/se_hotel.c), once a day each.
PokemonMansion_2F_OnLoad::
	goto_if_eq VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, RegionsKanto_Mansion2F_NoGuests
	special SE_HotelSelectGuests
RegionsKanto_Mansion2F_NoGuests::
	end

PokemonMansion_2F_EventScript_GuestSlot0::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_1
	setvar VAR_0x8009, 0
	goto PokemonMansion_2F_EventScript_Guest

PokemonMansion_2F_EventScript_GuestSlot1::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_2
	setvar VAR_0x8009, 1
	goto PokemonMansion_2F_EventScript_Guest

PokemonMansion_2F_EventScript_GuestSlot2::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_3
	setvar VAR_0x8009, 2
	goto PokemonMansion_2F_EventScript_Guest

PokemonMansion_2F_EventScript_GuestSlot3::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_4
	setvar VAR_0x8009, 3
	goto PokemonMansion_2F_EventScript_Guest

PokemonMansion_2F_EventScript_GuestSlot4::
	lock
	faceplayer
	copyvar VAR_0x8008, VAR_TEMP_5
	setvar VAR_0x8009, 4
	goto PokemonMansion_2F_EventScript_Guest

PokemonMansion_2F_EventScript_Guest::
	goto_if_ne VAR_TEMP_6, VAR_DAYS, PokemonMansion_2F_EventScript_GuestCheckout
	special SE_HotelGuestBattledToday
	switch VAR_0x8008
	case 0, PokemonMansion_2F_EventScript_Guest_CHANNELER_SAKURA
	case 1, PokemonMansion_2F_EventScript_Guest_BLACK_BELT_KENJI
	case 2, PokemonMansion_2F_EventScript_Guest_COOLTRAINER_CLARA
	case 3, PokemonMansion_2F_EventScript_Guest_PICNICKER_HANA
	case 4, PokemonMansion_2F_EventScript_Guest_HIKER_GUNNAR
	case 5, PokemonMansion_2F_EventScript_Guest_SWIMMER_MARINA
	case 6, PokemonMansion_2F_EventScript_Guest_AROMA_LADY_IVY
	case 7, PokemonMansion_2F_EventScript_Guest_PSYCHIC_SELENE
	case 8, PokemonMansion_2F_EventScript_Guest_RUIN_MANIAC_HECTOR
	case 9, PokemonMansion_2F_EventScript_Guest_PAINTER_CARMEN
	case 10, PokemonMansion_2F_EventScript_Guest_ENGINEER_GUS
	case 11, PokemonMansion_2F_EventScript_Guest_RANGER_AVA
	case 12, PokemonMansion_2F_EventScript_Guest_LADY_CAMILLE
	case 13, PokemonMansion_2F_EventScript_Guest_COOLTRAINER_AURELIEN
	case 14, PokemonMansion_2F_EventScript_Guest_BEAUTY_SYLVIE
	case 15, PokemonMansion_2F_EventScript_Guest_BEAUTY_MALIA
	case 16, PokemonMansion_2F_EventScript_Guest_SWIMMER_KAI
	case 17, PokemonMansion_2F_EventScript_Guest_CAMPER_KEONI
	case 18, PokemonMansion_2F_EventScript_Guest_GENTLEMAN_ALISTAIR
	case 19, PokemonMansion_2F_EventScript_Guest_PSYCHIC_OLIVER
	case 20, PokemonMansion_2F_EventScript_Guest_SAILOR_NIGEL
	case 21, PokemonMansion_2F_EventScript_Guest_COOLTRAINER_REN
	case 22, PokemonMansion_2F_EventScript_Guest_LASS_NEMI
	case 23, PokemonMansion_2F_EventScript_Guest_SCIENTIST_JACQ
	release
	end

PokemonMansion_2F_EventScript_GuestCheckout::
	msgbox PokemonMansion_2F_Text_GuestCheckout, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_Text_GuestCheckout::
	.string "I'm checking out. Come back to\n"
	.string "this floor to meet today's guests.$"

PokemonMansion_2F_EventScript_Guest_CHANNELER_SAKURA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_CHANNELER_SAKURA
	msgbox PokemonMansion_2F_Text_Intro_CHANNELER_SAKURA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_CHANNELER_SAKURA
	trainerbattle_no_intro TRAINER_CHANNELER_SAKURA, PokemonMansion_2F_Text_Defeat_CHANNELER_SAKURA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_CHANNELER_SAKURA::
	msgbox PokemonMansion_2F_Text_Post_CHANNELER_SAKURA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_BLACK_BELT_KENJI::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_BLACK_BELT_KENJI
	msgbox PokemonMansion_2F_Text_Intro_BLACK_BELT_KENJI, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BLACK_BELT_KENJI
	trainerbattle_no_intro TRAINER_BLACK_BELT_KENJI, PokemonMansion_2F_Text_Defeat_BLACK_BELT_KENJI
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_BLACK_BELT_KENJI::
	msgbox PokemonMansion_2F_Text_Post_BLACK_BELT_KENJI, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_COOLTRAINER_CLARA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_CLARA
	msgbox PokemonMansion_2F_Text_Intro_COOLTRAINER_CLARA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_COOLTRAINER_CLARA
	trainerbattle_no_intro TRAINER_COOLTRAINER_CLARA, PokemonMansion_2F_Text_Defeat_COOLTRAINER_CLARA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_CLARA::
	msgbox PokemonMansion_2F_Text_Post_COOLTRAINER_CLARA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_PICNICKER_HANA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_PICNICKER_HANA
	msgbox PokemonMansion_2F_Text_Intro_PICNICKER_HANA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_PICNICKER_HANA
	trainerbattle_no_intro TRAINER_PICNICKER_HANA, PokemonMansion_2F_Text_Defeat_PICNICKER_HANA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_PICNICKER_HANA::
	msgbox PokemonMansion_2F_Text_Post_PICNICKER_HANA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_HIKER_GUNNAR::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_HIKER_GUNNAR
	msgbox PokemonMansion_2F_Text_Intro_HIKER_GUNNAR, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_HIKER_GUNNAR
	trainerbattle_no_intro TRAINER_HIKER_GUNNAR, PokemonMansion_2F_Text_Defeat_HIKER_GUNNAR
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_HIKER_GUNNAR::
	msgbox PokemonMansion_2F_Text_Post_HIKER_GUNNAR, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_SWIMMER_MARINA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_SWIMMER_MARINA
	msgbox PokemonMansion_2F_Text_Intro_SWIMMER_MARINA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SWIMMER_MARINA
	trainerbattle_no_intro TRAINER_SWIMMER_MARINA, PokemonMansion_2F_Text_Defeat_SWIMMER_MARINA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_SWIMMER_MARINA::
	msgbox PokemonMansion_2F_Text_Post_SWIMMER_MARINA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_AROMA_LADY_IVY::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_AROMA_LADY_IVY
	msgbox PokemonMansion_2F_Text_Intro_AROMA_LADY_IVY, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_AROMA_LADY_IVY
	trainerbattle_no_intro TRAINER_AROMA_LADY_IVY, PokemonMansion_2F_Text_Defeat_AROMA_LADY_IVY
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_AROMA_LADY_IVY::
	msgbox PokemonMansion_2F_Text_Post_AROMA_LADY_IVY, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_PSYCHIC_SELENE::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_PSYCHIC_SELENE
	msgbox PokemonMansion_2F_Text_Intro_PSYCHIC_SELENE, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_PSYCHIC_SELENE
	trainerbattle_no_intro TRAINER_PSYCHIC_SELENE, PokemonMansion_2F_Text_Defeat_PSYCHIC_SELENE
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_PSYCHIC_SELENE::
	msgbox PokemonMansion_2F_Text_Post_PSYCHIC_SELENE, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_RUIN_MANIAC_HECTOR::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_RUIN_MANIAC_HECTOR
	msgbox PokemonMansion_2F_Text_Intro_RUIN_MANIAC_HECTOR, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_RUIN_MANIAC_HECTOR
	trainerbattle_no_intro TRAINER_RUIN_MANIAC_HECTOR, PokemonMansion_2F_Text_Defeat_RUIN_MANIAC_HECTOR
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_RUIN_MANIAC_HECTOR::
	msgbox PokemonMansion_2F_Text_Post_RUIN_MANIAC_HECTOR, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_PAINTER_CARMEN::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_PAINTER_CARMEN
	msgbox PokemonMansion_2F_Text_Intro_PAINTER_CARMEN, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_PAINTER_CARMEN
	trainerbattle_no_intro TRAINER_PAINTER_CARMEN, PokemonMansion_2F_Text_Defeat_PAINTER_CARMEN
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_PAINTER_CARMEN::
	msgbox PokemonMansion_2F_Text_Post_PAINTER_CARMEN, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_ENGINEER_GUS::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_ENGINEER_GUS
	msgbox PokemonMansion_2F_Text_Intro_ENGINEER_GUS, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_ENGINEER_GUS
	trainerbattle_no_intro TRAINER_ENGINEER_GUS, PokemonMansion_2F_Text_Defeat_ENGINEER_GUS
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_ENGINEER_GUS::
	msgbox PokemonMansion_2F_Text_Post_ENGINEER_GUS, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_RANGER_AVA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_RANGER_AVA
	msgbox PokemonMansion_2F_Text_Intro_RANGER_AVA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_RANGER_AVA
	trainerbattle_no_intro TRAINER_RANGER_AVA, PokemonMansion_2F_Text_Defeat_RANGER_AVA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_RANGER_AVA::
	msgbox PokemonMansion_2F_Text_Post_RANGER_AVA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_LADY_CAMILLE::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_LADY_CAMILLE
	msgbox PokemonMansion_2F_Text_Intro_LADY_CAMILLE, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LADY_CAMILLE
	trainerbattle_no_intro TRAINER_LADY_CAMILLE, PokemonMansion_2F_Text_Defeat_LADY_CAMILLE
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_LADY_CAMILLE::
	msgbox PokemonMansion_2F_Text_Post_LADY_CAMILLE, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_COOLTRAINER_AURELIEN::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_AURELIEN
	msgbox PokemonMansion_2F_Text_Intro_COOLTRAINER_AURELIEN, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_COOLTRAINER_AURELIEN
	trainerbattle_no_intro TRAINER_COOLTRAINER_AURELIEN, PokemonMansion_2F_Text_Defeat_COOLTRAINER_AURELIEN
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_AURELIEN::
	msgbox PokemonMansion_2F_Text_Post_COOLTRAINER_AURELIEN, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_BEAUTY_SYLVIE::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_BEAUTY_SYLVIE
	msgbox PokemonMansion_2F_Text_Intro_BEAUTY_SYLVIE, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BEAUTY_SYLVIE
	trainerbattle_no_intro TRAINER_BEAUTY_SYLVIE, PokemonMansion_2F_Text_Defeat_BEAUTY_SYLVIE
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_BEAUTY_SYLVIE::
	msgbox PokemonMansion_2F_Text_Post_BEAUTY_SYLVIE, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_BEAUTY_MALIA::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_BEAUTY_MALIA
	msgbox PokemonMansion_2F_Text_Intro_BEAUTY_MALIA, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BEAUTY_MALIA
	trainerbattle_no_intro TRAINER_BEAUTY_MALIA, PokemonMansion_2F_Text_Defeat_BEAUTY_MALIA
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_BEAUTY_MALIA::
	msgbox PokemonMansion_2F_Text_Post_BEAUTY_MALIA, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_SWIMMER_KAI::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_SWIMMER_KAI
	msgbox PokemonMansion_2F_Text_Intro_SWIMMER_KAI, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SWIMMER_KAI
	trainerbattle_no_intro TRAINER_SWIMMER_KAI, PokemonMansion_2F_Text_Defeat_SWIMMER_KAI
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_SWIMMER_KAI::
	msgbox PokemonMansion_2F_Text_Post_SWIMMER_KAI, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_CAMPER_KEONI::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_CAMPER_KEONI
	msgbox PokemonMansion_2F_Text_Intro_CAMPER_KEONI, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_CAMPER_KEONI
	trainerbattle_no_intro TRAINER_CAMPER_KEONI, PokemonMansion_2F_Text_Defeat_CAMPER_KEONI
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_CAMPER_KEONI::
	msgbox PokemonMansion_2F_Text_Post_CAMPER_KEONI, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_GENTLEMAN_ALISTAIR::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_GENTLEMAN_ALISTAIR
	msgbox PokemonMansion_2F_Text_Intro_GENTLEMAN_ALISTAIR, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_GENTLEMAN_ALISTAIR
	trainerbattle_no_intro TRAINER_GENTLEMAN_ALISTAIR, PokemonMansion_2F_Text_Defeat_GENTLEMAN_ALISTAIR
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_GENTLEMAN_ALISTAIR::
	msgbox PokemonMansion_2F_Text_Post_GENTLEMAN_ALISTAIR, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_PSYCHIC_OLIVER::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_PSYCHIC_OLIVER
	msgbox PokemonMansion_2F_Text_Intro_PSYCHIC_OLIVER, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_PSYCHIC_OLIVER
	trainerbattle_no_intro TRAINER_PSYCHIC_OLIVER, PokemonMansion_2F_Text_Defeat_PSYCHIC_OLIVER
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_PSYCHIC_OLIVER::
	msgbox PokemonMansion_2F_Text_Post_PSYCHIC_OLIVER, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_SAILOR_NIGEL::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_SAILOR_NIGEL
	msgbox PokemonMansion_2F_Text_Intro_SAILOR_NIGEL, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SAILOR_NIGEL
	trainerbattle_no_intro TRAINER_SAILOR_NIGEL, PokemonMansion_2F_Text_Defeat_SAILOR_NIGEL
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_SAILOR_NIGEL::
	msgbox PokemonMansion_2F_Text_Post_SAILOR_NIGEL, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_COOLTRAINER_REN::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_REN
	msgbox PokemonMansion_2F_Text_Intro_COOLTRAINER_REN, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_COOLTRAINER_REN
	trainerbattle_no_intro TRAINER_COOLTRAINER_REN, PokemonMansion_2F_Text_Defeat_COOLTRAINER_REN
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_COOLTRAINER_REN::
	msgbox PokemonMansion_2F_Text_Post_COOLTRAINER_REN, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_LASS_NEMI::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_LASS_NEMI
	msgbox PokemonMansion_2F_Text_Intro_LASS_NEMI, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LASS_NEMI
	trainerbattle_no_intro TRAINER_LASS_NEMI, PokemonMansion_2F_Text_Defeat_LASS_NEMI
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_LASS_NEMI::
	msgbox PokemonMansion_2F_Text_Post_LASS_NEMI, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_EventScript_Guest_SCIENTIST_JACQ::
	goto_if_eq VAR_RESULT, TRUE, PokemonMansion_2F_EventScript_GuestPost_SCIENTIST_JACQ
	msgbox PokemonMansion_2F_Text_Intro_SCIENTIST_JACQ, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SCIENTIST_JACQ
	trainerbattle_no_intro TRAINER_SCIENTIST_JACQ, PokemonMansion_2F_Text_Defeat_SCIENTIST_JACQ
	special SE_HotelGuestSetBattled
PokemonMansion_2F_EventScript_GuestPost_SCIENTIST_JACQ::
	msgbox PokemonMansion_2F_Text_Post_SCIENTIST_JACQ, MSGBOX_DEFAULT
	release
	end

PokemonMansion_2F_Text_Intro_CHANNELER_SAKURA::
	.string "I'm from Ecruteak, the city of\n"
	.string "dancers and old towers.$"

PokemonMansion_2F_Text_Defeat_CHANNELER_SAKURA::
	.string "So graceful… Like a dance!$"

PokemonMansion_2F_Text_Post_CHANNELER_SAKURA::
	.string "Johto's old traditions and this old\n"
	.string "mansion have a lot in common.$"

PokemonMansion_2F_Text_Intro_BLACK_BELT_KENJI::
	.string "I train under the waterfall at\n"
	.string "Cianwood. Hyaah!$"

PokemonMansion_2F_Text_Defeat_BLACK_BELT_KENJI::
	.string "Ugh! My training continues!$"

PokemonMansion_2F_Text_Post_BLACK_BELT_KENJI::
	.string "Even on holiday, a Black Belt\n"
	.string "does a thousand push-ups a day.$"

PokemonMansion_2F_Text_Intro_COOLTRAINER_CLARA::
	.string "I beat Johto's League twice!\n"
	.string "Let's see how you do.$"

PokemonMansion_2F_Text_Defeat_COOLTRAINER_CLARA::
	.string "You've got real talent!$"

PokemonMansion_2F_Text_Post_COOLTRAINER_CLARA::
	.string "My Kingdra loves the sea air\n"
	.string "around Cinnabar.$"

PokemonMansion_2F_Text_Intro_PICNICKER_HANA::
	.string "I came from Hoenn by ferry!\n"
	.string "Let's battle under the sun!$"

PokemonMansion_2F_Text_Defeat_PICNICKER_HANA::
	.string "Oh no, you're so strong!$"

PokemonMansion_2F_Text_Post_PICNICKER_HANA::
	.string "Cinnabar's volcano is like the\n"
	.string "one in Lavaridge. I feel at home.$"

PokemonMansion_2F_Text_Intro_HIKER_GUNNAR::
	.string "I've climbed Mt. Chimney a hundred\n"
	.string "times. This terrace is nothing!$"

PokemonMansion_2F_Text_Defeat_HIKER_GUNNAR::
	.string "Whoa! Rock-solid battling!$"

PokemonMansion_2F_Text_Post_HIKER_GUNNAR::
	.string "Tomorrow I'll climb the Cinnabar\n"
	.string "volcano. Carefully, of course.$"

PokemonMansion_2F_Text_Intro_SWIMMER_MARINA::
	.string "I swam the routes of Hoenn, and\n"
	.string "now the seas of Kanto!$"

PokemonMansion_2F_Text_Defeat_SWIMMER_MARINA::
	.string "Glub… You sank me!$"

PokemonMansion_2F_Text_Post_SWIMMER_MARINA::
	.string "The hotel pool? No, I swim in\n"
	.string "the sea. It's the only way.$"

PokemonMansion_2F_Text_Intro_AROMA_LADY_IVY::
	.string "My flowers come from Hisui, an old\n"
	.string "name for Sinnoh. Smell this!$"

PokemonMansion_2F_Text_Defeat_AROMA_LADY_IVY::
	.string "Your battling is in full bloom!$"

PokemonMansion_2F_Text_Post_AROMA_LADY_IVY::
	.string "I brought seeds for the hotel's\n"
	.string "garden. Agatha was delighted.$"

PokemonMansion_2F_Text_Intro_PSYCHIC_SELENE::
	.string "I foresaw this battle in Sinnoh,\n"
	.string "at the Lake of Truth.$"

PokemonMansion_2F_Text_Defeat_PSYCHIC_SELENE::
	.string "I didn't foresee that ending!$"

PokemonMansion_2F_Text_Post_PSYCHIC_SELENE::
	.string "The ghosts in this hotel are calm.\n"
	.string "They seem happy here.$"

PokemonMansion_2F_Text_Intro_RUIN_MANIAC_HECTOR::
	.string "I dug through every ruin in\n"
	.string "Sinnoh. Now I dig through battles!$"

PokemonMansion_2F_Text_Defeat_RUIN_MANIAC_HECTOR::
	.string "Buried! Completely buried!$"

PokemonMansion_2F_Text_Post_RUIN_MANIAC_HECTOR::
	.string "This mansion has old stones under\n"
	.string "the new ones. Fascinating!$"

PokemonMansion_2F_Text_Intro_PAINTER_CARMEN::
	.string "I paint in Castelia City. Let me\n"
	.string "paint you a battle!$"

PokemonMansion_2F_Text_Defeat_PAINTER_CARMEN::
	.string "What a masterpiece of a loss!$"

PokemonMansion_2F_Text_Post_PAINTER_CARMEN::
	.string "I'm painting the hotel at sunset.\n"
	.string "Agatha wants it for the lobby.$"

PokemonMansion_2F_Text_Intro_ENGINEER_GUS::
	.string "I built bridges in Unova. Let's see\n"
	.string "if your team holds up!$"

PokemonMansion_2F_Text_Defeat_ENGINEER_GUS::
	.string "Structural failure! You win!$"

PokemonMansion_2F_Text_Post_ENGINEER_GUS::
	.string "I helped plan the hotel's new\n"
	.string "beams. Solid work, if I say so.$"

PokemonMansion_2F_Text_Intro_RANGER_AVA::
	.string "I protect the forests of Unova.\n"
	.string "Today I'm on holiday. Battle me!$"

PokemonMansion_2F_Text_Defeat_RANGER_AVA::
	.string "Nice! You're a natural!$"

PokemonMansion_2F_Text_Post_RANGER_AVA::
	.string "Volcarona loves the warm rocks of\n"
	.string "Cinnabar. It won't stop sunbathing.$"

PokemonMansion_2F_Text_Intro_LADY_CAMILLE::
	.string "This terrace has the best view in\n"
	.string "Kanto. Let's battle in style!$"

PokemonMansion_2F_Text_Defeat_LADY_CAMILLE::
	.string "Oh là là… How elegant!$"

PokemonMansion_2F_Text_Post_LADY_CAMILLE::
	.string "In Kalos we say a good battle is\n"
	.string "like good perfume. It stays.$"

PokemonMansion_2F_Text_Intro_COOLTRAINER_AURELIEN::
	.string "Bonjour! I'm from Lumiose City.\n"
	.string "Shall we battle?$"

PokemonMansion_2F_Text_Defeat_COOLTRAINER_AURELIEN::
	.string "Formidable! Truly!$"

PokemonMansion_2F_Text_Post_COOLTRAINER_AURELIEN::
	.string "The croissants here are good, but\n"
	.string "not as good as in Lumiose.$"

PokemonMansion_2F_Text_Intro_BEAUTY_SYLVIE::
	.string "A beautiful hotel deserves a\n"
	.string "beautiful battle, non?$"

PokemonMansion_2F_Text_Defeat_BEAUTY_SYLVIE::
	.string "Even losing, I look fabulous.$"

PokemonMansion_2F_Text_Post_BEAUTY_SYLVIE::
	.string "Sylveon wants to stay here forever.\n"
	.string "I can't blame her.$"

PokemonMansion_2F_Text_Intro_BEAUTY_MALIA::
	.string "Alola! The sea breeze here makes\n"
	.string "me want to battle!$"

PokemonMansion_2F_Text_Defeat_BEAUTY_MALIA::
	.string "Wow, you're strong! Mahalo!$"

PokemonMansion_2F_Text_Post_BEAUTY_MALIA::
	.string "The Sevii Islands are full of\n"
	.string "Alolan Pokémon now. I feel at home.$"

PokemonMansion_2F_Text_Intro_SWIMMER_KAI::
	.string "I surfed from Alola on a Mantine.\n"
	.string "Just kidding! Let's battle!$"

PokemonMansion_2F_Text_Defeat_SWIMMER_KAI::
	.string "Wipeout! Nice one!$"

PokemonMansion_2F_Text_Post_SWIMMER_KAI::
	.string "The waves here aren't like Alola's,\n"
	.string "but the people are just as kind.$"

PokemonMansion_2F_Text_Intro_CAMPER_KEONI::
	.string "I did the island challenge in\n"
	.string "Alola. Bring it on!$"

PokemonMansion_2F_Text_Defeat_CAMPER_KEONI::
	.string "Aww, no Z-Move could save me!$"

PokemonMansion_2F_Text_Post_CAMPER_KEONI::
	.string "Next year I want to do the Sevii\n"
	.string "Islands by boat. Every island!$"

PokemonMansion_2F_Text_Intro_GENTLEMAN_ALISTAIR::
	.string "Ah, a young Trainer! In Galar we\n"
	.string "battle before tea. Shall we?$"

PokemonMansion_2F_Text_Defeat_GENTLEMAN_ALISTAIR::
	.string "Splendid! Simply splendid!$"

PokemonMansion_2F_Text_Post_GENTLEMAN_ALISTAIR::
	.string "A battle on a terrace above the\n"
	.string "sea. What a lovely holiday.$"

PokemonMansion_2F_Text_Intro_PSYCHIC_OLIVER::
	.string "I'm from Ballonlea, in Galar's\n"
	.string "glowing forest. Ready?$"

PokemonMansion_2F_Text_Defeat_PSYCHIC_OLIVER::
	.string "Brilliant! Just brilliant!$"

PokemonMansion_2F_Text_Post_PSYCHIC_OLIVER::
	.string "Galar has Dynamax. Cinnabar has a\n"
	.string "volcano. Both are a bit much.$"

PokemonMansion_2F_Text_Intro_SAILOR_NIGEL::
	.string "Ahoy! I sailed from Hulbury\n"
	.string "Harbor. Let's battle, mate!$"

PokemonMansion_2F_Text_Defeat_SAILOR_NIGEL::
	.string "Blimey! You sank my ship!$"

PokemonMansion_2F_Text_Post_SAILOR_NIGEL::
	.string "I'll tell the lads in Galar about\n"
	.string "this hotel. They'll love it.$"

PokemonMansion_2F_Text_Intro_COOLTRAINER_REN::
	.string "I came from Paldea to find strong\n"
	.string "Trainers. Are you one of them?$"

PokemonMansion_2F_Text_Defeat_COOLTRAINER_REN::
	.string "Yeah, you're the real deal!$"

PokemonMansion_2F_Text_Post_COOLTRAINER_REN::
	.string "If you want a real challenge, ask\n"
	.string "the manager upstairs.$"

PokemonMansion_2F_Text_Intro_LASS_NEMI::
	.string "I'm on a school treasure hunt from\n"
	.string "Paldea! Battling counts, right?$"

PokemonMansion_2F_Text_Defeat_LASS_NEMI::
	.string "Wow! That's going in my notes!$"

PokemonMansion_2F_Text_Post_LASS_NEMI::
	.string "My teacher said to write about\n"
	.string "Kanto. I'll write about you!$"

PokemonMansion_2F_Text_Intro_SCIENTIST_JACQ::
	.string "I teach biology in Mesagoza.\n"
	.string "Field research time!$"

PokemonMansion_2F_Text_Defeat_SCIENTIST_JACQ::
	.string "Fascinating data! I lost!$"

PokemonMansion_2F_Text_Post_SCIENTIST_JACQ::
	.string "Cinnabar once had a famous lab.\n"
	.string "I'm glad it's a hotel now.$"


PokemonMansion_2F_EventScript_Statue_BeforeReconstruction::
	msgbox PokemonMansion_2F_EventScript_Statue_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_Statue_BeforeReconstruction_Text:
	.string "A chipped vase lies on its side.\n"
	.string "The flowers have long dried out.$"

PokemonMansion_2F_EventScript_DiaryJuly5th_BeforeReconstruction::
	msgbox PokemonMansion_2F_EventScript_DiaryJuly5th_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly5th_BeforeReconstruction_Text:
	.string "An inventory with singed edges.\p"
	.string "Two storage crates were moved\n"
	.string "to the basement before the fire.$"

PokemonMansion_2F_EventScript_DiaryJuly10th_BeforeReconstruction::
	msgbox PokemonMansion_2F_EventScript_DiaryJuly10th_BeforeReconstruction_Text, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly10th_BeforeReconstruction_Text:
	.string "An unfinished postcard lies under\n"
	.string "a thick layer of ash.$"

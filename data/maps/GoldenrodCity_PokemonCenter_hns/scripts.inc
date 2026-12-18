GoldenrodCity_PokemonCenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_PokemonCenter_hns_OnTransition
	.byte 0

GoldenrodCity_PokemonCenter_hns_OnTransition:
	setrespawn HEAL_LOCATION_GOLDENROD_CITY_HNS
	end


GoldenrodCity_PokemonCenter_EventScript_Lass::
	lock
	faceplayer
	msgbox GoldenrodCity_PokemonCenter_LassText, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_PokemonCenter_LassText::
    .string "A higher level Pokémon doesn't\n"
    .string "always win.\p"
    .string "After all, it may have a type\n"
    .string "disadvantage.\p"
    .string "I don't think there is a single\n"
    .string "Pokémon that is the toughest.$"

GoldenrodCity_PokemonCenter_EventScript_GbaKid1::
	lock
	faceplayer
	msgbox GoldenrodCity_PokemonCenter_GameboyKidText1, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_PokemonCenter_GameboyKidText1::
    .string "This is a special Pokémon CENTER.\n"
    .string "The roof is made of gold!$"

GoldenrodCity_PokemonCenter_EventScript_Granny::
	lock
	faceplayer
	msgbox GoldenrodCity_PokemonCenter_GrannyText, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_PokemonCenter_GrannyText::
    .string "I just love living in the big city!\n"
    .string "I moved here when I was a young\l"
    .string "trainer, like you!$"

GoldenrodCity_PokemonCenter_EventScript_GbaKid2::
	lock
	faceplayer
	msgbox GoldenrodCity_PokemonCenter_GameboyKidText2, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_PokemonCenter_GameboyKidText2::
    .string "I told my brother that the roof is\n"
    .string "made of real gold. He'll believe\l"
	.string "anything!$"

GoldenrodCity_PokemonCenter_LinkNpc_Text_Intro::
	.string "LINK CORNER\p"
	.string "SELECT LINK type.$"

SE_J_GoldenrodCity_PokemonCenter_hns_GoldenrodCity_PokemonCenter_EventScript_LinkNpc::
	msgbox GoldenrodCity_PokemonCenter_LinkNpc_Text_Intro, MSGBOX_NPC
	end

GoldenrodCity_PokemonCenter_EventScript_LinkExplainerNpc::
	msgbox GoldenrodCity_PokemonCenter_Text_LinkExplainer, MSGBOX_NPC
	end

GoldenrodCity_PokemonCenter_Text_LinkExplainer::
	.string "You can use this machine to trade\n"
	.string "or battle with other local players.\p"
	.string "Isn't technology wonderful?$"

@ Super Emerald: the Psychic changes a party Pokémon's nature (like a mint) or gender. Free.
GoldenrodCity_PokemonCenter_EventScript_TraitPsychic::
	lock
	faceplayer
	msgbox GoldenrodCity_PokemonCenter_Text_TraitIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodCity_PokemonCenter_EventScript_TraitBye
GoldenrodCity_PokemonCenter_EventScript_TraitChoose:
	msgbox GoldenrodCity_PokemonCenter_Text_TraitWhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, GoldenrodCity_PokemonCenter_EventScript_TraitBye
	special SE_TraitCheckMon
	goto_if_eq VAR_RESULT, 1, GoldenrodCity_PokemonCenter_EventScript_TraitEgg
	message GoldenrodCity_PokemonCenter_Text_TraitWhat
	waitmessage
	dynmultipush GoldenrodCity_PokemonCenter_Text_OptNature, 0
	dynmultipush GoldenrodCity_PokemonCenter_Text_OptGender, 1
	dynmultipush gText_Cancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, GoldenrodCity_PokemonCenter_EventScript_TraitNature
	goto_if_eq VAR_RESULT, 1, GoldenrodCity_PokemonCenter_EventScript_TraitGender
	goto GoldenrodCity_PokemonCenter_EventScript_TraitBye

GoldenrodCity_PokemonCenter_EventScript_TraitNature:
	message GoldenrodCity_PokemonCenter_Text_TraitWhichNature
	waitmessage
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature0, 0
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature1, 1
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature2, 2
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature3, 3
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature4, 4
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature5, 5
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature6, 6
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature7, 7
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature8, 8
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature9, 9
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature10, 10
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature11, 11
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature12, 12
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature13, 13
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature14, 14
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature15, 15
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature16, 16
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature17, 17
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature18, 18
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature19, 19
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature20, 20
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature21, 21
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature22, 22
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature23, 23
	dynmultipush GoldenrodCity_PokemonCenter_Text_Nature24, 24
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 25, GoldenrodCity_PokemonCenter_EventScript_TraitBye
	copyvar VAR_0x8005, VAR_RESULT
	special SE_TraitSetNature
	goto_if_eq VAR_RESULT, FALSE, GoldenrodCity_PokemonCenter_EventScript_TraitSameNature
	playse SE_M_PSYBEAM
	waitse
	msgbox GoldenrodCity_PokemonCenter_Text_TraitNatureDone, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_TraitGender:
	special SE_TraitSwapGender
	goto_if_eq VAR_RESULT, FALSE, GoldenrodCity_PokemonCenter_EventScript_TraitOneGender
	playse SE_M_PSYBEAM
	waitse
	msgbox GoldenrodCity_PokemonCenter_Text_TraitGenderDone, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_TraitSameNature:
	msgbox GoldenrodCity_PokemonCenter_Text_TraitSameNature, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_TraitOneGender:
	msgbox GoldenrodCity_PokemonCenter_Text_TraitOneGender, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_TraitEgg:
	msgbox GoldenrodCity_PokemonCenter_Text_TraitEgg, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_TraitBye:
	msgbox GoldenrodCity_PokemonCenter_Text_TraitBye, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_Text_TraitIntro:
	.string "I can see into a Pokémon's heart…\n"
	.string "and gently reshape it.\p"
	.string "I can adjust how its stats grow,\n"
	.string "just like a mint, or change its\l"
	.string "gender. It's free of charge.\p"
	.string "Shall I try with one of yours?$"

GoldenrodCity_PokemonCenter_Text_TraitWhichMon:
	.string "Which Pokémon?$"

GoldenrodCity_PokemonCenter_Text_TraitWhat:
	.string "{STR_VAR_1}'s stats grow as if it\n"
	.string "had a {STR_VAR_2} nature.\p"
	.string "What should I change?$"

GoldenrodCity_PokemonCenter_Text_OptNature:
	.string "Nature$"

GoldenrodCity_PokemonCenter_Text_OptGender:
	.string "Gender$"

GoldenrodCity_PokemonCenter_Text_TraitWhichNature:
	.string "Which nature should guide its stats?$"

GoldenrodCity_PokemonCenter_Text_TraitNatureDone:
	.string "Hmmm… Haaa!\p"
	.string "{STR_VAR_1}'s stats now grow as if it\n"
	.string "had a {STR_VAR_2} nature!$"

GoldenrodCity_PokemonCenter_Text_TraitGenderDone:
	.string "Hmmm… Haaa!\p"
	.string "{STR_VAR_1} is now {STR_VAR_2}!$"

GoldenrodCity_PokemonCenter_Text_TraitSameNature:
	.string "{STR_VAR_1}'s stats already grow as\n"
	.string "if it had a {STR_VAR_2} nature.$"

GoldenrodCity_PokemonCenter_Text_TraitOneGender:
	.string "{STR_VAR_1}'s kind has only one\n"
	.string "gender, or none at all.\p"
	.string "That's beyond my power.$"

GoldenrodCity_PokemonCenter_Text_TraitEgg:
	.string "An Egg? Its heart is still asleep.\n"
	.string "Come back once it hatches.$"

GoldenrodCity_PokemonCenter_Text_TraitBye:
	.string "Come back whenever you like.$"

GoldenrodCity_PokemonCenter_Text_Nature0:
	.string "Hardy$"

GoldenrodCity_PokemonCenter_Text_Nature1:
	.string "Lonely +Atk -Def$"

GoldenrodCity_PokemonCenter_Text_Nature2:
	.string "Brave +Atk -Spe$"

GoldenrodCity_PokemonCenter_Text_Nature3:
	.string "Adamant +Atk -SpA$"

GoldenrodCity_PokemonCenter_Text_Nature4:
	.string "Naughty +Atk -SpD$"

GoldenrodCity_PokemonCenter_Text_Nature5:
	.string "Bold +Def -Atk$"

GoldenrodCity_PokemonCenter_Text_Nature6:
	.string "Docile$"

GoldenrodCity_PokemonCenter_Text_Nature7:
	.string "Relaxed +Def -Spe$"

GoldenrodCity_PokemonCenter_Text_Nature8:
	.string "Impish +Def -SpA$"

GoldenrodCity_PokemonCenter_Text_Nature9:
	.string "Lax +Def -SpD$"

GoldenrodCity_PokemonCenter_Text_Nature10:
	.string "Timid +Spe -Atk$"

GoldenrodCity_PokemonCenter_Text_Nature11:
	.string "Hasty +Spe -Def$"

GoldenrodCity_PokemonCenter_Text_Nature12:
	.string "Serious$"

GoldenrodCity_PokemonCenter_Text_Nature13:
	.string "Jolly +Spe -SpA$"

GoldenrodCity_PokemonCenter_Text_Nature14:
	.string "Naive +Spe -SpD$"

GoldenrodCity_PokemonCenter_Text_Nature15:
	.string "Modest +SpA -Atk$"

GoldenrodCity_PokemonCenter_Text_Nature16:
	.string "Mild +SpA -Def$"

GoldenrodCity_PokemonCenter_Text_Nature17:
	.string "Quiet +SpA -Spe$"

GoldenrodCity_PokemonCenter_Text_Nature18:
	.string "Bashful$"

GoldenrodCity_PokemonCenter_Text_Nature19:
	.string "Rash +SpA -SpD$"

GoldenrodCity_PokemonCenter_Text_Nature20:
	.string "Calm +SpD -Atk$"

GoldenrodCity_PokemonCenter_Text_Nature21:
	.string "Gentle +SpD -Def$"

GoldenrodCity_PokemonCenter_Text_Nature22:
	.string "Sassy +SpD -Spe$"

GoldenrodCity_PokemonCenter_Text_Nature23:
	.string "Careful +SpD -SpA$"

GoldenrodCity_PokemonCenter_Text_Nature24:
	.string "Quirky$"

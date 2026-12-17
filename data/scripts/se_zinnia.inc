@ Super Emerald: Zinnia and the meteoroid, after the Hoenn League (AUDIT pass 58). A short take on
@ the Delta Episode that respects Emerald's story: Rayquaza already came down over Sootopolis, so
@ Zinnia does not wake it, she asks it to fly once more. Meteor Falls -> Mossdeep Space Center ->
@ Sky Pillar (Rayquaza destroys the meteoroid) -> the Space Center points to Deoxys on Birth Island.

SE_EventScript_ZinniaMeteorFalls::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_FEMALE, TRUE
	msgbox SE_Text_ZinniaFallsIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SE_ZINNIA_METEOR_FALLS, SE_Text_ZinniaFallsDefeat
	msgbox SE_Text_ZinniaFallsAfter, MSGBOX_DEFAULT
	setflag FLAG_SE_ZINNIA_MET_FALLS
	goto SE_EventScript_ZinniaLeave

SE_EventScript_ZinniaLeave::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

SE_EventScript_ZinniaSpaceCenter::
	lock
	faceplayer
	msgbox SE_Text_ZinniaSpaceCenter, MSGBOX_DEFAULT
	setflag FLAG_SE_ZINNIA_SPACE_CENTER
	goto SE_EventScript_ZinniaLeave

SE_EventScript_ZinniaSkyPillar::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_ZINNIA_SKY_PILLAR, SE_EventScript_ZinniaThanks
	playbgm MUS_ENCOUNTER_FEMALE, TRUE
	msgbox SE_Text_ZinniaPillarIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SE_ZINNIA_SKY_PILLAR, SE_Text_ZinniaPillarDefeat
	msgbox SE_Text_ZinniaCallItWithMe, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	goto_if_unset FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL, SE_EventScript_ZinniaRayquazaHere
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox SE_Text_RayquazaAnsweredFromAfar, MSGBOX_DEFAULT
	closemessage
	goto SE_EventScript_ZinniaMeteorDestroyed

SE_EventScript_ZinniaRayquazaHere::
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SKY_PILLAR_RAYQUAZA_STILL
	fadescreen FADE_FROM_BLACK
	msgbox SE_Text_RayquazaSoared, MSGBOX_DEFAULT
	closemessage
SE_EventScript_ZinniaMeteorDestroyed::
	delay 30
	playse SE_THUNDER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	delay 20
	msgbox SE_Text_BrightFlashAbove, MSGBOX_DEFAULT
	closemessage
	goto_if_set FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL, SE_EventScript_ZinniaRayquazaBack
SE_EventScript_ZinniaThanks::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SE_Text_ZinniaThanks, MSGBOX_DEFAULT
	checkitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_ZinniaFarewell
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_ZinniaMeteoriteNoRoom
SE_EventScript_ZinniaFarewell::
	msgbox SE_Text_ZinniaFarewell, MSGBOX_DEFAULT
	setflag FLAG_SE_ZINNIA_SKY_PILLAR
	goto SE_EventScript_ZinniaLeave

SE_EventScript_ZinniaMeteoriteNoRoom::
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

@ Only when Rayquaza stood here before the battle (its hide flag was set by removeobject)
SE_EventScript_ZinniaRayquazaBack::
	goto_if_set FLAG_DEFEATED_RAYQUAZA, SE_EventScript_ZinniaThanks
	delay 30
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	fadescreen FADE_TO_BLACK
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	addobject LOCALID_SKY_PILLAR_RAYQUAZA_STILL
	fadescreen FADE_FROM_BLACK
	waitmoncry
	msgbox SE_Text_RayquazaCameBack, MSGBOX_DEFAULT
	closemessage
	goto SE_EventScript_ZinniaThanks

SE_EventScript_SpaceCenterMeteorEpilogue::
	msgbox SE_Text_SpaceCenterMeteorGone, MSGBOX_DEFAULT
	setflag FLAG_SE_ZINNIA_EPILOGUE
	release
	end

SE_Text_ZinniaFallsIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the new Champion,\n"
	.string "aren't you? I've been waiting.\p"
	.string "I'm Zinnia. I'm a Lorekeeper of\n"
	.string "the Draconid people.\p"
	.string "Long ago, my people prayed to the\n"
	.string "guardian of the sky, Rayquaza.\p"
	.string "You've seen it, haven't you? It\n"
	.string "came down to calm Groudon and Kyogre.\p"
	.string "Now Hoenn faces another danger.\n"
	.string "One that falls from the sky.\p"
	.string "But first, I want to see how\n"
	.string "strong you really are!$"

SE_Text_ZinniaFallsDefeat:
	.string "Heh… You really are something,\n"
	.string "Champion.$"

SE_Text_ZinniaFallsAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A huge meteoroid is heading\n"
	.string "for Hoenn.\p"
	.string "If it falls, there won't be a Hoenn\n"
	.string "left to protect.\p"
	.string "The Space Center has been watching\n"
	.string "it. Meet me there, in Mossdeep City!$"

SE_Text_ZinniaSpaceCenter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There you are. Look at those\n"
	.string "screens, Champion.\p"
	.string "The scientists say the meteoroid\n"
	.string "will reach Hoenn very soon.\p"
	.string "No rocket can stop it. But there\n"
	.string "is one who can.\p"
	.string "Rayquaza flies above the clouds,\n"
	.string "higher than anything else.\p"
	.string "It came down once to save Hoenn.\n"
	.string "I'll ask it to fly once more.\p"
	.string "Come to Sky Pillar. I'll be waiting\n"
	.string "at the very top.$"

SE_Text_ZinniaPillarIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You came. The sky above us is\n"
	.string "already burning…\p"
	.string "Only someone Rayquaza trusts can\n"
	.string "call it into the sky.\p"
	.string "So show me that bond! Give it\n"
	.string "everything you've got!$"

SE_Text_ZinniaPillarDefeat:
	.string "So that's your strength…\n"
	.string "Rayquaza will answer you.$"

SE_Text_ZinniaCallItWithMe:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Now, Champion.\n"
	.string "Call it with me!$"

SE_Text_RayquazaAnsweredFromAfar:
	.string "A roar answered from far away…\p"
	.string "Rayquaza shot up into the sky!$"

SE_Text_RayquazaSoared:
	.string "Rayquaza soared into the sky,\n"
	.string "higher and higher…$"

SE_Text_BrightFlashAbove:
	.string "Far above the clouds, a bright\n"
	.string "flash lit up the sky!$"

SE_Text_RayquazaCameBack:
	.string "Rayquaza came back to rest at\n"
	.string "the top of Sky Pillar.$"

SE_Text_ZinniaThanks:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} It did it… The meteoroid is gone.\p"
	.string "Hoenn is safe, thanks to you\n"
	.string "and Rayquaza.\p"
	.string "Take this. It's a fragment of the\n"
	.string "meteoroid. It fell near here.$"

SE_Text_ZinniaFarewell:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Zinnia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} They say it reacts to Deoxys,\n"
	.string "a Pokémon from space.\p"
	.string "And if your Rayquaza remembers\n"
	.string "Dragon Ascent, it can Mega Evolve.\p"
	.string "The Move Tutor of Fallarbor can\n"
	.string "help with that.\p"
	.string "Farewell, Champion. Take care of\n"
	.string "the sky for me!$"

SE_Text_SpaceCenterMeteorGone:
	.string "The meteoroid vanished from our\n"
	.string "screens! What a relief…\p"
	.string "But just before it broke apart,\n"
	.string "something fell toward Birth Island.\p"
	.string "A strange signal, almost like a\n"
	.string "Pokémon's…\p"
	.string "Prof. Cozmo of Fallarbor knows the\n"
	.string "way to that island. Ask him!$"


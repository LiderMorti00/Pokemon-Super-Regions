@ Super Emerald: Terastallization in Johto (AUDIT pass 44)
@ - Safari Zone gate: Geeta, Paldea's Champion, explains Terastallization, gives the Tera Orb and battles
@   with a basic team (no whiteout: a loss lets the player try again). After her Route 26 rematch, she returns to study Paradox Pokémon.
@ - Blackthorn City (after the Safari): a talk by the Dragon's Den. Route 26 (after the Safari, before Victory
@   Road): her stronger team. Her objects: FLAG_SE_TOBJ_* (SE_TERA_IsObjectHidden).
@ - Safari Zone gate (with the Tera Orb): a researcher changes a Pokémon's Tera Type for 10 Tera Shards
@   of the new type; the PWT exchange sells them.

SE_TERA_EventScript_GeetaSafari::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_set FLAG_SE_TERA_GEETA_REMATCH, SE_TERA_EventScript_ParadoxResearch
	goto_if_set FLAG_SE_TERA_GEETA_MET, SE_TERA_EventScript_GeetaPracticeDone
	goto_if_set FLAG_SE_TERA_GEETA_LOST, SE_TERA_EventScript_GeetaAgain
	checkitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, TRUE, SE_TERA_EventScript_GeetaAskBattle
	msgbox SE_TERA_Text_GeetaIntro
	giveitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_GeetaNoRoom
	setflag FLAG_SE_TERA_ORB_CHARGED
	msgbox SE_TERA_Text_GeetaOrbExplain
SE_TERA_EventScript_GeetaAskBattle::
	call SE_TERA_EventScript_GiveTeraBlastTM
	msgbox SE_TERA_Text_GeetaAskBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_GeetaLater
SE_TERA_EventScript_GeetaBattle::
	msgbox SE_TERA_Text_GeetaGo
	closemessage
	cleartrainerflag TRAINER_SE_GEETA_SAFARI
	setflag FLAG_SE_NO_WHITEOUT
	trainerbattle_no_intro TRAINER_SE_GEETA_SAFARI, SE_TERA_Text_GeetaDefeat
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special HealPlayerParty
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_TERA_EventScript_GeetaLost
	setflag FLAG_SE_TERA_GEETA_MET
	clearflag FLAG_SE_TERA_GEETA_LOST
	msgbox SE_TERA_Text_GeetaWon
	release
	end

SE_TERA_EventScript_GeetaPracticeDone::
	call SE_TERA_EventScript_GiveTeraBlastTM
	msgbox SE_TERA_Text_GeetaWon
	release
	end

SE_TERA_EventScript_GeetaLost::
	setflag FLAG_SE_TERA_GEETA_LOST
	msgbox SE_TERA_Text_GeetaLost
	release
	end

SE_TERA_EventScript_GeetaAgain::
	call SE_TERA_EventScript_GiveTeraBlastTM
	msgbox SE_TERA_Text_GeetaAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SE_TERA_EventScript_GeetaBattle
SE_TERA_EventScript_GeetaLater::
	msgbox SE_TERA_Text_GeetaLater
	release
	end

SE_TERA_EventScript_GeetaNoRoom::
	msgbox SE_TERA_Text_GeetaNoRoom
	release
	end

SE_TERA_EventScript_GeetaBlackthorn::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_TERA_Text_GeetaBlackthorn
	setflag FLAG_SE_TERA_GEETA_BLACKTHORN
	release
	end

SE_TERA_EventScript_GeetaRoute26::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_TERA_Text_GeetaRoute26, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_GeetaRoute26Later
	msgbox SE_TERA_Text_GeetaRoute26Go
	closemessage
	cleartrainerflag TRAINER_SE_GEETA_ROUTE26
	trainerbattle_no_intro TRAINER_SE_GEETA_ROUTE26, SE_TERA_Text_GeetaRoute26Defeat
	setflag FLAG_SE_TERA_GEETA_REMATCH
	msgbox SE_TERA_Text_GeetaRoute26Won
	msgbox SE_TERA_Text_ParadoxReturn
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

SE_TERA_EventScript_GeetaRoute26Later::
	msgbox SE_TERA_Text_GeetaRoute26Later
	release
	end

SE_TERA_EventScript_GiveTeraBlastTM:
	goto_if_set FLAG_SE_TERA_BLAST_TM_RECEIVED, SE_TERA_EventScript_TeraBlastTMDone
	msgbox SE_TERA_Text_TeraBlastTM
	giveitem ITEM_TM_TERA_BLAST
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_TeraBlastTMDone
	setflag FLAG_SE_TERA_BLAST_TM_RECEIVED
SE_TERA_EventScript_TeraBlastTMDone:
	return

@ --- Tera researcher: the Tera Type for 10 Tera Shards ------------------------------------------
SE_TERA_EventScript_Researcher::
	lock
	faceplayer
	call SE_TERA_EventScript_GiveTeraBlastTM
	goto_if_set FLAG_SE_TERA_SHARDS_EXPLAINED, SE_TERA_EventScript_ResearcherAsk
	msgbox SE_TERA_Text_ResearcherIntro
	setflag FLAG_SE_TERA_SHARDS_EXPLAINED
	msgbox SE_TERA_Text_ResearcherGift
	call SE_TERA_EventScript_ChooseType
	goto_if_eq VAR_0x8005, TYPE_NONE, SE_TERA_EventScript_ResearcherGiftLater
	special SE_TERA_ShardItem
	copyvar VAR_0x8009, VAR_RESULT
	giveitem VAR_0x8009, 10
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_ResearcherGiftNoRoom
SE_TERA_EventScript_ResearcherAsk::
	msgbox SE_TERA_Text_ResearcherAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_ResearcherBye
	msgbox SE_TERA_Text_ResearcherWhichMon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SE_TERA_EventScript_ResearcherBye
	special SE_TERA_CannotChange
	goto_if_eq VAR_RESULT, TRUE, SE_TERA_EventScript_ResearcherCannot
	special SE_TERA_BufferTeraType
	copyvar VAR_0x8006, VAR_RESULT
	msgbox SE_TERA_Text_ResearcherCurrent
	call SE_TERA_EventScript_ChooseType
	goto_if_eq VAR_0x8005, TYPE_NONE, SE_TERA_EventScript_ResearcherBye
	goto_if_eq VAR_0x8005, VAR_0x8006, SE_TERA_EventScript_ResearcherSame
	special SE_TERA_ShardItem
	copyvar VAR_0x8009, VAR_RESULT
	checkitem VAR_0x8009, 10
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_ResearcherNoShards
	msgbox SE_TERA_Text_ResearcherConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_ResearcherBye
	removeitem VAR_0x8009, 10
	special SE_TERA_SetTeraType
	playse SE_EXP_MAX
	waitse
	msgbox SE_TERA_Text_ResearcherDone
	release
	end

SE_TERA_EventScript_ResearcherGiftLater::
	clearflag FLAG_SE_TERA_SHARDS_EXPLAINED
SE_TERA_EventScript_ResearcherBye::
	msgbox SE_TERA_Text_ResearcherBye
	release
	end

SE_TERA_EventScript_ResearcherGiftNoRoom::
	clearflag FLAG_SE_TERA_SHARDS_EXPLAINED
	msgbox SE_TERA_Text_ResearcherGiftNoRoom
	release
	end

SE_TERA_EventScript_ResearcherCannot::
	msgbox SE_TERA_Text_ResearcherCannot
	release
	end

SE_TERA_EventScript_ResearcherSame::
	msgbox SE_TERA_Text_ResearcherSame
	release
	end

SE_TERA_EventScript_ResearcherNoShards::
	msgbox SE_TERA_Text_ResearcherNoShards
	release
	end

@ VAR_0x8005 = the type chosen (one with a Tera Shard), TYPE_NONE if cancelled
SE_TERA_EventScript_ChooseType::
	message SE_TERA_Text_WhichType
	waitmessage
	dynmultipush SE_TERA_Text_TypeNormal, TYPE_NORMAL
	dynmultipush SE_TERA_Text_TypeFire, TYPE_FIRE
	dynmultipush SE_TERA_Text_TypeWater, TYPE_WATER
	dynmultipush SE_TERA_Text_TypeGrass, TYPE_GRASS
	dynmultipush SE_TERA_Text_TypeElectric, TYPE_ELECTRIC
	dynmultipush SE_TERA_Text_TypeIce, TYPE_ICE
	dynmultipush SE_TERA_Text_TypeFighting, TYPE_FIGHTING
	dynmultipush SE_TERA_Text_TypePoison, TYPE_POISON
	dynmultipush SE_TERA_Text_TypeGround, TYPE_GROUND
	dynmultipush SE_TERA_Text_TypeFlying, TYPE_FLYING
	dynmultipush SE_TERA_Text_TypePsychic, TYPE_PSYCHIC
	dynmultipush SE_TERA_Text_TypeBug, TYPE_BUG
	dynmultipush SE_TERA_Text_TypeRock, TYPE_ROCK
	dynmultipush SE_TERA_Text_TypeGhost, TYPE_GHOST
	dynmultipush SE_TERA_Text_TypeDragon, TYPE_DRAGON
	dynmultipush SE_TERA_Text_TypeDark, TYPE_DARK
	dynmultipush SE_TERA_Text_TypeSteel, TYPE_STEEL
	dynmultipush SE_TERA_Text_TypeFairy, TYPE_FAIRY
	dynmultipush gText_Cancel, 255
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	copyvar VAR_0x8005, VAR_RESULT
	goto_if_le VAR_RESULT, TYPE_FAIRY, SE_TERA_EventScript_ChooseTypeEnd
	setvar VAR_0x8005, TYPE_NONE  @ Cancel or B
SE_TERA_EventScript_ChooseTypeEnd:
	return

@ PWT exchange: 5 Tera Shards of a type for 12 BP (from SE_BPShop_EventScript_PwtMenu)
SE_TERA_EventScript_BPShards::
	call SE_TERA_EventScript_ChooseType
	goto_if_eq VAR_0x8005, TYPE_NONE, SE_BPShop_EventScript_BackToMenu
	special SE_TERA_ShardItem
	copyvar VAR_0x8009, VAR_RESULT
	msgbox SE_TERA_Text_BPShardsConfirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_BPShop_EventScript_BackToMenu
	specialvar VAR_TEMP_1, GetFrontierBattlePoints
	goto_if_lt VAR_TEMP_1, 12, SE_BPShop_EventScript_NotEnough
	checkitemspace VAR_0x8009, 5
	goto_if_eq VAR_RESULT, FALSE, SE_BPShop_EventScript_BagFull
	setvar VAR_0x8004, 12
	special TakeFrontierBattlePoints
	additem VAR_0x8009, 5
	special UpdateBattlePointsWindow
	playse SE_SHOP
	msgbox BattleFrontier_ExchangeServiceCorner_Text_HereIsYourPrize, MSGBOX_DEFAULT
	goto SE_BPShop_EventScript_BackToMenu

@ --- Texts --------------------------------------------------------------------------------------
SE_TERA_Text_GeetaIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, a Trainer exploring Johto.\n"
	.string "I'm Geeta, the Top Champion of\l"
	.string "the Paldea region.\p"
	.string "Our Academy donated Pokémon from\n"
	.string "Paldea to this Safari Zone.\p"
	.string "I came to see how they're doing\n"
	.string "in their new home.\p"
	.string "In Paldea, our Pokémon can\n"
	.string "Terastallize. They shine like gems,\l"
	.string "and their type becomes their\l"
	.string "Tera Type.\p"
	.string "A move of the Tera Type gets much\n"
	.string "stronger, and the change can turn\l"
	.string "a battle around.\p"
	.string "You seem promising. Take this.$"

SE_TERA_Text_GeetaOrbExplain:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The Tera Orb lets one Pokémon\n"
	.string "Terastallize once per battle.\p"
	.string "It stays charged between battles.\p"
	.string "Each Pokémon has its own Tera Type.\n"
	.string "Look for the crystal type icon on\l"
	.string "the first page of its summary.$"

SE_TERA_Text_TeraBlastTM:
	.string "This TM teaches Tera Blast.\p"
	.string "When a Pokémon Terastallizes, the\n"
	.string "move changes to its Tera Type.$"

SE_TERA_Text_GeetaAskBattle:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Why not try it right away? A short\n"
	.string "battle with me, as a test.$"

SE_TERA_Text_GeetaGo:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Choose the right moment. When\n"
	.string "you pick a move, press START to\l"
	.string "Terastallize!$"

SE_TERA_Text_GeetaDefeat:
	.string "Splendid. A clear use of\n"
	.string "Terastallization.$"

SE_TERA_Text_GeetaWon:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You understood it at once.\n"
	.string "Paldea's Trainers would be pleased.\p"
	.string "I'll stay in Johto for a while.\n"
	.string "No doubt we'll meet again.$"

SE_TERA_Text_GeetaLost:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A test is for learning. Rest a\n"
	.string "little, and try again when you're\l"
	.string "ready.$"

SE_TERA_Text_GeetaAgain:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ready for another try?$"

SE_TERA_Text_GeetaLater:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll be here. Take your time.$"

SE_TERA_Text_GeetaNoRoom:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your Bag is too full for the Tera\n"
	.string "Orb. Come back once you've made room.$"

SE_TERA_Text_GeetaBlackthorn:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We meet again. I heard the dragon\n"
	.string "masters of this city train in the\l"
	.string "den behind me.\p"
	.string "A Dragon Pokémon with another Tera\n"
	.string "Type can surprise even them.\p"
	.string "Once you have all eight badges of\n"
	.string "Johto, come and find me near the\l"
	.string "road to the Pokémon League.\p"
	.string "I'd like to see how far you've come.$"

SE_TERA_Text_GeetaRoute26:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There you are. The road to the\n"
	.string "League starts here.\p"
	.string "This time I'll battle with my full\n"
	.string "team. Are you ready?$"

SE_TERA_Text_GeetaRoute26Go:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Show me everything you've learned.$"

SE_TERA_Text_GeetaRoute26Defeat:
	.string "Remarkable. Truly remarkable.$"

SE_TERA_Text_GeetaRoute26Won:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You'd make a fine Champion in\n"
	.string "Paldea too.\p"
	.string "I'll be at the Pokémon World\n"
	.string "Tournament. Let's battle there!$"

SE_TERA_Text_GeetaRoute26Later:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Geeta:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Prepare yourself. I'll wait here.$"

SE_TERA_Text_ResearcherIntro:
	.string "I study Terastallization. That Tera\n"
	.string "Orb… Did Geeta give it to you?\p"
	.string "With 10 Tera Shards of a type, I\n"
	.string "can change a Pokémon's Tera Type\l"
	.string "to that type.\p"
	.string "The Battle Point exchange at the\n"
	.string "Pokémon World Tournament has them.$"

SE_TERA_Text_ResearcherGift:
	.string "To start you off, I'll give you\n"
	.string "10 shards of one type.$"

SE_TERA_Text_ResearcherGiftNoRoom:
	.string "Oh, your Bag is full. Come back\n"
	.string "for your shards later.$"

SE_TERA_Text_ResearcherAsk:
	.string "Shall I change a Pokémon's Tera\n"
	.string "Type? It costs 10 Tera Shards.$"

SE_TERA_Text_ResearcherWhichMon:
	.string "Which Pokémon?$"

SE_TERA_Text_ResearcherCurrent:
	.string "{STR_VAR_1}'s Tera Type is\n"
	.string "{STR_VAR_2}.$"

SE_TERA_Text_WhichType:
	.string "Which Tera Type?$"

SE_TERA_Text_ResearcherSame:
	.string "That's already its Tera Type.$"

SE_TERA_Text_ResearcherCannot:
	.string "I'm afraid I can't change the Tera\n"
	.string "Type of that one.$"

SE_TERA_Text_ResearcherNoShards:
	.string "You need 10 {STR_VAR_2} Tera\n"
	.string "Shards for that.$"

SE_TERA_Text_ResearcherConfirm:
	.string "Use 10 {STR_VAR_2} Tera Shards to\n"
	.string "change its Tera Type?$"

SE_TERA_Text_ResearcherDone:
	.string "Done! {STR_VAR_1}'s Tera Type is\n"
	.string "now {STR_VAR_2}.$"

SE_TERA_Text_ResearcherBye:
	.string "Come back anytime.$"

SE_TERA_Text_BPShardsConfirm:
	.string "5 {STR_VAR_2} Tera Shards for\n"
	.string "12 BP?$"

SE_TERA_Text_TypeNormal:
	.string "Normal$"
SE_TERA_Text_TypeFire:
	.string "Fire$"
SE_TERA_Text_TypeWater:
	.string "Water$"
SE_TERA_Text_TypeGrass:
	.string "Grass$"
SE_TERA_Text_TypeElectric:
	.string "Electric$"
SE_TERA_Text_TypeIce:
	.string "Ice$"
SE_TERA_Text_TypeFighting:
	.string "Fighting$"
SE_TERA_Text_TypePoison:
	.string "Poison$"
SE_TERA_Text_TypeGround:
	.string "Ground$"
SE_TERA_Text_TypeFlying:
	.string "Flying$"
SE_TERA_Text_TypePsychic:
	.string "Psychic$"
SE_TERA_Text_TypeBug:
	.string "Bug$"
SE_TERA_Text_TypeRock:
	.string "Rock$"
SE_TERA_Text_TypeGhost:
	.string "Ghost$"
SE_TERA_Text_TypeDragon:
	.string "Dragon$"
SE_TERA_Text_TypeDark:
	.string "Dark$"
SE_TERA_Text_TypeSteel:
	.string "Steel$"
SE_TERA_Text_TypeFairy:
	.string "Fairy$"

.include "data/scripts/se_paradox_research.inc"

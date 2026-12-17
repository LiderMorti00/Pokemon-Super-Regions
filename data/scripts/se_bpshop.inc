@ Super Emerald: Battle Point exchange clerks for items found nowhere else in the game
@ (PWT lobby in Johto, Battle Tower lobby in the Sinnoh Battle Park). Prices in BP.
@ VAR_TEMP_2: 0 = PWT clerk, 1 = Battle Tower clerk (AUDIT pass 30).

SE_BPShop_EventScript_PwtClerk::
	lock
	faceplayer
	setvar VAR_TEMP_2, 0
	msgbox SE_BPShop_Text_Welcome, MSGBOX_DEFAULT
	special ShowBattlePointsWindow
SE_BPShop_EventScript_PwtMenu::
	message SE_BPShop_Text_WhichPrize
	waitmessage
	dynmultipush SE_BPShop_Text_Pwt_POWER_WEIGHT, 0
	dynmultipush SE_BPShop_Text_Pwt_POWER_BRACER, 1
	dynmultipush SE_BPShop_Text_Pwt_POWER_BELT, 2
	dynmultipush SE_BPShop_Text_Pwt_POWER_LENS, 3
	dynmultipush SE_BPShop_Text_Pwt_POWER_BAND, 4
	dynmultipush SE_BPShop_Text_Pwt_POWER_ANKLET, 5
	dynmultipush SE_BPShop_Text_Pwt_ABILITY_SHIELD, 6
	dynmultipush SE_BPShop_Text_Pwt_CLEAR_AMULET, 7
	dynmultipush SE_BPShop_Text_Pwt_COVERT_CLOAK, 8
	dynmultipush SE_BPShop_Text_Pwt_LOADED_DICE, 9
	dynmultipush SE_BPShop_Text_Pwt_PUNCHING_GLOVE, 10
	dynmultipush SE_BPShop_Text_Pwt_SAFETY_GOGGLES, 11
	dynmultipush SE_BPShop_Text_Pwt_PROTECTIVE_PADS, 12
	dynmultipush SE_BPShop_Text_Pwt_UTILITY_UMBRELLA, 13
	dynmultipush SE_BPShop_Text_Pwt_ROOM_SERVICE, 14
	dynmultipush SE_BPShop_Text_Pwt_EJECT_PACK, 15
	dynmultipush SE_BPShop_Text_Pwt_TERRAIN_EXTENDER, 16
	dynmultipush SE_BPShop_Text_Pwt_ADRENALINE_ORB, 17
	dynmultipush SE_BPShop_Text_Pwt_BINDING_BAND, 18
	dynmultipush SE_BPShop_Text_Pwt_TERA_SHARDS, 19
	dynmultipush SE_BPShop_Text_Pwt_RING_TARGET, 20
	dynmultipush SE_BPShop_Text_Pwt_ABILITY_CAPSULE, 21
	dynmultipush SE_BPShop_Text_Pwt_ABILITY_PATCH, 22
	dynmultipush gText_Cancel, 255
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, SE_BPShop_EventScript_Pwt_POWER_WEIGHT
	goto_if_eq VAR_RESULT, 1, SE_BPShop_EventScript_Pwt_POWER_BRACER
	goto_if_eq VAR_RESULT, 2, SE_BPShop_EventScript_Pwt_POWER_BELT
	goto_if_eq VAR_RESULT, 3, SE_BPShop_EventScript_Pwt_POWER_LENS
	goto_if_eq VAR_RESULT, 4, SE_BPShop_EventScript_Pwt_POWER_BAND
	goto_if_eq VAR_RESULT, 5, SE_BPShop_EventScript_Pwt_POWER_ANKLET
	goto_if_eq VAR_RESULT, 6, SE_BPShop_EventScript_Pwt_ABILITY_SHIELD
	goto_if_eq VAR_RESULT, 7, SE_BPShop_EventScript_Pwt_CLEAR_AMULET
	goto_if_eq VAR_RESULT, 8, SE_BPShop_EventScript_Pwt_COVERT_CLOAK
	goto_if_eq VAR_RESULT, 9, SE_BPShop_EventScript_Pwt_LOADED_DICE
	goto_if_eq VAR_RESULT, 10, SE_BPShop_EventScript_Pwt_PUNCHING_GLOVE
	goto_if_eq VAR_RESULT, 11, SE_BPShop_EventScript_Pwt_SAFETY_GOGGLES
	goto_if_eq VAR_RESULT, 12, SE_BPShop_EventScript_Pwt_PROTECTIVE_PADS
	goto_if_eq VAR_RESULT, 13, SE_BPShop_EventScript_Pwt_UTILITY_UMBRELLA
	goto_if_eq VAR_RESULT, 14, SE_BPShop_EventScript_Pwt_ROOM_SERVICE
	goto_if_eq VAR_RESULT, 15, SE_BPShop_EventScript_Pwt_EJECT_PACK
	goto_if_eq VAR_RESULT, 16, SE_BPShop_EventScript_Pwt_TERRAIN_EXTENDER
	goto_if_eq VAR_RESULT, 17, SE_BPShop_EventScript_Pwt_ADRENALINE_ORB
	goto_if_eq VAR_RESULT, 18, SE_BPShop_EventScript_Pwt_BINDING_BAND
	goto_if_eq VAR_RESULT, 19, SE_TERA_EventScript_BPShards
	goto_if_eq VAR_RESULT, 20, SE_BPShop_EventScript_Pwt_RING_TARGET
	goto_if_eq VAR_RESULT, 21, SE_BPShop_EventScript_Pwt_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, 22, SE_BPShop_EventScript_Pwt_ABILITY_PATCH
	goto SE_BPShop_EventScript_Goodbye

SE_BPShop_EventScript_Pwt_POWER_WEIGHT:
	setvar VAR_0x8009, ITEM_POWER_WEIGHT
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_POWER_BRACER:
	setvar VAR_0x8009, ITEM_POWER_BRACER
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_POWER_BELT:
	setvar VAR_0x8009, ITEM_POWER_BELT
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_POWER_LENS:
	setvar VAR_0x8009, ITEM_POWER_LENS
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_POWER_BAND:
	setvar VAR_0x8009, ITEM_POWER_BAND
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_POWER_ANKLET:
	setvar VAR_0x8009, ITEM_POWER_ANKLET
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_ABILITY_SHIELD:
	setvar VAR_0x8009, ITEM_ABILITY_SHIELD
	setvar VAR_0x8008, 32
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_CLEAR_AMULET:
	setvar VAR_0x8009, ITEM_CLEAR_AMULET
	setvar VAR_0x8008, 32
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_COVERT_CLOAK:
	setvar VAR_0x8009, ITEM_COVERT_CLOAK
	setvar VAR_0x8008, 32
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_LOADED_DICE:
	setvar VAR_0x8009, ITEM_LOADED_DICE
	setvar VAR_0x8008, 32
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_PUNCHING_GLOVE:
	setvar VAR_0x8009, ITEM_PUNCHING_GLOVE
	setvar VAR_0x8008, 32
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_SAFETY_GOGGLES:
	setvar VAR_0x8009, ITEM_SAFETY_GOGGLES
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_PROTECTIVE_PADS:
	setvar VAR_0x8009, ITEM_PROTECTIVE_PADS
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_UTILITY_UMBRELLA:
	setvar VAR_0x8009, ITEM_UTILITY_UMBRELLA
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_ROOM_SERVICE:
	setvar VAR_0x8009, ITEM_ROOM_SERVICE
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_EJECT_PACK:
	setvar VAR_0x8009, ITEM_EJECT_PACK
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_TERRAIN_EXTENDER:
	setvar VAR_0x8009, ITEM_TERRAIN_EXTENDER
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_ADRENALINE_ORB:
	setvar VAR_0x8009, ITEM_ADRENALINE_ORB
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Pwt_BINDING_BAND:
	setvar VAR_0x8009, ITEM_BINDING_BAND
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_Text_Pwt_POWER_WEIGHT:
	.string "Power Weight 16BP$"
SE_BPShop_Text_Pwt_POWER_BRACER:
	.string "Power Bracer 16BP$"
SE_BPShop_Text_Pwt_POWER_BELT:
	.string "Power Belt 16BP$"
SE_BPShop_Text_Pwt_POWER_LENS:
	.string "Power Lens 16BP$"
SE_BPShop_Text_Pwt_POWER_BAND:
	.string "Power Band 16BP$"
SE_BPShop_Text_Pwt_POWER_ANKLET:
	.string "Power Anklet 16BP$"
SE_BPShop_Text_Pwt_ABILITY_SHIELD:
	.string "Ability Shield 32BP$"
SE_BPShop_Text_Pwt_CLEAR_AMULET:
	.string "Clear Amulet 32BP$"
SE_BPShop_Text_Pwt_COVERT_CLOAK:
	.string "Covert Cloak 32BP$"
SE_BPShop_Text_Pwt_LOADED_DICE:
	.string "Loaded Dice 32BP$"
SE_BPShop_Text_Pwt_PUNCHING_GLOVE:
	.string "Punching Glove 32BP$"
SE_BPShop_Text_Pwt_SAFETY_GOGGLES:
	.string "Safety Goggles 24BP$"
SE_BPShop_Text_Pwt_PROTECTIVE_PADS:
	.string "Protective Pads 24BP$"
SE_BPShop_Text_Pwt_UTILITY_UMBRELLA:
	.string "Utility Umbrella 24BP$"
SE_BPShop_Text_Pwt_ROOM_SERVICE:
	.string "Room Service 24BP$"
SE_BPShop_Text_Pwt_EJECT_PACK:
	.string "Eject Pack 24BP$"
SE_BPShop_Text_Pwt_TERRAIN_EXTENDER:
	.string "Terrain Extender 24BP$"
SE_BPShop_Text_Pwt_ADRENALINE_ORB:
	.string "Adrenaline Orb 24BP$"
SE_BPShop_Text_Pwt_BINDING_BAND:
	.string "Binding Band 24BP$"
SE_BPShop_Text_Pwt_TERA_SHARDS:
	.string "5 Tera Shards 12BP$"

SE_BPShop_EventScript_Pwt_RING_TARGET:
	setvar VAR_0x8009, ITEM_RING_TARGET
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_Text_Pwt_RING_TARGET:
	.string "Ring Target 16BP$"

SE_BPShop_EventScript_Pwt_ABILITY_CAPSULE:
	setvar VAR_0x8009, ITEM_ABILITY_CAPSULE
	setvar VAR_0x8008, 24
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_Text_Pwt_ABILITY_CAPSULE:
	.string "Ability Capsule 24BP$"

SE_BPShop_EventScript_Pwt_ABILITY_PATCH:
	setvar VAR_0x8009, ITEM_ABILITY_PATCH
	setvar VAR_0x8008, 48
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_Text_Pwt_ABILITY_PATCH:
	.string "Ability Patch 48BP$"

SE_BPShop_EventScript_TowerClerk::
	lock
	faceplayer
	setvar VAR_TEMP_2, 1
	msgbox SE_BPShop_Text_Welcome, MSGBOX_DEFAULT
	special ShowBattlePointsWindow
SE_BPShop_EventScript_TowerMenu::
	message SE_BPShop_Text_WhichPrize
	waitmessage
	dynmultipush SE_BPShop_Text_Tower_EXP_CANDY_S, 0
	dynmultipush SE_BPShop_Text_Tower_EXP_CANDY_M, 1
	dynmultipush SE_BPShop_Text_Tower_EXP_CANDY_L, 2
	dynmultipush SE_BPShop_Text_Tower_EXP_CANDY_XL, 3
	dynmultipush SE_BPShop_Text_Tower_DYNAMAX_CANDY, 4
	dynmultipush SE_BPShop_Text_Tower_HEALTH_FEATHER, 5
	dynmultipush SE_BPShop_Text_Tower_MUSCLE_FEATHER, 6
	dynmultipush SE_BPShop_Text_Tower_RESIST_FEATHER, 7
	dynmultipush SE_BPShop_Text_Tower_GENIUS_FEATHER, 8
	dynmultipush SE_BPShop_Text_Tower_CLEVER_FEATHER, 9
	dynmultipush SE_BPShop_Text_Tower_SWIFT_FEATHER, 10
	dynmultipush SE_BPShop_Text_Tower_POMEG_BERRY, 11
	dynmultipush SE_BPShop_Text_Tower_QUALOT_BERRY, 12
	dynmultipush SE_BPShop_Text_Tower_HONDEW_BERRY, 13
	dynmultipush SE_BPShop_Text_Tower_JABOCA_BERRY, 14
	dynmultipush SE_BPShop_Text_Tower_ROWAP_BERRY, 15
	dynmultipush SE_BPShop_Text_Tower_ENIGMA_BERRY, 16
	dynmultipush SE_HyperTraining_Text_Option, 17
	dynmultipush gText_Cancel, 255
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, SE_BPShop_EventScript_Tower_EXP_CANDY_S
	goto_if_eq VAR_RESULT, 1, SE_BPShop_EventScript_Tower_EXP_CANDY_M
	goto_if_eq VAR_RESULT, 2, SE_BPShop_EventScript_Tower_EXP_CANDY_L
	goto_if_eq VAR_RESULT, 3, SE_BPShop_EventScript_Tower_EXP_CANDY_XL
	goto_if_eq VAR_RESULT, 4, SE_BPShop_EventScript_Tower_DYNAMAX_CANDY
	goto_if_eq VAR_RESULT, 5, SE_BPShop_EventScript_Tower_HEALTH_FEATHER
	goto_if_eq VAR_RESULT, 6, SE_BPShop_EventScript_Tower_MUSCLE_FEATHER
	goto_if_eq VAR_RESULT, 7, SE_BPShop_EventScript_Tower_RESIST_FEATHER
	goto_if_eq VAR_RESULT, 8, SE_BPShop_EventScript_Tower_GENIUS_FEATHER
	goto_if_eq VAR_RESULT, 9, SE_BPShop_EventScript_Tower_CLEVER_FEATHER
	goto_if_eq VAR_RESULT, 10, SE_BPShop_EventScript_Tower_SWIFT_FEATHER
	goto_if_eq VAR_RESULT, 11, SE_BPShop_EventScript_Tower_POMEG_BERRY
	goto_if_eq VAR_RESULT, 12, SE_BPShop_EventScript_Tower_QUALOT_BERRY
	goto_if_eq VAR_RESULT, 13, SE_BPShop_EventScript_Tower_HONDEW_BERRY
	goto_if_eq VAR_RESULT, 14, SE_BPShop_EventScript_Tower_JABOCA_BERRY
	goto_if_eq VAR_RESULT, 15, SE_BPShop_EventScript_Tower_ROWAP_BERRY
	goto_if_eq VAR_RESULT, 16, SE_BPShop_EventScript_Tower_ENIGMA_BERRY
	goto_if_eq VAR_RESULT, 17, SE_HyperTraining_EventScript_Start
	goto SE_BPShop_EventScript_Goodbye

SE_BPShop_EventScript_Tower_EXP_CANDY_S:
	setvar VAR_0x8009, ITEM_EXP_CANDY_S
	setvar VAR_0x8008, 2
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_EXP_CANDY_M:
	setvar VAR_0x8009, ITEM_EXP_CANDY_M
	setvar VAR_0x8008, 4
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_EXP_CANDY_L:
	setvar VAR_0x8009, ITEM_EXP_CANDY_L
	setvar VAR_0x8008, 8
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_EXP_CANDY_XL:
	setvar VAR_0x8009, ITEM_EXP_CANDY_XL
	setvar VAR_0x8008, 16
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_DYNAMAX_CANDY:
	setvar VAR_0x8009, ITEM_DYNAMAX_CANDY
	setvar VAR_0x8008, 8
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_HEALTH_FEATHER:
	setvar VAR_0x8009, ITEM_HEALTH_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_MUSCLE_FEATHER:
	setvar VAR_0x8009, ITEM_MUSCLE_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_RESIST_FEATHER:
	setvar VAR_0x8009, ITEM_RESIST_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_GENIUS_FEATHER:
	setvar VAR_0x8009, ITEM_GENIUS_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_CLEVER_FEATHER:
	setvar VAR_0x8009, ITEM_CLEVER_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_SWIFT_FEATHER:
	setvar VAR_0x8009, ITEM_SWIFT_FEATHER
	setvar VAR_0x8008, 1
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_POMEG_BERRY:
	setvar VAR_0x8009, ITEM_POMEG_BERRY
	setvar VAR_0x8008, 2
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_QUALOT_BERRY:
	setvar VAR_0x8009, ITEM_QUALOT_BERRY
	setvar VAR_0x8008, 2
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_HONDEW_BERRY:
	setvar VAR_0x8009, ITEM_HONDEW_BERRY
	setvar VAR_0x8008, 2
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_JABOCA_BERRY:
	setvar VAR_0x8009, ITEM_JABOCA_BERRY
	setvar VAR_0x8008, 8
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_ROWAP_BERRY:
	setvar VAR_0x8009, ITEM_ROWAP_BERRY
	setvar VAR_0x8008, 8
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_EventScript_Tower_ENIGMA_BERRY:
	setvar VAR_0x8009, ITEM_ENIGMA_BERRY
	setvar VAR_0x8008, 8
	goto SE_BPShop_EventScript_Confirm

SE_BPShop_Text_Tower_EXP_CANDY_S:
	.string "Exp. Candy S 2BP$"
SE_BPShop_Text_Tower_EXP_CANDY_M:
	.string "Exp. Candy M 4BP$"
SE_BPShop_Text_Tower_EXP_CANDY_L:
	.string "Exp. Candy L 8BP$"
SE_BPShop_Text_Tower_EXP_CANDY_XL:
	.string "Exp. Candy XL 16BP$"
SE_BPShop_Text_Tower_DYNAMAX_CANDY:
	.string "Dynamax Candy 8BP$"
SE_BPShop_Text_Tower_HEALTH_FEATHER:
	.string "Health Feather 1BP$"
SE_BPShop_Text_Tower_MUSCLE_FEATHER:
	.string "Muscle Feather 1BP$"
SE_BPShop_Text_Tower_RESIST_FEATHER:
	.string "Resist Feather 1BP$"
SE_BPShop_Text_Tower_GENIUS_FEATHER:
	.string "Genius Feather 1BP$"
SE_BPShop_Text_Tower_CLEVER_FEATHER:
	.string "Clever Feather 1BP$"
SE_BPShop_Text_Tower_SWIFT_FEATHER:
	.string "Swift Feather 1BP$"
SE_BPShop_Text_Tower_POMEG_BERRY:
	.string "Pomeg Berry 2BP$"
SE_BPShop_Text_Tower_QUALOT_BERRY:
	.string "Qualot Berry 2BP$"
SE_BPShop_Text_Tower_HONDEW_BERRY:
	.string "Hondew Berry 2BP$"
SE_BPShop_Text_Tower_JABOCA_BERRY:
	.string "Jaboca Berry 8BP$"
SE_BPShop_Text_Tower_ROWAP_BERRY:
	.string "Rowap Berry 8BP$"
SE_BPShop_Text_Tower_ENIGMA_BERRY:
	.string "Enigma Berry 8BP$"

SE_BPShop_EventScript_BackToMenu::
	goto_if_eq VAR_TEMP_2, 1, SE_BPShop_EventScript_TowerMenu
	goto SE_BPShop_EventScript_PwtMenu
	end

SE_BPShop_EventScript_Confirm::
	bufferitemname STR_VAR_1, VAR_0x8009
	buffernumberstring STR_VAR_2, VAR_0x8008
	msgbox SE_BPShop_Text_Confirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_BPShop_EventScript_BackToMenu
	specialvar VAR_TEMP_1, GetFrontierBattlePoints
	goto_if_lt VAR_TEMP_1, VAR_0x8008, SE_BPShop_EventScript_NotEnough
	checkitemspace VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, SE_BPShop_EventScript_BagFull
	copyvar VAR_0x8004, VAR_0x8008
	special TakeFrontierBattlePoints
	additem VAR_0x8009
	special UpdateBattlePointsWindow
	playse SE_SHOP
	msgbox BattleFrontier_ExchangeServiceCorner_Text_HereIsYourPrize, MSGBOX_DEFAULT
	goto SE_BPShop_EventScript_BackToMenu
	end

SE_BPShop_EventScript_NotEnough::
	msgbox BattleFrontier_ExchangeServiceCorner_Text_DontHaveEnoughPoints, MSGBOX_DEFAULT
	goto SE_BPShop_EventScript_BackToMenu
	end

SE_BPShop_EventScript_BagFull::
	msgbox SE_BPShop_Text_BagFull, MSGBOX_DEFAULT
	goto SE_BPShop_EventScript_BackToMenu
	end

SE_BPShop_EventScript_Goodbye::
	msgbox BattleFrontier_ExchangeServiceCorner_Text_ThankYouVisitWithPoints, MSGBOX_DEFAULT
	special CloseBattlePointsWindow
	release
	end

SE_BPShop_Text_Welcome:
	.string "Welcome! I trade Battle Points\n"
	.string "for rare items.\p"
	.string "You won't find these anywhere\n"
	.string "else, not even in the shops!$"

SE_BPShop_Text_WhichPrize:
	.string "Which item would you like?$"

SE_BPShop_Text_Confirm:
	.string "The {STR_VAR_1} for {STR_VAR_2} BP.\n"
	.string "Is that correct?$"

SE_BPShop_Text_BagFull:
	.string "Oh, your Bag has no room for it.$"


@ The PWT, the Battle Park and the Battle Frontier belong to the same organization and share Battle
@ Points: the first receptionist the player talks to issues the FRONTIER PASS.
SE_EventScript_CheckFrontierPass::
	goto_if_set FLAG_SYS_FRONTIER_PASS, SE_EventScript_CheckFrontierPassDone
	msgbox SE_Text_IssueFrontierPass, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass
	waitfanfare
	waitmessage
	msgbox BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass, MSGBOX_DEFAULT
	setflag FLAG_SYS_FRONTIER_PASS
	msgbox SE_Text_SameOrganization, MSGBOX_DEFAULT
SE_EventScript_CheckFrontierPassDone::
	return

SE_Text_IssueFrontierPass:
	.string "Oh, it's your first visit!\n"
	.string "Then you'll need a FRONTIER PASS.\p"
	.string "It keeps your Battle Points and\n"
	.string "your recorded battles. Here you are!$"

SE_Text_SameOrganization:
	.string "The PWT in Johto, the Battle Park\n"
	.string "in Sinnoh and the Battle Frontier\l"
	.string "in Hoenn are run by the same group.\p"
	.string "That's why they all share the same\n"
	.string "Battle Points. Use them anywhere!$"

SE_Text_AlreadyHaveFrontierPass:
	.string "Oh, I see you already have\n"
	.string "a FRONTIER PASS!\p"
	.string "So you've battled at the PWT in\n"
	.string "Johto or the Battle Park in Sinnoh.\p"
	.string "We're all part of the same group,\n"
	.string "so your Battle Points count here too.$"

SE_HyperTraining_EventScript_Start:
	msgbox SE_HyperTraining_Text_PickCap
	dynmultipush SE_HyperTraining_Text_Silver, 0
	dynmultipush SE_HyperTraining_Text_Gold, 1
	dynmultipush gText_Cancel, 255
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_gt VAR_RESULT, 1, SE_BPShop_EventScript_TowerMenu
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_TEMP_3, ITEM_BOTTLE_CAP
	call_if_eq VAR_0x8005, 1, SE_HyperTraining_EventScript_SetGold
	checkitem VAR_TEMP_3
	goto_if_eq VAR_RESULT, FALSE, SE_HyperTraining_EventScript_NoCap
	special CloseBattlePointsWindow
	msgbox SE_HyperTraining_Text_WhichMon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SE_HyperTraining_EventScript_Return
	setvar VAR_0x8005, NUM_STATS
	goto_if_eq VAR_TEMP_3, ITEM_GOLD_BOTTLE_CAP, SE_HyperTraining_EventScript_Confirm
	msgbox SE_HyperTraining_Text_WhichStat
	dynmultipush SE_HyperTraining_Text_HP, STAT_HP
	dynmultipush SE_HyperTraining_Text_Attack, STAT_ATK
	dynmultipush SE_HyperTraining_Text_Defense, STAT_DEF
	dynmultipush SE_HyperTraining_Text_SpAtk, STAT_SPATK
	dynmultipush SE_HyperTraining_Text_SpDef, STAT_SPDEF
	dynmultipush SE_HyperTraining_Text_Speed, STAT_SPEED
	dynmultipush gText_Cancel, 255
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, NUM_STATS, SE_HyperTraining_EventScript_Return
	copyvar VAR_0x8005, VAR_RESULT

SE_HyperTraining_EventScript_Confirm:
	msgbox SE_HyperTraining_Text_Confirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_HyperTraining_EventScript_Return
	specialvar VAR_RESULT, SE_TryHyperTraining
	goto_if_eq VAR_RESULT, FALSE, SE_HyperTraining_EventScript_Cannot
	msgbox SE_HyperTraining_Text_Done
	goto SE_HyperTraining_EventScript_Return

SE_HyperTraining_EventScript_SetGold:
	setvar VAR_TEMP_3, ITEM_GOLD_BOTTLE_CAP
	return

SE_HyperTraining_EventScript_NoCap:
	msgbox SE_HyperTraining_Text_NoCap
	goto SE_BPShop_EventScript_TowerMenu

SE_HyperTraining_EventScript_Cannot:
	msgbox SE_HyperTraining_Text_Cannot
SE_HyperTraining_EventScript_Return:
	special ShowBattlePointsWindow
	goto SE_BPShop_EventScript_TowerMenu

SE_HyperTraining_Text_Option:
	.string "Hyper Training$"
SE_HyperTraining_Text_PickCap:
	.string "A Bottle Cap trains one stat.\n"
	.string "A Gold Bottle Cap trains them all.$"
SE_HyperTraining_Text_Silver:
	.string "Bottle Cap$"
SE_HyperTraining_Text_Gold:
	.string "Gold Bottle Cap$"
SE_HyperTraining_Text_WhichMon:
	.string "Which Pokémon should I train?$"
SE_HyperTraining_Text_WhichStat:
	.string "Which stat should I train?$"
SE_HyperTraining_Text_HP:
	.string "HP$"
SE_HyperTraining_Text_Attack:
	.string "Attack$"
SE_HyperTraining_Text_Defense:
	.string "Defense$"
SE_HyperTraining_Text_SpAtk:
	.string "Sp. Atk$"
SE_HyperTraining_Text_SpDef:
	.string "Sp. Def$"
SE_HyperTraining_Text_Speed:
	.string "Speed$"
SE_HyperTraining_Text_Confirm:
	.string "Trade the cap for Hyper Training?$"
SE_HyperTraining_Text_NoCap:
	.string "You'll need the right Bottle Cap.$"
SE_HyperTraining_Text_Cannot:
	.string "I can't train those stats on this\n"
	.string "Pokémon. Keep your Bottle Cap.$"
SE_HyperTraining_Text_Done:
	.string "Hyper Training is complete!$"

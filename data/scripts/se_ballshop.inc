@ Super Emerald: Poké Ball counter in the four department stores
@ (Lilycove 2F, Goldenrod 2F, Celadon 2F and Veilstone 1F). The clerk asks
@ which counter the player wants; every Poké Ball is sold except the Master
@ Ball and the Beast Ball.

@ Call after lock/faceplayer. Returns with VAR_RESULT 0 (usual shop) or ends
@ the script itself (Poké Ball counter or cancel).
SE_EventScript_DeptStoreChooseCounter::
	message gText_HowMayIServeYou
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SE_Text_CounterShop, SE_Text_CounterBalls, SE_Text_CounterCancel
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	goto_if_eq VAR_RESULT, 1, SE_EventScript_DeptStoreBallCounter
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SE_EventScript_DeptStoreBallCounter::
	message gText_HowMayIServeYou
	waitmessage
	pokemart SE_Pokemart_AllBalls
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SE_Text_CounterShop:
	.string "Shop$"

SE_Text_CounterBalls:
	.string "Poké Balls$"

SE_Text_CounterCancel:
	.string "Cancel$"

	.align 2
SE_Pokemart_AllBalls:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_PREMIER_BALL
	.2byte ITEM_HEAL_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_TIMER_BALL
	.2byte ITEM_QUICK_BALL
	.2byte ITEM_REPEAT_BALL
	.2byte ITEM_LUXURY_BALL
	.2byte ITEM_LEVEL_BALL
	.2byte ITEM_LURE_BALL
	.2byte ITEM_MOON_BALL
	.2byte ITEM_FRIEND_BALL
	.2byte ITEM_LOVE_BALL
	.2byte ITEM_FAST_BALL
	.2byte ITEM_HEAVY_BALL
	.2byte ITEM_DREAM_BALL
	.2byte ITEM_SAFARI_BALL
	.2byte ITEM_SPORT_BALL
	.2byte ITEM_PARK_BALL
	.2byte ITEM_CHERISH_BALL
	.2byte ITEM_STRANGE_BALL
	pokemartlistend

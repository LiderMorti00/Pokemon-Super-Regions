MauvilleCity_BikeShop_MapScripts::
	.byte 0

MauvilleCity_BikeShop_EventScript_Rydel::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BIKE, MauvilleCity_BikeShop_EventScript_AskSwitchBikes
	goto_if_set FLAG_DECLINED_BIKE, MauvilleCity_BikeShop_EventScript_SkipGreeting
	msgbox MauvilleCity_BikeShop_Text_RydelGreeting, MSGBOX_DEFAULT
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_SkipGreeting::
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_ChooseBike::
	message MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne
	waitmessage
	multichoice 21, 8, MULTI_BIKE, TRUE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_GetMachBike
	case 1, MauvilleCity_BikeShop_EventScript_GetAcroBike
	end

MauvilleCity_BikeShop_EventScript_NotFar::
	setflag FLAG_DECLINED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_YesFar::
	setflag FLAG_RECEIVED_BIKE
	goto MauvilleCity_BikeShop_EventScript_ChooseBike
	end

MauvilleCity_BikeShop_EventScript_GetMachBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseMachBike, MSGBOX_DEFAULT
	giveitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_GetAcroBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseAcroBike, MSGBOX_DEFAULT
	giveitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes, MSGBOX_DEFAULT
	special SwapRegisteredBike
	release
	end

MauvilleCity_BikeShop_EventScript_AskSwitchBikes::
	@ Super Emerald: Rydel's errands (one per bike) and the Combined Bike
	specialvar VAR_RESULT, SE_GetRydelStatus
	goto_if_eq VAR_RESULT, SE_RYDEL_STATUS_COMBINED, MauvilleCity_BikeShop_EventScript_CombinedBikeChat
	goto_if_eq VAR_RESULT, SE_RYDEL_STATUS_READY, MauvilleCity_BikeShop_EventScript_GiveCombinedBike
	call_if_eq VAR_RESULT, SE_RYDEL_STATUS_NOT_OFFERED, MauvilleCity_BikeShop_EventScript_OfferErrands
	call_if_eq VAR_RESULT, SE_RYDEL_STATUS_NONE_DONE, MauvilleCity_BikeShop_EventScript_RemindErrands
	call_if_eq VAR_RESULT, SE_RYDEL_STATUS_MACH_DONE, MauvilleCity_BikeShop_EventScript_MachErrandDone
	call_if_eq VAR_RESULT, SE_RYDEL_STATUS_ACRO_DONE, MauvilleCity_BikeShop_EventScript_AcroErrandDone
	msgbox MauvilleCity_BikeShop_Text_WantToSwitchBikes, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_SwitchBikes
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_KeepBike
	end

@ If the player does not have a bike on them Rydel assumes its stored in the PC
MauvilleCity_BikeShop_EventScript_SwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_IllSwitchBikes, MSGBOX_DEFAULT
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchAcroForMach
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchMachForAcro
	msgbox MauvilleCity_BikeShop_Text_OhYourBikeIsInPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_OfferErrands::
	msgbox MauvilleCity_BikeShop_Text_OfferErrands, MSGBOX_DEFAULT
	special SE_RydelOfferErrands
	return

MauvilleCity_BikeShop_EventScript_RemindErrands::
	msgbox MauvilleCity_BikeShop_Text_RemindErrands, MSGBOX_DEFAULT
	return

MauvilleCity_BikeShop_EventScript_MachErrandDone::
	msgbox MauvilleCity_BikeShop_Text_MachErrandDone, MSGBOX_DEFAULT
	return

MauvilleCity_BikeShop_EventScript_AcroErrandDone::
	msgbox MauvilleCity_BikeShop_Text_AcroErrandDone, MSGBOX_DEFAULT
	return

MauvilleCity_BikeShop_EventScript_GiveCombinedBike::
	msgbox MauvilleCity_BikeShop_Text_BothErrandsDone, MSGBOX_DEFAULT
	specialvar VAR_RESULT, SE_RydelGiveCombinedBike
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_BikeShop_EventScript_BringYourBike
	msgreceiveditem MauvilleCity_BikeShop_Text_GotCombinedBike, ITEM_COMBINED_BIKE, 1, MUS_OBTAIN_ITEM
	msgbox MauvilleCity_BikeShop_Text_HowCombinedBikeWorks, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_BringYourBike::
	msgbox MauvilleCity_BikeShop_Text_BringYourBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_CombinedBikeChat::
	msgbox MauvilleCity_BikeShop_Text_HowCombinedBikeWorks, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_KeepBike::
	msgbox MauvilleCity_BikeShop_Text_HappyYouLikeIt, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_SwitchAcroForMach::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedAcroForMach, MSGBOX_DEFAULT
	removeitem ITEM_ACRO_BIKE
	giveitem ITEM_MACH_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_SwitchMachForAcro::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedMachForAcro, MSGBOX_DEFAULT
	removeitem ITEM_MACH_BIKE
	giveitem ITEM_ACRO_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_Assistant::
	msgbox MauvilleCity_BikeShop_Text_HandbooksAreInBack, MSGBOX_NPC
	end

MauvilleCity_BikeShop_EventScript_MachBikeHandbook::
	message MauvilleCity_BikeShop_Text_MachHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage::
	multichoice 0, 0, MULTI_MACH_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_HowToRide
	case 1, MauvilleCity_BikeShop_EventScript_HowToTurn
	case 2, MauvilleCity_BikeShop_EventScript_SandySlopes
	case 3, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	end

MauvilleCity_BikeShop_EventScript_HowToRide::
	message MauvilleCity_BikeShop_Text_HowToRideMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_HowToTurn::
	message MauvilleCity_BikeShop_Text_HowToTurnMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_SandySlopes::
	message MauvilleCity_BikeShop_Text_SandySlopes
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitMachHandbook::
	release
	end

MauvilleCity_BikeShop_EventScript_AcroBikeHandbook::
	message MauvilleCity_BikeShop_Text_AcroHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage::
	multichoice 0, 0, MULTI_ACRO_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_Wheelies
	case 1, MauvilleCity_BikeShop_EventScript_BunnyHops
	case 2, MauvilleCity_BikeShop_EventScript_Jumps
	case 3, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	end

MauvilleCity_BikeShop_EventScript_Wheelies::
	message MauvilleCity_BikeShop_Text_Wheelies
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_BunnyHops::
	message MauvilleCity_BikeShop_Text_BunnyHops
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_Jumps::
	message MauvilleCity_BikeShop_Text_Jumps
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitAcroHandbook::
	release
	end

MauvilleCity_BikeShop_Text_RydelGreeting:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, well, what have we here?\n"
	.string "A most energetic customer!\p"
	.string "Me? You may call me Rydel.\n"
	.string "I'm the owner of this cycle shop.$"

MauvilleCity_BikeShop_Text_DidYouComeFromFarAway:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your RUNNING SHOES…\n"
	.string "They're awfully filthy.\p"
	.string "Did you come from far away?$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Is that right?\p"
	.string "Then, I guess you have no need for\n"
	.string "any of my BIKES.$"

MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hm, hm… … … … …\p"
	.string "You're saying that you came all this\n"
	.string "way from Littleroot?\p"
	.string "My goodness!\n"
	.string "That's ridiculously far!\p"
	.string "If you had one of my BIKES, you could\n"
	.string "go anywhere easily while feeling the\l"
	.string "gentle caress of the wind!\p"
	.string "I'll tell you what!\n"
	.string "I'll give you a BIKE!\p"
	.string "Oh, wait a second!\p"
	.string "I forgot to tell you that there are\n"
	.string "two kinds of BIKES!\p"
	.string "They are the MACH BIKE and\n"
	.string "the ACRO BIKE!\p"
	.string "The MACH BIKE is for cyclists who want\n"
	.string "to feel the wind with their bodies!\p"
	.string "And an ACRO BIKE is for those who\n"
	.string "prefer technical rides!\p"
	.string "I'm a real sweetheart, so you can\n"
	.string "have whichever one you like!\p"
	.string "Which one will you choose?$"

MauvilleCity_BikeShop_Text_ChoseMachBike:
	.string "{PLAYER} chose the MACH BIKE.$"

MauvilleCity_BikeShop_Text_ChoseAcroBike:
	.string "{PLAYER} chose the ACRO BIKE.$"

MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} If you get the urge to switch\n"
	.string "BIKES, just come see me!$"

MauvilleCity_BikeShop_Text_WantToSwitchBikes:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh? Were you thinking about\n"
	.string "switching BIKES?$"

MauvilleCity_BikeShop_Text_IllSwitchBikes:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Okay, no problem!\n"
	.string "I'll switch BIKES for you!$"

MauvilleCity_BikeShop_Text_ExchangedMachForAcro:
	.string "{PLAYER} got the MACH BIKE exchanged\n"
	.string "for an ACRO BIKE.$"

MauvilleCity_BikeShop_Text_ExchangedAcroForMach:
	.string "{PLAYER} got the ACRO BIKE exchanged\n"
	.string "for a MACH BIKE.$"

MauvilleCity_BikeShop_Text_HappyYouLikeIt:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Good, good!\n"
	.string "I'm happy that you like it!$"

MauvilleCity_BikeShop_Text_OhYourBikeIsInPC:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh? What happened to that BIKE\n"
	.string "I gave you?\p"
	.string "Oh, I get it, you stored it using your PC.\p"
	.string "Well, take it out of PC storage,\n"
	.string "and I'll be happy to exchange it!\p"
	.string "May the wind always be at your back\n"
	.string "on your adventure!$"

MauvilleCity_BikeShop_Text_HandbooksAreInBack:
	.string "I'm learning about BIKES while\n"
	.string "I work here.\p"
	.string "If you need advice on how to ride your\n"
	.string "BIKE, there're a couple handbooks in\l"
	.string "the back.$"

MauvilleCity_BikeShop_Text_MachHandbookWhichPage:
	.string "It's a handbook on the MACH BIKE.\p"
	.string "Which page do you want to read?$"

MauvilleCity_BikeShop_Text_HowToRideMachBike:
	.string "A BIKE moves in the direction that\n"
	.string "the + Control Pad is pressed.\p"
	.string "It will speed up once it gets rolling.\p"
	.string "To stop, release the + Control Pad.\n"
	.string "The BIKE will slow to a stop.\p"
	.string "Want to read a different page?$"

MauvilleCity_BikeShop_Text_HowToTurnMachBike:
	.string "A MACH BIKE is speedy, but it can't\n"
	.string "stop very quickly.\p"
	.string "It gets a little tricky to get around\n"
	.string "a corner.\p"
	.string "Release the + Control Pad a little\n"
	.string "before the corner and slow down.\p"
	.string "Want to read a different page?$"

MauvilleCity_BikeShop_Text_SandySlopes:
	.string "There are small sandy slopes\n"
	.string "throughout the Hoenn region.\p"
	.string "The loose, crumbly sand makes it\n"
	.string "impossible to climb normally.\p"
	.string "But if you have a MACH BIKE, you can\n"
	.string "zip up a sandy slope.\p"
	.string "Want to read a different page?$"

MauvilleCity_BikeShop_Text_AcroHandbookWhichPage:
	.string "It's a handbook on the ACRO BIKE.\p"
	.string "Which page do you want to read?$"

MauvilleCity_BikeShop_Text_Wheelies:
	.string "Press the B Button while riding,\n"
	.string "and the front wheel lifts up.\p"
	.string "You can zip around with the front\n"
	.string "wheel up using the + Control Pad.\p"
	.string "This technique is called a wheelie.\p"
	.string "Want to read a different page?$"

MauvilleCity_BikeShop_Text_BunnyHops:
	.string "Keeping the B Button pressed,\n"
	.string "your BIKE can hop on the spot.\p"
	.string "This technique is called a bunny hop.\p"
	.string "You can ride while hopping, too.\p"
	.string "Want to read a different page?$"

MauvilleCity_BikeShop_Text_Jumps:
	.string "Press the B Button and the + Control\n"
	.string "Pad at the same time to jump.\p"
	.string "Press the + Control Pad to the side\n"
	.string "to jump sideways.\p"
	.string "Press it backwards to make the BIKE\n"
	.string "change directions while jumping.\p"
	.string "Want to read a different page?$"


MauvilleCity_BikeShop_Text_OfferErrands:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm building a BIKE that\n"
	.string "does everything. Help me test it!\p"
	.string "Ride CYCLING ROAD on ROUTE 110\n"
	.string "on the MACH BIKE in under a minute.\p"
	.string "And ride 20 steps along the white\n"
	.string "rails of ROUTE 119 on the ACRO BIKE.\p"
	.string "Do them in any order. I'll switch\n"
	.string "your BIKE whenever you want.$"

MauvilleCity_BikeShop_Text_RemindErrands:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My tests: CYCLING ROAD in\n"
	.string "under a minute on the MACH BIKE,\p"
	.string "and 20 steps on the white rails of\n"
	.string "ROUTE 119 on the ACRO BIKE.$"

MauvilleCity_BikeShop_Text_MachErrandDone:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your CYCLING ROAD run was\n"
	.string "great! Now the ACRO BIKE test:\p"
	.string "20 steps on the white rails\n"
	.string "of ROUTE 119.$"

MauvilleCity_BikeShop_Text_AcroErrandDone:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You rode the rails of\n"
	.string "ROUTE 119! Now the MACH BIKE test:\p"
	.string "CYCLING ROAD on ROUTE 110\n"
	.string "in under a minute.$"

MauvilleCity_BikeShop_Text_BothErrandsDone:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You passed both tests!\n"
	.string "My new BIKE is ready.\p"
	.string "Let me take your BIKE and give\n"
	.string "you the COMBINED BIKE instead!$"

MauvilleCity_BikeShop_Text_GotCombinedBike:
	.string "{PLAYER} got the COMBINED BIKE!$"

MauvilleCity_BikeShop_Text_HowCombinedBikeWorks:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The COMBINED BIKE has a\n"
	.string "MACH mode and an ACRO mode.\p"
	.string "While riding, press A with nothing\n"
	.string "in front of you to switch modes.\p"
	.string "Hold B in ACRO mode to hop.\n"
	.string "Enjoy the ride!$"

MauvilleCity_BikeShop_Text_BringYourBike:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rydel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh? You don't have your\n"
	.string "BIKE with you.\p"
	.string "Bring it from your PC and I'll\n"
	.string "upgrade it for you.$"

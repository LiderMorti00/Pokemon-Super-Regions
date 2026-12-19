BugContest_EventScript_Start::
	end

BugContest_EventScript_WhiteOut::
	lockall
	delay 200
	msgbox BugContest_Text_WhiteOut, MSGBOX_DEFAULT
	closemessage
	goto BugContest_EventScript_End
	end

BugContest_EventScript_TimesUp::
	lockall
	playse SE_DING_DONG
	msgbox BugContest_Text_TimesUp, MSGBOX_DEFAULT
	closemessage
	waitse
	getpartysize
	goto_if_lt VAR_RESULT, 2, BugContest_EventScript_Didntcatch
	fadescreen FADE_TO_BLACK
	setvar VAR_BUG_CONTEST_STATE, 3

	msgbox BugContest_Text_Judging0, MSGBOX_DEFAULT
	closemessage
	BugContest_EventScript_TimesUp2::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, BugContest_EventScript_ConfirmNoSubmission
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, 0, BugContest_EventScript_WrongChoiceMon
	fadescreen FADE_TO_BLACK
	warp MAP_NATIONAL_PARK_BUG_CONTEST_HNS, 5
	waitstate
	delay 90
	end

BugContest_EventScript_ConfirmNoSubmission::
	msgbox BugContest_Text_ConfirmNoSubmission, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BugContest_EventScript_TimesUp2
	closemessage
	fadescreen FADE_TO_BLACK
	goto BugContest_EventScript_End
	end

BugContest_Text_ConfirmNoSubmission:
	.string "Leave without keeping a Pokémon\n"
	.string "from this contest?$"

BugContest_EventScript_WrongChoiceMon::
	msgbox BugContest_Text_WrongChoiceMon, MSGBOX_DEFAULT
	goto BugContest_EventScript_TimesUp2
	end

BugContestEventScript_Judging::
	msgbox BugContest_Text_Judging1, MSGBOX_DEFAULT
	closemessage
	special JudgeBugContestMon
	call_if_eq VAR_RESULT, 1, BugContest_EventScript_First
	call_if_eq VAR_RESULT, 2, BugContest_EventScript_Second
	call_if_eq VAR_RESULT, 3, BugContest_EventScript_Third
	special TransferBugContestMon
	call BugContest_EventScript_ShowTransferResult
	delay 20
	giveitem VAR_0x8005
	playse SE_SUCCESS
	waitse
	msgbox BugContest_Text_TakePartInFuture, MSGBOX_DEFAULT
	closemessage
	goto BugContest_EventScript_End
	end

BugContest_EventScript_ShowTransferResult::
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, BugContest_EventScript_TransferToParty
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, BugContest_EventScript_NoRoomForCatch
BugContest_EventScript_TransferToPC::
	msgbox BugContest_Text_TransferAndReturn, MSGBOX_DEFAULT
	return

BugContest_EventScript_TransferToParty::
	msgbox BugContest_Text_TransferToParty, MSGBOX_DEFAULT
	return

BugContest_EventScript_NoRoomForCatch::
	msgbox BugContest_Text_NoRoomForCatch, MSGBOX_DEFAULT
	return

BugContest_EventScript_Didntcatch::
	msgbox BugContest_Text_DidntCatch, MSGBOX_DEFAULT
	playse SE_SUCCESS
	closemessage
	fadescreen FADE_TO_BLACK
	goto BugContest_EventScript_End
	end

BugContest_EventScript_First::
	msgbox BugContest_Text_First1, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_First2, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_First3, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	return

BugContest_EventScript_Second::
	msgbox BugContest_Text_Second1, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_Second2, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_Second3, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	return

BugContest_EventScript_Third::
	msgbox BugContest_Text_Third1, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_Third2, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox BugContest_Text_Third3, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	return

BugContest_EventScript_End::
	setflag FLAG_DAILY_BUG_CONTEST_COMPLETED
	special LoadPlayerParty
	special HealPlayerParty
	special ExitBugContestMode
	setvar VAR_BUG_CONTEST_STATE, 0
	special RemoveSportBalls
	goto_if_eq VAR_BUG_CONTEST_GATE, 2, BugContest_EventScript_SideEnd
	goto_if_eq VAR_BUG_CONTEST_GATE, 1, BugContest_EventScript_SouthEnd
	goto_if_eq VAR_TEMP_1, 1, BugContest_EventScript_SideEnd
BugContest_EventScript_SouthEnd::
	setvar VAR_BUG_CONTEST_GATE, 0
	warp MAP_GATE_NATIONAL_PARK_HNS, 7, 2
	waitstate
	releaseall
	end

BugContest_EventScript_SideEnd::
	setvar VAR_BUG_CONTEST_GATE, 0
	warp MAP_GATE_NATIONAL_PARK_HNS, 35, 7
	waitstate
	releaseall
	end

BugContest_Text_Judging0::
	.string "The contest has now concluded.\n"
	.string "Please pick the Pokémon you would\l"
	.string "like to keep and have judged.$"

BugContest_Text_Judging1::
	.string "We will now judge the Pokémon\n"
	.string "you've caught.\p"
	.string "……………….\n"
	.string "……………….\p"
	.string "We have chosen the winners! Are\n"
	.string "ready for this?$"

BugContest_Text_WrongChoiceMon:
	.string "Please pick the Pokémon you would\n"
	.string "like to keep and have judged.$"

BugContest_Text_DidntCatch:
	.string "Oh no! You didn't catch a Pokémon.\n"
	.string "You've forfeited the competition.\p"
	.string "Your party will now be returned.$"

BugContest_Text_TimesUp:
	.string "Ding-dong! Time's up!$"

BugContest_Text_WhiteOut:
	.string "{PLAYER} is out of useable Pokémon.\n"
	.string "{PLAYER} forfeited the contest.$"

BugContest_Text_First1:
	.string "Placing third is the COOLTRAINER\n"
	.string "Belinda, who caught a wriggling\l"
	.string "Butterfree!$"
BugContest_Text_First2:
	.string "Placing second is the BUGCATCHER\n"
	.string "Shaun, who caught a writhing\l"
	.string "Pinsir!$"
BugContest_Text_First3:
	.string "This Bug-Catching Contest Winner\n"
	.string "is…\p"
	.string "{PLAYER}, who caught a whopping\n"
	.string "{STR_VAR_1}!$"

BugContest_Text_Second1:
	.string "Placing third is the COOLTRAINER\n"
	.string "Belinda, who caught a wriggling\l"
	.string "Butterfree!$"
BugContest_Text_Second2:
	.string "Placing second is {PLAYER}, who\n"
	.string "caught a writhing {STR_VAR_1}!$"
BugContest_Text_Second3:
	.string "This Bug-Catching Contest Winner\n"
	.string "is…\p"
	.string "BUGCATCHER Shaun, who caught a\n"
	.string "whopping Pinsir!$"

BugContest_Text_Third1:
	.string "Placing third is {PLAYER}, who\n"
	.string "caught a wriggling {STR_VAR_1}!$"
BugContest_Text_Third2:
	.string "Placing second is the COOLTRAINER\n"
	.string "Belinda, who caught a writhing\l"
	.string "Butterfree!$"
BugContest_Text_Third3:
	.string "This Bug-Catching Contest Winner\n"
	.string "is…\p"
	.string "BUGCATCHER Shaun, who caught a\n"
	.string "whopping Pinsir!$"

BugContest_Text_TakePartInFuture:
	.string "Thank you for participating!\n"
	.string "We hope you'll take part in the\l"
	.string "future.$"

BugContest_Text_TransferAndReturn:
	.string "Your chosen BUG Pokémon will now\n"
	.string "be sent to the PC and your party\l"
	.string "will be returned to you.$"

BugContest_Text_TransferToParty:
	.string "Your PC is full, so your catch will\n"
	.string "join the rest of your party.$"

BugContest_Text_NoRoomForCatch:
	.string "Your PC and party are full, so we\n"
	.string "can't send you the Pokémon you caught.$"

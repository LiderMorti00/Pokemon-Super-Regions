@ Original starter orientation for the Heart & Soul campaign prototype.
@ A zero campaign variable keeps all shared-edition map behavior unchanged.
RegionsHS_Lab_OnFrame::
    map_script_2 VAR_REGIONS_HS_INTRO, REGIONS_HS_INTRO_PENDING, RegionsHS_StarterOrientation
    .2byte 0

RegionsHS_StarterOrientation::
    lockall
    msgbox RegionsHS_Text_Orientation, MSGBOX_DEFAULT
RegionsHS_SelectStarter:
    multichoice 0, 0, MULTI_REGIONS_HS_STARTER, TRUE
    switch VAR_RESULT
    case 0, RegionsHS_PickCyndaquil
    case 1, RegionsHS_PickTotodile
    case 2, RegionsHS_PickChikorita
    goto RegionsHS_SelectStarter

RegionsHS_PickCyndaquil:
    setvar VAR_0x8004, SPECIES_CYNDAQUIL
    setvar VAR_0x8005, 1
    goto RegionsHS_ConfirmStarter

RegionsHS_PickTotodile:
    setvar VAR_0x8004, SPECIES_TOTODILE
    setvar VAR_0x8005, 2
    goto RegionsHS_ConfirmStarter

RegionsHS_PickChikorita:
    setvar VAR_0x8004, SPECIES_CHIKORITA
    setvar VAR_0x8005, 3

RegionsHS_ConfirmStarter:
    showmonpic VAR_0x8004, 10, 3
    bufferspeciesname STR_VAR_1, VAR_0x8004
    msgbox RegionsHS_Text_Confirm, MSGBOX_YESNO
    hidemonpic
    goto_if_ne VAR_RESULT, YES, RegionsHS_SelectStarter
    givemon VAR_0x8004, 5, ITEM_NONE
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RegionsHS_StarterReceived
    @ Fresh saves have an empty party. Do not mark the intro complete if a gift fails.
    msgbox RegionsHS_Text_GiftFailed, MSGBOX_DEFAULT
    releaseall
    end

RegionsHS_StarterReceived:
    copyvar VAR_SE_JOHTO_STARTER, VAR_0x8005
    setflag FLAG_SYS_POKEMON_GET
    setflag FLAG_SYS_POKEDEX_GET
    special EnableNationalPokedex
    setflag FLAG_SYS_B_DASH
    setflag FLAG_J_ADVENTURE_STARTED
    setvar VAR_REGIONS_HS_INTRO, REGIONS_HS_INTRO_COMPLETE
    setrespawn HEAL_LOCATION_NEW_BARK_TOWN_HNS
    giveitem ITEM_POKE_BALL, 5
    giveitem ITEM_POTION, 3
    msgbox RegionsHS_Text_Departure, MSGBOX_DEFAULT
    releaseall
    end

RegionsHS_ElmTalk::
    msgbox RegionsHS_Text_ElmAdvice, MSGBOX_DEFAULT
    release
    end

RegionsHS_TownLass::
    msgbox RegionsHS_Text_TownLass, MSGBOX_NPC
    end

RegionsHS_TownResident::
    msgbox RegionsHS_Text_TownResident, MSGBOX_NPC
    end

RegionsHS_Text_Orientation:
    .string "Welcome to the lab, {PLAYER}!\p"
    .string "We're studying how wild Pokémon\n"
    .string "adapt to Johto's environments.\p"
    .string "I want you to record what you see\n"
    .string "as you explore the region.\p"
    .string "Choose a partner to travel with.$"

RegionsHS_Text_Confirm:
    .string "Choose {STR_VAR_1} as your\n"
    .string "research partner?$"

RegionsHS_Text_GiftFailed:
    .string "Something went wrong with the gift.\n"
    .string "Let's try again.$"

RegionsHS_Text_Departure:
    .string "Your Pokédex is ready. Here are\n"
    .string "some supplies for the road.\p"
    .string "Visit the towns to the west and\n"
    .string "learn how trainers raise Pokémon.\p"
    .string "Come back whenever you need a rest.$"

RegionsHS_Text_ElmAdvice:
    .string "Take your time exploring the region.\p"
    .string "Every new observation matters.$"

RegionsHS_Text_TownLass:
    .string "Starting a field survey today?\n"
    .string "Good luck on the road!$"

RegionsHS_Text_TownResident:
    .string "The lab's researchers often stop\n"
    .string "here to rest after their trips.$"

RegionsHS_VioletGymGuide::
    goto_if_set FLAG_JOHTO_BADGE1_GET, RegionsHS_VioletFieldReport
    msgbox RegionsHS_Text_VioletGymGuide, MSGBOX_DEFAULT
    release
    end

RegionsHS_Text_VioletGymGuide:
    .string "Train a balanced team before\n"
    .string "challenging this gym.\p"
    .string "Rock and Electric moves are useful\n"
    .string "against flying opponents.$"

@ An optional original field-report checkpoint. Reward only once, and only
@ after a successful bag insertion; never required for leaving Violet City.
RegionsHS_VioletFieldReport:
    goto_if_eq VAR_REGIONS_HS_FIELD_REPORT, 1, RegionsHS_VioletFieldReportDone
    msgbox RegionsHS_Text_FieldReport, MSGBOX_DEFAULT
    setvar VAR_0x8004, 1
    specialvar VAR_RESULT, ScriptGetPokedexInfo
    goto_if_lt VAR_0x8006, 3, RegionsHS_VioletFieldReportPending
    giveitem ITEM_GREAT_BALL, 3
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setvar VAR_REGIONS_HS_FIELD_REPORT, 1
RegionsHS_VioletFieldReportDone:
    msgbox RegionsHS_Text_FieldReportDone, MSGBOX_DEFAULT
    release
    end

RegionsHS_VioletFieldReportPending:
    msgbox RegionsHS_Text_FieldReportPending, MSGBOX_DEFAULT
    release
    end

RegionsHS_Text_FieldReport:
    .string "The lab asked us to collect data\n"
    .string "from the trainers passing through.\p"
    .string "Record three different Pokémon\n"
    .string "in your Pokédex and I'll give you\l"
    .string "supplies for your next survey.$"

RegionsHS_Text_FieldReportPending:
    .string "There are still entries to fill.\p"
    .string "You can travel onward, or finish\n"
    .string "your report here whenever you like.$"

RegionsHS_Text_FieldReportDone:
    .string "Thanks for your observations!\p"
    .string "Try the southern trails next.\n"
    .string "There's a different habitat beyond\l"
    .string "the caverns.$"

@ Optional field survey: a confirmed visit, not a mandatory obstacle.
RegionsHS_AzaleaSurvey::
    goto_if_eq VAR_REGIONS_HS_AZALEA_SURVEY, 3, RegionsHS_AzaleaSurveyDone
    goto_if_eq VAR_REGIONS_HS_AZALEA_SURVEY, 2, RegionsHS_AzaleaSurveyReward
    goto_if_eq VAR_REGIONS_HS_AZALEA_SURVEY, 1, RegionsHS_AzaleaSurveyPending
    setvar VAR_REGIONS_HS_AZALEA_SURVEY, 1
RegionsHS_AzaleaSurveyPending:
    msgbox RegionsHS_Text_AzaleaSurvey, MSGBOX_DEFAULT
    release
    end

RegionsHS_WellTransition::
    goto_if_ne VAR_REGIONS_HS_AZALEA_SURVEY, 1, RegionsHS_WellTransitionEnd
    setvar VAR_REGIONS_HS_AZALEA_SURVEY, 2
RegionsHS_WellTransitionEnd:
    end

RegionsHS_AzaleaSurveyReward:
    msgbox RegionsHS_Text_AzaleaSurveyReward, MSGBOX_DEFAULT
    giveitem ITEM_SUPER_POTION, 2
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setvar VAR_REGIONS_HS_AZALEA_SURVEY, 3
RegionsHS_AzaleaSurveyDone:
    msgbox RegionsHS_Text_AzaleaSurveyDone, MSGBOX_DEFAULT
    release
    end

RegionsHS_Text_AzaleaSurvey:
    .string "The well is a good place to study\n"
    .string "how Pokémon live underground.\p"
    .string "Visit the first cavern and tell\n"
    .string "me what you find when you return.$"

RegionsHS_Text_AzaleaSurveyReward:
    .string "You've been down to the cavern!\p"
    .string "Here are some supplies for your\n"
    .string "next field visit.$"

RegionsHS_Text_AzaleaSurveyDone:
    .string "The forest is our next habitat\n"
    .string "to explore. Enjoy the shade!$"

@ Both the gym and the forest entrance offer the same key progression item.
RegionsHS_AzaleaGymGuide::
    goto_if_set FLAG_JOHTO_BADGE2_GET, RegionsHS_CutGift
    msgbox RegionsHS_Text_AzaleaGymGuide, MSGBOX_DEFAULT
    release
    end

RegionsHS_ForestOfficer::
    goto_if_set FLAG_JOHTO_BADGE2_GET, RegionsHS_CutGift
    msgbox RegionsHS_Text_ForestPending, MSGBOX_DEFAULT
    release
    end

RegionsHS_CutGift:
    checkitem ITEM_HM_CUT, 1
    goto_if_eq VAR_RESULT, TRUE, RegionsHS_CutGiftDone
    msgbox RegionsHS_Text_CutGift, MSGBOX_DEFAULT
    giveitem ITEM_HM_CUT, 1
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
RegionsHS_CutGiftDone:
    msgbox RegionsHS_Text_CutGiftDone, MSGBOX_DEFAULT
    release
    end

RegionsHS_Text_AzaleaGymGuide:
    .string "Bug Pokémon need varied habitats.\p"
    .string "Flying and Fire moves will help\n"
    .string "you here, so prepare your team.$"

RegionsHS_Text_ForestPending:
    .string "The forest trails are overgrown.\p"
    .string "Earn Azalea's badge first, then\n"
    .string "I can equip you for the trail.$"

RegionsHS_Text_CutGift:
    .string "You're ready for the woodland\n"
    .string "survey now. Take this HM.$"

RegionsHS_Text_CutGiftDone:
    .string "Teach Cut to a compatible\n"
    .string "Pokémon to clear small trees.$"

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
    msgbox RegionsHS_Text_VioletGymGuide, MSGBOX_DEFAULT
    release
    end

RegionsHS_Text_VioletGymGuide:
    .string "Train a balanced team before\n"
    .string "challenging this gym.\p"
    .string "Rock and Electric moves are useful\n"
    .string "against flying opponents.$"

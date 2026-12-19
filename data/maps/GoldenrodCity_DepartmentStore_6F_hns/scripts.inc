GoldenrodCity_DepartmentStore_6F_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_GoldenrodElevator_OnFrame
	.byte 0

GoldenrodDeptStore6_EventScript_Nerd::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_6FSuperNerd, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore_Text_6FSuperNerd::
    .string "If you're tired, try the vending\n"
    .string "machine's drinks.\p"
    .string "Your Pokémon will love them too.$"

GoldenrodDeptStore6_EventScript_Lass::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_6FLass, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore_Text_6FLass::
    .string "Do you listen to LUCKY CHANNEL?\p"
    .string "They say if you want to win,\n"
	.string "you should trade Pokémon with as\l"
    .string "many people as possible to get\l"
    .string "different ID numbers.\p"
	.string "However, trading isn't as widely\n"
	.string "available as it once was.$"

GoldenrodCity_DepartmentStore_6F_Text_ThisIsntAMon::
	.string "I'm looking for someone to trade\n"
	.string "Pokémon with…\p"
	.string "But nobody's interested today.$"

SE_J_GoldenrodCity_DepartmentStore_6F_hns_GoldenrodCity_DepartmentStore_6F_EventScript_Jose::
	msgbox GoldenrodCity_DepartmentStore_6F_Text_ThisIsntAMon, MSGBOX_NPC
	end

SE_J_GoldenrodCity_DepartmentStore_6F_hns_GoldenrodDeptStore_EventScript_VendingMachine::
	goto LilycoveCity_DepartmentStoreRooftop_EventScript_VendingMachine

GoldenrodDeptStore6_EventScript_Sign::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_6FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore_Text_6FDirectory::
    .string "Take a Break from Shopping!\p"
    .string "6F TRANQUIL SQUARE$"

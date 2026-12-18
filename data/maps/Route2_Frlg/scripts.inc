Route2_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RegionsKanto_Route2_OnTransition
	.byte 0

Route2_EventScript_RouteSign::
	msgbox Route2_Text_RouteSign, MSGBOX_SIGN
	end

Route2_EventScript_DiglettsCaveSign::
	msgbox Route2_Text_DiglettsCave, MSGBOX_SIGN
	end

Route2_Text_RouteSign::
	.string "Route 2\n"
	.string "Viridian City - Pewter City$"

Route2_Text_DiglettsCave::
	.string "Diglett's Cave$"



RegionsKanto_Route2_OnTransition::
	setflag FLAG_REGIONS_HIDE_ROUTE2_AIDE
	goto_if_ne VAR_REGIONS_CAMPAIGN, REGIONS_CAMPAIGN_KANTO, RegionsKanto_Route2_End
	clearflag FLAG_REGIONS_HIDE_ROUTE2_AIDE
RegionsKanto_Route2_End::
	end

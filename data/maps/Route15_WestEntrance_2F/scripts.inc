.equ REQUIRED_CAUGHT_MONS, 50

Route15_WestEntrance_2F_MapScripts::
	.byte 0

@ HACK: o assistente volta, mas em vez de entregar o EXP. SHARE ele faz o upgrade:
@ recolhe todo EXP. SHARE antigo (mochila, PC, segurado no time e nas caixas) e entrega
@ o EXP. SHARE item-chave, que liga e desliga pela mochila (EXP All da geracao 6).
Route15_WestEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE, Route15_WestEntrance_2F_EventScript_AlreadyUpgraded
	msgbox Route15_WestEntrance_2F_Text_UpgradeIfCaughtEnough, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route15_WestEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, REQUIRED_CAUGHT_MONS, Aide_EventScript_HaventCaughtEnough
	checkitemspace ITEM_EXP_SHARE_KEY
	goto_if_eq VAR_RESULT, FALSE, Aide_EventScript_NoRoomForItem
	msgbox Route15_WestEntrance_2F_Text_GreatLetMeUpgrade
	special RemoveAllExpShares
	giveitem_msg Route15_WestEntrance_2F_Text_ReceivedUpgradedExpShare, ITEM_EXP_SHARE_KEY
	setflag FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE
	setflag FLAG_EXP_SHARE_ON
	msgbox Route15_WestEntrance_2F_Text_ExplainUpgradedExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_AlreadyUpgraded::
	msgbox Route15_WestEntrance_2F_Text_ExplainUpgradedExpShare
	release
	end

Route15_WestEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, REQUIRED_CAUGHT_MONS
	bufferitemname STR_VAR_2, ITEM_EXP_SHARE
	return

Route15_WestEntrance_2F_EventScript_LeftBinoculars::
	lockall
	msgbox Route15_WestEntrance_2F_Text_LargeShiningBird
	showmonpic SPECIES_ARTICUNO, 10, 3
	delay 20
	waitbuttonpress
	hidemonpic
	setvar VAR_0x8004, SPECIES_ARTICUNO
	special SetSeenMon
	releaseall
	end

Route15_WestEntrance_2F_EventScript_RightBinoculars::
	msgbox Route15_WestEntrance_2F_Text_SmallIslandOnHorizon, MSGBOX_SIGN
	end

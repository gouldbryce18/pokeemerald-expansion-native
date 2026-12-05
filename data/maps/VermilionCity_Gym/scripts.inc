.set FOUND_FIRST_SWITCH, FLAG_TEMP_1
.set SWITCH1_ID,         VAR_0x8004
.set SWITCH2_ID,         VAR_0x8005
.set TRASH_CAN_ID,       VAR_0x8008

.set CHECK_VISITOR_STATE, 6
.set TYPE, VAR_0x8003
.set ARGUMENT, VAR_0x8004

VermilionCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Gs_VermilionCity_Gym_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Gs_VermilionCity_Gym_OnTransition
	.byte 0

Gs_VermilionCity_Gym_OnLoad::
	call_if_set FOUND_FIRST_SWITCH, Gs_VermilionCity_Gym_EventScript_SetOneBeamOff
	call_if_set FLAG_GS_FOUND_BOTH_VERMILION_GYM_SWITCHES, Gs_VermilionCity_Gym_EventScript_SetBeamsOff
	end

Gs_VermilionCity_Gym_EventScript_SetOneBeamOff::
	setmetatile 3, 6, METATILE_VermilionGym_Beam_Node_TopLeft_HalfOn, 1
	setmetatile 4, 6, METATILE_VermilionGym_Beam_Node_TopLeft_Edge_HalfOn, 1
	setmetatile 5, 6, METATILE_VermilionGym_Beam_MidTop_HalfOn, 1
	setmetatile 6, 6, METATILE_VermilionGym_Beam_Node_TopRight_Edge_HalfOn, 1
	setmetatile 7, 6, METATILE_VermilionGym_Beam_Node_TopRight_HalfOn, 1
	setmetatile 3, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_HalfOn, 1
	setmetatile 4, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_Edge_HalfOn, 1
	setmetatile 5, 7, METATILE_VermilionGym_Beam_MidBottom_HalfOn, 1
	setmetatile 6, 7, METATILE_VermilionGym_Beam_Node_BottomRight_Edge_HalfOn, 1
	setmetatile 7, 7, METATILE_VermilionGym_Beam_Node_BottomRight_HalfOn, 1
	return

Gs_VermilionCity_Gym_EventScript_SetBeamsOff::
	setmetatile 3, 6, METATILE_VermilionGym_Beam_Node_TopLeft_Off, 1
	setmetatile 4, 6, METATILE_VermilionGym_Beam_Node_TopLeft_Edge_Off, 0
	setmetatile 5, 6, METATILE_VermilionGym_Floor, 0
	setmetatile 6, 6, METATILE_VermilionGym_Beam_Node_TopRight_Edge_Off, 0
	setmetatile 7, 6, METATILE_VermilionGym_Beam_Node_TopRight_Off, 1
	setmetatile 3, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_Off, 1
	setmetatile 4, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_Edge_Off, 0
	setmetatile 5, 7, METATILE_VermilionGym_Floor, 0
	setmetatile 6, 7, METATILE_VermilionGym_Beam_Node_BottomRight_Edge_Off, 0
	setmetatile 7, 7, METATILE_VermilionGym_Beam_Node_BottomRight_Off, 1
	return

Gs_VermilionCity_Gym_OnTransition::
	call Gs_VermilionCity_Gym_EventScript_InitTrashCans
	end

Gs_VermilionCity_Gym_EventScript_InitTrashCans::
	goto_if_set FLAG_GS_FOUND_BOTH_VERMILION_GYM_SWITCHES, VermilionCity_Gym_EventScript_Return
	special SetVermilionTrashCans
	copyvar VAR_TEMP_0, SWITCH1_ID
	copyvar VAR_TEMP_1, SWITCH2_ID
	return

VermilionCity_Gym_EventScript_Return::
	end

Gs_VermilionCity_Gym_EventScript_TrashCan1::
	lockall
	setvar TRASH_CAN_ID, 1
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan2::
	lockall
	setvar TRASH_CAN_ID, 2
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan3::
	lockall
	setvar TRASH_CAN_ID, 3
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan4::
	lockall
	setvar TRASH_CAN_ID, 4
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan5::
	lockall
	setvar TRASH_CAN_ID, 5
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan6::
	lockall
	setvar TRASH_CAN_ID, 6
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan7::
	lockall
	setvar TRASH_CAN_ID, 7
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan8::
	lockall
	setvar TRASH_CAN_ID, 8
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan9::
	lockall
	setvar TRASH_CAN_ID, 9
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan10::
	lockall
	setvar TRASH_CAN_ID, 10
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan11::
	lockall
	setvar TRASH_CAN_ID, 11
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan12::
	lockall
	setvar TRASH_CAN_ID, 12
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan13::
	lockall
	setvar TRASH_CAN_ID, 13
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan14::
	lockall
	setvar TRASH_CAN_ID, 14
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan15::
	lockall
	setvar TRASH_CAN_ID, 15
	goto Gs_VermilionCity_Gym_EventScript_TrashCan
	end

Gs_VermilionCity_Gym_EventScript_TrashCan::
	copyvar SWITCH1_ID, VAR_TEMP_0
	copyvar SWITCH2_ID, VAR_TEMP_1
	goto_if_set FLAG_GS_FOUND_BOTH_VERMILION_GYM_SWITCHES, Gs_VermilionCity_Gym_EventScript_LocksAlreadyOpen
	goto_if_set FOUND_FIRST_SWITCH, Gs_VermilionCity_Gym_EventScript_TrySwitchTwo
	goto_if_eq SWITCH1_ID, TRASH_CAN_ID, Gs_VermilionCity_Gym_EventScript_FoundSwitchOne
	msgbox Gs_VermilionCity_Gym_Text_NopeOnlyTrashHere
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_FoundSwitchOne::
	msgbox Gs_VermilionCity_Gym_Text_SwitchUnderTrashFirstLockOpened
	playse SE_PIN
	waitse
	call Gs_VermilionCity_Gym_EventScript_SetOneBeamOff
	special DrawWholeMapView
	setflag FOUND_FIRST_SWITCH
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_TrySwitchTwo::
	goto_if_eq SWITCH2_ID, TRASH_CAN_ID, Gs_VermilionCity_Gym_EventScript_FoundSwitchTwo
	msgbox Gs_VermilionCity_Gym_Text_OnlyTrashLocksWereReset
	clearflag FOUND_FIRST_SWITCH
	special SetVermilionTrashCans
	copyvar VAR_TEMP_0, SWITCH1_ID
	copyvar VAR_TEMP_1, SWITCH2_ID
	call Gs_VermilionCity_Gym_EventScript_SetBeamsOn
	special DrawWholeMapView
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_FoundSwitchTwo::
	msgbox Gs_VermilionCity_Gym_Text_SecondLockOpened
	closemessage
	call Gs_VermilionCity_Gym_EventScript_SetBeamsOff
	special DrawWholeMapView
	playse SE_UNLOCK
	waitse
	setflag FLAG_GS_FOUND_BOTH_VERMILION_GYM_SWITCHES
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_LocksAlreadyOpen::
	msgbox Gs_VermilionCity_Gym_Text_NopeOnlyTrashHere
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_SetBeamsOn::
	setmetatile 3, 6, METATILE_VermilionGym_Beam_Node_TopLeft_On, 1
	setmetatile 4, 6, METATILE_VermilionGym_Beam_Node_TopLeft_Edge_On, 1
	setmetatile 5, 6, METATILE_VermilionGym_Beam_MidTop, 1
	setmetatile 6, 6, METATILE_VermilionGym_Beam_Node_TopRight_Edge_On, 1
	setmetatile 7, 6, METATILE_VermilionGym_Beam_Node_TopRight_On, 1
	setmetatile 3, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_On, 1
	setmetatile 4, 7, METATILE_VermilionGym_Beam_Node_BottomLeft_Edge_On, 1
	setmetatile 5, 7, METATILE_VermilionGym_Beam_MidBottom, 1
	setmetatile 6, 7, METATILE_VermilionGym_Beam_Node_BottomRight_Edge_On, 1
	setmetatile 7, 7, METATILE_VermilionGym_Beam_Node_BottomRight_On, 1
	return

Gs_VermilionCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_VERMILION_GYM, Gs_VermilionCity_Gym_EventScript_GymGuyPostVictory
	msgbox Gs_VermilionCity_Gym_Text_GymGuyAdvice
	release
	end

Gs_VermilionCity_Gym_EventScript_GymGuyPostVictory::
	msgbox Gs_VermilionCity_Gym_Text_GymGuyPostVictory
	release
	end

Gs_VermilionCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE11_GET, Gs_VermilionCity_Gym_EventScript_GymStatuePostVictory
	msgbox Gs_VermilionCity_Gym_Text_GymStatue
	releaseall
	end

Gs_VermilionCity_Gym_EventScript_GymStatuePostVictory::
	msgbox Gs_VermilionCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

VermilionCity_Gym_EventScript_Gregory::
	trainerbattle_single TRAINER_GREGORY VermilionGym_Text_GentlemanGregorySeen, VermilionGym_Text_GentlemanGregoryBeaten
	msgbox VermilionGym_Text_GentlemanGregoryAfter, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_EventScript_Vincent::
	trainerbattle_single TRAINER_GS_VINCENT VermilionGym_Text_GuitaristVincentSeen, VermilionGym_Text_GuitaristVincentBeaten
	msgbox VermilionGym_Text_GuitaristVincentAfter, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_EventScript_Horton::
	trainerbattle_single TRAINER_HORTON VermilionGym_Text_JugglerHortonSeen, VermilionGym_Text_JugglerHortonBeaten
	msgbox VermilionGym_Text_JugglerHortonAfter, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_EventScript_Surge::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_VERMILION_GYM, VermilionCity_Gym_EventScript_Surge_Defeated
	msgbox VermilionGym_Text_LtSurgeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LTSURGE, VermilionGym_Text_LtSurgeWinLoss
	message VermilionGym_Text_ReceivedThunderBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox VermilionGym_Text_ThunderBadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE11_GET
	setflag FLAG_DEFEATED_VERMILION_GYM
	addvar VAR_NUM_BADGES, 1
	setvar VAR_0x8008, 11
	call Common_EventScript_SetGymTrainers
	checkitem ITEM_TM_THUNDERBOLT
	call_if_eq VAR_RESULT, TRUE, VermilionCity_Gym_EventScript_GiveThunderstone
	call_if_eq VAR_RESULT, FALSE, VermilionCity_Gym_EventScript_GiveTM
	clearflag FLAG_HIDE_PLANT_SURGE
	closemessage
	release
	end

VermilionCity_Gym_EventScript_GiveThunderstone::
	msgbox VermilionGym_Text_LtSurgeThunderstone, MSGBOX_DEFAULT
	giveitem ITEM_THUNDER_STONE
	return
VermilionCity_Gym_EventScript_GiveTM::
	msgbox VermilionGym_Text_LtSurgeTm, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	return

VermilionCity_Gym_EventScript_Surge_Defeated::
	msgbox VermilionGym_Text_LtSurgePostBattle, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionGym_Text_LtSurgeIntro:
	.string "SURGE: Hey, you little tyke!\p"
	.string "I have to hand it to you.\n"
	.string "It may not be very smart to\l"
	.string "challenge me, but it takes guts!\p"
	.string "When it comes to electric\n"
	.string "Pokémon, I'm number one!\p"
	.string "I've never lost on the\n"
	.string "battlefield.\p"
	.string "I'll zap you just like I did my\n"
	.string "enemies in war!$"

VermilionGym_Text_LtSurgeWinLoss:
	.string "SURGE: Arrrgh! You are strong!\p"
	.string "OK, kid. You get THUNDERBADGE!$"

VermilionGym_Text_ReceivedThunderBadge:
	.string "{PLAYER} received THUNDERBADGE.$"

VermilionGym_Text_ThunderBadgeInfo:
	.string "SURGE: THUNDERBADGE increases\n"
	.string "Pokémon's speed.\p"
	.string "Consider it proof that you\n"
	.string "defeated me.\p"
	.string "You wear it proudly, hear?$"

VermilionGym_Text_LtSurgeTm:
	.string "And take this TM. It served me\n"
	.string "well in the war!$"

VermilionGym_Text_LtSurgeThunderstone:
	.string "And take this stone. It has real\n"
	.string "thunder power!$"


VermilionGym_Text_LtSurgePostBattle:
	.string "SURGE: Hey, kid! Still slugging\n"
	.string "and chugging away?\p"
	.string "My Pokémon and I are still at it!$"

VermilionGym_Text_SurgeRematch:
	.string "SURGE: So, you're now KANTO\n"
	.string "CHAMPION!\p"
	.string "Impressive work, kid!\n"
	.string "But don't think I'm done!\p"
	.string "How about we have a go again?$"

VermilionGym_Text_SurgeRematchDefeat:
	.string "SURGE: Arrrgh! You're still just\n"
	.string "as strong!$"

VermilionGym_Text_GentlemanGregorySeen:
	.string "You're here to defeat LT.SURGE?\p"
	.string "Not if I can help it!$"

VermilionGym_Text_GentlemanGregoryBeaten:
	.string "Sorry I failed you,\n"
	.string "LT.SURGE, sir!$"

VermilionGym_Text_GentlemanGregoryAfter:
	.string "When I was still in the army,\n"
	.string "LT.SURGE saved my life.$"

VermilionGym_Text_GuitaristVincentSeen:
	.string "LT.SURGE recognized my potential\n"
	.string "with electric Pokémon.\p"
	.string "Think you can beat me?$"

VermilionGym_Text_GuitaristVincentBeaten:
	.string "Ooh, how shocking!$"

VermilionGym_Text_GuitaristVincentAfter:
	.string "If the GYM's traps were working,\n"
	.string "you would have been toast…$"

VermilionGym_Text_JugglerHortonSeen:
	.string "I'm going to take you down!\n"
	.string "Prepare to be shocked!$"

VermilionGym_Text_JugglerHortonBeaten:
	.string "Gwaaah! I was overpowered…$"

VermilionGym_Text_JugglerHortonAfter:
	.string "Don't get too comfortable about\n"
	.string "beating me…\p"
	.string "LT.SURGE is tough.$"

Gs_VermilionCity_Gym_Text_GymGuyAdvice::
    .string "Yo!\n"
    .string "Champ in the making!\p"
    .string "LT. SURGE has a nickname.\p"
    .string "People refer to him as the\n"
    .string "Lightning American!\p"
    .string "He's an expert on electric\n"
    .string "Pokémon.\p"
    .string "FLYING/WATER-type Pokémon match\n"
    .string "poorly against the ELECTRIC type.\p"
    .string "Beware of paralysis, too.\p"
    .string "LT. SURGE is very cautious.\p"
    .string "He's locked himself in, so it won't\n"
    .string "be easy getting to him.$"

Gs_VermilionCity_Gym_Text_GymGuyPostVictory::
	.string "Whew! That was an electrifying\n"
	.string "bout!\p"
	.string "It sure made me nervous.$"

Gs_VermilionCity_Gym_Text_GymStatue::
    .string "VERMILION Pokémon GYM\n"
    .string "LEADER: LT. SURGE\p"
	.string "WINNING TRAINERS:\n"
	.string "BLUE, RED$"


Gs_VermilionCity_Gym_Text_GymStatuePlayerWon::
    .string "VERMILION Pokémon GYM\n"
    .string "LEADER: LT. SURGE\p"
    .string "WINNING TRAINERS:\n"
    .string "BLUE, RED, {PLAYER}$"

Gs_VermilionCity_Gym_Text_NopeOnlyTrashHere::
    .string "Nope!\n"
    .string "There's only trash here.$"

Gs_VermilionCity_Gym_Text_SwitchUnderTrashFirstLockOpened::
    .string "Hey! There's a switch under the\n"
    .string "trash! Turn it on!\p"
    .string "The first electric lock opened!$"

Gs_VermilionCity_Gym_Text_SecondLockOpened::
    .string "The second electric lock opened!\n"
    .string "The motorized door opened!$"

Gs_VermilionCity_Gym_Text_OnlyTrashLocksWereReset::
    .string "Nope!\n"
    .string "There's only trash here.\p"
    .string "Hey!\n"
    .string "The electric locks were reset!$"


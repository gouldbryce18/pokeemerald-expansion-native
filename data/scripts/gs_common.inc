@ Pokémon Universe: shared scripts and text that Johto's imported maps (tools/universe/import_gs.py)
@ use, from smithk200's Gen 2 port (data/scripts/movement.inc and others there). Included after
@ the maps' scripts (data/maps/gs_scripts.inc).

Common_Movement_WalkUp1:
	walk_up
	step_end

Common_Movement_WalkDown1:
	walk_down
	step_end

@ Elm's call after the League (New Bark Town) uses Blackthorn City's text: here until
@ Blackthorn City is imported.
.ifndef BlackthornCity_Text_ElmCall
BlackthornCity_Text_ElmCall:
	.string "PROF. ELM: Hello, {PLAYER}?\p"
	.string "I have something here for you.\n"
	.string "Could you swing by my LAB?\p"
	.string "See you later!$"
.endif

@ The port's map_script MAP_SCRIPT_ON_RESUME target (its data/scripts/field_move_scripts.inc).
SetTimeEncounters::
	callnative SetTimeBasedEncounters
	end

@ Pokémon Universe (J3): more common scripts the maps call, from the Gen 2 port's
@ data/event_scripts.s and data/scripts/move_tutors.inc.
@ After givenamedmon: the fanfare and message, or why not. VAR_RESULT as givemon; STR_VAR_1 the
@ Pokémon's name. (The port's had no case for the PC; GiveNamedMon can send one there.)
Common_EventScript_GiftMonNamed::
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Common_EventScript_ReceiveMonNamed
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_ReceiveMonNamedPC
	call_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_PartyIsFull
	return

Common_EventScript_ReceiveMonNamed::
	playfanfare MUS_OBTAIN_ITEM
	message Common_Text_ReceivedMon
	waitmessage
	waitfanfare
	return

Common_EventScript_ReceiveMonNamedPC::
	call Common_EventScript_ReceiveMonNamed
	call Common_EventScript_TransferredToPC
	return

Common_EventScript_PartyIsFull::
	msgbox Common_Text_PartyIsFull, MSGBOX_DEFAULT
	closemessage
	end

Common_Text_ReceivedMon:
	.string "{PLAYER} received {STR_VAR_1}!$"

Common_Text_PartyIsFull:
	.string "Your party is full.$"

MoveTutor_EventScript_CanOnlyBeLearnedOnceFinite::
	msgbox MoveTutor_Text_ThisMoveCanOnlyBeLearnedOnceFinite, MSGBOX_YESNO
	return

MoveTutor_Text_ThisMoveCanOnlyBeLearnedOnceFinite:
	.string "This move can be learned only\n"
	.string "once. Is that okay?$"

@ A gift Pokémon from givemon (the port's Common_EventScript_GiftMon): the fanfare, a nickname
@ if wanted, and the PC message when the party was full.
Common_EventScript_GiftMon::
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Common_EventScript_GiftMonParty
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_GiftMonPC
	call_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_PartyIsFull
	return

Common_EventScript_GiftMonParty::
	call Common_EventScript_ReceiveMonNamed
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_GiftMonNicknameParty
	return

Common_EventScript_GiftMonNicknameParty::
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

Common_EventScript_GiftMonPC::
	call Common_EventScript_ReceiveMonNamed
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_NameReceivedBoxMon
	call Common_EventScript_TransferredToPC
	return

@ Cianwood's rocks: a Heart Scale from Rock Smash.
EventScript_RockSmashHeartscale::
	giveitem ITEM_HEART_SCALE
	return

@ Route 40's man by the Battle Frontier gate (the gate isn't imported).
BattleTowerOutsideText_Closed::
	.string "The TRAINER HILL is currently\n"
	.string "closed for repairs.$"

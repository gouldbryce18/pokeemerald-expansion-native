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
	specialvar VAR_RESULT, IsCurrentRegionCleared @ Pokémon Universe: no warning after the game
	goto_if_eq VAR_RESULT, TRUE, MoveTutor_EventScript_ReusableAfterGame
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

@ A whirlpool at sea (OBJ_EVENT_GFX_WHIRLPOOL; Route 41, the Whirl Islands, Dragon's Den). Ours,
@ after the port's EventScript_Whirlpool: with the 7th badge and a Pokémon that knows Whirlpool
@ (HM09; FIELD_MOVE_WHIRLPOOL), the player may use it and slides past, 3 tiles in the direction
@ they face. Also from the party menu: EventScript_UseWhirlpool.
EventScript_Whirlpool::
	lockall
	checkfieldmove FIELD_MOVE_WHIRLPOOL, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantWhirlpool
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox Text_WantToUseWhirlpool, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_WhirlpoolEnd
	goto EventScript_WhirlpoolSlide

@ From the party menu (src/fldeff_whirlpool.c): VAR_RESULT is the Pokémon's party slot.
EventScript_UseWhirlpool::
	lockall
	bufferpartymonnick STR_VAR_1, VAR_RESULT
EventScript_WhirlpoolSlide::
	msgbox Text_MonUsedWhirlpool, MSGBOX_DEFAULT
	closemessage
	playse SE_M_WATERFALL
	call_if_eq VAR_FACING, DIR_NORTH, EventScript_WhirlpoolGoNorth
	call_if_eq VAR_FACING, DIR_SOUTH, EventScript_WhirlpoolGoSouth
	call_if_eq VAR_FACING, DIR_EAST, EventScript_WhirlpoolGoEast
	call_if_eq VAR_FACING, DIR_WEST, EventScript_WhirlpoolGoWest
EventScript_WhirlpoolEnd::
	releaseall
	end

EventScript_WhirlpoolGoNorth::
	applymovement OBJ_EVENT_ID_PLAYER, Movement_WhirlpoolNorth
	waitmovement 0
	return

EventScript_WhirlpoolGoSouth::
	applymovement OBJ_EVENT_ID_PLAYER, Movement_WhirlpoolSouth
	waitmovement 0
	return

EventScript_WhirlpoolGoEast::
	applymovement OBJ_EVENT_ID_PLAYER, Movement_WhirlpoolEast
	waitmovement 0
	return

EventScript_WhirlpoolGoWest::
	applymovement OBJ_EVENT_ID_PLAYER, Movement_WhirlpoolWest
	waitmovement 0
	return

EventScript_CantWhirlpool::
	msgbox Text_CantWhirlpool, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Movement_WhirlpoolNorth:
	slide_up
	slide_up
	slide_up
	step_end

Movement_WhirlpoolSouth:
	slide_down
	slide_down
	slide_down
	step_end

Movement_WhirlpoolEast:
	slide_right
	slide_right
	slide_right
	step_end

Movement_WhirlpoolWest:
	slide_left
	slide_left
	slide_left
	step_end

Text_CantWhirlpool:
	.string "The water is swirling and spinning\n"
	.string "around with a mighty roar.$"

Text_WantToUseWhirlpool:
	.string "It's a vicious whirlpool!\p"
	.string "Would you like to use WHIRLPOOL?$"

Text_MonUsedWhirlpool:
	.string "{STR_VAR_1} used WHIRLPOOL!$"

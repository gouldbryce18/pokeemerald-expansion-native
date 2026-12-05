PalletTown_PlayersHouse_1F_Frlg_MapScripts::
	.byte 0

PalletTown_PlayersHouse_1F_EventScript_Mom::
	lock
	faceplayer
.if MOM_MOVES_TO_NEXT_REGION && !IS_FRLG
	@ Pokémon Universe: the move to Johto, once Kanto's Champion is beaten (the Hall of Fame
	@ sets FLAG_REGION_CLEARED_KANTO); before that, Mom as in FRLG
	specialvar VAR_RESULT, IsCurrentRegionCleared
	goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_1F_EventScript_MomMoveToJohto
.endif
	goto_if_set FLAG_BEAT_RIVAL_IN_OAKS_LAB, PalletTown_PlayersHouse_1F_EventScript_MomHeal
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale::
	msgbox PalletTown_PlayersHouse_1F_Text_AllBoysLeaveOakLookingForYou
	return

PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_AllGirlsLeaveOakLookingForYou
	return

PalletTown_PlayersHouse_1F_EventScript_MomHeal::
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
	release
	end

@ Pokémon Universe: Mom tells of the move to Johto. YES: the bedroom in New Bark
@ Town, where Heart & Soul's story starts (its new game's spot, 1,6). NO: the
@ player stays. Johto's Mom later offers the move on to Hoenn
@ (NewBarkTown_PlayersHouse_1F's scripts).
PalletTown_PlayersHouse_1F_EventScript_MomMoveToJohto::
	msgbox PalletTown_PlayersHouse_1F_Text_DadFoundHouseInJohto
	msgbox PalletTown_PlayersHouse_1F_Text_ReadyToGo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_1F_EventScript_MomNotReady
	msgbox PalletTown_PlayersHouse_1F_Text_SeeYouInNewBarkTown
	closemessage
	warp MAP_GS_NEW_BARK_TOWN_PLAYERS_HOUSE_2F, 1, 6
	waitstate
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomNotReady::
	msgbox PalletTown_PlayersHouse_1F_Text_TalkToMeWhenReady
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@ Displays special text if interacted with from side or back (which are normally inaccessible)
PalletTown_PlayersHouse_1F_EventScript_TV::
	lockall
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_PlayersHouse_1F_EventScript_TVScreen
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreen::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreenMale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad
	return

PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad
	return

PalletTown_PlayersHouse_1F_Text_AllBoysLeaveOakLookingForYou::
	.string "MOM: …Right.\n"
	.string "All boys leave home someday.\l"
	.string "It said so on TV.\p"
	.string "Oh, yes. PROF. OAK, next door, was\n"
	.string "looking for you.$"

PalletTown_PlayersHouse_1F_Text_AllGirlsLeaveOakLookingForYou::
	.string "MOM: …Right.\n"
	.string "All girls dream of traveling.\l"
	.string "It said so on TV.\p"
	.string "Oh, yes. PROF. OAK, next door, was\n"
	.string "looking for you.$"

PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest::
	.string "MOM: {PLAYER}!\n"
	.string "You should take a quick rest.$"

PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare::
	.string "MOM: Oh, good! You and your\n"
	.string "POKéMON are looking great.\l"
	.string "Take care now!$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad::
	.string "There's a movie on TV.\n"
	.string "Four boys are walking on railroad\l"
	.string "tracks.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad::
	.string "There's a movie on TV.\n"
	.string "A girl with her hair in pigtails is\l"
	.string "walking up a brick road.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_OopsWrongSide::
	.string "Oops, wrong side…$"

PalletTown_PlayersHouse_1F_Text_DadFoundHouseInJohto::
	.string "MOM: Oh, {PLAYER}! I have some\n"
	.string "big news.\p"
	.string "Your DAD called. His new job is\n"
	.string "in a region called JOHTO.\p"
	.string "He found us a house in a quiet\n"
	.string "town called NEW BARK TOWN.$"

PalletTown_PlayersHouse_1F_Text_ReadyToGo::
	.string "The movers will take care of\n"
	.string "everything. Are you ready to go?$"

PalletTown_PlayersHouse_1F_Text_SeeYouInNewBarkTown::
	.string "MOM: Wonderful! Go on ahead.\n"
	.string "Your room will be waiting for you.\p"
	.string "See you in NEW BARK TOWN, {PLAYER}!$"

PalletTown_PlayersHouse_1F_Text_TalkToMeWhenReady::
	.string "MOM: That's all right.\n"
	.string "Come talk to me when you're ready.$"

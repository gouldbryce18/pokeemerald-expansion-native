@ The room a new game starts in (Pokemon Universe, docs/GAME_CHANGES.md).
@ Its door (the mat at the bottom, x 3 and 4, y 8) leads into the moving
@ truck at the start of Emerald, with the truck's scene as on a new game.
@ The trigger fires only before the Littleroot intro (VAR_LITTLEROOT_INTRO_STATE 0).

StartRoom_MapScripts::
	.byte 0

StartRoom_EventScript_Door::
	lockall
	callnative WarpIntoMovingTruck, requests_effects=1
	waitstate
	releaseall
	end

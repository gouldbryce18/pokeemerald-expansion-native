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

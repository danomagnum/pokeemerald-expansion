@ Gym type restriction: each gym lobby has a gate at 7,3 in front of the door to
@ the gym. It is open only while every party Pokémon has the gym's type. The lobby
@ sets it on load and again from a trigger tile in front of the gate
@ (<Gym>_Lobby_EventScript_TypeCheck), so a team swapped at the PC is re-checked.

@ VAR_0x8004 = gym type. Sets the gate metatile; VAR_RESULT = TRUE if the party may pass.
@ Callers outside ON_LOAD must redraw with special DrawWholeMapView.
EventScript_GymLobbySetGate::
	specialvar VAR_RESULT, CheckPartyMatchesGymType
	goto_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyCloseGate
	setmetatile 7, 3, METATILE_PokemonCenterFrlg_Floor_ShadeLeft, 0
	return

@ Trigger tile at 7,2, on the gym side of the gate: always opens it, so you can
@ get back out of the gym with any team
EventScript_GymLobbyOpenGate::
	setmetatile 7, 3, METATILE_PokemonCenterFrlg_Floor_ShadeLeft, 0
	special DrawWholeMapView
	end

EventScript_GymLobbyCloseGate::
	setmetatile 7, 3, METATILE_PokemonCenterFrlg_CounterBarrier, 1
	return

EventScript_GymLobbyWrongTypes::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, EventScript_GymLobbyWrongTypesLeaving
	msgbox Text_GymTypeRestriction, MSGBOX_DEFAULT
	closemessage
	return

@ Walking away from the gate (south): close it quietly
EventScript_GymLobbyWrongTypesLeaving::
	return

Text_GymTypeRestriction::
	.string "Hold it, champ in the making!\p"
	.string "This GYM only accepts TRAINERS whose\n"
	.string "POKéMON are all {STR_VAR_1}-type!\p"
	.string "Come back once your team is ready!$"

Text_GymLobbyTMClerkNeedBadge::
	.string "These are our strongest TMs.\n"
	.string "I can only sell them to TRAINERS\p"
	.string "who have this GYM's BADGE.$"

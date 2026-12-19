@ Gym type restriction: each gym lobby has a trigger tile in front of the door
@ to the gym (<Gym>_Lobby_EventScript_TypeCheck). If any party Pokémon lacks
@ the gym's type, the player is told so and stepped back the way they came.

EventScript_GymLobbyTurnBack::
	msgbox Text_GymTypeRestriction, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	switch VAR_RESULT
	case DIR_NORTH, EventScript_GymLobbyStepBackDown
	case DIR_SOUTH, EventScript_GymLobbyStepBackUp
	case DIR_WEST, EventScript_GymLobbyStepBackRight
	case DIR_EAST, EventScript_GymLobbyStepBackLeft
	releaseall
	end

EventScript_GymLobbyStepBackDown::
	applymovement LOCALID_PLAYER, Movement_GymLobbyStepBackDown
	goto EventScript_GymLobbyStepBackDone
EventScript_GymLobbyStepBackUp::
	applymovement LOCALID_PLAYER, Movement_GymLobbyStepBackUp
	goto EventScript_GymLobbyStepBackDone
EventScript_GymLobbyStepBackRight::
	applymovement LOCALID_PLAYER, Movement_GymLobbyStepBackRight
	goto EventScript_GymLobbyStepBackDone
EventScript_GymLobbyStepBackLeft::
	applymovement LOCALID_PLAYER, Movement_GymLobbyStepBackLeft
EventScript_GymLobbyStepBackDone::
	waitmovement 0
	releaseall
	end

Movement_GymLobbyStepBackDown:
	walk_down
	step_end
Movement_GymLobbyStepBackUp:
	walk_up
	step_end
Movement_GymLobbyStepBackRight:
	walk_right
	step_end
Movement_GymLobbyStepBackLeft:
	walk_left
	step_end

Text_GymTypeRestriction::
	.string "Hold it, champ in the making!\p"
	.string "This GYM only accepts TRAINERS whose\n"
	.string "POKéMON are all {STR_VAR_1}-type!\p"
	.string "Come back once your team is ready!$"

Text_GymLobbyTMClerkNeedBadge::
	.string "These are our strongest TMs.\n"
	.string "I can only sell them to TRAINERS\p"
	.string "who have this GYM's BADGE.$"

@ Gym type restriction: each Kanto gym's map script runs check_gym_type once
@ when you enter. If any party Pokémon lacks the gym's type, the gym guide
@ stops you and you are sent back out the door.

EventScript_GymTypeRestriction::
	lockall
	msgbox Text_GymTypeRestriction, MSGBOX_DEFAULT
	closemessage
	special WarpOutOfGym
	waitstate
	releaseall
	end

Text_GymTypeRestriction::
	.string "Hold it, champ in the making!\p"
	.string "This GYM only accepts TRAINERS whose\n"
	.string "POKéMON are all {STR_VAR_1}-type!\p"
	.string "Come back once your team is ready!$"

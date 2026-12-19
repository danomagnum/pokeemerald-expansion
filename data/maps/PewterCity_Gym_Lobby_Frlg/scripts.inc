PewterCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PewterCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
PewterCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_ROCK
	call EventScript_GymLobbySetGate
	end

@ Sells Rock-type TMs with power under 90 (and status moves)
PewterCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart PewterCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
PewterCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_SANDSTORM
	.2byte ITEM_TM_ROCK_TOMB
	.2byte ITEM_TM_POWER_GEM
	.2byte ITEM_TM_ROCK_BLAST
	.2byte ITEM_TM_ROCK_SLIDE
	.2byte ITEM_TM_SMACK_DOWN
	.2byte ITEM_TM_STEALTH_ROCK
	.2byte ITEM_NONE
	release
	end

@ Sells Rock-type TMs with power 90+ once you have FLAG_BADGE01_GET
PewterCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE01_GET, PewterCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart PewterCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

PewterCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
PewterCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_METEOR_BEAM
	.2byte ITEM_TM_STONE_EDGE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
PewterCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_ROCK
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: EVERSTONE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
PewterCity_Gym_Lobby_EventScript_Boulder::
	trainerbattle_single TRAINER_HIKER_BOULDER, PewterCity_Gym_Lobby_Text_BoulderIntro, PewterCity_Gym_Lobby_Text_BoulderDefeat, PewterCity_Gym_Lobby_EventScript_BoulderReward
	trainerbattle_single TRAINER_HIKER_BOULDER, PewterCity_Gym_Lobby_Text_BoulderIntro, PewterCity_Gym_Lobby_Text_BoulderDefeat
	msgbox PewterCity_Gym_Lobby_Text_BoulderPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_Lobby_EventScript_BoulderReward::
	msgbox PewterCity_Gym_Lobby_Text_BoulderReward
	giveitem ITEM_EVERSTONE
	release
	end

@ First win: SOOTHE_BELL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
PewterCity_Gym_Lobby_EventScript_Grant::
	trainerbattle_single TRAINER_HIKER_GRANT, PewterCity_Gym_Lobby_Text_GrantIntro, PewterCity_Gym_Lobby_Text_GrantDefeat, PewterCity_Gym_Lobby_EventScript_GrantReward
	trainerbattle_single TRAINER_HIKER_GRANT, PewterCity_Gym_Lobby_Text_GrantIntro, PewterCity_Gym_Lobby_Text_GrantDefeat
	msgbox PewterCity_Gym_Lobby_Text_GrantPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_Lobby_EventScript_GrantReward::
	msgbox PewterCity_Gym_Lobby_Text_GrantReward
	giveitem ITEM_SOOTHE_BELL
	release
	end

@ First win: FULL_INCENSE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
PewterCity_Gym_Lobby_EventScript_Holt::
	trainerbattle_single TRAINER_HIKER_HOLT, PewterCity_Gym_Lobby_Text_HoltIntro, PewterCity_Gym_Lobby_Text_HoltDefeat, PewterCity_Gym_Lobby_EventScript_HoltReward
	trainerbattle_single TRAINER_HIKER_HOLT, PewterCity_Gym_Lobby_Text_HoltIntro, PewterCity_Gym_Lobby_Text_HoltDefeat
	msgbox PewterCity_Gym_Lobby_Text_HoltPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_Lobby_EventScript_HoltReward::
	msgbox PewterCity_Gym_Lobby_Text_HoltReward
	giveitem ITEM_FULL_INCENSE
	release
	end

@ First win: LAGGING_TAIL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
PewterCity_Gym_Lobby_EventScript_Irvin::
	trainerbattle_single TRAINER_HIKER_IRVIN, PewterCity_Gym_Lobby_Text_IrvinIntro, PewterCity_Gym_Lobby_Text_IrvinDefeat, PewterCity_Gym_Lobby_EventScript_IrvinReward
	trainerbattle_single TRAINER_HIKER_IRVIN, PewterCity_Gym_Lobby_Text_IrvinIntro, PewterCity_Gym_Lobby_Text_IrvinDefeat
	msgbox PewterCity_Gym_Lobby_Text_IrvinPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_Lobby_EventScript_IrvinReward::
	msgbox PewterCity_Gym_Lobby_Text_IrvinReward
	giveitem ITEM_LAGGING_TAIL
	release
	end

@ First win: IRON_BALL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
PewterCity_Gym_Lobby_EventScript_Jasper::
	trainerbattle_single TRAINER_HIKER_JASPER, PewterCity_Gym_Lobby_Text_JasperIntro, PewterCity_Gym_Lobby_Text_JasperDefeat, PewterCity_Gym_Lobby_EventScript_JasperReward
	trainerbattle_single TRAINER_HIKER_JASPER, PewterCity_Gym_Lobby_Text_JasperIntro, PewterCity_Gym_Lobby_Text_JasperDefeat
	msgbox PewterCity_Gym_Lobby_Text_JasperPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_Lobby_EventScript_JasperReward::
	msgbox PewterCity_Gym_Lobby_Text_JasperReward
	giveitem ITEM_IRON_BALL
	release
	end

PewterCity_Gym_Lobby_Text_BoulderIntro::
	.string "Only ROCK-type teams get past\n"
	.string "this lobby. Show me yours!$"

PewterCity_Gym_Lobby_Text_BoulderDefeat::
	.string "That was a great battle!$"

PewterCity_Gym_Lobby_Text_BoulderReward::
	.string "I want you to have this.$"

PewterCity_Gym_Lobby_Text_BoulderPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

PewterCity_Gym_Lobby_Text_GrantIntro::
	.string "I train ROCK POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

PewterCity_Gym_Lobby_Text_GrantDefeat::
	.string "Not bad at all!$"

PewterCity_Gym_Lobby_Text_GrantReward::
	.string "Here, you'll put it to good use.$"

PewterCity_Gym_Lobby_Text_GrantPostBattle::
	.string "Your ROCK POKéMON look ready.\n"
	.string "Go show the LEADER!$"

PewterCity_Gym_Lobby_Text_HoltIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

PewterCity_Gym_Lobby_Text_HoltDefeat::
	.string "Ugh, outclassed!$"

PewterCity_Gym_Lobby_Text_HoltReward::
	.string "You earned this. Take it!$"

PewterCity_Gym_Lobby_Text_HoltPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

PewterCity_Gym_Lobby_Text_IrvinIntro::
	.string "My ROCK POKéMON are itching\n"
	.string "for a battle!$"

PewterCity_Gym_Lobby_Text_IrvinDefeat::
	.string "You're the real deal!$"

PewterCity_Gym_Lobby_Text_IrvinReward::
	.string "Here, a prize for the winner!$"

PewterCity_Gym_Lobby_Text_IrvinPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

PewterCity_Gym_Lobby_Text_JasperIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

PewterCity_Gym_Lobby_Text_JasperDefeat::
	.string "Wow, you're tough!$"

PewterCity_Gym_Lobby_Text_JasperReward::
	.string "A deal's a deal. This is yours!$"

PewterCity_Gym_Lobby_Text_JasperPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

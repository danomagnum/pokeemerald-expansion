ViridianForest_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ViridianForest_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
ViridianForest_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_BUG
	call EventScript_GymLobbySetGate
	end

@ Sells Bug-type TMs with power under 90 (and status moves)
ViridianForest_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianForest_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
ViridianForest_Gym_Lobby_TMs::
	.2byte ITEM_TM_BUG_BITE
	.2byte ITEM_TM_LEECH_LIFE
	.2byte ITEM_TM_LUNGE
	.2byte ITEM_TM_POUNCE
	.2byte ITEM_TM_SKITTER_SMACK
	.2byte ITEM_TM_STRUGGLE_BUG
	.2byte ITEM_TM_U_TURN
	.2byte ITEM_TM_X_SCISSOR
	.2byte ITEM_NONE
	release
	end

@ Sells Bug-type TMs with power 90+ once you have FLAG_BADGE12_GET
ViridianForest_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE12_GET, ViridianForest_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianForest_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

ViridianForest_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
ViridianForest_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_BUG_BUZZ
	.2byte ITEM_TM_POLLEN_PUFF
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
ViridianForest_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_BUG
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: PURE_INCENSE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianForest_Gym_Lobby_EventScript_Arlo::
	trainerbattle_single TRAINER_BUG_CATCHER_ARLO, ViridianForest_Gym_Lobby_Text_ArloIntro, ViridianForest_Gym_Lobby_Text_ArloDefeat, ViridianForest_Gym_Lobby_EventScript_ArloReward
	trainerbattle_single TRAINER_BUG_CATCHER_ARLO, ViridianForest_Gym_Lobby_Text_ArloIntro, ViridianForest_Gym_Lobby_Text_ArloDefeat
	msgbox ViridianForest_Gym_Lobby_Text_ArloPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_Lobby_EventScript_ArloReward::
	msgbox ViridianForest_Gym_Lobby_Text_ArloReward
	giveitem ITEM_PURE_INCENSE
	release
	end

@ First win: CLEANSE_TAG. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianForest_Gym_Lobby_EventScript_Benny::
	trainerbattle_single TRAINER_BUG_CATCHER_BENNY, ViridianForest_Gym_Lobby_Text_BennyIntro, ViridianForest_Gym_Lobby_Text_BennyDefeat, ViridianForest_Gym_Lobby_EventScript_BennyReward
	trainerbattle_single TRAINER_BUG_CATCHER_BENNY, ViridianForest_Gym_Lobby_Text_BennyIntro, ViridianForest_Gym_Lobby_Text_BennyDefeat
	msgbox ViridianForest_Gym_Lobby_Text_BennyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_Lobby_EventScript_BennyReward::
	msgbox ViridianForest_Gym_Lobby_Text_BennyReward
	giveitem ITEM_CLEANSE_TAG
	release
	end

@ First win: SMOKE_BALL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianForest_Gym_Lobby_EventScript_Cory::
	trainerbattle_single TRAINER_BUG_CATCHER_CORY, ViridianForest_Gym_Lobby_Text_CoryIntro, ViridianForest_Gym_Lobby_Text_CoryDefeat, ViridianForest_Gym_Lobby_EventScript_CoryReward
	trainerbattle_single TRAINER_BUG_CATCHER_CORY, ViridianForest_Gym_Lobby_Text_CoryIntro, ViridianForest_Gym_Lobby_Text_CoryDefeat
	msgbox ViridianForest_Gym_Lobby_Text_CoryPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_Lobby_EventScript_CoryReward::
	msgbox ViridianForest_Gym_Lobby_Text_CoryReward
	giveitem ITEM_SMOKE_BALL
	release
	end

@ First win: LUCK_INCENSE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianForest_Gym_Lobby_EventScript_Dale::
	trainerbattle_single TRAINER_BUG_CATCHER_DALE, ViridianForest_Gym_Lobby_Text_DaleIntro, ViridianForest_Gym_Lobby_Text_DaleDefeat, ViridianForest_Gym_Lobby_EventScript_DaleReward
	trainerbattle_single TRAINER_BUG_CATCHER_DALE, ViridianForest_Gym_Lobby_Text_DaleIntro, ViridianForest_Gym_Lobby_Text_DaleDefeat
	msgbox ViridianForest_Gym_Lobby_Text_DalePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_Lobby_EventScript_DaleReward::
	msgbox ViridianForest_Gym_Lobby_Text_DaleReward
	giveitem ITEM_LUCK_INCENSE
	release
	end

@ First win: AMULET_COIN. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianForest_Gym_Lobby_EventScript_Ellis::
	trainerbattle_single TRAINER_BUG_CATCHER_ELLIS, ViridianForest_Gym_Lobby_Text_EllisIntro, ViridianForest_Gym_Lobby_Text_EllisDefeat, ViridianForest_Gym_Lobby_EventScript_EllisReward
	trainerbattle_single TRAINER_BUG_CATCHER_ELLIS, ViridianForest_Gym_Lobby_Text_EllisIntro, ViridianForest_Gym_Lobby_Text_EllisDefeat
	msgbox ViridianForest_Gym_Lobby_Text_EllisPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_Lobby_EventScript_EllisReward::
	msgbox ViridianForest_Gym_Lobby_Text_EllisReward
	giveitem ITEM_AMULET_COIN
	release
	end

ViridianForest_Gym_Lobby_Text_ArloIntro::
	.string "Only BUG-type teams get past\n"
	.string "this lobby. Show me yours!$"

ViridianForest_Gym_Lobby_Text_ArloDefeat::
	.string "That was a great battle!$"

ViridianForest_Gym_Lobby_Text_ArloReward::
	.string "I want you to have this.$"

ViridianForest_Gym_Lobby_Text_ArloPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

ViridianForest_Gym_Lobby_Text_BennyIntro::
	.string "I train BUG POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

ViridianForest_Gym_Lobby_Text_BennyDefeat::
	.string "Not bad at all!$"

ViridianForest_Gym_Lobby_Text_BennyReward::
	.string "Here, you'll put it to good use.$"

ViridianForest_Gym_Lobby_Text_BennyPostBattle::
	.string "Your BUG POKéMON look ready.\n"
	.string "Go show the LEADER!$"

ViridianForest_Gym_Lobby_Text_CoryIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

ViridianForest_Gym_Lobby_Text_CoryDefeat::
	.string "Ugh, outclassed!$"

ViridianForest_Gym_Lobby_Text_CoryReward::
	.string "You earned this. Take it!$"

ViridianForest_Gym_Lobby_Text_CoryPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

ViridianForest_Gym_Lobby_Text_DaleIntro::
	.string "My BUG POKéMON are itching\n"
	.string "for a battle!$"

ViridianForest_Gym_Lobby_Text_DaleDefeat::
	.string "You're the real deal!$"

ViridianForest_Gym_Lobby_Text_DaleReward::
	.string "Here, a prize for the winner!$"

ViridianForest_Gym_Lobby_Text_DalePostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

ViridianForest_Gym_Lobby_Text_EllisIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

ViridianForest_Gym_Lobby_Text_EllisDefeat::
	.string "Wow, you're tough!$"

ViridianForest_Gym_Lobby_Text_EllisReward::
	.string "A deal's a deal. This is yours!$"

ViridianForest_Gym_Lobby_Text_EllisPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

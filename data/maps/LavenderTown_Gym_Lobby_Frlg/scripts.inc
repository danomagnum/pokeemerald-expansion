LavenderTown_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LavenderTown_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
LavenderTown_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_GHOST
	call EventScript_GymLobbySetGate
	end

@ Sells Ghost-type TMs with power under 90 (and status moves)
LavenderTown_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart LavenderTown_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
LavenderTown_Gym_Lobby_TMs::
	.2byte ITEM_TM_SHADOW_BALL
	.2byte ITEM_TM_CONFUSE_RAY
	.2byte ITEM_TM_CURSE
	.2byte ITEM_TM_HEX
	.2byte ITEM_TM_NIGHT_SHADE
	.2byte ITEM_TM_SHADOW_CLAW
	.2byte ITEM_TM_SPITE
	.2byte ITEM_NONE
	release
	end

@ Sells Ghost-type TMs with power 90+ once you have FLAG_BADGE13_GET
LavenderTown_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE13_GET, LavenderTown_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart LavenderTown_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

LavenderTown_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
LavenderTown_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_PHANTOM_FORCE
	.2byte ITEM_TM_POLTERGEIST
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
LavenderTown_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_GHOST
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: CORNERSTONE_MASK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
LavenderTown_Gym_Lobby_EventScript_Agnes::
	trainerbattle_single TRAINER_CHANNELER_AGNES, LavenderTown_Gym_Lobby_Text_AgnesIntro, LavenderTown_Gym_Lobby_Text_AgnesDefeat, LavenderTown_Gym_Lobby_EventScript_AgnesReward
	trainerbattle_single TRAINER_CHANNELER_AGNES, LavenderTown_Gym_Lobby_Text_AgnesIntro, LavenderTown_Gym_Lobby_Text_AgnesDefeat
	msgbox LavenderTown_Gym_Lobby_Text_AgnesPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_Lobby_EventScript_AgnesReward::
	msgbox LavenderTown_Gym_Lobby_Text_AgnesReward
	giveitem ITEM_CORNERSTONE_MASK
	release
	end

@ First win: WELLSPRING_MASK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
LavenderTown_Gym_Lobby_EventScript_Bernice::
	trainerbattle_single TRAINER_CHANNELER_BERNICE, LavenderTown_Gym_Lobby_Text_BerniceIntro, LavenderTown_Gym_Lobby_Text_BerniceDefeat, LavenderTown_Gym_Lobby_EventScript_BerniceReward
	trainerbattle_single TRAINER_CHANNELER_BERNICE, LavenderTown_Gym_Lobby_Text_BerniceIntro, LavenderTown_Gym_Lobby_Text_BerniceDefeat
	msgbox LavenderTown_Gym_Lobby_Text_BernicePostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_Lobby_EventScript_BerniceReward::
	msgbox LavenderTown_Gym_Lobby_Text_BerniceReward
	giveitem ITEM_WELLSPRING_MASK
	release
	end

@ First win: HEARTHFLAME_MASK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
LavenderTown_Gym_Lobby_EventScript_Cora::
	trainerbattle_single TRAINER_CHANNELER_CORA, LavenderTown_Gym_Lobby_Text_CoraIntro, LavenderTown_Gym_Lobby_Text_CoraDefeat, LavenderTown_Gym_Lobby_EventScript_CoraReward
	trainerbattle_single TRAINER_CHANNELER_CORA, LavenderTown_Gym_Lobby_Text_CoraIntro, LavenderTown_Gym_Lobby_Text_CoraDefeat
	msgbox LavenderTown_Gym_Lobby_Text_CoraPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_Lobby_EventScript_CoraReward::
	msgbox LavenderTown_Gym_Lobby_Text_CoraReward
	giveitem ITEM_HEARTHFLAME_MASK
	release
	end

@ First win: BRIGHT_POWDER. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
LavenderTown_Gym_Lobby_EventScript_Dorothy::
	trainerbattle_single TRAINER_CHANNELER_DOROTHY, LavenderTown_Gym_Lobby_Text_DorothyIntro, LavenderTown_Gym_Lobby_Text_DorothyDefeat, LavenderTown_Gym_Lobby_EventScript_DorothyReward
	trainerbattle_single TRAINER_CHANNELER_DOROTHY, LavenderTown_Gym_Lobby_Text_DorothyIntro, LavenderTown_Gym_Lobby_Text_DorothyDefeat
	msgbox LavenderTown_Gym_Lobby_Text_DorothyPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_Lobby_EventScript_DorothyReward::
	msgbox LavenderTown_Gym_Lobby_Text_DorothyReward
	giveitem ITEM_BRIGHT_POWDER
	release
	end

@ First win: LAX_INCENSE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
LavenderTown_Gym_Lobby_EventScript_Edna::
	trainerbattle_single TRAINER_CHANNELER_EDNA, LavenderTown_Gym_Lobby_Text_EdnaIntro, LavenderTown_Gym_Lobby_Text_EdnaDefeat, LavenderTown_Gym_Lobby_EventScript_EdnaReward
	trainerbattle_single TRAINER_CHANNELER_EDNA, LavenderTown_Gym_Lobby_Text_EdnaIntro, LavenderTown_Gym_Lobby_Text_EdnaDefeat
	msgbox LavenderTown_Gym_Lobby_Text_EdnaPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_Lobby_EventScript_EdnaReward::
	msgbox LavenderTown_Gym_Lobby_Text_EdnaReward
	giveitem ITEM_LAX_INCENSE
	release
	end

LavenderTown_Gym_Lobby_Text_AgnesIntro::
	.string "Only GHOST-type teams get past\n"
	.string "this lobby. Show me yours!$"

LavenderTown_Gym_Lobby_Text_AgnesDefeat::
	.string "That was a great battle!$"

LavenderTown_Gym_Lobby_Text_AgnesReward::
	.string "I want you to have this.$"

LavenderTown_Gym_Lobby_Text_AgnesPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

LavenderTown_Gym_Lobby_Text_BerniceIntro::
	.string "I train GHOST POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

LavenderTown_Gym_Lobby_Text_BerniceDefeat::
	.string "Not bad at all!$"

LavenderTown_Gym_Lobby_Text_BerniceReward::
	.string "Here, you'll put it to good use.$"

LavenderTown_Gym_Lobby_Text_BernicePostBattle::
	.string "Your GHOST POKéMON look ready.\n"
	.string "Go show the LEADER!$"

LavenderTown_Gym_Lobby_Text_CoraIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

LavenderTown_Gym_Lobby_Text_CoraDefeat::
	.string "Ugh, outclassed!$"

LavenderTown_Gym_Lobby_Text_CoraReward::
	.string "You earned this. Take it!$"

LavenderTown_Gym_Lobby_Text_CoraPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

LavenderTown_Gym_Lobby_Text_DorothyIntro::
	.string "My GHOST POKéMON are itching\n"
	.string "for a battle!$"

LavenderTown_Gym_Lobby_Text_DorothyDefeat::
	.string "You're the real deal!$"

LavenderTown_Gym_Lobby_Text_DorothyReward::
	.string "Here, a prize for the winner!$"

LavenderTown_Gym_Lobby_Text_DorothyPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

LavenderTown_Gym_Lobby_Text_EdnaIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

LavenderTown_Gym_Lobby_Text_EdnaDefeat::
	.string "Wow, you're tough!$"

LavenderTown_Gym_Lobby_Text_EdnaReward::
	.string "A deal's a deal. This is yours!$"

LavenderTown_Gym_Lobby_Text_EdnaPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

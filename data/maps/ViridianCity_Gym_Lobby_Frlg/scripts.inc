ViridianCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ViridianCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
ViridianCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_GROUND
	call EventScript_GymLobbySetGate
	end

@ Sells Ground-type TMs with power under 90 (and status moves)
ViridianCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
ViridianCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_DIG
	.2byte ITEM_TM_BULLDOZE
	.2byte ITEM_TM_DRILL_RUN
	.2byte ITEM_TM_MUD_SHOT
	.2byte ITEM_TM_MUD_SLAP
	.2byte ITEM_TM_SAND_TOMB
	.2byte ITEM_TM_SCORCHING_SANDS
	.2byte ITEM_TM_SPIKES
	.2byte ITEM_TM_STOMPING_TANTRUM
	.2byte ITEM_NONE
	release
	end

@ Sells Ground-type TMs with power 90+ once you have FLAG_BADGE08_GET
ViridianCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE08_GET, ViridianCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

ViridianCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
ViridianCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_EARTHQUAKE
	.2byte ITEM_TM_EARTH_POWER
	.2byte ITEM_TM_HIGH_HORSEPOWER
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
ViridianCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_GROUND
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: LEFTOVERS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Archie::
	trainerbattle_single TRAINER_RUIN_MANIAC_ARCHIE, ViridianCity_Gym_Lobby_Text_ArchieIntro, ViridianCity_Gym_Lobby_Text_ArchieDefeat, ViridianCity_Gym_Lobby_EventScript_ArchieReward
	trainerbattle_single TRAINER_RUIN_MANIAC_ARCHIE, ViridianCity_Gym_Lobby_Text_ArchieIntro, ViridianCity_Gym_Lobby_Text_ArchieDefeat
	msgbox ViridianCity_Gym_Lobby_Text_ArchiePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_ArchieReward::
	msgbox ViridianCity_Gym_Lobby_Text_ArchieReward
	giveitem ITEM_LEFTOVERS
	release
	end

@ First win: EVIOLITE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Baldwin::
	trainerbattle_single TRAINER_RUIN_MANIAC_BALDWIN, ViridianCity_Gym_Lobby_Text_BaldwinIntro, ViridianCity_Gym_Lobby_Text_BaldwinDefeat, ViridianCity_Gym_Lobby_EventScript_BaldwinReward
	trainerbattle_single TRAINER_RUIN_MANIAC_BALDWIN, ViridianCity_Gym_Lobby_Text_BaldwinIntro, ViridianCity_Gym_Lobby_Text_BaldwinDefeat
	msgbox ViridianCity_Gym_Lobby_Text_BaldwinPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_BaldwinReward::
	msgbox ViridianCity_Gym_Lobby_Text_BaldwinReward
	giveitem ITEM_EVIOLITE
	release
	end

@ First win: ASSAULT_VEST. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Clay::
	trainerbattle_single TRAINER_RUIN_MANIAC_CLAY, ViridianCity_Gym_Lobby_Text_ClayIntro, ViridianCity_Gym_Lobby_Text_ClayDefeat, ViridianCity_Gym_Lobby_EventScript_ClayReward
	trainerbattle_single TRAINER_RUIN_MANIAC_CLAY, ViridianCity_Gym_Lobby_Text_ClayIntro, ViridianCity_Gym_Lobby_Text_ClayDefeat
	msgbox ViridianCity_Gym_Lobby_Text_ClayPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_ClayReward::
	msgbox ViridianCity_Gym_Lobby_Text_ClayReward
	giveitem ITEM_ASSAULT_VEST
	release
	end

@ First win: WEAKNESS_POLICY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Digby::
	trainerbattle_single TRAINER_RUIN_MANIAC_DIGBY, ViridianCity_Gym_Lobby_Text_DigbyIntro, ViridianCity_Gym_Lobby_Text_DigbyDefeat, ViridianCity_Gym_Lobby_EventScript_DigbyReward
	trainerbattle_single TRAINER_RUIN_MANIAC_DIGBY, ViridianCity_Gym_Lobby_Text_DigbyIntro, ViridianCity_Gym_Lobby_Text_DigbyDefeat
	msgbox ViridianCity_Gym_Lobby_Text_DigbyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_DigbyReward::
	msgbox ViridianCity_Gym_Lobby_Text_DigbyReward
	giveitem ITEM_WEAKNESS_POLICY
	release
	end

@ First win: FOCUS_SASH. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Graham::
	trainerbattle_single TRAINER_RUIN_MANIAC_GRAHAM, ViridianCity_Gym_Lobby_Text_GrahamIntro, ViridianCity_Gym_Lobby_Text_GrahamDefeat, ViridianCity_Gym_Lobby_EventScript_GrahamReward
	trainerbattle_single TRAINER_RUIN_MANIAC_GRAHAM, ViridianCity_Gym_Lobby_Text_GrahamIntro, ViridianCity_Gym_Lobby_Text_GrahamDefeat
	msgbox ViridianCity_Gym_Lobby_Text_GrahamPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_GrahamReward::
	msgbox ViridianCity_Gym_Lobby_Text_GrahamReward
	giveitem ITEM_FOCUS_SASH
	release
	end

@ First win: LIFE_ORB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
ViridianCity_Gym_Lobby_EventScript_Hector::
	trainerbattle_single TRAINER_RUIN_MANIAC_HECTOR, ViridianCity_Gym_Lobby_Text_HectorIntro, ViridianCity_Gym_Lobby_Text_HectorDefeat, ViridianCity_Gym_Lobby_EventScript_HectorReward
	trainerbattle_single TRAINER_RUIN_MANIAC_HECTOR, ViridianCity_Gym_Lobby_Text_HectorIntro, ViridianCity_Gym_Lobby_Text_HectorDefeat
	msgbox ViridianCity_Gym_Lobby_Text_HectorPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_Lobby_EventScript_HectorReward::
	msgbox ViridianCity_Gym_Lobby_Text_HectorReward
	giveitem ITEM_LIFE_ORB
	release
	end

ViridianCity_Gym_Lobby_Text_ArchieIntro::
	.string "Only GROUND-type teams get past\n"
	.string "this lobby. Show me yours!$"

ViridianCity_Gym_Lobby_Text_ArchieDefeat::
	.string "That was a great battle!$"

ViridianCity_Gym_Lobby_Text_ArchieReward::
	.string "I want you to have this.$"

ViridianCity_Gym_Lobby_Text_ArchiePostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

ViridianCity_Gym_Lobby_Text_BaldwinIntro::
	.string "I train GROUND POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

ViridianCity_Gym_Lobby_Text_BaldwinDefeat::
	.string "Not bad at all!$"

ViridianCity_Gym_Lobby_Text_BaldwinReward::
	.string "Here, you'll put it to good use.$"

ViridianCity_Gym_Lobby_Text_BaldwinPostBattle::
	.string "Your GROUND POKéMON look ready.\n"
	.string "Go show the LEADER!$"

ViridianCity_Gym_Lobby_Text_ClayIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

ViridianCity_Gym_Lobby_Text_ClayDefeat::
	.string "Ugh, outclassed!$"

ViridianCity_Gym_Lobby_Text_ClayReward::
	.string "You earned this. Take it!$"

ViridianCity_Gym_Lobby_Text_ClayPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

ViridianCity_Gym_Lobby_Text_DigbyIntro::
	.string "My GROUND POKéMON are itching\n"
	.string "for a battle!$"

ViridianCity_Gym_Lobby_Text_DigbyDefeat::
	.string "You're the real deal!$"

ViridianCity_Gym_Lobby_Text_DigbyReward::
	.string "Here, a prize for the winner!$"

ViridianCity_Gym_Lobby_Text_DigbyPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

ViridianCity_Gym_Lobby_Text_GrahamIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

ViridianCity_Gym_Lobby_Text_GrahamDefeat::
	.string "Wow, you're tough!$"

ViridianCity_Gym_Lobby_Text_GrahamReward::
	.string "A deal's a deal. This is yours!$"

ViridianCity_Gym_Lobby_Text_GrahamPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

ViridianCity_Gym_Lobby_Text_HectorIntro::
	.string "The LEADER is waiting inside.\n"
	.string "But first, a warm-up!$"

ViridianCity_Gym_Lobby_Text_HectorDefeat::
	.string "I lost...$"

ViridianCity_Gym_Lobby_Text_HectorReward::
	.string "Take this, it'll help you!$"

ViridianCity_Gym_Lobby_Text_HectorPostBattle::
	.string "The real test is inside.\n"
	.string "Good luck!$"

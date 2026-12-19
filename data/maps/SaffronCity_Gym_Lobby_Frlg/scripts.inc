SaffronCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SaffronCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
SaffronCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_PSYCHIC
	call EventScript_GymLobbySetGate
	end

@ Sells Psychic-type TMs with power under 90 (and status moves)
SaffronCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SaffronCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
SaffronCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_CALM_MIND
	.2byte ITEM_TM_LIGHT_SCREEN
	.2byte ITEM_TM_REFLECT
	.2byte ITEM_TM_REST
	.2byte ITEM_TM_SKILL_SWAP
	.2byte ITEM_TM_AGILITY
	.2byte ITEM_TM_AMNESIA
	.2byte ITEM_TM_EXPANDING_FORCE
	.2byte ITEM_TM_GRAVITY
	.2byte ITEM_TM_IMPRISON
	.2byte ITEM_TM_PSYBEAM
	.2byte ITEM_TM_PSYCHIC_FANGS
	.2byte ITEM_TM_PSYCHIC_NOISE
	.2byte ITEM_TM_PSYCHIC_TERRAIN
	.2byte ITEM_TM_PSYSHOCK
	.2byte ITEM_TM_STORED_POWER
	.2byte ITEM_TM_TRICK
	.2byte ITEM_TM_TRICK_ROOM
	.2byte ITEM_TM_ZEN_HEADBUTT
	.2byte ITEM_NONE
	release
	end

@ Sells Psychic-type TMs with power 90+ once you have FLAG_BADGE06_GET
SaffronCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE06_GET, SaffronCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart SaffronCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

SaffronCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
SaffronCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_PSYCHIC
	.2byte ITEM_TM_FUTURE_SIGHT
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
SaffronCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_PSYCHIC
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: EXP_SHARE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Gym_Lobby_EventScript_Aurora::
	trainerbattle_single TRAINER_PSYCHIC_AURORA, SaffronCity_Gym_Lobby_Text_AuroraIntro, SaffronCity_Gym_Lobby_Text_AuroraDefeat, SaffronCity_Gym_Lobby_EventScript_AuroraReward
	trainerbattle_single TRAINER_PSYCHIC_AURORA, SaffronCity_Gym_Lobby_Text_AuroraIntro, SaffronCity_Gym_Lobby_Text_AuroraDefeat
	msgbox SaffronCity_Gym_Lobby_Text_AuroraPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_Lobby_EventScript_AuroraReward::
	msgbox SaffronCity_Gym_Lobby_Text_AuroraReward
	giveitem ITEM_EXP_SHARE
	release
	end

@ First win: LUCKY_EGG. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Gym_Lobby_EventScript_Celeste::
	trainerbattle_single TRAINER_PSYCHIC_CELESTE, SaffronCity_Gym_Lobby_Text_CelesteIntro, SaffronCity_Gym_Lobby_Text_CelesteDefeat, SaffronCity_Gym_Lobby_EventScript_CelesteReward
	trainerbattle_single TRAINER_PSYCHIC_CELESTE, SaffronCity_Gym_Lobby_Text_CelesteIntro, SaffronCity_Gym_Lobby_Text_CelesteDefeat
	msgbox SaffronCity_Gym_Lobby_Text_CelestePostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_Lobby_EventScript_CelesteReward::
	msgbox SaffronCity_Gym_Lobby_Text_CelesteReward
	giveitem ITEM_LUCKY_EGG
	release
	end

@ First win: SAFETY_GOGGLES. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Gym_Lobby_EventScript_Divina::
	trainerbattle_single TRAINER_PSYCHIC_DIVINA, SaffronCity_Gym_Lobby_Text_DivinaIntro, SaffronCity_Gym_Lobby_Text_DivinaDefeat, SaffronCity_Gym_Lobby_EventScript_DivinaReward
	trainerbattle_single TRAINER_PSYCHIC_DIVINA, SaffronCity_Gym_Lobby_Text_DivinaIntro, SaffronCity_Gym_Lobby_Text_DivinaDefeat
	msgbox SaffronCity_Gym_Lobby_Text_DivinaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_Lobby_EventScript_DivinaReward::
	msgbox SaffronCity_Gym_Lobby_Text_DivinaReward
	giveitem ITEM_SAFETY_GOGGLES
	release
	end

@ First win: COVERT_CLOAK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Gym_Lobby_EventScript_Luna::
	trainerbattle_single TRAINER_PSYCHIC_LUNA, SaffronCity_Gym_Lobby_Text_LunaIntro, SaffronCity_Gym_Lobby_Text_LunaDefeat, SaffronCity_Gym_Lobby_EventScript_LunaReward
	trainerbattle_single TRAINER_PSYCHIC_LUNA, SaffronCity_Gym_Lobby_Text_LunaIntro, SaffronCity_Gym_Lobby_Text_LunaDefeat
	msgbox SaffronCity_Gym_Lobby_Text_LunaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_Lobby_EventScript_LunaReward::
	msgbox SaffronCity_Gym_Lobby_Text_LunaReward
	giveitem ITEM_COVERT_CLOAK
	release
	end

@ First win: CLEAR_AMULET. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Gym_Lobby_EventScript_Ophelia::
	trainerbattle_single TRAINER_PSYCHIC_OPHELIA, SaffronCity_Gym_Lobby_Text_OpheliaIntro, SaffronCity_Gym_Lobby_Text_OpheliaDefeat, SaffronCity_Gym_Lobby_EventScript_OpheliaReward
	trainerbattle_single TRAINER_PSYCHIC_OPHELIA, SaffronCity_Gym_Lobby_Text_OpheliaIntro, SaffronCity_Gym_Lobby_Text_OpheliaDefeat
	msgbox SaffronCity_Gym_Lobby_Text_OpheliaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_Lobby_EventScript_OpheliaReward::
	msgbox SaffronCity_Gym_Lobby_Text_OpheliaReward
	giveitem ITEM_CLEAR_AMULET
	release
	end

SaffronCity_Gym_Lobby_Text_AuroraIntro::
	.string "Only PSYCHIC-type teams get past\n"
	.string "this lobby. Show me yours!$"

SaffronCity_Gym_Lobby_Text_AuroraDefeat::
	.string "That was a great battle!$"

SaffronCity_Gym_Lobby_Text_AuroraReward::
	.string "I want you to have this.$"

SaffronCity_Gym_Lobby_Text_AuroraPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

SaffronCity_Gym_Lobby_Text_CelesteIntro::
	.string "I train PSYCHIC POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

SaffronCity_Gym_Lobby_Text_CelesteDefeat::
	.string "Not bad at all!$"

SaffronCity_Gym_Lobby_Text_CelesteReward::
	.string "Here, you'll put it to good use.$"

SaffronCity_Gym_Lobby_Text_CelestePostBattle::
	.string "Your PSYCHIC POKéMON look ready.\n"
	.string "Go show the LEADER!$"

SaffronCity_Gym_Lobby_Text_DivinaIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

SaffronCity_Gym_Lobby_Text_DivinaDefeat::
	.string "Ugh, outclassed!$"

SaffronCity_Gym_Lobby_Text_DivinaReward::
	.string "You earned this. Take it!$"

SaffronCity_Gym_Lobby_Text_DivinaPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

SaffronCity_Gym_Lobby_Text_LunaIntro::
	.string "My PSYCHIC POKéMON are itching\n"
	.string "for a battle!$"

SaffronCity_Gym_Lobby_Text_LunaDefeat::
	.string "You're the real deal!$"

SaffronCity_Gym_Lobby_Text_LunaReward::
	.string "Here, a prize for the winner!$"

SaffronCity_Gym_Lobby_Text_LunaPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

SaffronCity_Gym_Lobby_Text_OpheliaIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

SaffronCity_Gym_Lobby_Text_OpheliaDefeat::
	.string "Wow, you're tough!$"

SaffronCity_Gym_Lobby_Text_OpheliaReward::
	.string "A deal's a deal. This is yours!$"

SaffronCity_Gym_Lobby_Text_OpheliaPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

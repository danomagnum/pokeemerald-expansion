VermilionCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, VermilionCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
VermilionCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_ELECTRIC
	call EventScript_GymLobbySetGate
	end

@ Sells Electric-type TMs with power under 90 (and status moves)
VermilionCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VermilionCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
VermilionCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_SHOCK_WAVE
	.2byte ITEM_TM_CHARGE
	.2byte ITEM_TM_CHARGE_BEAM
	.2byte ITEM_TM_EERIE_IMPULSE
	.2byte ITEM_TM_ELECTRIC_TERRAIN
	.2byte ITEM_TM_ELECTROWEB
	.2byte ITEM_TM_ELECTRO_BALL
	.2byte ITEM_TM_THUNDER_FANG
	.2byte ITEM_TM_THUNDER_PUNCH
	.2byte ITEM_TM_THUNDER_WAVE
	.2byte ITEM_TM_VOLT_SWITCH
	.2byte ITEM_NONE
	release
	end

@ Sells Electric-type TMs with power 90+ once you have FLAG_BADGE03_GET
VermilionCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE03_GET, VermilionCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart VermilionCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

VermilionCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
VermilionCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_THUNDERBOLT
	.2byte ITEM_TM_THUNDER
	.2byte ITEM_TM_SUPERCELL_SLAM
	.2byte ITEM_TM_WILD_CHARGE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
VermilionCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_ELECTRIC
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: DEEP_SEA_SCALE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_Gym_Lobby_EventScript_Amp::
	trainerbattle_single TRAINER_ROCKER_AMP, VermilionCity_Gym_Lobby_Text_AmpIntro, VermilionCity_Gym_Lobby_Text_AmpDefeat, VermilionCity_Gym_Lobby_EventScript_AmpReward
	trainerbattle_single TRAINER_ROCKER_AMP, VermilionCity_Gym_Lobby_Text_AmpIntro, VermilionCity_Gym_Lobby_Text_AmpDefeat
	msgbox VermilionCity_Gym_Lobby_Text_AmpPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_Lobby_EventScript_AmpReward::
	msgbox VermilionCity_Gym_Lobby_Text_AmpReward
	giveitem ITEM_DEEP_SEA_SCALE
	release
	end

@ First win: DEEP_SEA_TOOTH. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_Gym_Lobby_EventScript_Braxton::
	trainerbattle_single TRAINER_ROCKER_BRAXTON, VermilionCity_Gym_Lobby_Text_BraxtonIntro, VermilionCity_Gym_Lobby_Text_BraxtonDefeat, VermilionCity_Gym_Lobby_EventScript_BraxtonReward
	trainerbattle_single TRAINER_ROCKER_BRAXTON, VermilionCity_Gym_Lobby_Text_BraxtonIntro, VermilionCity_Gym_Lobby_Text_BraxtonDefeat
	msgbox VermilionCity_Gym_Lobby_Text_BraxtonPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_Lobby_EventScript_BraxtonReward::
	msgbox VermilionCity_Gym_Lobby_Text_BraxtonReward
	giveitem ITEM_DEEP_SEA_TOOTH
	release
	end

@ First win: LIGHT_BALL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_Gym_Lobby_EventScript_Cody::
	trainerbattle_single TRAINER_ROCKER_CODY, VermilionCity_Gym_Lobby_Text_CodyIntro, VermilionCity_Gym_Lobby_Text_CodyDefeat, VermilionCity_Gym_Lobby_EventScript_CodyReward
	trainerbattle_single TRAINER_ROCKER_CODY, VermilionCity_Gym_Lobby_Text_CodyIntro, VermilionCity_Gym_Lobby_Text_CodyDefeat
	msgbox VermilionCity_Gym_Lobby_Text_CodyPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_Lobby_EventScript_CodyReward::
	msgbox VermilionCity_Gym_Lobby_Text_CodyReward
	giveitem ITEM_LIGHT_BALL
	release
	end

@ First win: THICK_CLUB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_Gym_Lobby_EventScript_Dante::
	trainerbattle_single TRAINER_ROCKER_DANTE, VermilionCity_Gym_Lobby_Text_DanteIntro, VermilionCity_Gym_Lobby_Text_DanteDefeat, VermilionCity_Gym_Lobby_EventScript_DanteReward
	trainerbattle_single TRAINER_ROCKER_DANTE, VermilionCity_Gym_Lobby_Text_DanteIntro, VermilionCity_Gym_Lobby_Text_DanteDefeat
	msgbox VermilionCity_Gym_Lobby_Text_DantePostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_Lobby_EventScript_DanteReward::
	msgbox VermilionCity_Gym_Lobby_Text_DanteReward
	giveitem ITEM_THICK_CLUB
	release
	end

@ First win: SOUL_DEW. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_Gym_Lobby_EventScript_Elvis::
	trainerbattle_single TRAINER_ROCKER_ELVIS, VermilionCity_Gym_Lobby_Text_ElvisIntro, VermilionCity_Gym_Lobby_Text_ElvisDefeat, VermilionCity_Gym_Lobby_EventScript_ElvisReward
	trainerbattle_single TRAINER_ROCKER_ELVIS, VermilionCity_Gym_Lobby_Text_ElvisIntro, VermilionCity_Gym_Lobby_Text_ElvisDefeat
	msgbox VermilionCity_Gym_Lobby_Text_ElvisPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_Lobby_EventScript_ElvisReward::
	msgbox VermilionCity_Gym_Lobby_Text_ElvisReward
	giveitem ITEM_SOUL_DEW
	release
	end

VermilionCity_Gym_Lobby_Text_AmpIntro::
	.string "Only ELECTRIC-type teams get past\n"
	.string "this lobby. Show me yours!$"

VermilionCity_Gym_Lobby_Text_AmpDefeat::
	.string "That was a great battle!$"

VermilionCity_Gym_Lobby_Text_AmpReward::
	.string "I want you to have this.$"

VermilionCity_Gym_Lobby_Text_AmpPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

VermilionCity_Gym_Lobby_Text_BraxtonIntro::
	.string "I train ELECTRIC POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

VermilionCity_Gym_Lobby_Text_BraxtonDefeat::
	.string "Not bad at all!$"

VermilionCity_Gym_Lobby_Text_BraxtonReward::
	.string "Here, you'll put it to good use.$"

VermilionCity_Gym_Lobby_Text_BraxtonPostBattle::
	.string "Your ELECTRIC POKéMON look ready.\n"
	.string "Go show the LEADER!$"

VermilionCity_Gym_Lobby_Text_CodyIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

VermilionCity_Gym_Lobby_Text_CodyDefeat::
	.string "Ugh, outclassed!$"

VermilionCity_Gym_Lobby_Text_CodyReward::
	.string "You earned this. Take it!$"

VermilionCity_Gym_Lobby_Text_CodyPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

VermilionCity_Gym_Lobby_Text_DanteIntro::
	.string "My ELECTRIC POKéMON are itching\n"
	.string "for a battle!$"

VermilionCity_Gym_Lobby_Text_DanteDefeat::
	.string "You're the real deal!$"

VermilionCity_Gym_Lobby_Text_DanteReward::
	.string "Here, a prize for the winner!$"

VermilionCity_Gym_Lobby_Text_DantePostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

VermilionCity_Gym_Lobby_Text_ElvisIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

VermilionCity_Gym_Lobby_Text_ElvisDefeat::
	.string "Wow, you're tough!$"

VermilionCity_Gym_Lobby_Text_ElvisReward::
	.string "A deal's a deal. This is yours!$"

VermilionCity_Gym_Lobby_Text_ElvisPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

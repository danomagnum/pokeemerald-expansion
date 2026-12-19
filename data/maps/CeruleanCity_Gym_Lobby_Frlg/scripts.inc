CeruleanCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CeruleanCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
CeruleanCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_WATER
	call EventScript_GymLobbySetGate
	end

@ Sells Water-type TMs with power under 90 (and status moves)
CeruleanCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeruleanCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeruleanCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_WATER_PULSE
	.2byte ITEM_TM_RAIN_DANCE
	.2byte ITEM_TM_CHILLING_WATER
	.2byte ITEM_TM_FLIP_TURN
	.2byte ITEM_TM_LIQUIDATION
	.2byte ITEM_TM_SCALD
	.2byte ITEM_TM_WATER_PLEDGE
	.2byte ITEM_TM_WHIRLPOOL
	.2byte ITEM_NONE
	release
	end

@ Sells Water-type TMs with power 90+ once you have FLAG_BADGE02_GET
CeruleanCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE02_GET, CeruleanCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeruleanCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

CeruleanCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
CeruleanCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_HYDRO_CANNON
	.2byte ITEM_TM_HYDRO_PUMP
	.2byte ITEM_TM_MUDDY_WATER
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
CeruleanCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_WATER
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: SNOWBALL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeruleanCity_Gym_Lobby_EventScript_Brody::
	trainerbattle_single TRAINER_FISHERMAN_BRODY, CeruleanCity_Gym_Lobby_Text_BrodyIntro, CeruleanCity_Gym_Lobby_Text_BrodyDefeat, CeruleanCity_Gym_Lobby_EventScript_BrodyReward
	trainerbattle_single TRAINER_FISHERMAN_BRODY, CeruleanCity_Gym_Lobby_Text_BrodyIntro, CeruleanCity_Gym_Lobby_Text_BrodyDefeat
	msgbox CeruleanCity_Gym_Lobby_Text_BrodyPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_Lobby_EventScript_BrodyReward::
	msgbox CeruleanCity_Gym_Lobby_Text_BrodyReward
	giveitem ITEM_SNOWBALL
	release
	end

@ First win: ABSORB_BULB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeruleanCity_Gym_Lobby_EventScript_Chase::
	trainerbattle_single TRAINER_FISHERMAN_CHASE, CeruleanCity_Gym_Lobby_Text_ChaseIntro, CeruleanCity_Gym_Lobby_Text_ChaseDefeat, CeruleanCity_Gym_Lobby_EventScript_ChaseReward
	trainerbattle_single TRAINER_FISHERMAN_CHASE, CeruleanCity_Gym_Lobby_Text_ChaseIntro, CeruleanCity_Gym_Lobby_Text_ChaseDefeat
	msgbox CeruleanCity_Gym_Lobby_Text_ChasePostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_Lobby_EventScript_ChaseReward::
	msgbox CeruleanCity_Gym_Lobby_Text_ChaseReward
	giveitem ITEM_ABSORB_BULB
	release
	end

@ First win: CELL_BATTERY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeruleanCity_Gym_Lobby_EventScript_Dexter::
	trainerbattle_single TRAINER_FISHERMAN_DEXTER, CeruleanCity_Gym_Lobby_Text_DexterIntro, CeruleanCity_Gym_Lobby_Text_DexterDefeat, CeruleanCity_Gym_Lobby_EventScript_DexterReward
	trainerbattle_single TRAINER_FISHERMAN_DEXTER, CeruleanCity_Gym_Lobby_Text_DexterIntro, CeruleanCity_Gym_Lobby_Text_DexterDefeat
	msgbox CeruleanCity_Gym_Lobby_Text_DexterPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_Lobby_EventScript_DexterReward::
	msgbox CeruleanCity_Gym_Lobby_Text_DexterReward
	giveitem ITEM_CELL_BATTERY
	release
	end

@ First win: LUMINOUS_MOSS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeruleanCity_Gym_Lobby_EventScript_Finn::
	trainerbattle_single TRAINER_FISHERMAN_FINN, CeruleanCity_Gym_Lobby_Text_FinnIntro, CeruleanCity_Gym_Lobby_Text_FinnDefeat, CeruleanCity_Gym_Lobby_EventScript_FinnReward
	trainerbattle_single TRAINER_FISHERMAN_FINN, CeruleanCity_Gym_Lobby_Text_FinnIntro, CeruleanCity_Gym_Lobby_Text_FinnDefeat
	msgbox CeruleanCity_Gym_Lobby_Text_FinnPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_Lobby_EventScript_FinnReward::
	msgbox CeruleanCity_Gym_Lobby_Text_FinnReward
	giveitem ITEM_LUMINOUS_MOSS
	release
	end

@ First win: BERRY_JUICE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeruleanCity_Gym_Lobby_EventScript_Gill::
	trainerbattle_single TRAINER_FISHERMAN_GILL, CeruleanCity_Gym_Lobby_Text_GillIntro, CeruleanCity_Gym_Lobby_Text_GillDefeat, CeruleanCity_Gym_Lobby_EventScript_GillReward
	trainerbattle_single TRAINER_FISHERMAN_GILL, CeruleanCity_Gym_Lobby_Text_GillIntro, CeruleanCity_Gym_Lobby_Text_GillDefeat
	msgbox CeruleanCity_Gym_Lobby_Text_GillPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_Lobby_EventScript_GillReward::
	msgbox CeruleanCity_Gym_Lobby_Text_GillReward
	giveitem ITEM_BERRY_JUICE
	release
	end

CeruleanCity_Gym_Lobby_Text_BrodyIntro::
	.string "Only WATER-type teams get past\n"
	.string "this lobby. Show me yours!$"

CeruleanCity_Gym_Lobby_Text_BrodyDefeat::
	.string "That was a great battle!$"

CeruleanCity_Gym_Lobby_Text_BrodyReward::
	.string "I want you to have this.$"

CeruleanCity_Gym_Lobby_Text_BrodyPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

CeruleanCity_Gym_Lobby_Text_ChaseIntro::
	.string "I train WATER POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

CeruleanCity_Gym_Lobby_Text_ChaseDefeat::
	.string "Not bad at all!$"

CeruleanCity_Gym_Lobby_Text_ChaseReward::
	.string "Here, you'll put it to good use.$"

CeruleanCity_Gym_Lobby_Text_ChasePostBattle::
	.string "Your WATER POKéMON look ready.\n"
	.string "Go show the LEADER!$"

CeruleanCity_Gym_Lobby_Text_DexterIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

CeruleanCity_Gym_Lobby_Text_DexterDefeat::
	.string "Ugh, outclassed!$"

CeruleanCity_Gym_Lobby_Text_DexterReward::
	.string "You earned this. Take it!$"

CeruleanCity_Gym_Lobby_Text_DexterPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

CeruleanCity_Gym_Lobby_Text_FinnIntro::
	.string "My WATER POKéMON are itching\n"
	.string "for a battle!$"

CeruleanCity_Gym_Lobby_Text_FinnDefeat::
	.string "You're the real deal!$"

CeruleanCity_Gym_Lobby_Text_FinnReward::
	.string "Here, a prize for the winner!$"

CeruleanCity_Gym_Lobby_Text_FinnPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

CeruleanCity_Gym_Lobby_Text_GillIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

CeruleanCity_Gym_Lobby_Text_GillDefeat::
	.string "Wow, you're tough!$"

CeruleanCity_Gym_Lobby_Text_GillReward::
	.string "A deal's a deal. This is yours!$"

CeruleanCity_Gym_Lobby_Text_GillPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

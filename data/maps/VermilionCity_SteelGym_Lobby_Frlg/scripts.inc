VermilionCity_SteelGym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, VermilionCity_SteelGym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
VermilionCity_SteelGym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_STEEL
	call EventScript_GymLobbySetGate
	end

@ Sells Steel-type TMs with power under 90 (and status moves)
VermilionCity_SteelGym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VermilionCity_SteelGym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
VermilionCity_SteelGym_Lobby_TMs::
	.2byte ITEM_TM_STEEL_WING
	.2byte ITEM_TM_FLASH_CANNON
	.2byte ITEM_TM_GYRO_BALL
	.2byte ITEM_TM_HEAVY_SLAM
	.2byte ITEM_TM_IRON_DEFENSE
	.2byte ITEM_TM_IRON_HEAD
	.2byte ITEM_TM_METAL_CLAW
	.2byte ITEM_TM_METAL_SOUND
	.2byte ITEM_TM_SMART_STRIKE
	.2byte ITEM_NONE
	release
	end

@ Sells Steel-type TMs with power 90+ once you have FLAG_BADGE14_GET
VermilionCity_SteelGym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE14_GET, VermilionCity_SteelGym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart VermilionCity_SteelGym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

VermilionCity_SteelGym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
VermilionCity_SteelGym_Lobby_TMsHigh::
	.2byte ITEM_TM_IRON_TAIL
	.2byte ITEM_TM_HARD_PRESS
	.2byte ITEM_TM_STEEL_BEAM
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
VermilionCity_SteelGym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_STEEL
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: GRIP_CLAW. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_SteelGym_Lobby_EventScript_Alloy::
	trainerbattle_single TRAINER_SCIENTIST_ALLOY, VermilionCity_SteelGym_Lobby_Text_AlloyIntro, VermilionCity_SteelGym_Lobby_Text_AlloyDefeat, VermilionCity_SteelGym_Lobby_EventScript_AlloyReward
	trainerbattle_single TRAINER_SCIENTIST_ALLOY, VermilionCity_SteelGym_Lobby_Text_AlloyIntro, VermilionCity_SteelGym_Lobby_Text_AlloyDefeat
	msgbox VermilionCity_SteelGym_Lobby_Text_AlloyPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_Lobby_EventScript_AlloyReward::
	msgbox VermilionCity_SteelGym_Lobby_Text_AlloyReward
	giveitem ITEM_GRIP_CLAW
	release
	end

@ First win: LEEK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_SteelGym_Lobby_EventScript_Bolton::
	trainerbattle_single TRAINER_SCIENTIST_BOLTON, VermilionCity_SteelGym_Lobby_Text_BoltonIntro, VermilionCity_SteelGym_Lobby_Text_BoltonDefeat, VermilionCity_SteelGym_Lobby_EventScript_BoltonReward
	trainerbattle_single TRAINER_SCIENTIST_BOLTON, VermilionCity_SteelGym_Lobby_Text_BoltonIntro, VermilionCity_SteelGym_Lobby_Text_BoltonDefeat
	msgbox VermilionCity_SteelGym_Lobby_Text_BoltonPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_Lobby_EventScript_BoltonReward::
	msgbox VermilionCity_SteelGym_Lobby_Text_BoltonReward
	giveitem ITEM_LEEK
	release
	end

@ First win: LUCKY_PUNCH. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_SteelGym_Lobby_EventScript_Colt::
	trainerbattle_single TRAINER_SCIENTIST_COLT, VermilionCity_SteelGym_Lobby_Text_ColtIntro, VermilionCity_SteelGym_Lobby_Text_ColtDefeat, VermilionCity_SteelGym_Lobby_EventScript_ColtReward
	trainerbattle_single TRAINER_SCIENTIST_COLT, VermilionCity_SteelGym_Lobby_Text_ColtIntro, VermilionCity_SteelGym_Lobby_Text_ColtDefeat
	msgbox VermilionCity_SteelGym_Lobby_Text_ColtPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_Lobby_EventScript_ColtReward::
	msgbox VermilionCity_SteelGym_Lobby_Text_ColtReward
	giveitem ITEM_LUCKY_PUNCH
	release
	end

@ First win: METAL_POWDER. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_SteelGym_Lobby_EventScript_Dorian::
	trainerbattle_single TRAINER_SCIENTIST_DORIAN, VermilionCity_SteelGym_Lobby_Text_DorianIntro, VermilionCity_SteelGym_Lobby_Text_DorianDefeat, VermilionCity_SteelGym_Lobby_EventScript_DorianReward
	trainerbattle_single TRAINER_SCIENTIST_DORIAN, VermilionCity_SteelGym_Lobby_Text_DorianIntro, VermilionCity_SteelGym_Lobby_Text_DorianDefeat
	msgbox VermilionCity_SteelGym_Lobby_Text_DorianPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_Lobby_EventScript_DorianReward::
	msgbox VermilionCity_SteelGym_Lobby_Text_DorianReward
	giveitem ITEM_METAL_POWDER
	release
	end

@ First win: QUICK_POWDER. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
VermilionCity_SteelGym_Lobby_EventScript_Emmet::
	trainerbattle_single TRAINER_SCIENTIST_EMMET, VermilionCity_SteelGym_Lobby_Text_EmmetIntro, VermilionCity_SteelGym_Lobby_Text_EmmetDefeat, VermilionCity_SteelGym_Lobby_EventScript_EmmetReward
	trainerbattle_single TRAINER_SCIENTIST_EMMET, VermilionCity_SteelGym_Lobby_Text_EmmetIntro, VermilionCity_SteelGym_Lobby_Text_EmmetDefeat
	msgbox VermilionCity_SteelGym_Lobby_Text_EmmetPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_Lobby_EventScript_EmmetReward::
	msgbox VermilionCity_SteelGym_Lobby_Text_EmmetReward
	giveitem ITEM_QUICK_POWDER
	release
	end

VermilionCity_SteelGym_Lobby_Text_AlloyIntro::
	.string "Only STEEL-type teams get past\n"
	.string "this lobby. Show me yours!$"

VermilionCity_SteelGym_Lobby_Text_AlloyDefeat::
	.string "That was a great battle!$"

VermilionCity_SteelGym_Lobby_Text_AlloyReward::
	.string "I want you to have this.$"

VermilionCity_SteelGym_Lobby_Text_AlloyPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

VermilionCity_SteelGym_Lobby_Text_BoltonIntro::
	.string "I train STEEL POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

VermilionCity_SteelGym_Lobby_Text_BoltonDefeat::
	.string "Not bad at all!$"

VermilionCity_SteelGym_Lobby_Text_BoltonReward::
	.string "Here, you'll put it to good use.$"

VermilionCity_SteelGym_Lobby_Text_BoltonPostBattle::
	.string "Your STEEL POKéMON look ready.\n"
	.string "Go show the LEADER!$"

VermilionCity_SteelGym_Lobby_Text_ColtIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

VermilionCity_SteelGym_Lobby_Text_ColtDefeat::
	.string "Ugh, outclassed!$"

VermilionCity_SteelGym_Lobby_Text_ColtReward::
	.string "You earned this. Take it!$"

VermilionCity_SteelGym_Lobby_Text_ColtPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

VermilionCity_SteelGym_Lobby_Text_DorianIntro::
	.string "My STEEL POKéMON are itching\n"
	.string "for a battle!$"

VermilionCity_SteelGym_Lobby_Text_DorianDefeat::
	.string "You're the real deal!$"

VermilionCity_SteelGym_Lobby_Text_DorianReward::
	.string "Here, a prize for the winner!$"

VermilionCity_SteelGym_Lobby_Text_DorianPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

VermilionCity_SteelGym_Lobby_Text_EmmetIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

VermilionCity_SteelGym_Lobby_Text_EmmetDefeat::
	.string "Wow, you're tough!$"

VermilionCity_SteelGym_Lobby_Text_EmmetReward::
	.string "A deal's a deal. This is yours!$"

VermilionCity_SteelGym_Lobby_Text_EmmetPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

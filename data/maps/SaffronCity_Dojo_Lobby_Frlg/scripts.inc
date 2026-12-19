SaffronCity_Dojo_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SaffronCity_Dojo_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
SaffronCity_Dojo_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_FIGHTING
	call EventScript_GymLobbySetGate
	end

@ Sells Fighting-type TMs with power under 90 (and status moves)
SaffronCity_Dojo_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SaffronCity_Dojo_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
SaffronCity_Dojo_Lobby_TMs::
	.2byte ITEM_TM_BULK_UP
	.2byte ITEM_TM_BRICK_BREAK
	.2byte ITEM_TM_AURA_SPHERE
	.2byte ITEM_TM_BODY_PRESS
	.2byte ITEM_TM_COACHING
	.2byte ITEM_TM_DRAIN_PUNCH
	.2byte ITEM_TM_LOW_KICK
	.2byte ITEM_TM_LOW_SWEEP
	.2byte ITEM_TM_REVERSAL
	.2byte ITEM_TM_UPPER_HAND
	.2byte ITEM_TM_VACUUM_WAVE
	.2byte ITEM_NONE
	release
	end

@ Sells Fighting-type TMs with power 90+ once you have FLAG_BADGE11_GET
SaffronCity_Dojo_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE11_GET, SaffronCity_Dojo_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart SaffronCity_Dojo_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

SaffronCity_Dojo_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
SaffronCity_Dojo_Lobby_TMsHigh::
	.2byte ITEM_TM_FOCUS_PUNCH
	.2byte ITEM_TM_CLOSE_COMBAT
	.2byte ITEM_TM_FOCUS_BLAST
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
SaffronCity_Dojo_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_FIGHTING
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: MISTY_SEED. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Dojo_Lobby_EventScript_Bridget::
	trainerbattle_single TRAINER_CRUSH_GIRL_BRIDGET, SaffronCity_Dojo_Lobby_Text_BridgetIntro, SaffronCity_Dojo_Lobby_Text_BridgetDefeat, SaffronCity_Dojo_Lobby_EventScript_BridgetReward
	trainerbattle_single TRAINER_CRUSH_GIRL_BRIDGET, SaffronCity_Dojo_Lobby_Text_BridgetIntro, SaffronCity_Dojo_Lobby_Text_BridgetDefeat
	msgbox SaffronCity_Dojo_Lobby_Text_BridgetPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_Lobby_EventScript_BridgetReward::
	msgbox SaffronCity_Dojo_Lobby_Text_BridgetReward
	giveitem ITEM_MISTY_SEED
	release
	end

@ First win: GRASSY_SEED. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Dojo_Lobby_EventScript_Claire::
	trainerbattle_single TRAINER_CRUSH_GIRL_CLAIRE, SaffronCity_Dojo_Lobby_Text_ClaireIntro, SaffronCity_Dojo_Lobby_Text_ClaireDefeat, SaffronCity_Dojo_Lobby_EventScript_ClaireReward
	trainerbattle_single TRAINER_CRUSH_GIRL_CLAIRE, SaffronCity_Dojo_Lobby_Text_ClaireIntro, SaffronCity_Dojo_Lobby_Text_ClaireDefeat
	msgbox SaffronCity_Dojo_Lobby_Text_ClairePostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_Lobby_EventScript_ClaireReward::
	msgbox SaffronCity_Dojo_Lobby_Text_ClaireReward
	giveitem ITEM_GRASSY_SEED
	release
	end

@ First win: TERRAIN_EXTENDER. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Dojo_Lobby_EventScript_Darcy::
	trainerbattle_single TRAINER_CRUSH_GIRL_DARCY, SaffronCity_Dojo_Lobby_Text_DarcyIntro, SaffronCity_Dojo_Lobby_Text_DarcyDefeat, SaffronCity_Dojo_Lobby_EventScript_DarcyReward
	trainerbattle_single TRAINER_CRUSH_GIRL_DARCY, SaffronCity_Dojo_Lobby_Text_DarcyIntro, SaffronCity_Dojo_Lobby_Text_DarcyDefeat
	msgbox SaffronCity_Dojo_Lobby_Text_DarcyPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_Lobby_EventScript_DarcyReward::
	msgbox SaffronCity_Dojo_Lobby_Text_DarcyReward
	giveitem ITEM_TERRAIN_EXTENDER
	release
	end

@ First win: LIGHT_CLAY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Dojo_Lobby_EventScript_Greta::
	trainerbattle_single TRAINER_CRUSH_GIRL_GRETA, SaffronCity_Dojo_Lobby_Text_GretaIntro, SaffronCity_Dojo_Lobby_Text_GretaDefeat, SaffronCity_Dojo_Lobby_EventScript_GretaReward
	trainerbattle_single TRAINER_CRUSH_GIRL_GRETA, SaffronCity_Dojo_Lobby_Text_GretaIntro, SaffronCity_Dojo_Lobby_Text_GretaDefeat
	msgbox SaffronCity_Dojo_Lobby_Text_GretaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_Lobby_EventScript_GretaReward::
	msgbox SaffronCity_Dojo_Lobby_Text_GretaReward
	giveitem ITEM_LIGHT_CLAY
	release
	end

@ First win: UTILITY_UMBRELLA. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SaffronCity_Dojo_Lobby_EventScript_Hilda::
	trainerbattle_single TRAINER_CRUSH_GIRL_HILDA, SaffronCity_Dojo_Lobby_Text_HildaIntro, SaffronCity_Dojo_Lobby_Text_HildaDefeat, SaffronCity_Dojo_Lobby_EventScript_HildaReward
	trainerbattle_single TRAINER_CRUSH_GIRL_HILDA, SaffronCity_Dojo_Lobby_Text_HildaIntro, SaffronCity_Dojo_Lobby_Text_HildaDefeat
	msgbox SaffronCity_Dojo_Lobby_Text_HildaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_Lobby_EventScript_HildaReward::
	msgbox SaffronCity_Dojo_Lobby_Text_HildaReward
	giveitem ITEM_UTILITY_UMBRELLA
	release
	end

SaffronCity_Dojo_Lobby_Text_BridgetIntro::
	.string "Only FIGHTING-type teams get past\n"
	.string "this lobby. Show me yours!$"

SaffronCity_Dojo_Lobby_Text_BridgetDefeat::
	.string "That was a great battle!$"

SaffronCity_Dojo_Lobby_Text_BridgetReward::
	.string "I want you to have this.$"

SaffronCity_Dojo_Lobby_Text_BridgetPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

SaffronCity_Dojo_Lobby_Text_ClaireIntro::
	.string "I train FIGHTING POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

SaffronCity_Dojo_Lobby_Text_ClaireDefeat::
	.string "Not bad at all!$"

SaffronCity_Dojo_Lobby_Text_ClaireReward::
	.string "Here, you'll put it to good use.$"

SaffronCity_Dojo_Lobby_Text_ClairePostBattle::
	.string "Your FIGHTING POKéMON look ready.\n"
	.string "Go show the LEADER!$"

SaffronCity_Dojo_Lobby_Text_DarcyIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

SaffronCity_Dojo_Lobby_Text_DarcyDefeat::
	.string "Ugh, outclassed!$"

SaffronCity_Dojo_Lobby_Text_DarcyReward::
	.string "You earned this. Take it!$"

SaffronCity_Dojo_Lobby_Text_DarcyPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

SaffronCity_Dojo_Lobby_Text_GretaIntro::
	.string "My FIGHTING POKéMON are itching\n"
	.string "for a battle!$"

SaffronCity_Dojo_Lobby_Text_GretaDefeat::
	.string "You're the real deal!$"

SaffronCity_Dojo_Lobby_Text_GretaReward::
	.string "Here, a prize for the winner!$"

SaffronCity_Dojo_Lobby_Text_GretaPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

SaffronCity_Dojo_Lobby_Text_HildaIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

SaffronCity_Dojo_Lobby_Text_HildaDefeat::
	.string "Wow, you're tough!$"

SaffronCity_Dojo_Lobby_Text_HildaReward::
	.string "A deal's a deal. This is yours!$"

SaffronCity_Dojo_Lobby_Text_HildaPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

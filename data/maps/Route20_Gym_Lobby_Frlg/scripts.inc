Route20_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route20_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
Route20_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_ICE
	call EventScript_GymLobbySetGate
	end

@ Sells Ice-type TMs with power under 90 (and status moves)
Route20_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route20_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Route20_Gym_Lobby_TMs::
	.2byte ITEM_TM_HAIL
	.2byte ITEM_TM_AVALANCHE
	.2byte ITEM_TM_HAZE
	.2byte ITEM_TM_ICE_FANG
	.2byte ITEM_TM_ICE_PUNCH
	.2byte ITEM_TM_ICE_SPINNER
	.2byte ITEM_TM_ICICLE_SPEAR
	.2byte ITEM_TM_ICY_WIND
	.2byte ITEM_TM_SNOWSCAPE
	.2byte ITEM_TM_TRIPLE_AXEL
	.2byte ITEM_NONE
	release
	end

@ Sells Ice-type TMs with power 90+ once you have FLAG_BADGE15_GET
Route20_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE15_GET, Route20_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route20_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

Route20_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
Route20_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_ICE_BEAM
	.2byte ITEM_TM_BLIZZARD
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
Route20_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_ICE
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: EJECT_BUTTON. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route20_Gym_Lobby_EventScript_Alpine::
	trainerbattle_single TRAINER_COOLTRAINER_ALPINE, Route20_Gym_Lobby_Text_AlpineIntro, Route20_Gym_Lobby_Text_AlpineDefeat, Route20_Gym_Lobby_EventScript_AlpineReward
	trainerbattle_single TRAINER_COOLTRAINER_ALPINE, Route20_Gym_Lobby_Text_AlpineIntro, Route20_Gym_Lobby_Text_AlpineDefeat
	msgbox Route20_Gym_Lobby_Text_AlpinePostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_Lobby_EventScript_AlpineReward::
	msgbox Route20_Gym_Lobby_Text_AlpineReward
	giveitem ITEM_EJECT_BUTTON
	release
	end

@ First win: RED_CARD. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route20_Gym_Lobby_EventScript_Blanca::
	trainerbattle_single TRAINER_COOLTRAINER_BLANCA, Route20_Gym_Lobby_Text_BlancaIntro, Route20_Gym_Lobby_Text_BlancaDefeat, Route20_Gym_Lobby_EventScript_BlancaReward
	trainerbattle_single TRAINER_COOLTRAINER_BLANCA, Route20_Gym_Lobby_Text_BlancaIntro, Route20_Gym_Lobby_Text_BlancaDefeat
	msgbox Route20_Gym_Lobby_Text_BlancaPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_Lobby_EventScript_BlancaReward::
	msgbox Route20_Gym_Lobby_Text_BlancaReward
	giveitem ITEM_RED_CARD
	release
	end

@ First win: AIR_BALLOON. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route20_Gym_Lobby_EventScript_Crystal::
	trainerbattle_single TRAINER_COOLTRAINER_CRYSTAL, Route20_Gym_Lobby_Text_CrystalIntro, Route20_Gym_Lobby_Text_CrystalDefeat, Route20_Gym_Lobby_EventScript_CrystalReward
	trainerbattle_single TRAINER_COOLTRAINER_CRYSTAL, Route20_Gym_Lobby_Text_CrystalIntro, Route20_Gym_Lobby_Text_CrystalDefeat
	msgbox Route20_Gym_Lobby_Text_CrystalPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_Lobby_EventScript_CrystalReward::
	msgbox Route20_Gym_Lobby_Text_CrystalReward
	giveitem ITEM_AIR_BALLOON
	release
	end

@ First win: HEAVY_DUTY_BOOTS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route20_Gym_Lobby_EventScript_Frostine::
	trainerbattle_single TRAINER_COOLTRAINER_FROSTINE, Route20_Gym_Lobby_Text_FrostineIntro, Route20_Gym_Lobby_Text_FrostineDefeat, Route20_Gym_Lobby_EventScript_FrostineReward
	trainerbattle_single TRAINER_COOLTRAINER_FROSTINE, Route20_Gym_Lobby_Text_FrostineIntro, Route20_Gym_Lobby_Text_FrostineDefeat
	msgbox Route20_Gym_Lobby_Text_FrostinePostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_Lobby_EventScript_FrostineReward::
	msgbox Route20_Gym_Lobby_Text_FrostineReward
	giveitem ITEM_HEAVY_DUTY_BOOTS
	release
	end

@ First win: BOOSTER_ENERGY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route20_Gym_Lobby_EventScript_Ivy::
	trainerbattle_single TRAINER_COOLTRAINER_IVY, Route20_Gym_Lobby_Text_IvyIntro, Route20_Gym_Lobby_Text_IvyDefeat, Route20_Gym_Lobby_EventScript_IvyReward
	trainerbattle_single TRAINER_COOLTRAINER_IVY, Route20_Gym_Lobby_Text_IvyIntro, Route20_Gym_Lobby_Text_IvyDefeat
	msgbox Route20_Gym_Lobby_Text_IvyPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_Lobby_EventScript_IvyReward::
	msgbox Route20_Gym_Lobby_Text_IvyReward
	giveitem ITEM_BOOSTER_ENERGY
	release
	end

Route20_Gym_Lobby_Text_AlpineIntro::
	.string "Only ICE-type teams get past\n"
	.string "this lobby. Show me yours!$"

Route20_Gym_Lobby_Text_AlpineDefeat::
	.string "That was a great battle!$"

Route20_Gym_Lobby_Text_AlpineReward::
	.string "I want you to have this.$"

Route20_Gym_Lobby_Text_AlpinePostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

Route20_Gym_Lobby_Text_BlancaIntro::
	.string "I train ICE POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

Route20_Gym_Lobby_Text_BlancaDefeat::
	.string "Not bad at all!$"

Route20_Gym_Lobby_Text_BlancaReward::
	.string "Here, you'll put it to good use.$"

Route20_Gym_Lobby_Text_BlancaPostBattle::
	.string "Your ICE POKéMON look ready.\n"
	.string "Go show the LEADER!$"

Route20_Gym_Lobby_Text_CrystalIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

Route20_Gym_Lobby_Text_CrystalDefeat::
	.string "Ugh, outclassed!$"

Route20_Gym_Lobby_Text_CrystalReward::
	.string "You earned this. Take it!$"

Route20_Gym_Lobby_Text_CrystalPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

Route20_Gym_Lobby_Text_FrostineIntro::
	.string "My ICE POKéMON are itching\n"
	.string "for a battle!$"

Route20_Gym_Lobby_Text_FrostineDefeat::
	.string "You're the real deal!$"

Route20_Gym_Lobby_Text_FrostineReward::
	.string "Here, a prize for the winner!$"

Route20_Gym_Lobby_Text_FrostinePostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

Route20_Gym_Lobby_Text_IvyIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

Route20_Gym_Lobby_Text_IvyDefeat::
	.string "Wow, you're tough!$"

Route20_Gym_Lobby_Text_IvyReward::
	.string "A deal's a deal. This is yours!$"

Route20_Gym_Lobby_Text_IvyPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

FuchsiaCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FuchsiaCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
FuchsiaCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_POISON
	call EventScript_GymLobbySetGate
	end

@ Sells Poison-type TMs with power under 90 (and status moves)
FuchsiaCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart FuchsiaCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
FuchsiaCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_TOXIC
	.2byte ITEM_TM_ACID_SPRAY
	.2byte ITEM_TM_POISON_JAB
	.2byte ITEM_TM_POISON_TAIL
	.2byte ITEM_TM_TOXIC_SPIKES
	.2byte ITEM_TM_VENOSHOCK
	.2byte ITEM_NONE
	release
	end

@ Sells Poison-type TMs with power 90+ once you have FLAG_BADGE05_GET
FuchsiaCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, FuchsiaCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart FuchsiaCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

FuchsiaCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
FuchsiaCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_SLUDGE_BOMB
	.2byte ITEM_TM_GUNK_SHOT
	.2byte ITEM_TM_SLUDGE_WAVE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
FuchsiaCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_POISON
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: HEAT_ROCK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
FuchsiaCity_Gym_Lobby_EventScript_Bram::
	trainerbattle_single TRAINER_TAMER_BRAM, FuchsiaCity_Gym_Lobby_Text_BramIntro, FuchsiaCity_Gym_Lobby_Text_BramDefeat, FuchsiaCity_Gym_Lobby_EventScript_BramReward
	trainerbattle_single TRAINER_TAMER_BRAM, FuchsiaCity_Gym_Lobby_Text_BramIntro, FuchsiaCity_Gym_Lobby_Text_BramDefeat
	msgbox FuchsiaCity_Gym_Lobby_Text_BramPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_Lobby_EventScript_BramReward::
	msgbox FuchsiaCity_Gym_Lobby_Text_BramReward
	giveitem ITEM_HEAT_ROCK
	release
	end

@ First win: SMOOTH_ROCK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
FuchsiaCity_Gym_Lobby_EventScript_Crispin::
	trainerbattle_single TRAINER_TAMER_CRISPIN, FuchsiaCity_Gym_Lobby_Text_CrispinIntro, FuchsiaCity_Gym_Lobby_Text_CrispinDefeat, FuchsiaCity_Gym_Lobby_EventScript_CrispinReward
	trainerbattle_single TRAINER_TAMER_CRISPIN, FuchsiaCity_Gym_Lobby_Text_CrispinIntro, FuchsiaCity_Gym_Lobby_Text_CrispinDefeat
	msgbox FuchsiaCity_Gym_Lobby_Text_CrispinPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_Lobby_EventScript_CrispinReward::
	msgbox FuchsiaCity_Gym_Lobby_Text_CrispinReward
	giveitem ITEM_SMOOTH_ROCK
	release
	end

@ First win: ICY_ROCK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
FuchsiaCity_Gym_Lobby_EventScript_Drake::
	trainerbattle_single TRAINER_TAMER_DRAKE, FuchsiaCity_Gym_Lobby_Text_DrakeIntro, FuchsiaCity_Gym_Lobby_Text_DrakeDefeat, FuchsiaCity_Gym_Lobby_EventScript_DrakeReward
	trainerbattle_single TRAINER_TAMER_DRAKE, FuchsiaCity_Gym_Lobby_Text_DrakeIntro, FuchsiaCity_Gym_Lobby_Text_DrakeDefeat
	msgbox FuchsiaCity_Gym_Lobby_Text_DrakePostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_Lobby_EventScript_DrakeReward::
	msgbox FuchsiaCity_Gym_Lobby_Text_DrakeReward
	giveitem ITEM_ICY_ROCK
	release
	end

@ First win: ELECTRIC_SEED. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
FuchsiaCity_Gym_Lobby_EventScript_Fang::
	trainerbattle_single TRAINER_TAMER_FANG, FuchsiaCity_Gym_Lobby_Text_FangIntro, FuchsiaCity_Gym_Lobby_Text_FangDefeat, FuchsiaCity_Gym_Lobby_EventScript_FangReward
	trainerbattle_single TRAINER_TAMER_FANG, FuchsiaCity_Gym_Lobby_Text_FangIntro, FuchsiaCity_Gym_Lobby_Text_FangDefeat
	msgbox FuchsiaCity_Gym_Lobby_Text_FangPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_Lobby_EventScript_FangReward::
	msgbox FuchsiaCity_Gym_Lobby_Text_FangReward
	giveitem ITEM_ELECTRIC_SEED
	release
	end

@ First win: PSYCHIC_SEED. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
FuchsiaCity_Gym_Lobby_EventScript_Lucius::
	trainerbattle_single TRAINER_TAMER_LUCIUS, FuchsiaCity_Gym_Lobby_Text_LuciusIntro, FuchsiaCity_Gym_Lobby_Text_LuciusDefeat, FuchsiaCity_Gym_Lobby_EventScript_LuciusReward
	trainerbattle_single TRAINER_TAMER_LUCIUS, FuchsiaCity_Gym_Lobby_Text_LuciusIntro, FuchsiaCity_Gym_Lobby_Text_LuciusDefeat
	msgbox FuchsiaCity_Gym_Lobby_Text_LuciusPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_Lobby_EventScript_LuciusReward::
	msgbox FuchsiaCity_Gym_Lobby_Text_LuciusReward
	giveitem ITEM_PSYCHIC_SEED
	release
	end

FuchsiaCity_Gym_Lobby_Text_BramIntro::
	.string "Only POISON-type teams get past\n"
	.string "this lobby. Show me yours!$"

FuchsiaCity_Gym_Lobby_Text_BramDefeat::
	.string "That was a great battle!$"

FuchsiaCity_Gym_Lobby_Text_BramReward::
	.string "I want you to have this.$"

FuchsiaCity_Gym_Lobby_Text_BramPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

FuchsiaCity_Gym_Lobby_Text_CrispinIntro::
	.string "I train POISON POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

FuchsiaCity_Gym_Lobby_Text_CrispinDefeat::
	.string "Not bad at all!$"

FuchsiaCity_Gym_Lobby_Text_CrispinReward::
	.string "Here, you'll put it to good use.$"

FuchsiaCity_Gym_Lobby_Text_CrispinPostBattle::
	.string "Your POISON POKéMON look ready.\n"
	.string "Go show the LEADER!$"

FuchsiaCity_Gym_Lobby_Text_DrakeIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

FuchsiaCity_Gym_Lobby_Text_DrakeDefeat::
	.string "Ugh, outclassed!$"

FuchsiaCity_Gym_Lobby_Text_DrakeReward::
	.string "You earned this. Take it!$"

FuchsiaCity_Gym_Lobby_Text_DrakePostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

FuchsiaCity_Gym_Lobby_Text_FangIntro::
	.string "My POISON POKéMON are itching\n"
	.string "for a battle!$"

FuchsiaCity_Gym_Lobby_Text_FangDefeat::
	.string "You're the real deal!$"

FuchsiaCity_Gym_Lobby_Text_FangReward::
	.string "Here, a prize for the winner!$"

FuchsiaCity_Gym_Lobby_Text_FangPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

FuchsiaCity_Gym_Lobby_Text_LuciusIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

FuchsiaCity_Gym_Lobby_Text_LuciusDefeat::
	.string "Wow, you're tough!$"

FuchsiaCity_Gym_Lobby_Text_LuciusReward::
	.string "A deal's a deal. This is yours!$"

FuchsiaCity_Gym_Lobby_Text_LuciusPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

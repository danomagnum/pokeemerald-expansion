Route25_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route25_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
Route25_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_DARK
	call EventScript_GymLobbySetGate
	end

@ Sells Dark-type TMs with power under 90 (and status moves)
Route25_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route25_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Route25_Gym_Lobby_TMs::
	.2byte ITEM_TM_TAUNT
	.2byte ITEM_TM_TORMENT
	.2byte ITEM_TM_THIEF
	.2byte ITEM_TM_SNATCH
	.2byte ITEM_TM_CRUNCH
	.2byte ITEM_TM_DARK_PULSE
	.2byte ITEM_TM_FAKE_TEARS
	.2byte ITEM_TM_FLING
	.2byte ITEM_TM_KNOCK_OFF
	.2byte ITEM_TM_LASH_OUT
	.2byte ITEM_TM_NASTY_PLOT
	.2byte ITEM_TM_SNARL
	.2byte ITEM_TM_THROAT_CHOP
	.2byte ITEM_NONE
	release
	end

@ Sells Dark-type TMs with power 90+ once you have FLAG_BADGE17_GET
Route25_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE17_GET, Route25_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route25_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

Route25_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
Route25_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_FOUL_PLAY
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
Route25_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_DARK
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: PROTECTIVE_PADS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route25_Gym_Lobby_EventScript_Bruno::
	trainerbattle_single TRAINER_CUE_BALL_BRUNO, Route25_Gym_Lobby_Text_BrunoIntro, Route25_Gym_Lobby_Text_BrunoDefeat, Route25_Gym_Lobby_EventScript_BrunoReward
	trainerbattle_single TRAINER_CUE_BALL_BRUNO, Route25_Gym_Lobby_Text_BrunoIntro, Route25_Gym_Lobby_Text_BrunoDefeat
	msgbox Route25_Gym_Lobby_Text_BrunoPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_Lobby_EventScript_BrunoReward::
	msgbox Route25_Gym_Lobby_Text_BrunoReward
	giveitem ITEM_PROTECTIVE_PADS
	release
	end

@ First win: ROOM_SERVICE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route25_Gym_Lobby_EventScript_Cash::
	trainerbattle_single TRAINER_CUE_BALL_CASH, Route25_Gym_Lobby_Text_CashIntro, Route25_Gym_Lobby_Text_CashDefeat, Route25_Gym_Lobby_EventScript_CashReward
	trainerbattle_single TRAINER_CUE_BALL_CASH, Route25_Gym_Lobby_Text_CashIntro, Route25_Gym_Lobby_Text_CashDefeat
	msgbox Route25_Gym_Lobby_Text_CashPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_Lobby_EventScript_CashReward::
	msgbox Route25_Gym_Lobby_Text_CashReward
	giveitem ITEM_ROOM_SERVICE
	release
	end

@ First win: SHED_SHELL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route25_Gym_Lobby_EventScript_Duke::
	trainerbattle_single TRAINER_CUE_BALL_DUKE, Route25_Gym_Lobby_Text_DukeIntro, Route25_Gym_Lobby_Text_DukeDefeat, Route25_Gym_Lobby_EventScript_DukeReward
	trainerbattle_single TRAINER_CUE_BALL_DUKE, Route25_Gym_Lobby_Text_DukeIntro, Route25_Gym_Lobby_Text_DukeDefeat
	msgbox Route25_Gym_Lobby_Text_DukePostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_Lobby_EventScript_DukeReward::
	msgbox Route25_Gym_Lobby_Text_DukeReward
	giveitem ITEM_SHED_SHELL
	release
	end

@ First win: BIG_ROOT. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route25_Gym_Lobby_EventScript_Flint::
	trainerbattle_single TRAINER_CUE_BALL_FLINT, Route25_Gym_Lobby_Text_FlintIntro, Route25_Gym_Lobby_Text_FlintDefeat, Route25_Gym_Lobby_EventScript_FlintReward
	trainerbattle_single TRAINER_CUE_BALL_FLINT, Route25_Gym_Lobby_Text_FlintIntro, Route25_Gym_Lobby_Text_FlintDefeat
	msgbox Route25_Gym_Lobby_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_Lobby_EventScript_FlintReward::
	msgbox Route25_Gym_Lobby_Text_FlintReward
	giveitem ITEM_BIG_ROOT
	release
	end

@ First win: BINDING_BAND. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route25_Gym_Lobby_EventScript_Gunnar::
	trainerbattle_single TRAINER_CUE_BALL_GUNNAR, Route25_Gym_Lobby_Text_GunnarIntro, Route25_Gym_Lobby_Text_GunnarDefeat, Route25_Gym_Lobby_EventScript_GunnarReward
	trainerbattle_single TRAINER_CUE_BALL_GUNNAR, Route25_Gym_Lobby_Text_GunnarIntro, Route25_Gym_Lobby_Text_GunnarDefeat
	msgbox Route25_Gym_Lobby_Text_GunnarPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_Lobby_EventScript_GunnarReward::
	msgbox Route25_Gym_Lobby_Text_GunnarReward
	giveitem ITEM_BINDING_BAND
	release
	end

Route25_Gym_Lobby_Text_BrunoIntro::
	.string "Only DARK-type teams get past\n"
	.string "this lobby. Show me yours!$"

Route25_Gym_Lobby_Text_BrunoDefeat::
	.string "That was a great battle!$"

Route25_Gym_Lobby_Text_BrunoReward::
	.string "I want you to have this.$"

Route25_Gym_Lobby_Text_BrunoPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

Route25_Gym_Lobby_Text_CashIntro::
	.string "I train DARK POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

Route25_Gym_Lobby_Text_CashDefeat::
	.string "Not bad at all!$"

Route25_Gym_Lobby_Text_CashReward::
	.string "Here, you'll put it to good use.$"

Route25_Gym_Lobby_Text_CashPostBattle::
	.string "Your DARK POKéMON look ready.\n"
	.string "Go show the LEADER!$"

Route25_Gym_Lobby_Text_DukeIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

Route25_Gym_Lobby_Text_DukeDefeat::
	.string "Ugh, outclassed!$"

Route25_Gym_Lobby_Text_DukeReward::
	.string "You earned this. Take it!$"

Route25_Gym_Lobby_Text_DukePostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

Route25_Gym_Lobby_Text_FlintIntro::
	.string "My DARK POKéMON are itching\n"
	.string "for a battle!$"

Route25_Gym_Lobby_Text_FlintDefeat::
	.string "You're the real deal!$"

Route25_Gym_Lobby_Text_FlintReward::
	.string "Here, a prize for the winner!$"

Route25_Gym_Lobby_Text_FlintPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

Route25_Gym_Lobby_Text_GunnarIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

Route25_Gym_Lobby_Text_GunnarDefeat::
	.string "Wow, you're tough!$"

Route25_Gym_Lobby_Text_GunnarReward::
	.string "A deal's a deal. This is yours!$"

Route25_Gym_Lobby_Text_GunnarPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

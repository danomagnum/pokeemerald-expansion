Route13_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route13_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
Route13_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_FLYING
	call EventScript_GymLobbySetGate
	end

@ Sells Flying-type TMs with power under 90 (and status moves)
Route13_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route13_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
Route13_Gym_Lobby_TMs::
	.2byte ITEM_TM_AERIAL_ACE
	.2byte ITEM_TM_ACROBATICS
	.2byte ITEM_TM_AIR_CUTTER
	.2byte ITEM_TM_AIR_SLASH
	.2byte ITEM_TM_DUAL_WINGBEAT
	.2byte ITEM_TM_FEATHER_DANCE
	.2byte ITEM_TM_TAILWIND
	.2byte ITEM_NONE
	release
	end

@ Sells Flying-type TMs with power 90+ once you have FLAG_BADGE09_GET
Route13_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE09_GET, Route13_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart Route13_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

Route13_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
Route13_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_BRAVE_BIRD
	.2byte ITEM_TM_HURRICANE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
Route13_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_FLYING
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: MENTAL_HERB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route13_Gym_Lobby_EventScript_Rook::
	trainerbattle_single TRAINER_BIRD_KEEPER_ROOK, Route13_Gym_Lobby_Text_RookIntro, Route13_Gym_Lobby_Text_RookDefeat, Route13_Gym_Lobby_EventScript_RookReward
	trainerbattle_single TRAINER_BIRD_KEEPER_ROOK, Route13_Gym_Lobby_Text_RookIntro, Route13_Gym_Lobby_Text_RookDefeat
	msgbox Route13_Gym_Lobby_Text_RookPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_Lobby_EventScript_RookReward::
	msgbox Route13_Gym_Lobby_Text_RookReward
	giveitem ITEM_MENTAL_HERB
	release
	end

@ First win: WHITE_HERB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route13_Gym_Lobby_EventScript_Swift::
	trainerbattle_single TRAINER_BIRD_KEEPER_SWIFT, Route13_Gym_Lobby_Text_SwiftIntro, Route13_Gym_Lobby_Text_SwiftDefeat, Route13_Gym_Lobby_EventScript_SwiftReward
	trainerbattle_single TRAINER_BIRD_KEEPER_SWIFT, Route13_Gym_Lobby_Text_SwiftIntro, Route13_Gym_Lobby_Text_SwiftDefeat
	msgbox Route13_Gym_Lobby_Text_SwiftPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_Lobby_EventScript_SwiftReward::
	msgbox Route13_Gym_Lobby_Text_SwiftReward
	giveitem ITEM_WHITE_HERB
	release
	end

@ First win: POWER_HERB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route13_Gym_Lobby_EventScript_Talon::
	trainerbattle_single TRAINER_BIRD_KEEPER_TALON, Route13_Gym_Lobby_Text_TalonIntro, Route13_Gym_Lobby_Text_TalonDefeat, Route13_Gym_Lobby_EventScript_TalonReward
	trainerbattle_single TRAINER_BIRD_KEEPER_TALON, Route13_Gym_Lobby_Text_TalonIntro, Route13_Gym_Lobby_Text_TalonDefeat
	msgbox Route13_Gym_Lobby_Text_TalonPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_Lobby_EventScript_TalonReward::
	msgbox Route13_Gym_Lobby_Text_TalonReward
	giveitem ITEM_POWER_HERB
	release
	end

@ First win: MIRROR_HERB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route13_Gym_Lobby_EventScript_Wren::
	trainerbattle_single TRAINER_BIRD_KEEPER_WREN, Route13_Gym_Lobby_Text_WrenIntro, Route13_Gym_Lobby_Text_WrenDefeat, Route13_Gym_Lobby_EventScript_WrenReward
	trainerbattle_single TRAINER_BIRD_KEEPER_WREN, Route13_Gym_Lobby_Text_WrenIntro, Route13_Gym_Lobby_Text_WrenDefeat
	msgbox Route13_Gym_Lobby_Text_WrenPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_Lobby_EventScript_WrenReward::
	msgbox Route13_Gym_Lobby_Text_WrenReward
	giveitem ITEM_MIRROR_HERB
	release
	end

@ First win: DAMP_ROCK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
Route13_Gym_Lobby_EventScript_Falcon::
	trainerbattle_single TRAINER_BIRD_KEEPER_FALCON, Route13_Gym_Lobby_Text_FalconIntro, Route13_Gym_Lobby_Text_FalconDefeat, Route13_Gym_Lobby_EventScript_FalconReward
	trainerbattle_single TRAINER_BIRD_KEEPER_FALCON, Route13_Gym_Lobby_Text_FalconIntro, Route13_Gym_Lobby_Text_FalconDefeat
	msgbox Route13_Gym_Lobby_Text_FalconPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_Lobby_EventScript_FalconReward::
	msgbox Route13_Gym_Lobby_Text_FalconReward
	giveitem ITEM_DAMP_ROCK
	release
	end

Route13_Gym_Lobby_Text_RookIntro::
	.string "Only FLYING-type teams get past\n"
	.string "this lobby. Show me yours!$"

Route13_Gym_Lobby_Text_RookDefeat::
	.string "That was a great battle!$"

Route13_Gym_Lobby_Text_RookReward::
	.string "I want you to have this.$"

Route13_Gym_Lobby_Text_RookPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

Route13_Gym_Lobby_Text_SwiftIntro::
	.string "I train FLYING POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

Route13_Gym_Lobby_Text_SwiftDefeat::
	.string "Not bad at all!$"

Route13_Gym_Lobby_Text_SwiftReward::
	.string "Here, you'll put it to good use.$"

Route13_Gym_Lobby_Text_SwiftPostBattle::
	.string "Your FLYING POKéMON look ready.\n"
	.string "Go show the LEADER!$"

Route13_Gym_Lobby_Text_TalonIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

Route13_Gym_Lobby_Text_TalonDefeat::
	.string "Ugh, outclassed!$"

Route13_Gym_Lobby_Text_TalonReward::
	.string "You earned this. Take it!$"

Route13_Gym_Lobby_Text_TalonPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

Route13_Gym_Lobby_Text_WrenIntro::
	.string "My FLYING POKéMON are itching\n"
	.string "for a battle!$"

Route13_Gym_Lobby_Text_WrenDefeat::
	.string "You're the real deal!$"

Route13_Gym_Lobby_Text_WrenReward::
	.string "Here, a prize for the winner!$"

Route13_Gym_Lobby_Text_WrenPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

Route13_Gym_Lobby_Text_FalconIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

Route13_Gym_Lobby_Text_FalconDefeat::
	.string "Wow, you're tough!$"

Route13_Gym_Lobby_Text_FalconReward::
	.string "A deal's a deal. This is yours!$"

Route13_Gym_Lobby_Text_FalconPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

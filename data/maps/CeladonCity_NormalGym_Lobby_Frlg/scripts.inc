CeladonCity_NormalGym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CeladonCity_NormalGym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
CeladonCity_NormalGym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_NORMAL
	call EventScript_GymLobbySetGate
	end

@ Sells Normal-type TMs with power under 90 (and status moves)
CeladonCity_NormalGym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_NormalGym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_NormalGym_Lobby_TMs::
	.2byte ITEM_TM_ROAR
	.2byte ITEM_TM_HIDDEN_POWER
	.2byte ITEM_TM_PROTECT
	.2byte ITEM_TM_SAFEGUARD
	.2byte ITEM_TM_FRUSTRATION
	.2byte ITEM_TM_RETURN
	.2byte ITEM_TM_DOUBLE_TEAM
	.2byte ITEM_TM_FACADE
	.2byte ITEM_TM_SECRET_POWER
	.2byte ITEM_TM_ATTRACT
	.2byte ITEM_TM_BATON_PASS
	.2byte ITEM_TM_BODY_SLAM
	.2byte ITEM_TM_ENCORE
	.2byte ITEM_TM_ENDEAVOR
	.2byte ITEM_TM_ENDURE
	.2byte ITEM_TM_FALSE_SWIPE
	.2byte ITEM_TM_HELPING_HAND
	.2byte ITEM_TM_MEGA_PUNCH
	.2byte ITEM_TM_METRONOME
	.2byte ITEM_TM_PAIN_SPLIT
	.2byte ITEM_TM_PSYCH_UP
	.2byte ITEM_TM_SCARY_FACE
	.2byte ITEM_TM_SLEEP_TALK
	.2byte ITEM_TM_SUBSTITUTE
	.2byte ITEM_TM_SUPER_FANG
	.2byte ITEM_TM_SWIFT
	.2byte ITEM_TM_SWORDS_DANCE
	.2byte ITEM_TM_TERA_BLAST
	.2byte ITEM_TM_WEATHER_BALL
	.2byte ITEM_NONE
	release
	end

@ Sells Normal-type TMs with power 90+ once you have FLAG_BADGE10_GET
CeladonCity_NormalGym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE10_GET, CeladonCity_NormalGym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_NormalGym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

CeladonCity_NormalGym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
CeladonCity_NormalGym_Lobby_TMsHigh::
	.2byte ITEM_TM_HYPER_BEAM
	.2byte ITEM_TM_DOUBLE_EDGE
	.2byte ITEM_TM_GIGA_IMPACT
	.2byte ITEM_TM_HYPER_VOICE
	.2byte ITEM_TM_TAKE_DOWN
	.2byte ITEM_TM_UPROAR
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
CeladonCity_NormalGym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_NORMAL
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: RAZOR_FANG. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_NormalGym_Lobby_EventScript_Alfred::
	trainerbattle_single TRAINER_GENTLEMAN_ALFRED, CeladonCity_NormalGym_Lobby_Text_AlfredIntro, CeladonCity_NormalGym_Lobby_Text_AlfredDefeat, CeladonCity_NormalGym_Lobby_EventScript_AlfredReward
	trainerbattle_single TRAINER_GENTLEMAN_ALFRED, CeladonCity_NormalGym_Lobby_Text_AlfredIntro, CeladonCity_NormalGym_Lobby_Text_AlfredDefeat
	msgbox CeladonCity_NormalGym_Lobby_Text_AlfredPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_Lobby_EventScript_AlfredReward::
	msgbox CeladonCity_NormalGym_Lobby_Text_AlfredReward
	giveitem ITEM_RAZOR_FANG
	release
	end

@ First win: RAZOR_CLAW. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_NormalGym_Lobby_EventScript_Barnaby::
	trainerbattle_single TRAINER_GENTLEMAN_BARNABY, CeladonCity_NormalGym_Lobby_Text_BarnabyIntro, CeladonCity_NormalGym_Lobby_Text_BarnabyDefeat, CeladonCity_NormalGym_Lobby_EventScript_BarnabyReward
	trainerbattle_single TRAINER_GENTLEMAN_BARNABY, CeladonCity_NormalGym_Lobby_Text_BarnabyIntro, CeladonCity_NormalGym_Lobby_Text_BarnabyDefeat
	msgbox CeladonCity_NormalGym_Lobby_Text_BarnabyPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_Lobby_EventScript_BarnabyReward::
	msgbox CeladonCity_NormalGym_Lobby_Text_BarnabyReward
	giveitem ITEM_RAZOR_CLAW
	release
	end

@ First win: SCOPE_LENS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_NormalGym_Lobby_EventScript_Cedric::
	trainerbattle_single TRAINER_GENTLEMAN_CEDRIC, CeladonCity_NormalGym_Lobby_Text_CedricIntro, CeladonCity_NormalGym_Lobby_Text_CedricDefeat, CeladonCity_NormalGym_Lobby_EventScript_CedricReward
	trainerbattle_single TRAINER_GENTLEMAN_CEDRIC, CeladonCity_NormalGym_Lobby_Text_CedricIntro, CeladonCity_NormalGym_Lobby_Text_CedricDefeat
	msgbox CeladonCity_NormalGym_Lobby_Text_CedricPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_Lobby_EventScript_CedricReward::
	msgbox CeladonCity_NormalGym_Lobby_Text_CedricReward
	giveitem ITEM_SCOPE_LENS
	release
	end

@ First win: FOCUS_BAND. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_NormalGym_Lobby_EventScript_Desmond::
	trainerbattle_single TRAINER_GENTLEMAN_DESMOND, CeladonCity_NormalGym_Lobby_Text_DesmondIntro, CeladonCity_NormalGym_Lobby_Text_DesmondDefeat, CeladonCity_NormalGym_Lobby_EventScript_DesmondReward
	trainerbattle_single TRAINER_GENTLEMAN_DESMOND, CeladonCity_NormalGym_Lobby_Text_DesmondIntro, CeladonCity_NormalGym_Lobby_Text_DesmondDefeat
	msgbox CeladonCity_NormalGym_Lobby_Text_DesmondPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_Lobby_EventScript_DesmondReward::
	msgbox CeladonCity_NormalGym_Lobby_Text_DesmondReward
	giveitem ITEM_FOCUS_BAND
	release
	end

@ First win: SHELL_BELL. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_NormalGym_Lobby_EventScript_Edmund::
	trainerbattle_single TRAINER_GENTLEMAN_EDMUND, CeladonCity_NormalGym_Lobby_Text_EdmundIntro, CeladonCity_NormalGym_Lobby_Text_EdmundDefeat, CeladonCity_NormalGym_Lobby_EventScript_EdmundReward
	trainerbattle_single TRAINER_GENTLEMAN_EDMUND, CeladonCity_NormalGym_Lobby_Text_EdmundIntro, CeladonCity_NormalGym_Lobby_Text_EdmundDefeat
	msgbox CeladonCity_NormalGym_Lobby_Text_EdmundPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_Lobby_EventScript_EdmundReward::
	msgbox CeladonCity_NormalGym_Lobby_Text_EdmundReward
	giveitem ITEM_SHELL_BELL
	release
	end

CeladonCity_NormalGym_Lobby_Text_AlfredIntro::
	.string "Only NORMAL-type teams get past\n"
	.string "this lobby. Show me yours!$"

CeladonCity_NormalGym_Lobby_Text_AlfredDefeat::
	.string "That was a great battle!$"

CeladonCity_NormalGym_Lobby_Text_AlfredReward::
	.string "I want you to have this.$"

CeladonCity_NormalGym_Lobby_Text_AlfredPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

CeladonCity_NormalGym_Lobby_Text_BarnabyIntro::
	.string "I train NORMAL POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

CeladonCity_NormalGym_Lobby_Text_BarnabyDefeat::
	.string "Not bad at all!$"

CeladonCity_NormalGym_Lobby_Text_BarnabyReward::
	.string "Here, you'll put it to good use.$"

CeladonCity_NormalGym_Lobby_Text_BarnabyPostBattle::
	.string "Your NORMAL POKéMON look ready.\n"
	.string "Go show the LEADER!$"

CeladonCity_NormalGym_Lobby_Text_CedricIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

CeladonCity_NormalGym_Lobby_Text_CedricDefeat::
	.string "Ugh, outclassed!$"

CeladonCity_NormalGym_Lobby_Text_CedricReward::
	.string "You earned this. Take it!$"

CeladonCity_NormalGym_Lobby_Text_CedricPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

CeladonCity_NormalGym_Lobby_Text_DesmondIntro::
	.string "My NORMAL POKéMON are itching\n"
	.string "for a battle!$"

CeladonCity_NormalGym_Lobby_Text_DesmondDefeat::
	.string "You're the real deal!$"

CeladonCity_NormalGym_Lobby_Text_DesmondReward::
	.string "Here, a prize for the winner!$"

CeladonCity_NormalGym_Lobby_Text_DesmondPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

CeladonCity_NormalGym_Lobby_Text_EdmundIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

CeladonCity_NormalGym_Lobby_Text_EdmundDefeat::
	.string "Wow, you're tough!$"

CeladonCity_NormalGym_Lobby_Text_EdmundReward::
	.string "A deal's a deal. This is yours!$"

CeladonCity_NormalGym_Lobby_Text_EdmundPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

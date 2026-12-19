MtMoon_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MtMoon_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
MtMoon_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_FAIRY
	call EventScript_GymLobbySetGate
	end

@ Sells Fairy-type TMs with power under 90 (and status moves)
MtMoon_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MtMoon_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
MtMoon_Gym_Lobby_TMs::
	.2byte ITEM_TM_ALLURING_VOICE
	.2byte ITEM_TM_CHARM
	.2byte ITEM_TM_DAZZLING_GLEAM
	.2byte ITEM_TM_DISARMING_VOICE
	.2byte ITEM_TM_DRAINING_KISS
	.2byte ITEM_TM_MISTY_TERRAIN
	.2byte ITEM_NONE
	release
	end

@ Sells Fairy-type TMs with power 90+ once you have FLAG_BADGE18_GET
MtMoon_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE18_GET, MtMoon_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart MtMoon_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

MtMoon_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
MtMoon_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_MISTY_EXPLOSION
	.2byte ITEM_TM_PLAY_ROUGH
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
MtMoon_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_FAIRY
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: RING_TARGET. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
MtMoon_Gym_Lobby_EventScript_April::
	trainerbattle_single TRAINER_PICNICKER_APRIL, MtMoon_Gym_Lobby_Text_AprilIntro, MtMoon_Gym_Lobby_Text_AprilDefeat, MtMoon_Gym_Lobby_EventScript_AprilReward
	trainerbattle_single TRAINER_PICNICKER_APRIL, MtMoon_Gym_Lobby_Text_AprilIntro, MtMoon_Gym_Lobby_Text_AprilDefeat
	msgbox MtMoon_Gym_Lobby_Text_AprilPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_Lobby_EventScript_AprilReward::
	msgbox MtMoon_Gym_Lobby_Text_AprilReward
	giveitem ITEM_RING_TARGET
	release
	end

@ First win: STICKY_BARB. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
MtMoon_Gym_Lobby_EventScript_Blossom::
	trainerbattle_single TRAINER_PICNICKER_BLOSSOM, MtMoon_Gym_Lobby_Text_BlossomIntro, MtMoon_Gym_Lobby_Text_BlossomDefeat, MtMoon_Gym_Lobby_EventScript_BlossomReward
	trainerbattle_single TRAINER_PICNICKER_BLOSSOM, MtMoon_Gym_Lobby_Text_BlossomIntro, MtMoon_Gym_Lobby_Text_BlossomDefeat
	msgbox MtMoon_Gym_Lobby_Text_BlossomPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_Lobby_EventScript_BlossomReward::
	msgbox MtMoon_Gym_Lobby_Text_BlossomReward
	giveitem ITEM_STICKY_BARB
	release
	end

@ First win: BERSERK_GENE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
MtMoon_Gym_Lobby_EventScript_Coral::
	trainerbattle_single TRAINER_PICNICKER_CORAL, MtMoon_Gym_Lobby_Text_CoralIntro, MtMoon_Gym_Lobby_Text_CoralDefeat, MtMoon_Gym_Lobby_EventScript_CoralReward
	trainerbattle_single TRAINER_PICNICKER_CORAL, MtMoon_Gym_Lobby_Text_CoralIntro, MtMoon_Gym_Lobby_Text_CoralDefeat
	msgbox MtMoon_Gym_Lobby_Text_CoralPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_Lobby_EventScript_CoralReward::
	msgbox MtMoon_Gym_Lobby_Text_CoralReward
	giveitem ITEM_BERSERK_GENE
	release
	end

@ First win: DESTINY_KNOT. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
MtMoon_Gym_Lobby_EventScript_Daisy::
	trainerbattle_single TRAINER_PICNICKER_DAISY, MtMoon_Gym_Lobby_Text_DaisyIntro, MtMoon_Gym_Lobby_Text_DaisyDefeat, MtMoon_Gym_Lobby_EventScript_DaisyReward
	trainerbattle_single TRAINER_PICNICKER_DAISY, MtMoon_Gym_Lobby_Text_DaisyIntro, MtMoon_Gym_Lobby_Text_DaisyDefeat
	msgbox MtMoon_Gym_Lobby_Text_DaisyPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_Lobby_EventScript_DaisyReward::
	msgbox MtMoon_Gym_Lobby_Text_DaisyReward
	giveitem ITEM_DESTINY_KNOT
	release
	end

@ First win: FLOAT_STONE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
MtMoon_Gym_Lobby_EventScript_Elodie::
	trainerbattle_single TRAINER_PICNICKER_ELODIE, MtMoon_Gym_Lobby_Text_ElodieIntro, MtMoon_Gym_Lobby_Text_ElodieDefeat, MtMoon_Gym_Lobby_EventScript_ElodieReward
	trainerbattle_single TRAINER_PICNICKER_ELODIE, MtMoon_Gym_Lobby_Text_ElodieIntro, MtMoon_Gym_Lobby_Text_ElodieDefeat
	msgbox MtMoon_Gym_Lobby_Text_ElodiePostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_Lobby_EventScript_ElodieReward::
	msgbox MtMoon_Gym_Lobby_Text_ElodieReward
	giveitem ITEM_FLOAT_STONE
	release
	end

MtMoon_Gym_Lobby_Text_AprilIntro::
	.string "Only FAIRY-type teams get past\n"
	.string "this lobby. Show me yours!$"

MtMoon_Gym_Lobby_Text_AprilDefeat::
	.string "That was a great battle!$"

MtMoon_Gym_Lobby_Text_AprilReward::
	.string "I want you to have this.$"

MtMoon_Gym_Lobby_Text_AprilPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

MtMoon_Gym_Lobby_Text_BlossomIntro::
	.string "I train FAIRY POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

MtMoon_Gym_Lobby_Text_BlossomDefeat::
	.string "Not bad at all!$"

MtMoon_Gym_Lobby_Text_BlossomReward::
	.string "Here, you'll put it to good use.$"

MtMoon_Gym_Lobby_Text_BlossomPostBattle::
	.string "Your FAIRY POKéMON look ready.\n"
	.string "Go show the LEADER!$"

MtMoon_Gym_Lobby_Text_CoralIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

MtMoon_Gym_Lobby_Text_CoralDefeat::
	.string "Ugh, outclassed!$"

MtMoon_Gym_Lobby_Text_CoralReward::
	.string "You earned this. Take it!$"

MtMoon_Gym_Lobby_Text_CoralPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

MtMoon_Gym_Lobby_Text_DaisyIntro::
	.string "My FAIRY POKéMON are itching\n"
	.string "for a battle!$"

MtMoon_Gym_Lobby_Text_DaisyDefeat::
	.string "You're the real deal!$"

MtMoon_Gym_Lobby_Text_DaisyReward::
	.string "Here, a prize for the winner!$"

MtMoon_Gym_Lobby_Text_DaisyPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

MtMoon_Gym_Lobby_Text_ElodieIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

MtMoon_Gym_Lobby_Text_ElodieDefeat::
	.string "Wow, you're tough!$"

MtMoon_Gym_Lobby_Text_ElodieReward::
	.string "A deal's a deal. This is yours!$"

MtMoon_Gym_Lobby_Text_ElodiePostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

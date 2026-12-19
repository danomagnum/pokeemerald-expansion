SafariZone_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SafariZone_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
SafariZone_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_DRAGON
	call EventScript_GymLobbySetGate
	end

@ Sells Dragon-type TMs with power under 90 (and status moves)
SafariZone_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZone_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
SafariZone_Gym_Lobby_TMs::
	.2byte ITEM_TM_DRAGON_CLAW
	.2byte ITEM_TM_BREAKING_SWIPE
	.2byte ITEM_TM_DRAGON_CHEER
	.2byte ITEM_TM_DRAGON_DANCE
	.2byte ITEM_TM_DRAGON_PULSE
	.2byte ITEM_TM_DRAGON_TAIL
	.2byte ITEM_TM_SCALE_SHOT
	.2byte ITEM_NONE
	release
	end

@ Sells Dragon-type TMs with power 90+ once you have FLAG_BADGE16_GET
SafariZone_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE16_GET, SafariZone_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZone_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

SafariZone_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
SafariZone_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_DRACO_METEOR
	.2byte ITEM_TM_OUTRAGE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
SafariZone_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_DRAGON
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: ABILITY_SHIELD. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SafariZone_Gym_Lobby_EventScript_Drakon::
	trainerbattle_single TRAINER_COOLTRAINER_DRAKON, SafariZone_Gym_Lobby_Text_DrakonIntro, SafariZone_Gym_Lobby_Text_DrakonDefeat, SafariZone_Gym_Lobby_EventScript_DrakonReward
	trainerbattle_single TRAINER_COOLTRAINER_DRAKON, SafariZone_Gym_Lobby_Text_DrakonIntro, SafariZone_Gym_Lobby_Text_DrakonDefeat
	msgbox SafariZone_Gym_Lobby_Text_DrakonPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_Lobby_EventScript_DrakonReward::
	msgbox SafariZone_Gym_Lobby_Text_DrakonReward
	giveitem ITEM_ABILITY_SHIELD
	release
	end

@ First win: PUNCHING_GLOVE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SafariZone_Gym_Lobby_EventScript_Harlan::
	trainerbattle_single TRAINER_COOLTRAINER_HARLAN, SafariZone_Gym_Lobby_Text_HarlanIntro, SafariZone_Gym_Lobby_Text_HarlanDefeat, SafariZone_Gym_Lobby_EventScript_HarlanReward
	trainerbattle_single TRAINER_COOLTRAINER_HARLAN, SafariZone_Gym_Lobby_Text_HarlanIntro, SafariZone_Gym_Lobby_Text_HarlanDefeat
	msgbox SafariZone_Gym_Lobby_Text_HarlanPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_Lobby_EventScript_HarlanReward::
	msgbox SafariZone_Gym_Lobby_Text_HarlanReward
	giveitem ITEM_PUNCHING_GLOVE
	release
	end

@ First win: THROAT_SPRAY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SafariZone_Gym_Lobby_EventScript_Kirby::
	trainerbattle_single TRAINER_COOLTRAINER_KIRBY, SafariZone_Gym_Lobby_Text_KirbyIntro, SafariZone_Gym_Lobby_Text_KirbyDefeat, SafariZone_Gym_Lobby_EventScript_KirbyReward
	trainerbattle_single TRAINER_COOLTRAINER_KIRBY, SafariZone_Gym_Lobby_Text_KirbyIntro, SafariZone_Gym_Lobby_Text_KirbyDefeat
	msgbox SafariZone_Gym_Lobby_Text_KirbyPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_Lobby_EventScript_KirbyReward::
	msgbox SafariZone_Gym_Lobby_Text_KirbyReward
	giveitem ITEM_THROAT_SPRAY
	release
	end

@ First win: BLUNDER_POLICY. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SafariZone_Gym_Lobby_EventScript_Ryder::
	trainerbattle_single TRAINER_COOLTRAINER_RYDER, SafariZone_Gym_Lobby_Text_RyderIntro, SafariZone_Gym_Lobby_Text_RyderDefeat, SafariZone_Gym_Lobby_EventScript_RyderReward
	trainerbattle_single TRAINER_COOLTRAINER_RYDER, SafariZone_Gym_Lobby_Text_RyderIntro, SafariZone_Gym_Lobby_Text_RyderDefeat
	msgbox SafariZone_Gym_Lobby_Text_RyderPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_Lobby_EventScript_RyderReward::
	msgbox SafariZone_Gym_Lobby_Text_RyderReward
	giveitem ITEM_BLUNDER_POLICY
	release
	end

@ First win: EJECT_PACK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
SafariZone_Gym_Lobby_EventScript_Wyatt::
	trainerbattle_single TRAINER_COOLTRAINER_WYATT, SafariZone_Gym_Lobby_Text_WyattIntro, SafariZone_Gym_Lobby_Text_WyattDefeat, SafariZone_Gym_Lobby_EventScript_WyattReward
	trainerbattle_single TRAINER_COOLTRAINER_WYATT, SafariZone_Gym_Lobby_Text_WyattIntro, SafariZone_Gym_Lobby_Text_WyattDefeat
	msgbox SafariZone_Gym_Lobby_Text_WyattPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_Lobby_EventScript_WyattReward::
	msgbox SafariZone_Gym_Lobby_Text_WyattReward
	giveitem ITEM_EJECT_PACK
	release
	end

SafariZone_Gym_Lobby_Text_DrakonIntro::
	.string "Only DRAGON-type teams get past\n"
	.string "this lobby. Show me yours!$"

SafariZone_Gym_Lobby_Text_DrakonDefeat::
	.string "That was a great battle!$"

SafariZone_Gym_Lobby_Text_DrakonReward::
	.string "I want you to have this.$"

SafariZone_Gym_Lobby_Text_DrakonPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

SafariZone_Gym_Lobby_Text_HarlanIntro::
	.string "I train DRAGON POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

SafariZone_Gym_Lobby_Text_HarlanDefeat::
	.string "Not bad at all!$"

SafariZone_Gym_Lobby_Text_HarlanReward::
	.string "Here, you'll put it to good use.$"

SafariZone_Gym_Lobby_Text_HarlanPostBattle::
	.string "Your DRAGON POKéMON look ready.\n"
	.string "Go show the LEADER!$"

SafariZone_Gym_Lobby_Text_KirbyIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

SafariZone_Gym_Lobby_Text_KirbyDefeat::
	.string "Ugh, outclassed!$"

SafariZone_Gym_Lobby_Text_KirbyReward::
	.string "You earned this. Take it!$"

SafariZone_Gym_Lobby_Text_KirbyPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

SafariZone_Gym_Lobby_Text_RyderIntro::
	.string "My DRAGON POKéMON are itching\n"
	.string "for a battle!$"

SafariZone_Gym_Lobby_Text_RyderDefeat::
	.string "You're the real deal!$"

SafariZone_Gym_Lobby_Text_RyderReward::
	.string "Here, a prize for the winner!$"

SafariZone_Gym_Lobby_Text_RyderPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

SafariZone_Gym_Lobby_Text_WyattIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

SafariZone_Gym_Lobby_Text_WyattDefeat::
	.string "Wow, you're tough!$"

SafariZone_Gym_Lobby_Text_WyattReward::
	.string "A deal's a deal. This is yours!$"

SafariZone_Gym_Lobby_Text_WyattPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

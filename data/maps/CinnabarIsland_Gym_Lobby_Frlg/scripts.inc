CinnabarIsland_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CinnabarIsland_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
CinnabarIsland_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_FIRE
	call EventScript_GymLobbySetGate
	end

@ Sells Fire-type TMs with power under 90 (and status moves)
CinnabarIsland_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CinnabarIsland_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CinnabarIsland_Gym_Lobby_TMs::
	.2byte ITEM_TM_SUNNY_DAY
	.2byte ITEM_TM_BURNING_JEALOUSY
	.2byte ITEM_TM_FIRE_FANG
	.2byte ITEM_TM_FIRE_PLEDGE
	.2byte ITEM_TM_FIRE_PUNCH
	.2byte ITEM_TM_FIRE_SPIN
	.2byte ITEM_TM_FLAME_CHARGE
	.2byte ITEM_TM_HEAT_CRASH
	.2byte ITEM_TM_TEMPER_FLARE
	.2byte ITEM_TM_WILL_O_WISP
	.2byte ITEM_NONE
	release
	end

@ Sells Fire-type TMs with power 90+ once you have FLAG_BADGE07_GET
CinnabarIsland_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE07_GET, CinnabarIsland_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart CinnabarIsland_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

CinnabarIsland_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
CinnabarIsland_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_FLAMETHROWER
	.2byte ITEM_TM_FIRE_BLAST
	.2byte ITEM_TM_OVERHEAT
	.2byte ITEM_TM_BLAST_BURN
	.2byte ITEM_TM_FLARE_BLITZ
	.2byte ITEM_TM_HEAT_WAVE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
CinnabarIsland_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_FIRE
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: BLACK_SLUDGE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Ashton::
	trainerbattle_single TRAINER_BURGLAR_ASHTON, CinnabarIsland_Gym_Lobby_Text_AshtonIntro, CinnabarIsland_Gym_Lobby_Text_AshtonDefeat, CinnabarIsland_Gym_Lobby_EventScript_AshtonReward
	trainerbattle_single TRAINER_BURGLAR_ASHTON, CinnabarIsland_Gym_Lobby_Text_AshtonIntro, CinnabarIsland_Gym_Lobby_Text_AshtonDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_AshtonPostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_AshtonReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_AshtonReward
	giveitem ITEM_BLACK_SLUDGE
	release
	end

@ First win: ROCKY_HELMET. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Blaze::
	trainerbattle_single TRAINER_BURGLAR_BLAZE, CinnabarIsland_Gym_Lobby_Text_BlazeIntro, CinnabarIsland_Gym_Lobby_Text_BlazeDefeat, CinnabarIsland_Gym_Lobby_EventScript_BlazeReward
	trainerbattle_single TRAINER_BURGLAR_BLAZE, CinnabarIsland_Gym_Lobby_Text_BlazeIntro, CinnabarIsland_Gym_Lobby_Text_BlazeDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_BlazePostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_BlazeReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_BlazeReward
	giveitem ITEM_ROCKY_HELMET
	release
	end

@ First win: MUSCLE_BAND. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Cinder::
	trainerbattle_single TRAINER_BURGLAR_CINDER, CinnabarIsland_Gym_Lobby_Text_CinderIntro, CinnabarIsland_Gym_Lobby_Text_CinderDefeat, CinnabarIsland_Gym_Lobby_EventScript_CinderReward
	trainerbattle_single TRAINER_BURGLAR_CINDER, CinnabarIsland_Gym_Lobby_Text_CinderIntro, CinnabarIsland_Gym_Lobby_Text_CinderDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_CinderPostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_CinderReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_CinderReward
	giveitem ITEM_MUSCLE_BAND
	release
	end

@ First win: WISE_GLASSES. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Ember::
	trainerbattle_single TRAINER_BURGLAR_EMBER, CinnabarIsland_Gym_Lobby_Text_EmberIntro, CinnabarIsland_Gym_Lobby_Text_EmberDefeat, CinnabarIsland_Gym_Lobby_EventScript_EmberReward
	trainerbattle_single TRAINER_BURGLAR_EMBER, CinnabarIsland_Gym_Lobby_Text_EmberIntro, CinnabarIsland_Gym_Lobby_Text_EmberDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_EmberPostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_EmberReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_EmberReward
	giveitem ITEM_WISE_GLASSES
	release
	end

@ First win: LOADED_DICE. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Flint::
	trainerbattle_single TRAINER_BURGLAR_FLINT, CinnabarIsland_Gym_Lobby_Text_FlintIntro, CinnabarIsland_Gym_Lobby_Text_FlintDefeat, CinnabarIsland_Gym_Lobby_EventScript_FlintReward
	trainerbattle_single TRAINER_BURGLAR_FLINT, CinnabarIsland_Gym_Lobby_Text_FlintIntro, CinnabarIsland_Gym_Lobby_Text_FlintDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_FlintReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_FlintReward
	giveitem ITEM_LOADED_DICE
	release
	end

@ First win: EXPERT_BELT. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CinnabarIsland_Gym_Lobby_EventScript_Ignatius::
	trainerbattle_single TRAINER_BURGLAR_IGNATIUS, CinnabarIsland_Gym_Lobby_Text_IgnatiusIntro, CinnabarIsland_Gym_Lobby_Text_IgnatiusDefeat, CinnabarIsland_Gym_Lobby_EventScript_IgnatiusReward
	trainerbattle_single TRAINER_BURGLAR_IGNATIUS, CinnabarIsland_Gym_Lobby_Text_IgnatiusIntro, CinnabarIsland_Gym_Lobby_Text_IgnatiusDefeat
	msgbox CinnabarIsland_Gym_Lobby_Text_IgnatiusPostBattle, MSGBOX_AUTOCLOSE
	end

CinnabarIsland_Gym_Lobby_EventScript_IgnatiusReward::
	msgbox CinnabarIsland_Gym_Lobby_Text_IgnatiusReward
	giveitem ITEM_EXPERT_BELT
	release
	end

CinnabarIsland_Gym_Lobby_Text_AshtonIntro::
	.string "Only FIRE-type teams get past\n"
	.string "this lobby. Show me yours!$"

CinnabarIsland_Gym_Lobby_Text_AshtonDefeat::
	.string "That was a great battle!$"

CinnabarIsland_Gym_Lobby_Text_AshtonReward::
	.string "I want you to have this.$"

CinnabarIsland_Gym_Lobby_Text_AshtonPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

CinnabarIsland_Gym_Lobby_Text_BlazeIntro::
	.string "I train FIRE POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

CinnabarIsland_Gym_Lobby_Text_BlazeDefeat::
	.string "Not bad at all!$"

CinnabarIsland_Gym_Lobby_Text_BlazeReward::
	.string "Here, you'll put it to good use.$"

CinnabarIsland_Gym_Lobby_Text_BlazePostBattle::
	.string "Your FIRE POKéMON look ready.\n"
	.string "Go show the LEADER!$"

CinnabarIsland_Gym_Lobby_Text_CinderIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

CinnabarIsland_Gym_Lobby_Text_CinderDefeat::
	.string "Ugh, outclassed!$"

CinnabarIsland_Gym_Lobby_Text_CinderReward::
	.string "You earned this. Take it!$"

CinnabarIsland_Gym_Lobby_Text_CinderPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

CinnabarIsland_Gym_Lobby_Text_EmberIntro::
	.string "My FIRE POKéMON are itching\n"
	.string "for a battle!$"

CinnabarIsland_Gym_Lobby_Text_EmberDefeat::
	.string "You're the real deal!$"

CinnabarIsland_Gym_Lobby_Text_EmberReward::
	.string "Here, a prize for the winner!$"

CinnabarIsland_Gym_Lobby_Text_EmberPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

CinnabarIsland_Gym_Lobby_Text_FlintIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

CinnabarIsland_Gym_Lobby_Text_FlintDefeat::
	.string "Wow, you're tough!$"

CinnabarIsland_Gym_Lobby_Text_FlintReward::
	.string "A deal's a deal. This is yours!$"

CinnabarIsland_Gym_Lobby_Text_FlintPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

CinnabarIsland_Gym_Lobby_Text_IgnatiusIntro::
	.string "The LEADER is waiting inside.\n"
	.string "But first, a warm-up!$"

CinnabarIsland_Gym_Lobby_Text_IgnatiusDefeat::
	.string "I lost...$"

CinnabarIsland_Gym_Lobby_Text_IgnatiusReward::
	.string "Take this, it'll help you!$"

CinnabarIsland_Gym_Lobby_Text_IgnatiusPostBattle::
	.string "The real test is inside.\n"
	.string "Good luck!$"

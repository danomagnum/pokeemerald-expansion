CeladonCity_Gym_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CeladonCity_Gym_Lobby_OnLoad
	.byte 0

@ Gate to the gym (7,3) starts open or closed depending on the party
CeladonCity_Gym_Lobby_OnLoad::
	setvar VAR_0x8004, TYPE_GRASS
	call EventScript_GymLobbySetGate
	end

@ Sells Grass-type TMs with power under 90 (and status moves)
CeladonCity_Gym_Lobby_EventScript_TMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_Gym_Lobby_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_Gym_Lobby_TMs::
	.2byte ITEM_TM_BULLET_SEED
	.2byte ITEM_TM_GIGA_DRAIN
	.2byte ITEM_TM_GRASSY_GLIDE
	.2byte ITEM_TM_GRASSY_TERRAIN
	.2byte ITEM_TM_GRASS_KNOT
	.2byte ITEM_TM_GRASS_PLEDGE
	.2byte ITEM_TM_MAGICAL_LEAF
	.2byte ITEM_TM_SEED_BOMB
	.2byte ITEM_TM_TRAILBLAZE
	.2byte ITEM_NONE
	release
	end

@ Sells Grass-type TMs with power 90+ once you have FLAG_BADGE04_GET
CeladonCity_Gym_Lobby_EventScript_TMClerkHigh::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE04_GET, CeladonCity_Gym_Lobby_EventScript_TMClerkHighNoBadge
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_Gym_Lobby_TMsHigh
	msgbox gText_PleaseComeAgain
	release
	end

CeladonCity_Gym_Lobby_EventScript_TMClerkHighNoBadge::
	msgbox Text_GymLobbyTMClerkNeedBadge
	release
	end

	.align 2
CeladonCity_Gym_Lobby_TMsHigh::
	.2byte ITEM_TM_SOLAR_BEAM
	.2byte ITEM_TM_ENERGY_BALL
	.2byte ITEM_TM_FRENZY_PLANT
	.2byte ITEM_TM_LEAF_STORM
	.2byte ITEM_TM_PETAL_BLIZZARD
	.2byte ITEM_TM_SOLAR_BLADE
	.2byte ITEM_NONE
	release
	end

@ Trigger tile in front of the gate: re-checks the party (e.g. after using the PC)
CeladonCity_Gym_Lobby_EventScript_TypeCheck::
	lockall
	setvar VAR_0x8004, TYPE_GRASS
	call EventScript_GymLobbySetGate
	special DrawWholeMapView
	call_if_eq VAR_RESULT, FALSE, EventScript_GymLobbyWrongTypes
	releaseall
	end

@ First win: ZOOM_LENS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_Gym_Lobby_EventScript_Aster::
	trainerbattle_single TRAINER_AROMA_LADY_ASTER, CeladonCity_Gym_Lobby_Text_AsterIntro, CeladonCity_Gym_Lobby_Text_AsterDefeat, CeladonCity_Gym_Lobby_EventScript_AsterReward
	trainerbattle_single TRAINER_AROMA_LADY_ASTER, CeladonCity_Gym_Lobby_Text_AsterIntro, CeladonCity_Gym_Lobby_Text_AsterDefeat
	msgbox CeladonCity_Gym_Lobby_Text_AsterPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_Lobby_EventScript_AsterReward::
	msgbox CeladonCity_Gym_Lobby_Text_AsterReward
	giveitem ITEM_ZOOM_LENS
	release
	end

@ First win: WIDE_LENS. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_Gym_Lobby_EventScript_Briar::
	trainerbattle_single TRAINER_AROMA_LADY_BRIAR, CeladonCity_Gym_Lobby_Text_BriarIntro, CeladonCity_Gym_Lobby_Text_BriarDefeat, CeladonCity_Gym_Lobby_EventScript_BriarReward
	trainerbattle_single TRAINER_AROMA_LADY_BRIAR, CeladonCity_Gym_Lobby_Text_BriarIntro, CeladonCity_Gym_Lobby_Text_BriarDefeat
	msgbox CeladonCity_Gym_Lobby_Text_BriarPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_Lobby_EventScript_BriarReward::
	msgbox CeladonCity_Gym_Lobby_Text_BriarReward
	giveitem ITEM_WIDE_LENS
	release
	end

@ First win: METRONOME. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_Gym_Lobby_EventScript_Camellia::
	trainerbattle_single TRAINER_AROMA_LADY_CAMELLIA, CeladonCity_Gym_Lobby_Text_CamelliaIntro, CeladonCity_Gym_Lobby_Text_CamelliaDefeat, CeladonCity_Gym_Lobby_EventScript_CamelliaReward
	trainerbattle_single TRAINER_AROMA_LADY_CAMELLIA, CeladonCity_Gym_Lobby_Text_CamelliaIntro, CeladonCity_Gym_Lobby_Text_CamelliaDefeat
	msgbox CeladonCity_Gym_Lobby_Text_CamelliaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_Lobby_EventScript_CamelliaReward::
	msgbox CeladonCity_Gym_Lobby_Text_CamelliaReward
	giveitem ITEM_METRONOME
	release
	end

@ First win: QUICK_CLAW. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_Gym_Lobby_EventScript_Dahlia::
	trainerbattle_single TRAINER_AROMA_LADY_DAHLIA, CeladonCity_Gym_Lobby_Text_DahliaIntro, CeladonCity_Gym_Lobby_Text_DahliaDefeat, CeladonCity_Gym_Lobby_EventScript_DahliaReward
	trainerbattle_single TRAINER_AROMA_LADY_DAHLIA, CeladonCity_Gym_Lobby_Text_DahliaIntro, CeladonCity_Gym_Lobby_Text_DahliaDefeat
	msgbox CeladonCity_Gym_Lobby_Text_DahliaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_Lobby_EventScript_DahliaReward::
	msgbox CeladonCity_Gym_Lobby_Text_DahliaReward
	giveitem ITEM_QUICK_CLAW
	release
	end

@ First win: KINGS_ROCK. Later talks battle again (OW_REPEAT_TRAINER_BATTLES).
CeladonCity_Gym_Lobby_EventScript_Fern::
	trainerbattle_single TRAINER_AROMA_LADY_FERN, CeladonCity_Gym_Lobby_Text_FernIntro, CeladonCity_Gym_Lobby_Text_FernDefeat, CeladonCity_Gym_Lobby_EventScript_FernReward
	trainerbattle_single TRAINER_AROMA_LADY_FERN, CeladonCity_Gym_Lobby_Text_FernIntro, CeladonCity_Gym_Lobby_Text_FernDefeat
	msgbox CeladonCity_Gym_Lobby_Text_FernPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_Lobby_EventScript_FernReward::
	msgbox CeladonCity_Gym_Lobby_Text_FernReward
	giveitem ITEM_KINGS_ROCK
	release
	end

CeladonCity_Gym_Lobby_Text_AsterIntro::
	.string "Only GRASS-type teams get past\n"
	.string "this lobby. Show me yours!$"

CeladonCity_Gym_Lobby_Text_AsterDefeat::
	.string "That was a great battle!$"

CeladonCity_Gym_Lobby_Text_AsterReward::
	.string "I want you to have this.$"

CeladonCity_Gym_Lobby_Text_AsterPostBattle::
	.string "Want a rematch? Talk to me\n"
	.string "anytime!$"

CeladonCity_Gym_Lobby_Text_BriarIntro::
	.string "I train GRASS POKéMON every day.\n"
	.string "Let's see if you can keep up!$"

CeladonCity_Gym_Lobby_Text_BriarDefeat::
	.string "Not bad at all!$"

CeladonCity_Gym_Lobby_Text_BriarReward::
	.string "Here, you'll put it to good use.$"

CeladonCity_Gym_Lobby_Text_BriarPostBattle::
	.string "Your GRASS POKéMON look ready.\n"
	.string "Go show the LEADER!$"

CeladonCity_Gym_Lobby_Text_CamelliaIntro::
	.string "You want the GYM? You'll have\n"
	.string "to get through me first!$"

CeladonCity_Gym_Lobby_Text_CamelliaDefeat::
	.string "Ugh, outclassed!$"

CeladonCity_Gym_Lobby_Text_CamelliaReward::
	.string "You earned this. Take it!$"

CeladonCity_Gym_Lobby_Text_CamelliaPostBattle::
	.string "I'll train harder and win\n"
	.string "next time!$"

CeladonCity_Gym_Lobby_Text_DahliaIntro::
	.string "My GRASS POKéMON are itching\n"
	.string "for a battle!$"

CeladonCity_Gym_Lobby_Text_DahliaDefeat::
	.string "You're the real deal!$"

CeladonCity_Gym_Lobby_Text_DahliaReward::
	.string "Here, a prize for the winner!$"

CeladonCity_Gym_Lobby_Text_DahliaPostBattle::
	.string "Every win makes your team\n"
	.string "stronger. Keep at it!$"

CeladonCity_Gym_Lobby_Text_FernIntro::
	.string "Beat me and I'll give you\n"
	.string "something nice. Deal?$"

CeladonCity_Gym_Lobby_Text_FernDefeat::
	.string "Wow, you're tough!$"

CeladonCity_Gym_Lobby_Text_FernReward::
	.string "A deal's a deal. This is yours!$"

CeladonCity_Gym_Lobby_Text_FernPostBattle::
	.string "Battle me again if you want\n"
	.string "more practice.$"

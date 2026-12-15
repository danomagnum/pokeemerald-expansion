ViridianForest_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ViridianForest_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
ViridianForest_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, ViridianForest_Gym_EventScript_TypeCheck
	.2byte 0

ViridianForest_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_BUG
	end

@ Bug gym: HUSKBADGE (FLAG_BADGE12_GET) and a SILVERPOWDER
ViridianForest_Gym_EventScript_Silas::
	trainerbattle_single TRAINER_LEADER_SILAS, ViridianForest_Gym_Text_SilasIntro, ViridianForest_Gym_Text_SilasDefeat, ViridianForest_Gym_EventScript_DefeatedSilas, NO_MUSIC
	goto_if_unset FLAG_GOT_SILVER_POWDER_FROM_SILAS, ViridianForest_Gym_EventScript_GiveSilverPowder
	msgbox ViridianForest_Gym_Text_SilasPostBattle
	release
	end

ViridianForest_Gym_EventScript_DefeatedSilas::
	setflag FLAG_DEFEATED_SILAS
	setflag FLAG_BADGE12_GET
	goto ViridianForest_Gym_EventScript_GiveSilverPowder
	end

ViridianForest_Gym_EventScript_GiveSilverPowder::
	msgbox ViridianForest_Gym_Text_SilasTakeThis
	checkitemspace ITEM_SILVER_POWDER
	goto_if_eq VAR_RESULT, FALSE, ViridianForest_Gym_EventScript_NoRoom
	giveitem_msg ViridianForest_Gym_Text_ReceivedSilverPowder, ITEM_SILVER_POWDER
	setflag FLAG_GOT_SILVER_POWDER_FROM_SILAS
	msgbox ViridianForest_Gym_Text_SilasExplainSilverPowder
	release
	end

ViridianForest_Gym_EventScript_NoRoom::
	msgbox ViridianForest_Gym_Text_MakeSpaceForThis
	release
	end

ViridianForest_Gym_EventScript_Casey::
	trainerbattle_single TRAINER_BUG_CATCHER_CASEY, ViridianForest_Gym_Text_CaseyIntro, ViridianForest_Gym_Text_CaseyDefeat
	msgbox ViridianForest_Gym_Text_CaseyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_Milo::
	trainerbattle_single TRAINER_BUG_CATCHER_MILO, ViridianForest_Gym_Text_MiloIntro, ViridianForest_Gym_Text_MiloDefeat
	msgbox ViridianForest_Gym_Text_MiloPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_Reed::
	trainerbattle_single TRAINER_BUG_CATCHER_REED, ViridianForest_Gym_Text_ReedIntro, ViridianForest_Gym_Text_ReedDefeat
	msgbox ViridianForest_Gym_Text_ReedPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_Tuck::
	trainerbattle_single TRAINER_BUG_CATCHER_TUCK, ViridianForest_Gym_Text_TuckIntro, ViridianForest_Gym_Text_TuckDefeat
	msgbox ViridianForest_Gym_Text_TuckPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_Olin::
	trainerbattle_single TRAINER_BUG_CATCHER_OLIN, ViridianForest_Gym_Text_OlinIntro, ViridianForest_Gym_Text_OlinDefeat
	msgbox ViridianForest_Gym_Text_OlinPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_Brody::
	trainerbattle_single TRAINER_BUG_CATCHER_BRODY, ViridianForest_Gym_Text_BrodyIntro, ViridianForest_Gym_Text_BrodyDefeat
	msgbox ViridianForest_Gym_Text_BrodyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SILAS, ViridianForest_Gym_EventScript_GymGuyPostVictory
	msgbox ViridianForest_Gym_Text_GymGuyAdvice
	release
	end

ViridianForest_Gym_EventScript_GymGuyPostVictory::
	msgbox ViridianForest_Gym_Text_GymGuyPostVictory
	release
	end

ViridianForest_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE12_GET, ViridianForest_Gym_EventScript_GymStatuePostVictory
	msgbox ViridianForest_Gym_Text_GymStatue
	releaseall
	end

ViridianForest_Gym_EventScript_GymStatuePostVictory::
	msgbox ViridianForest_Gym_Text_GymStatuePlayerWon
	releaseall
	end

ViridianForest_Gym_Text_SilasIntro::
	.string "SILAS: Welcome to my GYM, hidden\n"
	.string "deep in VIRIDIAN FOREST!\p"
	.string "Most TRAINERS only see bugs as\n"
	.string "early-route pests.\p"
	.string "I'll show you how fierce BUG-type\n"
	.string "POKéMON can really be!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

ViridianForest_Gym_Text_SilasDefeat::
	.string "You squashed my whole swarm!\p"
	.string "Here!\n"
	.string "Take the HUSKBADGE!$"

ViridianForest_Gym_Text_SilasPostBattle::
	.string "A bug sheds its husk to grow\n"
	.string "stronger.\p"
	.string "Your POKéMON will keep growing,\n"
	.string "too!$"

ViridianForest_Gym_Text_SilasTakeThis::
	.string "The HUSKBADGE shows you've beaten\n"
	.string "the swarm.\p"
	.string "Ah, and take this, too!$"

ViridianForest_Gym_Text_ReceivedSilverPowder::
	.string "{PLAYER} received a SILVERPOWDER\n"
	.string "from SILAS.$"

ViridianForest_Gym_Text_SilasExplainSilverPowder::
	.string "Have a POKéMON hold SILVERPOWDER\n"
	.string "to power up its BUG-type moves!$"

ViridianForest_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

ViridianForest_Gym_Text_CaseyIntro::
	.string "The forest is full of bugs, and\n"
	.string "so is this GYM!$"

ViridianForest_Gym_Text_CaseyDefeat::
	.string "Squashed!$"

ViridianForest_Gym_Text_CaseyPostBattle::
	.string "BEEDRILL's sting is no joke.\n"
	.string "Watch out for poison!$"

ViridianForest_Gym_Text_MiloIntro::
	.string "Spiders spin webs in the dark.\n"
	.string "You walked right into mine!$"

ViridianForest_Gym_Text_MiloDefeat::
	.string "Tangled up…$"

ViridianForest_Gym_Text_MiloPostBattle::
	.string "ARIADOS hunts at night.\n"
	.string "I should have waited.$"

ViridianForest_Gym_Text_ReedIntro::
	.string "Bugs are tiny, but they never\n"
	.string "give up!$"

ViridianForest_Gym_Text_ReedDefeat::
	.string "I gave up…$"

ViridianForest_Gym_Text_ReedPostBattle::
	.string "Even small POKéMON can win if\n"
	.string "they train hard!$"

ViridianForest_Gym_Text_TuckIntro::
	.string "Look at those wings!\n"
	.string "Aren't they beautiful?$"

ViridianForest_Gym_Text_TuckDefeat::
	.string "Beautiful loss…$"

ViridianForest_Gym_Text_TuckPostBattle::
	.string "Pretty wings hide strong attacks.\n"
	.string "Don't be fooled!$"

ViridianForest_Gym_Text_OlinIntro::
	.string "My bugs light up the forest at\n"
	.string "night. Want to see?$"

ViridianForest_Gym_Text_OlinDefeat::
	.string "My lights went out!$"

ViridianForest_Gym_Text_OlinPostBattle::
	.string "VOLBEAT and ILLUMISE work best\n"
	.string "as a pair.$"

ViridianForest_Gym_Text_BrodyIntro::
	.string "You'll have to get past my\n"
	.string "fastest bug to reach SILAS!$"

ViridianForest_Gym_Text_BrodyDefeat::
	.string "Too fast for me!$"

ViridianForest_Gym_Text_BrodyPostBattle::
	.string "NINJASK is quick, but SILAS's\n"
	.string "SCYTHER is even quicker!$"

ViridianForest_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "SILAS uses BUG-type POKéMON.\p"
	.string "FIRE, FLYING and ROCK moves will\n"
	.string "send them scurrying!$"

ViridianForest_Gym_Text_GymGuyPostVictory::
	.string "You beat SILAS?\n"
	.string "That swarm didn't stand a chance!$"

ViridianForest_Gym_Text_GymStatue::
	.string "VIRIDIAN FOREST POKéMON GYM\n"
	.string "LEADER: SILAS\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

ViridianForest_Gym_Text_GymStatuePlayerWon::
	.string "VIRIDIAN FOREST POKéMON GYM\n"
	.string "LEADER: SILAS\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

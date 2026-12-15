VermilionCity_SteelGym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VermilionCity_SteelGym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
VermilionCity_SteelGym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, VermilionCity_SteelGym_EventScript_TypeCheck
	.2byte 0

VermilionCity_SteelGym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_STEEL
	end

@ Steel gym: ANVILBADGE (FLAG_BADGE14_GET) and TM23
VermilionCity_SteelGym_EventScript_Brandt::
	trainerbattle_single TRAINER_LEADER_BRANDT, VermilionCity_SteelGym_Text_BrandtIntro, VermilionCity_SteelGym_Text_BrandtDefeat, VermilionCity_SteelGym_EventScript_DefeatedBrandt, NO_MUSIC
	goto_if_unset FLAG_GOT_TM23_FROM_BRANDT, VermilionCity_SteelGym_EventScript_GiveReward
	msgbox VermilionCity_SteelGym_Text_BrandtPostBattle
	release
	end

VermilionCity_SteelGym_EventScript_DefeatedBrandt::
	setflag FLAG_DEFEATED_BRANDT
	setflag FLAG_BADGE14_GET
	goto VermilionCity_SteelGym_EventScript_GiveReward
	end

VermilionCity_SteelGym_EventScript_GiveReward::
	msgbox VermilionCity_SteelGym_Text_BrandtTakeThis
	checkitemspace ITEM_TM23
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_SteelGym_EventScript_NoRoom
	giveitem_msg VermilionCity_SteelGym_Text_ReceivedReward, ITEM_TM23
	setflag FLAG_GOT_TM23_FROM_BRANDT
	msgbox VermilionCity_SteelGym_Text_BrandtExplainReward
	release
	end

VermilionCity_SteelGym_EventScript_NoRoom::
	msgbox VermilionCity_SteelGym_Text_MakeSpaceForThis
	release
	end

VermilionCity_SteelGym_EventScript_Rivett::
	trainerbattle_single TRAINER_ENGINEER_RIVETT, VermilionCity_SteelGym_Text_RivettIntro, VermilionCity_SteelGym_Text_RivettDefeat
	msgbox VermilionCity_SteelGym_Text_RivettPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_Forge::
	trainerbattle_single TRAINER_ENGINEER_FORGE, VermilionCity_SteelGym_Text_ForgeIntro, VermilionCity_SteelGym_Text_ForgeDefeat
	msgbox VermilionCity_SteelGym_Text_ForgePostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_Bolton::
	trainerbattle_single TRAINER_ENGINEER_BOLTON, VermilionCity_SteelGym_Text_BoltonIntro, VermilionCity_SteelGym_Text_BoltonDefeat
	msgbox VermilionCity_SteelGym_Text_BoltonPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_Girder::
	trainerbattle_single TRAINER_ENGINEER_GIRDER, VermilionCity_SteelGym_Text_GirderIntro, VermilionCity_SteelGym_Text_GirderDefeat
	msgbox VermilionCity_SteelGym_Text_GirderPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_Weldon::
	trainerbattle_single TRAINER_ENGINEER_WELDON, VermilionCity_SteelGym_Text_WeldonIntro, VermilionCity_SteelGym_Text_WeldonDefeat
	msgbox VermilionCity_SteelGym_Text_WeldonPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_Alloy::
	trainerbattle_single TRAINER_ENGINEER_ALLOY, VermilionCity_SteelGym_Text_AlloyIntro, VermilionCity_SteelGym_Text_AlloyDefeat
	msgbox VermilionCity_SteelGym_Text_AlloyPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_SteelGym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BRANDT, VermilionCity_SteelGym_EventScript_GymGuyPostVictory
	msgbox VermilionCity_SteelGym_Text_GymGuyAdvice
	release
	end

VermilionCity_SteelGym_EventScript_GymGuyPostVictory::
	msgbox VermilionCity_SteelGym_Text_GymGuyPostVictory
	release
	end

VermilionCity_SteelGym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE14_GET, VermilionCity_SteelGym_EventScript_GymStatuePostVictory
	msgbox VermilionCity_SteelGym_Text_GymStatue
	releaseall
	end

VermilionCity_SteelGym_EventScript_GymStatuePostVictory::
	msgbox VermilionCity_SteelGym_Text_GymStatuePlayerWon
	releaseall
	end

VermilionCity_SteelGym_Text_BrandtIntro::
	.string "BRANDT: Welcome to the new GYM\n"
	.string "of VERMILION CITY!\p"
	.string "LT. SURGE moved out, and I\n"
	.string "moved in.\p"
	.string "Let me show you the unbending\n"
	.string "strength of STEEL-type POKéMON!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

VermilionCity_SteelGym_Text_BrandtDefeat::
	.string "Remarkable!\n"
	.string "You've dented my steel!\p"
	.string "Here!\n"
	.string "Take the ANVILBADGE!$"

VermilionCity_SteelGym_Text_BrandtPostBattle::
	.string "Steel is forged in fire and\n"
	.string "hammered into shape.\p"
	.string "TRAINERS are no different.\n"
	.string "Keep forging ahead!$"

VermilionCity_SteelGym_Text_BrandtTakeThis::
	.string "The ANVILBADGE proves you can\n"
	.string "break through any defense.\p"
	.string "Ah, and take this, too!$"

VermilionCity_SteelGym_Text_ReceivedReward::
	.string "{PLAYER} received TM23\n"
	.string "from BRANDT.$"

VermilionCity_SteelGym_Text_BrandtExplainReward::
	.string "TM23 is IRON TAIL!\p"
	.string "It strikes with a hard tail and\n"
	.string "may lower the foe's DEFENSE.$"

VermilionCity_SteelGym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

VermilionCity_SteelGym_Text_RivettIntro::
	.string "The harbor's full of scrap metal.\n"
	.string "My POKéMON love it!$"

VermilionCity_SteelGym_Text_RivettDefeat::
	.string "Short-circuited!$"

VermilionCity_SteelGym_Text_RivettPostBattle::
	.string "MAGNEMITE are drawn to the\n"
	.string "ships' engines.$"

VermilionCity_SteelGym_Text_ForgeIntro::
	.string "ARON eats iron for breakfast.\n"
	.string "Want to see?$"

VermilionCity_SteelGym_Text_ForgeDefeat::
	.string "Rusted…$"

VermilionCity_SteelGym_Text_ForgePostBattle::
	.string "LAIRON's armor gets tougher\n"
	.string "every time it battles.$"

VermilionCity_SteelGym_Text_BoltonIntro::
	.string "Don't let MAWILE's cute face\n"
	.string "fool you!$"

VermilionCity_SteelGym_Text_BoltonDefeat::
	.string "Chomped…$"

VermilionCity_SteelGym_Text_BoltonPostBattle::
	.string "MAWILE's jaws are made of steel.\n"
	.string "I keep my fingers away.$"

VermilionCity_SteelGym_Text_GirderIntro::
	.string "My METANG thinks with steel.\n"
	.string "Can you outthink it?$"

VermilionCity_SteelGym_Text_GirderDefeat::
	.string "Out-thought!$"

VermilionCity_SteelGym_Text_GirderPostBattle::
	.string "METANG flies by magnetism.\n"
	.string "It's a marvel of nature.$"

VermilionCity_SteelGym_Text_WeldonIntro::
	.string "Steel is strong, hard and\n"
	.string "unbending. Just like me!$"

VermilionCity_SteelGym_Text_WeldonDefeat::
	.string "I bent…$"

VermilionCity_SteelGym_Text_WeldonPostBattle::
	.string "SCIZOR's pincers can crush\n"
	.string "anything. Almost anything.$"

VermilionCity_SteelGym_Text_AlloyIntro::
	.string "BRANDT built this GYM with\n"
	.string "his own hands. Respect it!$"

VermilionCity_SteelGym_Text_AlloyDefeat::
	.string "Well built, but beaten…$"

VermilionCity_SteelGym_Text_AlloyPostBattle::
	.string "BRANDT's METAGROSS is the\n"
	.string "strongest machine I've seen!$"

VermilionCity_SteelGym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "BRANDT uses STEEL-type POKéMON.\p"
	.string "FIRE, FIGHTING and GROUND moves\n"
	.string "will melt through their armor!$"

VermilionCity_SteelGym_Text_GymGuyPostVictory::
	.string "You beat BRANDT?\n"
	.string "You've got nerves of steel!$"

VermilionCity_SteelGym_Text_GymStatue::
	.string "VERMILION CITY POKéMON GYM\n"
	.string "LEADER: BRANDT\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

VermilionCity_SteelGym_Text_GymStatuePlayerWon::
	.string "VERMILION CITY POKéMON GYM\n"
	.string "LEADER: BRANDT\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

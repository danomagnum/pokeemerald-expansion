Route13_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route13_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
Route13_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, Route13_Gym_EventScript_TypeCheck
	.2byte 0

Route13_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_FLYING
	end

@ Flying gym: GALEBADGE (FLAG_BADGE09_GET) and TM40 (AERIAL ACE)
Route13_Gym_EventScript_Skye::
	trainerbattle_single TRAINER_LEADER_SKYE, Route13_Gym_Text_SkyeIntro, Route13_Gym_Text_SkyeDefeat, Route13_Gym_EventScript_DefeatedSkye, NO_MUSIC
	goto_if_unset FLAG_GOT_TM40_FROM_SKYE, Route13_Gym_EventScript_GiveTM40
	msgbox Route13_Gym_Text_SkyePostBattle
	release
	end

Route13_Gym_EventScript_DefeatedSkye::
	setflag FLAG_DEFEATED_SKYE
	setflag FLAG_BADGE09_GET
	goto Route13_Gym_EventScript_GiveTM40
	end

Route13_Gym_EventScript_GiveTM40::
	msgbox Route13_Gym_Text_SkyeTakeThis
	checkitemspace ITEM_TM40
	goto_if_eq VAR_RESULT, FALSE, Route13_Gym_EventScript_NoRoomForTM40
	giveitem_msg Route13_Gym_Text_ReceivedTM40FromSkye, ITEM_TM40
	setflag FLAG_GOT_TM40_FROM_SKYE
	msgbox Route13_Gym_Text_SkyeExplainTM40
	release
	end

Route13_Gym_EventScript_NoRoomForTM40::
	msgbox Route13_Gym_Text_MakeSpaceForThis
	release
	end

Route13_Gym_EventScript_Corbin::
	trainerbattle_single TRAINER_BIRD_KEEPER_CORBIN, Route13_Gym_Text_CorbinIntro, Route13_Gym_Text_CorbinDefeat
	msgbox Route13_Gym_Text_CorbinPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_Jay::
	trainerbattle_single TRAINER_BIRD_KEEPER_JAY, Route13_Gym_Text_JayIntro, Route13_Gym_Text_JayDefeat
	msgbox Route13_Gym_Text_JayPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_Finch::
	trainerbattle_single TRAINER_BIRD_KEEPER_FINCH, Route13_Gym_Text_FinchIntro, Route13_Gym_Text_FinchDefeat
	msgbox Route13_Gym_Text_FinchPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_Robin::
	trainerbattle_single TRAINER_BIRD_KEEPER_ROBIN, Route13_Gym_Text_RobinIntro, Route13_Gym_Text_RobinDefeat
	msgbox Route13_Gym_Text_RobinPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_Gale::
	trainerbattle_single TRAINER_BIRD_KEEPER_GALE, Route13_Gym_Text_GaleIntro, Route13_Gym_Text_GaleDefeat
	msgbox Route13_Gym_Text_GalePostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_Hawkins::
	trainerbattle_single TRAINER_BIRD_KEEPER_HAWKINS, Route13_Gym_Text_HawkinsIntro, Route13_Gym_Text_HawkinsDefeat
	msgbox Route13_Gym_Text_HawkinsPostBattle, MSGBOX_AUTOCLOSE
	end

Route13_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SKYE, Route13_Gym_EventScript_GymGuyPostVictory
	msgbox Route13_Gym_Text_GymGuyAdvice
	release
	end

Route13_Gym_EventScript_GymGuyPostVictory::
	msgbox Route13_Gym_Text_GymGuyPostVictory
	release
	end

Route13_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE09_GET, Route13_Gym_EventScript_GymStatuePostVictory
	msgbox Route13_Gym_Text_GymStatue
	releaseall
	end

Route13_Gym_EventScript_GymStatuePostVictory::
	msgbox Route13_Gym_Text_GymStatuePlayerWon
	releaseall
	end

Route13_Gym_Text_SkyeIntro::
	.string "SKYE: So you found my GYM\n"
	.string "out here on ROUTE 13!\p"
	.string "The wind off the sea keeps my\n"
	.string "birds sharp and strong.\p"
	.string "Let's see if your POKéMON can\n"
	.string "keep up with FLYING-type\l"
	.string "POKéMON in full flight!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

Route13_Gym_Text_SkyeDefeat::
	.string "You brought my birds back\n"
	.string "down to earth!\p"
	.string "Here!\n"
	.string "Take the GALEBADGE!$"

Route13_Gym_Text_SkyePostBattle::
	.string "A FLYING-type is only as good\n"
	.string "as the wind under its wings.\p"
	.string "You've got a strong tailwind.\n"
	.string "Keep flying!$"

Route13_Gym_Text_SkyeTakeThis::
	.string "The GALEBADGE proves you can\n"
	.string "ride the wind.\p"
	.string "Ah, and take this, too!$"

Route13_Gym_Text_ReceivedTM40FromSkye::
	.string "{PLAYER} received TM40\n"
	.string "from SKYE.$"

Route13_Gym_Text_SkyeExplainTM40::
	.string "TM40 is AERIAL ACE!\p"
	.string "It strikes so fast that it\n"
	.string "never misses.$"

Route13_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

Route13_Gym_Text_CorbinIntro::
	.string "Feathers, talons, speed!\n"
	.string "My birds have it all!$"

Route13_Gym_Text_CorbinDefeat::
	.string "Grounded!$"

Route13_Gym_Text_CorbinPostBattle::
	.string "SKYE says a true flyer never\n"
	.string "looks down. I looked down.$"

Route13_Gym_Text_JayIntro::
	.string "You came all the way out to\n"
	.string "ROUTE 13 to get blown away?$"

Route13_Gym_Text_JayDefeat::
	.string "Blown away…\n"
	.string "by you!$"

Route13_Gym_Text_JayPostBattle::
	.string "The wind here is strong.\n"
	.string "Our birds train in it every day.$"

Route13_Gym_Text_FinchIntro::
	.string "Two heads are better than one!\n"
	.string "Try keeping up with DODRIO!$"

Route13_Gym_Text_FinchDefeat::
	.string "Three heads…\n"
	.string "and still lost.$"

Route13_Gym_Text_FinchPostBattle::
	.string "Birds that can't fly train extra\n"
	.string "hard on their legs!$"

Route13_Gym_Text_RobinIntro::
	.string "Not every flyer is a bird.\n"
	.string "My bats come out at night!$"

Route13_Gym_Text_RobinDefeat::
	.string "Lights out for me…$"

Route13_Gym_Text_RobinPostBattle::
	.string "GOLBAT can drain your strength\n"
	.string "while flying circles around you.$"

Route13_Gym_Text_GaleIntro::
	.string "I can see your next move\n"
	.string "before you make it!$"

Route13_Gym_Text_GaleDefeat::
	.string "I didn't see that coming!$"

Route13_Gym_Text_GalePostBattle::
	.string "XATU stares at the sun all day.\n"
	.string "I just stare at XATU.$"

Route13_Gym_Text_HawkinsIntro::
	.string "Only the fastest wings make it\n"
	.string "to SKYE!$"

Route13_Gym_Text_HawkinsDefeat::
	.string "Outpaced!$"

Route13_Gym_Text_HawkinsPostBattle::
	.string "SKYE's birds hit before you even\n"
	.string "see them move. Be ready!$"

Route13_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "SKYE uses FLYING-type POKéMON.\p"
	.string "ELECTRIC, ICE and ROCK moves will\n"
	.string "clip their wings!$"

Route13_Gym_Text_GymGuyPostVictory::
	.string "You beat SKYE?\n"
	.string "You're really soaring now!$"

Route13_Gym_Text_GymStatue::
	.string "ROUTE 13 POKéMON GYM\n"
	.string "LEADER: SKYE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

Route13_Gym_Text_GymStatuePlayerWon::
	.string "ROUTE 13 POKéMON GYM\n"
	.string "LEADER: SKYE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

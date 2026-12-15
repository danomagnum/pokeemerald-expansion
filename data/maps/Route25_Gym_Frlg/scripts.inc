Route25_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route25_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
Route25_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, Route25_Gym_EventScript_TypeCheck
	.2byte 0

Route25_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_DARK
	end

@ Dark gym: DUSKBADGE (FLAG_BADGE17_GET) and TM46
Route25_Gym_EventScript_Vance::
	trainerbattle_single TRAINER_LEADER_VANCE, Route25_Gym_Text_VanceIntro, Route25_Gym_Text_VanceDefeat, Route25_Gym_EventScript_DefeatedVance, NO_MUSIC
	goto_if_unset FLAG_GOT_TM46_FROM_VANCE, Route25_Gym_EventScript_GiveReward
	msgbox Route25_Gym_Text_VancePostBattle
	release
	end

Route25_Gym_EventScript_DefeatedVance::
	setflag FLAG_DEFEATED_VANCE
	setflag FLAG_BADGE17_GET
	goto Route25_Gym_EventScript_GiveReward
	end

Route25_Gym_EventScript_GiveReward::
	msgbox Route25_Gym_Text_VanceTakeThis
	checkitemspace ITEM_TM46
	goto_if_eq VAR_RESULT, FALSE, Route25_Gym_EventScript_NoRoom
	giveitem_msg Route25_Gym_Text_ReceivedReward, ITEM_TM46
	setflag FLAG_GOT_TM46_FROM_VANCE
	msgbox Route25_Gym_Text_VanceExplainReward
	release
	end

Route25_Gym_EventScript_NoRoom::
	msgbox Route25_Gym_Text_MakeSpaceForThis
	release
	end

Route25_Gym_EventScript_Slade::
	trainerbattle_single TRAINER_BIKER_SLADE, Route25_Gym_Text_SladeIntro, Route25_Gym_Text_SladeDefeat
	msgbox Route25_Gym_Text_SladePostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_Fang::
	trainerbattle_single TRAINER_BIKER_FANG, Route25_Gym_Text_FangIntro, Route25_Gym_Text_FangDefeat
	msgbox Route25_Gym_Text_FangPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_Crow::
	trainerbattle_single TRAINER_BIKER_CROW, Route25_Gym_Text_CrowIntro, Route25_Gym_Text_CrowDefeat
	msgbox Route25_Gym_Text_CrowPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_Razor::
	trainerbattle_single TRAINER_BIKER_RAZOR, Route25_Gym_Text_RazorIntro, Route25_Gym_Text_RazorDefeat
	msgbox Route25_Gym_Text_RazorPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_Holt::
	trainerbattle_single TRAINER_BIKER_HOLT, Route25_Gym_Text_HoltIntro, Route25_Gym_Text_HoltDefeat
	msgbox Route25_Gym_Text_HoltPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_Knox::
	trainerbattle_single TRAINER_BIKER_KNOX, Route25_Gym_Text_KnoxIntro, Route25_Gym_Text_KnoxDefeat
	msgbox Route25_Gym_Text_KnoxPostBattle, MSGBOX_AUTOCLOSE
	end

Route25_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_VANCE, Route25_Gym_EventScript_GymGuyPostVictory
	msgbox Route25_Gym_Text_GymGuyAdvice
	release
	end

Route25_Gym_EventScript_GymGuyPostVictory::
	msgbox Route25_Gym_Text_GymGuyPostVictory
	release
	end

Route25_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE17_GET, Route25_Gym_EventScript_GymStatuePostVictory
	msgbox Route25_Gym_Text_GymStatue
	releaseall
	end

Route25_Gym_EventScript_GymStatuePostVictory::
	msgbox Route25_Gym_Text_GymStatuePlayerWon
	releaseall
	end

Route25_Gym_Text_VanceIntro::
	.string "VANCE: So you found my GYM out\n"
	.string "here past NUGGET BRIDGE.\p"
	.string "Most TRAINERS play fair.\n"
	.string "My POKéMON play dirty.\p"
	.string "Ready to face the tricks of\n"
	.string "DARK-type POKéMON?{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

Route25_Gym_Text_VanceDefeat::
	.string "Heh, not bad, kid.\n"
	.string "You beat me fair and square.\p"
	.string "Here!\n"
	.string "Take the DUSKBADGE!$"

Route25_Gym_Text_VancePostBattle::
	.string "DARK types don't play by the\n"
	.string "rules.\p"
	.string "But you beat them anyway.\n"
	.string "Respect.$"

Route25_Gym_Text_VanceTakeThis::
	.string "The DUSKBADGE shows you can\n"
	.string "handle any dirty trick.\p"
	.string "Ah, and take this, too!$"

Route25_Gym_Text_ReceivedReward::
	.string "{PLAYER} received TM46\n"
	.string "from VANCE.$"

Route25_Gym_Text_VanceExplainReward::
	.string "TM46 is THIEF!\p"
	.string "It attacks and may steal the\n"
	.string "foe's held item!$"

Route25_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

Route25_Gym_Text_SladeIntro::
	.string "Hey, kid! This GYM's for tough\n"
	.string "guys only!$"

Route25_Gym_Text_SladeDefeat::
	.string "Okay, you're tough…$"

Route25_Gym_Text_SladePostBattle::
	.string "MIGHTYENA run in packs.\n"
	.string "So do we.$"

Route25_Gym_Text_FangIntro::
	.string "Hear that howl?\n"
	.string "That's my HOUNDOOM!$"

Route25_Gym_Text_FangDefeat::
	.string "The howling stopped…$"

Route25_Gym_Text_FangPostBattle::
	.string "HOUNDOOM's flames are said to\n"
	.string "burn forever.$"

Route25_Gym_Text_CrowIntro::
	.string "MURKROW brings bad luck.\n"
	.string "And today it's yours!$"

Route25_Gym_Text_CrowDefeat::
	.string "Guess it was mine…$"

Route25_Gym_Text_CrowPostBattle::
	.string "Don't trust MURKROW near shiny\n"
	.string "things. It'll steal them!$"

Route25_Gym_Text_RazorIntro::
	.string "My SHARPEDO smells fear.\n"
	.string "And it smells you!$"

Route25_Gym_Text_RazorDefeat::
	.string "Sunk…$"

Route25_Gym_Text_RazorPostBattle::
	.string "SHARPEDO swims faster than\n"
	.string "my bike can ride.$"

Route25_Gym_Text_HoltIntro::
	.string "The desert night is cold and\n"
	.string "dark. CACTURNE loves it!$"

Route25_Gym_Text_HoltDefeat::
	.string "Pricked…$"

Route25_Gym_Text_HoltPostBattle::
	.string "CACTURNE only moves at night.\n"
	.string "It's waiting for you.$"

Route25_Gym_Text_KnoxIntro::
	.string "VANCE is in the back.\n"
	.string "You'll regret meeting him!$"

Route25_Gym_Text_KnoxDefeat::
	.string "Fine, go ahead…$"

Route25_Gym_Text_KnoxPostBattle::
	.string "ABSOL appears before disaster.\n"
	.string "It appeared before you.$"

Route25_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "VANCE uses DARK-type POKéMON.\p"
	.string "FIGHTING, BUG and FAIRY moves\n"
	.string "will hit them hard!$"

Route25_Gym_Text_GymGuyPostVictory::
	.string "You beat VANCE?\n"
	.string "Nothing shady about that win!$"

Route25_Gym_Text_GymStatue::
	.string "ROUTE 25 POKéMON GYM\n"
	.string "LEADER: VANCE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

Route25_Gym_Text_GymStatuePlayerWon::
	.string "ROUTE 25 POKéMON GYM\n"
	.string "LEADER: VANCE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

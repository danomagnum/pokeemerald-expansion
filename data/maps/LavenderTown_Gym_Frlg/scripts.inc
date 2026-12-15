LavenderTown_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavenderTown_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
LavenderTown_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, LavenderTown_Gym_EventScript_TypeCheck
	.2byte 0

LavenderTown_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_GHOST
	end

@ Ghost gym: SHADEBADGE (FLAG_BADGE13_GET) and TM30
LavenderTown_Gym_EventScript_Selene::
	trainerbattle_single TRAINER_LEADER_SELENE, LavenderTown_Gym_Text_SeleneIntro, LavenderTown_Gym_Text_SeleneDefeat, LavenderTown_Gym_EventScript_DefeatedSelene, NO_MUSIC
	goto_if_unset FLAG_GOT_TM30_FROM_SELENE, LavenderTown_Gym_EventScript_GiveReward
	msgbox LavenderTown_Gym_Text_SelenePostBattle
	release
	end

LavenderTown_Gym_EventScript_DefeatedSelene::
	setflag FLAG_DEFEATED_SELENE
	setflag FLAG_BADGE13_GET
	goto LavenderTown_Gym_EventScript_GiveReward
	end

LavenderTown_Gym_EventScript_GiveReward::
	msgbox LavenderTown_Gym_Text_SeleneTakeThis
	checkitemspace ITEM_TM30
	goto_if_eq VAR_RESULT, FALSE, LavenderTown_Gym_EventScript_NoRoom
	giveitem_msg LavenderTown_Gym_Text_ReceivedReward, ITEM_TM30
	setflag FLAG_GOT_TM30_FROM_SELENE
	msgbox LavenderTown_Gym_Text_SeleneExplainReward
	release
	end

LavenderTown_Gym_EventScript_NoRoom::
	msgbox LavenderTown_Gym_Text_MakeSpaceForThis
	release
	end

LavenderTown_Gym_EventScript_Mavis::
	trainerbattle_single TRAINER_CHANNELER_MAVIS, LavenderTown_Gym_Text_MavisIntro, LavenderTown_Gym_Text_MavisDefeat
	msgbox LavenderTown_Gym_Text_MavisPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_Nell::
	trainerbattle_single TRAINER_CHANNELER_NELL, LavenderTown_Gym_Text_NellIntro, LavenderTown_Gym_Text_NellDefeat
	msgbox LavenderTown_Gym_Text_NellPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_Opal::
	trainerbattle_single TRAINER_CHANNELER_OPAL, LavenderTown_Gym_Text_OpalIntro, LavenderTown_Gym_Text_OpalDefeat
	msgbox LavenderTown_Gym_Text_OpalPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_Ivy::
	trainerbattle_single TRAINER_CHANNELER_IVY, LavenderTown_Gym_Text_IvyIntro, LavenderTown_Gym_Text_IvyDefeat
	msgbox LavenderTown_Gym_Text_IvyPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_Wren::
	trainerbattle_single TRAINER_CHANNELER_WREN, LavenderTown_Gym_Text_WrenIntro, LavenderTown_Gym_Text_WrenDefeat
	msgbox LavenderTown_Gym_Text_WrenPostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_Rose::
	trainerbattle_single TRAINER_CHANNELER_ROSE, LavenderTown_Gym_Text_RoseIntro, LavenderTown_Gym_Text_RoseDefeat
	msgbox LavenderTown_Gym_Text_RosePostBattle, MSGBOX_AUTOCLOSE
	end

LavenderTown_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SELENE, LavenderTown_Gym_EventScript_GymGuyPostVictory
	msgbox LavenderTown_Gym_Text_GymGuyAdvice
	release
	end

LavenderTown_Gym_EventScript_GymGuyPostVictory::
	msgbox LavenderTown_Gym_Text_GymGuyPostVictory
	release
	end

LavenderTown_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE13_GET, LavenderTown_Gym_EventScript_GymStatuePostVictory
	msgbox LavenderTown_Gym_Text_GymStatue
	releaseall
	end

LavenderTown_Gym_EventScript_GymStatuePostVictory::
	msgbox LavenderTown_Gym_Text_GymStatuePlayerWon
	releaseall
	end

LavenderTown_Gym_Text_SeleneIntro::
	.string "SELENE: Welcome, child, to the\n"
	.string "GYM of LAVENDER TOWN.\p"
	.string "This town has always been close\n"
	.string "to the spirits of POKéMON.\p"
	.string "Let my GHOST-type POKéMON show\n"
	.string "you what lies beyond!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

LavenderTown_Gym_Text_SeleneDefeat::
	.string "The spirits have spoken\n"
	.string "in your favor.\p"
	.string "Here!\n"
	.string "Take the SHADEBADGE!$"

LavenderTown_Gym_Text_SelenePostBattle::
	.string "Ghosts are not to be feared.\n"
	.string "They only want to be remembered.\p"
	.string "Visit the POKéMON TOWER and\n"
	.string "pay your respects.$"

LavenderTown_Gym_Text_SeleneTakeThis::
	.string "The SHADEBADGE shows that you\n"
	.string "can face the darkness.\p"
	.string "Ah, and take this, too!$"

LavenderTown_Gym_Text_ReceivedReward::
	.string "{PLAYER} received TM30\n"
	.string "from SELENE.$"

LavenderTown_Gym_Text_SeleneExplainReward::
	.string "TM30 is SHADOW BALL!\p"
	.string "It's a powerful GHOST-type move\n"
	.string "that can lower SP. DEF.$"

LavenderTown_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

LavenderTown_Gym_Text_MavisIntro::
	.string "The spirits told me you would\n"
	.string "come today…$"

LavenderTown_Gym_Text_MavisDefeat::
	.string "The spirits… lied?$"

LavenderTown_Gym_Text_MavisPostBattle::
	.string "Even here in the GYM, the\n"
	.string "spirits whisper to me.$"

LavenderTown_Gym_Text_NellIntro::
	.string "A discarded doll holds a grudge.\n"
	.string "Do you feel it watching you?$"

LavenderTown_Gym_Text_NellDefeat::
	.string "The grudge fades…$"

LavenderTown_Gym_Text_NellPostBattle::
	.string "Treat your POKéMON well.\n"
	.string "Ghosts remember everything.$"

LavenderTown_Gym_Text_OpalIntro::
	.string "Lights out!\n"
	.string "Can you see in the dark?$"

LavenderTown_Gym_Text_OpalDefeat::
	.string "I can't see a thing…$"

LavenderTown_Gym_Text_OpalPostBattle::
	.string "DUSCLOPS can absorb anything.\n"
	.string "Except, it seems, your attacks.$"

LavenderTown_Gym_Text_IvyIntro::
	.string "Hee hee hee…\n"
	.string "Did you hear that wail?$"

LavenderTown_Gym_Text_IvyDefeat::
	.string "Oh! A shriek!$"

LavenderTown_Gym_Text_IvyPostBattle::
	.string "MISDREAVUS loves to startle\n"
	.string "people. So do I!$"

LavenderTown_Gym_Text_WrenIntro::
	.string "Two HAUNTER, twice the fright!\n"
	.string "Are you scared yet?$"

LavenderTown_Gym_Text_WrenDefeat::
	.string "I'm the scared one now…$"

LavenderTown_Gym_Text_WrenPostBattle::
	.string "HAUNTER can pass through walls.\n"
	.string "I wish I could.$"

LavenderTown_Gym_Text_RoseIntro::
	.string "SELENE is waiting in the dark.\n"
	.string "You'll have to beat me first!$"

LavenderTown_Gym_Text_RoseDefeat::
	.string "You may pass…$"

LavenderTown_Gym_Text_RosePostBattle::
	.string "SELENE's GENGAR lurks in every\n"
	.string "shadow. Be careful!$"

LavenderTown_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "SELENE uses GHOST-type POKéMON.\p"
	.string "NORMAL and FIGHTING moves won't\n"
	.string "touch them! Use DARK or GHOST\l"
	.string "moves instead!$"

LavenderTown_Gym_Text_GymGuyPostVictory::
	.string "You beat SELENE?\n"
	.string "That gave me the chills!$"

LavenderTown_Gym_Text_GymStatue::
	.string "LAVENDER TOWN POKéMON GYM\n"
	.string "LEADER: SELENE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

LavenderTown_Gym_Text_GymStatuePlayerWon::
	.string "LAVENDER TOWN POKéMON GYM\n"
	.string "LEADER: SELENE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

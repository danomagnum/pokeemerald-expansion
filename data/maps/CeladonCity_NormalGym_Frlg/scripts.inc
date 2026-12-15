CeladonCity_NormalGym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CeladonCity_NormalGym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
CeladonCity_NormalGym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, CeladonCity_NormalGym_EventScript_TypeCheck
	.2byte 0

CeladonCity_NormalGym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_NORMAL
	end

@ Normal gym: PLAZABADGE (FLAG_BADGE10_GET) and TM42
CeladonCity_NormalGym_EventScript_Duncan::
	trainerbattle_single TRAINER_LEADER_DUNCAN, CeladonCity_NormalGym_Text_DuncanIntro, CeladonCity_NormalGym_Text_DuncanDefeat, CeladonCity_NormalGym_EventScript_DefeatedDuncan, NO_MUSIC
	goto_if_unset FLAG_GOT_TM42_FROM_DUNCAN, CeladonCity_NormalGym_EventScript_GiveReward
	msgbox CeladonCity_NormalGym_Text_DuncanPostBattle
	release
	end

CeladonCity_NormalGym_EventScript_DefeatedDuncan::
	setflag FLAG_DEFEATED_DUNCAN
	setflag FLAG_BADGE10_GET
	goto CeladonCity_NormalGym_EventScript_GiveReward
	end

CeladonCity_NormalGym_EventScript_GiveReward::
	msgbox CeladonCity_NormalGym_Text_DuncanTakeThis
	checkitemspace ITEM_TM42
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_NormalGym_EventScript_NoRoom
	giveitem_msg CeladonCity_NormalGym_Text_ReceivedReward, ITEM_TM42
	setflag FLAG_GOT_TM42_FROM_DUNCAN
	msgbox CeladonCity_NormalGym_Text_DuncanExplainReward
	release
	end

CeladonCity_NormalGym_EventScript_NoRoom::
	msgbox CeladonCity_NormalGym_Text_MakeSpaceForThis
	release
	end

CeladonCity_NormalGym_EventScript_Grant::
	trainerbattle_single TRAINER_COOLTRAINER_GRANT, CeladonCity_NormalGym_Text_GrantIntro, CeladonCity_NormalGym_Text_GrantDefeat
	msgbox CeladonCity_NormalGym_Text_GrantPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_Lucas::
	trainerbattle_single TRAINER_COOLTRAINER_LUCAS, CeladonCity_NormalGym_Text_LucasIntro, CeladonCity_NormalGym_Text_LucasDefeat
	msgbox CeladonCity_NormalGym_Text_LucasPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_Oscar::
	trainerbattle_single TRAINER_COOLTRAINER_OSCAR, CeladonCity_NormalGym_Text_OscarIntro, CeladonCity_NormalGym_Text_OscarDefeat
	msgbox CeladonCity_NormalGym_Text_OscarPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_Percy::
	trainerbattle_single TRAINER_COOLTRAINER_PERCY, CeladonCity_NormalGym_Text_PercyIntro, CeladonCity_NormalGym_Text_PercyDefeat
	msgbox CeladonCity_NormalGym_Text_PercyPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_Dean::
	trainerbattle_single TRAINER_COOLTRAINER_DEAN, CeladonCity_NormalGym_Text_DeanIntro, CeladonCity_NormalGym_Text_DeanDefeat
	msgbox CeladonCity_NormalGym_Text_DeanPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_Miles::
	trainerbattle_single TRAINER_COOLTRAINER_MILES, CeladonCity_NormalGym_Text_MilesIntro, CeladonCity_NormalGym_Text_MilesDefeat
	msgbox CeladonCity_NormalGym_Text_MilesPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_NormalGym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_DUNCAN, CeladonCity_NormalGym_EventScript_GymGuyPostVictory
	msgbox CeladonCity_NormalGym_Text_GymGuyAdvice
	release
	end

CeladonCity_NormalGym_EventScript_GymGuyPostVictory::
	msgbox CeladonCity_NormalGym_Text_GymGuyPostVictory
	release
	end

CeladonCity_NormalGym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE10_GET, CeladonCity_NormalGym_EventScript_GymStatuePostVictory
	msgbox CeladonCity_NormalGym_Text_GymStatue
	releaseall
	end

CeladonCity_NormalGym_EventScript_GymStatuePostVictory::
	msgbox CeladonCity_NormalGym_Text_GymStatuePlayerWon
	releaseall
	end

CeladonCity_NormalGym_Text_DuncanIntro::
	.string "DUNCAN: Welcome to the other GYM\n"
	.string "of CELADON CITY!\p"
	.string "ERIKA has her flowers.\n"
	.string "I have the basics.\p"
	.string "NORMAL-type POKéMON have no\n"
	.string "tricks, just pure strength!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

CeladonCity_NormalGym_Text_DuncanDefeat::
	.string "Hmph!\n"
	.string "You've mastered the basics.\p"
	.string "Here!\n"
	.string "Take the PLAZABADGE!$"

CeladonCity_NormalGym_Text_DuncanPostBattle::
	.string "Every great TRAINER starts\n"
	.string "with the basics.\p"
	.string "Never forget them, no matter\n"
	.string "how strong you get.$"

CeladonCity_NormalGym_Text_DuncanTakeThis::
	.string "The PLAZABADGE proves you've\n"
	.string "mastered the fundamentals.\p"
	.string "Ah, and take this, too!$"

CeladonCity_NormalGym_Text_ReceivedReward::
	.string "{PLAYER} received TM42\n"
	.string "from DUNCAN.$"

CeladonCity_NormalGym_Text_DuncanExplainReward::
	.string "TM42 is FACADE!\p"
	.string "Its power doubles if the user is\n"
	.string "poisoned, burned or paralyzed.$"

CeladonCity_NormalGym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

CeladonCity_NormalGym_Text_GrantIntro::
	.string "NORMAL types have no tricks.\n"
	.string "Just raw power!$"

CeladonCity_NormalGym_Text_GrantDefeat::
	.string "Plain and simple…\n"
	.string "I lost.$"

CeladonCity_NormalGym_Text_GrantPostBattle::
	.string "Don't underestimate the basics.\n"
	.string "They win more often than you think.$"

CeladonCity_NormalGym_Text_LucasIntro::
	.string "My POKéMON are fast and fierce!\n"
	.string "Can you keep up?$"

CeladonCity_NormalGym_Text_LucasDefeat::
	.string "Too fast for me!$"

CeladonCity_NormalGym_Text_LucasPostBattle::
	.string "LINOONE runs in straight lines.\n"
	.string "I should too.$"

CeladonCity_NormalGym_Text_OscarIntro::
	.string "Every POKéMON can be strong\n"
	.string "with the right TRAINER!$"

CeladonCity_NormalGym_Text_OscarDefeat::
	.string "Guess I'm not the right TRAINER…$"

CeladonCity_NormalGym_Text_OscarPostBattle::
	.string "DUNCAN taught me that there's no\n"
	.string "such thing as a weak POKéMON.$"

CeladonCity_NormalGym_Text_PercyIntro::
	.string "Watch closely!\n"
	.string "My POKéMON are full of surprises!$"

CeladonCity_NormalGym_Text_PercyDefeat::
	.string "Surprise!\n"
	.string "I lost!$"

CeladonCity_NormalGym_Text_PercyPostBattle::
	.string "KECLEON can blend into anything.\n"
	.string "Even this GYM!$"

CeladonCity_NormalGym_Text_DeanIntro::
	.string "Can you hear that?\n"
	.string "That's the sound of victory!$"

CeladonCity_NormalGym_Text_DeanDefeat::
	.string "Silenced…$"

CeladonCity_NormalGym_Text_DeanPostBattle::
	.string "EXPLOUD's roar can be heard\n"
	.string "from across the city!$"

CeladonCity_NormalGym_Text_MilesIntro::
	.string "You've made it this far.\n"
	.string "But DUNCAN won't go easy!$"

CeladonCity_NormalGym_Text_MilesDefeat::
	.string "You're the real deal!$"

CeladonCity_NormalGym_Text_MilesPostBattle::
	.string "DUNCAN's SNORLAX is a wall.\n"
	.string "Good luck getting past it!$"

CeladonCity_NormalGym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "DUNCAN uses NORMAL-type POKéMON.\p"
	.string "FIGHTING moves hit them hard,\n"
	.string "and GHOST types can't be hit by\l"
	.string "their NORMAL moves!$"

CeladonCity_NormalGym_Text_GymGuyPostVictory::
	.string "You beat DUNCAN?\n"
	.string "Nothing normal about that!$"

CeladonCity_NormalGym_Text_GymStatue::
	.string "CELADON CITY POKéMON GYM\n"
	.string "LEADER: DUNCAN\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

CeladonCity_NormalGym_Text_GymStatuePlayerWon::
	.string "CELADON CITY POKéMON GYM\n"
	.string "LEADER: DUNCAN\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

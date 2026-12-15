Route20_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route20_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
Route20_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, Route20_Gym_EventScript_TypeCheck
	.2byte 0

Route20_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_ICE
	end

@ Ice gym: FROSTBADGE (FLAG_BADGE15_GET) and TM13
Route20_Gym_EventScript_Frieda::
	trainerbattle_single TRAINER_LEADER_FRIEDA, Route20_Gym_Text_FriedaIntro, Route20_Gym_Text_FriedaDefeat, Route20_Gym_EventScript_DefeatedFrieda, NO_MUSIC
	goto_if_unset FLAG_GOT_TM13_FROM_FRIEDA, Route20_Gym_EventScript_GiveReward
	msgbox Route20_Gym_Text_FriedaPostBattle
	release
	end

Route20_Gym_EventScript_DefeatedFrieda::
	setflag FLAG_DEFEATED_FRIEDA
	setflag FLAG_BADGE15_GET
	goto Route20_Gym_EventScript_GiveReward
	end

Route20_Gym_EventScript_GiveReward::
	msgbox Route20_Gym_Text_FriedaTakeThis
	checkitemspace ITEM_TM13
	goto_if_eq VAR_RESULT, FALSE, Route20_Gym_EventScript_NoRoom
	giveitem_msg Route20_Gym_Text_ReceivedReward, ITEM_TM13
	setflag FLAG_GOT_TM13_FROM_FRIEDA
	msgbox Route20_Gym_Text_FriedaExplainReward
	release
	end

Route20_Gym_EventScript_NoRoom::
	msgbox Route20_Gym_Text_MakeSpaceForThis
	release
	end

Route20_Gym_EventScript_Brynn::
	trainerbattle_single TRAINER_SWIMMER_F_BRYNN, Route20_Gym_Text_BrynnIntro, Route20_Gym_Text_BrynnDefeat
	msgbox Route20_Gym_Text_BrynnPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_Neva::
	trainerbattle_single TRAINER_SWIMMER_F_NEVA, Route20_Gym_Text_NevaIntro, Route20_Gym_Text_NevaDefeat
	msgbox Route20_Gym_Text_NevaPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_Isolde::
	trainerbattle_single TRAINER_SWIMMER_F_ISOLDE, Route20_Gym_Text_IsoldeIntro, Route20_Gym_Text_IsoldeDefeat
	msgbox Route20_Gym_Text_IsoldePostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_Sigrid::
	trainerbattle_single TRAINER_SWIMMER_F_SIGRID, Route20_Gym_Text_SigridIntro, Route20_Gym_Text_SigridDefeat
	msgbox Route20_Gym_Text_SigridPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_Lumi::
	trainerbattle_single TRAINER_SWIMMER_F_LUMI, Route20_Gym_Text_LumiIntro, Route20_Gym_Text_LumiDefeat
	msgbox Route20_Gym_Text_LumiPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_Kaia::
	trainerbattle_single TRAINER_SWIMMER_F_KAIA, Route20_Gym_Text_KaiaIntro, Route20_Gym_Text_KaiaDefeat
	msgbox Route20_Gym_Text_KaiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route20_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FRIEDA, Route20_Gym_EventScript_GymGuyPostVictory
	msgbox Route20_Gym_Text_GymGuyAdvice
	release
	end

Route20_Gym_EventScript_GymGuyPostVictory::
	msgbox Route20_Gym_Text_GymGuyPostVictory
	release
	end

Route20_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE15_GET, Route20_Gym_EventScript_GymStatuePostVictory
	msgbox Route20_Gym_Text_GymStatue
	releaseall
	end

Route20_Gym_EventScript_GymStatuePostVictory::
	msgbox Route20_Gym_Text_GymStatuePlayerWon
	releaseall
	end

Route20_Gym_Text_FriedaIntro::
	.string "FRIEDA: You crossed the cold sea\n"
	.string "of ROUTE 20 to find me?\p"
	.string "The icy currents here have made\n"
	.string "my POKéMON tough as glaciers.\p"
	.string "Let's see if you can withstand\n"
	.string "ICE-type POKéMON!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

Route20_Gym_Text_FriedaDefeat::
	.string "You've thawed my icy heart!\n"
	.string "Well done.\p"
	.string "Here!\n"
	.string "Take the FROSTBADGE!$"

Route20_Gym_Text_FriedaPostBattle::
	.string "Ice may seem fragile, but it\n"
	.string "can shape mountains.\p"
	.string "Your POKéMON have that kind\n"
	.string "of strength.$"

Route20_Gym_Text_FriedaTakeThis::
	.string "The FROSTBADGE shows you can\n"
	.string "brave the coldest waters.\p"
	.string "Ah, and take this, too!$"

Route20_Gym_Text_ReceivedReward::
	.string "{PLAYER} received TM13\n"
	.string "from FRIEDA.$"

Route20_Gym_Text_FriedaExplainReward::
	.string "TM13 is ICE BEAM!\p"
	.string "It may freeze the foe solid.\n"
	.string "Use it well!$"

Route20_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

Route20_Gym_Text_BrynnIntro::
	.string "The sea around here is freezing!\n"
	.string "Perfect for my POKéMON!$"

Route20_Gym_Text_BrynnDefeat::
	.string "Brrr… I lost.$"

Route20_Gym_Text_BrynnPostBattle::
	.string "SWINUB loves digging in the\n"
	.string "snow for food.$"

Route20_Gym_Text_NevaIntro::
	.string "Want to see SPHEAL roll?\n"
	.string "It's faster than it looks!$"

Route20_Gym_Text_NevaDefeat::
	.string "It rolled away…$"

Route20_Gym_Text_NevaPostBattle::
	.string "SEALEO balances things on its\n"
	.string "nose. I've tried. I can't.$"

Route20_Gym_Text_IsoldeIntro::
	.string "My POKéMON's kiss will put you\n"
	.string "right to sleep!$"

Route20_Gym_Text_IsoldeDefeat::
	.string "Wide awake now…$"

Route20_Gym_Text_IsoldePostBattle::
	.string "JYNX dances to its own rhythm.\n"
	.string "It's quite hypnotic.$"

Route20_Gym_Text_SigridIntro::
	.string "Legends say SNORUNT visits\n"
	.string "homes on snowy nights!$"

Route20_Gym_Text_SigridDefeat::
	.string "Melted…$"

Route20_Gym_Text_SigridPostBattle::
	.string "GLALIE can freeze the air\n"
	.string "around it in an instant.$"

Route20_Gym_Text_LumiIntro::
	.string "DELIBIRD has a present for\n"
	.string "you! Hope you like it!$"

Route20_Gym_Text_LumiDefeat::
	.string "No more presents…$"

Route20_Gym_Text_LumiPostBattle::
	.string "SNEASEL is sneaky.\n"
	.string "Watch your back!$"

Route20_Gym_Text_KaiaIntro::
	.string "FRIEDA is waiting at the back.\n"
	.string "You'll freeze before you reach her!$"

Route20_Gym_Text_KaiaDefeat::
	.string "Okay, you're not frozen…$"

Route20_Gym_Text_KaiaPostBattle::
	.string "FRIEDA's LAPRAS is gentle, but\n"
	.string "its ICE BEAM is not!$"

Route20_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "FRIEDA uses ICE-type POKéMON.\p"
	.string "FIRE, FIGHTING, ROCK and STEEL\n"
	.string "moves will shatter them!$"

Route20_Gym_Text_GymGuyPostVictory::
	.string "You beat FRIEDA?\n"
	.string "That was ice cold!$"

Route20_Gym_Text_GymStatue::
	.string "ROUTE 20 POKéMON GYM\n"
	.string "LEADER: FRIEDA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

Route20_Gym_Text_GymStatuePlayerWon::
	.string "ROUTE 20 POKéMON GYM\n"
	.string "LEADER: FRIEDA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

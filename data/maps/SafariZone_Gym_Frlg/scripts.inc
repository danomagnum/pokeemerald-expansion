SafariZone_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SafariZone_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
SafariZone_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, SafariZone_Gym_EventScript_TypeCheck
	.2byte 0

SafariZone_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_DRAGON
	end

@ Dragon gym: SCALEBADGE (FLAG_BADGE16_GET) and TM02
SafariZone_Gym_EventScript_Astrid::
	trainerbattle_single TRAINER_LEADER_ASTRID, SafariZone_Gym_Text_AstridIntro, SafariZone_Gym_Text_AstridDefeat, SafariZone_Gym_EventScript_DefeatedAstrid, NO_MUSIC
	goto_if_unset FLAG_GOT_TM02_FROM_ASTRID, SafariZone_Gym_EventScript_GiveReward
	msgbox SafariZone_Gym_Text_AstridPostBattle
	release
	end

SafariZone_Gym_EventScript_DefeatedAstrid::
	setflag FLAG_DEFEATED_ASTRID
	setflag FLAG_BADGE16_GET
	goto SafariZone_Gym_EventScript_GiveReward
	end

SafariZone_Gym_EventScript_GiveReward::
	msgbox SafariZone_Gym_Text_AstridTakeThis
	checkitemspace ITEM_TM02
	goto_if_eq VAR_RESULT, FALSE, SafariZone_Gym_EventScript_NoRoom
	giveitem_msg SafariZone_Gym_Text_ReceivedReward, ITEM_TM02
	setflag FLAG_GOT_TM02_FROM_ASTRID
	msgbox SafariZone_Gym_Text_AstridExplainReward
	release
	end

SafariZone_Gym_EventScript_NoRoom::
	msgbox SafariZone_Gym_Text_MakeSpaceForThis
	release
	end

SafariZone_Gym_EventScript_Roland::
	trainerbattle_single TRAINER_DRAGON_TAMER_ROLAND, SafariZone_Gym_Text_RolandIntro, SafariZone_Gym_Text_RolandDefeat
	msgbox SafariZone_Gym_Text_RolandPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_Kane::
	trainerbattle_single TRAINER_DRAGON_TAMER_KANE, SafariZone_Gym_Text_KaneIntro, SafariZone_Gym_Text_KaneDefeat
	msgbox SafariZone_Gym_Text_KanePostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_Maxim::
	trainerbattle_single TRAINER_DRAGON_TAMER_MAXIM, SafariZone_Gym_Text_MaximIntro, SafariZone_Gym_Text_MaximDefeat
	msgbox SafariZone_Gym_Text_MaximPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_Desmond::
	trainerbattle_single TRAINER_DRAGON_TAMER_DESMOND, SafariZone_Gym_Text_DesmondIntro, SafariZone_Gym_Text_DesmondDefeat
	msgbox SafariZone_Gym_Text_DesmondPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_Rhett::
	trainerbattle_single TRAINER_DRAGON_TAMER_RHETT, SafariZone_Gym_Text_RhettIntro, SafariZone_Gym_Text_RhettDefeat
	msgbox SafariZone_Gym_Text_RhettPostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_Cale::
	trainerbattle_single TRAINER_DRAGON_TAMER_CALE, SafariZone_Gym_Text_CaleIntro, SafariZone_Gym_Text_CaleDefeat
	msgbox SafariZone_Gym_Text_CalePostBattle, MSGBOX_AUTOCLOSE
	end

SafariZone_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ASTRID, SafariZone_Gym_EventScript_GymGuyPostVictory
	msgbox SafariZone_Gym_Text_GymGuyAdvice
	release
	end

SafariZone_Gym_EventScript_GymGuyPostVictory::
	msgbox SafariZone_Gym_Text_GymGuyPostVictory
	release
	end

SafariZone_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE16_GET, SafariZone_Gym_EventScript_GymStatuePostVictory
	msgbox SafariZone_Gym_Text_GymStatue
	releaseall
	end

SafariZone_Gym_EventScript_GymStatuePostVictory::
	msgbox SafariZone_Gym_Text_GymStatuePlayerWon
	releaseall
	end

SafariZone_Gym_Text_AstridIntro::
	.string "ASTRID: So, you found my GYM\n"
	.string "hidden in the SAFARI ZONE.\p"
	.string "Dragons are proud and hard\n"
	.string "to tame.\p"
	.string "Only a true TRAINER can stand\n"
	.string "against DRAGON-type POKéMON!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

SafariZone_Gym_Text_AstridDefeat::
	.string "Incredible!\n"
	.string "You've tamed my dragons!\p"
	.string "Here!\n"
	.string "Take the SCALEBADGE!$"

SafariZone_Gym_Text_AstridPostBattle::
	.string "Dragons respect strength.\n"
	.string "Yours has earned their respect.\p"
	.string "Keep training, and your POKéMON\n"
	.string "will soar even higher.$"

SafariZone_Gym_Text_AstridTakeThis::
	.string "The SCALEBADGE proves you can\n"
	.string "face even dragons.\p"
	.string "Ah, and take this, too!$"

SafariZone_Gym_Text_ReceivedReward::
	.string "{PLAYER} received TM02\n"
	.string "from ASTRID.$"

SafariZone_Gym_Text_AstridExplainReward::
	.string "TM02 is DRAGON CLAW!\p"
	.string "It slashes the foe with sharp\n"
	.string "claws. A true dragon's move!$"

SafariZone_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

SafariZone_Gym_Text_RolandIntro::
	.string "Dragons are the mightiest of\n"
	.string "all POKéMON!$"

SafariZone_Gym_Text_RolandDefeat::
	.string "Even dragons can fall…$"

SafariZone_Gym_Text_RolandPostBattle::
	.string "DRATINI was once thought to be\n"
	.string "only a legend.$"

SafariZone_Gym_Text_KaneIntro::
	.string "My BAGON dreams of flying.\n"
	.string "One day it will!$"

SafariZone_Gym_Text_KaneDefeat::
	.string "Grounded again…$"

SafariZone_Gym_Text_KanePostBattle::
	.string "SHELGON's shell is hard as rock.\n"
	.string "It's waiting to grow wings.$"

SafariZone_Gym_Text_MaximIntro::
	.string "Hear that buzzing?\n"
	.string "My VIBRAVA are ready!$"

SafariZone_Gym_Text_MaximDefeat::
	.string "The buzzing stopped…$"

SafariZone_Gym_Text_MaximPostBattle::
	.string "VIBRAVA's wings make a sound\n"
	.string "that can knock you out cold.$"

SafariZone_Gym_Text_DesmondIntro::
	.string "The SAFARI ZONE hides many\n"
	.string "secrets. This GYM is one!$"

SafariZone_Gym_Text_DesmondDefeat::
	.string "Secret's out!$"

SafariZone_Gym_Text_DesmondPostBattle::
	.string "Few TRAINERS find this place.\n"
	.string "You must be special.$"

SafariZone_Gym_Text_RhettIntro::
	.string "A desert spirit lives in my\n"
	.string "FLYGON. Feel its sandstorm!$"

SafariZone_Gym_Text_RhettDefeat::
	.string "The sand settles…$"

SafariZone_Gym_Text_RhettPostBattle::
	.string "FLYGON hides in sandstorms.\n"
	.string "That's why it's so hard to find.$"

SafariZone_Gym_Text_CaleIntro::
	.string "ASTRID is the strongest TRAINER\n"
	.string "I know. You'll never beat her!$"

SafariZone_Gym_Text_CaleDefeat::
	.string "Maybe you can…$"

SafariZone_Gym_Text_CalePostBattle::
	.string "ASTRID's dragons are fierce.\n"
	.string "Ice moves are your best bet!$"

SafariZone_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "ASTRID uses DRAGON-type POKéMON.\p"
	.string "ICE moves hit them hard, and so\n"
	.string "do other DRAGON moves!\p"
	.string "Don't worry about your SAFARI\n"
	.string "steps. They don't count in here!$"

SafariZone_Gym_Text_GymGuyPostVictory::
	.string "You beat ASTRID?\n"
	.string "You're a real dragon tamer now!$"

SafariZone_Gym_Text_GymStatue::
	.string "SAFARI ZONE POKéMON GYM\n"
	.string "LEADER: ASTRID\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

SafariZone_Gym_Text_GymStatuePlayerWon::
	.string "SAFARI ZONE POKéMON GYM\n"
	.string "LEADER: ASTRID\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

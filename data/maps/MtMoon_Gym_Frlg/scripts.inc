MtMoon_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtMoon_Gym_OnFrame_TypeCheck
	.byte 0

@ Runs once each time you enter (VAR_TEMP_F resets on every map change)
MtMoon_Gym_OnFrame_TypeCheck:
	map_script_2 VAR_TEMP_F, 0, MtMoon_Gym_EventScript_TypeCheck
	.2byte 0

MtMoon_Gym_EventScript_TypeCheck::
	setvar VAR_TEMP_F, 1
	check_gym_type TYPE_FAIRY
	end

@ Fairy gym: MOONBADGE (FLAG_BADGE18_GET) and a MOON STONE
MtMoon_Gym_EventScript_Celeste::
	trainerbattle_single TRAINER_LEADER_CELESTE, MtMoon_Gym_Text_CelesteIntro, MtMoon_Gym_Text_CelesteDefeat, MtMoon_Gym_EventScript_DefeatedCeleste, NO_MUSIC
	goto_if_unset FLAG_GOT_MOON_STONE_FROM_CELESTE, MtMoon_Gym_EventScript_GiveReward
	msgbox MtMoon_Gym_Text_CelestePostBattle
	release
	end

MtMoon_Gym_EventScript_DefeatedCeleste::
	setflag FLAG_DEFEATED_CELESTE
	setflag FLAG_BADGE18_GET
	goto MtMoon_Gym_EventScript_GiveReward
	end

MtMoon_Gym_EventScript_GiveReward::
	msgbox MtMoon_Gym_Text_CelesteTakeThis
	checkitemspace ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, MtMoon_Gym_EventScript_NoRoom
	giveitem_msg MtMoon_Gym_Text_ReceivedReward, ITEM_MOON_STONE
	setflag FLAG_GOT_MOON_STONE_FROM_CELESTE
	msgbox MtMoon_Gym_Text_CelesteExplainReward
	release
	end

MtMoon_Gym_EventScript_NoRoom::
	msgbox MtMoon_Gym_Text_MakeSpaceForThis
	release
	end

MtMoon_Gym_EventScript_Pixie::
	trainerbattle_single TRAINER_LASS_PIXIE, MtMoon_Gym_Text_PixieIntro, MtMoon_Gym_Text_PixieDefeat
	msgbox MtMoon_Gym_Text_PixiePostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_Stella::
	trainerbattle_single TRAINER_LASS_STELLA, MtMoon_Gym_Text_StellaIntro, MtMoon_Gym_Text_StellaDefeat
	msgbox MtMoon_Gym_Text_StellaPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_Marigold::
	trainerbattle_single TRAINER_LASS_MARIGOLD, MtMoon_Gym_Text_MarigoldIntro, MtMoon_Gym_Text_MarigoldDefeat
	msgbox MtMoon_Gym_Text_MarigoldPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_Posy::
	trainerbattle_single TRAINER_LASS_POSY, MtMoon_Gym_Text_PosyIntro, MtMoon_Gym_Text_PosyDefeat
	msgbox MtMoon_Gym_Text_PosyPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_Daisy::
	trainerbattle_single TRAINER_LASS_DAISY, MtMoon_Gym_Text_DaisyIntro, MtMoon_Gym_Text_DaisyDefeat
	msgbox MtMoon_Gym_Text_DaisyPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_Lumina::
	trainerbattle_single TRAINER_LASS_LUMINA, MtMoon_Gym_Text_LuminaIntro, MtMoon_Gym_Text_LuminaDefeat
	msgbox MtMoon_Gym_Text_LuminaPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_CELESTE, MtMoon_Gym_EventScript_GymGuyPostVictory
	msgbox MtMoon_Gym_Text_GymGuyAdvice
	release
	end

MtMoon_Gym_EventScript_GymGuyPostVictory::
	msgbox MtMoon_Gym_Text_GymGuyPostVictory
	release
	end

MtMoon_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE18_GET, MtMoon_Gym_EventScript_GymStatuePostVictory
	msgbox MtMoon_Gym_Text_GymStatue
	releaseall
	end

MtMoon_Gym_EventScript_GymStatuePostVictory::
	msgbox MtMoon_Gym_Text_GymStatuePlayerWon
	releaseall
	end

MtMoon_Gym_Text_CelesteIntro::
	.string "CELESTE: Welcome to the top of\n"
	.string "MT. MOON.\p"
	.string "On clear nights, the moonlight\n"
	.string "falls right on this spot.\p"
	.string "My FAIRY-type POKéMON draw their\n"
	.string "power from it!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

MtMoon_Gym_Text_CelesteDefeat::
	.string "Oh my!\n"
	.string "You shine even brighter than\l"
	.string "the moon!\p"
	.string "Here!\n"
	.string "Take the MOONBADGE!$"

MtMoon_Gym_Text_CelestePostBattle::
	.string "Come back on a clear night.\n"
	.string "The view from up here is\l"
	.string "magical.$"

MtMoon_Gym_Text_CelesteTakeThis::
	.string "The MOONBADGE shows that you've\n"
	.string "reached the very top.\p"
	.string "Ah, and take this, too!$"

MtMoon_Gym_Text_ReceivedReward::
	.string "{PLAYER} received a MOON STONE\n"
	.string "from CELESTE.$"

MtMoon_Gym_Text_CelesteExplainReward::
	.string "A MOON STONE makes certain\n"
	.string "POKéMON evolve.\p"
	.string "Try it on a CLEFAIRY!$"

MtMoon_Gym_Text_MakeSpaceForThis::
	.string "Your BAG is full!\n"
	.string "Make some room and come back.$"

MtMoon_Gym_Text_PixieIntro::
	.string "CLEFAIRY dance under the full\n"
	.string "moon up here!$"

MtMoon_Gym_Text_PixieDefeat::
	.string "The dance is over…$"

MtMoon_Gym_Text_PixiePostBattle::
	.string "They say CLEFAIRY came from the\n"
	.string "moon. I believe it!$"

MtMoon_Gym_Text_StellaIntro::
	.string "Listen to my POKéMON sing!\n"
	.string "You'll be fast asleep!$"

MtMoon_Gym_Text_StellaDefeat::
	.string "Wide awake…$"

MtMoon_Gym_Text_StellaPostBattle::
	.string "WIGGLYTUFF's fur is the softest\n"
	.string "thing in the world.$"

MtMoon_Gym_Text_MarigoldIntro::
	.string "My AZUMARILL can hear a pin\n"
	.string "drop from across the summit!$"

MtMoon_Gym_Text_MarigoldDefeat::
	.string "It didn't hear that coming…$"

MtMoon_Gym_Text_MarigoldPostBattle::
	.string "AZUMARILL's ears are amazing.\n"
	.string "And so cute!$"

MtMoon_Gym_Text_PosyIntro::
	.string "GRANBULL looks scary, but it's\n"
	.string "really a big softie!$"

MtMoon_Gym_Text_PosyDefeat::
	.string "Aww…$"

MtMoon_Gym_Text_PosyPostBattle::
	.string "GRANBULL is shy around new\n"
	.string "people. Just like me.$"

MtMoon_Gym_Text_DaisyIntro::
	.string "TOGETIC brings happiness to\n"
	.string "kind people. Are you kind?$"

MtMoon_Gym_Text_DaisyDefeat::
	.string "You must be very kind!$"

MtMoon_Gym_Text_DaisyPostBattle::
	.string "TOGEPI is full of joy.\n"
	.string "It never stops smiling!$"

MtMoon_Gym_Text_LuminaIntro::
	.string "CELESTE is waiting at the top.\n"
	.string "She sees everything!$"

MtMoon_Gym_Text_LuminaDefeat::
	.string "Go on, she's expecting you…$"

MtMoon_Gym_Text_LuminaPostBattle::
	.string "CELESTE's GARDEVOIR can see\n"
	.string "the future. Spooky!$"

MtMoon_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "CELESTE uses FAIRY-type POKéMON.\p"
	.string "POISON and STEEL moves hit them\n"
	.string "hard, and DRAGON moves can't\l"
	.string "touch them!$"

MtMoon_Gym_Text_GymGuyPostVictory::
	.string "You beat CELESTE?\n"
	.string "That's a dream come true!$"

MtMoon_Gym_Text_GymStatue::
	.string "MT. MOON POKéMON GYM\n"
	.string "LEADER: CELESTE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

MtMoon_Gym_Text_GymStatuePlayerWon::
	.string "MT. MOON POKéMON GYM\n"
	.string "LEADER: CELESTE\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"

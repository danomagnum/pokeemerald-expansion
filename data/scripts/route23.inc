Route23_EventScript_MissingBoulderBadge::
	msgbox Text_OnlySkilledTrainersAllowedThrough
	playse SE_BOO
	msgbox Text_CantLetYouPass
	release
	end

Route23_EventScript_MissingBadge::
	message Text_OnlyPassWithBadgeDontHaveYet
	waitmessage
	playse SE_BOO
	waitbuttonpress
	closemessage
	waitse
	release
	end

Route23_EventScript_AlreadyRecognizedBoulderBadge::
	message Text_OhThatsBadgeGoRightAhead
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	release
	end

Route23_EventScript_AlreadyRecognizedBadge::
	msgbox Text_OnlyPassWithBadgeOhGoAhead
	release
	end

@ Duplicate of the below, only used for Boulder Badge
Route22_NorthEntrance_EventScript_BadgeGuard::
	buffernumberstring STR_VAR_1, VAR_TEMP_1
	goto_if_ge VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1, Route23_EventScript_AlreadyRecognizedBoulderBadge
	specialvar VAR_RESULT, GetBadgeCount
	goto_if_eq VAR_TEMP_1, 1, Route23_EventScript_CheckFirstBadge
	goto_if_ge VAR_RESULT, VAR_TEMP_1, Route23_EventScript_RecognizeBadge
	goto Route23_EventScript_MissingBadge
	end

@ Guard N lets you pass with any N badges (out of all 18); guard 1 is the Route 22 gate
Route23_EventScript_CheckFirstBadge::
	goto_if_ge VAR_RESULT, 1, Route23_EventScript_RecognizeBoulderBadge
	goto Route23_EventScript_MissingBoulderBadge
	end

Route23_EventScript_BadgeGuard::
	buffernumberstring STR_VAR_1, VAR_TEMP_1
	goto_if_ge VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1, Route23_EventScript_AlreadyRecognizedBadge
	specialvar VAR_RESULT, GetBadgeCount
	goto_if_eq VAR_TEMP_1, 1, Route23_EventScript_CheckFirstBadge
	goto_if_ge VAR_RESULT, VAR_TEMP_1, Route23_EventScript_RecognizeBadge
	goto Route23_EventScript_MissingBadge
	end

Route23_EventScript_RecognizeBoulderBadge::
	message Text_OhThatsBadgeGoRightAhead
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	copyvar VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1
	release
	end

Route23_EventScript_RecognizeBadge::
	msgbox Text_OnlyPassWithBadgeOhGoAhead
	copyvar VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1
	release
	end

Route23_EventScript_BadgeGuardTrigger::
	textcolor NPC_TEXT_COLOR_MALE
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	buffernumberstring STR_VAR_1, VAR_TEMP_1
	specialvar VAR_RESULT, GetBadgeCount
	goto_if_eq VAR_TEMP_1, 1, Route23_EventScript_CheckFirstBadgeTrigger
	goto_if_ge VAR_RESULT, VAR_TEMP_1, Route23_EventScript_RecognizeBadgeTrigger
	goto Route23_EventScript_MissingBadgeTrigger
	end

Route23_EventScript_CheckFirstBadgeTrigger::
	goto_if_ge VAR_RESULT, 1, Route23_EventScript_RecognizeBoulderBadgeTrigger
	goto Route23_EventScript_MissingBoulderBadgeTrigger
	end

Route23_EventScript_MissingBoulderBadgeTrigger::
	msgbox Text_OnlySkilledTrainersAllowedThrough
	playse SE_BOO
	msgbox Text_CantLetYouPass
	closemessage
	applymovement LOCALID_PLAYER, Route23_Movement_WalkDown
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	releaseall
	end

Route23_EventScript_MissingBadgeTrigger::
	message Text_OnlyPassWithBadgeDontHaveYet
	waitmessage
	playse SE_BOO
	waitbuttonpress
	closemessage
	waitse
	applymovement LOCALID_PLAYER, Route23_Movement_WalkDown
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	releaseall
	end

Route23_EventScript_RecognizeBoulderBadgeTrigger::
	message Text_OhThatsBadgeGoRightAhead
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	copyvar VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1
	releaseall
	end

Route23_EventScript_RecognizeBadgeTrigger::
	msgbox Text_OnlyPassWithBadgeOhGoAhead
	copyvar VAR_MAP_SCENE_ROUTE23, VAR_TEMP_1
	releaseall
	end

Route23_Movement_WalkDown::
	walk_down
	step_end

Text_OnlySkilledTrainersAllowedThrough::
	.string "Only truly skilled TRAINERS are\n"
	.string "allowed through.\p"
	.string "You don't have a single BADGE\n"
	.string "yet!$"

Text_CantLetYouPass::
	.string "Rules are rules.\n"
	.string "I can't let you pass.$"

Text_OhThatsBadgeGoRightAhead::
	.string "Oh! That is a GYM BADGE!\n"
	.string "Go right ahead.$"

Text_OnlyPassWithBadgeDontHaveYet::
	.string "You can pass here only if you have\n"
	.string "{STR_VAR_1} GYM BADGES.\p"
	.string "You don't have {STR_VAR_1} BADGES\n"
	.string "yet.\p"
	.string "Any {STR_VAR_1} of KANTO's 18 GYMS will\n"
	.string "do. Come back when you have them!$"

Text_OnlyPassWithBadgeOhGoAhead::
	.string "You can pass here only if you have\n"
	.string "{STR_VAR_1} GYM BADGES.\p"
	.string "Oh! You have {STR_VAR_1} BADGES!{PAUSE_MUSIC}{PLAY_BGM}{MUS_LEVEL_UP}{PAUSE 0x60}{RESUME_MUSIC}\p"
	.string "Okay, then.\n"
	.string "Please, go right ahead.$"


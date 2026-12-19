@ Ferry pass seller in Vermilion City.
@ Buying a pass puts the Sevii story where the ferry needs it:
@ - Tri-Pass: as if Bill already took you to One Island and Celio gave you the pass
@   (VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F 1, Meteorite to deliver to Two Island).
@ - Rainbow Pass: as if Celio swapped it for the Ruby (that var 5); the Ruby errand is skipped.
@ Either way VAR_MAP_SCENE_CINNABAR_ISLAND goes to 4, so the islands' ferries can
@ take you back to Vermilion, and Bill's Cinnabar trip no longer happens.

.set PASS_SELLER_TRI_PRICE, 3000
.set PASS_SELLER_RAINBOW_PRICE, 10000

EventScript_PassSellerVermilion::
	lock
	faceplayer
	goto EventScript_PassSeller
	end

EventScript_PassSeller::
	checkitem ITEM_RAINBOW_PASS
	goto_if_eq VAR_RESULT, TRUE, EventScript_PassSellerHasAll
	msgbox Text_PassSellerHello
	checkitem ITEM_TRI_PASS
	goto_if_eq VAR_RESULT, TRUE, EventScript_PassSellerOfferRainbow
	showmoneybox 0, 0
	msgbox Text_PassSellerBuyTriPass, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EventScript_PassSellerBuyTriPass
	goto EventScript_PassSellerOfferRainbowMoneyShown
	end

EventScript_PassSellerOfferRainbow::
	showmoneybox 0, 0
EventScript_PassSellerOfferRainbowMoneyShown::
	msgbox Text_PassSellerBuyRainbowPass, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EventScript_PassSellerBuyRainbowPass
	hidemoneybox
	goto EventScript_PassSellerBye
	end

EventScript_PassSellerBuyTriPass::
	checkmoney PASS_SELLER_TRI_PRICE
	goto_if_eq VAR_RESULT, FALSE, EventScript_PassSellerNoMoney
	removemoney PASS_SELLER_TRI_PRICE
	updatemoneybox
	hidemoneybox
	giveitem_msg Text_PassSellerObtainedTriPass, ITEM_TRI_PASS, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_SYS_SEVII_MAP_123
	call EventScript_PassSellerSkipBillTrip
	goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 1, EventScript_PassSellerExplainTriPass
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 1
	checkitem ITEM_METEORITE
	call_if_eq VAR_RESULT, FALSE, EventScript_PassSellerGiveMeteorite
EventScript_PassSellerExplainTriPass::
	msgbox Text_PassSellerTriPassExplain
	goto EventScript_PassSellerBye
	end

EventScript_PassSellerGiveMeteorite::
	msgbox Text_PassSellerMeteorite
	giveitem_msg Text_PassSellerObtainedMeteorite, ITEM_METEORITE, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

EventScript_PassSellerBuyRainbowPass::
	checkmoney PASS_SELLER_RAINBOW_PRICE
	goto_if_eq VAR_RESULT, FALSE, EventScript_PassSellerNoMoney
	removemoney PASS_SELLER_RAINBOW_PRICE
	updatemoneybox
	hidemoneybox
	removeitem ITEM_TRI_PASS
	giveitem_msg Text_PassSellerObtainedRainbowPass, ITEM_RAINBOW_PASS, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_SYS_SEVII_MAP_123
	setflag FLAG_SYS_SEVII_MAP_4567
	call EventScript_PassSellerSkipBillTrip
	@ Skip the Lostelle / Ruby errands that come before the Rainbow Pass
	call_if_lt VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 3, EventScript_PassSellerSendBillHome
	call_if_lt VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, EventScript_PassSellerSetRainbowStage
	msgbox Text_PassSellerRainbowPassExplain
	goto EventScript_PassSellerBye
	end

EventScript_PassSellerSendBillHome::
	setflag FLAG_HIDE_ONE_ISLAND_POKECENTER_BILL
	clearflag FLAG_SYS_PC_STORAGE_DISABLED
	return

EventScript_PassSellerSetRainbowStage::
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5
	return

@ Bill's Cinnabar trip (and the scene when he brings you back) are no longer needed
EventScript_PassSellerSkipBillTrip::
	goto_if_ge VAR_MAP_SCENE_CINNABAR_ISLAND, 4, EventScript_PassSellerReturn
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND, 4
	setflag FLAG_HIDE_CINNABAR_BILL
	setflag FLAG_HIDE_CINNABAR_POKECENTER_BILL
	return

EventScript_PassSellerReturn::
	return

EventScript_PassSellerNoMoney::
	hidemoneybox
	msgbox Text_PassSellerNoMoney
	release
	end

EventScript_PassSellerHasAll::
	msgbox Text_PassSellerHasAll
	goto EventScript_PassSellerBye
	end

EventScript_PassSellerBye::
	msgbox Text_PassSellerBye
	release
	end

Text_PassSellerHello:
	.string "Hey! Want to see the SEVII ISLANDS?\n"
	.string "I sell SEAGALLOP ferry passes.$"

Text_PassSellerBuyTriPass:
	.string "A TRI-PASS gets you to ONE, TWO,\n"
	.string "and THREE ISLAND. ¥3000. Buy one?$"

Text_PassSellerBuyRainbowPass:
	.string "A RAINBOW PASS gets you to all\n"
	.string "seven islands. ¥10000. Buy one?$"

Text_PassSellerObtainedTriPass:
	.string "{PLAYER} obtained a TRI-PASS!$"

Text_PassSellerObtainedRainbowPass:
	.string "{PLAYER} obtained a RAINBOW PASS!$"

Text_PassSellerTriPassExplain:
	.string "Show it at the SEAGALLOP dock in\n"
	.string "VERMILION and you're on your way!$"

Text_PassSellerRainbowPassExplain:
	.string "Show it at the SEAGALLOP dock in\n"
	.string "VERMILION. Every island is open!$"

Text_PassSellerMeteorite:
	.string "Oh, and a fellow on TWO ISLAND\n"
	.string "ordered this. Could you take it?$"

Text_PassSellerObtainedMeteorite:
	.string "{PLAYER} received a METEORITE!$"

Text_PassSellerNoMoney:
	.string "Sorry, you don't have enough money.$"

Text_PassSellerHasAll:
	.string "You've got a RAINBOW PASS already.\n"
	.string "Enjoy the islands!$"

Text_PassSellerBye:
	.string "Come back if you want to sail!$"

FuchsiaCity_Mart_Frlg_MapScripts::
	.byte 0

FuchsiaCity_Mart_EventScript_CooltrainerF::
	msgbox FuchsiaCity_Mart_Text_DidYouTryXSpeed, MSGBOX_NPC
	end

FuchsiaCity_Mart_EventScript_Gentleman::
	msgbox FuchsiaCity_Mart_Text_DontTheyHaveSafariZonePennants, MSGBOX_NPC
	end

FuchsiaCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemartstandard
	msgbox gText_PleaseComeAgain
	release
	end

FuchsiaCity_Mart_EventScript_Clerk_2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart FuchsiaCity_Mart_Pokemart_Secondary
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
FuchsiaCity_Mart_Pokemart_Secondary:
    .2byte ITEM_CHILAN_BERRY
    .2byte ITEM_OCCA_BERRY
    .2byte ITEM_PASSHO_BERRY
    .2byte ITEM_WACAN_BERRY
    .2byte ITEM_RINDO_BERRY
    .2byte ITEM_YACHE_BERRY
    .2byte ITEM_CHOPLE_BERRY
    .2byte ITEM_KEBIA_BERRY
    .2byte ITEM_SHUCA_BERRY
    .2byte ITEM_COBA_BERRY
    .2byte ITEM_PAYAPA_BERRY
    .2byte ITEM_TANGA_BERRY
    .2byte ITEM_CHARTI_BERRY
    .2byte ITEM_KASIB_BERRY
    .2byte ITEM_HABAN_BERRY
    .2byte ITEM_COLBUR_BERRY
    .2byte ITEM_BABIRI_BERRY
    .2byte ITEM_ROSELI_BERRY
	pokemartlistend

FuchsiaCity_Mart_Text_DontTheyHaveSafariZonePennants::
	.string "Don't they have any pennants\n"
	.string "promoting the SAFARI ZONE?\p"
	.string "How about some paper lanterns?\n"
	.string "Aren't there even any calendars?$"

FuchsiaCity_Mart_Text_DidYouTryXSpeed::
	.string "Did you try X SPEED?\n"
	.string "It speeds up a POKéMON in battle.$"


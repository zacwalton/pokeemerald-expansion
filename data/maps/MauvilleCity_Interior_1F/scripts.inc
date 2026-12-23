MauvilleCity_Interior_1F_MapScripts::
	.byte 0

MauvilleCity_EventScript_MassageSign::
	msgbox MauvilleCity_Text_MassageSign, MSGBOX_SIGN
	end

MauvilleCity_Text_MassageSign:
	.string "MACHOKE MASSAGE\n"
	.string "“Massages for you and your Pokémon!”$"

MauvilleCity_EventScript_TanningSign::
	msgbox MauvilleCity_Text_TanningSign, MSGBOX_SIGN
	end

MauvilleCity_Text_TanningSign:
	.string "THE TANNING LOUNGE\n"
	.string "“Get beach ready!”$"

MauvilleCity_EventScript_HairSign::
	msgbox MauvilleCity_Text_HairSign, MSGBOX_SIGN
	end

MauvilleCity_Text_HairSign:
	.string "CUT 'N' COLOR\n"
	.string "“Mauville's boutique hair stylists!”$"

MauvilleCity_EventScript_RibbonSign::
	msgbox MauvilleCity_Text_RibbonSign, MSGBOX_SIGN
	end

MauvilleCity_Text_RibbonSign:
	.string "HOENN RIBBON CLUB\n"
	.string "“The most exclusive ribbons”$"

MauvilleCity_EventScript_DecorationSign::
	msgbox MauvilleCity_Text_DecorationSign, MSGBOX_SIGN
	end

MauvilleCity_Text_DecorationSign:
	.string "MAUVILLE DECORATIONS\n"
	.string "“One-stop Plush and Desk Shop!”$"

MauvilleCity_EventScript_DailyMassage::
	faceplayer
	goto_if_set FLAG_DAILY_MASSAGE, MauvilleCity_EventScript_DailyMassage_Busy
	showmoneybox 0, 0
	msgbox MauvilleCity_Text_DailyMassage, MSGBOX_YESNO
	goto MauvilleCity_EventScript_DailyMassagePrompt
	end

MauvilleCity_EventScript_DailyMassagePrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_DailyMassage_Accept
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DailyMassage_Decline
	closemessage
	releaseall
	end

MauvilleCity_EventScript_DailyMassage_Accept:
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_NotEnoughMoney
	msgbox MauvilleCity_Text_GroomWhichOne
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_NOTHING_CHOSEN, MauvilleCity_EventScript_DailyMassage_Decline
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, MauvilleCity_EventScript_CantGroomEgg
	playse SE_SHOP
	waitfanfare
	removemoney 1000
	updatemoneybox
	msgbox MauvilleCity_Text_DailyMassage_Begin, MSGBOX_DEFAULT
	waitmessage
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_BLACK
	special DailyMassageServices
	setflag FLAG_DAILY_MASSAGE
	special BufferMonNickname
	msgbox MauvilleCity_Text_ThereYouGoAllDone
	hidemoneybox
	release
	end

MauvilleCity_EventScript_DailyMassage_Decline:
	hidemoneybox
	msgbox MauvilleCity_Text_DailyMassage_Decline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_DailyMassage_Busy:
	msgbox MauvilleCity_Text_DailyMassage_Busy, MSGBOX_DEFAULT
	release
	end
	
MauvilleCity_Text_DailyMassage_Busy:
	.string "Hi, we're pretty busy today.\n"
	.string "Please come back tomorrow!$"
	
MauvilleCity_EventScript_NotEnoughMoney:
	hidemoneybox
	msgbox MauvilleCity_Text_NotEnoughMoney, MSGBOX_DEFAULT
	release
	end
	
MauvilleCity_Text_DailyMassage:
	.string "Hi, we're pretty busy today\p"
	.string "But I could probably squeeze you in\n"
	.string "for a quick massage.\p"
	.string "There's a flat fee of ¥1000 per massage.\n"
	.string "What do you say?$"
	
MauvilleCity_Text_DailyMassage_Decline:
	.string "You know where to find me\n"
	.string "if you change your mind!$"

MauvilleCity_Text_NotEnoughMoney:
	.string "Not enough money…$"
	
MauvilleCity_Text_GroomWhichOne::
	.string "Which Pokémon should I massage?$"
	
MauvilleCity_EventScript_CantGroomEgg::
	msgbox MauvilleCity_Text_CantGroomAnEgg
	release
	end
	
MauvilleCity_Text_CantGroomAnEgg::
	.string "Oh, sorry. I honestly can't\n"
	.string "massage an EGG.$"

MauvilleCity_Text_DailyMassage_Begin:
	.string "Please Lay back and relax…$"
	
MauvilleCity_Text_ThereYouGoAllDone:
	.string "Please come back soon!$"
	

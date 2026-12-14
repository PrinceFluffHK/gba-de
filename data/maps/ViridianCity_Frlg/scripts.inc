ViridianCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_OnTransition
	.byte 0

ViridianCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_SetOldManBlockingRoad
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_SetOldManStandingByRoad
	call_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_SetOldManNormal
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 0, ViridianCity_EventScript_TryUnlockGym
	end

ViridianCity_EventScript_SetOldManNormal::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	return

ViridianCity_EventScript_SetOldManStandingByRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 8
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_LOOK_AROUND
	return

ViridianCity_EventScript_SetOldManBlockingRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 11
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_FACE_DOWN
	return

ViridianCity_EventScript_TryUnlockGym::
	goto_if_unset FLAG_BADGE02_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE03_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE05_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_NopReturn
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1
	return

ViridianCity_EventScript_GymDoorLocked::
	lockall
	textcolor NPC_TEXT_COLOR_NEUTRAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox ViridianCity_Text_GymDoorsAreLocked
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_JumpDownLedge
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_JumpDownLedge::
	jump_2_down
	step_end

ViridianCity_EventScript_CitySign::
	msgbox ViridianCity_Text_CitySign, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips1::
	msgbox ViridianCity_Text_CatchMonsForEasierBattles, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips2::
	msgbox ViridianCity_Text_MovesLimitedByPP, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymSign::
	msgbox ViridianCity_Text_GymSign, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymDoor::
	msgbox ViridianCity_Text_GymDoorsAreLocked, MSGBOX_SIGN
	end

ViridianCity_EventScript_Boy::
	msgbox ViridianCity_Text_CanCarryMonsAnywhere, MSGBOX_NPC
	end

@ Other old man, not the tutorial old man
ViridianCity_EventScript_OldMan::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1, ViridianCity_EventScript_OldManGymLeaderReturned
	msgbox ViridianCity_Text_GymClosedWonderWhoLeaderIs
	closemessage
	applymovement LOCALID_VIRIDIAN_OLD_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_OldManGymLeaderReturned::
	msgbox ViridianCity_Text_ViridiansGymLeaderReturned
	release
	end

ViridianCity_EventScript_TutorialOldMan::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, ViridianCity_EventScript_AskIfTeachyTVHelpful
	goto_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_TutorialCompleted
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_TutorialStart
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_TutorialNotReady
	end

ViridianCity_EventScript_AskIfTeachyTVHelpful::
	msgbox ViridianCity_Text_HowsTeachyTVHelping, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_TeachyTVNotHelpful
	msgbox ViridianCity_Text_MyGrandsonOnTheShow
	release
	end

ViridianCity_EventScript_TeachyTVNotHelpful::
	msgbox ViridianCity_Text_TooBusyForTeachyTV
	release
	end

ViridianCity_EventScript_TutorialCompleted::
	msgbox ViridianCity_Text_WeakenMonsFirstToCatch
	release
	end

ViridianCity_EventScript_TutorialStart::
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

@ Unused
ViridianCity_EventScript_WatchToLearnBasics::
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	release
	end

@ Unused. Starts battle after the post battle text, which is odd.
ViridianCity_EventScript_TutorialUnused::
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	special StartOldManTutorialBattle
	waitstate
	release
	end

ViridianCity_EventScript_TutorialNotReady::
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	release
	end

ViridianCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox ViridianCity_Text_WantToKnowAboutCaterpillarMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_YoungsterExplainCaterpillars
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_YoungsterDeclineExplanation
	end

ViridianCity_EventScript_YoungsterExplainCaterpillars::
	msgbox ViridianCity_Text_ExplainCaterpieWeedle
	release
	end

ViridianCity_EventScript_YoungsterDeclineExplanation::
	msgbox ViridianCity_Text_OhOkayThen
	release
	end

ViridianCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_WomanRoadBlocked
	msgbox ViridianCity_Text_GoShoppingInPewterOccasionally
	release
	end

ViridianCity_EventScript_WomanRoadBlocked::
	msgbox ViridianCity_Text_GrandpaHasntHadCoffeeYet
	closemessage
	applymovement LOCALID_VIRIDIAN_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_DreamEaterTutor::
	goto EventScript_DreamEaterTutor
	end

ViridianCity_EventScript_RoadBlocked::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_WalkDown
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_WalkDown::
	walk_down
	step_end

ViridianCity_EventScript_TutorialTriggerLeft::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_TutorialTriggerRight::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_DoTutorialBattle::
	msgbox ViridianCity_Text_ShowYouHowToCatchMons
	giveitem ITEM_REPEL
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	giveitem ITEM_EXP_SHARE
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2
	return

ViridianCity_EventScript_Shroomish::
	lock
	faceplayer
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	goto_if_unset FLAG_MET_VIRIDIAN_CITY_SHROOMISH, ViridianCity_EventScript_Shroomish_Introduction
	goto_if_ne B_VAR_DIFFICULTY, DIFFICULTY_NORMAL, ViridianCity_EventScript_ShroomishWantToSetChallengeMode
	msgbox ViridianCity_Text_WantToSetStandardMode, MSGBOX_DEFAULT
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_ShroomishSetStandardMode
	msgbox ViridianCity_Text_WantToSetMasterMode, MSGBOX_DEFAULT
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_ShroomishSetMasterMode
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_ShroomishKeepMode
	end

ViridianCity_EventScript_Shroomish_Introduction::
	msgbox ViridianCity_Text_WantToEnableChallengeMode, MSGBOX_DEFAULT
	setflag FLAG_MET_VIRIDIAN_CITY_SHROOMISH
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_ShroomishSetChallengeMode
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_ShroomishKeepMode
	end

ViridianCity_EventScript_ShroomishSetStandardMode::
	msgbox ViridianCity_Text_WantToSetStandardMode, MSGBOX_DEFAULT
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_ShroomishKeepMode
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox ViridianCity_Text_EnabledStandardMode, MSGBOX_DEFAULT
	waitfanfare
	msgbox ViridianCity_Text_SwitchedDifficulty, MSGBOX_DEFAULT
	setdifficulty DIFFICULTY_EASY
	release
	end

ViridianCity_EventScript_ShroomishWantToSetChallengeMode::
	msgbox ViridianCity_Text_WantToSetChallengeMode, MSGBOX_DEFAULT
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_ShroomishKeepMode
	goto ViridianCity_EventScript_ShroomishSetChallengeMode
	end

ViridianCity_EventScript_ShroomishSetChallengeMode::
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox ViridianCity_Text_EnabledChallengeMode, MSGBOX_DEFAULT
	waitfanfare
	msgbox ViridianCity_Text_SwitchedDifficulty, MSGBOX_DEFAULT
	setdifficulty DIFFICULTY_NORMAL
	release
	end

ViridianCity_EventScript_ShroomishSetMasterMode::
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox ViridianCity_Text_EnabledMasterMode, MSGBOX_DEFAULT
	waitfanfare
	msgbox ViridianCity_Text_SwitchedDifficulty, MSGBOX_DEFAULT
	setdifficulty DIFFICULTY_HARD
	release
	end

ViridianCity_EventScript_ShroomishKeepMode::
	msgbox ViridianCity_Text_KeptCurrentMode, MSGBOX_DEFAULT
	release
	end

ViridianCity_Text_CanCarryMonsAnywhere::
	.string "Those POKé BALLS at your waist!\n"
	.string "You have POKéMON, don't you?\p"
	.string "It's great that you can carry and\n"
	.string "use POKéMON anytime, anywhere.$"

ViridianCity_Text_GymClosedWonderWhoLeaderIs::
	.string "This POKéMON GYM is always closed.\p"
	.string "I wonder who the LEADER is?$"

ViridianCity_Text_ViridiansGymLeaderReturned::
	.string "VIRIDIAN GYM's LEADER returned!$"

ViridianCity_Text_WantToKnowAboutCaterpillarMons::
	.string "You want to know about the two\n"
	.string "kinds of caterpillar POKéMON?$"

ViridianCity_Text_OhOkayThen::
	.string "Oh, okay then!$"

ViridianCity_Text_ExplainCaterpieWeedle::
	.string "CATERPIE has no poison,\n"
	.string "but WEEDLE does.\p"
	.string "Watch that your POKéMON aren't\n"
	.string "stabbed by WEEDLE's POISON STING.$"

ViridianCity_Text_GrandpaHasntHadCoffeeYet::
	.string "Oh, Grandpa!\n"
	.string "Don't be so mean!\p"
	.string "I'm so sorry.\n"
	.string "He hasn't had his coffee yet.$"

ViridianCity_Text_GoShoppingInPewterOccasionally::
	.string "I go shopping in PEWTER CITY\n"
	.string "occasionally.\p"
	.string "I have to take the winding trail in\n"
	.string "VIRIDIAN FOREST when I go.$"

ViridianCity_Text_ThisIsPrivateProperty::
	.string "I absolutely forbid you from\n"
	.string "going through here!\p"
	.string "This is private property!$"

ViridianCity_Text_ShowYouHowToCatchMons::
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "Hm?\n"
	.string "What is that red box you have?\p"
	.string "Ah, so you're working on your\n"
	.string "POKéDEX.\p"
	.string "Then let me give you a word of\n"
	.string "advice.\p"
	.string "Whenever you catch a POKéMON,\n"
	.string "the POKéDEX will show its STATS,\l"
	.string "EVOLUTIONS, and MOVES.\p"
	.string "Here, take this.$"

ViridianCity_Text_ThatWasEducationalTakeThis::
	.string "That will help you catch rare\n"
	.string "species by keeping lower-level\l"
	.string "POKéMON away.\p"
	.string "And here, take this, too.$"

ViridianCity_Text_WatchThatToLearnBasics::
	.string "If you give that HELD ITEM to\n"
	.string "to one of your POKéMON,\p"
	.string "it will gain experience in battle\n"
	.string "even if it never switches in.$"

ViridianCity_Text_WeakenMonsFirstToCatch::
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "But I made it too strong.\n"
	.string "It gave me a headache…\p"
	.string "Incidentally, are you filling your\n"
	.string "POKéDEX?\p"
	.string "At first, focus on weakening the\n"
	.string "POKéMON before trying to catch it.$"

ViridianCity_Text_HowsTeachyTVHelping::
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "But I made it too strong.\n"
	.string "It gave me a headache…\p"
	.string "Incidentally, is my old TEACHY TV\n"
	.string "helping you?$"

ViridianCity_Text_MyGrandsonOnTheShow::
	.string "Wahaha!\n"
	.string "It's my grandson on the show!\p"
	.string "Since he's the one doing the\n"
	.string "teaching, you're bound to learn.$"

ViridianCity_Text_TooBusyForTeachyTV::
	.string "Hm… You're too busy to not even\n"
	.string "have the time for TEACHY TV…\p"
	.string "Time is money, and neither should\n"
	.string "be ill spent…$"

ViridianCity_Text_CitySign::
	.string "VIRIDIAN CITY \n"
	.string "The Eternally Green Paradise$"

ViridianCity_Text_CatchMonsForEasierBattles::
	.string "TRAINER TIPS\p"
	.string "Catch POKéMON and expand your\n"
	.string "collection.\p"
	.string "The more you have, the easier it\n"
	.string "is to battle.$"

ViridianCity_Text_MovesLimitedByPP::
	.string "TRAINER TIPS\p"
	.string "The battle moves of POKéMON are\n"
	.string "limited by their POWER POINTS, PP.\p"
	.string "To replenish PP, rest your tired\n"
	.string "POKéMON at a POKéMON CENTER.$"

ViridianCity_Text_GymSign::
	.string "VIRIDIAN CITY POKéMON GYM$"

ViridianCity_Text_GymDoorsAreLocked::
	.string "VIRIDIAN GYM's doors are locked…$"

ViridianCity_Text_WantToSetStandardMode:
	.string "NAPPY: Hey, {PLAYER}! It's me,\n"
	.string "the SHROOMISH of CHALLENGE!\p"
	.string "You looking to switch\n"
	.string "to STANDARD MODE?$"

ViridianCity_Text_EnabledStandardMode:
	.string "STANDARD MODE was enabled.$"

ViridianCity_Text_WantToSetChallengeMode:
	.string "NAPPY: Hey, {PLAYER}! It's me,\n"
	.string "the SHROOMISH of CHALLENGE!\p"
	.string "You looking to switch\n"
	.string "to CHALLENGE MODE?$"

ViridianCity_Text_EnabledChallengeMode:
	.string "CHALLENGE MODE was enabled.$"

ViridianCity_Text_WantToSetMasterMode:
	.string "NAPPY: I see…\p"
	.string "Could that mean that you\n"
	.string "want to try MASTER MODE?\p"
	.string "In MASTER MODE, Bosses bring even\n"
	.string "more capable teams than before,\l"
	.string "and feed their teams VITAMINS.\p"
	.string "How about it, {PLAYER}?\p"
	.string "Want to take on EmDE's ultimate\n"
	.string "challenge: MASTER MODE?$"

ViridianCity_Text_EnabledMasterMode:
	.string "MASTER MODE was enabled.$"
	.string "Good luck! - Prince Fluff$"

ViridianCity_Text_SwitchedDifficulty:
	.string "NAPPY: I hope you find the\n"
	.string "CHALLENGE that you seek.\p"
	.string "I'll be here if you ever\n"
	.string "want to change it up!$"

ViridianCity_Text_KeptCurrentMode:
	.string "NAPPY: Understood! I hope that you\n"
	.string "found the CHALLENGE that you seek.$"

ViridianCity_Text_WantToEnableChallengeMode:
	.string "???: Oh hey there {PLAYER}!\p"
	.string "NAPPY: I'm NAPPY, I work as\n"
	.string "Prince Fluff's personal aide!\p"
	.string "I'm here to find out if you want\n"
	.string "to enable CHALLENGE MODE!\p"
	.string "The STANDARD MODE that we're on now\n"
	.string "can be pretty tough, to be sure…\p"
	.string "…but CHALLENGE MODE is specifically\n"
	.string "for those who want to put their\l"
	.string "team-building skills to the test.\p"
	.string "Starting with the first Gym Leader,\n"
	.string "BOSS trainers will bring extra\l"
	.string "party members and new movesets.\p"
	.string "So what do you think?\p"
	.string "Does CHALLENGE MODE\n"
	.string "sound right for you?$"

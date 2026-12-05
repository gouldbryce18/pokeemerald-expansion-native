@ Pokémon Universe: the trade-evolution NPC, one per region (docs/plans/emerald-legacy.md, "Trade
@ evolutions: the NPC"): Rustboro City, Cerulean City and Goldenrod City's Pokémon Centers. He
@ "trades" a Pokémon away and straight back, so a Pokémon that evolves by trading evolves; it stays
@ the player's. The check and the evolution are src/universe_trade_evolution.c.
Common_EventScript_TradeEvolutionNpc::
	lock
	faceplayer
	msgbox TradeEvolutionNpc_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TradeEvolutionNpc_EventScript_Declined
	getpartysize
	goto_if_eq VAR_RESULT, 0, TradeEvolutionNpc_EventScript_Declined
	msgbox TradeEvolutionNpc_Text_WhichOne, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, TradeEvolutionNpc_EventScript_Declined
	specialvar VAR_RESULT, TradeEvolutionNpc_Check
	goto_if_eq VAR_RESULT, TRADE_EVO_NPC_EVOLVES, TradeEvolutionNpc_EventScript_Evolve
	goto_if_eq VAR_RESULT, TRADE_EVO_NPC_NEEDS_PARTNER, TradeEvolutionNpc_EventScript_NeedsPartner
	goto_if_eq VAR_RESULT, TRADE_EVO_NPC_NEEDS_ITEM, TradeEvolutionNpc_EventScript_NeedsItem
	msgbox TradeEvolutionNpc_Text_WontEvolve, MSGBOX_DEFAULT
	release
	end

TradeEvolutionNpc_EventScript_Evolve::
	msgbox TradeEvolutionNpc_Text_HereWeGo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	callnative Script_TradeEvolutionNpc_Evolve @ waits for the evolution scene(s), as tryspecialevo does
	msgbox TradeEvolutionNpc_Text_ThereYouGo, MSGBOX_DEFAULT
	release
	end

TradeEvolutionNpc_EventScript_NeedsPartner::
	msgbox TradeEvolutionNpc_Text_NeedsPartner, MSGBOX_DEFAULT
	release
	end

TradeEvolutionNpc_EventScript_NeedsItem::
	msgbox TradeEvolutionNpc_Text_NeedsItem, MSGBOX_DEFAULT
	release
	end

TradeEvolutionNpc_EventScript_Declined::
	msgbox TradeEvolutionNpc_Text_Declined, MSGBOX_DEFAULT
	release
	end

TradeEvolutionNpc_Text_Intro:
	.string "I study POKéMON that evolve when\n"
	.string "they're traded.\p"
	.string "Got one? I'll trade with you and\n"
	.string "send it right back, evolved!\p"
	.string "It stays your POKéMON, of course.\n"
	.string "Want to give it a try?$"

TradeEvolutionNpc_Text_WhichOne:
	.string "Which POKéMON should I trade?$"

TradeEvolutionNpc_Text_HereWeGo:
	.string "Great! Off it goes…\n"
	.string "And right back to you!$"

TradeEvolutionNpc_Text_ThereYouGo:
	.string "There you go! Take good care\n"
	.string "of it.$"

TradeEvolutionNpc_Text_WontEvolve:
	.string "Hmm… {STR_VAR_2} won't evolve\n"
	.string "by trading.$"

TradeEvolutionNpc_Text_NeedsPartner:
	.string "Hmm… {STR_VAR_2} evolves only when\n"
	.string "it's traded for a {STR_VAR_1}.\p"
	.string "Bring a {STR_VAR_1} with you, and\n"
	.string "I'll trade them for each other!$"

TradeEvolutionNpc_Text_NeedsItem:
	.string "Hmm… {STR_VAR_2} could evolve by\n"
	.string "trading, but not like this.\p"
	.string "I think it needs to be holding\n"
	.string "something special when it's traded.$"

TradeEvolutionNpc_Text_Declined:
	.string "Come back if you have a POKéMON\n"
	.string "that evolves by trading!$"

/*
 * Copyright (C) 2006-2010 - Frictional Games
 *
 * This file is part of Penumbra Overture.
 *
 * Penumbra Overture is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Penumbra Overture is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Penumbra Overture.  If not, see <http://www.gnu.org/licenses/>.
 */
#include "TextFixes.h"

#include "resources/LanguageFile.h"

//-----------------------------------------------------------------------

// PenumbraRevival: typo fixes for the retail English text (English.lang).
// Each fix replaces one exact phrase in one entry, and only when that phrase
// occurs in the entry exactly once, so an edited, modded or already
// corrected language file is left as it is. Phrases are matched against the
// text as the engine stores it: [br] already turned into a newline, [uNNNN]
// into the character, and runs of whitespace collapsed to one space.
// Other languages are not touched.

namespace {

struct cTextFix
{
	const char *msCategory;
	const char *msEntry;
	const wchar_t *msFrom;
	const wchar_t *msTo;
};

const cTextFix gvEnglishFixes[] = {
	{ "Save", "Flashback03",
		L"Screaming begings,",
		L"Screaming begins," },
	{ "PersonalNotes", "01_13_B_mine_room_locked",
		L"in the way behind, the door",
		L"in the way behind the door" },
	{ "PersonalNotes", "01_13_B_need_code",
		L"leading to the Sector C",
		L"leading to Sector C" },
	{ "PersonalNotes", "01_15_locate_frozen_hand",
		L"John-Os remains",
		L"John-O's remains" },
	{ "Items", "BookGeneratorManualDesc",
		L"Thanks God",
		L"Thank God" },
	{ "Items", "SpiderNoteDesc",
		L"a mad man",
		L"a madman" },
	{ "Items", "LighterDesc",
		L"a zippo lighter",
		L"a Zippo lighter" },
	{ "Items", "GlowstickDesc",
		L"decent fall back",
		L"decent fallback" },
	{ "01_02_mine_entrance", "DescPlanks1",
		L"This hole's been boarded up a long time ago.",
		L"This hole was boarded up a long time ago." },
	{ "01_05_office", "EventUseKeyBrokenChest",
		L"a little to late",
		L"a little too late" },
	{ "Notes", "explosivebook",
		L"employed TNTs relative",
		L"employed TNT's relative" },
	{ "Notes", "explosivebook",
		L"inside a ships armour",
		L"inside a ship's armour" },
	{ "Notes", "explosivebook",
		L"Its incredible volatility make it",
		L"Its incredible volatility makes it" },
	{ "Notes", "strangearticle",
		L"naturally sewn into",
		L"naturally sown into" },
	{ "Notes", "spiderhater",
		L"It has been sometime since",
		L"It has been some time since" },
	{ "Notes", "greenland",
		L"cannot be held the civilised Inuit",
		L"cannot be held by the civilised Inuit" },
	{ "Notes", "xenoreport",
		L"The artifact emits",
		L"The artefact emits" },
	{ "Notes", "waterlog",
		L"if been given the chance",
		L"if given the chance" },
	{ "Notes", "rockworms",
		L"there's amost no way",
		L"there's almost no way" },
	{ "Notes", "newsclip3",
		L"the possiblity of",
		L"the possibility of" },
	{ "Notes", "spiderhater2",
		L"these creature's natural habitat",
		L"these creatures' natural habitat" },
	{ "Notes", "spiderhater3",
		L"diary entries -which",
		L"diary entries - which" },
	{ "01_06_workshop", "DescBattery",
		L"this was all setup.",
		L"this was all set up." },
	{ "MainMenu", "StartTip4",
		L"If image is still to dark / bright please gamma control in options.",
		L"If image is still too dark / bright, please use gamma control in options." },
	{ "MainMenu", "TipGraphicsTextureAnisotropy",
		L"with an high angle",
		L"with a high angle" },
	{ "MainMenu", "TipGraphicsTextureAnisotropy",
		L"Only noticable",
		L"Only noticeable" },
	{ "01_04_old_storage", "DescWeb",
		L"I think i can hear",
		L"I think I can hear" },
	{ "01_04_old_storage", "DescNails",
		L"Lot's of",
		L"Lots of" },
	{ "01_03_shafts", "DescStuff",
		L"Lot's of",
		L"Lots of" },
	{ "01_03_shafts", "TutorialSneak05",
		L"I'm a gonner.",
		L"I'm a goner." },
	{ "01_03_shafts", "EventNeedCode",
		L"further trial and errors.",
		L"further trial and error." },
	{ "01_07_lead_mine_shafts", "DescThing01",
		L"Lot's of",
		L"Lots of" },
	{ "01_09_generator_room", "DescGenerator",
		L"3.5 mega watts",
		L"3.5 megawatts" },
	{ "01_10_small_shaft", "EventFillFuel",
		L"'Drink you thirsty beast!'",
		L"'Drink, you thirsty beast!'" },
	{ "01_11_new_storage_room", "DescLocker",
		L"The paint's pealing",
		L"The paint's peeling" },
	{ "01_11_new_storage_room", "EventFoundKeyGas",
		L"gasoline tank is what Red was refering to.",
		L"gasoline tank are what Red was referring to." },
	{ "01_12_water_cave_tunnels", "DescEggs01",
		L"can't be mamallian",
		L"can't be mammalian" },
	{ "Radio", "Red 12.01",
		L"melt-in-your mouth",
		L"melt-in-your-mouth" },
	{ "Radio", "Red 16.02",
		L"has lead you here",
		L"has led you here" },
	{ "Radio", "Red 16.04",
		L"the life that has lead me",
		L"the life that has led me" },
	{ "01_18_mining_room", "KeyHoleWithKey",
		L"in the key hole.",
		L"in the keyhole." },
	{ "01_18_mining_room", "DescWall01",
		L"ultra violet ink. Definately",
		L"ultraviolet ink. Definitely" },
	{ "01_18_mining_room", "DescWall02",
		L"ultra violet ink. Definately",
		L"ultraviolet ink. Definitely" },
	{ "01_18_mining_room", "DescWall03",
		L"ultra violet ink. Definately",
		L"ultraviolet ink. Definitely" },
	{ "01_18_mining_room", "DescMicroscope",
		L"A 60's microscope.",
		L"A '60s microscope." },
	{ "01_18_mining_room", "DescVentEntrance01",
		L"To far up to reach",
		L"Too far up to reach" },
	{ "01_18_mining_room", "DescCartWinch",
		L"the same set up to this day.",
		L"the same setup to this day." },
	{ "01_18_mining_room", "DescGreenBlood",
		L"big enough to loose this much blood",
		L"big enough to lose this much blood" },
	{ "01_13_A_iron_mine", "DescBrokenDoor",
		L"like a steam roller.",
		L"like a steamroller." },
	{ "01_16_destroyed_shaft", "DescCavein",
		L"Another major cave in.",
		L"Another major cave-in." },
	{ "01_19_door_shaft", "DescRubble",
		L"This must be the cave in that",
		L"This must be the cave-in that" },
	{ "01_19_door_shaft", "DescRubble",
		L"from my Explosive's book.",
		L"from my explosives book." },
	{ "01_19_door_shaft", "DescTripod",
		L"a make shift chemical bomb",
		L"a makeshift chemical bomb" },
	{ "01_19_door_shaft", "DescRedShelf",
		L"He must have lead a life time of",
		L"He must have led a lifetime of" },
	{ "01_19_door_shaft", "EventPotionDone",
		L"when i move it",
		L"when I move it" },
	{ "01_14_refinery", "EngineArea",
		L"looks in tact.",
		L"looks intact." },
	{ "01_14_refinery", "DescGateOpen",
		L"a safety grill in",
		L"a safety grille in" },
	{ "01_20_base_entrance", "EventEnd",
		L"descended into the mine, was no more.",
		L"descended into the mine was no more." },
	{ "Intro", "02_03",
		L"in the eyes of the law been mine",
		L"in the eyes of the law, been mine" },
	{ "LoadTexts", "01_03_to_01_07",
		L"the chain of events that lead me",
		L"the chain of events that led me" },
	{ "StartUp", "Error_BadVertexShader03",
		L"serious affect on",
		L"serious effect on" },
	{ "ButtonNames", "DblQoute",
		L"DblQoute",
		L"DblQuote" },
	{ "ButtonNames", "RightBracket",
		L"RightAlt",
		L"RightBracket" },
	{ "Radio", "Red 15.01",
		L"my den of inequity",
		L"my den of iniquity" },
	{ "Radio", "Red 16.04",
		L"horrible as may be",
		L"horrible as it may be" },
	{ "Notes", "minersnote",
		L"Phased, but alright.",
		L"Dazed, but alright." },
	{ "Notes", "minersnote",
		L"any kind of word smith",
		L"any kind of wordsmith" },
	{ "Notes", "greenland",
		L"our people has seen",
		L"our people have seen" },
	{ "Notes", "greenland",
		L"the protestant priest",
		L"the Protestant priest" },
	{ "Notes", "greenland",
		L"ask the lord Jesus Christ",
		L"ask the Lord Jesus Christ" },
	{ "PersonalNotes", "01_07_beam_door",
		L"leading deeper into complex",
		L"leading deeper into the complex" },
	{ "Notes", "strangearticle",
		L"Few locals were conducive to interview",
		L"Few locals were amenable to interview" },
	{ "Notes", "explorersdiary",
		L"my soaked gortex",
		L"my soaked Gore-Tex" },
	{ "01_15_icecave", "DescHand",
		L"This gortex glove",
		L"This Gore-Tex glove" },
	{ "01_08_water_cave", "DescOfficerCap",
		L"made from play dough",
		L"made from Play-Doh" },
	{ "MainMenu", "CreditsText",
		L"Angel Script",
		L"AngelScript" },
	{ "ButtonNames", "LeftParent",
		L"LeftParent",
		L"LeftParen" },
	{ "ButtonNames", "RightParent",
		L"RightParent",
		L"RightParen" },
	{ "MainMenu", "TipGraphicsShaderQuality",
		L"May have impact on rendering,",
		L"May have impact on framerate," },
	{ "MainMenu", "TipGraphicsTextureQuality",
		L"(below 128)",
		L"(below 128 MB)" },
	{ "TEST", "EndDemo",
		L"I belive",
		L"I believe" },
};

}

//-----------------------------------------------------------------------

// PenumbraRevival: text for options we added, which no retail language file
// has. Added to whatever language is loaded (in English), only where the
// entry is missing, so a language file that has them wins.
struct cNewText
{
	const char *msCategory;
	const char *msEntry;
	const wchar_t *msText;
};

const cNewText gvNewTexts[] = {
	{ "MainMenu", "Rotate Object:", L"Rotate Object:" },
	{ "MainMenu", "Store Batteries:", L"Store Batteries:" },
	{ "MainMenu", "TipGameStoreBatteries",
		L"Keep batteries you pick up in the inventory and use them when you choose, instead of loading them into the flashlight straight away." },
};

void ApplyTextFixes(cResources *apResources, const tString &asLanguageFile)
{
	cLanguageFile *pLang = apResources->GetLanguageFile();
	if(pLang == NULL) return;

	const int lNewCount = (int)(sizeof(gvNewTexts) / sizeof(gvNewTexts[0]));
	int lAdded = 0;
	for(int i=0; i<lNewCount; ++i)
	{
		if(pLang->AddEntryIfMissing(gvNewTexts[i].msCategory, gvNewTexts[i].msEntry, gvNewTexts[i].msText))
			++lAdded;
	}
	Log(" Added %d of %d new text entries\n", lAdded, lNewCount);

	if(cString::ToLowerCase(cString::GetFileName(asLanguageFile)) != "english.lang") return;

	const int lCount = (int)(sizeof(gvEnglishFixes) / sizeof(gvEnglishFixes[0]));
	int lApplied = 0;
	for(int i=0; i<lCount; ++i)
	{
		const cTextFix &fix = gvEnglishFixes[i];
		cLanguageEntry *pEntry = pLang->GetEntry(fix.msCategory, fix.msEntry);
		if(pEntry == NULL) continue;

		const tWString sFrom = fix.msFrom;
		size_t lPos = pEntry->mwsText.find(sFrom);
		if(lPos == tWString::npos) continue;
		if(pEntry->mwsText.find(sFrom, lPos + 1) != tWString::npos) continue;

		pEntry->mwsText.replace(lPos, sFrom.size(), fix.msTo);
		++lApplied;
	}

	Log(" Applied %d of %d English text fixes\n", lApplied, lCount);
}

//-----------------------------------------------------------------------

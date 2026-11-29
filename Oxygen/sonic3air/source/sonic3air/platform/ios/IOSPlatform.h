/*
*	Part of the Oxygen Engine / Sonic 3 A.I.R. software distribution.
*	Copyright (C) 2017-2026 by Eukaryot
*
*	Published under the GNU GPLv3 open source software license, see license.txt
*	or https://www.gnu.org/licenses/gpl-3.0.en.html
*
*	iOS port additions (2026): app startup for iPhone / iPad.
*/

#pragma once

#if defined(PLATFORM_IOS)

namespace IOSPlatform
{
	// Called once at the very start of "main" (from main.cpp):
	//  - Starts "Documents/log.txt" (the previous one is kept as "log-previous.txt")
	//  - Creates "Documents/mods/" and "Documents/README.txt"
	//  - Looks for the ROM in Documents (case-insensitive) and tells the user what to do if it's missing
	//  - Sets the app data path to Documents and the working directory to the game data inside the app bundle
	//  -> Returns false if the app should quit right away (user chose to close it)
	bool startup();

	// Writes one line to Documents/log.txt (also used by the rmx logger and SDL log output)
	void writeLogLine(const char* text);
}

#endif

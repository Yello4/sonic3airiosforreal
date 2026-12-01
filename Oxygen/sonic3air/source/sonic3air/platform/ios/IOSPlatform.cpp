/*
*	Part of the Oxygen Engine / Sonic 3 A.I.R. software distribution.
*	Copyright (C) 2017-2026 by Eukaryot
*
*	Published under the GNU GPLv3 open source software license, see license.txt
*	or https://www.gnu.org/licenses/gpl-3.0.en.html
*
*	iOS port additions (2026): app startup for iPhone / iPad.
*	See IOSPlatform.h for an overview.
*
*	IOSPLATFORM_STANDALONE_TEST: Defined only by a desktop test harness that compiles this file on its own
*	(without the engine) to check the file handling logic; it is never defined in a real build.
*/

#if defined(IOSPLATFORM_STANDALONE_TEST)
	#include <SDL.h>
	#include <string>
	#include <vector>
	#define PLATFORM_IOS_STARTUP_CODE
#else
	#include "sonic3air/pch.h"
	#if defined(PLATFORM_IOS)
		#include "sonic3air/platform/ios/IOSPlatform.h"
		#include "oxygen/platform/PlatformFunctions.h"
		#include "sonic3air/version.inc"
		#define PLATFORM_IOS_STARTUP_CODE
	#endif
#endif


#if defined(PLATFORM_IOS_STARTUP_CODE)

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>


// Implemented in IOSPlatformObjC.mm (or by the test harness)
extern "C" bool ios_getDocumentsPath(char* buffer, size_t bufferSize);
extern "C" bool ios_getBundleResourcePath(char* buffer, size_t bufferSize);
extern "C" void ios_getDeviceInfo(char* buffer, size_t bufferSize);


namespace IOSPlatform
{
	void writeLogLine(const char* text);
}


namespace
{
	// The ROM name the game looks for (same as on desktop; it's the file name of the Steam version)
	static const char* ROM_FILENAME = "Sonic_Knuckles_wSonic3.bin";
	static const long  ROM_SIZE = 0x400000;		// 4 MB
	static const long  MAX_LOG_SIZE = 4 * 1024 * 1024;

	// Name of the app folder as shown in the Files app (= CFBundleDisplayName)
	static const char* FILES_APP_FOLDER = "On My iPhone > Sonic 3 A.I.R.";

	static const char* README_TEXT =
		"SONIC 3 A.I.R. FOR iPHONE / iPAD\n"
		"================================\n"
		"\n"
		"This folder is where the game keeps your stuff.\n"
		"You can see it in the Files app: On My iPhone > Sonic 3 A.I.R.\n"
		"\n"
		"1) THE GAME ROM (needed!)\n"
		"   Put your own Sonic 3 & Knuckles ROM in THIS folder, with this exact name:\n"
		"\n"
		"       Sonic_Knuckles_wSonic3.bin\n"
		"\n"
		"   It's about 4 MB. You get it from the Steam version of \"Sonic 3 & Knuckles\"\n"
		"   (SEGA Mega Drive & Genesis Classics), in its \"uncompressed ROMs\" folder.\n"
		"   The app does not come with the ROM, and it never downloads one.\n"
		"\n"
		"2) MODS (optional)\n"
		"   Put mod .zip files, or unzipped mod folders, into the \"mods\" folder.\n"
		"   Then turn them on in the game: Main menu > Mods.\n"
		"\n"
		"3) SETTINGS FILE (optional)\n"
		"   config.json is a copy of the game's settings file that you can edit.\n"
		"   \"StartPhase\": 0 = disclaimer, 1 = title screen, 2 = main menu.\n"
		"   Delete config.json to get the default one back next time you open the game.\n"
		"\n"
		"4) IF SOMETHING GOES WRONG\n"
		"   log.txt          = what happened the last time you played\n"
		"   log-previous.txt = the time before that\n"
		"   logfile.txt      = the game engine's own log\n"
		"   Send these files to whoever is helping you fix it.\n"
		"\n"
		"Your settings and saves (settings.json, storage, savestates) are also kept here.\n"
		"Don't delete them unless you want to start over.\n"
		"\n"
		"Sonic 3 A.I.R. is made by Eukaryot (https://sonic3air.org). Sonic the Hedgehog is (c) SEGA.\n";

	std::string gDocumentsPath;		// Without trailing slash
	FILE* gLogFile = nullptr;
	int gLogFileDescriptor = -1;
	long gLogSize = 0;
	bool gLogCapped = false;


	std::string toLower(std::string text)
	{
		std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return (char)std::tolower(c); });
		return text;
	}

	bool fileExists(const std::string& path)
	{
		struct stat st;
		return (stat(path.c_str(), &st) == 0) && S_ISREG(st.st_mode);
	}

	long getFileSize(const std::string& path)
	{
		struct stat st;
		if (stat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode))
			return -1;
		return (long)st.st_size;
	}

	bool directoryExists(const std::string& path)
	{
		struct stat st;
		return (stat(path.c_str(), &st) == 0) && S_ISDIR(st.st_mode);
	}

	std::vector<std::string> listFiles(const std::string& directory)
	{
		std::vector<std::string> result;
		DIR* dir = opendir(directory.c_str());
		if (nullptr == dir)
			return result;
		while (struct dirent* entry = readdir(dir))
		{
			const std::string name = entry->d_name;
			if (name == "." || name == "..")
				continue;
			if (fileExists(directory + "/" + name))
				result.push_back(name);
		}
		closedir(dir);
		std::sort(result.begin(), result.end());
		return result;
	}

	bool copyFile(const std::string& source, const std::string& destination)
	{
		FILE* in = fopen(source.c_str(), "rb");
		if (nullptr == in)
			return false;
		const std::string tempName = destination + ".copying";
		FILE* out = fopen(tempName.c_str(), "wb");
		if (nullptr == out)
		{
			fclose(in);
			return false;
		}
		char buffer[64 * 1024];
		bool success = true;
		while (true)
		{
			const size_t bytesRead = fread(buffer, 1, sizeof(buffer), in);
			if (bytesRead == 0)
				break;
			if (fwrite(buffer, 1, bytesRead, out) != bytesRead)
			{
				success = false;
				break;
			}
		}
		fclose(in);
		success = (fclose(out) == 0) && success;
		if (success)
			success = (rename(tempName.c_str(), destination.c_str()) == 0);
		if (!success)
			remove(tempName.c_str());
		return success;
	}

	bool writeTextFile(const std::string& path, const char* text)
	{
		FILE* file = fopen(path.c_str(), "wb");
		if (nullptr == file)
			return false;
		const size_t length = strlen(text);
		const bool success = (fwrite(text, 1, length, file) == length);
		return (fclose(file) == 0) && success;
	}

	std::string readTextFile(const std::string& path)
	{
		std::string result;
		FILE* file = fopen(path.c_str(), "rb");
		if (nullptr == file)
			return result;
		char buffer[4096];
		size_t bytesRead;
		while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0)
			result.append(buffer, bytesRead);
		fclose(file);
		return result;
	}

	void iosLog(const char* format, ...)
	{
		char buffer[2048];
		va_list args;
		va_start(args, format);
		vsnprintf(buffer, sizeof(buffer), format, args);
		va_end(args);
		IOSPlatform::writeLogLine(buffer);
	}


	// ----- Log file -----

	void startLogFile()
	{
		const std::string logPath = gDocumentsPath + "/log.txt";
		const std::string previousLogPath = gDocumentsPath + "/log-previous.txt";
		if (fileExists(logPath))
		{
			remove(previousLogPath.c_str());
			rename(logPath.c_str(), previousLogPath.c_str());
		}

		gLogFile = fopen(logPath.c_str(), "wb");
		if (nullptr != gLogFile)
		{
			gLogFileDescriptor = fileno(gLogFile);
		}
	}

	void writeCrashLine(const char* text)
	{
		// Only async-signal-safe calls in here
		if (gLogFileDescriptor >= 0)
		{
			const ssize_t ignored = write(gLogFileDescriptor, text, strlen(text));
			(void)ignored;
		}
	}

	void signalHandler(int signalNumber)
	{
		const char* name = "unknown signal";
		switch (signalNumber)
		{
			case SIGSEGV:  name = "SIGSEGV (bad memory access)";  break;
			case SIGBUS:   name = "SIGBUS (bad memory access)";   break;
			case SIGABRT:  name = "SIGABRT (abort)";              break;
			case SIGILL:   name = "SIGILL (illegal instruction)"; break;
			case SIGFPE:   name = "SIGFPE (math error)";          break;
		}
		writeCrashLine("\n*** CRASH: the app received ");
		writeCrashLine(name);
		writeCrashLine(" ***\n");

		// Let the system handle it as usual (so iOS also writes its own crash report)
		signal(signalNumber, SIG_DFL);
		raise(signalNumber);
	}

	void installCrashHandlers()
	{
		const int signals[] = { SIGSEGV, SIGBUS, SIGABRT, SIGILL, SIGFPE };
		for (int signalNumber : signals)
			signal(signalNumber, &signalHandler);
	}

	void SDLCALL sdlLogOutput(void* userdata, int category, SDL_LogPriority priority, const char* message)
	{
		(void)userdata;
		(void)priority;
		iosLog("[SDL %d] %s", category, message);
	}


	// ----- Documents folder content -----

	void createDocumentsContent()
	{
		const std::string modsPath = gDocumentsPath + "/mods";
		if (!directoryExists(modsPath))
		{
			const bool created = (mkdir(modsPath.c_str(), 0755) == 0);
			iosLog("Created mods folder: %s", created ? "yes" : "FAILED");
		}

		// Write the README.txt, unless it's already there with the same content
		const std::string readmePath = gDocumentsPath + "/README.txt";
		if (readTextFile(readmePath) != README_TEXT)
		{
			const bool written = writeTextFile(readmePath, README_TEXT);
			iosLog("Wrote README.txt: %s", written ? "yes" : "FAILED");
		}
	}


	// ----- ROM -----

	// Makes sure the ROM is at "Documents/Sonic_Knuckles_wSonic3.bin" if the user put it anywhere we can recognize
	//  -> Returns true if a ROM file (that is, a file with the right name or size) is in place now
	//  -> The actual check of the ROM content is done later by the engine
	bool prepareRomFile()
	{
		const std::string romPath = gDocumentsPath + "/" + ROM_FILENAME;
		const std::string romNameLower = toLower(ROM_FILENAME);

		// 1. Exactly the right name
		if (fileExists(romPath))
		{
			// Careful: on a case-insensitive file system, this is also true for a different spelling, so check the real name
			for (const std::string& name : listFiles(gDocumentsPath))
			{
				if (name == ROM_FILENAME)
				{
					iosLog("ROM found: %s (%ld bytes)", name.c_str(), getFileSize(romPath));
					return true;
				}
			}
		}

		// 2. The right name, but different upper / lower case letters (e.g. "sonic_knuckles_wsonic3.BIN")
		for (const std::string& name : listFiles(gDocumentsPath))
		{
			if (toLower(name) == romNameLower)
			{
				// Rename in two steps, so this works on case-insensitive file systems as well
				const std::string oldPath = gDocumentsPath + "/" + name;
				const std::string tempPath = romPath + ".renaming";
				const bool renamed = (rename(oldPath.c_str(), tempPath.c_str()) == 0) && (rename(tempPath.c_str(), romPath.c_str()) == 0);
				iosLog("ROM found as '%s', renamed to '%s': %s", name.c_str(), ROM_FILENAME, renamed ? "ok" : "FAILED");
				if (renamed)
					return true;
				if (fileExists(tempPath))
					rename(tempPath.c_str(), oldPath.c_str());
			}
		}

		// 3. Another .bin file of the right size, in Documents or (by mistake) in the mods folder
		//  -> Copied, not moved, so the user's file stays where it was
		const std::string folders[] = { gDocumentsPath, gDocumentsPath + "/mods" };
		for (const std::string& folder : folders)
		{
			std::vector<std::string> names = listFiles(folder);
			// Prefer names that look like the S3&K ROM
			std::stable_sort(names.begin(), names.end(), [](const std::string& a, const std::string& b)
			{
				return (toLower(a).find("knuckles") != std::string::npos) && (toLower(b).find("knuckles") == std::string::npos);
			});
			for (const std::string& name : names)
			{
				const std::string lower = toLower(name);
				if (lower.length() < 4 || lower.compare(lower.length() - 4, 4, ".bin") != 0)
					continue;
				const std::string path = folder + "/" + name;
				const long size = getFileSize(path);
				if (size != ROM_SIZE)
				{
					iosLog("Ignoring '%s' as ROM candidate: size is %ld bytes, expected %ld", path.c_str(), size, ROM_SIZE);
					continue;
				}
				const bool copied = copyFile(path, romPath);
				iosLog("ROM candidate '%s' copied to '%s': %s", path.c_str(), ROM_FILENAME, copied ? "ok" : "FAILED");
				if (copied)
					return true;
			}
		}

		iosLog("No ROM found in Documents");
		return false;
	}

	// Shows the "ROM missing" message until there is a ROM, or the user wants to close the app
	//  -> Returns false if the app should close
	bool waitForRom()
	{
		while (!prepareRomFile())
		{
			char text[1500];
			snprintf(text, sizeof(text),
				"Sonic 3 A.I.R. needs your own Sonic 3 & Knuckles ROM to play.\n\n"
				"1. Open the Files app.\n"
				"2. Go to: %s\n"
				"3. Put the file \"%s\" there (about 4 MB, from the Steam version of Sonic 3 & Knuckles).\n"
				"4. Come back here and tap \"Check again\".\n\n"
				"There is a README.txt in that folder with more help.",
				FILES_APP_FOLDER, ROM_FILENAME);

			const SDL_MessageBoxButtonData buttons[] =
			{
				{ SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Check again" },
				{ SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Close app" },
			};
			SDL_MessageBoxData messageBox = {};
			messageBox.flags = SDL_MESSAGEBOX_INFORMATION;
			messageBox.window = nullptr;
			messageBox.title = "ROM needed";
			messageBox.message = text;
			messageBox.numbuttons = SDL_arraysize(buttons);
			messageBox.buttons = buttons;

			int buttonId = -1;
			if (SDL_ShowMessageBox(&messageBox, &buttonId) < 0)
			{
				iosLog("Could not show the 'ROM needed' message: %s", SDL_GetError());
				return false;
			}
			if (buttonId != 1)
			{
				iosLog("User chose to close the app (no ROM)");
				return false;
			}
			iosLog("User chose to check for the ROM again");
		}
		return true;
	}

#if !defined(IOSPLATFORM_STANDALONE_TEST)
	// Forwards the engine's log output to log.txt
	class IOSLogFileLogger final : public rmx::LoggerBase
	{
	protected:
		void log(rmx::LogLevel logLevel, const std::string& string) override
		{
			if (logLevel == rmx::LogLevel::ERROR)
				IOSPlatform::writeLogLine(("ERROR: " + string).c_str());
			else if (logLevel == rmx::LogLevel::WARNING)
				IOSPlatform::writeLogLine(("WARNING: " + string).c_str());
			else
				IOSPlatform::writeLogLine(string.c_str());
		}
	};
#endif
}


namespace IOSPlatform
{
	void writeLogLine(const char* text)
	{
		if (nullptr == gLogFile)
			return;

		if (gLogSize > MAX_LOG_SIZE)
		{
			if (!gLogCapped)
			{
				fputs("(log.txt is full, further lines are left out)\n", gLogFile);
				fflush(gLogFile);
				gLogCapped = true;
			}
			return;
		}

		char timestamp[32];
		const time_t now = time(nullptr);
		struct tm localTime;
		localtime_r(&now, &localTime);
		strftime(timestamp, sizeof(timestamp), "[%H:%M:%S] ", &localTime);

		fputs(timestamp, gLogFile);
		fputs(text, gLogFile);
		fputc('\n', gLogFile);
		fflush(gLogFile);		// Flush every line, so nothing is lost when the app crashes
		gLogSize += (long)(strlen(timestamp) + strlen(text) + 1);
	}

	bool startup()
	{
		// Find the folders
		char buffer[1024];
		if (ios_getDocumentsPath(buffer, sizeof(buffer)))
			gDocumentsPath = buffer;
		std::string resourcePath;
		if (ios_getBundleResourcePath(buffer, sizeof(buffer)))
			resourcePath = buffer;

		// Start logging as early as possible
		if (!gDocumentsPath.empty())
		{
			startLogFile();
			installCrashHandlers();
		}
		SDL_LogSetOutputFunction(&sdlLogOutput, nullptr);

		{
			char timeString[64];
			const time_t now = time(nullptr);
			struct tm localTime;
			localtime_r(&now, &localTime);
			strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", &localTime);
			ios_getDeviceInfo(buffer, sizeof(buffer));
		#if defined(IOSPLATFORM_STANDALONE_TEST)
			iosLog("Sonic 3 A.I.R. iOS (standalone test), started %s", timeString);
		#else
			iosLog("Sonic 3 A.I.R. iOS, game version %s, started %s", BUILD_STRING, timeString);
		#endif
			iosLog("%s", buffer);
			iosLog("Documents: %s", gDocumentsPath.c_str());
			iosLog("App bundle resources: %s", resourcePath.c_str());
		}

		if (gDocumentsPath.empty())
		{
			// Should never happen, but better to say it clearly than to crash later on
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Sonic 3 A.I.R.", "Could not find the app's Documents folder. Please reinstall the app.", nullptr);
			return false;
		}

		// Prepare the Documents folder
		createDocumentsContent();

		// Game data in the app bundle (see build/_ios/CMakeLists.txt for the layout)
		//  -> The engine expects "data", "scripts" and "config.json" in the working directory, and its own data in "../oxygenengine/data"
		const std::string gameDataPath = resourcePath + "/gamedata/sonic3air";
		if (chdir(gameDataPath.c_str()) != 0)
		{
			iosLog("ERROR: Could not change the working directory to '%s'", gameDataPath.c_str());
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Sonic 3 A.I.R.", "The game data inside the app is missing. This app build is broken, please install a different build.", nullptr);
			return false;
		}
		iosLog("Game data folder: %s (data: %s, scripts: %s, engine data: %s)", gameDataPath.c_str(),
			 directoryExists("data") ? "ok" : "MISSING", directoryExists("scripts") ? "ok" : "MISSING", directoryExists("../oxygenengine/data") ? "ok" : "MISSING");

		// Put an editable copy of config.json into Documents on first launch
		//  -> The engine prefers "<app data>/config.json" over the bundled one (see EngineMain::loadConfigJson),
		//     so the user can change settings like "StartPhase" in the Files app. Delete it to get the defaults back.
		{
			const std::string userConfigPath = gDocumentsPath + "/config.json";
			if (readTextFile(userConfigPath).empty())
			{
				const std::string bundled = readTextFile("config.json");
				const bool written = !bundled.empty() && writeTextFile(userConfigPath, bundled.c_str());
				iosLog("Copied config.json to Documents: %s", written ? "yes" : "FAILED");
			}
			else
			{
				iosLog("Using config.json from Documents");
			}
		}

		// Check for the ROM
		if (!waitForRom())
			return false;

	#if !defined(IOSPLATFORM_STANDALONE_TEST)
		// Tell the engine where to keep settings, saves and mods
		PlatformFunctions::mExAppDataPath = String(gDocumentsPath.c_str()).toStdWString();

		// Engine log output also goes into log.txt
		rmx::Logging::addLogger(*new IOSLogFileLogger());
	#endif

		// SDL settings for iOS
		SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
		SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");		// Dim the home indicator, and require a second swipe to leave the app (avoids leaving by accident while playing)
		SDL_SetHint(SDL_HINT_IDLE_TIMER_DISABLED, "1");			// Don't let the screen turn off while playing with a controller
		SDL_SetHint(SDL_HINT_AUDIO_CATEGORY, "playback");		// AVAudioSessionCategoryPlayback: sound plays even with the silent switch on (like video apps and most games), other apps' music pauses; must be set before SDL audio init

		iosLog("iOS startup done, starting the engine");
		return true;
	}
}

#endif

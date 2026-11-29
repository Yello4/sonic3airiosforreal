/*
*	Part of the Oxygen Engine / Sonic 3 A.I.R. software distribution.
*	Copyright (C) 2017-2026 by Eukaryot
*
*	Published under the GNU GPLv3 open source software license, see license.txt
*	or https://www.gnu.org/licenses/gpl-3.0.en.html
*
*	iOS port additions (2026): small Objective-C helpers.
*	This file intentionally includes no engine headers, so that Objective-C and the engine's own macros never meet.
*/

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#include <sys/utsname.h>
#include <cstdio>
#include <cstring>
#include <string>


namespace
{
	std::string toStdString(NSString* string)
	{
		return (nil != string) ? std::string([string UTF8String]) : std::string();
	}
}


extern "C" bool ios_getDocumentsPath(char* buffer, size_t bufferSize)
{
	@autoreleasepool
	{
		NSArray<NSString*>* paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
		if (paths.count == 0)
			return false;
		const std::string path = toStdString(paths.firstObject);
		if (path.empty() || path.length() + 1 > bufferSize)
			return false;
		memcpy(buffer, path.c_str(), path.length() + 1);
		return true;
	}
}

extern "C" bool ios_getBundleResourcePath(char* buffer, size_t bufferSize)
{
	@autoreleasepool
	{
		const std::string path = toStdString([[NSBundle mainBundle] resourcePath]);
		if (path.empty() || path.length() + 1 > bufferSize)
			return false;
		memcpy(buffer, path.c_str(), path.length() + 1);
		return true;
	}
}

extern "C" void ios_getDeviceInfo(char* buffer, size_t bufferSize)
{
	@autoreleasepool
	{
		struct utsname systemInfo;
		uname(&systemInfo);
		UIDevice* device = [UIDevice currentDevice];
		NSDictionary* info = [[NSBundle mainBundle] infoDictionary];
		const std::string text = std::string("device=") + systemInfo.machine
			+ ", system=" + toStdString(device.systemName) + " " + toStdString(device.systemVersion)
			+ ", app=" + toStdString(info[@"CFBundleShortVersionString"]) + " (" + toStdString(info[@"CFBundleVersion"]) + ")"
			+ ", bundle=" + toStdString([[NSBundle mainBundle] bundleIdentifier]);
		snprintf(buffer, bufferSize, "%s", text.c_str());
	}
}

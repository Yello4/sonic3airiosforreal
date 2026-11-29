# Sonic 3 A.I.R. - iOS build (iPhone / iPad, arm64)
#
# Meant for CMake's Xcode generator, see "how-to-build.txt" in this folder and ".github/workflows/build-ios.yml".
#
#   cmake -S Oxygen/sonic3air/build/_ios -B build-ios -G Xcode \
#         -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0 \
#         -DSDL2_DIR=<SDL2 install prefix>/lib/cmake/SDL2
#
# SDL2 has to be built for iOS as a static library first (from "framework/external/sdl/SDL2", see how-to-build.txt).
#
# The game's own data (data, scripts, config.json and the Oxygen engine data) is copied into the app bundle:
#   Sonic3AIR.app/gamedata/sonic3air/{data,scripts,config.json}
#   Sonic3AIR.app/gamedata/oxygenengine/data
# The ROM is NOT part of the app. The user puts it into the app's Documents folder (visible in the Files app),
# which is also where settings, saves, mods and log.txt are kept.

cmake_minimum_required(VERSION 3.20)

project(Sonic3AIR_iOS C CXX OBJC OBJCXX)

if (NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
	message(FATAL_ERROR "This CMakeLists.txt is for iOS only, configure with -DCMAKE_SYSTEM_NAME=iOS")
endif()

if (NOT CMAKE_OSX_DEPLOYMENT_TARGET)
	set(CMAKE_OSX_DEPLOYMENT_TARGET 14.0)	# std::filesystem needs at least iOS 13
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(S3AIR_IOS_BUNDLE_ID "io.github.yello4.sonic3air" CACHE STRING "Bundle identifier of the iOS app")
set(S3AIR_IOS_VERSION "26.3.28" CACHE STRING "Version shown on iOS (CFBundleShortVersionString)")
set(S3AIR_IOS_BUILD_NUMBER "1" CACHE STRING "Build number (CFBundleVersion)")

get_filename_component(WORKSPACE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(S3AIR_DIR "${WORKSPACE_DIR}/Oxygen/sonic3air")
set(OXYGEN_DIR "${WORKSPACE_DIR}/Oxygen/oxygenengine")

add_definitions(-DIMGUI_IMPL_OPENGL_ES2)

# Keep the build log readable; these warnings are known and harmless for this code base
add_compile_options(-Wno-switch -Wno-deprecated-declarations -Wno-unused-function -Wno-shorten-64-to-32 -Wno-comma -Wno-documentation)


# SDL2 (static, built for iOS beforehand)
find_package(SDL2 CONFIG REQUIRED)
if (TARGET SDL2::SDL2-static)
	set(SDL2_TARGET SDL2::SDL2-static)
else()
	set(SDL2_TARGET SDL2::SDL2)
endif()


include_directories(${WORKSPACE_DIR}/framework/external/ogg-vorbis/libogg/include)
include_directories(${WORKSPACE_DIR}/framework/external/ogg-vorbis/libvorbis/include)
include_directories(${WORKSPACE_DIR}/framework/external/ogg-vorbis/libvorbis/lib)
include_directories(${WORKSPACE_DIR}/framework/external/zlib/zlib/contrib/minizip)
include_directories(${WORKSPACE_DIR}/framework/external/imgui/imgui)
include_directories(${WORKSPACE_DIR}/librmx/source)
include_directories(${WORKSPACE_DIR}/Oxygen/lemonscript/source)
include_directories(${OXYGEN_DIR}/source)
include_directories(${S3AIR_DIR}/source)
include_directories(${S3AIR_DIR}/source/external)


# ogg vorbis
file(GLOB OGGVORBIS_SOURCES ${WORKSPACE_DIR}/framework/external/ogg-vorbis/libogg/src/*.c
							${WORKSPACE_DIR}/framework/external/ogg-vorbis/libvorbis/lib/*.c)
add_library(oggvorbis STATIC ${OGGVORBIS_SOURCES})
target_compile_options(oggvorbis PRIVATE -w)

# minizip (zlib itself comes with the iOS SDK)
add_library(minizip STATIC ${WORKSPACE_DIR}/framework/external/zlib/zlib/contrib/minizip/ioapi.c
						   ${WORKSPACE_DIR}/framework/external/zlib/zlib/contrib/minizip/unzip.c
						   ${WORKSPACE_DIR}/framework/external/zlib/zlib/contrib/minizip/zip.c)
target_compile_options(minizip PRIVATE -w)
target_link_libraries(minizip z)

# imgui
file(GLOB IMGUI_SOURCES ${WORKSPACE_DIR}/framework/external/imgui/imgui/*.cpp
						${WORKSPACE_DIR}/framework/external/imgui/imgui/backends/imgui_impl_opengl3.cpp
						${WORKSPACE_DIR}/framework/external/imgui/imgui/backends/imgui_impl_sdl2.cpp)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_link_libraries(imgui ${SDL2_TARGET})

# rmxbase
file(GLOB_RECURSE RMXBASE_SOURCES ${WORKSPACE_DIR}/librmx/source/rmxbase/*.cpp)
add_library(rmxbase STATIC ${RMXBASE_SOURCES})
target_link_libraries(rmxbase z)

# rmxmedia
file(GLOB_RECURSE RMXMEDIA_SOURCES ${WORKSPACE_DIR}/librmx/source/rmxmedia/*.cpp)
add_library(rmxmedia STATIC ${RMXMEDIA_SOURCES})
target_link_libraries(rmxmedia rmxbase ${SDL2_TARGET})

# rmxext_oggvorbis
file(GLOB RMXEXT_OGGVORBIS_SOURCES ${WORKSPACE_DIR}/librmx/source/rmxext_oggvorbis/*.cpp)
add_library(rmxext_oggvorbis STATIC ${RMXEXT_OGGVORBIS_SOURCES})
target_link_libraries(rmxext_oggvorbis rmxmedia oggvorbis)

# lemonscript
file(GLOB_RECURSE LEMONSCRIPT_SOURCES ${WORKSPACE_DIR}/Oxygen/lemonscript/source/lemon/*.cpp)
add_library(lemonscript STATIC ${LEMONSCRIPT_SOURCES})
target_link_libraries(lemonscript rmxbase)

# oxygen_netcore
file(GLOB_RECURSE OXYGEN_NETCORE_SOURCES ${OXYGEN_DIR}/source/oxygen_netcore/*.cpp)
add_library(oxygen_netcore STATIC ${OXYGEN_NETCORE_SOURCES})
target_link_libraries(oxygen_netcore rmxbase)

# oxygen engine
file(GLOB_RECURSE OXYGEN_SOURCES ${OXYGEN_DIR}/source/oxygen/*.cpp)
add_library(oxygen STATIC ${OXYGEN_SOURCES})
target_link_libraries(oxygen minizip rmxmedia rmxext_oggvorbis lemonscript imgui oxygen_netcore)


# Sonic 3 A.I.R. app
file(GLOB_RECURSE SONIC3AIR_SOURCES ${S3AIR_DIR}/source/sonic3air/*.cpp)
set(SONIC3AIR_IOS_SOURCES ${S3AIR_DIR}/source/sonic3air/platform/ios/IOSPlatformObjC.mm)

set(IOS_APP_DIR "${S3AIR_DIR}/build/_xcode/sonic3air_iosApp")	# App icon & launch screen made for the iOS version by Sappharad
set(IOS_RESOURCES
	${IOS_APP_DIR}/Assets.xcassets
	${IOS_APP_DIR}/Base.lproj/LaunchScreen.storyboard
)

add_executable(Sonic3AIR MACOSX_BUNDLE ${SONIC3AIR_SOURCES} ${SONIC3AIR_IOS_SOURCES} ${IOS_RESOURCES})

target_link_libraries(Sonic3AIR oxygen)
if (TARGET SDL2::SDL2main)
	target_link_libraries(Sonic3AIR SDL2::SDL2main)
endif()
target_link_libraries(Sonic3AIR ${SDL2_TARGET})

# System frameworks (listed explicitly in case the SDL2 package doesn't carry them)
target_link_libraries(Sonic3AIR
	"-framework Foundation"
	"-framework UIKit"
	"-framework CoreGraphics"
	"-framework QuartzCore"
	"-framework OpenGLES"
	"-framework Metal"
	"-framework CoreVideo"
	"-framework CoreAudio"
	"-framework AudioToolbox"
	"-framework AVFoundation"
	"-framework CoreMotion"
	"-framework CoreHaptics"
	"-framework CoreBluetooth"
	"-framework GameController"
	iconv
	z
)

set_target_properties(Sonic3AIR PROPERTIES
	OUTPUT_NAME "Sonic3AIR"
	MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist"
	MACOSX_BUNDLE_GUI_IDENTIFIER "${S3AIR_IOS_BUNDLE_ID}"
	MACOSX_BUNDLE_SHORT_VERSION_STRING "${S3AIR_IOS_VERSION}"
	MACOSX_BUNDLE_BUNDLE_VERSION "${S3AIR_IOS_BUILD_NUMBER}"
	RESOURCE "${IOS_RESOURCES}"
	XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "${S3AIR_IOS_BUNDLE_ID}"
	XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
	XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET "${CMAKE_OSX_DEPLOYMENT_TARGET}"
	XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"
	XCODE_ATTRIBUTE_ENABLE_BITCODE "NO"
	XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
	XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
	XCODE_ATTRIBUTE_CODE_SIGNING_REQUIRED "NO"
	XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY ""
)


# Copy the game data into the app bundle after each build
#  -> Done as a build step instead of listing thousands of files as bundle resources
set(BUNDLE_GAMEDATA_DIR "$<TARGET_BUNDLE_DIR:Sonic3AIR>/gamedata")
add_custom_command(TARGET Sonic3AIR POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E remove_directory "${BUNDLE_GAMEDATA_DIR}"
	COMMAND ${CMAKE_COMMAND} -E make_directory "${BUNDLE_GAMEDATA_DIR}/sonic3air"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${S3AIR_DIR}/data" "${BUNDLE_GAMEDATA_DIR}/sonic3air/data"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${S3AIR_DIR}/scripts" "${BUNDLE_GAMEDATA_DIR}/sonic3air/scripts"
	COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/config.json" "${BUNDLE_GAMEDATA_DIR}/sonic3air/config.json"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${OXYGEN_DIR}/data" "${BUNDLE_GAMEDATA_DIR}/oxygenengine/data"
	COMMENT "Copying Sonic 3 A.I.R. game data (no ROM) into the app bundle"
	VERBATIM
)

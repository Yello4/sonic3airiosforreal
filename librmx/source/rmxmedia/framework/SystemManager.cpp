/*
*	rmx Library
*	Copyright (C) 2008-2026 by Eukaryot
*
*	Published under the GNU GPLv3 open source software license, see license.txt
*	or https://www.gnu.org/licenses/gpl-3.0.en.html
*/

#include "rmxmedia.h"

#if defined(PLATFORM_WINDOWS)
	#pragma warning(disable: 4005)	// Macro redefinition of APIENTRY

	#if defined(__GNUC__)
		#include <SDL2/SDL_syswm.h>
	#else
		#include <SDL/SDL_syswm.h>
	#endif

	#define WIN32_LEAN_AND_MEAN
	#include "CleanWindowsInclude.h"

#elif defined(PLATFORM_WEB)
	#include <emscripten.h>
	#include <emscripten/html5.h>

#endif


namespace rmx
{

	SystemManager::SystemManager()
	{
	}

	SystemManager::~SystemManager()
	{
	}

	bool SystemManager::initialize()
	{
		if (mInitialized)
			return true;

		// Initialize SDL video
		if (SDL_Init(SDL_INIT_VIDEO) < 0)
		{
			std::cout << "SDL_Init(SDL_INIT_VIDEO) failed with error: " << SDL_GetError() << "\n";
			return false;
		}

		mInitialized = true;
		return true;
	}

	void SystemManager::exit()
	{
		// Quit SDL
		SDL_Quit();
	}

	void SystemManager::checkSDLEvents()
	{
		// Handle events
		mInputContext.backupState();

		// Process SDL event queue
		SDL_Event evnt;
		while (SDL_PollEvent(&evnt))
		{
			switch (evnt.type)
			{
				case SDL_QUIT:
					quit();
					break;

				case SDL_WINDOWEVENT:
					if (evnt.window.event == SDL_WINDOWEVENT_RESIZED || evnt.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
						reshape(evnt.window.data1, evnt.window.data2);
					break;

				case SDL_KEYDOWN:
				case SDL_KEYUP:
					keyboard(evnt.key);
					break;

				case SDL_TEXTINPUT:
					textinput(evnt.text);
					break;

				case SDL_MOUSEBUTTONDOWN:
				case SDL_MOUSEBUTTONUP:
					mouse(evnt.button);
					break;

				case SDL_MOUSEWHEEL:
					mousewheel(evnt.wheel);
					break;

				case SDL_MOUSEMOTION:
				{
					Vec2i position(evnt.motion.x, evnt.motion.y);
					windowToScreenPosition(position);
					mInputContext.applyMousePos(position.x, position.y);
					break;
				}

			#if defined(PLATFORM_IOS)
				// iOS does not allow OpenGL calls in the background, and may kill the app there at any time
				case SDL_APP_WILLENTERBACKGROUND:
				case SDL_APP_DIDENTERBACKGROUND:
					setInBackground(true);
					break;

				case SDL_APP_DIDENTERFOREGROUND:
					setInBackground(false);
					break;
			#endif
			}

			mRoot.sdlEvent(evnt);
		}

		// Track changes since previous update
		mInputContext.refreshChangeFlags();
	}

	void SystemManager::reshape(int width, int height)
	{
		if (FTX::Video.valid())
			FTX::Video->reshape(width, height);
	}

	void SystemManager::keyboard(const SDL_KeyboardEvent& evnt)
	{
		KeyboardEvent ev;
		ev.key = evnt.keysym.sym;
		ev.scancode = evnt.keysym.scancode;
		ev.modifiers = evnt.keysym.mod;
		ev.state = (evnt.type == SDL_KEYDOWN);
		ev.repeat = (evnt.repeat != 0);
		mInputContext.applyEvent(ev);

		mCurrentEventConsumed = false;
		mRoot.keyboard(ev);
	}

	void SystemManager::textinput(const SDL_TextInputEvent& evnt)
	{
		TextInputEvent ev;
		ev.text = rmx::convertFromUTF8(evnt.text);

		mCurrentEventConsumed = false;
		mRoot.textinput(ev);
	}

	void SystemManager::mouse(const SDL_MouseButtonEvent& evnt)
	{
		// Mouse click
		if (evnt.button < 1 || evnt.button > 7)
			return;

		static const MouseButton buttonMap[3] = { MouseButton::Left, MouseButton::Middle, MouseButton::Right };
		MouseEvent ev;
		ev.button = (evnt.button <= 3) ? buttonMap[evnt.button-1] : (MouseButton)(evnt.button-3);
		ev.state = (evnt.type == SDL_MOUSEBUTTONDOWN);
		ev.position.set(evnt.x, evnt.y);
		windowToScreenPosition(ev.position);
		mInputContext.applyEvent(ev);

		mCurrentEventConsumed = false;
		mRoot.mouse(ev);
	}

	void SystemManager::windowToScreenPosition(Vec2i& position) const
	{
	#if defined(PLATFORM_IOS)
		// SDL mouse positions are in window coordinates (points on iOS), but the screen size can be in pixels (see "VideoManager::reshape")
		if (!FTX::Video.valid() || nullptr == FTX::Video->getMainWindow())
			return;

		int windowWidth = 0;
		int windowHeight = 0;
		SDL_GetWindowSize(FTX::Video->getMainWindow(), &windowWidth, &windowHeight);
		const Vec2i screenSize = FTX::Video->getScreenSize();
		if (windowWidth > 0 && windowHeight > 0 && (screenSize.x != windowWidth || screenSize.y != windowHeight))
		{
			position.x = position.x * screenSize.x / windowWidth;
			position.y = position.y * screenSize.y / windowHeight;
		}
	#endif
	}

	void SystemManager::mousewheel(const SDL_MouseWheelEvent& evnt)
	{
		// Mouse wheel
		mInputContext.applyMouseWheel(evnt.y);
	}

	void SystemManager::update()
	{
		// Update timing
		unsigned int oldTicks = mTicks;
		mTicks = SDL_GetTicks();
		mTimeDifference = (float)(mTicks - oldTicks) * 0.001f;
		mTotalTime += mTimeDifference;

		const float dt = clamp(mTimeDifference, 0.0001f, 1.0f);
		const float adaption = expf(-dt * 10.0f);
		mFrameRate = (1.0f / dt) * (1.0f - adaption) + mFrameRate * adaption;

		// Update root GuiBase instance
		mCurrentEventConsumed = false;
		mRoot.update(dt);
		++mFrameCounter;
	}

	void SystemManager::render()
	{
		// Perform rendering
		if (!FTX::Video.valid())
			return;
		if (!FTX::Video->isActive())
			return;

		mCurrentEventConsumed = false;
		FTX::Video->beginRendering();
		mRoot.render();
		FTX::Video->endRendering();
	}

	void SystemManager::run(GuiBase& app)
	{
		mRoot.addChild(app);
		run();
		mRoot.removeChild(app);
	}

	void SystemManager::setInBackground(bool inBackground)
	{
		if (mInBackground == inBackground)
			return;

		mInBackground = inBackground;

		// Pause audio output while in the background, resume afterwards
		if (FTX::Audio.valid())
			FTX::Audio->playAudio(!inBackground);
	}

	void SystemManager::mainLoop()
	{
		if (mInBackground)
		{
			// Only look for events (to notice the return to the foreground), but no update and especially no rendering
			checkSDLEvents();
			if (mInBackground)
			{
				// Don't busy-loop
				SDL_Delay(50);
				return;
			}

			// Back in the foreground: Don't count the time spent in the background
			mTicks = SDL_GetTicks();
		}

		mRoot.beginFrame();

		checkSDLEvents();
		if (!mInBackground)
		{
			update();
			render();
		}

		mRoot.endFrame();

#ifdef PLATFORM_WEB
		if (!mRunning)
		{
			emscripten_cancel_main_loop();
			EM_ASM(
				if(Module["onExit"])Module["onExit"]();
			);
		}
#endif
	}

	void loop_func(void* arg)
	{
		SystemManager* host = (SystemManager*)arg;
		host->mainLoop();
	}

	void SystemManager::run()
	{
		// Start
		mTicks = SDL_GetTicks();
		mRunning = true;

#ifdef PLATFORM_WEB
		emscripten_set_main_loop_arg(loop_func, (void*)this, 0, 1);
#else
		// Main loop
		while (mRunning)
		{
			mainLoop();
		}
#endif
	}

	void SystemManager::quit()
	{
		mRunning = false;
	}

	void SystemManager::warpMouse(int x, int y)
	{
		SDL_WarpMouseInWindow(FTX::Video->mMainWindow, x, y);
		mInputContext.applyMousePos(x, y);
	}

}

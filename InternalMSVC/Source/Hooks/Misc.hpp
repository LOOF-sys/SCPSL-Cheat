#pragma once

typedef HWND(WINAPI* fGetConsoleWindow)();

namespace Hooks {
	extern fGetConsoleWindow oGetConsoleWindow;

	HWND hkGetConsoleWindow();

	void HookMisc();
}
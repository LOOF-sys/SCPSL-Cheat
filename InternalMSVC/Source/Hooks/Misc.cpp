#include "../Source.hpp"

fGetConsoleWindow Hooks::oGetConsoleWindow = nullptr;

HWND Hooks::hkGetConsoleWindow() {
	return 0; // 0 aka no console
}

void Hooks::HookMisc() {
	if (!MH_CreateHook(GetConsoleWindow, hkGetConsoleWindow, (void**)&oGetConsoleWindow) != MH_OK) {
		logger->Error("[GetConsoleWindow]: Failed");
		RtlExitUserProcess(0); // Cant hide the console, so we quit
		return;
	}
}
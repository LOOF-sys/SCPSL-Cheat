#include "../Source.hpp"

fGetConsoleWindow Hooks::oGetConsoleWindow = nullptr;

HWND Hooks::hkGetConsoleWindow() {
	return 0; // 0 aka no console
}

bool Hooks::HookMisc() {
	if (MH_CreateHook(GetConsoleWindow, hkGetConsoleWindow, (void**)&oGetConsoleWindow) != MH_OK) {
#if !PRODUCTION
		logger->Error("[GetConsoleWindow]: Failed");
#else
		logger->Error("Err: 0x1");
#endif // !PRODUCTION

		RtlExitUserProcess(0); // Cant hide the console, so we quit
		return false;
	}
	if (MH_EnableHook(GetConsoleWindow) != MH_OK) {
#if !PRODUCTION
		logger->Error("[GetConsoleWindow]: enable failed");
#else
		logger->Error("Err: 0x2");
#endif // !PRODUCTION

		RtlExitUserProcess(0);
		return false;
	}

	return true;
}
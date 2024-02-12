#include "../Source.hpp"
#include "SpoofHelper.hpp"

fGetEnv Spoofer::oGetEnv = nullptr;
fWGetEnv Spoofer::oWGetEnv = nullptr;

char* hkGetEnv(const char* c) {
	void* rip = _ReturnAddress();
	MEMORY_BASIC_INFORMATION info{ 0 };
	char caller[MAX_PATH];

	VirtualQuery(rip, &info, sizeof(MEMORY_BASIC_INFORMATION));
	GetModuleBaseNameA(GetCurrentProcess(), (HMODULE)info.AllocationBase, caller, MAX_PATH);

	std::cout << caller << "+0x" << std::hex << ((DWORD64)rip - (DWORD64)info.AllocationBase) << " [0x" << std::hex << rip << "]: requested GetEnv with '" << c << "'" << std::endl;

	return Spoofer::oGetEnv(c);
}

wchar_t* hkWGetEnv(const wchar_t* c) {
	void* rip = _ReturnAddress();
	MEMORY_BASIC_INFORMATION info{ 0 };
	char caller[MAX_PATH];

	VirtualQuery(rip, &info, sizeof(MEMORY_BASIC_INFORMATION));
	GetModuleBaseNameA(GetCurrentProcess(), (HMODULE)info.AllocationBase, caller, MAX_PATH);

	std::wcout << caller << L"+0x" << std::hex << ((DWORD64)rip - (DWORD64)info.AllocationBase) << L" [0x" << std::hex << rip << L"]: requested GetEnv with '" << c << L"'" << std::endl;

	return Spoofer::oWGetEnv(c);
}

void Spoofer::Test() {
#if !PRODUCTION

	if (MH_CreateHook(getenv, hkGetEnv, (void**)&oGetEnv) != MH_OK) {
		logger->Error("[SPT]: GetEnv failed");
		return;
	}

	if (MH_EnableHook(getenv) != MH_OK) {
		logger->Error("[SPT]: GetEnv enable failed");
		return;
	}

	if (MH_CreateHook(_wgetenv, hkWGetEnv, (void**)&oWGetEnv) != MH_OK) {
		logger->Error("[SPT]: WGetEnv failed");
		return;
	}

	if (MH_EnableHook(_wgetenv) != MH_OK) {
		logger->Error("[SPT]: WGetEnv enable failed");
		return;
	}

	logger->Info("[SPT]: Success");

#endif // !PRODUCTION
}
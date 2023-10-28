#include "../Source.hpp"

/*__forceinline void _ReadFile(BOOL result, HANDLE file, void* buff, DWORD len, DWORD* read, LPOVERLAPPED ov) {
	HANDLE h = GetCurrentThread();
	CONTEXT ctx = {};
	ctx.ContextFlags = CONTEXT_ALL;
	if (!NtGetContextThread(h, &ctx)) {
		logger->Error("[ReadFile]: Failed to get context");
		return;
	}

	
}*/

fReadFile Hooks::oReadFile = nullptr;

bool acLoaded = false;
HMODULE acMdl = 0;
BOOL Hooks::hkReadFile(HANDLE file, void* buffer, DWORD len, DWORD* read, LPOVERLAPPED ov) {
	BOOL res = oReadFile(file, buffer, len, read, ov);
	//_ReadFile(res, file, buffer, len, read, ov);

	if (acLoaded || (acMdl = Functions::GetModuleHandleA("SL-AC.dll")) != 0) {
		acLoaded = true;
		uint64_t retAddr = (uint64_t)_ReturnAddress();
		_MEMORY_BASIC_INFORMATION info = {};
		VirtualQuery((void*)retAddr, &info, sizeof(_MEMORY_BASIC_INFORMATION));
		if ((void*)acMdl != info.AllocationBase)
			return res;
		
		std::ostringstream ss;
		ss << "[RF] Ret(" << (res == TRUE ? "True" : "False") << "): " << std::endl;
		ss << "\tSize: 0x" << std::hex << len << std::endl;
		ss << "\tRA: 0x" << std::hex << retAddr << std::endl;

		logger->Log(ss.str().c_str());
	}

	return res;
}
#include "../Source.hpp"

extern "C" void DebugException();

size_t Functions::strlen(char* str, size_t max) {
	if (!str)
		return 0;

	for (size_t i = 0; i < max; i++)
		if (!str[i])
			return i;

	return max;
}
size_t Functions::wstrlen(wchar_t* str, size_t max) {
	if (!str)
		return 0;

	for (size_t i = 0; i < max; i++)
		if (!str[i])
			return i;

	return max;
}

//TODO:
wchar_t* Functions::FixTMProText(Il2CppWrapString* str, uint32_t* len) {
	if (!len)
		return nullptr;

	*len = str->len;
	return &str->chars;
}

struct BeepData {
	DWORD freq;
	DWORD dur;
};
void BeepWrap(BeepData* data) {
	Beep(data->freq, data->dur);
	delete data;
}
void Functions::BeepAsync(DWORD freq, DWORD dur) {
	BeepData* data = new BeepData();
	data->freq = freq;
	data->dur = dur;
	CreateThread(0, 0, (LPTHREAD_START_ROUTINE)BeepWrap, data, 0, 0);
}

char* Functions::WideToNarrow(wchar_t* str) {
	size_t len = f_wstrlen(str);
	if (!len)
		return nullptr;

	char* narrow = new char[len + 1];
	memset(narrow, 0, len + 1);
	for (size_t i = 0; i < len; i++)
		narrow[i] = (char)str[i];

	return narrow;
}
wchar_t* Functions::NarrowToWide(char* str) {
	size_t len = f_strlen(str);
	if (!len)
		return nullptr;

	wchar_t* wide = new wchar_t[len + 1];
	memset(wide, 0, sizeof(wchar_t) * (len + 1));
	for (size_t i = 0; i < len; i++)
		wide[i] = (wchar_t)str[i];

	return wide;
}

HMODULE Functions::GetModuleHandleW(const wchar_t* mdl) {
	auto __TEB = (TEB*)__readgsqword(0x30);
	auto __PEB = __TEB->ProcessEnvironmentBlock;
	auto _LDR_DATA = __PEB->Ldr;

	// https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulehandlew
	if (!mdl || !mdl[0])
		return (HMODULE)__PEB->ImageBaseAddress; // Should return exe's base

	for (PLIST_ENTRY list = _LDR_DATA->InLoadOrderModuleList.Flink; list != &_LDR_DATA->InLoadOrderModuleList; list = list->Flink) {
		auto _mdl = (LDR_DATA_TABLE_ENTRY*)list;
		if (!_wcsicmp(_mdl->BaseDllName.Buffer, mdl))
			return (HMODULE)_mdl->DllBase;
	}

	return (HMODULE)0;
}
HMODULE Functions::GetModuleHandleA(const char* mdl) {
	wchar_t* wide = NarrowToWide((char*)mdl);
	HMODULE hMod = Functions::GetModuleHandleW(wide);
	delete[] wide;

	return hMod;
}

void* Functions::GetProcAddress(HMODULE mdl, const char* procName) {
	char* baseAddr = (char*)mdl;

	IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)mdl;
	IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)(baseAddr + dosHeader->e_lfanew);
	IMAGE_OPTIONAL_HEADER* optional = &ntHeaders->OptionalHeader;
	IMAGE_DATA_DIRECTORY* dataDir = (IMAGE_DATA_DIRECTORY*)(&optional->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT]);
	IMAGE_EXPORT_DIRECTORY* exports = (IMAGE_EXPORT_DIRECTORY*)(baseAddr + dataDir->VirtualAddress);

	void** functions = (void**)(baseAddr + exports->AddressOfFunctions);
	WORD* ords = (WORD*)(baseAddr + exports->AddressOfNameOrdinals);
	ULONG* names = (ULONG*)(baseAddr + exports->AddressOfNames);

	if (((DWORD_PTR)procName >> 16) == 0) {
		WORD ord = LOWORD(procName);
		DWORD base = exports->Base;

		if (ord < base || ord >= base + exports->NumberOfFunctions)
			return nullptr;

		return (void*)(baseAddr + (DWORD_PTR)functions[ord - base]);
	}
	else {
		for (DWORD i = 0; i < exports->NumberOfNames; i++) {
			char* name = (char*)(baseAddr + (DWORD_PTR)names[i]);
			if (!strcmp(procName, name))
				return (void*)(baseAddr + ((ULONG*)(baseAddr + exports->AddressOfFunctions))[ords[i]]);
		}
	}

	return nullptr;

	/*auto mdlBase = (BYTE*)mdl;
	auto dosHeader = (IMAGE_DOS_HEADER*)mdlBase;
	auto ntHeaders = (IMAGE_NT_HEADERS*)(mdlBase + dosHeader->e_lfanew);
	auto exports = (IMAGE_EXPORT_DIRECTORY*)(mdlBase + (uintptr_t)ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	auto funcTable = (uint32_t*)(mdlBase + exports->AddressOfFunctions);
	auto funcNames = (uint32_t*)(mdlBase + exports->AddressOfNames);
	auto funcOrds = (uint32_t*)(mdlBase + exports->AddressOfNameOrdinals);

	for (uint32_t i = 0; i < exports->NumberOfFunctions; i++) {
		const char* name = (const char*)(mdlBase + funcNames[i]);
		if (!name)
			continue;

		if (!strcmp(name, procName))
			return (void*)(mdlBase + funcTable[funcOrds[i]]);
	}

	return nullptr;*/
}

const char* Functions::BoolToStr(BOOL b) {
	return (b == 1 ? "True" : "False");
}

__declspec(noinline) void Functions::ThrowDebugException(const char* reason, uintptr_t indicator) {
	DebugException();
}
__declspec(noinline) void Functions::DebugInformation(const char* message) {
	return;
}

#pragma region VEH

bool m_bIsLocationSet = false;
const char* m_strLocation = nullptr;
LONG VEHFunc(_EXCEPTION_POINTERS* ex) {
	CONTEXT* ctx = ex->ContextRecord;

	MEMORY_BASIC_INFORMATION info{ 0 };
	char crashPoint[MAX_PATH];

	VirtualQuery((void*)ctx->Rip, &info, sizeof(MEMORY_BASIC_INFORMATION));
	GetModuleBaseNameA(GetCurrentProcess(), (HMODULE)info.AllocationBase, crashPoint, MAX_PATH);

	std::ostringstream ss;
	ss << "Exception at: " << (m_bIsLocationSet ? m_strLocation : "Unknown") << std::endl;
	ss << "RIP: " << crashPoint << "+0x" << std::hex << (ctx->Rip - (DWORD64)info.AllocationBase) << " [0x" << std::hex << ctx->Rip << "]" << std::endl;
	//ss << "RIP: 0x" << std::hex << ctx->Rip << " (" << crashPoint << ")" << std::endl;
	ss << "RSI: 0x" << std::hex << ctx->Rsi << std::endl;
	ss << "RAX: 0x" << std::hex << ctx->Rax << std::endl;
	ss << "RBX: 0x" << std::hex << ctx->Rbx << std::endl;
	ss << "RCX: 0x" << std::hex << ctx->Rcx << std::endl;
	ss << "RDX: 0x" << std::hex << ctx->Rdx << std::endl;
	ss << "RSP: 0x" << std::hex << ctx->Rsp << std::endl;
	ss << "RDI: 0x" << std::hex << ctx->Rdi << std::endl;
	ss << "RBP: 0x" << std::hex << ctx->Rbp << std::endl;
	ss << "Code: 0x" << std::hex << ex->ExceptionRecord->ExceptionCode << std::endl;

	logger->Error(ss.str().c_str());

	return EXCEPTION_CONTINUE_SEARCH;
}

void* vehHandle = nullptr;
void Functions::RegisterVEH() {
	vehHandle = AddVectoredExceptionHandler(0xff, VEHFunc);
}
void Functions::UnregisterVEH() {
	if (!vehHandle)
		return;

	RemoveVectoredExceptionHandler(vehHandle);
}

void Functions::SetVEHLocation(const char* loc) {
	m_bIsLocationSet = true;
	m_strLocation = loc;
}
void Functions::RemoveLastVEHLocation() {
	m_bIsLocationSet = false;
}

#pragma endregion

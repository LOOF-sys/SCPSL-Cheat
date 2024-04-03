#pragma once

namespace Functions {
	size_t strlen(char* str, size_t max_len = MAX_ADDRESS_SPACE);
	size_t wstrlen(wchar_t* str, size_t max_len = MAX_ADDRESS_SPACE);

	//TODO:
	wchar_t* FixTMProText(Il2CppWrapString* str, uint32_t* len);

	void BeepAsync(DWORD freq, DWORD dur);

	// These need to be deleted/free manually
	char* WideToNarrow(wchar_t* str);
	wchar_t* NarrowToWide(char* str);

	HMODULE GetModuleHandleW(const wchar_t* mdl);
	HMODULE GetModuleHandleA(const char* mdl); // Just converts char to wchar and call GMHW

	void* GetProcAddress(HMODULE mdl, const char* procName);

	const char* BoolToStr(BOOL b);

	__declspec(noinline) void ThrowDebugException(const char* reason, uintptr_t indicator);
	__declspec(noinline) void DebugInformation(const char* message);

	void RegisterVEH();
	void UnregisterVEH();

	void SetVEHLocation(const char* loc);
	void RemoveLastVEHLocation();
}

// Adding definitions so you dont need to type out Functions:: every time
// cause that would make the line even longer
#define f_strlen(str) Functions::strlen((char*)str)
#define f_wstrlen(str) Functions::wstrlen((wchar_t*)str)
#define BoolToString(b) Functions::BoolToStr((BOOL)b)
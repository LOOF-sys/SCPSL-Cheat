#include "..\ntdll.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <vector>
#include <thread>

namespace Functions
{
	void ThrowDebugException(LPCSTR Reason, uintptr_t Indicator);
	void DebugInformation(LPCSTR Message);
	void ExitProcess();
	void InitalizeFunctions(PVOID BaseAddress);
	bool CreateHook(PVOID Target, PVOID Detour, void** OriginalFunction);
	bool CreateHookAndEnable(PVOID Target, PVOID Detour, void** OriginalFunction);
	bool EnableHooks();
	void mbstowcs(wchar_t* Destination, const char* Source, uintptr_t length);
	void wcstombs(char* Destination, wchar_t* Source, uintptr_t length);
	uintptr_t wstrlen(wchar_t* string);
	uintptr_t strlen(const char* string);
	HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
	NTSTATUS NtCreateFile(PHANDLE FileHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes, PIO_STATUS_BLOCK IoStatusBlock, PLARGE_INTEGER AllocationSize, ULONG FileAttributes, ULONG ShareAccess, ULONG CreateDisposition, ULONG CreateOptions, PVOID EaBuffer, ULONG EaLength);
	NTSTATUS NtSetInformationProcess(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength);
	HMODULE GetModuleHandleA(LPCSTR ModuleName);
	HMODULE GetModuleHandleW(LPCWSTR ModuleName);
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);
	LPCSTR BoolToString(bool Value);
	BOOL VirtualFree(PVOID Address, uint64_t Size, DWORD FreeType);
	PVOID VirtualAlloc(PVOID Address, uint64_t Size, DWORD AllocationType, DWORD Protection);

	template <typename AutoType>
	__forceinline void ReformatVector(std::vector<AutoType>& Vector, uint64_t MaxSize)
	{
		if (Vector.size() <= MaxSize) return;
		std::vector<AutoType> OldVector = Vector;
		uint64_t Size = Vector.size(); Vector.clear();
		for (uint64_t i = (Size - MaxSize) + 1; i < OldVector.size(); i++)
		{
			Vector.push_back(OldVector[i]);
		}
		OldVector.clear();
	}
	__forceinline void SetInstrumentationCallback(PVOID Function)
	{
		PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION Callback = {};
		Callback.Callback = Function;
		Functions::NtSetInformationProcess(NtCurrentProcess, (PROCESSINFOCLASS)0x28, &Callback, sizeof(Callback));
	}
}

__forceinline PVOID SecureAlloc(uint64_t Size, DWORD Protection)
{
	return Functions::VirtualAlloc(nullptr, Size, MEM_COMMIT | MEM_RESERVE, Protection);
}

__forceinline bool SecureFree(PVOID Address)
{
	return Functions::VirtualFree(Address, 0, MEM_RELEASE);
}

__forceinline PVOID fastalloc(unsigned long long Size)
{
	return SecureAlloc(Size, PAGE_READWRITE);
}

__forceinline void fastfree(void* Address)
{
	SecureFree(Address);
}
#include "..\ntdll.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Functions
{
	void ThrowDebugException(LPCSTR Reason, uintptr_t Indicator);
	void DebugInformation(LPCSTR Message);
	void ExitProcess();
	void InitalizeFunctions(PVOID BaseAddress);
	NTSTATUS NtSetInformationProcess(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength);
	HMODULE GetModuleHandleA(LPCSTR ModuleName);
	HMODULE GetModuleHandleW(LPCWSTR ModuleName);
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);
}
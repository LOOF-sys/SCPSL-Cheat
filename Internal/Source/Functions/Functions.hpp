#include "..\ntdll.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Functions
{
	void ThrowDebugException(LPCSTR Reason);
	NTSTATUS NtSetInformationProcess(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength);
	HMODULE GetModuleHandleA(LPCWSTR ModuleName);
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);
}
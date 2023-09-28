#include <iostream>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

namespace Functions
{
	HANDLE GetProcessByName(LPCSTR ProcessName);
	bool RestoreWindowsFunction(LPCSTR ModuleName, LPCSTR FunctionName);
	bool RestoreWindowsFunctionEx(HANDLE Process, LPCSTR ModuleName, LPCSTR FunctionName);
}
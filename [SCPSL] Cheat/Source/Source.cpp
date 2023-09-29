#include "ntdll.h"
#include "Injector/Injector.hpp" // not fully comptable with Source.hpp
#include "Source.hpp"
#include "Functions/Functions.hpp"

#define DLL_NAME "Internal.dll"
#define TARGET_PROCESS "Scylla_x64.exe"

using namespace Functions;

char* ConvertPathToFileName(char* array, uint64_t size)
{
	uint64_t BackslashPosition = 0;

	for (uint64_t i = 0; i < size; i++)
	{
		if (array[i] == '\\')
		{
			BackslashPosition = i;
		}
	}

	uint64_t newlength = size - BackslashPosition;
	char* filename = new char[newlength + 1];
	filename[newlength] = '\0';

	for (uint64_t i = 0; i < newlength; i++)
	{
		filename[i] = array[++BackslashPosition];
	}

	return filename;
}

HMODULE GetModuleLoaded(HANDLE Process, LPCSTR ModuleName)
{
	DWORD BytesNeeded = 0;
	HMODULE Modules[1024] = {};
	if (!EnumProcessModules(Process, Modules, sizeof(Modules), &BytesNeeded)) return {};

	char FullModuleName[MAX_PATH] = {};
	for (uint16_t i = 0; i < (BytesNeeded / sizeof(HMODULE)); i++)
	{
		if (!GetModuleBaseNameA(Process, Modules[i], FullModuleName, MAX_PATH)) return {};
		if (!strcmpi(FullModuleName, ModuleName)) return Modules[i];
	}

	return {};
}

int main()
{
	Process SCPSL = TARGET_PROCESS;
	if (SCPSL.IsInitalized()) // close the process to avoid detection on injection
	{
		TerminateProcess(SCPSL.GetProcessHandle(), 0);
		std::cout << "Closing " << TARGET_PROCESS << "..." << std::endl;
	}
	// wait for process to be closed
	while (SCPSL.IsInitalized()) SCPSL = TARGET_PROCESS;
	system("cls");

	// wait for process to be opened
	std::cout << "Reopen " << TARGET_PROCESS << std::endl;
	while (!SCPSL.IsInitalized()) SCPSL = TARGET_PROCESS;
	NtSuspendProcess(SCPSL.GetProcessHandle());

	char FilePath[MAX_PATH] = {};
	if (!GetFullPathNameA(DLL_NAME, MAX_PATH, FilePath, NULL))
	{
		std::cout << "1 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	OFSTRUCT BasicFileInfo = {};
	auto File = (HANDLE)OpenFile(DLL_NAME, &BasicFileInfo, OF_READ);
	if (Invalid(File))
	{
		std::cout << "2 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	LARGE_INTEGER FullFileSize = {};
	if (!GetFileSizeEx(File, &FullFileSize))
	{
		std::cout << "3 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}
	uint64_t FileSize = FullFileSize.LowPart + FullFileSize.HighPart + FullFileSize.QuadPart;

	auto FileData = (PBYTE)VirtualAlloc(nullptr, FileSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!FileData)
	{
		std::cout << "4 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	DWORD BytesRead = 0;
	if (!ReadFile(File, FileData, FileSize, &BytesRead, NULL))
	{
		std::cout << "5 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	HANDLE SCPSLHandle = SCPSL.GetProcessHandle();
	NtResumeProcess(SCPSLHandle);
	if (!ManualMapDll(SCPSLHandle, FileData, FileSize, true, true, true, true, DLL_PROCESS_ATTACH, nullptr))
	{
		std::cout << GetLastError() << std::endl;
		system("pause");
		return 0;
	}
}
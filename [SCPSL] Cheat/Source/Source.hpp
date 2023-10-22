/* Recycled code from many generations of projects, its probably super ass */

#include <iostream>
#include <string>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

#undef IMAGE_FIRST_SECTION

#define ARRAYSIZE(array) sizeof(array) / sizeof(array[0]);	
#define delete(pointer) VirtualFree(pointer, 0, MEM_RELEASE) // MEM_RELEASE deletes the entire allocated page ignoring the size, use MEM_DECOMMIT to delete certain bytes
#define allocatewt(type, size) (type)VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) // "wt" stands for With Type so you can auto cast it
#define allocate(size) VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
#define IMAGE_FIRST_SECTION(NTHeader) (PIMAGE_SECTION_HEADER)((uint64_t)NTHeader + FIELD_OFFSET(IMAGE_NT_HEADERS, OptionalHeader) + NTHeader->FileHeader.SizeOfOptionalHeader)
#define Invalid(Value) ((uint64_t)Value == 0xffffffffffffffff || !Value)
#define NULLSPACE

inline char* ConvertPathToFileName(char* array, uint64_t size)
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

class Module
{
public:
	Module(HANDLE Process, const char* modulename)
	{
		ParentProcess = Process;
		HMODULE Modules[1024];

		// create the number to allocate the amount of modules there are then initalize the HMODULE array
		DWORD modules = 0;
		if (EnumProcessModules(Process, Modules, sizeof(Modules), &modules))
		{
			// create a temp name variable for the modules and scan through them
			char TempModuleName[MAX_PATH];
			for (uint64_t i = 0; i < modules; i++)
			{
				// store the modules name inside the TempModuleName char* array & compare it to see if its equal to the passed argument modulename, if it is, inialize the module
				if (GetModuleFileNameExA(Process, Modules[i], TempModuleName, MAX_PATH))
				{
					memcpy(TempModuleName, ConvertPathToFileName(TempModuleName, strlen(TempModuleName)), strlen(TempModuleName));
					if (!strcmp(TempModuleName, modulename))
					{
						ModuleHandle = Modules[i];
						ModuleName = modulename;

						GetModuleInformation(Process, ModuleHandle, &ModuleInfo, sizeof(ModuleInfo));

						Initalized = true;

						delete(Modules);

						return;
					}
				}
			}
		}
		else
		{
			delete(Modules);
			HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetProcessId(Process));
			if (!Snapshot)
			{
				return;
			}

			MODULEENTRY32 ModuleEntry = {};
			ModuleEntry.dwSize = sizeof(ModuleEntry);

			// loop through the modules in the Snapshot, compare the name of the module to the passed module name and if its equal, initalize it
			while (Module32Next(Snapshot, &ModuleEntry))
			{
				if (!strcmp(ModuleEntry.szModule, modulename))
				{
					ModuleName = ModuleEntry.szModule;
					ModuleHandle = ModuleEntry.hModule;

					GetModuleInformation(Process, ModuleHandle, &ModuleInfo, sizeof(ModuleInfo));

					Initalized = true;

					CloseHandle(Snapshot);
					return;
				}
			}

			CloseHandle(Snapshot);
		}
	}

	~Module()
	{
		ParentProcess = NULL;
		ModuleHandle = NULL;
		Initalized = false;
		ModuleName = "";
		ModulePath = "";
	}

	bool IsInitalized()
	{
		return Initalized;
	}

	HMODULE GetModule()
	{
		return ModuleHandle;
	}

	MODULEINFO GetModuleInfo()
	{
		return ModuleInfo;
	}

	std::string GetModuleName()
	{
		return ModuleName;
	}

private:
	HANDLE ParentProcess;

	HMODULE ModuleHandle;

	MODULEINFO ModuleInfo;

	bool Initalized = false;

	std::string ModuleName;
	std::string ModulePath;
};

class Process
{
public:
	Process(const char* processname)
	{
		HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (!Snapshot)
		{
			return;
		}

		PROCESSENTRY32 ProcessEntry = {};
		ProcessEntry.dwSize = sizeof(ProcessEntry);

		// loop through the process list in the snap shot and compare the name of the processes to the passed argument, if it matches, initalize
		while (Process32Next(Snapshot, &ProcessEntry))
		{
			if (!strcmp(ProcessEntry.szExeFile, processname))
			{
				ProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, false, ProcessEntry.th32ProcessID);
				if (ProcessHandle == NULL)
				{
					ProcessName = "";
					ProcessId = 0;
					BaseAddress = nullptr;
					EntryPoint = nullptr;
					ImageSize = 0;
					return;
				}
				ProcessId = ProcessEntry.th32ProcessID;
				ProcessName = ProcessEntry.szExeFile;
				Initalized = true;

				Module ProcessModule = { ProcessHandle, ProcessEntry.szExeFile };
				MODULEINFO ModuleInfo = ProcessModule.GetModuleInfo();

				BaseAddress = ModuleInfo.lpBaseOfDll;
				EntryPoint = ModuleInfo.EntryPoint;
				ImageSize = ModuleInfo.SizeOfImage;

				CloseHandle(Snapshot);

				return;
			}
		}

		CloseHandle(Snapshot);

		ProcessHandle = NULL;
		ProcessName = "";
		ProcessId = 0;
		BaseAddress = nullptr;
		EntryPoint = nullptr;
		ImageSize = 0;
	}

	~Process()
	{
		ProcessHandle = NULL;
		ProcessId = 0;
		BaseAddress = nullptr;
		EntryPoint = nullptr;
		ImageSize = 0;
		ProcessName = "";
		Initalized = false;
	}

	bool IsInitalized()
	{
		return Initalized;
	}

	HANDLE GetProcessHandle()
	{
		return ProcessHandle;
	}

	DWORD GetProcessId()
	{
		return ProcessId;
	}

	PVOID GetBaseAddress()
	{
		return BaseAddress;
	}

	PVOID GetEntryPoint()
	{
		return EntryPoint;
	}

	Module GetLoadedModule(const char* ModuleName)
	{
		return *new Module(ProcessHandle, ModuleName);
	}

	uint64_t GetImageSize()
	{
		return ImageSize;
	}

	std::string GetProcessName()
	{
		return ProcessName;
	}

private:
	HANDLE ProcessHandle;

	PVOID BaseAddress;
	PVOID EntryPoint;
	DWORD ProcessId;

	uint64_t ImageSize;

	bool Initalized = false;

	std::string ProcessName;
};

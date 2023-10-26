#include "..\Source.hpp"

namespace Functions
{
	bool RestoreWindowsFunction(LPCSTR ModuleName, LPCSTR FunctionName)
	{
		return false;
	}

	HANDLE GetProcessByName(LPCSTR ProcessName)
	{
		PROCESSENTRY32 Process = {};
		Process.dwSize = sizeof(Process);

		HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (!Snapshot) return {};

		while (Process32Next(Snapshot, &Process))
		{
			if (!strcmp(Process.szExeFile, ProcessName))
			{
				CloseHandle(Snapshot);
				return OpenProcess(PROCESS_ALL_ACCESS, false, Process.th32ProcessID);
			}
		}

		CloseHandle(Snapshot);
		return {};
	}

	// process handle needs all access
	bool RestoreWindowsFunctionEx(HANDLE Process, LPCSTR ModuleName, LPCSTR FunctionName)
	{
		HMODULE InternalModule = GetModuleHandleA(ModuleName);
		if (!InternalModule)
		{
			InternalModule = LoadLibraryA(ModuleName);
			if (!InternalModule) return false;
		}

		PVOID InternalFunction = GetProcAddress(InternalModule, FunctionName);
		if (!InternalFunction) return false;

		auto Exports = (void**)VirtualAlloc(nullptr, sizeof(PVOID) * UINT16_MAX, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		if (!Exports) return false;

		DWORD UsedBytes = 0;
		MODULEINFO ModuleInfo = {};
		char LocalModuleName[MAX_PATH] = {};
		HMODULE Modules[1024] = {};
		if (EnumProcessModules(Process, Modules, sizeof(Modules), &UsedBytes))
		{
			for (uint16_t i = 0; i < (sizeof(Modules) / UsedBytes); i++)
			{
				if (!GetModuleBaseNameA(Process, Modules[i], LocalModuleName, MAX_PATH)) continue;
				if (_strcmpi(LocalModuleName, ModuleName)) continue; // if the name is not equal
				if (!GetModuleInformation(Process, Modules[i], &ModuleInfo, sizeof(ModuleInfo))) continue;

				auto ExternalBaseAddress = (PBYTE)ModuleInfo.lpBaseOfDll;
				auto ExternalModuleSize = (uint32_t)ModuleInfo.SizeOfImage;
				auto ExternalModuleData = (PBYTE)VirtualAlloc(nullptr, ExternalModuleSize + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
				if (!ExternalModuleData) continue;
				if (!ReadProcessMemory(Process, ExternalBaseAddress, ExternalModuleData, ExternalModuleSize, NULL)) continue;

				auto ExternalDosHeader = (PIMAGE_DOS_HEADER)ExternalModuleData;
				auto ExternalNtHeaders = (PIMAGE_NT_HEADERS)(ExternalModuleData + ExternalDosHeader->e_lfanew);
				auto ExternalExports = (PIMAGE_EXPORT_DIRECTORY)(ExternalModuleData + (uintptr_t)ExternalNtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);

				auto FunctionsTable = (uint32_t*)(ExternalModuleData + ExternalExports->AddressOfFunctions);
				auto FunctionNamesTable = (uint32_t*)(ExternalModuleData + ExternalExports->AddressOfNames);
				auto FunctionIdsTable = (uint16_t*)(ExternalModuleData + ExternalExports->AddressOfNameOrdinals);

				uint16_t ExportNumber = 0;
				for (uint16_t Export = 0; Export < ExternalExports->NumberOfFunctions; Export++)
				{
					if (strcmp((LPCSTR)(ExternalModuleData + FunctionNamesTable[Export]), FunctionName)) // if its the incorrect function save it to the exports table
					{
						Exports[Export] = (PVOID)(ExternalBaseAddress + FunctionsTable[FunctionIdsTable[Export]]);
						continue;
					}
					ExportNumber = Export;
				}

				// sometimes the exports dont match up with the order of funtions, this is a guessing mechanism
				auto ExternalFunction = (PVOID)(ExternalBaseAddress + FunctionsTable[FunctionIdsTable[ExportNumber]]);
				if (ExportNumber + 1 == ExternalExports->NumberOfFunctions) // last export
				{
					MEMORY_BASIC_INFORMATION PageInfo = {};
					if (!VirtualQueryEx(Process, ExternalFunction, &PageInfo, sizeof(PageInfo)))
					{
						VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
						VirtualFree(Exports, 0, MEM_RELEASE);
						return false;
					}

					DWORD Protection = 0;
					uint64_t EstimatedSize = PageInfo.RegionSize - ((uint64_t)ExternalFunction - (uint64_t)PageInfo.AllocationBase);
					if (!VirtualProtectEx(Process, ExternalFunction, EstimatedSize, PAGE_EXECUTE_READWRITE, &Protection))
					{
						VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
						VirtualFree(Exports, 0, MEM_RELEASE);
						return false;
					}

					if (!WriteProcessMemory(Process, ExternalFunction, InternalFunction, EstimatedSize, NULL))
					{
						VirtualProtectEx(Process, ExternalFunction, EstimatedSize, Protection, &Protection);
						VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
						VirtualFree(Exports, 0, MEM_RELEASE);
						return false;
					}

					VirtualProtectEx(Process, ExternalFunction, EstimatedSize, Protection, &Protection);
				}
				else // basic export
				{
					PVOID ClosestFunction = (PVOID)-1;
					for (uint16_t Export = 0; Export < ExternalExports->NumberOfFunctions; Export++)
					{
						if (!Exports[Export]) continue;
						if ((uint64_t)Exports[Export] < (uint64_t)ExternalFunction) continue;
						if ((uint64_t)Exports[Export] - (uint64_t)ExternalFunction < (uint64_t)ClosestFunction - (uint64_t)ExternalFunction)
						{
							ClosestFunction = Exports[Export];
						}
					}

					DWORD Protection = 0;
					uint64_t Size = (uint64_t)ClosestFunction - (uint64_t)ExternalFunction;
					if (!VirtualProtectEx(Process, ExternalFunction, Size, PAGE_EXECUTE_READWRITE, &Protection))
					{
						VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
						VirtualFree(Exports, 0, MEM_RELEASE);
						return false;
					}

					if (!WriteProcessMemory(Process, ExternalFunction, InternalFunction, Size, NULL))
					{
						VirtualProtectEx(Process, ExternalFunction, Size, Protection, &Protection);
						VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
						VirtualFree(Exports, 0, MEM_RELEASE);
						return false;
					}

					VirtualProtectEx(Process, ExternalFunction, Size, Protection, &Protection);
				}

				VirtualFree(ExternalModuleData, 0, MEM_RELEASE);
			}
		}

		VirtualFree(Exports, 0, MEM_RELEASE);
		return true;
	}
}
#include "..\Source.hpp"

PVOID GBaseAddress = nullptr;
namespace Functions // functions contains all essential functions that can be crossed over to other projects (general purpose and faster use functions)
{
	uintptr_t mbstowcs(wchar_t* Destination, const char* Source, uintptr_t length)
	{
		for (uint64_t i = 0; i < length; i++) Destination[i] = Source[i];
		return length;
	}

	uintptr_t wcstombs(char* Destination, wchar_t* Source, uintptr_t length)
	{
		for (uint64_t i = 0; i < length; i++) Source[i] = (Destination[i] << 8);
		return length;
	}

	void InitalizeFunctions(PVOID BaseAddress)
	{
		GBaseAddress = BaseAddress;
	}

	HMODULE GetModuleHandleW(LPCWSTR ModuleName)
	{
		if (!ModuleName || !ModuleName[0]) return (HMODULE)GBaseAddress;
		UNICODE_STRING InitalizedModuleName = {};
		RtlInitUnicodeString(&InitalizedModuleName, (PWSTR)ModuleName); // detection risk might need to create a manual version of this in the future

		// __readgsqword(0x30) == TEB (because gs + 0x30)
		auto ThreadEnvironmentBlock = (PTEB)__readgsqword(0x30);
		PEB ProcessEnvironmentBlock = *ThreadEnvironmentBlock->ProcessEnvironmentBlock;
		PPEB_LDR_DATA LoaderData = ProcessEnvironmentBlock.Ldr;

		for (PLIST_ENTRY List = LoaderData->InLoadOrderModuleList.Flink; List != &LoaderData->InLoadOrderModuleList; List = List->Flink)
		{
			auto Module = (PLDR_DATA_TABLE_ENTRY)List;

			if (!RtlCompareUnicodeString(&Module->BaseDllName, &InitalizedModuleName, true)) // detection risk might need to create a manual version of this in the future
			{
				return (HMODULE)Module->DllBase;
			}
		}
		
		return (HMODULE)nullptr;
	}

	HMODULE GetModuleHandleA(LPCSTR ModuleName)
	{
		if (!ModuleName || !ModuleName[0]) return (HMODULE)GBaseAddress;

		ANSI_STRING NormalModuleName = {};
		RtlInitAnsiString(&NormalModuleName, (PSTR)ModuleName);

		UNICODE_STRING InitalizedModuleName = {};
		NTSTATUS Status = RtlAnsiStringToUnicodeString(&InitalizedModuleName, &NormalModuleName, true);
		if (!NT_SUCCESS(Status))
		{
			//ThrowDebugException("Error in GetModuleHandleA", Status);
			return (HMODULE)nullptr;
		}

		// __readgsqword(0x30) == TEB (because gs + 0x30)
		auto ThreadEnvironmentBlock = (PTEB)__readgsqword(0x30);
		PEB ProcessEnvironmentBlock = *ThreadEnvironmentBlock->ProcessEnvironmentBlock;
		PPEB_LDR_DATA LoaderData = ProcessEnvironmentBlock.Ldr;

		for (PLIST_ENTRY List = LoaderData->InLoadOrderModuleList.Flink; List != &LoaderData->InLoadOrderModuleList; List = List->Flink)
		{
			auto Module = (PLDR_DATA_TABLE_ENTRY)List;

			if (!RtlCompareUnicodeString(&Module->BaseDllName, &InitalizedModuleName, true)) // detection risk might need to create a manual version of this in the future
			{
				return (HMODULE)Module->DllBase;
			}
		}

		return (HMODULE)nullptr;
	}

	// HMODULE is the same as PVOID cause its a pointer
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName)
	{
		auto ModuleData = (PBYTE)Module;
		auto DosHeader = (PIMAGE_DOS_HEADER)ModuleData;
		auto NtHeaders = (PIMAGE_NT_HEADERS)(ModuleData + DosHeader->e_lfanew);
		auto Exports = (PIMAGE_EXPORT_DIRECTORY)(ModuleData + (uintptr_t)NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
		auto FunctionsTable = (uint32_t*)(ModuleData + Exports->AddressOfFunctions);
		auto FunctionNamesTable = (uint32_t*)(ModuleData + Exports->AddressOfNames);
		auto FunctionOrdinalsTable = (uint16_t*)(ModuleData + Exports->AddressOfNameOrdinals);

		for (uint32_t i = 0; i < Exports->NumberOfFunctions; i++)
		{
			LPCSTR Name = (LPCSTR)(ModuleData + FunctionNamesTable[i]);
			if (!Name) continue;
			if (!strcmp(Name, RoutineName)) return (PVOID)(ModuleData + FunctionsTable[FunctionOrdinalsTable[i]]);
		}

		return nullptr;
	}
}
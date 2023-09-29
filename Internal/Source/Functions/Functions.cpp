#include "..\ntdll.h"
#include "inline_syscall/in_memory_init.hpp"
#include "..\Source.hpp"

namespace Functions
{
	NTSTATUS NtSetInformationProcess(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength)
	{
		return INLINE_SYSCALL(NtSetInformationProcess)(ProcessHandle, ProcessInformationClass, ProcessInformation, ProcessInformationLength);
	}

	HMODULE GetModuleHandleA(LPCWSTR ModuleName)
	{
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

	// HMODULE is the same as PVOID cause its a pointer
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName)
	{
		// iterate through the PE header exports table and find the export manually (HMODULE is module BaseAddress if you cannot read lol)
	}
}
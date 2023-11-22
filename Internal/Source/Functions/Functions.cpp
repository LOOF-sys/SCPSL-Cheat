#include "..\ntdll.h"
#include "inline_syscall/in_memory_init.hpp"
#include "minhook/MinHook.h"
#include "..\Source.hpp"

extern "C" void DebugException();

PVOID GBaseAddress = nullptr;
namespace Functions // functions contains all essential functions that can be crossed over to other projects (general purpose and faster use functions)
{

	NTSTATUS __stdcall NtCreateFile(PHANDLE FileHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes, PIO_STATUS_BLOCK IoStatusBlock, PLARGE_INTEGER AllocationSize, ULONG FileAttributes, ULONG ShareAccess, ULONG CreateDisposition, ULONG CreateOptions, PVOID EaBuffer, ULONG EaLength)
	{
		return INLINE_SYSCALL(NtCreateFile)(FileHandle, DesiredAccess, ObjectAttributes, IoStatusBlock, AllocationSize, FileAttributes, ShareAccess, CreateDisposition, CreateOptions, EaBuffer, EaLength);
	}

	// doesnt work
	HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile)
	{
		char FilePath[MAX_PATH] = {};
		ANSI_STRING NormalFileName = {};
		if (!GetFullPathNameA(lpFileName, MAX_PATH - 1, FilePath, NULL)) return INVALID_HANDLE_VALUE;
		RtlInitAnsiString(&NormalFileName, FilePath);

		UNICODE_STRING FileName = {};
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&FileName, &NormalFileName, true))) return INVALID_HANDLE_VALUE;

		HANDLE File = {};
		OBJECT_ATTRIBUTES FileInfo = {};
		InitializeObjectAttributes(&FileInfo, &FileName, OBJ_INHERIT, NULL, lpSecurityAttributes);

		IO_STATUS_BLOCK Status = {};
		if (!NT_SUCCESS(Functions::NtCreateFile(&File, dwDesiredAccess, &FileInfo, &Status, NULL, FILE_ATTRIBUTE_NORMAL, dwShareMode, dwCreationDisposition, FILE_DIRECTORY_FILE, NULL, NULL))) return INVALID_HANDLE_VALUE;
		return File;
	}

	NTSTATUS __stdcall NtSetInformationProcess(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength)
	{
		return INLINE_SYSCALL(NtSetInformationProcess)(ProcessHandle, ProcessInformationClass, ProcessInformation, ProcessInformationLength);
	}

	NTSTATUS __stdcall NtAllocateVirtualMemory(HANDLE ProcessHandle, PVOID* BaseAddress, ULONG_PTR ZeroBits, PSIZE_T RegionSize, ULONG AllocationType, ULONG Protect)
	{
		return INLINE_SYSCALL(NtAllocateVirtualMemory)(ProcessHandle, BaseAddress, ZeroBits, RegionSize, AllocationType, Protect);
	}

	NTSTATUS __stdcall NtFreeVirtualMemory(HANDLE ProcessHandle, PVOID* BaseAddress, PSIZE_T RegionSize, ULONG FreeType)
	{
		return INLINE_SYSCALL(NtFreeVirtualMemory)(ProcessHandle, BaseAddress, RegionSize, FreeType);
	}

	BOOL VirtualFree(PVOID Address, uint64_t Size, DWORD FreeType)
	{
		if (!NT_SUCCESS(NtFreeVirtualMemory(NtCurrentProcess, &Address, &Size, FreeType))) return false;
		return true;
	}

	PVOID VirtualAlloc(PVOID Address, uint64_t Size, DWORD AllocationType, DWORD Protection)
	{
		PVOID ReturnAddress = 0;
		if (!NT_SUCCESS(NtAllocateVirtualMemory(NtCurrentProcess, &ReturnAddress, NULL, &Size, AllocationType, Protection))) return nullptr;
		return ReturnAddress;
	}

	void mbstowcs(wchar_t* Destination, const char* Source, uintptr_t length)
	{
		for (uint64_t i = 0; i < length; i++) Destination[i] = Source[i];
	}

	void wcstombs(char* Destination, wchar_t* Source, uintptr_t length)
	{
		for (uint64_t i = 0; i < length; i++) Source[i] = (Destination[i] << 8);
	}

	uintptr_t wstrlen(wchar_t* string)
	{
		for (uint64_t i = 0; i < MAX_ADDRESS_SPACE; i++) if (!string[i]) return i;
		return MAX_ADDRESS_SPACE;
	}

	uintptr_t strlen(const char* string)
	{
		for (uint64_t i = 0; i < MAX_ADDRESS_SPACE; i++) if (!string[i]) return i;
		return MAX_ADDRESS_SPACE;
	}

	// proxy for if SCP:SL decides to hook functions for closing process (terminates the process instantly)
	void ExitProcess()
	{
		RtlExitUserProcess(0);
	}

	// parameters passed to see the causer of the exception, reason for a string and indicator to indicate the value that triggered the exception
	void ThrowDebugException(LPCSTR Reason, uintptr_t Indicator)
	{
		DebugException();
	}

	// for when debugging this can be called to push a string so you can see where you are
	void DebugInformation(LPCSTR Message)
	{
		return;
	}

	void InitalizeFunctions(PVOID BaseAddress)
	{
		GBaseAddress = BaseAddress;
	}

	bool CreateHook(PVOID Target, PVOID Detour, void** OriginalFunction)
	{
		if (!Target || !Detour)
		{
			std::cout << "Hook found nullptr [" << Target << "] [" << Detour << "]" << std::endl;
			return false;
		}

		if (MH_CreateHook(Target, Detour, OriginalFunction) != MH_OK)
		{
			std::cout << "Hook init failed " << Target << " " << Detour << " " << OriginalFunction << std::endl;
			ThrowDebugException("Hook init failed", (uintptr_t)Target);
			return false;
		}
		return true;
	}

	bool CreateHookAndEnable(PVOID Target, PVOID Detour, void** OriginalFunction)
	{
		bool Result = CreateHook(Target, Detour, OriginalFunction);
		if (!Result) return false;
		if (MH_EnableHook(Target) != MH_OK) return false;
		return true;
	}

	bool EnableHooks()
	{
		if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK)
		{
			std::cout << "Failed to enable hooks" << std::endl;
			ThrowDebugException("Failed to enable hooks", 0x1224);
			return false;
		}
		return true;
	}

	LPCSTR BoolToString(bool Value)
	{
		return (Value ? "true" : "false");
	}

	HMODULE GetModuleHandleW(LPCWSTR ModuleName)
	{
		if (!ModuleName || !ModuleName[0]) return (HMODULE)GBaseAddress;

		// __readgsqword(0x30) == TEB (because gs + 0x30)
		auto ThreadEnvironmentBlock = (PTEB)__readgsqword(0x30);
		PEB ProcessEnvironmentBlock = *ThreadEnvironmentBlock->ProcessEnvironmentBlock;
		PPEB_LDR_DATA LoaderData = ProcessEnvironmentBlock.Ldr;

		for (PLIST_ENTRY List = LoaderData->InLoadOrderModuleList.Flink; List != &LoaderData->InLoadOrderModuleList; List = List->Flink)
		{
			auto Module = (PLDR_DATA_TABLE_ENTRY)List;
			if (!_wcsicmp(Module->BaseDllName.Buffer, ModuleName)) return (HMODULE)Module->DllBase;
		}
		
		return (HMODULE)nullptr;
	}

	HMODULE GetModuleHandleA(LPCSTR ModuleName)
	{
		if (!ModuleName || !ModuleName[0]) return (HMODULE)GBaseAddress;

		uint64_t Size = Functions::strlen(ModuleName);
		uint64_t AllocationSize = Size * 2;
		wchar_t* WModuleName = nullptr;
		if (!NT_SUCCESS(Functions::NtAllocateVirtualMemory(NtCurrentProcess, (void**)&WModuleName, NULL, &AllocationSize, (MEM_COMMIT | MEM_RESERVE) & 0xFFFFFFC0, PAGE_READWRITE))) return (HMODULE)GBaseAddress;
		Functions::mbstowcs(WModuleName, ModuleName, Size);

		// __readgsqword(0x30) == TEB (because gs + 0x30)
		auto ThreadEnvironmentBlock = (PTEB)__readgsqword(0x30);
		PEB ProcessEnvironmentBlock = *ThreadEnvironmentBlock->ProcessEnvironmentBlock;
		PPEB_LDR_DATA LoaderData = ProcessEnvironmentBlock.Ldr;

		for (PLIST_ENTRY List = LoaderData->InLoadOrderModuleList.Flink; List != &LoaderData->InLoadOrderModuleList; List = List->Flink)
		{
			auto Module = (PLDR_DATA_TABLE_ENTRY)List;
			if (!_wcsicmp(Module->BaseDllName.Buffer, WModuleName))
			{
				Functions::NtFreeVirtualMemory(NtCurrentProcess, (void**)&WModuleName, 0, MEM_RELEASE);
				return (HMODULE)Module->DllBase;
			}
		}

		Functions::NtFreeVirtualMemory(NtCurrentProcess, (void**)&WModuleName, 0, MEM_RELEASE);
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
#include "ntdll.h"
#include "Source.hpp"
#include "inline_syscall/in_memory_init.hpp"
#include "minhook/MinHook.h"
#include "Functions/Functions.hpp"

#if (DEBUG_MODE) // Source.hpp
#define CrashAndExit(Text) Functions::ThrowDebugException(Text); return
#else
#define CrashAndExit(Text) RtlExitUserProcess(0); return
#endif

using NtSetInformationProcess_t = NTSTATUS(__stdcall*)(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength);
using GetConsoleWindow_t = HWND(__stdcall*)();

NtSetInformationProcess_t OldNtSetInformationProcess;
GetConsoleWindow_t OldGetConsoleWindow;

NTSTATUS __stdcall NtSetInformationProcessHook(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength)
{
    if (ProcessInformationClass == 0x28) return 1; // prevent instrumentation callbacks
    return OldNtSetInformationProcess(ProcessHandle, ProcessInformationClass, ProcessInformation, ProcessInformationLength);
}

HWND __stdcall GetConsoleWindowHook()
{
    return NULL; // hide console window
}

void MainFunction()
{
    jm::init_syscalls_list();

    // remove instrumentation callbacks
    PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION InstrumentalCallback = {};
    Functions::NtSetInformationProcess(NtCurrentProcess, (PROCESSINFOCLASS)0x28, &InstrumentalCallback, sizeof(InstrumentalCallback));
    MH_Initialize();

    /* hooks setup */
    HMODULE ntdll = Functions::GetModuleHandleA(L"ntdll.dll");
    HMODULE KernelBase = Functions::GetModuleHandleA(L"kernelbase.dll");
    HMODULE SLAC = Functions::GetModuleHandleA(L"SL-AC.dll");
    if (!ntdll || !KernelBase) CrashAndExit("Missing module");

    PVOID NtSetInformationProcessAddress = Functions::GetProcAddress(ntdll, "NtSetInformationProcess");
    PVOID GetConsoleWindowAddress = Functions::GetProcAddress(KernelBase, "GetConsoleWindow");
    if (!NtSetInformationProcessAddress || !GetConsoleWindowAddress) CrashAndExit("Missing Export");

    if (MH_CreateHook(NtSetInformationProcessAddress, NtSetInformationProcessHook, (void**)&OldNtSetInformationProcess) != MH_OK) CrashAndExit("NtSetinfoProcess couldn't be hooked");
    if (MH_CreateHook(GetConsoleWindowAddress, GetConsoleWindowHook, (void**)&OldGetConsoleWindow) != MH_OK) CrashAndExit("GetConsoleWindow couldn't be hooked");
    if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK) CrashAndExit("Hooks failed to initalize");
    /* hooks setup end */

    /* console setup */
    if (!AttachConsole((DWORD)NtCurrentProcessId()) && GetLastError() != ERROR_ACCESS_DENIED)
    {
        if (!AllocConsole()) CrashAndExit("Couldn't allocate a console");
    }

    freopen("conin$", "r", stdin);
    freopen("conout$", "w", stdout);
    freopen("conout$", "w", stderr);
    /* console setup end*/

    std::cout << "Cheat Injected" << std::endl;
}

int __stdcall DllMain(HMODULE hModule, DWORD CallReason, PVOID Reserved)
{
    if (CallReason == DLL_PROCESS_ATTACH)
    {
        if (hModule) LdrDisableThreadCalloutsForDll(hModule);
        std::thread(MainFunction).detach();
    }
    return true;
}


#include "ntdll.h"
#include "Source.hpp"
#include "inline_syscall/in_memory_init.hpp"
#include "minhook/MinHook.h"

void MainFunction()
{
    if (!AttachConsole((DWORD)NtCurrentProcessId()) && GetLastError() != ERROR_ACCESS_DENIED)
    {
        if (!AllocConsole())
        {
            RtlExitUserProcess(0);
        }
    }
    jm::init_syscalls_list();

    PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION InstrumentalCallback = {};
    INLINE_SYSCALL(NtSetInformationProcess)(NtCurrentProcess, (PROCESSINFOCLASS)0x28, &InstrumentalCallback, sizeof(InstrumentalCallback));
    MH_Initialize();
    //
    // create a custom GetProcAddress that scans the PE header
    freopen("conin$", "r", stdin);
    freopen("conout$", "w", stdout);
    freopen("conout$", "w", stderr);
    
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


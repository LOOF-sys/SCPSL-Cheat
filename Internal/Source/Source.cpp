#include "ntdll.h"
#include "Source.hpp"
#include "inline_syscall/in_memory_init.hpp"
#include "minhook/MinHook.h"
#include "Functions/Functions.hpp"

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

    // remove instrumentation callbacks
    PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION InstrumentalCallback = {};
    Functions::NtSetInformationProcess(NtCurrentProcess, (PROCESSINFOCLASS)0x28, &InstrumentalCallback, sizeof(InstrumentalCallback));
    MH_Initialize();
    
    // create a custom GetProcAddress that scans the PE header
    freopen("conin$", "r", stdin);
    freopen("conout$", "w", stdout);
    freopen("conout$", "w", stderr);
    
    std::cout << "Cheat Injected" << std::endl;

    HMODULE Kernel32 = Functions::GetModuleHandleA(L"kernel32.dll");
    std::cout << "Debug 2: " << Functions::GetProcAddress(Kernel32, "LoadLibraryA") << std::endl;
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


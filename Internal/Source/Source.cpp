#include "Source.hpp"
#include "ntdll.h"

void MainFunction()
{
    BOOL ConsoleResult = AttachConsole(GetCurrentProcessId());
    if (ConsoleResult != ERROR_ACCESS_DENIED)
    {
        if (!AllocConsole())
        {
            RtlExitUserProcess(0);
        }
    }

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


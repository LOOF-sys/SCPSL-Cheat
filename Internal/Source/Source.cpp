#include "Source.hpp"
#include "inline_syscall/in_memory_init.hpp"
#include "minhook/MinHook.h"
#include "Functions/Functions.hpp"
#include "Interface/Interface.hpp"
#include "GameAssembly/GameAssembly.hpp"
#include "kiero/kiero.h"
#include "AntiCheat/AntiCheat.hpp"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif

// typedefs
using NtSetInformationProcess_t = NTSTATUS(__stdcall*)(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength);
using GetConsoleWindow_t = HWND(__stdcall*)();
using Present_t = HRESULT(__stdcall*)(PVOID This, UINT SyncInterval, UINT Flags); // IDXGISwapChain::Present (vtable function so first parameter is the vtable)

// function pointers
NtSetInformationProcess_t OldNtSetInformationProcess;
GetConsoleWindow_t OldGetConsoleWindow;
Present_t Present;

// detour functions
NTSTATUS __stdcall NtSetInformationProcessHook(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation, ULONG ProcessInformationLength)
{
    if (ProcessInformationClass == 0x28) { std::cout << "Troilet" << std::endl; return 1; }
    return OldNtSetInformationProcess(ProcessHandle, ProcessInformationClass, ProcessInformation, ProcessInformationLength);
}

HWND __stdcall GetConsoleWindowHook()
{
    return NULL; // hide console window
}

bool FirstFramePassed = false;
HRESULT PresentHook(IDXGISwapChain* This, UINT SyncInterval, UINT Flags)
{
    if (!FirstFramePassed) { FirstFramePassed = true; return Present(This, SyncInterval, Flags); }
    Interface::RenderInterface(This);
    return Present(This, SyncInterval, Flags);
}

// main
void MainFunction()
{
    jm::init_syscalls_list();

    // remove instrumentation callbacks if they're added at instant runtime
    Functions::SetInstrumentationCallback(nullptr);
    MH_Initialize();

    /* hooks setup */
    HMODULE ntdll = Functions::GetModuleHandleW(L"ntdll.dll");
    HMODULE KernelBase = Functions::GetModuleHandleW(L"kernelbase.dll");
    if (!ntdll || !KernelBase)
    {
        AlertDebugger("Missing Modules");
        Functions::ExitProcess();
        return;
    }

    PVOID NtSetInformationProcessAddress = Functions::GetProcAddress(ntdll, "NtSetInformationProcess");
    PVOID GetConsoleWindowAddress = Functions::GetProcAddress(KernelBase, "GetConsoleWindow");
    if (!NtSetInformationProcessAddress || !GetConsoleWindowAddress)
    {
        AlertDebugger("Missing exports");
        Functions::ExitProcess();
        return;
    }

    if (MH_CreateHook(NtSetInformationProcessAddress, (PVOID)NtSetInformationProcessHook, (void**)&OldNtSetInformationProcess) != MH_OK)
    {
        AlertDebugger("Couldnt hook NtSetInfoProc");
        Functions::ExitProcess();
        return;
    }
    if (MH_CreateHook(GetConsoleWindowAddress, (PVOID)GetConsoleWindowHook, (void**)&OldGetConsoleWindow) != MH_OK)
    {
        AlertDebugger("Couldnt hook GetConsoleWindow");
        Functions::ExitProcess();
        return;
    }
    if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK)
    {
        AlertDebugger("Couldn't enable hooks");
        Functions::ExitProcess();
        return;
    }
    /* hooks setup end */

    /* console setup */
    if (!AttachConsole((DWORD)NtCurrentProcessId()) && GetLastError() != ERROR_ACCESS_DENIED)
    {
        if (!AllocConsole())
        {
            AlertDebugger("Couldn't enable hooks");
            Functions::ExitProcess();
            return;
        }
    }

    freopen("conin$", "r", stdin);
    freopen("conout$", "w", stdout);
    freopen("conout$", "w", stderr);
    /* console setup end*/ // from this point onward console debugging is viable (but not recommended)

    std::cout << "Cheat Injected" << std::endl; // cheat crashes constantly do to a race condition

    /* overlay setup */
    while (!Functions::GetModuleHandleW(L"d3d11.dll")) continue; // wait for d3d to be loaded
    Sleep(1); // hopefully solve race condition problems
    kiero::init(kiero::RenderType::D3D11); // initalizes minhook aswell
    kiero::bind(8, (void**)&Present, (PVOID)PresentHook);
    /* overlay setup end */

    HMODULE GameAssembly = {};
    while (!GameAssembly) GameAssembly = Functions::GetModuleHandleW(L"GameAssembly.dll");
    GameAssembly::InitalizeGameAssembly(GameAssembly);
    GameAssembly::InitalizeLateHooks(); // initalizes feature hooks
}

int __stdcall DllMain(HMODULE hModule, DWORD CallReason, PVOID Reserved)
{
    if (CallReason == DLL_PROCESS_ATTACH)
    {
        if (hModule) LdrDisableThreadCalloutsForDll(hModule);
        Functions::InitalizeFunctions(hModule);
        std::thread(MainFunction).detach();
    }
    return true;
}


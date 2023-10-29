#include "Source.hpp"

Globals* _g;
Logger* logger;

struct ThreadData {
public:
    HANDLE thread = 0;
    HMODULE module = 0;
};

DWORD WINAPI MainThread(ThreadData* thData) {

    // Do syscall::init first???

    // Initializes the globals
    {
        _g = new Globals();
        _g->myModule = thData->module;
        while (!thData->module)
            Sleep(10);
        _g->myThread = thData->thread;

        delete thData;
    }

    logger = &Logger::GetInstance();
    logger->CreateConsole("chlapik-cheetos.pop");

    logger->Warn("Waiting for D3D11");
    while (!Functions::GetModuleHandleW(L"d3d11.dll"))
        Sleep(10);
    logger->Warn("D3D11 loaded");

    Hooks::HookMisc();
    Hooks::HookDX();

    MenuUI::Init();

    if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK) {
        logger->Error("Failed to enable");
        RtlExitUserProcess(0); // Failed to hook that means we cant do shit
        return TRUE;
    }
    logger->Warn("Enabled everything");

    return TRUE;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  reason,
                       LPVOID lpReserved /*This might be image size on future (passed by manual map)*/
                     )
{
    if (reason == DLL_PROCESS_ATTACH) {
        // This will get deleted when all of the data is pulled out
        ThreadData* data = new ThreadData();
        data->module = hModule;
        data->thread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, data, 0, 0);
    }
    return TRUE;
}


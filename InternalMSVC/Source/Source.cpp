#include "Source.hpp"

Globals* _g;
Logger* logger;
Il2CppContext* i2c_ctx;

struct ThreadData {
public:
    HANDLE thread = 0;
    DWORD threadID = 0;
    HMODULE module = 0;
};

DWORD WINAPI WaitForTrueThread(bool* val) {
    while (*val)
        Sleep(10);

    return TRUE;
}
DWORD WINAPI MainThread(ThreadData* thData) {

    // Do syscall::init first???

    DWORD thID = thData->threadID;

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
    std::cout << "TH_ID: 0x" << std::hex << thID << std::endl;

    if (MH_Initialize() != MH_OK) {
        RtlExitUserProcess(0);
        return TRUE;
    }

    Hooks::HookMisc();

    while (!Functions::GetModuleHandleW(L"GameAssembly.dll"))
        Sleep(10);

    Sleep(100);

    int sCode = 0;
    // The pattern search should make it slow enough to let gameassembly load
    i2c_ctx = Il2CppContext::CreateContext(&sCode, Functions::GetModuleHandleA);
    i2c_ctx->ResolveTypes(); // takes about 2000ms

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
        data->thread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, data, 0, &data->threadID);
    }
    return TRUE;
}


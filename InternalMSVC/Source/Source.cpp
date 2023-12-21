#include "Source.hpp"

Globals* _g;
Logger* logger;
FileBundler* bundler;
Il2CppContext* i2c_ctx;

struct ThreadData {
public:
    HANDLE thread = 0;
    DWORD threadID = 0;
    HMODULE module = 0;
};

float Clamp(float val, float min, float max) {
    if (val > max)
        return max;
    if (val < min)
        return min;

    return val;
}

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
    std::cout << "HM: 0x" << std::hex << _g->myModule << std::endl;
    std::cout << "TH_ID: 0x" << std::hex << thID << std::endl;

    if (MH_Initialize() != MH_OK) {
        RtlExitUserProcess(0);
        return TRUE;
    }

    if (!Hooks::HookMisc()) {
        logger->Error("[Misc]: Failed");
    }

    while (!Functions::GetModuleHandleW(L"GameAssembly.dll"))
        Sleep(10);

    bundler = new FileBundler(FileBundlerData::BundledFile);
    if (!XAudioUtils::Init()) {
        logger->Error("Failed to create audio engine");
        RtlExitUserProcess(0);
        return TRUE;
    }

    int sCode = 0;
    i2c_ctx = Il2CppContext::CreateContext(&sCode, Functions::GetModuleHandleA);
    // Nothing we can do about this error
    if (sCode > 0) {
        char* ecode = new char[10];
        memset(ecode, 0, 10);

        _itoa(sCode, ecode, 10);

        logger->Error((std::string("[I2CWrap]: failed with: ") + ecode).c_str());
        RtlExitUserProcess(0);
        return TRUE;
    }
    
    i2c_ctx->ResolveTypes(); // takes about 2000ms

    AudioManager::RegisterFeatures();
    FeatureManager::RegisterFeatures();

    if (!FeatureManager::HookUnityEngine()) {
        // Maybe add a fallback? (call update in Present may lead to low FPS)
        RtlExitUserProcess(0);
        return TRUE;
    }

    MenuUI::Init();
    ExplorerUI::Init();

    // Maybe init D2D before hook?
    Hooks::HookDX();

    Functions::RegisterVEH();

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


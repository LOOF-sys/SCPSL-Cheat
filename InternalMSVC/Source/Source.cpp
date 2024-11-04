#include "Source.hpp"

Globals* _g;
Logger* logger;
FileBundler* bundler;
Il2CppContext* i2c_ctx;
Keybind* panicKey;

struct ThreadData {
public:
    HANDLE thread = 0;
    DWORD threadID = 0;
    HMODULE module = 0;
    InjectorData* injData = nullptr;
};

float Clamp(float val, float min, float max) {
    if (val > max)
        return max;
    if (val < min)
        return min;

    return val;
}
const wchar_t* decodeString(uint64_t data, uint32_t* len) {
    *len = (data >> 47) & 0xFFFF;
    return (wchar_t*)(data & MAX_ADDRESS_SPACE);
}

bool PanicPresent(IDXGISwapChain* swap, UINT sync, UINT flags) {
    if (panicKey->IsKeybindActive())
        return true;

    return false;
}
void ChangeStatePanicKey(bool state) {
    if (state)
        Functions::BeepAsync(1100, 100);
    else Functions::BeepAsync(900, 100);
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
    
#if !PRODUCTION
    logger->CreateConsole("chlapik-cheetos.pop");
#endif

    //Functions::RegisterVEH();
#if !PRODUCTION
    std::cout << "HM: 0x" << std::hex << _g->myModule << std::endl;
    std::cout << "TH_ID: 0x" << std::hex << thID << std::endl;
#endif // !PRODUCTION

    if (MH_Initialize() != MH_OK) {
        RtlExitUserProcess(0);
        return TRUE;
    }

    if (!Hooks::HookMisc()) {
#if !PRODUCTION
        logger->Error("[Misc]: Failed");
#else
        logger->Error("Err: 0x3");
#endif // !PRODUCTION
    }

    Config::InitReg();

    while (!Functions::GetModuleHandleW(L"GameAssembly.dll"))
        Sleep(10);

    int sCode = 0;
    i2c_ctx = Il2CppContext::CreateContext(&sCode, Functions::GetModuleHandleA);
    // Nothing we can do about this error
    if (sCode > 0) {
        char* ecode = new char[10];
        memset(ecode, 0, 10);

        _itoa(sCode, ecode, 10);

#if !PRODUCTION
        logger->Error((std::string("[I2CWrap]: failed with: ") + ecode).c_str());
#else
        logger->Error((std::string("Err: 0x4 - ") + ecode).c_str());
#endif // !PRODUCTION

        RtlExitUserProcess(0);
        return TRUE;
    }

    bundler = new FileBundler(FileBundlerData::BundledFile);
    if (!XAudioUtils::Init()) {
#if !PRODUCTION
        logger->Error("Failed to create audio engine");
#else
        logger->Error("Err: 0x5");
#endif // !PRODUCTION

        RtlExitUserProcess(0);
        return TRUE;
    }
    
    i2c_ctx->ResolveTypes(); // takes about 2000ms
    i2c_ctx->FindInternalCalls();

    if (!Hooks::InitUnity()) {
#if !PRODUCTION
        logger->Error("Failed to initialize classes for unity hook");
#else
        logger->Error("Err: 0x6");
#endif // !PRODUCTION

        RtlExitUserProcess(0);
        return TRUE;
    }
    AudioManager::RegisterFeatures();
    FeatureManager::RegisterFeatures();
    if (!Hooks::HookUnity()) {
#if !PRODUCTION
        logger->Error("Failed to hook unity");
#else
        logger->Error("Err: 0x7");
#endif // !PRODUCTION

        RtlExitUserProcess(0);
        return TRUE;
    }

    if (!FeatureManager::HookUnityEngine()) {
        // Maybe add a fallback? (call update in Present may lead to low FPS)
        // This will also be a bad idea cause it will cause alot of crashes due to different contexts
        RtlExitUserProcess(0);
        return TRUE;
    }

    if (!D2DRenderer::InitD2D()) {
#if !PRODUCTION
        logger->Error("[D2DInit]: Failed");
#else
        logger->Error("Err: 0x8");
#endif
        RtlExitUserProcess(0);
        return TRUE;
    }

    MenuUI::Init();
    //ExplorerUI::Init();

    panicKey = Keybind::CreateKeybind("Panic", Keybind::Keys::O, Keybind::KS_Toggle);
    panicKey->OnStateChangeFunc = ChangeStatePanicKey;
    panicKey->DisableAlways = true;

    Config::AddKeybindEntry(hashWideString(L"PanicKey"), panicKey);

    Callbacks::InitImGui();

    DXManager::AddCallback(DXManager::PRESENT, PanicPresent);
    DXManager::AddCallback(DXManager::PRESENT, D2DRenderer::Present);
    DXManager::AddCallback(DXManager::PRESENT, Callbacks::ImGuiPresent);

    DXManager::AddCallback(DXManager::WNDPROC, Callbacks::ImGuiWndProc);
    DXManager::AddCallback(DXManager::WNDPROC, Keybind::onWndProc);

    DXManager::AddCallback(DXManager::CREATE_D3D_RESOURCES, Callbacks::ImGuiD3DCreate);
    DXManager::AddCallback(DXManager::CREATE_SWAP_RESOURCES, D2DRenderer::CreateSwapResources);

    DXManager::AddCallback(DXManager::DESTROY_D3D_RESOURCES, Callbacks::ImGuiD3DDestroy);
    DXManager::AddCallback(DXManager::DESTROY_SWAP_RESOURCES, D2DRenderer::DestroySwapResources);

    int initCode = 0;
    if (!DXManager::InitDX(0, &initCode))
        std::cout << "Init failed: " << initCode << std::endl;

    int hookCode = 0;
    if (!DXManager::HookDX(&hookCode))
        std::cout << "Hook failed: " << hookCode << std::endl;

    //Spoofer::Test();
    //Functions::RegisterVEH();

    return TRUE;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  reason,
                       LPVOID lpReserved /*This is the InjectorData (aka data passed from injector)*/
                     )
{
    if (reason == DLL_PROCESS_ATTACH) {
        InjectorData* injData = (InjectorData*)lpReserved;
        /*const char* updateLoaderMsg = "Please download the latest loader.";
        if (!injData || injData->DataSize != sizeof(InjectorData) || injData->InjectorVersion != INJECTOR_VERSION) {
            MessageBoxA(0, updateLoaderMsg, "ZaJedna", MB_ICONERROR | MB_OK);
            RtlExitUserProcess(0);
            return TRUE;
        }
        memset((void*)updateLoaderMsg, 0, 35);*/

        // This will get deleted when all of the data is pulled out
        ThreadData* data = new ThreadData();
        data->module = hModule;
        data->injData = injData;

        data->thread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, data, 0, &data->threadID);
    }
    return TRUE;
}


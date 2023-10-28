#include "Source.hpp"

typedef HWND(WINAPI* fGetConsoleWindow)();

Logger* logger;
fGetConsoleWindow oGetConWindow;

HWND WINAPI hkGetConsoleWindow() {
    logger->Warn("Tried to get con wnd!!!");
    return 0;
}

void MainThread() {
    logger = &Logger::GetInstance();

    if (Functions::GetModuleHandleA("SL-AC.dll")) {
        logger->Error("AC loaded already!!!");
        TerminateProcess(GetCurrentProcess(), 0);
        return;
    }

    logger->CreateConsole();
    std::cout << "CtxA: 0x" << std::hex << Hooks::hkCryptAcquireContextA << std::endl;
    std::cout << "CtxW: 0x" << std::hex << Hooks::hkCryptAcquireContextW << std::endl;
    std::cout << "ReadFile: 0x" << std::hex << Hooks::hkReadFile << std::endl;

    MH_STATUS status = MH_UNKNOWN;
    if ((status = MH_Initialize()) != MH_OK) {
        std::cout << "Init: " << MH_StatusToString(status) << std::endl;
        return;
    }

    if ((status = MH_CreateHook(GetConsoleWindow, hkGetConsoleWindow, (void**)&oGetConWindow)) != MH_OK) {
        logger->Error("GetConsoleWindow failed");
        TerminateProcess(GetCurrentProcess(), 0);
        return;
    }

    // Crypto hooks
    {
        if ((status = MH_CreateHook(CryptAcquireContextA, Hooks::hkCryptAcquireContextA, (void**)&Hooks::oCryptAcquireCtxA)) != MH_OK) {
            std::cout << "[CryptAcquireContextA]: " << MH_StatusToString(status) << std::endl;
            logger->Error("CryptAcquireContextA failed");
        }
        if ((status = MH_CreateHook(CryptAcquireContextW, Hooks::hkCryptAcquireContextW, (void**)&Hooks::oCryptAcquireCtxW)) != MH_OK) {
            std::cout << "[CryptAcquireContextW]: " << MH_StatusToString(status) << std::endl;
            logger->Error("CryptAcquireContextW failed");
        }

        if ((status = MH_CreateHook(CryptCreateHash, Hooks::hkCryptCreateHash, (void**)&Hooks::oCryptCreateHash)) != MH_OK) {
            std::cout << "[CryptCreateHash]: " << MH_StatusToString(status) << std::endl;
            logger->Error("CryptCreateHash failed");
        }
        if ((status = MH_CreateHook(CryptHashData, Hooks::hkCryptHashData, (void**)&Hooks::oCryptHashData)) != MH_OK) {
            std::cout << "[CryptHashData]: " << MH_StatusToString(status) << std::endl;
            logger->Error("CryptHashData failed");
        }
    }

    // Kernel32 hooks
    {
        if ((status = MH_CreateHook(ReadFile, Hooks::hkReadFile, (void**)&Hooks::oReadFile)) != MH_OK) {
            std::cout << "[ReadFile]: " << MH_StatusToString(status) << std::endl;
            logger->Error("ReadFile failed");
        }
    }

    if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK) {
        std::cout << "Failed to enabled" << std::endl;
        logger->Error("Enable failed");
    }
    else std::cout << "Enabled all!" << std::endl;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  reason,
                       LPVOID lpReserved
                     )
{
    if (reason == DLL_PROCESS_ATTACH) {
        MainThread();
    }

    return TRUE;
}


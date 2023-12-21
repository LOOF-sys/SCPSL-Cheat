#include "Source.hpp"

HRESULT CreateXAudio(IXAudio2** out_inst) {
    if (!out_inst)
        return E_FAIL;

    HRESULT hr = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hr))
        return hr;

    if (FAILED(hr = XAudio2Create(out_inst, 0, XAUDIO2_DEFAULT_PROCESSOR)))
        return hr;

    return S_OK;
}

static IXAudio2* xaudio = nullptr;
DWORD WINAPI MainThread(HMODULE hMod) {
    std::cout << "Loaded" << std::endl;

    FileBundler* bunlder = new FileBundler(FileBundlerData::BundledFile);
    ResourceFile* sound = bunlder->GetFolder("Sounds")->GetFile("hitsound.wav");
    std::cout << "Got wav file" << std::endl;

    if (FAILED(CreateXAudio(&xaudio))) {
        std::cout << "Failed to create XAudio" << std::endl;
        return FALSE;
    }
    std::cout << "Created XAudio" << std::endl;

    IXAudio2MasteringVoice* pMaster = nullptr;
    HRESULT hr = xaudio->CreateMasteringVoice(&pMaster);
    if (FAILED(hr)) {
        std::cout << "Failed to create master (0x" << std::hex << hr << ")" << std::endl;
        return FALSE;
    }
    std::cout << "Created Master" << std::endl;

    if (FAILED(xaudio->StartEngine())) {
        std::cout << "Failed to start sound engine" << std::endl;
        return FALSE;
    }
    std::cout << "Started engine" << std::endl;

    IXAudio2SourceVoice* source = nullptr;
    WAVEFORMATEX wfx = { 0 };
    wfx.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = 48000;
    wfx.wBitsPerSample = 32;
    wfx.nBlockAlign = (wfx.nChannels * wfx.wBitsPerSample) / 8;
    wfx.nAvgBytesPerSec = wfx.nBlockAlign * wfx.nSamplesPerSec;
    wfx.cbSize = 0;
    if (FAILED(hr = xaudio->CreateSourceVoice(&source, &wfx))) {
        std::cout << "Failed to create source (0x" << std::hex << hr << ")" << std::endl;
        return FALSE;
    }

    return TRUE;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  reason,
                       LPVOID lpReserved
                     )
{
    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;

    CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, 0);
    return TRUE;
}


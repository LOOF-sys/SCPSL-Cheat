#include "../Source.hpp"

IXAudio2* m_xaudio = nullptr;
IXAudio2MasteringVoice* m_master = nullptr;

IXAudio2* XAudioUtils::GetXAudio() {
	if (m_xaudio)
		return m_xaudio;

	HRESULT hr = CoInitializeEx(0, COINIT_MULTITHREADED);
	if (FAILED(hr)) {
#if !PRODUCTION
		logger->Error("[XAU]: CoInit failed");
#else
		logger->Error("[0x5]: 0x1");
#endif // !PRODUCTION

		return nullptr;
	}

	if (FAILED(hr = XAudio2Create(&m_xaudio, 0, XAUDIO2_DEFAULT_PROCESSOR))) {
#if !PRODUCTION
		logger->Error("[XAU]: XA2C failed");
#else
		logger->Error("[0x5]: 0x2");
#endif // !PRODUCTION

		return nullptr;
	}

	return m_xaudio;
}
IXAudio2MasteringVoice* XAudioUtils::GetMaster() {
	auto xa = GetXAudio();
	if (!xa)
		return nullptr;

	if (m_master)
		return m_master;

	if (FAILED(xa->CreateMasteringVoice(&m_master))) {
#if !PRODUCTION
		logger->Error("[XAU]: Failed to create master");
#else
		logger->Error("[0x5]: 0x3");
#endif // !PRODUCTION

		return nullptr;
	}

	return m_master;
}

void XAudioUtils::SetVolume(float vol) {
	auto master = GetMaster();
	if (!master)
		return;

	master->SetVolume(vol);
}

bool XAudioUtils::Init() {
	auto xa = GetXAudio();
	if (!xa)
		return false;

	auto master = GetMaster();
	if (!master)
		return false;

	if (FAILED(xa->StartEngine())) {
#if !PRODUCTION
		logger->Error("[XAU]: Engine start failed");
#else
		logger->Error("[0x5]: 0x4");
#endif // !PRODUCTION

		return false;
	}

#if !PRODUCTION
	logger->Warn("Started engine");
#endif // !PRODUCTION

	return true;
}
#include "../Source.hpp"

struct guidcomparer
{
	bool operator()(const IID& left, const IID& right) const
	{
		return memcmp(&left, &right, sizeof(right)) < 0;
	}
};

#define mapType std::map<const IID, AudioFeature*, guidcomparer>

typedef int(__stdcall* fOpusEncodeFloat)(OpusEncoder* ctx, const float* pcm, int frame_size, byte* data, int max_data_bytes);
static fOpusEncodeFloat oEncode = nullptr;
static IXAudio2SourceVoice* playbackVoice = nullptr;

static mapType features;
bool AudioManager::debugMode = false;
bool AudioManager::hearMySelf = false;
Keybind* AudioManager::hearMySelfKeybind = nullptr;

template<typename T>
void AddFeature() {
	T* ft = new T();
	features[__uuidof(T)] = ft;
	((AudioFeature*)ft)->Init();
}

int __stdcall OnOpusEncodeFloat(OpusEncoder* ctx, const float* pcm, int frame_size, byte* data, int data_byte_size) {
	int channels = ctx->channels;
	bool changedVoice = false;

	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;
		if (!ft->IsActive)
			continue;

		ft->OnVoice((float*)pcm, frame_size, channels);
		changedVoice = true;
	}

	if (changedVoice && AudioManager::hearMySelf) {
		XAUDIO2_BUFFER buff;
		memset(&buff, 0, sizeof(XAUDIO2_BUFFER));
		buff.Flags = 0;
		buff.AudioBytes = frame_size * sizeof(float);
		buff.pAudioData = (byte*)pcm;
		buff.PlayBegin = 0;
		buff.PlayLength = frame_size;
		buff.LoopBegin = 0;
		buff.LoopLength = 0;
		buff.LoopCount = 0;
		buff.pContext = nullptr;

		playbackVoice->SubmitSourceBuffer(&buff);
		playbackVoice->Start();

		/*XAUDIO2_VOICE_STATE state;
		playbackVoice->GetState(&state);*/
	}

	return oEncode(ctx, pcm, frame_size, data, data_byte_size);
}

void AudioManager::RegisterFeatures() {
	hearMySelfKeybind = Keybind::CreateKeybind("HearMySelf", Keybind::Keys::NumEight, Keybind::KS_Hold);
	hearMySelfKeybind->LinkTo(&hearMySelf);
	hearMySelfKeybind->DisableAlways = true;

	AddFeature<MPFuckery>(); // MicrophoneFuckery
	AddFeature<MicFakecrash>();
}
bool isInited = false;
void AudioManager::InitManager() {
	// This will get called everytime we connect to a server
	if (isInited)
		return;

	HMODULE opus = Functions::GetModuleHandleW(L"libopus-0.dll");
	void* encodeFloat = Functions::GetProcAddress(opus, "opus_encode_float");

	/*std::cout << "Opus: 0x" << std::hex << opus << std::endl;
	std::cout << "EncodeFloat: 0x" << std::hex << encodeFloat << std::endl;*/

	if (!encodeFloat) {
#if !PRODUCTION
		logger->Error("Failed to find OEF");
#else
		logger->Error("[0x1]: 0x1");
#endif // !PRODUCTION
		return;
	}

	if (MH_CreateHook(encodeFloat, OnOpusEncodeFloat, (void**)&oEncode) != MH_OK) {
#if !PRODUCTION
		logger->Error("Faield to create OEF");
#else
		logger->Error("[0x1]: 0x2");
#endif
		return;
	}
	if (MH_EnableHook(encodeFloat) != MH_OK) {
#if !PRODUCTION
		logger->Error("Failed to enable OEF");
#else
		logger->Error("[0x1]: 0x3");
#endif // !PRODUCTION
		return;
	}

	WAVEFORMATEX wfx = {0};
	wfx.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
	wfx.nChannels = 1;
	wfx.nSamplesPerSec = 48000;
	wfx.wBitsPerSample = 32;
	wfx.nBlockAlign = 4;
	wfx.nAvgBytesPerSec = wfx.nBlockAlign * wfx.nSamplesPerSec;
	wfx.cbSize = 0;
	HRESULT hr = S_OK;
	if (FAILED(hr = XAudioUtils::GetXAudio()->CreateSourceVoice(&playbackVoice, &wfx))) {
		logger->Error("Failed to create playback");
		std::cout << "Err: 0x" << std::hex << hr << std::endl;
		playbackVoice = nullptr;
	}

#if !PRODUCTION
	logger->Info("AudioManager Inited");
#endif // !PRODUCTION

	isInited = true;
}

void* AudioManager::GetFeature(IID uuid) {
	if (features.contains(uuid))
		return features[uuid];

	return nullptr;
}

AudioFeature** AudioManager::GetFeatures(size_t* cnt) {
	if (!cnt)
		return nullptr;

	size_t fcnt = 0;
	std::vector<AudioFeature*> ft;
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		AudioFeature* f = it->second;
		if (!f->IncludeInAllFeatures())
			continue;

		fcnt++;
		ft.push_back(f);
	}

	if (fcnt == 0)
		return nullptr;

	AudioFeature** result = new AudioFeature*[*cnt = fcnt];
	size_t cntr = 0;

	for (AudioFeature* f : ft)
		result[cntr++] = f;

	return result;
}

int AudioManager::F2I(float f) {
	f = f * 32768.f;
	f = MAX(f, -32768);
	f = MIN(f, 32767);
	return (int)f;
}
float AudioManager::I2F(int i) {
	i = MAX(i, -32768);
	i = MIN(i, 32767);
	return (1.f / 32768.f) * i;
}
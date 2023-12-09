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
//typedef int(__stdcall* fDecodeFloat)(void* dec, const byte* data, int len, float* pcm, int frames, int decode_fec);

static fOpusEncodeFloat oEncode = nullptr;
//static fDecodeFloat oDecode = nullptr;

static float* pcmBuffer = nullptr;

static mapType features;
bool AudioManager::debugMode = false;

template<typename T>
void AddFeature() {
	T* ft = new T();
	features[__uuidof(T)] = ft;
	((AudioFeature*)ft)->Init();
}

int __stdcall OnOpusEncodeFloat(OpusEncoder* ctx, const float* pcm, int frame_size, byte* data, int data_byte_size) {
	int channels = ctx->channels;

	if (AudioManager::debugMode)
		std::cout << "First Sample Val Before: " << pcm[0] << std::endl;
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;
		if (!ft->IsActive)
			continue;

		ft->OnVoice((float*)pcm, frame_size, channels);
	}
	if (AudioManager::debugMode)
		std::cout << "First Sample Val After: " << pcm[0] << std::endl;

	return oEncode(ctx, pcm, frame_size, data, data_byte_size);
}
/*int __stdcall OnOpusDecodeFloat(void* ctx, const byte* data, int len, float* pcm, int frames, int decode_fec) {
	if (AudioManager::debugMode) {
		std::cout << "Data len: " << std::dec << len << std::endl; // data size
		std::cout << "Frames: " << std::dec << frames << std::endl; // 24000
		std::cout << "Fec: " << std::dec << decode_fec << std::endl; // 0
	}

	return oDecode(ctx, data, len, pcm, frames, decode_fec);
}*/

void AudioManager::RegisterFeatures() {
	AddFeature<MPFuckery>(); // MicrophoneFuckery
	AddFeature<MicFakecrash>();
}
bool isInited = false;
void AudioManager::InitManager() {
	// This will get called everytime we connect to a server
	if (isInited)
		return;

	pcmBuffer = new float[24000];

	HMODULE opus = Functions::GetModuleHandleW(L"libopus-0.dll");
	void* encodeFloat = Functions::GetProcAddress(opus, "opus_encode_float");
	//void* decodeFloat = Functions::GetProcAddress(opus, "opus_decode_float");

	std::cout << "Opus: 0x" << std::hex << opus << std::endl;
	std::cout << "EncodeFloat: 0x" << std::hex << encodeFloat << std::endl;
	//std::cout << "DecodeFloat: 0x" << std::hex << decodeFloat << std::endl;

	if (!encodeFloat) {
		logger->Error("Failed to find OEF");
		return;
	}

	if (MH_CreateHook(encodeFloat, OnOpusEncodeFloat, (void**)&oEncode) != MH_OK) {
		logger->Error("Faield to create OEF");
		return;
	}
	if (MH_EnableHook(encodeFloat) != MH_OK) {
		logger->Error("Failed to enable OEF");
		return;
	}

	/*if (MH_CreateHook(decodeFloat, OnOpusDecodeFloat, (void**)&oDecode) != MH_OK) {
		logger->Error("Faield to create ODF");
		return;
	}
	if (MH_EnableHook(decodeFloat) != MH_OK) {
		logger->Error("Failed to enable ODF");
		return;
	}*/

	logger->Info("AudioManager Inited");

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
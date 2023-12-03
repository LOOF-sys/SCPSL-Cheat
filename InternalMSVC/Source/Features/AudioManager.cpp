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

	std::cout << "First Sample Val Before: " << pcm[0] << std::endl;
	for (mapType::iterator it = features.begin(); it != features.end(); it++) {
		auto ft = it->second;
		if (!ft)
			continue;
		if (!ft->IsActive)
			continue;

		ft->OnVoice((float*)pcm, frame_size, channels);
	}
	std::cout << "First Sample Val After: " << pcm[0] << std::endl;

	return oEncode(ctx, pcm, frame_size, data, data_byte_size);
}

void AudioManager::RegisterFeatures() {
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

	std::cout << "Opus: 0x" << std::hex << opus << std::endl;
	std::cout << "EncodeFloat: 0x" << std::hex << encodeFloat << std::endl;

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

	logger->Info("AudioManager Inited");

	isInited = true;
}

void* AudioManager::GetFeature(IID uuid) {
	if (features.contains(uuid))
		return features[uuid];

	return nullptr;
}

int AudioManager::F2I(float f) {
	if (f > 0)
		return f * 0x7FFF;

	return f * 0x8000;
}
float AudioManager::I2F(int i) {
	// Just a lil protection
	if (i == 0)
		return 0.f;
	if (i > 0)
		return i / 0x7FFF;

	return i / 0x8000;
}
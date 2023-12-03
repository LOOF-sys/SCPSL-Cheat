#pragma once

class __declspec(uuid("db7e3c5a-5952-48f4-8470-0681aff85614")) MicFakecrash : public AudioFeature {
public:
	void Init() override;

	void OnVoice(float* frames, int fcnt, int channels) override;

	Keybind* activateKey = nullptr;

	bool changedSize = true;
	int buffer_len = 10;
	float* buffer = nullptr;
};
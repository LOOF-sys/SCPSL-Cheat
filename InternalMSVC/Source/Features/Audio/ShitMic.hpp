#pragma once

class __declspec(uuid("390b33a5-f43f-456b-9f1b-6ad6696137e8")) ShitMic : public AudioFeature {
public:
	const wchar_t* Name() override {
		return L"Shit Mic";
	}

	void OnVoice(float* frames, int fcnt, int channels, bool started) override;

	int bits = 16;
};
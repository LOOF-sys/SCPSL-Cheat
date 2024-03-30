#pragma once

class __declspec(uuid("524a5e4a-977a-4dfe-a3e3-fb3ca963008b")) MPFuckery : public AudioFeature {
public:
	const wchar_t* Name() override {
		return L"MPFuckery";
	}

	void Init() override {
		Config::AddEntry(hashWideString(L"Distortion_active"), &IsActive);
		Config::AddEntry(hashWideString(L"Distortion_amount"), &Multiplier);
	}

	void OnVoice(float* frames, int fcnt, int channels, bool started) override;

	float Multiplier = 1.5f;
};
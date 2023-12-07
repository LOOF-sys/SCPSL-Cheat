#pragma once

class __declspec(uuid("db7e3c5a-5952-48f4-8470-0681aff85614")) MicFakecrash : public AudioFeature {
public:
	void Init() override;

	void OnVoice(float* frames, int fcnt, int channels, bool started) override;
	static void Render(CustomRenderTarget* rt, UINT w, UINT h);

	void Clear();

	Keybind* activateKey = nullptr;

	int buffersCnt = 3;
};
#pragma once

class __declspec(uuid("25b3a208-8fcd-49a2-9fe6-93d1984cc952")) VoiceToggle : public Feature {
public:
	const wchar_t* Name() override {
		return L"Voice Toggle";
	}
	const wchar_t* Status(bool* has) override {
		*has = true;
		return !secondCheck ? L"Disabled" : L"Enabled";
	}
	bool StatusUpdated() override;

	void Start() override;
	void Update() override;

	void OnConnect() override;

	bool OnKeyDown(uint32_t keycode) override;
	bool OnKey(uint32_t keycode) override;

	bool disableInSpect = true;
	bool secondCheck = false;
	Keybind* keybind = nullptr;
};
#pragma once

class __declspec(uuid("85f8c7eb-f502-4d48-80fc-5f3100d7c98d")) PlayerSettings : public Feature {
public:
	const wchar_t* Name() override {
		return L"Player Settings";
	}
	bool ShowInList() override {
		return false;
	}

	void Start() override;

	void Update() override;
	void UpdateWithPlr(FT_UpdateData data, bool isLocal) override;
};
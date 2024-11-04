#pragma once

#if !PRODUCTION
class __declspec(uuid("e160107c-dbab-4954-9d78-3385fb1bd6ab")) DebugFeature : public Feature {
public:
	const wchar_t* Name() override {
		return L"DebugFeature";
	}
	bool ShowInList() override {
		return false;
	}

	void Start() override;
	void Update() override;
	void UpdateWithPlr(FT_UpdateData plr, bool isLocal) override;
	void OnConnect() override;
	void OnDisconnect() override;

	bool Spam = false;
	float StepOffset = 0.22f;
};
#endif
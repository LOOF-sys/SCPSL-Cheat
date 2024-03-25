#pragma once

class __declspec(uuid("92c18e89-8eae-4e52-b6b0-edbffabfb74a")) PlayerESP : public Feature {
public:
	const wchar_t* Name() override {
		return L"Player ESP";
	}

	void Start() override;
	void UpdateWithPlr(FT_UpdateData, bool) override;

	static void InitResources();
	static void Render(CustomRenderTarget*, UINT w, UINT h);
	static void DestroyResources();

	void OnDisable() override;

	Color* espColor = new Color(0, 255, 255);
	bool debugMode = false;
};
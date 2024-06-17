#pragma once

class __declspec(uuid("92c18e89-8eae-4e52-b6b0-edbffabfb74a")) PlayerESP : public Feature {
public:
	const wchar_t* Name() override {
		return L"Player ESP";
	}

	void Start() override;
	void Update() override;
	void UpdateWithPlr(FT_UpdateData, bool) override;
	void OnDisconnect() override;
	void OnDisable() override;

	bool D2DInit() override;
	static void Render(CustomRenderTarget*, UINT w, UINT h);
	void RTDestroy() override;
	void D2DDestroy() override;

	Color* espColor = Color32::ToNormal(255, 255, 255);
};
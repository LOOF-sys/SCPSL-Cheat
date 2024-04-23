#pragma once

class __declspec(uuid("b767b0b4-dd9a-450d-a3fc-11f799b9e5da")) ItemESP : public Feature {
public:
	const wchar_t* Name() override {
		return L"Item ESP";
	}

	void Start() override;
	void Update() override;
	void OnDisconnect() override;
	void OnDisable() override;

	bool D2DInit() override;
	static void Render(CustomRenderTarget*, UINT w, UINT h);
	void RTDestroy() override;
	void D2DDestroy() override;

	Color* espColor = Color32::ToNormal(0, 255, 255); // Yellow
};
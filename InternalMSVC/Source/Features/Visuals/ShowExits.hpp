#pragma once

class __declspec(uuid("a39c98d5-6214-475f-bf35-93ff023339cd")) ShowLarryExits : public Feature {
public:
	const wchar_t* Name() override {
		return L"ShowExits";
	}

	void Start() override;
	void Update() override;

	void OnConnect() override;
	void OnDisconnect() override;

	bool D2DInit() override;
	static void Render(CustomRenderTarget* rt, UINT w, UINT h);
	void RTDestroy() override {
		if (exitColor)
			exitColor->InvalidateBrushes();
	}

	Color32* exitColor = new Color32(230, 230, 230);
	bool stopUpdate = false;
};
#pragma once

class __declspec(uuid("a39c98d5-6214-475f-bf35-93ff023339cd")) ShowLarryExits : public Feature {
public:
	const wchar_t* Name() override {
		return L"ShowExits";
	}

	void Start() override;
	void Update() override;

	static void Render(CustomRenderTarget* rt, UINT w, UINT h);

	void OnDisable() override;

	Color32* exitColor = new Color32(255, 20, 147);
	bool debugMode = false;
};
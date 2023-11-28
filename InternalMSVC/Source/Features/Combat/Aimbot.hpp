#pragma once

class __declspec(uuid("01861820-898a-4d3a-8b2a-fbda4befc925")) Aimbot : public Feature {
public:
	void Start() override;
	/*void Update() override;
	void UpdateWithPlr(ReferenceHub*, bool) override;*/

	void OnConnect() override;
	void OnDisconnect() override;

	static void Render(CustomRenderTarget*, UINT w, UINT h);

	int aimbotFOV = 10;
	Color* fovColor = Color32::ToNormal(240, 20, 230);

	Keybind* aimbotKey = nullptr;
};